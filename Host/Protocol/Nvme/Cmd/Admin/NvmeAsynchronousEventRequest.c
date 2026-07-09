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

#include "CacheInc.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeAdminCommands.h"

#include "NvmeAsynchronousEventRequest.h"
#include "HalNvmeDatm.h"
#include "MemIo.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "NvmeFeatures.h"
#include "NvmeGetLogPage.h"
#include "ErrorInformationLog.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "HalNvmeController.h"
#include "NvmeSanitize.h"
#include "LutMain.h"
#include "TraceLogRecord.h"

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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static void  Asynchronous_PushTo(AsyncState state, AsyncQ_t* pAsync, bool head);
static AsyncQ_t* Asynchronous_PopFrom(AsyncState state, bool head);
static AsyncQ_t* Asynchronous_FetchAndDelete(AsyncState state, uint32_t id, uint8_t mode);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA HostIfMgr_t            gHostIfMgr;

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
extern NvmeFeatures_t currentFeatureValue;
extern NvmeSmartLutLog_t gAdminNvmelutlog;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Asynchronous Push to Host Pool
**/
//-----------------------------------------------------------------------------

void Asynchronous_LoadfromStatic(HostIfMgr_t *ptr)
{
    // MEM_COPY(&gHostIfMgr            , (void*)&ptr->gHostIfMgr           , sizeof(HostIfMgr_t));
    for (uint8_t oldAsynIdx = 0; oldAsynIdx < ASYNC_TOTAL_NUM; oldAsynIdx++)
    {
        AsyncQ_t *pOldAsyncCmd = &ptr->gAsyncQ.cmd[oldAsynIdx];
        AsyncQ_t *pAsyncCmd = NULL;
        if (pOldAsyncCmd->used == TRUE)
        {
            uint8_t funId = pOldAsyncCmd->dw0Id.b.FID;

            for (uint8_t index = 0; index < ASYNC_TOTAL_NUM; index++)
            {
                if (gHostIfMgr.gAsyncQ.cmd[index].used == FALSE)
                {
                    pAsyncCmd = (AsyncQ_t *)&gHostIfMgr.gAsyncQ.cmd[index];
                    gHostIfMgr.gAsyncQ.cmd[index].used = TRUE;
                    gHostIfMgr.gAsyncQ.count[funId]++;
                    break;
                }
            }

            if (pAsyncCmd != NULL)
            {
                pAsyncCmd->dw0Id.all = pOldAsyncCmd->dw0Id.all;
                // Debug_Log(cLogCommon, cLogInfo, ("[AER] F.Q|%d.%d PID.CID|%d.%d\n", pAsyncCmd->dw0Id.b.FID, pAsyncCmd->dw0Id.b.SQID, pAsyncCmd->dw0Id.b.PID, pAsyncCmd->dw0Id.b.CID));
                Asynchronous_PushTo(cHAsyncWait, pAsyncCmd, FALSE);
            }
            else
            {
                ASSERT(0);
            }
        }
    }
}

static void Asynchronous_PushTo(AsyncState state, AsyncQ_t *pAsync, bool head)
{

    BEGIN_CS;

    // make sure the cmd queue is not in any list
    //ASSERT2(pAsync->dlink.prev==NULL, state);

    gHostIfMgr.stateList[state].count++;
    if (head)   DlAddToHead(&gHostIfMgr.stateList[state].headTail, &pAsync->dlink);
    else        DlAddToTail(&gHostIfMgr.stateList[state].headTail, &pAsync->dlink);

    END_CS;
}

