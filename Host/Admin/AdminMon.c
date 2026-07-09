/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file
//! @brief Engine Core Monitor Service
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrq.h"
#include "HalTimer.h"
#include "HostAdminVar.h"
#include "SharedVarsSoc.h"
#include "AdminProcessorIpc.h"
#include "NvmeAdminCommands.h"
#include "NvmeSramData.h"
#include "HalNvmeController.h"
#include "Kernel.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"

#include "RegPmu.h"
#include "RegNvmeDatm.h"
#include "WarmBootStatistics.h"
#include "DebugDump.h"

#include "HalUart.h"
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

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
void  Admin_DumpIpccInfo(void);
void  Admin_DumpNsInfo(void);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
IDS_CODE
void Admin_DumpIpccInfo(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    Debug_Log(cLogCommon, cLogAllLevels,("[Pp] Dump ipcc info\n"));

    Debug_Log(cLogCommon, cLogAllLevels,("SQ:\n"));
    for (idx = 0; idx < cAdNumOfAllSqId; idx++)
    {
        if (gAdminIpccSqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gAdminIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gAdminIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gAdminIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X unused|%X\n", idx, gAdminIpccSqMgr[idx], gAdminIpccSqMgr[idx]->queueMgr.sq.queueSize, ptrIfEnPtr,gAdminIpccSqMgr[idx]->queueMgr.sq.fwWrPtr, HalIpcc_GetProducerQueueAvailableSize(gAdminIpccSqMgr[idx])));
        }
    }

    Debug_Log(cLogCommon, cLogAllLevels,("CQ:\n"));
    for (idx = 0; idx < cAdNumOfAllCqId; idx++)
    {
        if (gAdminIpccCqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gAdminIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gAdminIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gAdminIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X used|%X\n", idx, gAdminIpccCqMgr[idx], gAdminIpccCqMgr[idx]->queueMgr.cq.queueSize, gAdminIpccCqMgr[idx]->queueMgr.cq.fwRdPtr, ptrIfEnPtr, HalIpcc_GetConsumerQueueAvailableSize(gAdminIpccCqMgr[idx])));
        }
    }

}

DRAM_CODE
void Admin_DumpAdmiInfo(void)
{
    uint8_t i = 0;
    Debug_Log(cLogCommon, cLogInfo,("[ADMI] Dump Admi info\n"));
    Debug_Log(cLogCommon, cLogInfo,("adminCmdCnt : %X\n", gNvmeIfMgr.adminCmdCnt[0]));
    Debug_Log(cLogCommon, cLogInfo,("intCmdId    : %X\n", gNvmeIfMgr.intCmdId[0]));
    Debug_Log(cLogCommon, cLogInfo,("CSTS        : %X\n", rNvmeController.controller[0].CSTS));
    Debug_Log(cLogCommon, cLogInfo,("CC          : %X\n", rNvmeController.controller[0].CC));
    Debug_Log(cLogCommon, cLogInfo,("Mode        : %X\n", smSrsVucInfo.operationMode));
    Debug_Log(cLogCommon, cLogInfo,("Overlap Cnt : %X\n", gAdminIfMgr.adminOverlapCnt));
    Debug_Log(cLogCommon, cLogInfo,("Inflght     : %d\n", gADCmdCnt));
    Debug_Log(cLogCommon, cLogInfo,("perfReqCnt  : %x\n", gAdminIfMgr.perfReqCnt));
    Debug_Log(cLogCommon, cLogInfo,("syncHostReset  : %x\n", gNvmeIfMgr.syncHostReset[0]));
    Debug_Log(cLogCommon, cLogInfo,("funcEnFlag  : %x\n", gNvmeIfMgr.funcEnFlag[0]));

    if (gNvmeIfMgr.adminCmdCnt[0])
    {
        HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[0];
        for (i = 0; i < ADMIN_MAX_INT_CMD_CNT; i++)
        {
            if (gNvmeIfMgr.intCmdId[0] & (1 << i))
            {
                pHostCmd = &gHostAdminCmd[i];
                Debug_Log(cLogCommon, cLogInfo,("Cmd:%1x ADW0:%X ADW10:%X\n", i, pHostCmd->adminCmd.ADW[i], pHostCmd->adminCmd.ADW[10]));
            }
        }
    }

    Debug_Log(cLogMonitor, cLogInfo, ("\n[ITCM] [DTCM] [IDS] [DRAM]\n"));
    DumpAllocatorAo(&itcmAllocatorAo);
    DumpAllocatorAo(&dtcmAllocatorAo);
    DumpAllocatorAo(&IDS_ALLOCATOR);
    DumpAllocatorAo(&DDR_ALLOCATOR);

    Debug_Log(cLogCommon, cLogInfo,("VF En : %X\n", rPciePfX4.statusControl.b.SRIOV_VF_ENABLE));
}

