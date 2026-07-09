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
#include "AdminProcessorIpc.h"
#include "NvmeSanitize.h"
#include "NvmeAdminInc.h"
#include "NvmeGetLogPage.h"
#include "NvmeAsynchronousEventRequest.h"
#include "SysInfo.h"
#include "NvmeDeviceSelfTest.h"
#include "SharedVarsApi.h"
#include "PersistentEventLog.h"
#include "DebugDump.h"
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
#if CO_SUPPORT_SANITIZE
Error_t GetLogPageSanitize(HostAdminCmdCtx_t* pHostCmd, LogPageSanitizeStatus_t* pLogPage, uint64_t transferSize);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
extern NvmeRWLog_t gAdminNvmeRWlog;
extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void SanitizeMgrInit(void)
{
    if (SYSINFO->d.Header.d.SubHeader[cSiAreaNVMeData].d.dwValidTag != SI_TAG_NVME)
    {
        MEM_CLR(&gSanitizeMgr, sizeof(SanitizeMgr_t));
        gSanitizeMgr.sstatus      = SAN_STATUS_INIT;
        gSanitizeMgr.gDataErase   = TRUE;
        gSanitizeMgr.sanitizeProg = DWORD_MASK;

        SYSINFO->d.Header.d.SubHeader[cSiAreaNVMeData].d.dwValidTag = SI_TAG_NVME;
    }
    else
    {
        MEM_COPY(&gSanitizeMgr, &SYSINFO->d.NVMeData.d.SanitizeMgr, sizeof(SanitizeMgr_t));
    }

    Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] SanitizeInit DW10:%x, status:%x\n", gSanitizeMgr.sanitizeDW10, gSanitizeMgr.sstatus));

    gSanitizeMgr.timerTrigger = FALSE;
    gSanitizeMgr.timerActive  = FALSE;
    gSanitizeMgr.cpl2Buf      = FALSE;

    if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
    {
        gSanitizeMgr.powerCycle = SANITIZE_PC_DETECT;
    }
}

Error_t CheckLogPage(HostAdminCmdCtx_t* pHostCmd, uint8_t LID)
{
    Error_t result = cEcNoError;

    switch (LID)
    {
        case cLidErrorInformation:
        case cLidSmartHealthInformation:
        case cLidChangeNamespaceList:
        #if NVME_SANITIZE_CAP
        case cLidSanitizeStatus:
        #endif
            break;

        default:
            if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            }
            else if (gSanitizeMgr.sstatus == SAN_STATUS_FAILED)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeFailed, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }

            result = cEcError;
            break;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    Send Sanitize Msg to other core

    @param[in]  pHostCmd   Host command queue pointer
    @param[in]  qid        IPCC Queue ID
**/
//-----------------------------------------------------------------------------