static AsyncQ_t* Asynchronous_PopFrom(AsyncState state, bool head)
{
    DlinkEntry_t* pEntry;
    AsyncQ_t* pAsync;

    if (gHostIfMgr.stateList[state].count==0) return(NULL);

    BEGIN_CS;

    gHostIfMgr.stateList[state].count--;

    pEntry = (head) ? ((DlinkEntry_t*)DlPopFromHead(&gHostIfMgr.stateList[state].headTail))
                    : ((DlinkEntry_t*)DlPopFromTail(&gHostIfMgr.stateList[state].headTail));

    pAsync = (AsyncQ_t*)((uint8_t*)pEntry);
    pAsync->dlink.prev = NULL;          // NULL mark for debugging
    pAsync->dlink.next = (void*)state;  // state id  for debugging

    END_CS;

    return (pAsync);
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Fetch
**/
//-----------------------------------------------------------------------------
static AsyncQ_t* Asynchronous_FetchAndDelete(AsyncState state, uint32_t id, uint8_t mode)
{
    AsyncQ_t* pAsync = NULL;
    uint16_t  cnt;
    uint16_t  totalCnt = gHostIfMgr.stateList[state].count;

    for (cnt = 0; cnt < totalCnt; cnt++)
    {
        pAsync = Asynchronous_PopFrom(state, TRUE);
        if ((pAsync->dw0Id.b.FID == id && mode == CONDITION_FID) ||
            (pAsync->dw0Id.b.CID == id && mode == CONDITION_CID))
        {
            return pAsync;
        }
        else if (pAsync->dw0Id.b.FID == id && mode == CONDITION_FID_KEEP)
        {
            gHostIfMgr.gAsyncQ.count[pAsync->dw0Id.b.FID]--;
            MEM_CLR(pAsync, sizeof(AsyncQ_t));
        }
        else
        {
            Asynchronous_PushTo(state, pAsync, FALSE);
        }
    }

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    Asynchronous init all cmd and status
**/
//-----------------------------------------------------------------------------
void Asynchronous_Reset(AsyncState pool, uint8_t allInit, uint32_t fid)
{
    uint32_t index;

    if (allInit)
    {
        for (index = pool; index <= cHAsyncReport; index++)
        {
            DlInit(&gHostIfMgr.stateList[index].headTail);
            gHostIfMgr.stateList[index].count = 0;
        }

        MEM_CLR(&gHostIfMgr.gAsyncQ, sizeof(AsyncBrief_t));
    }
    else
    {
        Asynchronous_FetchAndDelete(pool, fid, CONDITION_FID_KEEP);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Asynchronous Event Request - Admin 0Ch

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AsynchronousEventRequest(HostAdminCmdCtx_t* pHostCmd)
{
    AsyncQ_t* pAsyncCmd = NULL;
    uint32_t  index;
    uint32_t  funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    NvmeAdminAERCommand_t* pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminAERCommand_t*, &pHostCmd->adminCmd);

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] AER FID=%2X CID=%X count=%4X nsid:%x adw1:%x\n", funId, pHostCmd->ctx.cmdId, 
        gHostIfMgr.gAsyncQ.count[funId], pNvmeAdminCmd->DW9_0.NSID, pHostCmd->adminCmd.ADW[1]));

    if (pNvmeAdminCmd->DW9_0.NSID)     //NVMe-PTC 6.0
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    // Find free ASYNC by FID
    if (gHostIfMgr.gAsyncQ.count[funId] < NVME_ASYNC_EVENT_LIMIT)
    {
        for (index = 0; index < ASYNC_TOTAL_NUM; index++)
        {
            if (gHostIfMgr.gAsyncQ.cmd[index].used == FALSE)
            {
                pAsyncCmd = (AsyncQ_t*)&gHostIfMgr.gAsyncQ.cmd[index];
                gHostIfMgr.gAsyncQ.cmd[index].used = TRUE;
                gHostIfMgr.gAsyncQ.count[funId]++;
                break;
            }
        }

        if (pAsyncCmd != NULL)
        {
            pAsyncCmd->dw0Id.b.SQID = pHostCmd->sdb.SQID;
            pAsyncCmd->dw0Id.b.FID  = pHostCmd->sdb.FID;
            pAsyncCmd->dw0Id.b.PID  = pHostCmd->sdb.PID;
            pAsyncCmd->dw0Id.b.CID  = pHostCmd->sdb.CID;

            Asynchronous_PushTo(cHAsyncWait, pAsyncCmd, FALSE);

            Debug_Log(cLogNvme, cLogInfo,("[ASYN] intCmdId=%X_%X adminCmdCnt[%X]=%X\n", 
                gNvmeIfMgr.intCmdId[1], gNvmeIfMgr.intCmdId[0], pHostCmd->sdb.FID, gNvmeIfMgr.adminCmdCnt[pHostCmd->sdb.FID]));

            BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pHostCmd->intCmdId);

            BEGIN_CS
            if (0 != gNvmeIfMgr.adminCmdCnt[pHostCmd->sdb.FID])
            {
                gNvmeIfMgr.adminCmdCnt[pHostCmd->sdb.FID]--;
                gADCmdCnt--;
            }
            END_CS

            if (gNvmeIfMgr.queuedError != cEcNoError)
            {
                AsynchronousEventErrorStatus(gNvmeIfMgr.queuedErrorId, gNvmeIfMgr.queuedError);
                gNvmeIfMgr.queuedError = 0;
            }
        }
        else
        {
            pHostCmd->ctx.error = cEcError;
        }

        /*if (gNvmeIfMgr.queuedError != cEcNoError)
        {
            pHostCmd->ctx.error = gNvmeIfMgr.queuedError;
            gNvmeIfMgr.queuedError = cEcNoError;
            if (Nvme_IsAerErrorCode(pHostCmd->ctx.error))
            {
                NvmeCmd_AsynchronousEventPeek(pHostCmd->ctx.cmdId, cErrorStatus, pHostCmd->ctx.error);
            }
            else
            {
                NvmeCmd_AsynchronousEventPeek(pHostCmd->ctx.cmdId, cVendorSpecificStatus, pHostCmd->ctx.error);
            }
        }*/

    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cAsynchronousEventRequestLimitExceeded, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event notification

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AsynchronousEventNotification(AsyncQ_t* pAsyncCmd)
{
    uint32_t  funcId = pAsyncCmd->dw0Id.b.FID;
    uint8_t   vendorLogIdx = 0;
    NvmeSdb_t sdb = {0};
    Error_t   error;

    sdb.SQID = pAsyncCmd->dw0Id.b.SQID;
    sdb.FID  = pAsyncCmd->dw0Id.b.FID;
    sdb.PID  = pAsyncCmd->dw0Id.b.PID;
    sdb.CID  = pAsyncCmd->dw0Id.b.CID;

    if (pAsyncCmd->abortFlag == TRUE)
    {
        Debug_Log(cLogErrorLog, cLogError, ("[ASYN] Abort Cid|%x\n", pAsyncCmd->dw0Id.b.CID));
        error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        Debug_Log(cLogErrorLog, cLogError, ("[ASYN] Event Notification Fun[%02X], status[%x]\n", funcId, pAsyncCmd->status));
        TRACELOG_RECORD_INFO(cTrAsynStatus, &pAsyncCmd->status, 4);

        MEM_COPY(&sdb.DW0, &pAsyncCmd->status, sizeof(AsyEventCplDw0_t));
        error = cEcNoError;
        
        if (pAsyncCmd->status.logPage < 32)
        {
            BIT_SET(gNvmeIfMgr.asyncEventMask, BIT(pAsyncCmd->status.logPage));
        }

        if (pAsyncCmd->status.type == cVendorSpecificStatus)
        {
            vendorLogIdx = pAsyncCmd->status.logPage -0xC0;
            BIT_SET(gHostIfMgr.gAsyncEventInfo.VendorAsyncMask.all, BIT(vendorLogIdx));
        }
    }

    NvmeCmd_AdminComplete(NULL, INVALID_NVME_CID, &sdb, error);
    MEM_CLR(pAsyncCmd, sizeof(AsyncQ_t));
    gHostIfMgr.gAsyncQ.count[funcId]--;
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Check

    @param[out]  U16   Asynchronous Event Type
**/
//-----------------------------------------------------------------------------
AsyEventCplDw0_t NvmeCmd_AsynchronousEventCheck(uint8_t type, uint32_t info)
{
    AsyEventCplDw0_t asyStatus = {0};
    //------------------------------------------------------------
    // Error Info
    //------------------------------------------------------------
    if (type == cErrorStatus)
    {
        //if (info != cEcNoError)
        {
            asyStatus.logPage   = cLidErrorInformation; //(type == cErrorStatus)? cLidErrorInformation:0;
            asyStatus.type      = type;
            asyStatus.info      = info & 0xff;
            return asyStatus;
        }
    }

    if (type == cNotice)
    {
        //------------------------------------------------------------
        // Firmware Activataion (report it if device is updating firmware)
        //------------------------------------------------------------
        if ((info == cFirmwareActivationStarting) && (currentFeatureValue.asynchronousEventConfiguration.FirmwareActivationNotices))
        {
            //if ((gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_NOW) || (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_READY_RBT))
            {
                asyStatus.logPage = cLidFirmwareSlotInformation;
                asyStatus.type    = cNotice;
                asyStatus.info    = cFirmwareActivationStarting;
                return asyStatus;
            }
        }

        //------------------------------------------------------------
        // Namespace Attribute change (report it if device is updating firmware)
        //------------------------------------------------------------
        #if (CO_SUPPORT_NAMESPACE_MANAGEMENT)
        if (info == cNamespaceAttributeChanged)
        {
            if (currentFeatureValue.asynchronousEventConfiguration.NamespaceAttributeNotices)
            {
                for (uint8_t nsid = 0; nsid < SUP_NUM_OF_NAMESPACES; nsid++)
                {
                    if (gNvmeIfMgr.NsMgr.ns[nsid].change == TRUE)
                    {
                        asyStatus.logPage = cLidChangeNamespaceList;
                        asyStatus.type    = cNotice;
                        asyStatus.info    = cNamespaceAttributeChanged;
                        break;
                    }
                }

                return asyStatus;
            }
        }
        #endif

        //------------------------------------------------------------
        // Telemetry Log Changed (report it if Content has been updated)
        //------------------------------------------------------------
        #if 0 //(CO_SUPPORT_LOGPAGE_TELEMETRY)
        if ((info == cTelemetryLogChanged) && (currentFeatureValue.asynchronousEventConfiguration.TelemetryLogNotices))
        {
            if (SYSINFO->d.LogInfo.d.LogTEL.dataAvailable)  //TODO: Wait for the telemetry ready
            {
                asyStatus.logPage = cLidTelemetryControllerInit;
                asyStatus.type    = cNotice;
                asyStatus.info    = cTelemetryLogChanged;
                return asyStatus;
            }
        }
        #endif
        //------------------------------------------------------------
        // LBA Status Information Alert
        //------------------------------------------------------------
        if (info == cLBAStatusInformationAlert)
        {
            asyStatus.logPage = cLidLbaStatusInfromation;
            asyStatus.type    = cNotice;
            asyStatus.info    = cLBAStatusInformationAlert;
        }
    }

    if (type == cIoCommandSetSpecificStatus)
    {
        #if(CO_SUPPORT_SANITIZE)
        if(gSanitizeMgr.dataAvaliable)
        {
            asyStatus.logPage = cLidSanitizeStatus;
            asyStatus.type    = cIoCommandSetSpecificStatus;
            asyStatus.info    = cSanitizeOperationCpl;
        }
        #endif
    }


    if (type == cSmartHealthStatus)
    {
        //------------------------------------------------------------
        // Available spared space (report it if below threshold)
        //------------------------------------------------------------
        if (currentFeatureValue.asynchronousEventConfiguration.SMARTHealthCriticalWarnings & cCriticalWarnSpare)
        {
            //TODO: Wait for the SMART ready
            #if (AvaiSpareThreshold != 0)
                if (gAdminNvmelutlog.badPoolBlkCnt != 0)
                {
                    if (((gAdminNvmelutlog.badPoolBlkCnt * 100) / gAdminNvmelutlog.availableSpare) > AvaiSpareThreshold)
                    {
                        asyStatus.logPage = cLidSmartHealthInformation;
                        asyStatus.type    = cSmartHealthStatus;
                        asyStatus.info    = cSpareBelowThreshold;
                        return asyStatus;
                    }
                }
            #endif
        }

        //------------------------------------------------------------
        // Device Temperature (report it if over threshold)
        //------------------------------------------------------------
        if (currentFeatureValue.asynchronousEventConfiguration.SMARTHealthCriticalWarnings & cCriticalWarnTemperature)
        {
            //TODO: Wait for the SMART ready
            if ((SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn) & (cCriticalWarnTemperature))
            {
                asyStatus.logPage = cLidSmartHealthInformation;
                asyStatus.type    = cSmartHealthStatus;
                asyStatus.info    = cTemperatureAboveThreshold;
                return asyStatus;
            }
        }

        //------------------------------------------------------------
        // Read Only Mode Check (report it if entered)
        //------------------------------------------------------------
        if (currentFeatureValue.asynchronousEventConfiguration.SMARTHealthCriticalWarnings & cCriticalWarnReadOnly)
        {
            //TODO: Wait for the SMART ready
            if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn & cCriticalWarnReadOnly)
            {
                asyStatus.logPage = cLidSmartHealthInformation;
                asyStatus.type    = cSmartHealthStatus;
                asyStatus.info    = cDeviceReliability;
                return asyStatus;
            }
        }

        //------------------------------------------------------------
        // Volatile Backup Check (report it if PLP status NG)
        //------------------------------------------------------------
        #if 1//(_PLP_ == PLP_INT)
        if (currentFeatureValue.asynchronousEventConfiguration.SMARTHealthCriticalWarnings & cCriticalWarnPlpFail)
        {
            //TODO: Wait for the SMART/PLP ready
            if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn & cCriticalWarnPlpFail)
            {
                asyStatus.logPage = cLidSmartHealthInformation;
                asyStatus.type    = cSmartHealthStatus;
                asyStatus.info    = cDeviceReliability;
                return asyStatus;
            }
        }
        #endif
    }
    return asyStatus;
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Peek

    @param[out]  U16 Check AsyEvent and Push to Report pool
**/
//-----------------------------------------------------------------------------
uint16_t NvmeCmd_AsynchronousEventPeek(uint32_t cmdId, uint8_t type, uint32_t info)
{
    AsyncQ_t*         pAsyncCmd = NULL;
    AsyEventCplDw0_t  asyStatus;
    uint32_t          funcId;
    uint8_t           vendorLogIdx = 0;
    //TODO: the function id which need report to host

    funcId = (NVME_GET_FUNCTION_INDEX(cmdId) > ASYNC_SRIOV_TOTAL_FUNC) ? 0 : NVME_GET_FUNCTION_INDEX(cmdId);

    if (gHostIfMgr.gAsyncQ.count[funcId] == 0) return FALSE;

    asyStatus = NvmeCmd_AsynchronousEventCheck(type, info);

    // test if event notification is masked due to pending GetLog command
    if ((GET_BIT(gNvmeIfMgr.asyncEventMask, asyStatus.logPage) == 0) && (asyStatus.logPage != 0))
    {
        pAsyncCmd = Asynchronous_FetchAndDelete(cHAsyncWait, funcId, CONDITION_FID);

        if (pAsyncCmd == NULL) return FALSE;


        pAsyncCmd->fptr   = (HcmdHandler_t)NvmeCmd_AsynchronousEventNotification;
        pAsyncCmd->status = asyStatus;

        Asynchronous_PushTo(cHAsyncReport ,pAsyncCmd, FALSE);

        if (info == cEcAerWriteToInvalidDoorbell)
        {
            return TRUE;
        }
        else
        {
            return NvmeCmd_ASY_RETURN_INFO_TYPE(pAsyncCmd->status.info, pAsyncCmd->status.type);
        }
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Report
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AsynchronousEventReport(void)
{
    AsyncQ_t* pAsyncCmd;

    Debug_Log(cLogNvme, cLogInfo,("%s\n", __FUNCTION__));

    pAsyncCmd = Asynchronous_PopFrom(cHAsyncReport, TRUE);

    ASSERT(pAsyncCmd!=NULL);

    pAsyncCmd->fptr(pAsyncCmd);
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Handling
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AsyncEventHandling(void)
{
    static TimerTick_t sAsyncTick = 0;

    if(!sAsyncTick)
    {
        sAsyncTick = HalTimer_ReadGlobalTimerTick();
    }

    if(HalTimer_GetElapsedTimeMsec(sAsyncTick) > 5000)
    {
        sAsyncTick = HalTimer_ReadGlobalTimerTick();
        if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
        {
            NvmeCmd_AsynchronousEventPeek(0, cSmartHealthStatus, 0);
        }
    }

    if (gHostIfMgr.stateList[cHAsyncReport].count)
    {
        NvmeCmd_AsynchronousEventReport();
    }
}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event Abort
**/
//-----------------------------------------------------------------------------
Error_t NvmeCmd_AsynchronousEventAbort(uint32_t cmdId)
{
    AsyncQ_t* pAsyncCmd = NULL;
    if (gHostIfMgr.stateList[cHAsyncWait].count == 0) return cEcError;

    pAsyncCmd = Asynchronous_FetchAndDelete(cHAsyncWait, cmdId, CONDITION_CID);

    if (pAsyncCmd == NULL) return cEcError;

    pAsyncCmd->abortFlag = TRUE;

    NvmeCmd_AsynchronousEventNotification(pAsyncCmd);

    return cEcNoError;

}

//-----------------------------------------------------------------------------
/**
    Asynchronous Event - error status

    @param[in]  cmdId       command identifier
    @param[in]  error       error status code
**/
//-----------------------------------------------------------------------------
void AsynchronousEventErrorStatus(uint32_t cmdId, uint32_t error)
{
    Debug_Log(cLogNvme, cLogDebug, ("%s cmdId = 0x%x, error = 0x%x\n", __FUNCTION__, cmdId, error));

    if (Nvme_IsAerErrorCode(error))
    {
        // Extended error information is provided as part of an asynchronous event with an Error status type
        BuildErrorInfoLogEntry(FALSE, FALSE, 0, NULL, error);

        // AEN
        if (!NvmeCmd_AsynchronousEventPeek(cmdId, cErrorStatus, error))
        {
            gNvmeIfMgr.queuedError   = error; // deferred error status notification
            gNvmeIfMgr.queuedErrorId = cmdId;
            Debug_Log(cLogNvme, cLogDebug, ("%s gNvmeIfMgr.queuedError = 0x%x\n", __FUNCTION__, gNvmeIfMgr.queuedError));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Notify to host persistent internal error.

    @param[in]  errorCode       internal error code
**/
//-----------------------------------------------------------------------------
void NotifyPersistentInternalError(uint32_t errorCode)
{
    Debug_Log(cLogNvme, cLogInfo, ("%s errorCode = 0x%x reset:%x\n", __FUNCTION__, errorCode, gNvmeIfMgr.syncHostReset[0]));

    if (gNvmeIfMgr.syncHostReset[0])
    {
        return;
    }

    AsynchronousEventErrorStatus(0, cEcAerPersistentInternalError);

    // Update Persistent Hardware Event (Controller Fatal Status)
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentHardwareEvent(cCNT_FATAL, 0);
    #endif
    HalNvme_ControllerSetCstsCfs(0); // set controller fatal error
}

//-----------------------------------------------------------------------------
/**
    Clear Specific type Asynchronous Event
**/
//-----------------------------------------------------------------------------
Error_t NvmeCmd_AsynchronousEventClear(uint8_t asyncEventType)
{
    AsyncQ_t* pAsyncCmd = NULL;
    DlinkEntry_t* pEntry;
    if (gHostIfMgr.stateList[cHAsyncReport].count == 0) return cEcError;

    while((pAsyncCmd = Asynchronous_PopFrom(cHAsyncReport, TRUE)) != NULL)
    {
        if(pAsyncCmd->status.type == asyncEventType)
        {
            uint32_t  funcId = pAsyncCmd->dw0Id.b.FID;
            //MEM_CLR(pAsyncCmd, sizeof(AsyncQ_t));
            Asynchronous_PushTo(cHAsyncWait, pAsyncCmd, FALSE);
            break;
        }
        else
        {
            Asynchronous_PushTo(cHAsyncReport, pAsyncCmd, FALSE);
        }

    }

    return cEcNoError;

}

//-----------------------------------------------------------------------------
/**
    Outstanding Commands Aborted after Reset
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AsynchronousOutstandingAborted(uint32_t funId)
{
    AsyncQ_t* pAsyncCmd = NULL;

    while((pAsyncCmd = Asynchronous_PopFrom(cHAsyncWait, TRUE)) != NULL)
    {
        if (pAsyncCmd->dw0Id.b.FID == funId)
        {
            pAsyncCmd->abortFlag = TRUE;
            NvmeCmd_AsynchronousEventNotification(pAsyncCmd);
        }
        else
        {
            Asynchronous_PushTo(cHAsyncWait, pAsyncCmd, FALSE);
        }
    }
}