DRAM_CODE
void Admin_DumpNsInfo(void)
{
    uint8_t nsid = 0;

    Debug_Log(cLogCommon, cLogAllLevels,("Total Allocate Ns Cnt:%2x\n",gNvmeIfMgr.NsMgr.allocatedNsCnt));

    Debug_Log(cLogCommon, cLogAllLevels, ("uNVMCap:%04x_%08x tNVMCap:%04x_%08x, Sys uNVMCAP:%04x_%08x\n",
              U64_TO_U32_H(gNvmeIfMgr.NsMgr.uNVMCap), U64_TO_U32_L(gNvmeIfMgr.NsMgr.uNVMCap),
              U64_TO_U32_H(gNvmeIfMgr.NsMgr.tNVMCap), U64_TO_U32_L(gNvmeIfMgr.NsMgr.tNVMCap),
              U64_TO_U32_H(smSysInfoM7->d.NVMeData.d.Namespace.uNVMCAP), U64_TO_U32_L(smSysInfoM7->d.NVMeData.d.Namespace.uNVMCAP)));

    for (nsid = 0; nsid < SUP_NUM_OF_NAMESPACES; nsid++)
    {
        if(gNvmeIfMgr.NsMgr.ns[nsid].Create)
        {
            Debug_Log(cLogCommon, cLogAllLevels,("Namespace:%2x\n", nsid+1));

            NvmeNamespacePreset_t nsPrstInfo = (NvmeNamespacePreset_t)HalNvme_ControllerGetNamespacePreset(nsid);

            Debug_Log(cLogCommon, cLogAllLevels, ("F/W: Attach:%1x, LBAF:%2x, NSZE:%2x_%x, NCAP:%2x_%x, End Laa:%2x_%x, Owner:%x_%x NsAttr:%x\n",
                      gNvmeIfMgr.NsMgr.ns[nsid].Attach,
                      gNvmeIfMgr.NsMgr.ns[nsid].LBAF,
                      ((uint32_t)(gNvmeIfMgr.NsMgr.ns[nsid].NSZE >> 32)),
                      ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsid].NSZE),
                      ((uint32_t)(gNvmeIfMgr.NsMgr.ns[nsid].NCAP >> 32)),
                      ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsid].NCAP),

                      ((uint32_t)(gNvmeIfMgr.NsMgr.ns[nsid].laa_end>> 32)),
                      ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsid].laa_end),
                      ((uint32_t)(gNvmeIfMgr.NsMgr.ns[nsid].Owner >> 32)),
                      ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsid].Owner),
                      gNvmeIfMgr.NsMgr.ns[nsid].NsAttr.all));

            Debug_Log(cLogCommon, cLogAllLevels, ("H/W: LBAF:%2x, RM:%2x, PI:%2x, PIL:%2x, MS:%2x, NSZE:%2x_%x, Owner:%x_%x, BLBAH:%X\n",
                      nsPrstInfo.b.LBAF,
                      nsPrstInfo.b.RM,
                      nsPrstInfo.b.PI,
                      nsPrstInfo.b.PIL,
                      nsPrstInfo.b.MS,
                      ((uint32_t)(rNvmeController.namespaceInfo[nsid].NSZE >> 32)),
                      ((uint32_t)rNvmeController.namespaceInfo[nsid].NSZE),
                      ((uint32_t)(rNvmeController.namespaceInfo[nsid].Owner >> 32)),
                      ((uint32_t)rNvmeController.namespaceInfo[nsid].Owner),
                      ((uint32_t)rNvmeController.namespaceInfo[nsid].BLBAH)));


        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Admin Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
IDS_CODE
void AdminMon_MonHandler(MsgMon_t* pMsg)
{
    // Todo: Use Func Pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcAdminDumpIPCC:
        {
            Admin_DumpIpccInfo();
            break;
        }
        case cIpcOpcAdminDumpInfo:
        {
            Admin_DumpAdmiInfo();
            break;
        }
        case cIpcOpcFwUpdtOTF:
        {
            // FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
            // // Debug_DumpMemU8(HW_IDS_M7_MINI_CODE_ADDR, 0x20);
            // Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)pFwCfg->bootMode);
            // // HalCpu_DisableIrq();
            // HalNvme_FwiaEnable(false);
            // HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHpAd_CqMonCmd], sizeof(MsgMon_t));
            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        case cIpcOpcAdminDumpNsInfo:
        {
            Admin_DumpNsInfo();
            break;
        }
        case cIpcOpcAllPlpExceptionDump:
        {
            if (PLP_CHECK_STATUS(PLP_CHARGE) && (smPlpCoreStat[CPU_FUNC_HOST_MAIN] == FALSE))
            {
                // D_PRINTF("[EXTR] Pull Dump\n");
                #if (PLP_FAIL_FACTOR)
                DebugDump_PlpExDump();
                #endif
                // D_PRINTF("[ADMIN] cIpcOpcAllPlpExceptionDump\n");
                BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
                smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
                END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            }
            break;
        }
        case cIpcOpcAdminUartSwitch:
        {
            Debug_BufferOutCtrl(pMsg->param[0]);
            uartEN = pMsg->param[0];
            break;
        }
        default:
        {
            D_PRINTF("[Admin]OP|%d\n", pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Admin Mon Cmd Handler
**/
//-----------------------------------------------------------------------------
IDS_CODE
void AdminMon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cHpAd_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        AdminMon_MonHandler(pMsg);
    }

    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHpAd_CqMonCmd], sizeof(MsgMon_t));
}