Error_t SendSanitizeMsg(HostAdminCmdCtx_t* pHostCmd, uint32_t qid, uint32_t opCode, uint8_t type)
{
    Error_t result = cEcNoError;
    NvmeAdminSanitize_t* pNvmeAdminCmd;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    if (pHostCmd->miFlag)
        pNvmeAdminCmd = (NvmeAdminSanitize_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSanitize_t *, NvmeCmd_GetAdminCmdPointer());

    switch(qid)
    {
        case cAdHp_SqAdminStatus:
        case cAdDa1_SqAdminStatus:
        case cAdBuff_SqAdminStatus:
        case cAdLut_SqAdminStatus:
        case cAdEx_SqAdminStatus:
            ipcAdminCmdEntry    = (IpcAdminCmdEntry_t)
            {
                .internalOnly   = 1,
                .hostCmdId      = pHostCmd->intCmdId,
                .pCallBackState = (type == SANITIZE_TYPE_LOG)?(IpcCallbackState_t)(UpdateSanitizeLogPage):(IpcCallbackState_t)(&NvmeCmd_ProcessSanitize),
                .opCode         = opCode,
                .isMiCmd        = pHostCmd->miFlag,
                .internal.opc   = opCode,
            };

            ipcAdminCmdEntry.internal.sanitizeReq.sanitizeDW10     = gSanitizeMgr.sanitizeDW10;
            ipcAdminCmdEntry.internal.sanitizeReq.overwritePattern = gSanitizeMgr.overwritePattern;
            ipcAdminCmdEntry.internal.sanitizeReq.type             = type;
            ipcAdminCmdEntry.internal.sanitizeReq.sstatus          = gSanitizeMgr.sstatus;
            ipcAdminCmdEntry.internal.sanitizeReq.logTask          = pHostCmd->logTask;
            result = HostAdmin_SendIpcMessage(qid, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        break;

        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        break;
    }


    return result;
}

//-----------------------------------------------------------------------------
/**
    Process Sanitize PowerCycle Event
**/
//-----------------------------------------------------------------------------
Error_t SanitizePowerCycleEvent(HostAdminCmdCtx_t* pHostCmd)
{
    Error_t  result = cEcNoError;
    uint32_t intCmdId;

    for (intCmdId = 0; intCmdId < ADMIN_MAX_INT_CMD_CNT; intCmdId++)
    {
        if (!BA_TESTB_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId))
        {
            BA_SET_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId);
            break;
        }
    }

    if (intCmdId >= ADMIN_MAX_INT_CMD_CNT)
    {
        return cEcOutOfResources;
    }

    pHostCmd             = &gHostAdminCmd[intCmdId];
    MEM_CLR(pHostCmd, sizeof(HostAdminCmdCtx_t));
    pHostCmd->ctx.cmdId |= (uint32_t)intCmdId;
    pHostCmd->ctx.error  = cEcNoError;
    pHostCmd->intCmdId   = (uint32_t)intCmdId;
    SetHcmdId(((HostCmd_t*)&pHostCmd->ctx), intCmdId);

    pHostCmd->nextStep   = SANITIZE_SYSINFO_ERROR_LOCK;

    NvmeCmd_ProcessSanitize(pHostCmd, NULL);

    return result;
}

