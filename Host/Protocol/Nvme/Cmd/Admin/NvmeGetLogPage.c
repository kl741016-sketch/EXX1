//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2017 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "FirmwareRevision.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeGetLogPage.h"
#include "NvmeIdentify.h"
#include "NvmeStatusCodes.h"
#include "NvmeMrq.h"
#include <string.h>
#include <stddef.h>

#include "AdminProcessorIpc.h"
#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "FirmwareConfig.h"

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareImage.h"
#include "HalNvmeCent.h"
#include "HalNvmeDatm.h"
#include "SharedVarsSoc.h"
#include "NvmeSRSVendorCmd.h"
#include "NvmeGetLbaStatus.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeSrsHostIF.h"
#include "LutMain.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "ErrorInformationLog.h"
#if CO_SUPPORT_SANITIZE
#include "NvmeSanitize.h"
#endif

#include "HostAdminVar.h"
#include "RegPcie.h"
#include "HalPcieDump.h"
#include "Telemetry.h"
#if CO_SUPPORT_DEVICE_SELF_TEST
#include "NvmeDeviceSelfTest.h"
#endif
#include "NvmeFeatures.h"
#include "NvmeMi.h"
#include "Pcie.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define CO_SUPPORT_CSE_MULT                0x02
#define CO_SUPPORT_CSE_SINGLE              0x01


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if CO_SUPPORT_DEVICE_SELF_TEST
typedef struct
{
    uint8_t         Operation;          ///< Current Device Self-Test Operation
    uint8_t         Completion;         ///< Current Device Self-Test Completion
    uint16_t        reserved2;          ///< reserved
    tDST_LOG_ENTRY  DSTResultData[20];  ///< Newest Self-test Result Data Structure
} LogPageDeviceSelfTestEntry_t;
#endif

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

static Error_t GetLogPageChangeNamespaceList(LogPageChangeNspcListEntry_t* pLogPage);
#if (NVME_MAJOR_VER_NUM == 2)
static Error_t GetLogPageCmdSupportedLogPages(LogPageCmdSupportedLogPages_t* pLogPage, uint64_t transferSize, uint32_t funId);
static Error_t GetLogPageFeatureSupported(LogPageFeatureSupported_t* pLogPage, uint64_t transferSize, uint32_t funId);
static Error_t GetLogPageMiSupported(LogPageMiSupported_t* pLogPage, uint64_t transferSize, uint32_t funId);
#endif
#if CO_SUPPORT_LOGPAGE_SMART
static Error_t GetLogPageSmartHealthInformation(HostAdminCmdCtx_t* pCdb, uint32_t xferCnt, uint32_t NSID);
void Nvme_Admin_smartbackup_CallBack(void* pcmd);
void Nvme_Admin_ClearSmart_CallBack(void* pcmd);
void Core_SmartOneTimeInit(void);
void NvmeCmd_SmartOpDoneMsg(IpcAdminStatusEntry_t* pHcmdMsg);
#endif
static Error_t GetLogPageDeviceSelfTestLog(LogPageDeviceSelfTestEntry_t* pLogPage);
static Error_t GetLogPageCmdSupportedAndEffects(LogPageCmdSupportedAndEffects_t* pLogPage, uint64_t transferSize, uint32_t funId);

#if (CO_SUPPORT_SMART_ADD)
Error_t GetLogPageSmartAdd(HostAdminCmdCtx_t *pCdb, uint64_t transferSize);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t  CriticalWarn;
uint32_t* gTempXfeBufAdr;
#if CO_SUPPORT_LOGPAGE_SMART
DRAM_DATA NvmeRWLog_t gAdminNvmeRWlog;
DRAM_DATA NvmeSmartLutLog_t gAdminNvmelutlog;
#endif

#if (CO_SUPPORT_SMART_ADD)
DRAM_DATA LogPageSmartAddEntry_t gSmartAddLogPage = {0};
#endif

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern bool IsIoCommandSupported(uint32_t ioCmdOpcode);
extern bool IsAdminCommandSupported(uint32_t adminCmdCode);
extern uint8_t     gCurrDSTOperation;
extern uint8_t     gCurrDSTCompletion;

#if CO_SUPPORT_OCP_LATENCYMON
extern Error_t GetLogPageLatencyMonitor(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMon_LOG* pLogPage, uint64_t xferCnt);
extern Error_t GetLogPageLatencyMonitorFlush(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMonFlush_LOG* pLogPage, uint64_t xferCnt);
#endif

