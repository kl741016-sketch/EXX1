/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "SharedVarsSoc.h"
#include "NvmeSramData.h"
#include "HostProtocol.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeFeatures.h"
#include "NvmeGetLogPage.h"
#include "NvmePmCommands.h"
#include "Telemetry.h"
#include "HalNvmeController.h"
#include "HalNvmeStsm.h"
#include "HalNvmeCreg.h"
#include "HalNvmeQArb.h"
#include "HalCpu.h"

#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"

#include "NvmeSRSVendorCmd.h"
#include "HalTimer.h"
#include "MemIo.h"
#include "AdminProcessorIpc.h"
#include "NamingRule.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareRevision.h"
#include "DeviceProperty.h"
#include "FirmwareImage.h"
#include "Ipc.h"
#include "RegPciePhyTop.h"
#include "SharedVarsSoc.h"
#include "MonCmdMedia.h"
#include "MessageTypes.h"
#include "NvmeSrsHostIF.h"

#include "FirmwareConfig.h"
#include "LutMain.h"
#include "ScreeningParameter.h"
#include "DebugDump.h"
#include "NvmeDirective.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define MAX_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME    (24*60)    ///< The maximum Persistent Event Log Smart Interval time is 24*60 minutes (24hr)
#define MIN_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME    (1)        ///< The minimum Persistent Event Log Smart Interval time is 1 minute

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
#if CO_SUPPORT_SRS_KIOXIA_VUC
static void OnDataTransferDone(void* pCmd);

// Get FE
void SRSVUC_GetBadBlockStatus(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint64_t transferSize);  // LID:E0h  UUID:00h
void SRSVUC_SetEraseCount(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint32_t offset);
void SRSVUC_GetEraseCount(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint64_t transferSize, uint32_t ofst);      // LID:E0h  UUID:01h
void SRSVUC_GetDeviceProperty(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize);  // LID:E1h  UUID:00h
void SRSVUC_ManufacturingInfo(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize, uint64_t logPageOffset);  // LID:E1h  UUID:01h

void SRSVUC_GetDriveStatus(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize);
void SRSVUC_FirmwareInformation(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize);
void SRSVUC_GetDASMonitorData(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode);   // FID:E0h  UUID:A4h

