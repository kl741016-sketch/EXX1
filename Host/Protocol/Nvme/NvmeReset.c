//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVMe abort command handle
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "Host.h"
#include "MemIo.h"
#include "ErrorCodes.h"
#include "NvmeError.h"
#include "NvmeSramData.h"
#include "HalNvmeQArb.h"
#include "HalNvmeCreg.h"
#include "HalNvmeCent.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeDatm.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeStsm.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeFwia.h"
#include "HalNvmeError.h"
#include "Debug.h"
#include "AdminProcessorIpc.h"
#include "HalNvmePktm.h"
#include "Pcie.h"
#include "FirmwareConfig.h"
#include "HalNvmeController.h"
#include "HalAxiMonitor.h"
#include "NvmeCmds.h"
#include "HalPcieIrq.h"
#include "HalApb.h"
#include "MemoryMapM7.h"
#include "NvmeReset.h"
#include "HalApb.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeDeviceSelfTest.h"
#include "NvmeMiReceive.h"
#include "LutMain.h"
#include "HalNvmeHwll.h"
#include "NvmeFirmware.h"
#include "HostMain.h"
#include "TraceLogRecord.h"

#include "RegPcie.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
extern NvmeSmartLutLog_t gAdminNvmelutlog;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static DRAM_CODE bool IsCommondComplete(uint32_t funId, bool isPfIntr);
static DRAM_CODE void GetFuncEnBitmapAddr(void* pIpcEntry);
static DRAM_CODE bool IsPortResetDone(PciePort_t port);
static DRAM_CODE void DeleteAllSq(uint16_t fid);
static DRAM_CODE void FlrComplHandling(uint32_t funId, bool isPfIntr);
static DRAM_CODE void ResetCompleteHandle(uint32_t funId, bool isPfIntr);
static DRAM_CODE void PortResetHandle(void);
static DRAM_CODE void PrintFuncDebugInfo(uint32_t funId);
static DRAM_CODE void PrintPortDebugInfo(uint32_t portId);
static DRAM_CODE uint32_t GetPortId(uint32_t funId);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
IDS_DATA uint32_t gFuncEnCmdBitmap[MAX_SUPPORT_FUNCTION][NVME_BITMAP_ENTRY_COUNT];
//uint32_t gFuncEnFlag[FUNCEN_FLAG_ARRAY_SIZE]; // Each bit stand for the funId which controller FLR occur.
IDS_DATA uint32_t gFuncEnMaskOfPort0[FUNCEN_FLAG_ARRAY_SIZE] = {0};
IDS_DATA uint32_t gFuncEnMaskOfPort1[FUNCEN_FLAG_ARRAY_SIZE] = {0};
static bool gWriteEngineMiss8cWa = SOC_WORKAROUND_WRITE_ENGINE_MISS_8C_SSDD21606;

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t funcVQChangeFlag[FUNCEN_FLAG_ARRAY_SIZE];
extern uint32_t funcVIChangeFlag[FUNCEN_FLAG_ARRAY_SIZE];
extern uint16_t VQRFAPTemp;
extern uint16_t VIRFAPTemp;
#endif

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern bool Pcie_IsSriovEnable(void);
extern NvmeDoorBellStrideSize_t Nvme_GetMaxDstrd(void);
extern void SaveAdminCommandCount(uint32_t funId);
extern uint32_t Nvme_GetNumberOfSupportFunc(void);
#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource);
#else
extern uint32_t Nvme_GetNumberOfQueuePerFunc(void);
#endif
extern void Nvme_ResetCompleteCommonHandle(uint32_t funId);
extern void Nvme_ClrCqPostContext(void);
extern void NvmeErrorPrintResetDebugInfo(void);
extern void NvmeErrorClearResetDebugInfo(void);
extern void SyncUpControllerResetToProtocolCore(uint32_t fid, uint8_t resetType);
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 * @Brief Init NVMe reset resource.
 *
 * @param[in]   N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeReset_Init(void)
{
    Error_t result = cEcNoError;
    uint32_t funId = 0;

    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
    Nvme_InitResetType();

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
     .internalOnly     = 1,
     .pCallBack  = (IpcCallback_t)(&GetFuncEnBitmapAddr),
     .internal.opc = cIpcOpcRequestFuncEnBitmapAddr,
    };

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if(result !=cEcNoError)
    {
        Debug_Log(cLogCommon, cLogError,("Request FLR Bitmap fail, result =%x\n",result));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief the NVMe handling flow on FLR intr

    @param[in]  funId               function Id
    @param[in]  isPfIntr            True: Pysical function
                                    False: Virtual function
    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeReset_CommonHandling(uint32_t funId, uint8_t resetType)
{
    uint8_t   ioCmdInProg = FALSE;
    uint32_t* pBitmap = (uint32_t*)gNvmeIfMgr.funcEnBitmapAddr;

    if(funId > NUMBER_OF_HW_PCIE_VF)
    {
        return;
    }

    if ((resetType == cNvmeControllerReset) && (!BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, funId)))
    {
        Debug_Log(cLogCommon, cLogInfo,("%s fid:%d ctrl not Ready!\n", __FUNCTION__, funId));
        return;
    }
    HalNvme_ControllerSetShst(funId, cNvmeCcShStNoRequest);  // reset_0503


    gAdminNvmelutlog.VUC_ChangePercentage_Set = FALSE;
    gAdminNvmelutlog.VUC_PercentageUsedValue = 0;
    Nvme_RecordResetType(funId, resetType);

    if ((resetType == cFunctionLevelReset) && (!CHK_INIT_BMP(CPU_FUNC_HOST_MAIN, cInitBmpHostSrvLoop)))
    {
        Debug_Log(cLogCommon, cLogInfo,("%s fid:%d HostSrv not Ready!\n", __FUNCTION__, funId));
    }
    else
    {
        /// Sync the controller status to PP core.
        SyncUpControllerResetToProtocolCore(funId, resetType);
    }
    // If Asynchronous Event Request commands are outstanding when the controller is reset, the commands are aborted.
    //NvmeCmd_AsynchronousOutstandingAborted(funId);

    //update the FLR Flag to PP core to discard non-actived Cmds
    if (pBitmap != NULL)
    {
        BA_SET_U32_L2M(pBitmap, funId);
    }
    BA_SET_U32_L2M(gNvmeIfMgr.funcEnFlag, funId);

    DeleteAllSq(funId);

    gNvmeIfMgr.activeCmdCnt[funId] = 0;
    gNvmeIfMgr.totalCmdCnt[funId] = 0;

    //flag all the commands belongs to the FLR'ed funcId
    for(uint32_t i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        if((HalNvme_BsrmIsCiabmSet(i)) && (HalNvme_CsrmGetCurrentCommandFid(i) == funId))
        {
            BA_SET_U32_L2M(gFuncEnCmdBitmap[funId], i);
            gNvmeIfMgr.totalCmdCnt[funId]++;
            ioCmdInProg = TRUE;
            if (HalNvme_BsrmIsCabmSet(i))
            {
                gNvmeIfMgr.activeCmdCnt[funId]++;
            }
        }
    }

    Update_Telemetry_Rst_Info(resetType, ioCmdInProg);
    uint32_t portId = GetPortId(funId);
    if (portId < NUMBER_OF_HW_PCIE_PORT)
    {
        gNvmeIfMgr.portTotalCmdCnt[portId] += gNvmeIfMgr.totalCmdCnt[funId];
        gNvmeIfMgr.portActiveCmdCnt[portId] += gNvmeIfMgr.activeCmdCnt[funId];
    }

    if ((gSocRevision >= SOC_REV_B0) && ((resetType == cFunctionLevelReset) || (resetType == cVfFunctionLevelReset)))
    {
        HalAxiMonitor_PauseOutboundEnable(portId, FALSE);
        HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, FALSE);
        HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, FALSE);
    }

    #if CO_SUPPORT_NVME_MI
    NvmeMiReceive_Reset(funId);
    #endif
    Debug_Log(cLogCommon, cLogInfo,("NR_CH fid:%d rT:%d\n", funId, resetType));
}