#if CO_SUPPORT_SANITIZE
extern Error_t GetLogPageSanitize(HostAdminCmdCtx_t* pHostCmd, LogPageSanitizeStatus_t* pLogPage, uint64_t transferSize);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/**
    Get Log Page

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_GetLogPage(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    uint64_t                      transferSize;
    uint64_t                      logPageOffset;

    uint8_t                       Transfer   = TRUE;
    uint32_t                      funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType = pHostCmd->miXferType;
        gMiAdminInfo[gMiAdminXferType].miBufIndex   = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];

        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            if (pNvmeAdminCmd->LID == cLidSupportedLogPages || pNvmeAdminCmd->LID == cLidPersistentLog || (pNvmeAdminCmd->LID >= 0xC0 && pNvmeAdminCmd->LID <= 0xFF))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
                return;
            }
        }

        // MI not support the following LID
        if (pNvmeAdminCmd->LID == cLidPcieEyeScan || \
            pNvmeAdminCmd->LID == cLidOPCLatencyMonitor || \
            pNvmeAdminCmd->LID == cLidLUT || \
            pNvmeAdminCmd->LID == cLidPuGeometry || \
            pNvmeAdminCmd->LID == cLidOPCLatencyMonitorFlush )
        {
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidLogPage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
    else
    {
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageCommand_t*, NvmeCmd_GetAdminCmdPointer());
    }

    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        if ((pNvmeAdminCmd->LID != cLidErrorInformation)        && (pNvmeAdminCmd->LID != cLidSmartHealthInformation) &&
            (pNvmeAdminCmd->LID != cLidFirmwareSlotInformation) && (pNvmeAdminCmd->LID != cLidCmdSupportedAndEffects) &&
            (pNvmeAdminCmd->LID != cLidTelemetryHostInit)       && (pNvmeAdminCmd->LID != cLidTelemetryControllerInit) &&
            (pNvmeAdminCmd->LID != cLidPersistentLog)           && (pNvmeAdminCmd->LID != cLidSanitizeStatus))
        {
            pHostCmd->ctx.error = Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    //Sanitize in progress
#if CO_SUPPORT_SANITIZE
    if(gSanitizeMgr.sstatus > SAN_STATUS_SUCCESS)
    {
        if(CheckLogPage(pHostCmd, pNvmeAdminCmd->LID))
        {
            return;
        }
    }
#endif



#if CO_SUPPORT_HOST_IF_LOG
    if ((pNvmeAdminCmd->LID >= cLidLUT) && (pNvmeAdminCmd->LID <= cLidPerformanceMonitorEvent))
    {
        GetLogPageSrsHostIF(pHostCmd);
        return;
    }
#endif

    Debug_Log(cLogNvme, cLogAllLevels,("[CMD ] %s NSID=%X LID=%2X LSP=%1X NUM=%4X_%4X LPO:%X_%X OT:%1X\n", "GetLogPage", pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->LID, pNvmeAdminCmd->LSP,
    pNvmeAdminCmd->NUMDU, pNvmeAdminCmd->NUMDL, pNvmeAdminCmd->LPOU, pNvmeAdminCmd->LPOL, pNvmeAdminCmd->OT));

    logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
    if (logPageOffset & 0x03)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    transferSize = (((uint64_t)pNvmeAdminCmd->NUMDU << 16) + (uint64_t)pNvmeAdminCmd->NUMDL + 1) * sizeof(uint32_t); // convert to 1 based byte size
    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pHostCmd->miFlag)
    {
        if (transferSize > 4096)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if (pNvmeAdminCmd->OT)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (pHostCmd->ctx.error == cEcNoError)  //NVMe-PTC 6.0
    {
        switch (pNvmeAdminCmd->LID)
        {
            #if (NVME_MAJOR_VER_NUM == 2)
            case cLidSupportedLogPages:
            #endif
            case cLidErrorInformation:
            case cLidSmartHealthInformation:
            case cLidFirmwareSlotInformation:
            case cLidChangeNamespaceList:
            case cLidCmdSupportedAndEffects:
            #if CO_SUPPORT_DEVICE_SELF_TEST
            case cLidDeviceSelfTest:
            #endif
            #if CO_SUPPORT_LOGPAGE_TELEMETRY
            case cLidTelemetryHostInit:
            case cLidTelemetryControllerInit:
            #endif
            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            case cLidPersistentLog:
            #endif
            #if CO_SUPPORT_GET_LBA_STATUS
            case cLidLbaStatusInfromation:
            #endif
            #if (NVME_MAJOR_VER_NUM == 2)
            case cLidFeatureSupportAndEffects:
            case cLidMiCmdSupportedAndEffects:
            #endif
            #if CO_SUPPORT_PCIE_EYE_SCAN
            case cLidPcieEyeScan:
            #endif
            #if CO_SUPPORT_SANITIZE
            case cLidSanitizeStatus:
            #endif
            #if (CO_SUPPORT_SMART_ADD)
            case cLidSmartAdd:
            #endif
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            case cLidOPCLatencyMonitor:
            #endif
            #if CO_SUPPORT_LATENCYMON_FLUSH
            case cLidOPCLatencyMonitorFlush:
            #endif
                break;

            default:
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidLogPage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
        }
    }

    if ((pNvmeAdminCmd->DW9_0.NSID != 0xFFFFFFFF) && (pNvmeAdminCmd->DW9_0.NSID !=0)) //NVMe-PTC 6.0
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    // Limit allocation to cMaxLogDataSize. If xfer size is bigger, the data beyond current page size is undetermined
    void* pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pLogPage, gAdminCmdResMgr.cAdminXferBuffSize);

    //if(pNvmeAdminCmd->LID < 0xC0) // Standard
    if (pHostCmd->ctx.error == cEcNoError)
    {
        switch (pNvmeAdminCmd->LID)
        {
        #if (NVME_MAJOR_VER_NUM == 2)
            case cLidSupportedLogPages:
                if (logPageOffset >= sizeof(LogPageCmdSupportedLogPages_t))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageCmdSupportedLogPages((LogPageCmdSupportedLogPages_t*)pLogPage, transferSize, funId);
                if (pHostCmd->miFlag)
                {
                    LogPageCmdSupportedLogPages_t *pMILogPage = (LogPageCmdSupportedLogPages_t*)pLogPage;
                    pMILogPage->lidEffects[cLidPcieEyeScan].b.LSUPP            = FALSE;
                    pMILogPage->lidEffects[cLidOPCLatencyMonitor].b.LSUPP      = FALSE;
                    pMILogPage->lidEffects[cLidLUT].b.LSUPP                    = FALSE;
                    pMILogPage->lidEffects[cLidPuGeometry].b.LSUPP             = FALSE;
                    pMILogPage->lidEffects[cLidOPCLatencyMonitorFlush].b.LSUPP = FALSE;
                }
                break;
        #endif

            case cLidErrorInformation:
                if (logPageOffset >= (NVME_ERROR_LOG_ENTIRIES * sizeof(LogPageErrorInfoEntry_t)))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageError(pLogPage, transferSize);
                break;

            case cLidSmartHealthInformation:
                #if CO_SUPPORT_LOGPAGE_SMART
                if (logPageOffset >= 512)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }

                pHostCmd->ctx.error = GetLogPageSmartHealthInformation(pHostCmd, transferSize, pNvmeAdminCmd->DW9_0.NSID);
                if (pHostCmd->ctx.error == cEcNoError)
                {
                    Transfer = FALSE;
                    pHostCmd->ctx.attr.b.overlapped |= TRUE;
                    ADMIN_OVERLAP_REQ();
                }
                #else
                pHostCmd->ctx.error = GetLogPageSmartHealthInformation((LogPageSmartHealthInfoEntry_t *)pLogPage, pNvmeAdminCmd->DW9_0.NSID, transferSize);
                #endif
                break;

            #if (CO_SUPPORT_SMART_ADD)
            case cLidSmartAdd:
                pHostCmd->ctx.error = GetLogPageSmartAdd(pHostCmd, transferSize);
                if (pHostCmd->ctx.error == cEcNoError)
                {
                    Transfer = FALSE;
                    pHostCmd->ctx.attr.b.overlapped |= TRUE;
                    ADMIN_OVERLAP_REQ();
                }
                break;
            #endif

            case cLidFirmwareSlotInformation:
                if (logPageOffset >= 512)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageFirmwareSlotInformation((LogPageFirmwareSlotInfoEntry_t*) pLogPage);
                break;

            case cLidChangeNamespaceList:
                if(pNvmeAdminCmd->DW9_0.NSID!= 0xFFFFFFFF && pNvmeAdminCmd->DW9_0.NSID!= 0)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                if (logPageOffset >= 4096)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageChangeNamespaceList((LogPageChangeNspcListEntry_t*) pLogPage);
                break;

            case cLidCmdSupportedAndEffects:
                if (logPageOffset >= 4096)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageCmdSupportedAndEffects((LogPageCmdSupportedAndEffects_t*)pLogPage, transferSize, funId);
                break;

        #if CO_SUPPORT_DEVICE_SELF_TEST
            case cLidDeviceSelfTest:
                if (logPageOffset >= 564)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageDeviceSelfTestLog((LogPageDeviceSelfTestEntry_t*) pLogPage);
                break;
        #endif

        #if CO_SUPPORT_LOGPAGE_TELEMETRY
            case cLidTelemetryHostInit:
                pHostCmd->ctx.error = GetLogPageCmdSupportedTelemetryHost(pHostCmd, (LogPageTelemetryHeader_t*)pLogPage,  (NvmeAdminGetLogPageCommand_t*) pNvmeAdminCmd ,transferSize, funId, pNvmeAdminCmd->DW9_0.NSID);
                return;

            case cLidTelemetryControllerInit:
                pHostCmd->ctx.error = GetLogPageCmdSupportedTelemetryController(pHostCmd, (LogPageTelemetryHeader_t*)pLogPage,  (NvmeAdminGetLogPageCommand_t*) pNvmeAdminCmd ,transferSize, funId, pNvmeAdminCmd->DW9_0.NSID);
                return;
        #endif

        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            case cLidPersistentLog:
                pHostCmd->ctx.error = GetLogPagePersistentEventLog(pHostCmd, pLogPage, pNvmeAdminCmd, transferSize);
                return;
        #endif

        #if CO_SUPPORT_GET_LBA_STATUS
            case cLidLbaStatusInfromation:
                Transfer = FALSE;
                pHostCmd->ctx.error = GetLogPageLbaStatusInfo(pHostCmd, (LogPageLbaStatusInfo_t*)pLogPage, transferSize);
                break;
        #endif

        #if (NVME_MAJOR_VER_NUM == 2)
            case cLidFeatureSupportAndEffects:
                if (logPageOffset >= 1024)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageFeatureSupported((LogPageFeatureSupported_t*)pLogPage, transferSize, funId);
                break;

            case cLidMiCmdSupportedAndEffects:
                if (logPageOffset >= 4096)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error = GetLogPageMiSupported((LogPageMiSupported_t*)pLogPage, transferSize, funId);
                break;
        #endif

        #if CO_SUPPORT_PCIE_EYE_SCAN
            case cLidPcieEyeScan:
                Transfer = FALSE;
                pHostCmd->ctx.error = GetLogPagePcieEyeScan(pHostCmd, (NvmeAdminEomCommand_t*)pNvmeAdminCmd, (uint8_t*)pLogPage, (uint32_t*)&transferSize);
                break;
        #endif

        #if CO_SUPPORT_SANITIZE
            case cLidSanitizeStatus:
                Transfer = FALSE;
                if (logPageOffset >= 512)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                pHostCmd->ctx.error  = GetLogPageSanitize(pHostCmd, (LogPageSanitizeStatus_t*) pLogPage, transferSize);
                break;
        #endif

        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            case cLidOPCLatencyMonitor:
                pHostCmd->ctx.error  = GetLogPageLatencyMonitor(pHostCmd, (tOPCLatencyMon_LOG*) pLogPage, transferSize);
                if(pHostCmd->ctx.error==cEcNoError)
                {
                    Transfer = FALSE;
                    pHostCmd->ctx.attr.b.overlapped |= TRUE;
                }
                break;
        #endif

        #if CO_SUPPORT_LATENCYMON_FLUSH
            case cLidOPCLatencyMonitorFlush:
                pHostCmd->ctx.error  = GetLogPageLatencyMonitorFlush(pHostCmd, (tOPCLatencyMonFlush_LOG*) pLogPage, transferSize);
                if(pHostCmd->ctx.error==cEcNoError)
                {
                    Transfer = FALSE;
                    pHostCmd->ctx.attr.b.overlapped |= TRUE;
                }
                break;
        #endif

            default:
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidLogPage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }
    }


    if (pHostCmd->ctx.error == cEcNoError && Transfer!= FALSE)
    {

        if (!pNvmeAdminCmd->RAE)
        {
            if (pNvmeAdminCmd->LID < 32)
            {
                BIT_CLR(gNvmeIfMgr.asyncEventMask, BIT(pNvmeAdminCmd->LID));
                gNvmeIfMgr.queuedError = cEcNoError;
            }
        }
        HostProtocol_TransferAdminData(pHostCmd, pLogPage+logPageOffset, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.

    }
}

#if (NVME_MAJOR_VER_NUM == 2)
//-----------------------------------------------------------------------------
/**
    Get log page - Cmd Supported Log Pages (LID 0x00)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageCmdSupportedLogPages(LogPageCmdSupportedLogPages_t* pLogPage, uint64_t transferSize, uint32_t funId)
{
    Error_t result = cEcNoError;

    pLogPage->lidEffects[cLidSupportedLogPages].b.LSUPP         = TRUE;

    pLogPage->lidEffects[cLidErrorInformation].b.LSUPP          = TRUE;
    pLogPage->lidEffects[cLidSmartHealthInformation].b.LSUPP    = TRUE;
    pLogPage->lidEffects[cLidFirmwareSlotInformation].b.LSUPP   = TRUE;
    pLogPage->lidEffects[cLidChangeNamespaceList].b.LSUPP       = TRUE;
    pLogPage->lidEffects[cLidCmdSupportedAndEffects].b.LSUPP    = TRUE;

#if CO_SUPPORT_DEVICE_SELF_TEST
    pLogPage->lidEffects[cLidDeviceSelfTest].b.LSUPP            = TRUE;
#endif
#if CO_SUPPORT_LOGPAGE_TELEMETRY
    pLogPage->lidEffects[cLidTelemetryHostInit].b.LSUPP         = TRUE;
    pLogPage->lidEffects[cLidTelemetryControllerInit].b.LSUPP   = TRUE;
#endif
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    pLogPage->lidEffects[cLidPersistentLog].b.LSUPP             = TRUE;
    pLogPage->lidEffects[cLidPersistentLog].b.LidSpecific       = TRUE;
#endif
#if CO_SUPPORT_GET_LBA_STATUS
    pLogPage->lidEffects[cLidLbaStatusInfromation].b.LSUPP      = TRUE;
#endif
    pLogPage->lidEffects[cLidFeatureSupportAndEffects].b.LSUPP  = TRUE;
    pLogPage->lidEffects[cLidMiCmdSupportedAndEffects].b.LSUPP  = TRUE;

#if CO_SUPPORT_PCIE_EYE_SCAN
    pLogPage->lidEffects[cLidPcieEyeScan].b.LSUPP               = TRUE;
#endif
#if CO_SUPPORT_SANITIZE
    pLogPage->lidEffects[cLidSanitizeStatus].b.LSUPP            = TRUE;
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    pLogPage->lidEffects[cLidOPCLatencyMonitor].b.LSUPP         = TRUE;
#endif
#if CO_SUPPORT_LATENCYMON_FLUSH
    pLogPage->lidEffects[cLidOPCLatencyMonitorFlush].b.LSUPP    = TRUE;
#endif
#if CO_SUPPORT_HOST_IF_LOG
    pLogPage->lidEffects[cLidLUT].b.LSUPP    = TRUE;
    pLogPage->lidEffects[cLidPuGeometry].b.LSUPP    = TRUE;
#endif
    return result;
}

//-----------------------------------------------------------------------------
/**
    Get log page - Feature Supported (LID 0x12)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageFeatureSupported(LogPageFeatureSupported_t* pLogPage, uint64_t transferSize, uint32_t funId)
{
    Error_t result = cEcNoError;
    uint8_t fid = 0;

    for (fid=0; fid < cNumberOfSupportedFeatureIds; fid++)
    {
        if (supportedFeatureCapability[fid].support)
        {
            pLogPage->fidEffects[fid].b.FSUPP = TRUE;
        }
    }
    return result;
}

//-----------------------------------------------------------------------------
/**
    Get log page - Mi Supported (LID 0x13)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageMiSupported(LogPageMiSupported_t* pLogPage, uint64_t transferSize, uint32_t funId)
{
    Error_t result = cEcNoError;
    uint8_t fid = 0;

    pLogPage->miEffects[cGetMiDataStruct].b.CSUPP            = TRUE;
    pLogPage->miEffects[cNvmeSubsystemHealthStsPoll].b.CSUPP = TRUE;
    pLogPage->miEffects[cControllerHealthStsPoll].b.CSUPP    = TRUE;
    pLogPage->miEffects[cConfigurationSet].b.CSUPP           = TRUE;
    pLogPage->miEffects[cConfigurationGet].b.CSUPP           = TRUE;
    pLogPage->miEffects[cVpdRead].b.CSUPP                    = TRUE;
    pLogPage->miEffects[cSubsysReset].b.CSUPP                = TRUE;
    return result;
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Get log page - Firmware Slot Information (LID 0x03)

    @param[in]  pLogPage   log page buffer pointer

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t GetLogPageFirmwareSlotInformation(LogPageFirmwareSlotInfoEntry_t* pLogPage)
{
    U8 i;

    if (SYSINFO->d.MiscData.d.FwSlot.bootFwSlot)
    {
        pLogPage->AFI_SLOT_ACTIVE      = SYSINFO->d.MiscData.d.FwSlot.bootFwSlot; //gNvmeIfMgr.actFwSlot;
        //if ((gNvmeIfMgr.commitAction == FW_CA1_REPLACE_RESET_ACT) || (gNvmeIfMgr.commitAction == FW_CA2_NOT_REP_RESET_ACT))  //stest FwUpdate_0305
        {
            pLogPage->AFI_SLOT_ACTIVE_NEXT = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot;
        }
        for (i = 0; i < DFW_NVME_SLOT_NUM; i++)
        {
            if (SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].tag == TAG_FW_CONFIGURATION)
            {
                MEM_COPY(pLogPage->FRS[i], SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwRevision, FWREV_PRINT_BYTES);
                pLogPage->FRS[i][7] = ' ';
            }
        }
    }
    else
    {
        pLogPage->AFI_SLOT_ACTIVE = 1;
        MEM_COPY(pLogPage->FRS[0], FW_REVISION, FWREV_PRINT_BYTES);
        pLogPage->FRS[0][7] = ' ';

        if (SYSINFO->d.MiscData.d.FwSlot.activeFwSlot == 2)
        {
            MEM_COPY(pLogPage->FRS[1], SYSINFO->d.MiscData.d.FwSlot.slotCfg[1].fwRevision, FWREV_PRINT_BYTES);
            pLogPage->FRS[1][7] = ' ';
        }
        //if ((gNvmeIfMgr.commitAction == FW_CA1_REPLACE_RESET_ACT) || (gNvmeIfMgr.commitAction == FW_CA2_NOT_REP_RESET_ACT))  //stest FwUpdate_0305
        {
            pLogPage->AFI_SLOT_ACTIVE_NEXT = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot;
        }
    }
    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    Get log page - Change Namespace List (LID 0x04)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageChangeNamespaceList(LogPageChangeNspcListEntry_t* pLogPage)
{
    Error_t error= cEcNoError;
    uint16_t index = 0;
    uint32_t nsid = 0;

    while (nsid < SUP_NUM_OF_NAMESPACES)
    {
         if(gNvmeIfMgr.NsMgr.ns[nsid].change)
         {
             pLogPage->Entry[index] = nsid + 1;
             index++;
             gNvmeIfMgr.NsMgr.ns[nsid].change = 0;
         }
         nsid++;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    Get log page - Command supported and effects (LID 0x05)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageCmdSupportedAndEffects(LogPageCmdSupportedAndEffects_t* pLogPage, uint64_t transferSize, uint32_t funId)
{
    uint32_t cmdIndex;

    // ADMIN　CMD
    //0x20001
    pLogPage->adminEntries[cDeleteIoSubmissionQueue].b.CSUPP      = TRUE;
    pLogPage->adminEntries[cDeleteIoSubmissionQueue].b.CSE        = CO_SUPPORT_CSE_MULT;
    //0x20001
    pLogPage->adminEntries[cCreateIoSubmissionQueue].b.CSUPP      = TRUE;
    pLogPage->adminEntries[cCreateIoSubmissionQueue].b.CSE        = CO_SUPPORT_CSE_MULT;
    //0x00001
    pLogPage->adminEntries[cGetLogpage].b.CSUPP                   = TRUE;
    //0x20001
    pLogPage->adminEntries[cDeleteIoCompletionQueue].b.CSUPP      = TRUE;
    pLogPage->adminEntries[cDeleteIoCompletionQueue].b.CSE        = CO_SUPPORT_CSE_MULT;
    //0x20001
    pLogPage->adminEntries[cCreateIoCompletionQueue].b.CSUPP      = TRUE;
    pLogPage->adminEntries[cCreateIoCompletionQueue].b.CSE        = CO_SUPPORT_CSE_MULT;

    pLogPage->adminEntries[cIdentify].b.CSUPP                     = TRUE;
    pLogPage->adminEntries[cAbort].b.CSUPP                        = TRUE;
    pLogPage->adminEntries[cSetFeatures].b.CSUPP                  = TRUE;
    pLogPage->adminEntries[cGetFeatures].b.CSUPP                  = TRUE;
    pLogPage->adminEntries[cAsynchronousEventRequest].b.CSUPP     = TRUE;

#if CO_SUPPORT_NAMESPACE_MANAGEMENT
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.NAMESPACE_MA_AT))
    {
        //0x2000B
        pLogPage->adminEntries[cNamespaceManagement].b.CSUPP          = TRUE;
        pLogPage->adminEntries[cNamespaceManagement].b.LBCC           = TRUE;
        pLogPage->adminEntries[cNamespaceManagement].b.NIC            = TRUE;
        pLogPage->adminEntries[cNamespaceManagement].b.CSE            = CO_SUPPORT_CSE_MULT;
        //0x20005
        pLogPage->adminEntries[cNamespaceAttachment].b.CSUPP          = TRUE;
        pLogPage->adminEntries[cNamespaceAttachment].b.NCC            = TRUE;
        pLogPage->adminEntries[cNamespaceAttachment].b.CSE            = CO_SUPPORT_CSE_MULT;
    }
#endif

#if CO_SUPPORT_FW_DOWNLOAD
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.FW_DOWNLOAD))
    {
        //0x20011
        pLogPage->adminEntries[cFirmwareCommit].b.CSUPP               = TRUE;
        pLogPage->adminEntries[cFirmwareCommit].b.CCC                 = TRUE;
        pLogPage->adminEntries[cFirmwareCommit].b.CSE                 = CO_SUPPORT_CSE_MULT;
        //0x20001
        pLogPage->adminEntries[cFirmwareImageDownload].b.CSUPP        = TRUE;
        pLogPage->adminEntries[cFirmwareImageDownload].b.CSE          = CO_SUPPORT_CSE_MULT;
    }
#endif

#if CO_SUPPORT_DEVICE_SELF_TEST
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.DEVICE_ST))
    {
        //0x20001
        pLogPage->adminEntries[cSelfTest].b.CSUPP                     = TRUE;
        pLogPage->adminEntries[cSelfTest].b.CSE                       = CO_SUPPORT_CSE_MULT;
    }
#endif

#if CO_SUPPORT_DIRECTIVES
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.DIRECTIVES))
    {
        //0x00001
        pLogPage->adminEntries[cDirectiveSend].b.CSUPP                = TRUE;
        //0x00001
        pLogPage->adminEntries[cDirectiveReceive].b.CSUPP             = TRUE;
    }
#endif

#if CO_SUPPORT_VIRTUALIZATION
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.VIRTUALIZATION))
    {
        //0x00001
        pLogPage->adminEntries[cVirtualManagement].b.CSUPP            = TRUE;
    }
#endif

#if CO_SUPPORT_NVME_MI
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.NVME_MI))
    {
        //0x20001
        pLogPage->adminEntries[cNVMeMISend].b.CSUPP                   = TRUE;
        pLogPage->adminEntries[cNVMeMISend].b.CSE                     = CO_SUPPORT_CSE_MULT;
        //0x20001
        pLogPage->adminEntries[cNVMeMIReceive].b.CSUPP                = TRUE;
        pLogPage->adminEntries[cNVMeMIReceive].b.CSE                  = CO_SUPPORT_CSE_MULT;
    }
#endif

#if CO_SUPPORT_FORMAT
    //0x20007
    pLogPage->adminEntries[cFormatNvm].b.CSUPP                    = TRUE;
    pLogPage->adminEntries[cFormatNvm].b.LBCC                     = TRUE;
    pLogPage->adminEntries[cFormatNvm].b.NCC                      = TRUE;
    pLogPage->adminEntries[cFormatNvm].b.CSE                      = CO_SUPPORT_CSE_MULT;
#endif

#if CO_SUPPORT_SECURITY
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.SECURITY))
    {
        //0x20003
        pLogPage->adminEntries[cSecurityReceive].b.CSUPP              = TRUE;
        pLogPage->adminEntries[cSecurityReceive].b.LBCC               = 0; //TRUE;
        pLogPage->adminEntries[cSecurityReceive].b.CSE                = 0; //CO_SUPPORT_CSE_MULT;
        //0x20003
        pLogPage->adminEntries[cSecuritySend].b.CSUPP                 = TRUE;
        pLogPage->adminEntries[cSecuritySend].b.LBCC                  = 0; //TRUE;
        pLogPage->adminEntries[cSecuritySend].b.CSE                   = 0; //CO_SUPPORT_CSE_MULT;
    }
#endif
#if CO_SUPPORT_SANITIZE
    //0x20003
    pLogPage->adminEntries[cSanitize].b.CSUPP                     = TRUE;
    pLogPage->adminEntries[cSanitize].b.LBCC                      = TRUE;
    pLogPage->adminEntries[cSanitize].b.CSE                       = CO_SUPPORT_CSE_MULT;
#endif

#if CO_SUPPORT_GET_LBA_STATUS
    if ((!funId) || (funId && _nvmeIdentifyVF_OACS.GET_LBA_STATUS))
    {
        //0x00001
        pLogPage->adminEntries[cGetLBAStatus].b.CSUPP                 = TRUE;
    }
#endif

#if (NVME_RECOVERY_ENABLE == ENABLE)
    pLogPage->adminEntries[cRecovery].b.CSUPP                         = TRUE;
#endif

#if CO_SUPPORT_VENDORCMD
    if (!SYSINFO->d.MPInfo.d.VUCDisable)
    {
        pLogPage->adminEntries[0xfc].b.CSUPP                          = TRUE;
        pLogPage->adminEntries[0xfd].b.CSUPP                          = TRUE;
        pLogPage->adminEntries[0xfe].b.CSUPP                          = TRUE;
    }
#endif

    //NVM CMD
    pLogPage->ioEntries[cNvme_Flush].b.CSUPP                      = TRUE;

    pLogPage->ioEntries[cNvme_Write].b.CSUPP                      = TRUE;
    pLogPage->ioEntries[cNvme_Write].b.LBCC                       = TRUE;

    pLogPage->ioEntries[cNvme_Read].b.CSUPP                       = TRUE;

#if CO_SUPPORT_WRITE_UNCORRECTABLE
    //0x00003
    pLogPage->ioEntries[cNvme_WriteUncorrectable].b.CSUPP         = TRUE;
    pLogPage->ioEntries[cNvme_WriteUncorrectable].b.LBCC          = TRUE;
#endif

#if CO_SUPPORT_COMPARE
    pLogPage->ioEntries[cNvme_Compare].b.CSUPP                    = TRUE;
#endif

#if CO_SUPPORT_WRITE_ZEROES
    //0x00003
    pLogPage->ioEntries[cNvme_WriteZeroes].b.CSUPP                = TRUE;
    pLogPage->ioEntries[cNvme_WriteZeroes].b.LBCC                 = TRUE;
#endif

#if CO_SUPPORT_DATASET_MANAGEMENT
    //0x00003
    pLogPage->ioEntries[cNvme_DataSetManagement].b.CSUPP          = TRUE;
    pLogPage->ioEntries[cNvme_DataSetManagement].b.LBCC           = TRUE;
#endif

#if CO_SUPPORT_VERIFY
    pLogPage->ioEntries[cNvme_Verify].b.CSUPP                     = TRUE;
#endif

    return (cEcNoError);
}

#if CO_SUPPORT_DEVICE_SELF_TEST
//-----------------------------------------------------------------------------
/**
    Get log page - Command Device Self Test Log  (LID 0x06)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageDeviceSelfTestLog(LogPageDeviceSelfTestEntry_t* pLogPage)
{
    pLogPage->Operation  = gCurrDSTOperation;
    pLogPage->Completion = gCurrDSTCompletion;

    D_PRINTF("[GTLG] CurrDSTComplete|%2X\n", gCurrDSTCompletion);

    MEM_COPY((uint8_t*)&pLogPage->DSTResultData[0], (uint8_t*)&SYSINFO->d.LogInfo.d.LogDST.DSTLogEntry[0], sizeof(tDST_LOG_ENTRY) * 20);
    return (cEcNoError);
}
#endif


//-----------------------------------------------------------------------------
/**
    Get log page - Smart Health Information (LID 0x02)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_SMART
Error_t Send_Smart_Ipcc(uint8_t smart_option, uint8_t rae)
{
    MsgSmart_t pMsg        = {0};
    Error_t    result      = cEcNoError;
    pMsg.smart_option      = smart_option;
    pMsg.RAE               = rae;
    pMsg.internalOnly      = 1;
    pMsg.pCallBack         = (IpcCallback_t)NvmeCmd_SmartOpDoneMsg;
    gSmartInform.core_bmap = 0;
    gSmartSnapshotCoreBmap = 0;

    switch(smart_option)
    {
        case SMART_INIT_ADDR:
        {
            pMsg.host.opCode  = cIpcOpcSmart;
            pMsg.log_address1 = ((uint32_t)&gAdminNvmeRWlog) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
            if(result != cEcNoError)
            {
                Debug_Log(cLogHost, cLogError, ("[SMART] Send Host result:%d\n", result));
                return result;
            }

            pMsg.opCode       = cLutOpSmart;
            pMsg.log_address1 = ((uint32_t)&gAdminNvmelutlog) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;
            pMsg.log_address2 = ((uint32_t)&gAdminNvmeRWlog)  - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;
            result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
            if(result != cEcNoError)
            {
                Debug_Log(cLogHost, cLogError, ("[SMART] Send Lut result:%d\n", result));
                return result;
            }
            break;
        }
        case SMART_GETLOGE:
        case SMART_BACKUP:
        case SMART_CLEAR:
        {
            // Host
            pMsg.host.opCode = cIpcOpcSmart;
            result           = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
            if(result != cEcNoError)
            {
                Debug_Log(cLogHost, cLogError, ("[SMART] Send Host result:%d\n", result));
                return result;
            }
            gSmartInform.core_bmap |= BIT(Host_Main_CtrlBitmap);

            // Lut
            if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone))
            {
                pMsg.opCode = cLutOpSmart;
                result      = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
                if(result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] Send Lut result:%d\n", result));
                    return result;
                }
                gSmartInform.core_bmap |= BIT(Lut_CtrlBitmap);
            }

            break;
        }
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        case SMART_SNAPSHOT:
        {
            pMsg.pCallBack   = (IpcCallback_t)UpdatePersistentSmartEvent;
            pMsg.host.opCode = cIpcOpcSmart;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&pMsg);
            if(result != cEcNoError)
            {
                Debug_Log(cLogHost, cLogError, ("[SMART] Send Host result:%d\n", result));
                return result;
            }
            gSmartSnapshotCoreBmap |= BIT(Host_Main_CtrlBitmap);

            pMsg.opCode = cLutOpSmart;
            result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
            if(result != cEcNoError)
            {
                Debug_Log(cLogHost, cLogError, ("[SMART] Send Lut result:%d\n", result));
                return result;
            }
            gSmartSnapshotCoreBmap |= BIT(Lut_CtrlBitmap);

            break;
        }
        #endif
        default:
            Debug_Log(cLogCommon, cLogError, (" [SMART] No option|%d\n", smart_option));
            break;
    }

    return result;
}
#endif

#if CO_SUPPORT_LOGPAGE_SMART
static Error_t GetLogPageSmartHealthInformation(HostAdminCmdCtx_t* pCdb, uint32_t xferCnt, uint32_t NSID)
{

    Error_t result = cEcNoError;
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    gSmartInform.Ctx_address = pCdb;
    gSmartInform.xferSize    = (uint64_t)xferCnt;

    if (pCdb->miFlag)
    {
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageCommand_t*, NvmeCmd_GetAdminCmdPointer());

    if (pCdb == NULL)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
	{
        /*if (MAKE_U64(pNvmeAdminCmd->LPOU, pNvmeAdminCmd->LPOL) > (uint64_t)xferCnt)
        {
    //     #if 0 // enable this to pass TNVMe with V1.0 spec
    //        if (nsid == 0 || nsid>gNvmeIfMgr.numberOfNamespaces)
    //        {
    //            return MK_NVME_ERROR_CODE(cInvalidNamespaceOrFormat, cGenericCommandStatus, cNoMoreStatusInformation, cDoNotRetry);
    //        }
    //     #endif
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }*/
        gSmartInform.logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
        result = Send_Smart_Ipcc(SMART_GETLOGE, (uint8_t)pNvmeAdminCmd->RAE);
    }

    return result;
}
#endif
//#endif