//-----------------------------------------------------------------------------
/**
    Process Sanitize state machine
**/
//-----------------------------------------------------------------------------
tADMIN_CMD_STATUS  NvmeCmd_ProcessSanitize(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry)
{
    NvmeAdminSanitize_t* pNvmeAdminCmd;
    NvmeErrorLogInfoEntry_t *pErrorLogInfoEntry;
    DlinkEntry_t *pEntry;
    uint32_t status = 0, sanact;
    uint32_t miFlag = FALSE;

    if (pHostCmd->miFlag || ((pIpcStsEntry != NULL) && pIpcStsEntry->isMiCmd))
    {
        miFlag = TRUE;

        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
        gMiAdminXferType = pHostCmd->miXferType;

        gMiAdminInfo[gMiAdminXferType].miBufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminSanitize_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSanitize_t *, NvmeCmd_GetAdminCmdPointer());

    if ((smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH) && (gSanitizeMgr.powerCycle == SANITIZE_PC_DETECT))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Sanitize PowerCycle Event start\n"));
        gSanitizeMgr.powerCycle = SANITIZE_PC_PROCESS;
    }

    TraceLogSanitizeProcess_t TraceLogSanitizeProcess = {0};

    TraceLogSanitizeProcess.cmdId            = pHostCmd->intCmdId;
    TraceLogSanitizeProcess.nextStep         = pHostCmd->nextStep;
    TraceLogSanitizeProcess.sanitizeStatus   = gSanitizeMgr.sanitizeStatus;
    TraceLogSanitizeProcess.sanitizeInternal = gSanitizeMgr.sanitizeInternal;
    TraceLogSanitizeProcess.sanitizeDW10     = gSanitizeMgr.sanitizeDW10;
    TraceLogSanitizeProcess.overwritePattern = gSanitizeMgr.overwritePattern;

    TRACELOG_RECORD_INFO(cTrSanitzeProcess, &TraceLogSanitizeProcess, sizeof(TraceLogSanitizeProcess_t));

    sanact = (gSanitizeMgr.powerCycle == SANITIZE_PC_PROCESS) ? gSanitizeMgr.sanact : pNvmeAdminCmd->sanitize.sanact;

    switch(pHostCmd->nextStep)
    {
        //Step 1. Clear error log lba field
        case SANITIZE_SYSINFO_ERROR_LOCK:
            if (!DlIsEmpty(&SYSINFO->d.LogInfo.d.LogError.errorInfoEntryList))
            {
                DL_FOR_EACH(pEntry, &SYSINFO->d.LogInfo.d.LogError.errorInfoEntryList)
                {
                    pErrorLogInfoEntry = STR_PTR_FROM_MEMBER(pEntry, NvmeErrorLogInfoEntry_t, dlink);
                    pErrorLogInfoEntry->errorInformationLogEntry.lba = 0;
                }
            }

            status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_ProcessSanitize, FALSE, TRUE, miFlag);

            if(status == SYSINFO_ERR_NONRESOURCE)
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sysinfo Lock error no resource\n"));
            }

            pHostCmd->nextStep = SANITIZE_SYSINFO_ERROR_WRITE;
        break;

        case SANITIZE_SYSINFO_ERROR_WRITE:
            gSanitizeMgr.reqId = pIpcStsEntry->param0;
            status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, gSanitizeMgr.reqId, (U32)NvmeCmd_ProcessSanitize, FALSE, TRUE, miFlag);
            if(status == SYSINFO_ERR_NONRESOURCE)
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sysinfo Unlock error no resource\n"));
            }

            pHostCmd->nextStep = SANITIZE_2HOST;
        break;

        //Step 2. Send to Host
        case SANITIZE_2HOST:
            SendSanitizeMsg(pHostCmd, cAdHp_SqAdminStatus, cIpcOpcSanitize, SANITIZE_TYPE_CMD);

            #if (TCG_ENABLE)
            pHostCmd->nextStep = SANITIZE_2LUT;
            #else
            pHostCmd->nextStep = SANITIZE_2DATA;
            #endif
        break;

        #if (TCG_ENABLE)
        case SANITIZE_2LUT:
            SendSanitizeMsg(pHostCmd, cAdLut_SqAdminStatus, cLutOpSanitizeDealloc, SANITIZE_TYPE_CMD);
            pHostCmd->nextStep = (sanact == SANACT_CRYPTO_ERASE) ? SANITIZE_2EXTRA : SANITIZE_2BUFFER;
        break;
        #else
        //Step 3. Send to Data
        case SANITIZE_2DATA:
            SendSanitizeMsg(pHostCmd, cAdDa1_SqAdminStatus, cMcSanitize, SANITIZE_TYPE_CMD);
            pHostCmd->nextStep = (sanact == SANACT_CRYPTO_ERASE) ? SANITIZE_2EXTRA : SANITIZE_2BUFFER;
        break;
        #endif

        //Step 4. Send to Extra
        case SANITIZE_2EXTRA:
            SendSanitizeMsg(pHostCmd, cAdEx_SqAdminStatus, cExtraOpFdeSanitize, SANITIZE_TYPE_CMD);
            pHostCmd->nextStep = SANITIZE_2BUFFER;
        break;

        //Step 5. Send to Buffer
        case SANITIZE_2BUFFER:
            SendSanitizeMsg(pHostCmd, cAdBuff_SqAdminStatus, cBufferOpSanitize, SANITIZE_TYPE_CMD);
            pHostCmd->nextStep = SANITIZE_CPL_2BUFFER;
        break;

        case SANITIZE_CPL_2BUFFER:
            if ((sanact == SANACT_BLOCK_ERASE) || (sanact == SANACT_OVER_WRITE) || (sanact == SANACT_CRYPTO_ERASE))
            {
                gSanitizeMgr.timerActive  = TRUE;
                gSanitizeMgr.sanitizeProg = pIpcStsEntry->sanitize_cpl_sts.sanitizeProg;
            }

            gSanitizeMgr.sstatus = pIpcStsEntry->sanitize_cpl_sts.sstatus;
            gSanitizeMgr.cpl2Buf = TRUE;
            //pHostCmd->nextStep   = SANITIZE_SYSINFO_LOCK;

        case SANITIZE_SYSINFO_LOCK:
            status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_ProcessSanitize, FALSE, TRUE, miFlag);

            if(status == SYSINFO_ERR_NONRESOURCE)
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sysinfo Lock error no resource\n"));
            }

            pHostCmd->nextStep = SANITIZE_SYSINFO_WRITE;
        break;

        case SANITIZE_SYSINFO_WRITE:
            gSanitizeMgr.reqId = pIpcStsEntry->param0;
            MEM_COPY(&SYSINFO->d.NVMeData.d.SanitizeMgr, &gSanitizeMgr, sizeof(SanitizeMgr_t));

            status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, gSanitizeMgr.reqId, (U32)NvmeCmd_ProcessSanitize, FALSE, TRUE, miFlag);

            if(status == SYSINFO_ERR_NONRESOURCE)
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sysinfo Unlock error no resource\n"));
            }

            pHostCmd->nextStep = SANITIZE_DONE;
        break;

        case SANITIZE_DONE:
            if ((gSanitizeMgr.sstatus == SAN_STATUS_SUCCESS)||
                (gSanitizeMgr.sstatus == SAN_STATUS_FAILED))
            {

                /*if (config.pwrOnCtrl.nvmeEnable[Index])
                {
                    CALL_OVL(asyncEventCheckSanitizePort(0, Index), OVL2);
                }*/

                if (gSanitizeMgr.sstatus == SAN_STATUS_SUCCESS)
                {
                    //TODO: Send to data?
                    //SendSanitizeMsg(pHostCmd, cAdDa1_SqAdminStatus, cMcSanitize, SANITIZE_TYPE_CMD);
                }
                else
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeFailed, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }

                // Send to Host
                SendSanitizeMsg(pHostCmd, cAdHp_SqAdminStatus, cIpcOpcSanitize, SANITIZE_TYPE_CMD);
                #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
                UpdatePersistentSanitizeCompletetion();
                #endif
            }

            if (gSanitizeMgr.powerCycle == SANITIZE_PC_PROCESS)
            {
                gSanitizeMgr.powerCycle = SANITIZE_PC_NORMAL;
            }
            else
            {
                ADMIN_OVERLAP_DONE();
            }

            BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pHostCmd->intCmdId);

            if (miFlag)
                TransferMiResp(pHostCmd, NULL, 0x0);
            return ADMIN_CMD_COMPLETE;
        break;

        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        break;
    }

    return ADMIN_CMD_POSTPONE;
}
//-----------------------------------------------------------------------------
/**
    Sanitize command handler (84h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_Sanitize(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminSanitize_t* pNvmeAdminCmd;
    // SharedVarApi_SetLedPattern(c1000ms);

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType    = pHostCmd->miXferType;
        gMiAdminInfo[gMiAdminXferType].miBufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminSanitize_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];

        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSanitize_t *, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogNvme, cLogAllLevels,("[CMD ] %s ACT=%X_%X DW10=%X Status=%X\n", "Sanitize", pNvmeAdminCmd->sanitize.sanact, gSanitizeMgr.sanact, pNvmeAdminCmd->sanitize.sanitizeDW10, gSanitizeMgr.sstatus));

    if (pNvmeAdminCmd->DW9_0.NSID != 0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((_nvmeIdentifyController.SANICAP_NDI == 1) && (pNvmeAdminCmd->sanitize.noDeallocate == 1))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((gNvmeIfMgr.commitAction == FW_CA1_REPLACE_RESET_ACT) || (gNvmeIfMgr.commitAction == FW_CA2_NOT_REP_RESET_ACT))
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cFirmwareActivationRequiresReset, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
        return;
    }

    if ((gSanitizeMgr.sstatus == SAN_STATUS_FAILED) && (!gSanitizeMgr.ause))
    {
        if ((pNvmeAdminCmd->sanitize.ause)||(pNvmeAdminCmd->sanitize.sanact == SANACT_EXIT_FAILURE))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if ((gSanitizeMgr.sanact == SANACT_EXIT_FAILURE) && (gSanitizeMgr.sstatus != SAN_STATUS_FAILED))
    {
        gSanitizeMgr.sstatus = SAN_STATUS_SUCCESS;
    }

    if ( (pNvmeAdminCmd->sanitize.sanact == SANACT_EXIT_FAILURE)
    #if (NVME_SANITIZE_CAP & SUP_BLOCK_ERASE)
       ||(pNvmeAdminCmd->sanitize.sanact == SANACT_BLOCK_ERASE)
    #endif
    #if (NVME_SANITIZE_CAP & SUP_OVERWRITE)
       ||(pNvmeAdminCmd->sanitize.sanact == SANACT_OVER_WRITE)
    #endif
    #if (NVME_SANITIZE_CAP & SUP_CRYPTO_ERASE)
       ||(pNvmeAdminCmd->sanitize.sanact == SANACT_CRYPTO_ERASE)
    #endif
       )
       {
            ADMIN_OVERLAP_REQ();

        #if CO_SUPPORT_DEVICE_SELF_TEST
            DST_Completion(cDSTAbortSanitize);
        #endif
           //TODO: Need to consider Self Test handle
           if(pNvmeAdminCmd->sanitize.sanact == SANACT_EXIT_FAILURE)
           {
               gSanitizeMgr.sanitizeDW10 = pNvmeAdminCmd->sanitize.sanitizeDW10;  // ??
               gSanitizeMgr.sstatus      = SAN_STATUS_SUCCESS;
               //TODO: send to lut data buffer?
               pHostCmd->nextStep        = SANITIZE_2BUFFER;
           }
           else
           {
               //Clear sanitize async event
               NvmeCmd_AsynchronousEventClear(cIoCommandSetSpecificStatus);
               gSanitizeMgr.sanitizeDW10     = pNvmeAdminCmd->sanitize.sanitizeDW10;
               gSanitizeMgr.overwritePattern = pNvmeAdminCmd->sanitize.overwritePattern;
               gSanitizeMgr.sanitizeProg     = 0;
               gSanitizeMgr.sstatus          = SAN_STATUS_OPERATION;
               pHostCmd->nextStep            = SANITIZE_SYSINFO_ERROR_LOCK;
               SendSanitizeMsg(pHostCmd, cAdHp_SqAdminStatus, cIpcOpcSanitizeStatusSet, SANITIZE_TYPE_CMD);

               #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
               UpdatePersistentSanitizeStart(pHostCmd);
               #endif
           }

           gSanitizeMgr.cpl2Buf = FALSE;
           NvmeCmd_ProcessSanitize(pHostCmd, NULL);
       }
       else
       {
           pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
           return;
       }
    // SharedVarApi_SetLedPattern(c50ms);
}


#if CO_SUPPORT_SANITIZE
//-----------------------------------------------------------------------------
/**
    Get log page - Update Sanitize log page

    @param[in]  pHostCmd        Host command queue pointer
    @param[in]  pIpcStsEntry    complete ipc status entry
**/
//-----------------------------------------------------------------------------
tADMIN_CMD_STATUS UpdateSanitizeLogPage(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry)
{
    LogPageSanitizeStatus_t* pLogPage = (LogPageSanitizeStatus_t*)gAdminCmdResMgr.pAdminXferBuff;
    TraceLogSanitizeLog_t TraceLogSanitizeLog = {0};
    uint32_t status = 0;
    uint8_t  lutinitdone = TRUE;

    if (pHostCmd->miFlag || pIpcStsEntry->isMiCmd)
    {
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
    }

    switch (pHostCmd->nextStep)
    {
        case SANITIZE_LOG_REQ:
            if (CHK_INIT_BMP((CPU_FUNC_BUFF_MAIN), cInitBmpBuffInitDone)) //check Buff init done?
            {
                SendSanitizeMsg(pHostCmd, cAdBuff_SqAdminStatus, cBufferOpSanitize, SANITIZE_TYPE_LOG);
                pHostCmd->nextStep = SANITIZE_LOG_CPL_2BUFFER;
                break;
            }
            else
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Buff not done , fill initial value\n"));
            }

        case SANITIZE_LOG_CPL_2BUFFER:
            if(gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
            {
                if (gSanitizeMgr.cpl2Buf)
                {
                    gSanitizeMgr.sstatus      = pIpcStsEntry->sanitize_cpl_sts.sstatus;
                    gSanitizeMgr.sanitizeProg = pIpcStsEntry->sanitize_cpl_sts.sanitizeProg;

                    #if (NVME_SANITIZE_CAP & SUP_OVERWRITE)
                    gSanitizeMgr.number       = pIpcStsEntry->sanitize_cpl_sts.number;
                    #endif
                }

                if ((gSanitizeMgr.sstatus == SAN_STATUS_SUCCESS) || (gSanitizeMgr.sstatus == SAN_STATUS_FAILED))
                {
                    gSanitizeMgr.gDataErase = TRUE;
                    gSanitizeMgr.sanitizeProg = WORD_MASK;
                    gSanitizeMgr.dataAvaliable = TRUE;
                    if (CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutDone)) //check LUT init done?
                    {
                        //if (gNvmeIfMgr.ccEnSet)
                        {
                            NvmeCmd_AsynchronousEventPeek(pHostCmd->intCmdId, cIoCommandSetSpecificStatus, cEcNoError);
                        }
                        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG  //JIRA 324
                        UpdatePersistentSanitizeCompletetion();
                        #endif

                        status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)UpdateSanitizeLogPage, FALSE, TRUE, pHostCmd->miFlag || pIpcStsEntry->isMiCmd);

                        if(status == SYSINFO_ERR_NONRESOURCE)
                        {
                            Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sanitize status log Sysinfo Lock error no resource\n"));
                        }

                        pHostCmd->nextStep = SANITIZE_LOG_WRITE;

                        break;
                    }
                    else
                    {
                        MEM_COPY(&SYSINFO->d.NVMeData.d.SanitizeMgr, &gSanitizeMgr, sizeof(SanitizeMgr_t));
                        lutinitdone = FALSE;
                        Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] LUT not done , no Sync\n"));
                    }
                }
                else
                {
                    gSanitizeMgr.timerActive = TRUE;
                }
            }
            else
            {
                if ((gSanitizeMgr.gDataErase == TRUE) && (pIpcStsEntry->sanitize_cpl_sts.gDataErase == FALSE))
                {
                    gSanitizeMgr.gDataErase = pIpcStsEntry->sanitize_cpl_sts.gDataErase;
                    status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)UpdateSanitizeLogPage, FALSE, TRUE, pHostCmd->miFlag || pIpcStsEntry->isMiCmd);

                    if(status == SYSINFO_ERR_NONRESOURCE)
                    {
                        Debug_Log(cLogCommon, cLogInfo,("[SANITIZE] Sanitize status log Sysinfo Lock error no resource\n"));
                    }
                    pHostCmd->nextStep = SANITIZE_LOG_WRITE;
                    break;
                }
            }

        case SANITIZE_LOG_DONE:
            TraceLogSanitizeLog.cmdId          = pHostCmd->intCmdId;
            TraceLogSanitizeLog.logTask        = pHostCmd->logTask;
            TraceLogSanitizeLog.sanitizeStatus = gSanitizeMgr.sanitizeStatus;
            TraceLogSanitizeLog.sanitizeProg   = gSanitizeMgr.sanitizeProg;
            TraceLogSanitizeLog.sanitizeDW10   = gSanitizeMgr.sanitizeDW10;

            TRACELOG_RECORD_INFO(cTrSanitzeLog, &TraceLogSanitizeLog, sizeof(TraceLogSanitizeLog_t));

            if(gSanitizeMgr.sstatus == SAN_STATUS_SUCCESS)
            {
                //SendSanitizeMsg(pHostCmd, cAdDa1_SqAdminStatus, cMcSanitize, SANITIZE_TYPE_LOG);
                // Send data and host at same state may cause I/O D_abort? Send to Host to update sanitize status
                SendSanitizeMsg(pHostCmd, cAdHp_SqAdminStatus, cIpcOpcSanitize, SANITIZE_TYPE_LOG);
            }

            if(pHostCmd->logTask == SANITIZE_CMD)
            {
                if (lutinitdone == TRUE)
                {
                    NvmeCmd_AsynchronousEventClear(cIoCommandSetSpecificStatus);
                }

                //asyncEventInfo[0].commandMask.commandStatus.sanitizeOpCmp = 0;
                MEM_CLR(pLogPage, sizeof(LogPageSanitizeStatus_t));

                if (gSanitizeMgr.sstatus != SAN_STATUS_OPERATION)
                {
                    gSanitizeMgr.sanitizeProg = WORD_MASK;
                }

                pLogPage->sanitizeProg       = gSanitizeMgr.sanitizeProg;
                pLogPage->sanitizeStatus     = gSanitizeMgr.sanitizeStatus;
                pLogPage->sanitizeDW10       = gSanitizeMgr.sanitizeDW10;
                D_PRINTF("[SANITIZE] Sanitize Status:%x, Prog:%x, DW10:%x\n", pLogPage->sanitizeStatus, pLogPage->sanitizeProg, pLogPage->sanitizeDW10);
                if (gSanitizeMgr.sanact != SANACT_OVER_WRITE)
                {
                    pLogPage->number = 0;
                }

                #if (NVME_SANITIZE_CAP & SUP_OVERWRITE)
                pLogPage->EstiTimeOverWrite   = 1200 * gSanitizeMgr.owpass;
                #endif

                #if (NVME_SANITIZE_CAP & SUP_CRYPTO_ERASE)
                pLogPage->EstiTimeCryptoErase = 60;
                #endif

                #if (NVME_SANITIZE_CAP & SUP_BLOCK_ERASE)
                pLogPage->EstiTimeBlockErase  = 60;
                #endif

                //Transfer
                NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pLogPage, (uint32_t)gSanitizeMgr.transferSize, cNoAutoFreeBuffer, NULL);

                //ADMIN_OVERLAP_DONE();
                break;
            }
            else
            {
                BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pHostCmd->intCmdId);
                //ADMIN_OVERLAP_DONE();
                //return ADMIN_CMD_COMPLETE;
            }
            break;

        case SANITIZE_LOG_WRITE:
            gSanitizeMgr.reqId = pIpcStsEntry->param0;

            MEM_COPY(&SYSINFO->d.NVMeData.d.SanitizeMgr, &gSanitizeMgr, sizeof(SanitizeMgr_t));
            status = SyIn_Synchronize_state(SI_AREA_NVME, pHostCmd->intCmdId, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, gSanitizeMgr.reqId, (U32)UpdateSanitizeLogPage, FALSE, TRUE, pHostCmd->miFlag || pIpcStsEntry->isMiCmd);

            if(status == SYSINFO_ERR_NONRESOURCE)
            {
                Debug_Log(cLogCommon, cLogInfo,("[SANITIZE]  Sanitize status log Sysinfo Unlock error no resource\n"));
            }

            pHostCmd->nextStep = SANITIZE_LOG_DONE;
        break;

        default:
        break;

    }

    return ADMIN_CMD_POSTPONE;

}