bool IsResetOccur(void)
{
    bool isReset = FALSE;

    for (uint32_t i = 0; i < FUNCEN_FLAG_ARRAY_SIZE; i++)
    {
        if (0 != gNvmeIfMgr.funcEnFlag[i])
        {
            if (gNvmeIfMgr.syncHostReset[i])
            {
                isReset = FALSE;
                return isReset;
            }
            else
            {
                isReset = TRUE;
            }
        }
    }
    return isReset;
}

//-----------------------------------------------------------------------------
/**
    @brief check if all FLR'ed functions are completed

    @param[in] none

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeReset_ResetCmpl(void)
{
    uint32_t funcEnFlag[FUNCEN_FLAG_ARRAY_SIZE] = {0};

    bool isPfIntr = TRUE;
    bool rstCmpl = FALSE;

    if (!IsResetOccur())
    {
        return;
    }

    MEM_COPY((void*)funcEnFlag, (void*)gNvmeIfMgr.funcEnFlag, sizeof(gNvmeIfMgr.funcEnFlag));

    for(uint32_t i = 0; i < FUNCEN_FLAG_ARRAY_SIZE; i++)
    {
        while (funcEnFlag[i] != 0)
        {
            uint32_t funId = 31 - __clz(funcEnFlag[i]);
            funId += i * 32;
            isPfIntr = TRUE;
            BA_CLR_U32_L2M((uint32_t*)funcEnFlag, funId);

            Asynchronous_Reset(cHAsyncWait, FALSE, funId);

            if (Pcie_IsSriovEnable() && (funId != 0))
            {
                isPfIntr = FALSE;
            }

            rstCmpl = IsCommondComplete(funId, isPfIntr);

            if (rstCmpl)
            {
                if ((cFunctionLevelReset == NVMe_GetResetType(funId, cCurrentReset)) && Pcie_IsSriovEnable() && (funId == 0))
                {
                    if (gNvmeIfMgr.vfCompleteCnt != BITS_U32(NUMBER_OF_HW_PCIE_VF-1,0))
                    {
                        continue;
                    }
                }
                Nvme_ClrCqPostContext();
                ResetCompleteHandle(funId, isPfIntr);
                //#if CO_SUPPORT_DEVICE_SELF_TEST
                //DST_Completion(cDSTAbortReset);
                //#endif
            }
        }
    }

    #if CO_SUPPORT_VIRTUALIZATION
    if (IsPortResetDone(cPciePort0))
    {
        for (uint32_t i = 0; i < FUNCEN_FLAG_ARRAY_SIZE; i++)
        {
            if ((funcVQChangeFlag[i] != 0) || (funcVIChangeFlag[i] != 0))
            {
                Debug_Log(cLogHost, cLogInfo,("%s Change Flexible Resources!\n", __FUNCTION__));

                uint32_t indexOffset = 0;
                uint32_t numberOfQueue = 0;
                uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();

                for (uint32_t funId = 0; funId < numberOfSupportFunction; funId++)
                {
                    numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, false);
                    //Debug_Log(cLogHost, cLogInfo,("funId=0x%x : new numberOfQueue = 0x%x\n", funId, numberOfQueue));
                    HalNvme_CtrlRegSetQueueAllocteInfo(funId, numberOfQueue);

                    numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, true);
                    rNvmeController.fidMapping[funId].MSIXTS = numberOfQueue;
                    for (uint32_t idx = 0; idx < numberOfQueue; idx++)
                    {
                        HalNvme_ControllerSetIvCamEntry(idx + indexOffset, funId, idx, TRUE);
                    }
                    indexOffset += numberOfQueue;
                }

                for (uint32_t idx = indexOffset; idx <= NUMBER_OF_FW_IO_QUEUE; idx++)
                {
                    HalNvme_ControllerSetIvCamEntry(idx, 0, 0, FALSE);
                }

                MEM_CLR(funcVQChangeFlag, FUNCEN_FLAG_ARRAY_SIZE * sizeof(uint32_t));
                MEM_CLR(funcVIChangeFlag, FUNCEN_FLAG_ARRAY_SIZE * sizeof(uint32_t));
                break;
            }
        }
    }
    #endif

    PortResetHandle();
    NvmeCmd_FW_Download_Init();
    
}

void Nvme_RecordResetType(uint32_t funId, uint8_t resetType)
{
    if ((funId < NUMBER_OF_HW_FUNC) && (resetType < cNumberOfReset))
    {
        uint8_t value = gNvmeIfMgr.resetType[funId / 2];
        uint8_t preValue;
        if (funId % 2 == 0)
        {
            if (GET_B03_B00(value) != cNumberOfReset)
            {
                Debug_Log(cLogCommon, cLogInfo,("current fid(%d) not finised type pre(%d) cur(%d)\n", funId, GET_B03_B00(value), resetType));
                preValue = gNvmeIfMgr.preResetType[funId / 2];
                preValue &= 0xF0;
                preValue |= GET_B03_B00(value);
                gNvmeIfMgr.preResetType[funId / 2] = preValue;
            }
            value &= 0xF0;
            value |= resetType;
        }
        else
        {
            if (GET_B07_B04(value) != cNumberOfReset)
            {
                Debug_Log(cLogCommon, cLogInfo,("current fid(%d) not finised type pre(%d) cur(%d)\n", funId, GET_B07_B04(value), resetType));
                preValue = gNvmeIfMgr.preResetType[funId / 2];
                preValue &= 0xF;
                preValue |= (GET_B07_B04(value) << 4);
                gNvmeIfMgr.preResetType[funId / 2] = preValue;
            }
            value &= 0xF;
            value |= (resetType << 4);
        }
        gNvmeIfMgr.resetType[funId / 2] = value;
    }
}

void Nvme_InitFuncResetType(uint32_t funId, NvmeResetMode_t resetMode)
{
    if ((funId < NUMBER_OF_HW_FUNC) && (resetMode < cNumberOfResetMode))
    {
        uint8_t * pResetType = &gNvmeIfMgr.resetType[funId / 2];

        if (cPreviousReset == resetMode)
        {
            pResetType = &gNvmeIfMgr.preResetType[funId / 2];
        }

        uint8_t value = *pResetType;
        if (funId % 2 == 0)
        {
            value &= 0xF0;
            value |= cNumberOfReset;
        }
        else
        {
            value &= 0xF;
            value |= (cNumberOfReset << 4);
        }
        *pResetType = value;
    }
}

void Nvme_InitPreResetType(void)
{
    uint8_t  value = (cNumberOfReset) | ((cNumberOfReset) << 4);
    MEM_SET(gNvmeIfMgr.preResetType, value, sizeof(gNvmeIfMgr.preResetType));
}

void Nvme_InitResetType(void)
{
    uint8_t  value = (cNumberOfReset) | ((cNumberOfReset) << 4);
    MEM_SET(gNvmeIfMgr.resetType, value, sizeof(gNvmeIfMgr.resetType));
    MEM_SET(gNvmeIfMgr.preResetType, value, sizeof(gNvmeIfMgr.preResetType));
}

void Nvme_InitPortResetType(uint32_t portId, NvmeResetMode_t resetMode)
{
    if ((portId < NUMBER_OF_HW_PCIE_PORT) && (resetMode < cNumberOfResetMode))
    {
        if (0 == portId)
        {
            uint32_t funcEnMaskOfPort0[FUNCEN_FLAG_ARRAY_SIZE] = {0};
            uint32_t funId;
            for(uint32_t i = 0; i < FUNCEN_FLAG_ARRAY_SIZE; i++)
            {
                funcEnMaskOfPort0[i] = gFuncEnMaskOfPort0[i];
                while (0 != funcEnMaskOfPort0[i])
                {
                    funId = 31 - __clz(funcEnMaskOfPort0[i]);
                    funId += i * 32;
                    Nvme_InitFuncResetType(funId, resetMode);
                    BA_CLR_U32_L2M((uint32_t*)funcEnMaskOfPort0, funId);
                }
            }
        }
        else
        {
            Nvme_InitFuncResetType(PCIE_PORT1_PF_FID, resetMode);
        }
    }
}

uint8_t NVMe_GetResetType(uint32_t funId, NvmeResetMode_t resetMode)
{
    ASSERT(funId < NUMBER_OF_HW_FUNC);
    ASSERT(resetMode < cNumberOfResetMode);

    uint8_t *pResetType = &gNvmeIfMgr.resetType[funId / 2];
    if (cPreviousReset == resetMode)
    {
        pResetType = &gNvmeIfMgr.preResetType[funId / 2];
    }
    if (funId % 2 == 0)
    {
        return GET_B03_B00(*pResetType);
    }
    else
    {
        return GET_B07_B04(*pResetType);
    }
}

static void NvmeSubsystemResetPostHandling(void)
{
    uint32_t fid = 0;

    for(fid = 0; fid < MAX_SUPPORT_FUNCTION; fid++)
    {
        /// Check all func controller reset have completed.
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.funcEnFlag, fid))
        {
            break;
        }
    }

    if (fid >= MAX_SUPPORT_FUNCTION)
    {
        Debug_Log(cLogCommon, cLogInfo,("NSSR Post\n"));

        //Pcie_SubsystemResetHandling(0);

        for (uint32_t funId = 0; funId < MAX_SUPPORT_FUNCTION; funId++)
        {
            if (BA_TESTB_U32_L2M(gNvmeIfMgr.nssrFunId, funId))
            {
                BA_CLR_U32_L2M((uint32_t*)gNvmeIfMgr.nssrFunId, funId);
                //HalNvme_ControllerClearNssro(funId);
                Debug_Log(cLogCommon, cLogInfo,("subsystem reset done. %d\n", funId));
                if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_AFT_RST)
                {
                    rNvmeController.controller[funId].CSTS.b.NSSRO = 0;
                }
            }
        }
        Nvme_InitResetType();
        gNvmeIfMgr.resetInProgress = false;
        PrintPortDebugInfo(0);
    }
}

void PortResetHandle(void)
{
    uint8_t resetType = cNumberOfReset;
    for(uint32_t i = 0; i < NUMBER_OF_HW_PCIE_PORT; i++)
    {
        if((gNvmeIfMgr.portReset & BIT(i)) && (IsPortResetDone(i)))
        {
            uint32_t funId = (0 == i) ? 0 : PCIE_PORT1_PF_FID;
            bool preNotCmplPcieFailingEdge = (cPcieResetFallingEdge == NVMe_GetResetType(funId, cPreviousReset)) ? 1 : 0;
            bool preNotCmplPcieLinkDown = (cPcieLinkDownInterrupt == NVMe_GetResetType(funId, cPreviousReset)) ? 1: 0;
            bool initPreRstType = preNotCmplPcieFailingEdge || preNotCmplPcieLinkDown;

            Debug_Log(cLogHost, cLogInfo, ("%s port=%x\n", __FUNCTION__, i));
            if (i == 0)
            {
                resetType = NVMe_GetResetType(funId, cCurrentReset);
            }
            
            if ((cPcieResetFallingEdge == NVMe_GetResetType(funId, cCurrentReset)) || ( cPcieLinkDownInterrupt == NVMe_GetResetType(funId, cCurrentReset))
                || (preNotCmplPcieFailingEdge) || (preNotCmplPcieLinkDown))
             {
                 if(gSocRevision >= SOC_REV_B0)
                 {
                    HalAxiMonitor_PauseOutboundEnable(i, ENABLE);
                 }
                 HalAxiMonitor_ClrAllBitsForPfUnpauseReg();
                 HalAxiMonitor_ClrAllBitsForVfUnpauseReg();
                 if(gSocRevision >= SOC_REV_B0)
                 {
                    HalAxiMonitor_PauseOutboundEnable(i, DISABLE);
                    HalAxiMonitor_WarmRestSignalReset(i);
                 }
                 gNvmeIfMgr.portReset &= ~BIT(i);
            }

            if (cPcieLinkDownInterrupt == NVMe_GetResetType(funId, cCurrentReset) || (preNotCmplPcieLinkDown))
            {
                HalPcie_LinkHandleLinkReqRstNot((PciePort_t)i);
                if (SOC_WORKAROUND_FPGA_HOTRST_OB_AXI_ISSUE_VAILSDK5034)
                {
                    HalPcie_LinkDisableAutoFlushWdt();
                }
                gNvmeIfMgr.resetInProgress = false;
                Debug_Log(cLogHost, cLogInfo, ("hot reset finished  port=%x\n", i));
            }

            if (initPreRstType)
            {
                //pre reset handle done, init pre reset type
                Nvme_InitPreResetType();
            }

            Nvme_InitPortResetType(i, cCurrentReset);
            PrintPortDebugInfo(i);
            gNvmeIfMgr.portTotalCmdCnt[0] = 0;
            gNvmeIfMgr.portActiveCmdCnt[0] = 0;
        }
    }
    if ((resetType != cPcieResetFallingEdge) && (resetType != cFunctionLevelReset) && (resetType != cNumberOfReset))
    {
        if (Send_FW_Boot_Req())
        {
            Debug_Log(cLogCommon, cLogInfo, ("ResetType:%X Handled for FW Boot.\n", resetType));
        }
    }
}

void ResetCompleteHandle(uint32_t funId, bool isPfIntr)
{
    if (funId >= MAX_SUPPORT_FUNCTION)
    {
        return;
    }

    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t ivCamIndex;
    uint32_t numberOfQueue = 0;
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif
    //Debug_Log(cLogNvme, cLogInfo,("%s numberOfQueue=0x%x\n", __FUNCTION__, numberOfQueue));

    //Clear FLR flag  to PP core
    if (gNvmeIfMgr.funcEnBitmapAddr != NULL)
    {
        BA_CLR_U32_L2M((uint32_t*)gNvmeIfMgr.funcEnBitmapAddr, funId);
    }
    BA_CLR_U32_L2M((uint32_t*)gNvmeIfMgr.funcEnFlag, funId);

    //clear FLR'ed funId command bitmap
    MEM_CLR((void*)gFuncEnCmdBitmap[funId], sizeof(gFuncEnCmdBitmap[funId]));

    BA_CLR_U32_L2M(gNvmeIfMgr.ctrlReady, funId);

    /// clear IV valid bit to fix NO MSI-X issue after FLR done
    #if CO_SUPPORT_VIRTUALIZATION
    numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, true);
    
    for (uint32_t i = 0; i < numberOfQueue; i++)
    {
        ivCamIndex = HalNvme_CtrlRegCamSearchExist(cVectorCam, funId, i);
        HalNvme_StsmSetInterruptVectorValid(ivCamIndex, FALSE);
    }
    #else
    for (uint32_t i = 0; i < numberOfQueue; i++)
    {
        HalNvme_StsmSetInterruptVectorValid(i + funId * numberOfQueue, FALSE);
    }
    #endif

    if (cNvmeControllerReset == NVMe_GetResetType(funId, cCurrentReset))
    {
        Nvme_InitFuncResetType(funId, cCurrentReset);
        PrintFuncDebugInfo(funId);
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        MEM_CLR(pPelReportingContext, sizeof(tSI_PAYLOAD_PELS));
        #endif
    }

    if (cFunctionLevelReset == NVMe_GetResetType(funId, cCurrentReset))
    {
        FlrComplHandling(funId, isPfIntr);
        Debug_Log(cLogHost, cLogInfo, ("funId_%d FLR Done\n", funId));
        PrintFuncDebugInfo(funId);
    }

    if (cVfFunctionLevelReset == NVMe_GetResetType(funId, cCurrentReset))
    {
        FlrComplHandling(funId, isPfIntr);
        Debug_Log(cLogHost, cLogInfo, ("funId_%d FLR Done\n", funId));
        PrintFuncDebugInfo(funId);
    }

    Nvme_ResetCompleteCommonHandle(funId);

    #if CO_SUPPORT_VIRTUALIZATION
    if (funId == 0)
    {
        if (BA_TESTB_U32_L2M(funcVQChangeFlag, funId))
        {
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP = VQRFAPTemp;
            VQRFAPTemp = 0;
        }

        if (BA_TESTB_U32_L2M(funcVIChangeFlag, funId))
        {
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP = VIRFAPTemp;
            VIRFAPTemp = 0;
        }
    }
    #endif

    if (cNvmeSubsystemReset == NVMe_GetResetType(funId, cCurrentReset))
    {
        NvmeSubsystemResetPostHandling();
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        MEM_CLR(pPelReportingContext, sizeof(tSI_PAYLOAD_PELS));
        #endif
    }

}

//-----------------------------------------------------------------------------
/**
    @brief check if all commands of FLR'ed function have completed or discarded

    @param[in]  funId               function Id
    @param[in]  isPfIntr            True: Pysical function
                                    False: Virtual function

    @return     bool                True:complete; False:not complete
**/
//-----------------------------------------------------------------------------
static bool IsCommondComplete(uint32_t funId, bool isPfIntr)
{
    uint32_t funcEnCmdBitmap;
    bool funcEnCmpl = TRUE;

    if(funId >= NUMBER_OF_HW_FUNC)
    {
        return FALSE;
    }

    if (gNvmeIfMgr.adminCmdCnt[funId] != 0)
    {
        funcEnCmpl = FALSE;
    }

    for(uint32_t i = 0; (i < NVME_BITMAP_ENTRY_COUNT) && funcEnCmpl; i++)
    {
        funcEnCmdBitmap = gFuncEnCmdBitmap[funId][i];
        while (funcEnCmdBitmap != 0)
        {
            uint32_t cmdId = 31 - __clz(funcEnCmdBitmap);
            funcEnCmdBitmap &= ~BIT(cmdId);
            cmdId += i * 32;
            if((HalNvme_BsrmIsCiabmSet(cmdId) ||(HalNvme_BsrmIsCabmSet(cmdId))) && (HalNvme_CsrmGetCurrentCommandFid(i) == funId))
            {
                 // D_PRINTF("HalNvme_BsrmIsCiabmSet cmdId:%x, funcEnCmdBitmap\n", cmdId, funcEnCmdBitmap);
                if (gWriteEngineMiss8cWa && (cPcieLinkDownInterrupt == NVMe_GetResetType(funId, cCurrentReset)))
                {
                    //workaround for HW miss report 8c error when datm error fifo full
                    if (HalTimer_GetElapsedTimeMsec(gNvmeIfMgr.startTick) > 500 )
                    {
                        //Debug_Log(cLogHost, cLogInfo, ("Hot reset over 500ms can't finished, cmdId=%x\n", cmdId));
                        HalNvme_ClrPauseSetting(0);
                    }
                }
                funcEnCmpl = FALSE;
                break;
                
  
            }
        }
    }

    return funcEnCmpl;
}