#if CO_SUPPORT_LOGPAGE_SMART
//-----------------------------------------------------------------------------
/**
    CriticalWarningCheck
**/
//-----------------------------------------------------------------------------
void CriticalWarningCheck(void)
{
    U8 temp_type;
    S32 Temp;
    // bit0: Spare
    if (gAdminNvmelutlog.badPoolBlkCnt != 0)
    {
        #if (SUPPORT_READ_ONLY_MODE == FALSE)
        if (((gAdminNvmelutlog.badPoolBlkCnt * 100) / gAdminNvmelutlog.availableSpare) > AvaiSpareThreshold)
        {
            BIT_SET(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnSpare);
        }
        else
        {
            BIT_CLR(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnSpare);
        }
        #else
        if ((gAdminNvmelutlog.availableSpare) <= AvaiSpareThreshold)
        {
            BIT_SET(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnSpare);
        }
        else
        {
            BIT_CLR(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnSpare);
        }
        #endif
    }

    // bit1: Temperature
    for (temp_type = 0; temp_type < 3; temp_type++)
    {
        switch(temp_type){

            case cCompositeTemperature:
                Temp=smTempRawData.compTempRaw;
                break;
            case cTemperatureThresholdSensor1:
                Temp=smTempRawData.nandTempRaw+273;
                break;
            case cTemperatureThresholdSensor2:
                Temp=smTempRawData.dramTempRaw+273;
                break;
            /*
            case cTemperatureThresholdSensor3:
                break;
            case cTemperatureThresholdSensor4:
                break;
            case cTemperatureThresholdSensor5:
                break;
            case cTemperatureThresholdSensor6:
                break;
            case cTemperatureThresholdSensor7:
                break;
            case cTemperatureThresholdSensor8:
                break;
            */
        }
        if ((Temp > currentFeatureValue.temperatureThreshold[temp_type*2].TMPTH) || (Temp < currentFeatureValue.temperatureThreshold[temp_type*2+1].TMPTH))
        {
            BIT_SET(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnTemperature);
            break;
        }
        else
        {
            BIT_CLR(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnTemperature);
        }
    }

    // bit4: PLP
    #if 1
    if (smPlpCapWarning != PLP_CAP_WARNING_TAG)
    {
        BIT_CLR(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnPlpFail);
        //#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        //smSysInfo->d.LogInfo.d.LogPersistent.hardwareEvent[0].b.reliabilityFlag = FALSE;
        //#endif
    }
    else
    {
        BIT_SET(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, cCriticalWarnPlpFail);

        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        //if (!smSysInfo->d.LogInfo.d.LogPersistent.hardwareEvent[0].b.reliabilityFlag)
        //{
            UpdatePersistentHardwareEvent(cCRITICAL_WARN, 0);
            //smSysInfo->d.LogInfo.d.LogPersistent.hardwareEvent[0].b.reliabilityFlag = TRUE;
        //}
        #endif
    }
    #endif

    /*if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn && logMsgDumpType == cLogCritWarnMsgDump)
    {
        D_PRINTF("[GTLG] CriticalWarn|%X\n", SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn);
        D_PRINTF("[GTLG] AvailSP|%d T|%d BadPool|%d\n", smSysInfo->d.LogInfo.d.LogSmart.availableSpare, AvaiSpareThreshold, smBadPoolBlkCnt);
        D_PRINTF("[GTLG] MaxTmp|%d MinTmp|%d CurTmp|%d\n", gNvmeIfMgr.feature.currTemp.threshold[0][0], gNvmeIfMgr.feature.currTemp.threshold[0][1], Temp);
        D_PRINTF("[GTLG] ReadOnly|%d\n", (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn & cCriticalWarnReadOnly) ? TRUE : FALSE);
        D_PRINTF("[GTLG] PLPStat|%d\n", smSysInfo->d.LogInfo.d.LogSmart.smartCapHealth);
    }
    */

    if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
    {
        NvmeCmd_AsynchronousEventPeek(0, cSmartHealthStatus, cTemperatureAboveThreshold);
    }
}