//-----------------------------------------------------------------------------
/**
    Get log page - Update Sanitize Timer Event

    @param[in]  pHostCmd        Host command queue pointer
    @param[in]  pIpcStsEntry    complete ipc status entry
**/
//-----------------------------------------------------------------------------
Error_t UpdateSanitizeTimerEvent(HostAdminCmdCtx_t* pHostCmd)
{
    IpcAdminStatusEntry_t ipcStsEntry = {0};
    Error_t result       = cEcNoError;
    uint32_t intCmdId;
    for (intCmdId = 0; intCmdId < ADMIN_MAX_INT_CMD_CNT; intCmdId++)
    {
        if (!BA_TESTB_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId))
        {
            BA_SET_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId);
            break;
        }
    }

    if (intCmdId >= ADMIN_MAX_INT_CMD_CNT)
    {
        return cEcOutOfResources;
    }

    pHostCmd             = &gHostAdminCmd[intCmdId];
    MEM_CLR(pHostCmd, sizeof(HostAdminCmdCtx_t));
    pHostCmd->ctx.cmdId |= (uint32_t)intCmdId;
    pHostCmd->ctx.error  = cEcNoError;
    pHostCmd->intCmdId   = (uint32_t)intCmdId;
    SetHcmdId(((HostCmd_t*)&pHostCmd->ctx), intCmdId);

    pHostCmd->nextStep   = SANITIZE_LOG_REQ;
    pHostCmd->logTask    = SANITIZE_TIMER;
    UpdateSanitizeLogPage(pHostCmd, &ipcStsEntry);
    gSanitizeMgr.timerTrigger = FALSE;

    return result;
}

//-----------------------------------------------------------------------------
/**
    Get log page - Sanitize Status

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
Error_t GetLogPageSanitize(HostAdminCmdCtx_t* pHostCmd, LogPageSanitizeStatus_t* pLogPage, uint64_t transferSize)
{
    IpcAdminStatusEntry_t ipcSts = {0};
    Error_t result = cEcNoError;

    gSanitizeMgr.transferSize = transferSize;
    pHostCmd->nextStep        = SANITIZE_LOG_REQ;
    pHostCmd->logTask         = SANITIZE_CMD;
    UpdateSanitizeLogPage(pHostCmd, &ipcSts);

    pHostCmd->ctx.attr.all    |= ATTR_OVERLAPPED;

    //ADMIN_OVERLAP_REQ();
    //NvmeCmd_PushCompletePendingList(&pHostCmd->ctx.entry);
    return result;

}
#endif