// Set FD
void SRSVUC_EnterVUCMode(void* pCmd);                                               // FID:E0h  UUID:00h
void SRSVUC_RegisterBadBlock(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint32_t offset, uint32_t numDword);               // FID:E0h  UUID:04h
void SRSVUC_ChangePercentageUsedValue(uint16_t functionCode);                       // FID:E0h  UUID:05h
Error_t SRSVUC_PatrolCycleTime(HostAdminCmdCtx_t* pHostCmd,  uint8_t mode, uint16_t transferSize); // FID:E0h  UUID:06h
void SRSVUC_PersLogSmartIntTime(HostAdminCmdCtx_t* pHostCmd);                       // FID:E0h  UUID:07h
void SRSVUC_FakeTemparatureStart(void);                                             // FID:E0h  UUID:08h
void SRSVUC_FakeTemparatureChange(void);                                            // FID:E0h  UUID:09h
void SRSVUC_FakeTemparatureStop(void);                                              // FID:E0h  UUID:0Ah
void SRSVUC_PlpCapacitorDiagnosis(void);                                            // FID:E0h  UUID:A0h
void SRSVUC_EraseDumpData(void);                                                    // FID:E0h  UUID:A1h
void SRSVUC_ManufacturingMode(HostAdminCmdCtx_t* pHostCmd);                         // FID:E0h  UUID:A2h
void SRSVUC_SetWLLIntervalTime(void* pBuf);                                         // FID:E0h  UUID:A3h
void SRSVUC_WriteMFGData(HostAdminCmdCtx_t* pHostCmd, void* pSrsBuffer);            // FID:E1h  UUID:00h
void SRSVUC_RootPointerClear(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode);   // FID:E1h  UUID:01h
void SRSVUC_SetPhyNandAccessParameter(uint16_t functionCode);
void SRSVUC_PhyNandAccess(HostAdminCmdCtx_t* pHostCmd,uint32_t mode, uint64_t transferSize);
void SRSVUC_DASBlinkingMonitor(uint16_t functionCode, void* pBuf);
void SRSVUC_PlpPatrolCycletime(void);
#endif //CO_SUPPORT_SRS_KIOXIA_VUC

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
Set_Parameter_Physical_NAND_t *pSetParameterData   = NULL;
Set_Parameter_Analyze_NAND_t  *pSetAnalyzeParaData = NULL;
//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
extern NvmeSmartLutLog_t gAdminNvmelutlog;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern Error_t Send_Smart_Ipcc(uint8_t smart_option, uint8_t rae);
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void SRSVendorCmdInit(void)
{
    smSrsVucInfo.vendorCmdMode       = cLevel_0;
    smSrsVucInfo.passwordFailCnt     = 0;

    smSrsVucInfo.availableSpareSize  = 100;    // ?  100% drive capacity + 0% OP
    smSrsVucInfo.hostOrDriveDecide   = 1;      // ?  0:Host, 1:Drive

    smSrsVucInfo.patrolCycleTime[0]  =  3600;  // Max Erase count 1501
    smSrsVucInfo.patrolCycleTime[1]  = 21600;  // Max Erase count 1001 ~ 1500
    smSrsVucInfo.patrolCycleTime[2]  = 43200;  // Max Erase count 501 ~1000
    smSrsVucInfo.patrolCycleTime[3]  = 86400;  // Max Erase count 0 ~ 500

    //if (!SYSINFO->d.LogInfo.d.LogSmart.persLogSmartIntTime)
    {
        SYSINFO->d.LogInfo.d.LogSmart.persLogSmartIntTime = MAX_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME;// time unit : minute
    }
    smSrsVucInfo.persLogSmartIntTime = SYSINFO->d.LogInfo.d.LogSmart.persLogSmartIntTime;
    smSrsVucInfo.temperature         = SYSINFO->d.MiscData.d.thmlInfo.thmlVucFakeTemp;
    smSrsVucInfo.fakeTempStart       = SYSINFO->d.MiscData.d.thmlInfo.thmlVucFakeTempStart;
    smSrsVucInfo.refresh             = 0;      // 0:disabled, 1:enabled
    smSrsVucInfo.plpCapacitorDiag    = 0;
    smSrsVucInfo.backEndState        = cBE_Active;
    smSrsVucInfo.backendBusyCnt      = 0;
    smSrsVucInfo.badBlockQuanity     = 0;
    smSrsVucInfo.currSLCbufferMode   = 0;

    smSrsVucInfo.operationMode       = (smDebugFeature.FAMode)? ADMIN_MODE:RW_MODE; //SYSINFO->d.NVMeData.d.SrsVUC.FAmode;
}
#if CO_SUPPORT_SRS_KIOXIA_VUC
//-----------------------------------------------------------------------------
/**
    @brief Setup NVMe Vendor specific command - Admin 0xFC

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_KicVucNoData(HostAdminCmdCtx_t* pHostCmd)
{
    TimerTick_t      tick;
    VscAdminCommand_t* pVscCdb = REINTERPRET_CAST(VscAdminCommand_t *, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s ACS:%2x, action:%2x, function:%4x, NUMD:%x, OFST:%x, mode:%2x\n", "VUC_NoData_FC",
        pVscCdb->ActionCodeSub, pVscCdb->ActionCodeMain, pVscCdb->FunctionCode, pVscCdb->NUMD, pVscCdb->OFST, smSrsVucInfo.vendorCmdMode));

    if ((pVscCdb->NUMD != 0) || (pVscCdb->OFST != 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pVscCdb->ActionCodeMain == cVUCMode)
    {
        if (pVscCdb->FunctionCode <= cLevel_2)
        {
            smSrsVucInfo.vendorCmdMode = pVscCdb->FunctionCode;
        }
        else
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pVscCdb->ActionCodeSub != 1)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (smSrsVucInfo.vendorCmdMode != cLevel_2)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch(pVscCdb->ActionCodeMain)
    {

        case cDisableFWCompatibility:
            if (!pVscCdb->FunctionCode)
            {
                Debug_Log(cLogNvme, cLogInfo,("cSkipFWVersionCheck\n"));
                smSrsVucInfo.skipFwVerChk = TRUE;
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cFakeTemparatureStart:
            if (!pVscCdb->FunctionCode)
            {
                Debug_Log(cLogNvme, cLogInfo,("cFakeTemparatureStart\n"));
                SRSVUC_FakeTemparatureStart();
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cFakeTemparatureStop:
            if (!pVscCdb->FunctionCode)
            {
                Debug_Log(cLogNvme, cLogInfo,("cFakeTemparatureStop\n"));
                SRSVUC_FakeTemparatureStop();
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cRefreshFeatureControl:
            if (pVscCdb->FunctionCode < 2)
            {
                Debug_Log(cLogNvme, cLogInfo,("cRefreshFeatureControl\n"));
                smSrsVucInfo.refresh = pVscCdb->FunctionCode;
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cBEControl:
            if (pVscCdb->FunctionCode < 2)
            {
                if ((pVscCdb->FunctionCode == 0) && (smSrsVucInfo.backEndState == cBE_Active))
                {
                    tick = HalTimer_ReadGlobalTimerTick();
                    smSrsVucInfo.backEndState   = cBE_Standby;
                    smSrsVucInfo.backendBusyCnt = BE_CPU_NUM;
                    while (smSrsVucInfo.backendBusyCnt/* && GC*/)
                    {
                        if(HalTimer_GetElapsedTimesec(tick) > 10)
                        {
                            Debug_Log(cLogNvme, cLogInfo,("BE Control Change Time out!\n"));
                            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                            break;
                        }
                    }
                    Debug_Log(cLogNvme, cLogInfo,("BeStbMode\n"));
                }
                else if((pVscCdb->FunctionCode == 1) && (smSrsVucInfo.backEndState == cBE_Standby))
                {
                    Debug_Log(cLogNvme, cLogInfo,("BeActMode\n"));
                    smSrsVucInfo.backEndState = cBE_Active;
                }
                else
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cPLPCapacitorDiagnosis:
            if (!pVscCdb->FunctionCode)
            {
                smSrsVucInfo.plpCapacitorDiag = 1;
                SRSVUC_PlpCapacitorDiagnosis();
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cEraseDumpData:
            if (pVscCdb->ActionCodeSub == 0x01)
            {
                SRSVUC_EraseDumpData();
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cManufacturingMode:
            if (!pVscCdb->FunctionCode)
            {
                SRSVUC_ManufacturingMode(pHostCmd);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cRootPointerClear:
            if ((pVscCdb->FunctionCode==0) || (pVscCdb->FunctionCode==1) || (pVscCdb->FunctionCode==0x100))
                SRSVUC_RootPointerClear(pHostCmd, pVscCdb->FunctionCode);
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }


}

//-----------------------------------------------------------------------------
/**
    @brief Setup NVMe Vendor specific command - Admin 0xFD

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_KicVucH2D(HostAdminCmdCtx_t* pHostCmd)
{
    VscAdminCommand_t* pVscCdb;
    uint64_t           transferSize = 0;
    uint64_t           logPageOffset;

    pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());


    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s ACS:%2x, action:%2x, function:%4x, NUMD:%x, OFST:%x, mode:%2x\n", "VUC_H2D_FD",
        pVscCdb->ActionCodeSub, pVscCdb->ActionCodeMain, pVscCdb->FunctionCode, pVscCdb->NUMD, pVscCdb->OFST, smSrsVucInfo.vendorCmdMode));


    if ((pVscCdb->ActionCodeMain == cNandSetParameter) || (pVscCdb->ActionCodeMain == cAnalyzeNand))
    {
        if (smSrsVucInfo.vendorCmdMode == cLevel_0)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        if ((pVscCdb->ActionCodeSub != 3))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
    else
    {
        if (smSrsVucInfo.vendorCmdMode != cLevel_2)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        if ((pVscCdb->ActionCodeSub != 1))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if (((pVscCdb->OFST != 0)) && ((pVscCdb->ActionCodeMain != cRegisterBadBlock) && (pVscCdb->ActionCodeMain != cEraseCount)))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    transferSize = ((uint64_t)pVscCdb->NUMD + 1) * sizeof(uint32_t);

    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    pHostCmd->ctx.attr.b.xferDir = cXferH2d;

    switch(pVscCdb->ActionCodeMain)
    {
        case cRegisterBadBlock:
            if (pVscCdb->FunctionCode >= 2)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cChangePercentage:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cPatrolCycleTime:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cPersLogSmartIntTime:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cFakeTemparatureChange:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cWriteMFGdata:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cNandSetParameter:
            if (smSrsVucInfo.backEndState != cBE_Standby)
            {
                Debug_Log(cLogNvme, cLogDebug,("Back End State do not standby!!\n"));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cNandAccessData:
            if (smSrsVucInfo.backEndState != cBE_Standby)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

        case cEraseCount:
            break;
        case cSetWLLIntervalTime:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cDASBlinkingMonitor:
            if ((pVscCdb->FunctionCode >= 2) || (transferSize != 512)) // 0 for count mode, 1 for time mode (Unrelated to cLevel)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case cPlpPatrolCycleTime:
            if ((pVscCdb->FunctionCode != 0) || (transferSize != 512))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, gAdminCmdResMgr.pAdminXferBuff, transferSize, cNoAutoFreeBuffer, &OnDataTransferDone);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Execute NVMe Vendor specific command - Admin 0xFE

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_KicVucD2H(HostAdminCmdCtx_t* pHostCmd)
{
    VscAdminCommand_t* pVscCdb;
    uint64_t           transferSize = 0;
    uint64_t           logPageOffset;
    uint8_t i;
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());


    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s ACS:%2x, action:%2x, function:%4x, NUMD:%x, OFST:%x, mode:%2x\n", "VUC_D2H_FE",
        pVscCdb->ActionCodeSub, pVscCdb->ActionCodeMain, pVscCdb->FunctionCode, pVscCdb->NUMD, pVscCdb->OFST, smSrsVucInfo.vendorCmdMode));


    transferSize = ((uint64_t)pVscCdb->NUMD + 1) * sizeof(uint32_t);

    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pVscCdb->ActionCodeSub))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (smSrsVucInfo.vendorCmdMode == cLevel_0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch (pVscCdb->ActionCodeMain)
    {
/* VUC 0.4.0 not support
        case cSLCBufferControl:
            *(U16 *)(pSrsBuffer) = smSrsVucInfo.currSLCbufferMode;
            break;
*/
        case cRegisterBadBlock:
            {
                // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFC -9 0x10000
                // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFE -4 0x7f -9 0xFFFF0400
                *(U16 *)(pSrsBuffer) = smSrsVucInfo.badBlockQuanity;
                Debug_Log(cLogNvme, cLogInfo,("[CMD ] badBlockQuanity|%2d pSrsBuffer|%2d\n", smSrsVucInfo.badBlockQuanity, *(U16 *)pSrsBuffer));
            }
            break;
        case cPatrolCycleTime:
            if (pVscCdb->FunctionCode == 0xFFFF)
            {
                SRSVUC_PatrolCycleTime(pHostCmd, 1, transferSize);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
/* VUC 0.4.0 not support
        case cPersLogSmartIntTime:
            *(U32 *)(pSrsBuffer) = smSrsVucInfo.persLogSmartIntTime;
            break;
*/
        case cRefreshFeatureControl:
            *(U16 *)(pSrsBuffer) = smSrsVucInfo.refresh;
            break;

        case cNandAccessData:
            if(pVscCdb->ActionCodeSub == 0)
            {
                SRSVUC_PhyNandAccess(pHostCmd,pVscCdb->FunctionCode,transferSize);
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

        case cDriveStatus:
            if ((transferSize == 512) && (pVscCdb->OFST == 0) && (pVscCdb->FunctionCode == 0xFFFF))
                SRSVUC_GetDriveStatus(pHostCmd,transferSize);
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
/*  VUC 0.4.0 not support
        case cGetBadBlockStatus:
            if (pVscCdb->OFST >= 0)
                SRSVUC_GetBadBlockStatus(pHostCmd, pVscCdb->FunctionCode, (uint64_t)transferSize);
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
*/
        case cEraseCount:
            SRSVUC_GetEraseCount(pHostCmd, pVscCdb->FunctionCode, transferSize, pVscCdb->OFST);
            break;
        case cGetDeviceProperty:
            if (pVscCdb->FunctionCode == 0xFFFF)  //ofst=0 numd= 1408
            {
                if ((transferSize == 5632) && (pVscCdb->OFST == 0))
			    {
                    SRSVUC_GetDeviceProperty(pHostCmd, transferSize);
				}
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cGetManufacturingInfo://transferSize should be 761856 byte
            if (pVscCdb->FunctionCode == 0xFFFF)
            {
                SRSVUC_ManufacturingInfo(pHostCmd, transferSize, pVscCdb->OFST);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cDASBlinkingMonitor:
            if ((pVscCdb->FunctionCode == 0xFFFF) && (pVscCdb->NUMD == 127) && (pVscCdb->OFST == 0))
            {
                SRSVUC_GetDASMonitorData(pHostCmd, transferSize);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    Called when the data transfer completed.

    @param[in ] pHostCmd  the command
**/
//-----------------------------------------------------------------------------
static void OnDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    VscAdminCommand_t *pVscCdb = REINTERPRET_CAST(VscAdminCommand_t *, NvmeCmd_GetAdminCmdPointer());

    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    uint16_t i;

    if (pHostCmd->ctx.error)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch(pVscCdb->ActionCodeMain)
    {
        case cRegisterBadBlock:
            SRSVUC_RegisterBadBlock(pHostCmd, pVscCdb->FunctionCode, pVscCdb->OFST, (pVscCdb->NUMD + 1));
            break;
        case cChangePercentage:
            SRSVUC_ChangePercentageUsedValue(pVscCdb->FunctionCode);
            break;
        case cPatrolCycleTime:
            if (SRSVUC_PatrolCycleTime(pHostCmd, 0, 0))
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cPersLogSmartIntTime:
            SRSVUC_PersLogSmartIntTime(pHostCmd);
            break;
        case cFakeTemparatureChange:
            SRSVUC_FakeTemparatureChange();
            break;
        case cWriteMFGdata:
            SRSVUC_WriteMFGData(pHostCmd, pSrsBuffer);
            break;
        case cNandSetParameter:
            if(smSrsVucInfo.backEndState == cBE_Standby)
            {
                SRSVUC_SetPhyNandAccessParameter(pVscCdb->FunctionCode);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cEraseCount:
            SRSVUC_SetEraseCount(pHostCmd, pVscCdb->FunctionCode, pVscCdb->OFST);
            break;
        case cNandAccessData:
            if ((pSetParameterData != NULL) && (pVscCdb->ActionCodeSub == 1))
            {
                SRSVUC_PhyNandAccess(0,pVscCdb->FunctionCode,0);
            }
            else
            {
                Debug_Log(cLogCommon, cLogInfo, ("Set Parameter Data is NULL !\n"));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

        case cSetWLLIntervalTime:
            if (pVscCdb->ActionCodeSub == 0x01)
            {
                #if (WORKLOADLOG_ENABLE == TRUE)
                SRSVUC_SetWLLIntervalTime(pSrsBuffer);
                #endif
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cDASBlinkingMonitor:
            if(pVscCdb->ActionCodeSub == 0x01)
            {
                SRSVUC_DASBlinkingMonitor(pVscCdb->FunctionCode, pSrsBuffer);
            }
            else
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        case cPlpPatrolCycleTime:
            SRSVUC_PlpPatrolCycletime();
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Get Bad Block Status     (LID:E0h  UUID:00h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_GetBadBlockStatus(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint64_t transferSize)
{

    if (functionCode == 0x0000)
    {

    }
    else if (functionCode == 0xFFFF)
    {

    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Get Erase Count     (LID:E0h  UUID:01h)
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_SetEraseCount(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint32_t offset)
{
    if (functionCode == 0x0100) // with 512 bytes data transfer
    {
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFC -9 0x20000
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFD -4 0x10000 -5 0x0 -9 0x01004101 -i /home/jason/Desktop/vucSet.bin -l 0x40000 -w // 65536 count

        Error_t result = cEcNoError;
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
        void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
        uint8_t* testBuffer = gAdminCmdResMgr.pAdminXferBuff;
        uint8_t cnt = 0;

        ipcAdminCmdEntry.opCode             = cLutOpVuc;
        ipcAdminCmdEntry.hostCmdId          = pHostCmd->intCmdId;
        ipcAdminCmdEntry.internal.buffer    = ((void*)(pSrsBuffer) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);
        ipcAdminCmdEntry.internal.offset    = offset;
        ipcAdminCmdEntry.internal.reqSubOpc = HOST2LUT_SETERASE;

        Debug_Log(cLogNvme, cLogInfo, ("[ADMI] setEC: bufA|0x%8x hCmdId|%d convertAddr|0x%8x \n",
            pSrsBuffer, pHostCmd->intCmdId, ipcAdminCmdEntry.internal.buffer ));

        // send Msg
        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        if (result != cEcNoError)
        {
            return;
        }
        cnt++;

        // receive Msg
        IpcAdminStatusEntry_t* pEntry;
        while (cnt)
        {
            pEntry = (IpcAdminStatusEntry_t*) HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
            if (pEntry != NULL)
            {
                cnt--;
            }
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    }
    else if ((functionCode >= 0x0101) && (functionCode <= 0xFFFE)) // reserved, Refer to NOTES (*2)
    {

    }
    else if ((functionCode >= 0x0000) && (functionCode <= 0x00FF)) // Refer to NOTES (*1)
    {

    }
    else if (functionCode == 0xFFFF) // Reserved
    {

    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
}

DRAM_CODE void SRSVUC_GetEraseCount(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint64_t transferSize, uint32_t offset)
{
    if (functionCode == 0x0100) // Return all Erase Count table
    {
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFC -9 0x10000
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFE -4 0x10000 -9 0x01004100
        Error_t result = cEcNoError;
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
        void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
        uint8_t cnt = 0;

        MEM_CLR(pSrsBuffer, transferSize); // max = 256kB

        ipcAdminCmdEntry.opCode             = cLutOpVuc;
        ipcAdminCmdEntry.hostCmdId          = pHostCmd->intCmdId;
        ipcAdminCmdEntry.internal.buffer    = ((void*)(pSrsBuffer) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);
        ipcAdminCmdEntry.internal.offset    = offset;
        ipcAdminCmdEntry.internal.reqSubOpc = HOST2LUT_GETERASE;

        Debug_Log(cLogNvme, cLogInfo, ("[ADMI] getEC: bufA|0x%8x hCmdId|%d convertAddr|0x%8x \n",
            pSrsBuffer, pHostCmd->intCmdId, ipcAdminCmdEntry.internal.buffer ));

        // send Msg
        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        if (result != cEcNoError)
        {
            return;
        }
        cnt++;

        // receive Msg
        IpcAdminStatusEntry_t* pEntry;
        while (cnt)
        {
            pEntry = (IpcAdminStatusEntry_t*) HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
            if (pEntry != NULL)
            {
                cnt--;
            }
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    }
    else if (functionCode == 0x0000) // Refer to NOTES (*1)
    {

    }
    else if (functionCode == 0xFFFF) // Refer to NOTES (*1)
    {

    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Get Device Property     (LID:E1h  UUID:00h)
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_GetDeviceProperty(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    FW_Property_Fleld_t*  FW_Property_Fleld = pSrsBuffer + 0x1400;  // shift 5120 byte
    uint64_t logPageOffset;
    DeviceProperty_t* pDeviceproperty;

    MEM_CLR(pSrsBuffer, (5*1024 + 512));

    pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR; // Access fix DeviceProperty M7 DRAM address
    MEM_COPY((uint32_t*)pSrsBuffer, (uint32_t*)pDeviceproperty, sizeof(DeviceProperty_t));
    // D_PRINTF("SRIS|%x SSC|%x\n", pDeviceproperty->productInfo.SRIS, pDeviceproperty->productInfo.SSC);

    MEM_COPY(FW_Property_Fleld->In_Revision, SSSTcModelName, sizeof(FW_Property_Fleld->In_Revision));
    MEM_COPY(FW_Property_Fleld->Ex_Revision, FW_REVISION, sizeof(FW_Property_Fleld->Ex_Revision));
    MEM_COPY(&FW_Property_Fleld->FW_Data, &Firmware_ID.Struct_info, sizeof(FW_Property_Fleld->FW_Data));
    MEM_COPY(&FW_Property_Fleld->FW_Customize, &Firmware_ID.Costomize, sizeof(FW_Property_Fleld->FW_Customize));
    MEM_COPY(&FW_Property_Fleld->FW_Hardware, &Firmware_ID.Hardware, sizeof(FW_Property_Fleld->FW_Hardware));
    MEM_COPY(&FW_Property_Fleld->FW_Major, &Firmware_ID.Major_version, sizeof(FW_Property_Fleld->FW_Major));
    MEM_COPY(&FW_Property_Fleld->FW_Minor, &Firmware_ID.Minor_version, sizeof(FW_Property_Fleld->FW_Minor));

    MEM_SET(FW_Property_Fleld->FW_Reserved, 0x00, sizeof(FW_Property_Fleld->FW_Data));

    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Manufacturing Cpl
**/
//-----------------------------------------------------------------------------
void SRSVUC_ManuFacturCpl(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    HostAdminCmdCtx_t *pHostCmd = (HostAdminCmdCtx_t*)pIpcStsEntry->param1;
    //NvmeAdminGetLogPageSRSCommand_t* pAdminCmdCdb = (NvmeAdminGetLogPageSRSCommand_t*)pHostCmd->adminCmd.ADW;
    uint32_t transferSize = pIpcStsEntry->param2;;

    if (pIpcStsEntry->param0)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
    }
    else
    {
        HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Manufacturing Info     (LID:E1h  UUID:01h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_ManufacturingInfo(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize, uint64_t logPageOffset)
{
    Manufacturing_Information_t* pMafBuffer;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    S8 tmp[sizeof(pMafBuffer->Model_Version)] = "1R";
    gDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    if ((transferSize % 0x3000) || (logPageOffset != 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    MEM_CLR(pSrsBuffer, transferSize);
    pMafBuffer = DDR_AllocBuffer("ManufacturingInfo" , sizeof(Manufacturing_Information_t), 8);
    MEM_CLR(pMafBuffer,ALIGN_CEIL(sizeof(Manufacturing_Information_t),8));

    pMafBuffer->Signature[0] = 0x80193B00;
    pMafBuffer->Signature[1] = 0x60085020;
    pMafBuffer->Signature[2] = 0xCB2A073E;
    pMafBuffer->Signature[3] = 0x11435505;
    pMafBuffer->DeviceProperty_Version = gDeviceproperty->signature.devicePropertyVersion;

    if(gNfInfo.numDie == 256) pMafBuffer->NAND_Capacity = 16;
    else if(gNfInfo.numDie == 128)pMafBuffer->NAND_Capacity = 8;
    else pMafBuffer->NAND_Capacity = 4;

    MEM_COPY(pMafBuffer->Model_Version,&tmp,sizeof(pMafBuffer->Model_Version));
    MEM_COPY(pMafBuffer->BadBlockTable,&SYSINFO->d.PList2.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));

    if ((HalSflash_Read(deviceId, (void*)pMafBuffer->Screening_Log_Information, SFH_LF_BYTE, sizeof(Log_Format_t), pSfDevices ) != cEcNoError))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Read Screening Log Information Fail!\n"));
        // error code?
    }

    MEM_COPY((void*)pSrsBuffer, (void*)pMafBuffer, sizeof(Manufacturing_Information_t));
    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);

    // if (pHostCmd->ctx.error == cEcNoError)
    // {
    //     Error_t result = cEcNoError;
    //     IpcAdminCmdEntry_t ipcAdminCmdEntry;

    //     MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
    //     ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    //     {
    //         .internalOnly = 1,
    //         .pCallBack    = SRSVUC_ManuFacturCpl,
    //         .internal.opc = cIpcOpcBeManufacturInfo,
    //         .internal.buffer = ((void*)pSrsBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR),
    //         .internal.size = (uint32_t)transferSize,
    //         .internal.offset = logPageOffset,
    //         .internal.vuentry = (void*)&pHostCmd->ctx.entry
    //     };

    //     result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    //     pHostCmd->ctx.attr.b.overlapped = true;
    // }

}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - RegisterBadBlock     (FID:E0h  UUID:04h)
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_RegisterBadBlock(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode, uint32_t offset, uint32_t numDword) // setBadBlock
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    uint32_t overProvision = 0;
    uint16_t i;

    if (functionCode == 1) // Register specific Bad Block
    {
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
        IpcAdminStatusEntry_t* pEntry;
        Error_t result = cEcNoError;
        uint8_t cnt = 0;
        rNvmeController.controller[0].CSTS.b.PP = 1;

        // send Msg to Lut (check gStopBgTrim)
        ipcAdminCmdEntry.opCode             = cLutOpVuc;
        ipcAdminCmdEntry.hostCmdId          = pHostCmd->intCmdId;
        ipcAdminCmdEntry.internal.reqSubOpc = HOST2LUT_SETBADBLOCK;

        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        if (result != cEcNoError)
        {
            return;
        }
        cnt++;
        while (cnt) // receive Msg from Lut
        {
            pEntry = (IpcAdminStatusEntry_t*) HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
            if (pEntry != NULL)
            {
                cnt--;
            }
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cLut2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
        // Debug_Log(cLogNvme, cLogInfo, ("[ADMI] Lut Trim checked!\n"));

        // send Msg to Buf (check gc and set Bad Block)
        MEM_CLR(&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
        ASSERT(numDword < 2048); // max BAD_BLOCK_CNT = 2048;
        // void* pSrsBuffer    = gAdminCmdResMgr.pAdminXferBuff;
        // uint8_t* testBuffer = gAdminCmdResMgr.pAdminXferBuff;

        ipcAdminCmdEntry.opCode             = cBufferOpVUC;
        ipcAdminCmdEntry.hostCmdId          = pHostCmd->intCmdId;
        ipcAdminCmdEntry.internal.buffer    = ((void*)(pSrsBuffer) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);
        ipcAdminCmdEntry.internal.size      = numDword;
        ipcAdminCmdEntry.internal.reqSubOpc = HOST2BUFF_SETBADBLOCK;

        result = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        if (result != cEcNoError)
        {
            return;
        }
        cnt++;
        while (cnt) // receive Msg from Buf
        {
            pEntry = (IpcAdminStatusEntry_t*) HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cBuf2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
            if (pEntry != NULL)
            {
                cnt--;
            }
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cBuf2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
        // Debug_Log(cLogNvme, cLogInfo, ("[ADMI] Buf Gc checked and set Bad Block done!\n"));

        // use switch mode to rebuild
        smBadBlkInj     = TRUE;
        pHostCmd->ctx.attr.b.xferEoC = cXferEocManual;
        SendDirective2Hp(pHostCmd, false);
        // Debug_Log(cLogNvme, cLogInfo, ("[ADMI] setOneBB: Ad2Hp\n"));
    }

    #if 0
    if (functionCode == 0) // Register Bad Block
    {
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFC -9 0x20000
        // sudo nvme admin-passthru /dev/nvme0n1 -o 0xFD -4 0x80 -5 0x0 -9 0x00000401

        //if (*(U8 *)(pSrsBuffer) <= 150)
        {
            smSrsVucInfo.availableSpareSize = *(U8 *)(pSrsBuffer);
            smSrsVucInfo.hostOrDriveDecide  = 0;
        }

        if (smSrsVucInfo.hostOrDriveDecide == 0)
        {
            // 0 by Host, ignore Spare Size, getLogPage to know and then set bad block
        }
        else if (smSrsVucInfo.hostOrDriveDecide == 1)
        {
            // 1 by Drive, change Available Spare Size for error injection
            // overProvision = ((U64_TO_U32_H(capSize) - U64_TO_U32_H(smHostCapSize)) * 100) / U64_TO_U32_H(smHostCapSize);
            // D_PRINTF("[RU  ] CAPSIZE HOST.NAND|%x%x.%x%x OP|%3d\n",
            //     U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize), overProvision);
        }
        // Debug_Log(cLogNvme, cLogInfo, ("[ADMI] setAllBB: buff|0x%8x\n", pSrsBuffer));
    }
    #endif
}
//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Change Percentage Used Value     (FID:E0h  UUID:05h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_ChangePercentageUsedValue(uint16_t functionCode)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    gAdminNvmelutlog.VUC_PercentageUsedValue = *(U8 *)(pSrsBuffer);
    gAdminNvmelutlog.VUC_ChangePercentage_Set = TRUE;
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - PatrolCycleTime     (FID:E0h  UUID:06h)
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SRSVUC_PatrolCycleTime(HostAdminCmdCtx_t* pHostCmd, uint8_t mode, uint16_t transferSize)
{
    Error_t error = cEcNoError;

    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    uint8_t cmplt = FALSE; ///< Use for Sync BE process done
    IpcAdminStatusEntry_t* pEntry = NULL;
    uint32_t *pBuffer = NULL;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    MsgLUT_t pMsg;

    MEM_CLR(pSrsBuffer, transferSize);
    // M7 core to R8 core memory addr need to transfer
    pBuffer = (uint32_t *)((uint32_t)HalCpu_GetAxiAddr((uint32_t)pSrsBuffer));
    smAdminLogPageStartAddr = (uint32_t)pBuffer;

    if (mode == 0)
    {
        for (uint8_t idx = 0; idx < 4; idx++)
        {
            smSrsVucInfo.patrolCycleTime[idx] = *(U32 *)(pSrsBuffer + idx);
            Debug_Log(cLogNvme, cLogInfo,("[ADMI] patrolCycleTime=%X\n", smSrsVucInfo.patrolCycleTime[idx]));
        }

        pMsg.hdr.b.opCode = cLutOpPatrolCycle;
        pMsg.debug        = 0;
        pMsg.Offest_L     = smSrsVucInfo.patrolCycleTime[0];
        pMsg.Offest_U     = 0;
        pMsg.XferSize     = 0;
        pMsg.hostCmdId    = pHostCmd->intCmdId;
        pMsg.pCallBack    = NULL; // (IpcCallback_t)(&NvmeCmd_LutDoneMsg);
        MEM_COPY(&ipcAdminCmdEntry, &pMsg, sizeof(MsgLUT_t));
    }
    else if (mode == 1)
    {
        gNvmeLutInform.xferSize = transferSize;
        gNvmeLutInform.Ctx_address = pHostCmd; ///<　Use in NvmeCmd_LutDoneMsg
        // Debug_Log(cLogNvme, cLogInfo, ("Size|%d\n", transferSize));

        ADMIN_OVERLAP_REQ();
        pHostCmd->ctx.attr.b.overlapped |= TRUE;

        pMsg.hdr.b.opCode = cLutOpPatrolCycle;
        pMsg.debug        = 1;
        pMsg.Offest_L     = 0;
        pMsg.Offest_U     = 0;
        pMsg.XferSize     = 0;
        pMsg.hostCmdId    = pHostCmd->intCmdId;
        pMsg.pCallBack    = (IpcCallback_t)(&NvmeCmd_LutDoneMsg);
        MEM_COPY(&ipcAdminCmdEntry, &pMsg, sizeof(MsgLUT_t));
    }

    ///< Send Ipcc to LUT
    error = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    if(error != cEcNoError)
        Debug_Log(cLogHost, cLogAllLevels, ("Nand Access Error result:%d\n", error));

    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - SRSVUC_PersLogSmartIntTime     (FID:E0h  UUID:07h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_PersLogSmartIntTime(HostAdminCmdCtx_t* pHostCmd)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    NvmeSdb_t* pNvmeAdminCmdStatus = &pHostCmd->sdb;
    uint32_t intTime = *(U32 *)(pSrsBuffer);

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] persLogSmartIntTime=%X\n", intTime ));

    // Check the FW-defined limitation on the range(s) of the interval time
    if ((!intTime) || ((intTime >= MIN_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME) && (intTime <= MAX_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME)))
    {
        if (!intTime) //If 0 is set as the interval time, FW shall inactivate the interval time
        {
            smSrsVucInfo.persLogSmartIntTime = MAX_SRSVUC_PERS_LOG_SMART_INTERVAL_TIME;
        }
        else
        {
            smSrsVucInfo.persLogSmartIntTime = intTime;
        }
        SYSINFO->d.LogInfo.d.LogSmart.persLogSmartIntTime = smSrsVucInfo.persLogSmartIntTime;
    }
    else
    {
        pNvmeAdminCmdStatus->DW0 = 1; //0:sucdess,1:Interval time is out of range
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - FakeTemparatureChange     (FID:E0h  UUID:08h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_FakeTemparatureStart(void)
{
    smSrsVucInfo.fakeTempStart = 1;
    SYSINFO->d.MiscData.d.thmlInfo.thmlVucFakeTempStart = 1;
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - FakeTemparatureChange     (FID:E0h  UUID:09h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_FakeTemparatureChange(void)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    smSrsVucInfo.temperature                       = *(S8 *)(pSrsBuffer);
    SYSINFO->d.MiscData.d.thmlInfo.thmlVucFakeTemp = smSrsVucInfo.temperature;
    Debug_Log(cLogNvme, cLogInfo,("[ADMI] FakeTemperature=%X\n", smSrsVucInfo.temperature));
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - FakeTemparatureChange     (FID:E0h  UUID:0Ah)
**/
//-----------------------------------------------------------------------------
void SRSVUC_FakeTemparatureStop(void)
{
    smSrsVucInfo.fakeTempStart = 0;
    SYSINFO->d.MiscData.d.thmlInfo.thmlVucFakeTempStart = 0;
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - PlpCapacitorDiagnosis     (FID:E0h  UUID:A0h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_PlpCapacitorDiagnosis(void)
{
#if (_PLP_ == PLP_INT)
    Error_t error = cEcNoError;
    MsgVsc_t vendorCmd;
    IpcAdminStatusEntry_t* pEntry;
    IpcAdminCmdEntry_t msg;

    MEM_CLR(&vendorCmd, sizeof(MsgVsc_t));
    vendorCmd.hdr.b.opCode = cSfnVscPLP;    // used in Extra
    vendorCmd.subOpCode    = cVscSRSPLP;

    Debug_Log(cLogNvme, cLogInfo,("[ADMN] Plp Diagnosis\n"));

    // send IPCC to Core Extra
    do
    {
        pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
    } while (pEntry == NULL);
    Mrvl_MemCopyU32((void*)pEntry, (uint32_t*)&vendorCmd, sizeof(MsgSync_t) / 4);
    HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
#endif
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Erase Dump Data     (FID:E0h  UUID:A1h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_EraseDumpData(void)
{
    LutMsg_t msg = {0};

    #if ((DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE))
    msg.hdr.b.opCode = cLutOpDebugFeature;
    #endif
    msg.ipcParam[0]  = cOpDebugDumpErase;

    HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Manufacturing Mode     (FID:E0h  UUID:A2h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_ManufacturingMode(HostAdminCmdCtx_t* pHostCmd)
{

    {
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .internalOnly = 1,
            .internal.opc = cIpcOpcReboot,
            .internal.rebootMode = REBOOT_MODE_SAFE,
            .internal.bootState = BOOT_FW_STATE_AFT_RST
        };
        HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_READY_RBT;
        Update_Telemetry_Rst_Info(cPcieWarmReset, FALSE);
    }

}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - WLL Interval Time (FID:E0h  UUID:A3h)
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_SetWLLIntervalTime(void* pBuf)
{
    uint32_t time = *(uint32_t*)pBuf;
    #if (WORKLOADLOG_ENABLE == TRUE)
    BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
    SYSINFO->d.MiscData.d.wllInfo.intervalTime = time;
    END_MULTI_CS(cSpinLockWorkLoadLog);
    #endif
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.opCode = cExtraOpWorkLoadLog;
    ipcAdminCmdEntry.dw[0]  = time;

    HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Write MFG Data     (FID:E1h  UUID:00h)
**/
//-----------------------------------------------------------------------------
void SRSVUC_WriteMFGData(HostAdminCmdCtx_t* pHostCmd, void* pSrsBuffer)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    SRSNvmeVucWriteMFGcommand_t *pMfgData = (SRSNvmeVucWriteMFGcommand_t *)pSrsBuffer;
    uint8_t   chksum = 0;
    uint8_t*  data   = (uint8_t*) pSrsBuffer;
    uint32_t  size   = sizeof(SRSNvmeVucWriteMFGcommand_t) - sizeof(uint8_t);

    gDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR; // Access fix DeviceProperty M7 DRAM address

    while (size)
    {
        chksum += *data;
        size--;
        data++;
    }
    chksum = (~chksum & 0xFF) + 1;

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] WriteMFGData Rev:%4X, Flag1:%x, Flag2:%x, MfgChecksum:%2x, chksum:%2x, Signature:%2x\n",
        pMfgData->Revision,  pMfgData->ModifyFlag1, pMfgData->ModifyFlag2, pMfgData->Checksum, chksum, pMfgData->Signature));

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] totalNVMCapacity pMfgData:%8X %8x, Device:%8X %8x \n",
        HIGH32(pMfgData->TotalNVMCapacity), LOW32(pMfgData->TotalNVMCapacity),
        HIGH32(gDeviceproperty->capacityInfo.totalNVMCapacity), LOW32(gDeviceproperty->capacityInfo.totalNVMCapacity)));

    if ((pMfgData->Revision != 0x0206) || (pMfgData->Signature != 0xA5) || (pMfgData->Checksum != chksum))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pMfgData->TotalNVMCapacity > gDeviceproperty->capacityInfo.totalNVMCapacity)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pMfgData->ModifyFlag1)
    {
        if (pMfgData->f1.modelNum)
        {
            MEM_COPY((void*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, (void*)pMfgData->ModelNum, sizeof(ControlModelNumber_t));
        }
        if (pMfgData->f1.serialNum)
        {
            MEM_COPY((void*)gDeviceproperty->productInfo.serialNumber.serialNumber, (void*)pMfgData->SerialNum, sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber));
        }
        if (pMfgData->f1.pcieDID)
        {
            gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID = pMfgData->DID;
        }
        if (pMfgData->f1.pcieVID)
        {
           gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID = pMfgData->VID;
        }
        if (pMfgData->f1.pcieSSDID)
        {
            gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID = pMfgData->SSID;
        }
        if (pMfgData->f1.pcieSSVID)
        {
            gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID = pMfgData->SSVID;
        }
        if (pMfgData->f1.ieee)
        {
            MEM_COPY((void*)&gDeviceproperty->productInfo.eui64.eui_64[0], (void*)&pMfgData->IEEE[0], sizeof(pMfgData->IEEE));
        }
        if (pMfgData->f1.totalNVMCap)
        {
            gDeviceproperty->capacityInfo.totalNVMCapacity = pMfgData->TotalNVMCapacity;
        }
        if (pMfgData->f1.theThresholdOfBadBlockFirst)
        {
            gDeviceproperty->nandReliabiltyInfo.maxDefectNumberAtFirst = pMfgData->TheThresholdOfBadBlockFirst;
        }
        if (pMfgData->f1.theThresholdOfBadBlock)
        {
            gDeviceproperty->nandReliabiltyInfo.maxDefectNumber = pMfgData->TheThresholdOfBadBlock;
        }
        if (pMfgData->f1.limitWEcount)
        {
            gDeviceproperty->nandReliabiltyInfo.maxCount = pMfgData->LimitWEcount;
        }
        if (pMfgData->f1.hostIFSpeed)
        {
            gDeviceproperty->functionalityOption.hostIFSpeed = pMfgData->HostIfSpeed;
        }
        if (pMfgData->f1.pcieLanes)
        {
            gDeviceproperty->functionalityOption.pcieLanesNum = pMfgData->PCIeLanes;
        }
        if (pMfgData->f1.udid)
        {
            gDeviceproperty->productInfo.UDIDUniqueNumber = pMfgData->UDID;
        }
        if ((pMfgData->f1.UUID_U))
        {
            gDeviceproperty->productInfo.UUIDUpper = pMfgData->UUIDUpper;
        }
        if ((pMfgData->f1.UUID_L))
        {
            gDeviceproperty->productInfo.UUIDLower = pMfgData->UUIDLower;
        }
    }

    if (pMfgData->ModifyFlag2)
    {
        if (pMfgData->f2.SOCTempThresholdCrit)
        {
            gDeviceproperty->thermalManager.socTempThresholdCritical  = pMfgData->SOCTempThresholdCrit;
        }
        if (pMfgData->f2.NANDTempThresholdCrit)
        {
            gDeviceproperty->thermalManager.nandTempThresholdCritical = pMfgData->NANDTempThresholdCrit;
        }
        if (pMfgData->f2.DRAMTempThresholdCrit)
        {
            gDeviceproperty->thermalManager.dramTempThresholdCritical = pMfgData->DRAMTempThresholdCrit;
        }
        if (pMfgData->f2.TempThresholdThrottling)
        {
            gDeviceproperty->thermalManager.entryThermalThrottling = pMfgData->TempThresholdThrottling;
        }
    }
    devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Root Pointer Clear   (FID:E1h  UUID:01h)

    @param[in]  functionCode   0000h:clear Smart, 0001h:no Clear Smart
**/
//-----------------------------------------------------------------------------
void SRSVUC_RootPointerClear(HostAdminCmdCtx_t* pHostCmd, uint16_t functionCode)
{
    BootRomHeader_t *BootRomHeader;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    U32     address, numberOfBytes;
    U16     sectorQIStart = SFH_SECTOR(QUICK_IDX);
    U16     sectorQICnt   = SFH_SECTOR_CNT(QUICK_IDX);
    U16     sectorFWStart = SFH_SECTOR(FW);
    U16     sectorFWCnt   = SFH_SECTOR_CNT(FW);
    U8      fwSlot, retry = sectorQICnt;
    U8*     pFwBuffer = NULL;
    bool    success = false;
    Error_t error = cEcNoError;


    Debug_Log(cLogNvme, cLogInfo,("Start Root Pointer Clear\n"));
    smSrsVucInfo.rootPointer = 1;

    // functionCode : 0h=Clear Smart  1h=no Clear Smart  100h=First Boot:
    switch(functionCode){
        case cClearSmart:
            Send_Smart_Ipcc(SMART_CLEAR, 1);
            MEM_CLR(&SYSINFO->d.TlcBadBlk, SI_PAYLOAD_SIZE_TLCBADBLK);
            MEM_CLR(&SYSINFO->d.RuNodeList, SI_PAYLOAD_SIZE_RUNODE);
            SYSINFO->d.FtlData.d.SporPbtTag = SI_TAG_CLSMART;
            SYSINFO->d.FtlData.d.PorQbtTag  = SI_TAG_CLSMART;
            Debug_Log(cLogNvme, cLogInfo,("Clear Smart Success\n"));
            SyIn_Synchronize(SI_AREA_MASK_MAIN | SI_AREA_TLCBADBLK | SI_AREA_RUNODE, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            break;
        case cNoClearSmart:
            SYSINFO->d.FtlData.d.SporPbtTag = SI_TAG_NOCLSMART;
            SYSINFO->d.FtlData.d.PorQbtTag  = SI_TAG_NOCLSMART;
            #if (SMALL_SIZE_TEST == ENABLE)
            smReadOnly  = FALSE;
            smSrsVucInfo.operationMode = RW_MODE;
            #endif
            Debug_Log(cLogNvme, cLogInfo,("No Clear Smart\n"));
            SyIn_Synchronize(SI_AREA_MASK_MAIN, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            break;
        case cFirstBoot:
            // Receiving firmware in SYSINFO
            if (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO)
            {
                Debug_Log(cLogNvme, cLogInfo,("Check latest FW in SyIn...\n"));

                fwSlot = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot - 1;
                pFwBuffer    = (uint8_t*)&SYSINFO->d.Firmware.all[SI_FW_SIZE * fwSlot];
                address = sectorFWStart * SFLASH_SIZE_SECTOR;
                success = FirmwareImage_CheckFwCrc(pFwBuffer);
                if (success == true)
                {
                    // program Main
                    BootRomHeader = (BootRomHeader_t*)pFwBuffer;
                    numberOfBytes = BootRomHeader->blockSize + BootRomHeader->sourceAddress;
                    numberOfBytes = numberOfBytes + 4; // Program crc32
                    Debug_Log(cLogNvme, cLogError,("numberOfBytes|%x\n", numberOfBytes));
                    Debug_Log(cLogFwImage, cLogError,("Address|%x FwBuffer|%x\n", address, pFwBuffer));
                    //Mark first
                    error = FirmwareImage_SaveToNor(address, (uint8_t*)pFwBuffer, numberOfBytes);
                    if(error!=cEcNoError)
                    {
                        Debug_Log(cLogNvme, cLogError, ("Program lastest FW to NOR Fail|0x%X\n", error));
                        // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
                        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                }
                else
                {
                    Debug_Log(cLogNvme, cLogError,("FwImage[%d] Crc32 check fail...\n", fwSlot + 1));
                    // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }

            }

            // Clear all Quick Idx
            while (retry > 0)
            {
                error = HalSflash_EraseSector(deviceId, (sectorQIStart) * SFLASH_SIZE_SECTOR, sectorQICnt, SYSINFO_NOR_PROG_RETRYCNT, pSfDevices);
                if (error == cEcNoError)
                {
                    smSrsVucInfo.operationMode = RW_MODE;
                    Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Success\n"));
                    break;
                }
                else
                {
                    Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Fail, Retry\n"));
                    retry--;
                }
            }
            // error Erasehandling
            if(error!=cEcNoError)
            {
                Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Fail\n"));
                // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
            smDebugDumpInfo.killSysInfo = true;
            DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
            Debug_Log(cLogNvme, cLogInfo,("First Boot Success\n"));
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Get Drive Status
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_GetDriveStatus(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    Drive_Status_Field_t*  Drive_Status_Field = (Drive_Status_Field_t*)pSrsBuffer;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    uint8_t VUCMode = (uint8_t)smSrsVucInfo.vendorCmdMode;
    uint8_t BootReason = (uint8_t)pFwCfg->bootMode;

    MEM_CLR(pSrsBuffer, transferSize);

    MEM_SET(&Drive_Status_Field->Version, 0x1, sizeof(Drive_Status_Field->Version));
    MEM_SET(&Drive_Status_Field->Revision, 0x1C, sizeof(Drive_Status_Field->Revision));
    MEM_COPY(&Drive_Status_Field->VUCMode, &VUCMode, sizeof(Drive_Status_Field->VUCMode));
    MEM_COPY(&Drive_Status_Field->BootReason, &BootReason, sizeof(Drive_Status_Field->BootReason));

    if(smTempRawData.throttlingLevel==0)
    MEM_SET(&Drive_Status_Field->Thermal, 0x0, sizeof(Drive_Status_Field->Thermal));
    else
    MEM_SET(&Drive_Status_Field->Thermal, 0x1, sizeof(Drive_Status_Field->Thermal));

    /*
    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    MEM_SET(&Drive_Status_Field->OperationMode, 0x4, sizeof(Drive_Status_Field->OperationMode));
    else
    MEM_SET(&Drive_Status_Field->OperationMode, 0x0, sizeof(Drive_Status_Field->OperationMode));
    */
    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);

}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Firmware Information
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_FirmwareInformation(HostAdminCmdCtx_t* pHostCmd, uint64_t transferSize)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    Firmware_Information_t*  Firmware_Information = (Firmware_Information_t*)pSrsBuffer;

    MEM_CLR(pSrsBuffer, transferSize);

    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);

}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Physical NAND  Set Parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_SetPhyNandAccessParameter(uint16_t functionCode)
{
    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;

    pSetParameterData = (Set_Parameter_Physical_NAND_t *)DDR_AllocBuffer("SetParameterData Buffer",sizeof(Set_Parameter_Physical_NAND_t), 8);
    MEM_CLR(pSetParameterData,ALIGN_CEIL(sizeof(Set_Parameter_Physical_NAND_t),8));
    MEM_COPY(pSetParameterData, (void*)gAdminCmdResMgr.pAdminXferBuff, sizeof(Set_Parameter_Physical_NAND_t));
    // pSetParameterData->Set_Mode = functionCode;

    Debug_Log(cLogNvme, cLogDebug,("SRSVUC_SetPhyNandAccessParameter Success! FunctionCode =|%X\n",functionCode));
    Debug_Log(cLogNvme, cLogInfo,("NID|%x LBA|%x%x Ch|%x Ce|%x Lun|%x Pl|%x NBA|%x\n",pSetParameterData->Namespace_ID,U64_TO_U32_H(pSetParameterData->LBA),U64_TO_U32_L(pSetParameterData->LBA),
                                    pSetParameterData->Global_Channel_Number,pSetParameterData->CE_Num, pSetParameterData->Lun_Num, pSetParameterData->Plane_Num,pSetParameterData->Nand_Block_Address));
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Physical NAND  Physical NAND Access
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_PhyNandAccess(HostAdminCmdCtx_t* pHostCmd,uint32_t mode, uint64_t transferSize)
{
    uint8_t cmplt = FALSE; ///< Use for Sync BE process done
    IpcAdminStatusEntry_t* pEntry = NULL;
    uint32_t *pBuffer = NULL;
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    uint8_t* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    ///< Block management info use
    uint64_t lbaLimit;
    MsgLUT_t pMsg;
    gNvmeLutInform.xferSize = transferSize;
    gNvmeLutInform.Ctx_address = pHostCmd; ///<　Use in NvmeCmd_LutDoneMsg

    MEM_CLR(pSrsBuffer, transferSize);
    // M7 core to R8 core memory addr need to transfer
    pBuffer = (uint32_t *)((uint32_t)HalCpu_GetAxiAddr((uint32_t)pSrsBuffer));
    smAdminLogPageStartAddr = (uint32_t)pBuffer;

    if(mode != cNAND_Block_Manage_Info_Retrieve)
    {
        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .internalOnly                     = 1,
            .internal.opc                     = cIpcOpcNandAccess,
            .internal.nandCmd.cmd             = mode,
            .internal.nandCmd.channel         = pSetParameterData->Global_Channel_Number,
            .internal.nandCmd.ce              = pSetParameterData->CE_Num,
            .internal.nandCmd.lun             = pSetParameterData->Lun_Num,
            .internal.nandCmd.planes          = 1,
            .internal.nandCmd.plane           = pSetParameterData->Plane_Num,  ///pSetParameterData->Nand_Block_Address & BIT(0) ? 0 : 1,
            .internal.nandCmd.block           = pSetParameterData->Nand_Block_Address, /// pSetParameterData->Nand_Block_Address >> 1
            .internal.nandCmd.wl              = pSetParameterData->WL_Number,
            .internal.nandCmd.subPage         = pSetParameterData->Read_Mode,
            .internal.nandCmd.startOffset     = 0,
            .internal.nandCmd.bufferAddress   = pBuffer, //Host Buffer (PRP)
            .internal.nandCmd.ecc             = pSetParameterData->ECC,
            .internal.nandCmd.scramblerswitch = pSetParameterData->Randomize_Mode,
            .internal.nandCmd.opMode          = pSetParameterData->Capacity_Mode,
        };


    Debug_Log(cLogNvme, cLogDebug,(" SRSVUC_PhyNandAccess ipcEntryIdx|%d,op|%d,ch|%d,ce|%d,lun|%d,pl|%d,bl|%d,wl|%d,page|%d,offset|%d\n",
                                    ipcAdminCmdEntry.internal.opc,ipcAdminCmdEntry.internal.nandCmd.cmd,
                                    ipcAdminCmdEntry.internal.nandCmd.channel,ipcAdminCmdEntry.internal.nandCmd.ce,
                                    ipcAdminCmdEntry.internal.nandCmd.lun,ipcAdminCmdEntry.internal.nandCmd.planes,
                                    ipcAdminCmdEntry.internal.nandCmd.block,ipcAdminCmdEntry.internal.nandCmd.wl,
                                    ipcAdminCmdEntry.internal.nandCmd.subPage,ipcAdminCmdEntry.internal.nandCmd.startOffset));
    }

    switch(mode)
    {
        case cNAND_Block_Manage_Info_Retrieve:

            #if (SRS_NANDVUC_BLKMGRINFO == TRUE)
            lbaLimit = gNfInfo.numDie*gNfInfo.numBlockLogical*gNfInfo.numWl*gNfInfo.numPage*gNfInfo.numPlane*gNfInfo.numFrag;

            if ((transferSize != AU_SIZE) || (pSetParameterData->LBA > lbaLimit)||(smDebugFeature.FAMode == TRUE))
            {
                Debug_Log(cLogNvme, cLogError,("TransferSize|%d%d  lba|%x \n",U64_TO_U32_H(transferSize),U64_TO_U32_L(transferSize),pSetParameterData->LBA));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                ADMIN_OVERLAP_REQ();
                pHostCmd->ctx.attr.b.overlapped |= TRUE;

                pMsg.NSID = pSetParameterData->Namespace_ID;
                pMsg.hdr.b.opCode = cLutOpNandBlockMgr;
                pMsg.debug        = 0;
                pMsg.Offest_L     = U64_TO_U32_L(pSetParameterData->LBA);
                pMsg.Offest_U     = U64_TO_U32_H(pSetParameterData->LBA);
                pMsg.XferSize     = transferSize;
                pMsg.hostCmdId    = pHostCmd->intCmdId;
                pMsg.pCallBack    = (IpcCallback_t)(&NvmeCmd_LutDoneMsg);
                MEM_COPY(&ipcAdminCmdEntry, &pMsg, sizeof(MsgLUT_t));

                Debug_Log(cLogNvme, cLogInfo,("NSID|%x LBA|%x FA|%x\n",pMsg.NSID,pSetParameterData->LBA,smDebugFeature.FAMode));

                ///< Send Ipcc to LUT
                result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
                if(result != cEcNoError)
                    Debug_Log(cLogHost, cLogInfo, ("result:%d\n", result));
            }
            #endif

            break;

        case cNAND_Read_By_Physical_Addr:

            result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            /// Wait for receiving Media Msg
            while (cmplt != TRUE)
            {
                if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
                {
                    if (pEntry->nandTest)
                    {
                        // D_PRINTF("[ADMN] NAND_Read_By_Physical_Addr testPattern|%X\n", pEntry->param1);
                        cmplt = TRUE;
                    }

                    // Update read pointer
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
                }
                else
                {
                    HalTimer_DelayUsec(1);
                }
            }

            // ///< This should be issue after media process done!
            if(cmplt == TRUE)
            {
                HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL); //Data Transfer to host
            }
            break;

        case cNAND_Write_By_Physical_Addr:

            result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            break;

        case cNAND_Erase_By_Physical_Addr:
            // NAND Erase by Physical Address
            // 6 Global Channel Number(0-4)
            result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            break;

        case cNAND_Retry_Read_By_Physical_Addr:

            if(pSetParameterData->Read_Mode == 0)
            {
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD2 = pSetParameterData->Shift_Value_D_Read;
            }
            else if (pSetParameterData->Read_Mode == 1)
            {
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD0 = pSetParameterData->Shift_Value_A_Read;
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD1 = pSetParameterData->Shift_Value_C_Read;
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD3 = pSetParameterData->Shift_Value_F_Read;
            }
            else if (pSetParameterData->Read_Mode == 2)
            {
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD0 = pSetParameterData->Shift_Value_B_Read;
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD1 = pSetParameterData->Shift_Value_E_Read;
                ipcAdminCmdEntry.internal.nandCmd.shiftReadD2 = pSetParameterData->Shift_Value_G_Read;
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }

            result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            /// Wait for receiving Media Msg
            while (cmplt != TRUE)
            {
                if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
                {
                    if (pEntry->nandTest)
                    {
                        // D_PRINTF("[ADMN] NAND_Read_By_Physical_Addr testPattern|%X\n", pEntry->param1);
                        cmplt = TRUE;
                    }

                    // Update read pointer
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
                }
                else
                {
                    HalTimer_DelayUsec(1);
                }
            }

            // ///< This should be issue after media process done!
            if(cmplt == TRUE)
            {
                HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL); //Data Transfer to host
            }
            break;

        case cNAND_SB_Retry_Read_By_Physical_Addr :
            {
                ipcAdminCmdEntry.internal.nandCmd.SbMode      = pSetParameterData->Sb_Mode;
                ipcAdminCmdEntry.internal.nandCmd.LlrTable    = pSetParameterData->LlrTableNum;
                ipcAdminCmdEntry.internal.nandCmd.DLA         = pSetParameterData->DLA;
                ipcAdminCmdEntry.internal.nandCmd.startOffset = pSetParameterData->cluster_offset;
                ipcAdminCmdEntry.internal.nandCmd.SB_DUMP     = pSetParameterData->Sb_Dump;

                result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
                /// Wait for receiving Media Msg
                while (cmplt != TRUE)
                {
                    if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
                    {
                        if (pEntry->nandTest)
                        {
                            // D_PRINTF("[ADMN] NAND_Read_By_Physical_Addr testPattern|%X\n", pEntry->param1);
                            cmplt = TRUE;
                        }

                        // Update read pointer
                        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
                    }
                    else
                    {
                        HalTimer_DelayUsec(1);
                    }
                }

                // ///< This should be issue after media process done!
                if(cmplt == TRUE)
                {
                    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL); //Data Transfer to host
                }
                break;
            }

        case cNAND_Command_Response:

            result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            /// Wait for receiving Media Msg
            while (cmplt != TRUE)
            {
                if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
                {
                    if (pEntry->nandTest)
                    {
                        // D_PRINTF("[ADMN] NAND_Read_By_Physical_Addr testPattern|%X\n", pEntry->param1);
                        cmplt = TRUE;
                    }

                    // Update read pointer
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
                }
                else
                {
                    HalTimer_DelayUsec(1);
                }
            }

            // ///< This should be issue after media process done!
            if(cmplt == TRUE)
            {
                HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL); //Data Transfer to host
            }

            break;
    }

}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Get DAS Monitor Information
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_GetDASMonitorData(HostAdminCmdCtx_t* pHostCmd, uint16_t transferSize)
{
    smDASInfo.stopMon = TRUE;

    void* pSrsBuffer = gAdminCmdResMgr.pAdminXferBuff;
    DAS_Monitor_Data_t*  DAS_Data = (DAS_Monitor_Data_t*)pSrsBuffer;
    MEM_CLR(pSrsBuffer, transferSize);

    (*DAS_Data).BlinkingCnt = smDASInfo.count;
    (*DAS_Data).BlinkingTime = smDASInfo.time;

    HostProtocol_TransferAdminData(pHostCmd, pSrsBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
    Debug_Log(cLogLed, cLogInfo, ("[DAS ] Count|%d Time|%d\n", smDASInfo.count, smDASInfo.time));
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Send IPCC to Set plp patrol cycle time
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SRSVUC_DASBlinkingMonitor(uint16_t functionCode, void* pBuf)
{
            uint32_t value = *(uint32_t*)pBuf;
            uint32_t fc = (uint32_t)functionCode;

            IpcAdminCmdEntry_t ipcAdminTcgEntry = {0};
            ipcAdminTcgEntry = (IpcAdminCmdEntry_t)
            {
                .opCode = cExtraOpDASblink,
                .internal.DASblink.FC = fc,
                .internal.DASblink.value = value
            };
            HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminTcgEntry);
            SYSINFO->d.MiscData.d.DASInfo.Mode = fc;
            SYSINFO->d.MiscData.d.DASInfo.Value = value;
}

//-----------------------------------------------------------------------------
/**
    SRS Vendor Cmd - Send IPCC to trigger DAS monitor
**/
//-----------------------------------------------------------------------------
void SRSVUC_PlpPatrolCycletime(void)
{
#if (_PLP_ == PLP_INT)
    Error_t error = cEcNoError;
    MsgVsc_t vendorCmd;
    IpcAdminStatusEntry_t* pEntry;
    bool cmplt = FALSE;
    IpcAdminCmdEntry_t msg;

    MEM_CLR(&vendorCmd, sizeof(MsgVsc_t));
    vendorCmd.hdr.b.opCode = cSfnVscPLP;    // used in Extra
    vendorCmd.subOpCode    = cVscSRSPlpPatrol;
    SYSINFO->d.MiscData.d.plpPatrolVucTag = TRUE;
    Debug_Log(cLogNvme, cLogInfo,("[ADMN] Plp Patrol Cycle Time\n"));

    // send IPCC to Core Extra
    do
    {
        pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
    } while (pEntry == NULL);
    Mrvl_MemCopyU32((void*)pEntry, (uint32_t*)&vendorCmd, sizeof(MsgSync_t) / 4);
    HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
#endif
}
#endif //CO_SUPPORT_SRS_KIOXIA_VUC