Error_t UpdateGetLogPageSmartHealthInformation(LogPageSmartHealthInfoEntry_t* pLogPage,  MsgSmart2Admin* pMsg, uint64_t* transferSize)
{

    CriticalWarningCheck();

    //Just casual value
    pLogPage->criticalWarningSpareSpace             = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn >> 0;
    pLogPage->criticalWarningTemperature            = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn >> 1;
    pLogPage->criticalWarningMediaInternalError     = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn >> 2;
    pLogPage->criticalWarningReadOnlyMode           = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn >> 3;
    pLogPage->criticalWarningVolatileFail           = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn >> 4;
    pLogPage->temperature                           = smTempRawData.compTempRaw;
    #if (SUPPORT_READ_ONLY_MODE == FALSE)
    pLogPage->availableSpare                        = (gAdminNvmelutlog.badPoolBlkCnt < gAdminNvmelutlog.availableSpare) ? (100 - ((gAdminNvmelutlog.badPoolBlkCnt * 100) / gAdminNvmelutlog.availableSpare)) : 0;
    #else
    pLogPage->availableSpare                        = gAdminNvmelutlog.availableSpare;
    #endif
    pLogPage->availableSpareThreshold               = AvaiSpareThreshold;// 10% available

    if (smSrsVucInfo.operationMode != ADMIN_MODE)
    {
        if (gAdminNvmelutlog.availableSpare == 0)
        {
            smSrsVucInfo.operationMode = RO_MODE;
            Debug_Log(cLogNvme, cLogInfo, ("[ADMIN] RO_MODE  AvailableSpare = 0\n"));
        }
        else
        {
            smSrsVucInfo.operationMode = RW_MODE;
        }
    }

#if CO_SUPPORT_SRS_KIOXIA_VUC
    if(gAdminNvmelutlog.VUC_ChangePercentage_Set)
    {
        pLogPage->percentageUsed                        = gAdminNvmelutlog.VUC_PercentageUsedValue;
    }else
#endif
    {
        pLogPage->percentageUsed                        = gAdminNvmelutlog.percentageUsed;
    }
    pLogPage->dataUnitsRead[0]                      = gAdminNvmeRWlog.dataUnitsRead[0];
    pLogPage->dataUnitsRead[1]                      = gAdminNvmeRWlog.dataUnitsRead[1];
    pLogPage->dataUnitsWritten[0]                   = gAdminNvmeRWlog.dataUnitsWritten[0];
    pLogPage->dataUnitsWritten[1]                   = gAdminNvmeRWlog.dataUnitsWritten[1];
    pLogPage->hostReadCommands[0]                   = gAdminNvmeRWlog.hostReadCommands[0];
    pLogPage->hostReadCommands[1]                   = gAdminNvmeRWlog.hostReadCommands[1];
    pLogPage->hostWriteCommands[0]                  = gAdminNvmeRWlog.hostWriteCommands[0];
    pLogPage->hostWriteCommands[1]                  = gAdminNvmeRWlog.hostWriteCommands[1];
    pLogPage->controllerBusyTime[0]                 = ctrlBusyTime[0];
    pLogPage->controllerBusyTime[1]                 = ctrlBusyTime[1];
    pLogPage->powerCycles[0]                        = SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0];
    pLogPage->powerCycles[1]                        = SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[1];
    pLogPage->powerOnHours[0]                       = pwrOnHrs[0]; //need backup
    pLogPage->powerOnHours[1]                       = pwrOnHrs[1]; //need backup
    pLogPage->unsafeShutdowns[0]                    = SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0];
    pLogPage->unsafeShutdowns[1]                    = SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[1];
    pLogPage->mediaErrors[0]                        = SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD0FailCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD1FailCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryGCFailCnt;
    pLogPage->mediaErrors[1]                        = 0;

    pLogPage->numberofErrorInformationLogEntries[0] = SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount;
    pLogPage->warningCompositeTemperatureTime       = overHeatWarnTime;//SYSINFO->d.LogInfo.d.LogSmart.overHeatWarnTime;

    pLogPage->criticalCompositeTemperatureTime      = overHeatCritTime;//SYSINFO->d.LogInfo.d.LogSmart.overHeatCritTime;
    pLogPage->temperatureSensor1                    = smTempRawData.nandTempRaw+273;
    pLogPage->temperatureSensor2                    = smTempRawData.dramTempRaw+273;
    pLogPage->temperatureSensor3                    = (smTempRawData.btmNandTempRaw == 0xFF) ? 0 : (smTempRawData.btmNandTempRaw+273);
    pLogPage->temperatureSensor4                    = (smTempRawData.btmTempRaw == 0xFF) ? 0 : (smTempRawData.btmTempRaw+273);

    Debug_Log(cLogNvme, cLogInfo, ("[ADMIN] PwCyc:%x\n", U64_TO_U32_L(pLogPage->powerCycles[0])));

    return (cEcNoError);
}