/***********************************************************************************
* *                                                                                *
* Private Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
DRAM_CODE void DeleteAllSq(uint16_t funId)
{
    uint32_t queue = 0;
    uint16_t qCamEntry = 0;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);

    if(funId >= NUMBER_OF_HW_FUNC)
    {
        return;
    }

    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, false);
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif

    //clear all SQ's QC bit for the FLR's funId to disable Arbitor processing and CMDF fetching
    for(queue = 0; queue < numberOfQueue; queue++)
    {
        qCamEntry = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, queue);
        if (qCamEntry != INVALID_CAM_INDEX)
        {
            HalNvme_ControllerDeleteSq(qCamEntry);
        }
    }
}

DRAM_CODE void FlrComplHandling(uint32_t funId, bool isPfIntr)
{
    uint32_t vfFunId = 0;

    if (isPfIntr)
    {
        uint32_t portId = GetPortId(funId);
        HalPcie_SetPfFlrDone(funId, portId);
        //Done function level reset physical function
        if (Pcie_IsSriovEnable() && (funId == 0))
        {
            NvmeDoorBellStrideSize_t nvmeDstrd = Nvme_GetMaxDstrd();
            HalPcie_LinkSetupSriovCap(NUMBER_OF_HW_PCIE_VF, NUMBER_OF_HW_PCIE_VF,NUMBER_OF_SUPPORTED_MSIX_TS,cPciePort0, nvmeDstrd);
        }
        gNvmeIfMgr.vfCompleteCnt = 0;
        HalAxiMonitor_ClrPFunctionUnpause(funId);
    }
    else
    {
        vfFunId = funId - 1; // virtual function Id is 0's based

        if (!(HalApb_GetRevision() >= SOC_REV_B0))
        {
            //Done function level reset visual function
            HalPcie_SetVfFlrDone(funId);
        }
        else
        {
            //B0 FLR enhance
            HalPcie_IrqClrFlrVfIntrStatus(BIT(vfFunId));
            HalPcie_IrqEnFlrVfIntr(true, vfFunId);
        }
        gNvmeIfMgr.vfCompleteCnt |= BIT(vfFunId);
        HalAxiMonitor_ClrVFunctionUnpause(vfFunId);
    }
    //FLR complete, init resettype
    Nvme_InitFuncResetType(funId, cCurrentReset);
}

//-----------------------------------------------------------------------------
/**
   @brief  get flr bitmap from R8 Core

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE void GetFuncEnBitmapAddr(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcAdminStatusEntry = (IpcAdminStatusEntry_t* )pIpcEntry;
    gNvmeIfMgr.funcEnBitmapAddr = CONVERT_TCM_AXI_R8_TO_M7(pIpcAdminStatusEntry->param0);
}

DRAM_CODE bool IsPortResetDone(PciePort_t port)
{
    bool portResetDone = TRUE;
    uint32_t* funcEnMaskOfPort = (port == cPciePort0) ? gFuncEnMaskOfPort0 : gFuncEnMaskOfPort1;
    for(uint32_t index = 0; index < FUNCEN_FLAG_ARRAY_SIZE; index++)
    {
        if(funcEnMaskOfPort[index] & gNvmeIfMgr.funcEnFlag[index])
        {
            portResetDone = FALSE;
        }
    }
    return portResetDone;
}

static void PrintFuncDebugInfo(uint32_t funId)
{
    if (funId < MAX_SUPPORT_FUNCTION)
    {
        Debug_Log(cLogHost, cLogInfo, ("Fid %d total=%d act=%d\n", funId, gNvmeIfMgr.totalCmdCnt[funId], gNvmeIfMgr.activeCmdCnt[funId]));
        NvmeErrorPrintResetDebugInfo();
        NvmeErrorClearResetDebugInfo();
    }
}

static void PrintPortDebugInfo(uint32_t portId)
{
    if (portId < NUMBER_OF_HW_PCIE_PORT)
    {
        Debug_Log(cLogHost, cLogInfo, ("Pid %d total=%d act=%d\n", portId, gNvmeIfMgr.portTotalCmdCnt[portId], gNvmeIfMgr.portActiveCmdCnt[portId]));
        NvmeErrorPrintResetDebugInfo();
        NvmeErrorClearResetDebugInfo();
    }
}

static uint32_t GetPortId(uint32_t funId)
{
    uint32_t portId = cPciePort0;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    if ((pFwCfg->pcieFeatureSelect == cDualPort) && (funId == PCIE_PORT1_PF_FID))
    {
        portId = cPciePort1;
    }
    return portId;
}

uint32_t CleanOneHwll(uint32_t cmdIndex)
{
    int loop = 0;
    uint32_t doCnt = 0;

    while ((HalNvme_HwllGetHtTableEntry(cmdIndex) & 0xFFFF) != 0xFFFF)
    {
        doCnt++;
        HalNvme_HwllClearHwCommand(cmdIndex);
        loop++;
        if (loop >= 500)
        {
            D_PRINTF("zf!%d\n", cmdIndex);
            break;
        }
    }

    return doCnt;
}

void CleanAllHwll(void)
{
    uint32_t cnt = 0;
    while (1)
    {
        for (uint32_t i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
        {
            if (HalNvme_BsrmIsCiabmSet(i))
            {
                if (HalNvme_BsrmIsCabmSet(i))
                {
                    // D_PRINTF("zc%d\n",i);
                    if (rNvmeHwIoCmd[i].dw0.b.RWMODE == 0)
                    {
                        if (rNvmeHwIoCmd[i].dw0.b.RM == cXferHwll)
                        {
                            CleanOneHwll(i);
                        }
                    }
                }
            }
        }
        if (HalNvme_HwllInuseCnt() <= 2)
            break; // 2 is determined by observation
        if (++cnt >= 5)
            break;
        HalCpu_DelayUsec(100);
    }
}