void Core_SmartOneTimeInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initBootMode = pFwCfg->bootMode;
    //IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    if(initBootMode == cInitBootCold || initBootMode == cInitBootFwUpdated){
        if ((SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]!=0 || SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[1] != 0) &&SYSINFO->d.LogInfo.d.LogSmart.unsafePwrflag == false)//smSysInfo->d.LogInfo.d.LogFlags.unsafeFlag)
        {
            //if (smSysInfo->d.LogInfo.d.LogSmart.nvmeShutdownProcessed)
            //{
                //Enter panic state if incomplete shutdown
                /*#if(CO_SUPPORT_LOGPAGE_PANIC)
                D_PRINTF("[INCS] Enter incomplete shutdown\n");
                gCoreIncompleteShn = TRUE;
                #endif*/
                //smSysInfo->d.LogInfo.d.LogSmart.ocpIncompleteShutdown++;
            //}
            if(SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0]+1<SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0]){
                if(SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[1]+1>SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[1]){
                    SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[1]++;
                    SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0]++;
                }
            }else
                SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0]++;

            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            // Update Persistent Hardware Event (Unsafe Shutdown)
            Debug_Log(cLogNvme, cLogDebug, ("[PEL] Update Persistent Log Unsafe Shutdown Event\n"));
            UpdatePersistentHardwareEvent(cUNSAFE_SHN, 0);
            #endif

        }
        else
        {
        }

        if(SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]+1<SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]){
            if(SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[1]+1>SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[1]){
                SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[1]++;
                SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]++;
            }
        }else
            SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]++;
        //D_PRINTF("[SMRT] PwrCycle|%d\n", GET_B31_00(smSysInfo->d.LogInfo.d.LogSmart.pwrCycCnt));

        overHeatWarnTime = SYSINFO->d.LogInfo.d.LogSmart.overHeatWarnTime;
        overHeatCritTime = SYSINFO->d.LogInfo.d.LogSmart.overHeatCritTime;
        pwrOnHrs[0] = SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[0];
        pwrOnHrs[1] = SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[1];
        ctrlBusyTime[0] = SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[0];
        ctrlBusyTime[1] = SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[1];
        gAdminNvmeRWlog.dataUnitsRead[0]= SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0];
        gAdminNvmeRWlog.dataUnitsRead[1]= SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[1];
        gAdminNvmeRWlog.dataUnitsWritten[0] = SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0];
        gAdminNvmeRWlog.dataUnitsWritten[1] = SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[1];
        gAdminNvmeRWlog.hostReadCommands[0] = SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0];
        gAdminNvmeRWlog.hostReadCommands[1] = SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[1];
        gAdminNvmeRWlog.hostWriteCommands[0] = SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0];
        gAdminNvmeRWlog.hostWriteCommands[1] = SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[1];

        gAdminNvmelutlog.badPoolBlkCnt = SYSINFO->d.LogInfo.d.LogSmart.badPoolBlkCnt;
        gAdminNvmelutlog.availableSpare = SYSINFO->d.LogInfo.d.LogSmart.availableSpare;
        gAdminNvmelutlog.percentageUsed = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;

        if (gAdminNvmelutlog.badPoolBlkCnt != 0)
        {
            Debug_Log(cLogNvme, cLogInfo, ("[ADMN] PS|%d AVASPARE|%d, BAD CNT|%d\n", gAdminNvmelutlog.percentageUsed, gAdminNvmelutlog.availableSpare, gAdminNvmelutlog.badPoolBlkCnt));
        }

        if (smSrsVucInfo.operationMode != ADMIN_MODE)
        {
            #if (SUPPORT_READ_ONLY_MODE == TRUE)
            if ((gAdminNvmelutlog.availableSpare == 0) && (smReadOnly == TRUE)) //Prevent first boot enter read only mode
            {
                smSrsVucInfo.operationMode = RO_MODE;
                Debug_Log(cLogNvme, cLogInfo, ("[ADMIN] RO_MODE  AvailableSpare = 0\n"));
            }
            else
            #endif
            {
                smSrsVucInfo.operationMode = RW_MODE;
            }
        }
    }
    SYSINFO->d.LogInfo.d.LogSmart.unsafePwrflag=false;
    SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
}

void NvmeCmd_SmartOpDoneMsg(IpcAdminStatusEntry_t* pHcmdMsg)
{
    HostAdminCmdCtx_t* pHostCmd = NULL;
    void* pLogPage              = NULL;
    uint64_t transferSize       = 0;
    MsgSmart2Admin* pMsg = (MsgSmart2Admin *)pHcmdMsg;

    gSmartInform.core_bmap &= ~BIT(pMsg->smart_Bitmap);

    if(gSmartInform.core_bmap != 0)
    {
        return;
    }

    switch(pMsg->smart_option)
    {
        case SMART_GETLOGE:
            pHostCmd     = (HostAdminCmdCtx_t *)gSmartInform.Ctx_address;
            transferSize = (uint64_t)gSmartInform.xferSize;
            pLogPage     = (void*)gAdminCmdResMgr.pAdminXferBuff;

            pHostCmd->ctx.error = UpdateGetLogPageSmartHealthInformation((LogPageSmartHealthInfoEntry_t *)pLogPage, pMsg, &transferSize);
            if (pHostCmd->ctx.error == cEcNoError)
            {
                if (!pMsg->RAE)
                {
                    BIT_CLR(gNvmeIfMgr.asyncEventMask, BIT(cLidSmartHealthInformation));
                    gNvmeIfMgr.queuedError = cEcNoError;
                }
                HostProtocol_TransferAdminData(pHostCmd, (pLogPage + gSmartInform.logPageOffset), (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
            }

            pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
            ADMIN_OVERLAP_DONE();
            Debug_Log(cLogCommon, cLogInfo,("[SMART] Get Log Page Done\n"));

        case SMART_BACKUP:
            SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)Nvme_Admin_smartbackup_CallBack, FALSE);
            break;

        case SMART_CLEAR:
            SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)Nvme_Admin_ClearSmart_CallBack, FALSE);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    NvmeCmd_GetLogPageDone

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void Nvme_Admin_smartbackup_CallBack(void* pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t *)pcmd;

    SYSINFO->d.LogInfo.d.LogSmart.overHeatWarnTime = overHeatWarnTime;
    SYSINFO->d.LogInfo.d.LogSmart.overHeatCritTime = overHeatCritTime;
    SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[0]      = pwrOnHrs[0];
    SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[1]      = pwrOnHrs[1];
    SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[0]  = ctrlBusyTime[0];
    SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[1]  = ctrlBusyTime[1];

    SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0] = gAdminNvmeRWlog.dataUnitsRead[0];
    SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[1] = gAdminNvmeRWlog.dataUnitsRead[1];
    SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0] = gAdminNvmeRWlog.dataUnitsWritten[0];
    SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[1] = gAdminNvmeRWlog.dataUnitsWritten[1];
    SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0] = gAdminNvmeRWlog.hostReadCommands[0];
    SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[1] = gAdminNvmeRWlog.hostReadCommands[1];
    SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0] = gAdminNvmeRWlog.hostWriteCommands[0];
    SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[1] = gAdminNvmeRWlog.hostWriteCommands[1];

    SYSINFO->d.LogInfo.d.LogSmart.badPoolBlkCnt       = gAdminNvmelutlog.badPoolBlkCnt;
    SYSINFO->d.LogInfo.d.LogSmart.availableSpare      = gAdminNvmelutlog.availableSpare;
    SYSINFO->d.LogInfo.d.LogSmart.percentageUsed      = gAdminNvmelutlog.percentageUsed;

    SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
}
//-----------------------------------------------------------------------------
/**
    NvmeCmd_GetLogPageDone

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void Nvme_Admin_ClearSmart_CallBack(void* pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t *)pcmd;

    #if 0
    SYSINFO->d.Telemetry.smartClear.TotalReadSectorCount+=gAdminNvmeRWlog.dataUnitsRead[0];
    SYSINFO->d.Telemetry.smartClear.TotalWriteSectorCount+=gAdminNvmeRWlog.dataUnitsWritten[0];
    SYSINFO->d.Telemetry.smartClear.NumberofReadCommands+=gAdminNvmeRWlog.hostReadCommands[0];
    SYSINFO->d.Telemetry.smartClear.NumberofWriteCommands+=gAdminNvmeRWlog.hostWriteCommands[0];
    SYSINFO->d.Telemetry.smartClear.PowerOnSeconds+=(pwrOnHrs[0]*3600+pwrOnSec);
    SYSINFO->d.Telemetry.smartClear.ControllerBusyTime+=ctrlBusyTime[0];
    SYSINFO->d.Telemetry.smartClear.PowerCycleCount = (uint32_t)SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0];
    #endif

    SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[0]        = 0;
    SYSINFO->d.LogInfo.d.LogSmart.pwrOnSec           = 0;
    SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[0]    = 0;
    SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0]       = 0;
    SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0]       = 0;
    SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0]       = 0;
    SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0]       = 0;
    SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt[0] = 0;
    SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0]       = 0;
    SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitRd   = 0;
    SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitWr   = 0;
    SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount = 0;
    InitErrorInfoLogList();

    gAdminNvmeRWlog.dataUnitsRead[0]     = 0;
    gAdminNvmeRWlog.dataUnitsWritten[0]  = 0;
    gAdminNvmeRWlog.hostReadCommands[0]  = 0;
    gAdminNvmeRWlog.hostWriteCommands[0] = 0;

    pwrOnHrs[0]     = 0;
    pwrOnSec        = 0;
    ctrlBusyTime[0] = 0;

    SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
}
#endif

//-----------------------------------------------------------------------------
/**
    NvmeCmd_GetLog Smart Add

**/
//-----------------------------------------------------------------------------
#if (CO_SUPPORT_SMART_ADD)
tADMIN_CMD_STATUS UpdateSmartAddLogPage(HostAdminCmdCtx_t* pHcmdMsg)
{
    HostAdminCmdCtx_t* pHostCmd = NULL;
    void* pLogPage              = NULL;
    uint64_t transferSize       = 0;
    uint16_t percntage          = 0;
    uint8_t  wearLevelNormal    = 0;
    extern uint32_t pcieError[NUMBER_OF_HW_PCIE_PORT][TotalErr];

    if      (smTempRawData.throttlingLevel == cClk_Div_MT_1) percntage = 56;
    else if (smTempRawData.throttlingLevel == cClk_Div_MT_2) percntage = 1;

    MsgSmart2Admin *pMsg = (MsgSmart2Admin *)pHcmdMsg;

    gSmartAddInform.core_bmap &= ~BIT(pMsg->smart_Bitmap);
    Debug_Log(cLogCommon, cLogInfo, (" [SMART] SMART-ADD core_bmap:%x, pMsg->smart_Bitmap|%x\n", gSmartAddInform.core_bmap, pMsg->smart_Bitmap));

    if(gSmartAddInform.core_bmap != 0)
    {
        return ADMIN_CMD_POSTPONE;
    }

    switch (pMsg->smart_option)
    {
        case SMART_GETLOGE:
            pHostCmd     = (HostAdminCmdCtx_t *)gSmartAddInform.Ctx_address;
            transferSize = (uint64_t)gSmartAddInform.xferSize;
            pLogPage     = (void*)gAdminCmdResMgr.pAdminXferBuff;
            Debug_Log(cLogCommon, cLogInfo, (" [SMART] SMART-ADD pHostCmd:%x, transferSize|%x, pLogPage|%x\n", pHostCmd, transferSize, pLogPage));

            #if (SMART_ADD_SOLIDIGM)
            // TODO Fill Data from SYSINFO
            gSmartAddLogPage.id_ab                      = 0xab;
            gSmartAddLogPage.programFailCount_nor       = 100;
            gSmartAddLogPage.programFailCount_raw       = SYSINFO->d.LogInfo.d.LogSmartAdd.programFailCount_raw;

            gSmartAddLogPage.id_ac                      = 0xac;
            gSmartAddLogPage.eraseFailCount_nor         = 100;
            gSmartAddLogPage.eraseFailCount_raw         = SYSINFO->d.LogInfo.d.LogSmartAdd.eraseFailCount_raw;

            // Need to check
            gSmartAddLogPage.id_ad                      = 0xad;
            gSmartAddLogPage.wearLevelingCount_nor      = 75;
            gSmartAddLogPage.wearLevelingCount_min      = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingCount_min;
            gSmartAddLogPage.wearLevelingCount_max      = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingCount_max;
            gSmartAddLogPage.wearLevelingCount_avg      = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingCount_avg;

            gSmartAddLogPage.id_b8                      = 0xb8;
            gSmartAddLogPage.e2eErrorDetectionCount_nor = 100;
            gSmartAddLogPage.e2eErrorDetectionCount_raw = SYSINFO->d.LogInfo.d.LogSmartAdd.e2eErrorDetectionCount_raw;

            gSmartAddLogPage.id_c7                      = 0xc7;
            gSmartAddLogPage.crcErrorCount_nor          = 0;
            gSmartAddLogPage.crcErrorCount_raw          = 0; //not support

            gSmartAddLogPage.id_e2                      = 0xe2;
            gSmartAddLogPage.mediaWearPercentage_nor    = 100;
            gSmartAddLogPage.mediaWearPercentage_raw    = 0;

            gSmartAddLogPage.id_e3                      = 0xe3;
            gSmartAddLogPage.hostReads_nor              = 100;
            gSmartAddLogPage.hostReads_raw              = SYSINFO->d.LogInfo.d.LogSmartAdd.hostReads_raw;

            gSmartAddLogPage.id_e4                      = 0xe4;
            gSmartAddLogPage.timedWorkload_nor          = 0;
            gSmartAddLogPage.timedWorkload_raw          = 0;

            gSmartAddLogPage.id_ea                      = 0xea;
            gSmartAddLogPage.thermalThrottleStatus_nor  = 100;
            gSmartAddLogPage.thermalThrottleStatus_pct  = percntage;
            gSmartAddLogPage.thermalThrottleStatus_cnt  = smTempRawData.throttlingLevel;

            gSmartAddLogPage.id_f0                      = 0xf0;
            gSmartAddLogPage.retryBufOverflowCount_nor  = 0;
            gSmartAddLogPage.retryBufOverflowCount_raw  = 0;

            gSmartAddLogPage.id_f3                      = 0xf3;
            gSmartAddLogPage.pllLockLossCount_nor       = 0;
            gSmartAddLogPage.pllLockLossCount_raw       = 0;

            gSmartAddLogPage.id_f4                      = 0xf4;
            gSmartAddLogPage.nandBytesWritten_nor       = 100;
            gSmartAddLogPage.nandBytesWritten_raw       = SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw * 8;

            gSmartAddLogPage.id_f5                      = 0xf5;
            gSmartAddLogPage.hostBytesWritten_nor       = 100;
            gSmartAddLogPage.hostBytesWritten_raw       = SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw;

            gSmartAddLogPage.id_f6                      = 0xf6;
            gSmartAddLogPage.hostContextWearUsed_nor    = 0;
            gSmartAddLogPage.hostContextWearUsed_raw    = 0;
            #else
            gSmartAddLogPage.smartAdd[cItemProgramFailCnt].id                   = 0xAB;
            gSmartAddLogPage.smartAdd[cItemProgramFailCnt].normalized           = 100;
            gSmartAddLogPage.smartAdd[cItemProgramFailCnt].raw                  = SYSINFO->d.LogInfo.d.LogSmartAdd.programFailCount_raw;

            gSmartAddLogPage.smartAdd[cItemEraseFailCnt].id                     = 0xAC;
            gSmartAddLogPage.smartAdd[cItemEraseFailCnt].normalized             = 100;
            gSmartAddLogPage.smartAdd[cItemEraseFailCnt].raw                    = SYSINFO->d.LogInfo.d.LogSmartAdd.eraseFailCount_raw;

            if (SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcTotal != 0)
            {
                wearLevelNormal = 100 - ((((uint32_t)(SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcMax)) * 100) / SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcTotal);
            }
            gSmartAddLogPage.smartAdd[cItemWearLevelingCnt].id                  = 0xAD;
            gSmartAddLogPage.smartAdd[cItemWearLevelingCnt].normalized          = wearLevelNormal;
            gSmartAddLogPage.smartAdd[cItemWearLevelingCnt].wearLevel.max       = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcMax;
            gSmartAddLogPage.smartAdd[cItemWearLevelingCnt].wearLevel.min       = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcMin;
            gSmartAddLogPage.smartAdd[cItemWearLevelingCnt].wearLevel.avg       = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingEcAvg;

            gSmartAddLogPage.smartAdd[cItemE2eErrDetectCnt].id                  = 0xB8;
            gSmartAddLogPage.smartAdd[cItemE2eErrDetectCnt].normalized          = 100;
            gSmartAddLogPage.smartAdd[cItemE2eErrDetectCnt].e2eErr.guardFail    = SYSINFO->d.LogInfo.d.LogSmartAdd.piGuardFail;
            gSmartAddLogPage.smartAdd[cItemE2eErrDetectCnt].e2eErr.appTagFail   = SYSINFO->d.LogInfo.d.LogSmartAdd.piAppTagFail;
            gSmartAddLogPage.smartAdd[cItemE2eErrDetectCnt].e2eErr.reftagFail   = SYSINFO->d.LogInfo.d.LogSmartAdd.piReftagFail;

            gSmartAddLogPage.smartAdd[cItemCrcErrCnt].id                        = 0xC7;
            gSmartAddLogPage.smartAdd[cItemCrcErrCnt].normalized                = 100;
            gSmartAddLogPage.smartAdd[cItemCrcErrCnt].raw                       = pcieError[cPciePort0][Ecrc] + SYSINFO->d.LogInfo.d.LogSmartAdd.pcieEcrcErr;

            gSmartAddLogPage.smartAdd[cItemNandBytesWritten].id                 = 0xF4;
            gSmartAddLogPage.smartAdd[cItemNandBytesWritten].normalized         = 100;
            gSmartAddLogPage.smartAdd[cItemNandBytesWritten].raw                = SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw * 8;

            gSmartAddLogPage.smartAdd[cItemHostBytesWritten].id                 = 0xF5;
            gSmartAddLogPage.smartAdd[cItemHostBytesWritten].normalized         = 100;
            gSmartAddLogPage.smartAdd[cItemHostBytesWritten].raw                = SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw;

            gSmartAddLogPage.smartAdd[cItemReallocatedSectorCnt].id             = 0x05;
            gSmartAddLogPage.smartAdd[cItemReallocatedSectorCnt].normalized     = 0;
            gSmartAddLogPage.smartAdd[cItemReallocatedSectorCnt].raw            = 0;

            gSmartAddLogPage.smartAdd[cItemUncerrSectorCnt].id                  = 0xC6;
            gSmartAddLogPage.smartAdd[cItemUncerrSectorCnt].normalized          = 100;
            gSmartAddLogPage.smartAdd[cItemUncerrSectorCnt].raw                 = SYSINFO->d.LogInfo.d.LogSmartAdd.uncerrSectorCnt;

            gSmartAddLogPage.smartAdd[cItemNandEccDetectCnt].id                 = 0xE1;
            gSmartAddLogPage.smartAdd[cItemNandEccDetectCnt].normalized         = 100;
            gSmartAddLogPage.smartAdd[cItemNandEccDetectCnt].raw                = SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[0].detectCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[1].detectCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[2].detectCnt;

            gSmartAddLogPage.smartAdd[cItemNandEccCorrectionCnt].id             = 0xE2;
            gSmartAddLogPage.smartAdd[cItemNandEccCorrectionCnt].normalized     = 100;
            gSmartAddLogPage.smartAdd[cItemNandEccCorrectionCnt].raw            = SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[0].correctionCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[1].correctionCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[2].correctionCnt;

            gSmartAddLogPage.smartAdd[cItemGcCnt].id                            = 0xED;
            gSmartAddLogPage.smartAdd[cItemGcCnt].normalized                    = 100;
            gSmartAddLogPage.smartAdd[cItemGcCnt].raw                           = SYSINFO->d.LogInfo.d.LogSmartAdd.gcCnt;

            gSmartAddLogPage.smartAdd[cItemDramUeccDetectCnt].id                = 0xDD;
            gSmartAddLogPage.smartAdd[cItemDramUeccDetectCnt].normalized        = 100;
            gSmartAddLogPage.smartAdd[cItemDramUeccDetectCnt].dramEcc.oneBitErr = (uint16_t)(SYSINFO->d.LogInfo.d.LogSmart.dram1BitErrorCount + smDram1bitErrorCnt);
            gSmartAddLogPage.smartAdd[cItemDramUeccDetectCnt].dramEcc.twoBitErr = (uint16_t)(SYSINFO->d.LogInfo.d.LogSmart.dram2BitErrorCount + smDram2bitErrorCnt);

            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].id                = 0xDE;
            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].normalized        = 100;
            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].sramEcc.axiErr    = 0;
            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].sramEcc.eccErr    = (SYSINFO->d.LogInfo.d.LogSmart.Sram1BitErrorCount + SYSINFO->d.LogInfo.d.LogSmart.Sram2BitErrorCount);
            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].sramEcc.eccErr   += (smSram1bitErrorCnt + smSram2bitErrorCnt);
            gSmartAddLogPage.smartAdd[cItemSramUeccDetectCnt].sramEcc.parityErr = 0;

            gSmartAddLogPage.smartAdd[cItemRaidRecoveryFailCnt].id              = 0xFF;
            gSmartAddLogPage.smartAdd[cItemRaidRecoveryFailCnt].normalized      = 100;
            gSmartAddLogPage.smartAdd[cItemRaidRecoveryFailCnt].raw             = SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD0FailCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD1FailCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryGCFailCnt;

            gSmartAddLogPage.smartAdd[cItemInflightCmd].id                      = 0xFA;
            gSmartAddLogPage.smartAdd[cItemInflightCmd].normalized              = 100;
            gSmartAddLogPage.smartAdd[cItemInflightCmd].inflight.RCmd           = (SYSINFO->d.LogInfo.d.LogSmartAdd.InflightRD0Cmd + SYSINFO->d.LogInfo.d.LogSmartAdd.InflightRD1Cmd);
            gSmartAddLogPage.smartAdd[cItemInflightCmd].inflight.WCmd           = SYSINFO->d.LogInfo.d.LogSmartAdd.InflightWCmd;
            gSmartAddLogPage.smartAdd[cItemInflightCmd].inflight.ADCmd          = SYSINFO->d.LogInfo.d.LogSmartAdd.InflightADCmd;

            gSmartAddLogPage.smartAdd[cItemInternalE2eDectCnt].id               = 0xFB;
            gSmartAddLogPage.smartAdd[cItemInternalE2eDectCnt].normalized       = 0;
            gSmartAddLogPage.smartAdd[cItemInternalE2eDectCnt].raw              = 0;

            gSmartAddLogPage.smartAdd[cItemDieFailCnt].id                       = 0xFC;
            gSmartAddLogPage.smartAdd[cItemDieFailCnt].normalized               = 100;
            gSmartAddLogPage.smartAdd[cItemDieFailCnt].raw                      = SYSINFO->d.LogInfo.d.LogSmartAdd.dieFailCnt;

            gSmartAddLogPage.smartAdd[cItemWearLevelingExecCnt].id              = 0xEA;
            gSmartAddLogPage.smartAdd[cItemWearLevelingExecCnt].normalized      = 100;
            gSmartAddLogPage.smartAdd[cItemWearLevelingExecCnt].raw             = SYSINFO->d.LogInfo.d.LogSmartAdd.wll.wearLevelingCount;

            gSmartAddLogPage.smartAdd[cItemReadDisturbCnt].id                   = 0xEB;
            gSmartAddLogPage.smartAdd[cItemReadDisturbCnt].normalized           = 100;
            gSmartAddLogPage.smartAdd[cItemReadDisturbCnt].raw                  = SYSINFO->d.LogInfo.d.LogSmartAdd.npd.readDisturbRefreshCnt + SYSINFO->d.LogInfo.d.LogSmartAdd.npd.scanReadRefreshCnt;

            gSmartAddLogPage.smartAdd[cItemDataRetentionCnt].id                 = 0xEC;
            gSmartAddLogPage.smartAdd[cItemDataRetentionCnt].normalized         = 100;
            gSmartAddLogPage.smartAdd[cItemDataRetentionCnt].raw                = SYSINFO->d.LogInfo.d.LogSmartAdd.npd.patrolReadRefreshCnt;
            #endif

            MEM_COPY(pLogPage, &gSmartAddLogPage, sizeof(LogPageSmartAddEntry_t));

            if (pHostCmd->ctx.error == cEcNoError)
            {
                HostProtocol_TransferAdminData(pHostCmd, (pLogPage), (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
            }
            pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
            ADMIN_OVERLAP_DONE();

            Debug_Log(cLogMediaBuffer, cLogInfo, ("[ADMIN] Smart_Add_Done\n"));

        case SMART_BACKUP:
            SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            break;

        default:
            break;
    }

    return ADMIN_CMD_COMPLETE;
}

Error_t GetLogPageSmartAdd(HostAdminCmdCtx_t *pCdb, uint64_t transferSize)
{
    Error_t result = cEcNoError;
    gSmartAddInform.Ctx_address = pCdb;
    gSmartAddInform.xferSize    = transferSize;

    // Check MI suppport

    // Error handle
    if (pCdb == NULL)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        result = Send_SmartAdd_Ipcc(SMART_GETLOGE);
    }

    return result;
}

Error_t Send_SmartAdd_Ipcc(uint8_t smart_option)
{
    MsgSmart_t pMsg           = {0};
    Error_t    result         = cEcNoError;
    pMsg.smart_option         = smart_option;
    pMsg.RAE                  = 0;
    pMsg.internalOnly         = 1;
    pMsg.pCallBack            = (IpcCallback_t)UpdateSmartAddLogPage;
    gSmartAddInform.core_bmap = 0;

    // Admin Inflignt Command count
    SYSINFO->d.LogInfo.d.LogSmartAdd.InflightADCmd = gADCmdCnt;

    switch(smart_option)
    {
        case SMART_GETLOGE:
        case SMART_BACKUP:
        {
            // Host
            if (CHK_INIT_BMP(CPU_FUNC_HOST_MAIN, cInitBmpHostSrvLoop))
            {
                pMsg.host.opCode = cIpcOpcSmartAdd;
                result           = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&pMsg);
                if (result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] SMART-ADD Send Host result:%d\n", result));
                    return result;
                }
                gSmartAddInform.core_bmap |= BIT(CPU_FUNC_HOST_MAIN);
            }

            // Buff
            if (CHK_INIT_BMP(CPU_FUNC_BUFF_MAIN, cInitBmpBuffInitDone))
            {
                pMsg.opCode = cBufferOpSmartAdd;
                result      = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
                if (result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] SMART-ADD Send Buff result:%d\n", result));
                    return result;
                }
                gSmartAddInform.core_bmap |= BIT(CPU_FUNC_BUFF_MAIN);
            }

            // Lut
            if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutSrvLoop))
            {
                pMsg.opCode = cLutOpSmartAdd;
                result      = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
                if (result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] SMART-ADD Send lut result:%d\n", result));
                    return result;
                }
                gSmartAddInform.core_bmap |= BIT(CPU_FUNC_LUT_MAIN);
            }

            // Data0
            if (CHK_INIT_BMP(CPU_FUNC_DATA0_MAIN, cInitBmpDataSrvLoop))
            {
                pMsg.opCode = cMcSmartAdd;
                result      = HostAdmin_SendIpcMessage(cAdDa0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
                if (result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] SMART-ADD Send Data0 result:%d\n", result));
                    return result;
                }
                gSmartAddInform.core_bmap |= BIT(CPU_FUNC_DATA0_MAIN);
            }

            // Data1
            if (CHK_INIT_BMP(CPU_FUNC_DATA1_MAIN, cInitBmpDataSrvLoop))
            {
                pMsg.opCode = cMcSmartAdd;
                result      = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pMsg);
                if (result != cEcNoError)
                {
                    Debug_Log(cLogHost, cLogError, ("[SMART] SMART-ADD Send Data1 result:%d\n", result));
                    return result;
                }
                gSmartAddInform.core_bmap |= BIT(CPU_FUNC_DATA1_MAIN);
            }

            break;
        }
        default:
            Debug_Log(cLogCommon, cLogError, (" [SMART] SMART-ADD No option|%d\n", smart_option));
            break;
    }

    return result;
}


#endif
