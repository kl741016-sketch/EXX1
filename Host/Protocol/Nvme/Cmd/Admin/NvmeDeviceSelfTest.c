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
#include "NvmeDeviceSelfTest.h"
#include "SysInfoCommon.h"
#include "SysInfo.h"
#include "SharedVarsSoc.h"
#include "NvmeAdminInc.h"
#include "HostAdminVar.h"
#include "AdminProcessorIpc.h"
#include "Ipc.h"
#include "NvmeSanitize.h"
//#include "NvmeGetLogPage.h"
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

void DST_Sysinfo_Operation(void *pcmd);
void HandleSaveDSTLog(void *pcmd);
void DST_CmdAbort(HostAdminCmdCtx_t* pHostCmd, uint8_t STC);
void DST_Sysinfo_Completion(void *pcmd);
void DST_Completion(uint8_t Result);
void DST_Operation(uint8_t STC);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint32_t    gDeviceSelfTest;
uint8_t     gCurrDSTOperation;
uint8_t     gCurrDSTCompletion;
uint8_t     gCurrDSTResult;
uint8_t*    gDSTScratchBuffer;
uint8_t     gCurrDSTsegmentFail;
uint8_t     gCurrDSTOperationImmed;
TimerTick_t gCurrDSTTime;
//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_SMART
extern void CriticalWarningCheck(void);
// extern Error_t Send_Smart_Ipcc(uint8_t smart_option);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

/**
    Device Self-test initial

    @param[in]  initMode   Initial mode
**/
//-----------------------------------------------------------------------------
IDS_CODE void NvmeDeviceSelfTestInit()
{
    gCurrDSTOperation      = 0;
    gCurrDSTCompletion     = 0;
    //gCurrDSTTime           = 0;
    //gCurrDSTOperationImmed = 0;
    gDeviceSelfTest        = 0;

    Debug_Log(cLogCommon, cLogInfo, ("Alloc DDR Buffer\n"));
    gDSTScratchBuffer = (uint8_t*)DDR_AllocBuffer("NvmeDSTInit", 8 * KBYTE, 4);
    MEM_CLR(gDSTScratchBuffer, 8 * KBYTE);

    Debug_Log(cLogCommon, cLogInfo, ("[DST] LogDST.Tag|%x\n", SYSINFO->d.LogInfo.d.LogDST.Tag));
    if (SYSINFO->d.LogInfo.d.LogDST.Tag != 0x44535400)  //DST0
    {
        uint8_t idx;

        MEM_CLR((U8*)&SYSINFO->d.LogInfo.d.LogDST, sizeof(tDST_LOG));
        D_PRINTF("DstInit\n");

        for (idx = 0; idx < 20; idx++)
        {
           SYSINFO->d.LogInfo.d.LogDST.DSTLogEntry[idx].DSTResult = cDSTEntryNotUsed;
        }
        SYSINFO->d.LogInfo.d.LogDST.Tag = 0x44535400;  //DST0
    }

    Debug_Log(cLogCommon, cLogInfo, ("[DST] LogDST.DSTCode|%x\n", SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTCode));
    if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTCode)
    {
        if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTCode == cDST_SHORT)
        {
            SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTResult = cDSTAbortReset;
            HandleSaveDSTLog(NULL);
        }
        else
        {
            gDeviceSelfTest = cDST_EXTEN_DATA_INTEGRITY;

            gCurrDSTOperation = cDST_EXTENDED;

            Debug_Log(cLogCommon, cLogInfo, ("[DST] DST_Sysinfo_Operation\n"));
            DST_Operation(gCurrDSTOperation);
            DST_Sysinfo_Operation(NULL);
        }
    }
}
/**
    Handle Save DST Log

    @param[in]
**/
//-----------------------------------------------------------------------------
void HandleSaveDSTLog(void *pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    uint8_t  DSTIdx;
    uint8_t  Valid = 0;

    SYSINFO->d.LogInfo.d.LogDST.TotalDSTCnt++;

    for (DSTIdx = (20 - 1); DSTIdx > 0; DSTIdx--)
    {
        MEM_COPY((U8*)&SYSINFO->d.LogInfo.d.LogDST.DSTLogEntry[DSTIdx], (U8*)&SYSINFO->d.LogInfo.d.LogDST.DSTLogEntry[(DSTIdx - 1)], sizeof(tDST_LOG_ENTRY));
    }

    if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.NSID)           Valid |= 0x01;
    if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.FLBA[0])        Valid |= 0x02;
    if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.CodeType)       Valid |= 0x04;
    if (SYSINFO->d.LogInfo.d.LogDST.DSTResult.StatusCode)     Valid |= 0x08;

    SYSINFO->d.LogInfo.d.LogDST.DSTResult.Valid  = Valid;
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.POH[0] = U64_TO_U32_L(pwrOnHrs[0]);
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.POH[1] = U64_TO_U32_H(pwrOnHrs[0]);

    MEM_COPY((U8*)&SYSINFO->d.LogInfo.d.LogDST.DSTLogEntry[0], (U8*)&SYSINFO->d.LogInfo.d.LogDST.DSTResult, sizeof(tDST_LOG_ENTRY));

    MEM_CLR((U8*)&SYSINFO->d.LogInfo.d.LogDST.DSTResult, sizeof(tDST_LOG_ENTRY));

    if(pcmd!=NULL)
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);

    gCurrDSTOperation = 0;
    gCurrDSTCompletion = 0;
}

//-----------------------------------------------------------------------------
/**
    DST Cmd Abort

    @param[in]
**/
//-----------------------------------------------------------------------------
void DST_CmdAbort(HostAdminCmdCtx_t* pHostCmd, uint8_t STC)
{
    if (gCurrDSTOperation)
    {
        DST_Completion(cDSTAbort);
    }
}

//-----------------------------------------------------------------------------
/**
    DST COMPLETION

    @param[in]
**/
//-----------------------------------------------------------------------------
/*void DST_Sysinfo_Completion(void *pcmd){

    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    if(gCurrDSTResult == cDSTCompletedSegmentNum)
        SYSINFO->d.LogInfo.d.LogDST.DSTResult.Segment = gCurrDSTsegmentFail;
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTResult = gCurrDSTResult;
    gCurrDSTResult = 0;
    HandleSaveDSTLog(NULL);
    if(pcmd!=NULL)
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);

}*/
void DST_Completion(uint8_t Result)
{
    if (gCurrDSTOperation)
    {
        //if ((SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTCode == cDST_SHORT) || (Result != cDSTAbortReset))
        if ((gCurrDSTOperation == cDST_SHORT) || (Result != cDSTAbortReset))  //DM issue
        {
            gCurrDSTResult         = Result;
            gDeviceSelfTest        = 0;
            gCurrDSTOperationImmed = FALSE;
            D_PRINTF("DSTCompletion Result = %1X\n", Result);
            
            //SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)DST_Sysinfo_Completion, FALSE);
            if (gCurrDSTResult == cDSTCompletedSegmentNum)
            {
                SYSINFO->d.LogInfo.d.LogDST.DSTResult.Segment = gCurrDSTsegmentFail;
            }
            SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTResult = gCurrDSTResult;
            
            HandleSaveDSTLog(NULL);
            gCurrDSTResult = 0;
        }
    }
}

void DST_Sysinfo_Operation(void *pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTCode = gCurrDSTOperation;
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.DSTResult = 0;
    SYSINFO->d.LogInfo.d.LogDST.DSTResult.Segment = 0;
    if(pcmd != NULL)
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
    DST_ProcessCenter();
}

void DST_Operation(uint8_t STC)
{
    gCurrDSTOperation = STC;
    gCurrDSTsegmentFail = 0;
    gCurrDSTOperationImmed = TRUE;
    gCurrDSTTime = HalTimer_ReadGlobalTimerTick();
    //SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)DST_Sysinfo_Operation, FALSE);
    DST_Sysinfo_Operation(NULL);
    /*
    gCurrDSTOperationImmed = 1;
    gCurrDSTCompletion = 1;
    gCurrDSTTime = HalTimer_ReadTick();
    */
}

//-----------------------------------------------------------------------------
/**
    Device Self-test handler (14h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_DeviceSelftest(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminSelfTestCommand_t * pNvmeDSTCmd;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeDSTCmd = (NvmeAdminSelfTestCommand_t *)&smMiAdmin64Byte[bufIndex];
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
    {
        pNvmeDSTCmd = REINTERPRET_CAST(NvmeAdminSelfTestCommand_t*, NvmeCmd_GetAdminCmdPointer());  ////error?
    }

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] DST nsId=0x%X stc=0x%X\n", pNvmeDSTCmd->DW9_0.NSID, pNvmeDSTCmd->STC));

    // Nvme 2.0
    if ((gFormatBitMap != 0) || (gFormatCnt != 0))
    {
        if (pNvmeDSTCmd->DW9_0.NSID != 0)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cFormatInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    
    if (pNvmeDSTCmd->DW9_0.NSID != 0xFFFFFFFF)
    {
        if (pNvmeDSTCmd->DW9_0.NSID > SUP_NUM_OF_NAMESPACES)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        if (pNvmeDSTCmd->DW9_0.NSID != 0 && !gNvmeIfMgr.NsMgr.ns[pNvmeDSTCmd->DW9_0.NSID - 1].Attach)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
    switch (pNvmeDSTCmd->STC)  // Self-test Code
    {
        case cDST_SHORT:
        case cDST_EXTENDED:
            if (!gCurrDSTOperation)
            {
                if      (pNvmeDSTCmd->STC == cDST_SHORT)    gDeviceSelfTest = cDST_SHORT_SMART_CHECK;
                else if (pNvmeDSTCmd->STC == cDST_EXTENDED) gDeviceSelfTest = cDST_SHORT_SMART_CHECK;//cDST_EXTEN_DATA_INTEGRITY;
                DST_Operation(pNvmeDSTCmd->STC);
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cDeviceSelftestInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            }
            break;

        case cDST_ABORT:
            DST_CmdAbort(pHostCmd, pNvmeDSTCmd->STC);
            break;

        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

    if (pHostCmd->miFlag && pHostCmd->ctx.error == cEcNoError)
    {
        TransferMiResp(pHostCmd, NULL, 0x0);
    }

}

void DST_ProcessCenter(void)
{
    uint32_t cnt, result;
    IpcAdminCmdEntry_t pCmd = {0};
    
    switch (gDeviceSelfTest)  //1-5 short, 6-9 extended
    {
        case cDST_SHORT_SMART_CHECK:
        {
            #if CO_SUPPORT_LOGPAGE_SMART
            CriticalWarningCheck();
            #endif

            if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
            {
                gCurrDSTsegmentFail = gDeviceSelfTest;
                gDeviceSelfTest = cDST_DONE;
                break;
            }
            else
            {
                gDeviceSelfTest = cDST_SHORT_PLP_CAP_TEST;
            }
        }
        case cDST_SHORT_PLP_CAP_TEST:  // 3 PLP CAP TEST
        {
            // ipc send
            pCmd.opCode = cExtraOpDstPlpTest;
            pCmd.pCallBack = (IpcCallback_t)&DST_callback;
            result = HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pCmd);
        }
        case cDST_DONE: //Ipcc error and set gDeviceSelfTest to cDST_DONE
            break;
        default:
            gDeviceSelfTest = cDST_INIT;
    }

    // switch (gDeviceSelfTest)  //1-5 short, 6-9 extended
    // {
    //     case cDST_SHORT_RAM_CHECK:  // 1 RAM Check
    //     {
    //         uint32_t* pWriteBuf;
    //         uint32_t* pReadBuf;
    //         gCurrDSTsegmentFail = 0;
    //         pWriteBuf = (uint32_t*)gDSTScratchBuffer;
    //         pReadBuf  = (uint32_t*)&gDSTScratchBuffer[4 * KBYTE];

    //         for (cnt = 0; cnt < 64; cnt++)
    //         {
    //             // test pattern also can fill random value
    //             pWriteBuf[cnt] = 0xAA5500FF;
    //         }

    //         MEM_COPY(pReadBuf, pWriteBuf, 4 * KBYTE);

    //         if (MEM_CMP(pReadBuf, pWriteBuf, 4 * KBYTE))
    //         {
    //             D_PRINTF("[DST ] DRAM Test Fail\n");
    //             //Debug_DumpMemU8((U32)pReadBuf, (U32)(4 * KBYTE));
    //             //Debug_DumpMemU8((U32)pWriteBuf, (U32)(4 * KBYTE));
    //             gCurrDSTsegmentFail = cDST_SHORT_RAM_CHECK;
    //             gDeviceSelfTest = cDST_DONE;
    //             break;
    //         }
    //         else
    //         {
    //             gDeviceSelfTest = cDST_SHORT_SMART_CHECK;
    //         }
    //         gCurrDSTCompletion = 20;
    //     }
    //     case cDST_SHORT_SMART_CHECK:  // 2 SMART Check
    //         //TODO: Add any condition witch risk need check.
    //     #if CO_SUPPORT_LOGPAGE_SMART
    //         CriticalWarningCheck();
    //     #endif
    //         if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
    //         {
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion+=20;

    //     case cDST_SHORT_VOLATILE_MEMORY:  // 3 Volatile memory backup
    //         // ipc send
    //         pCmd.opCode = cExtraOpVolatileMemory;
    //         pCmd.pCallBack = (IpcCallback_t)&DST_callback;
    //         result = HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pCmd);
    //         //gDeviceSelfTest = cDST_SHORT_METADATA_VALIDATION;
    //         break;

    //     case cDST_SHORT_METADATA_VALIDATION:  // 4 Metadata validation
    //         //ipc send
    //         pCmd.internal.opc = cIpcOpcBeMetaDataValidation;
    //         pCmd.internalOnly = 1;
    //         pCmd.pCallBack = (IpcCallback_t)&DST_callback;
    //         result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pCmd);
    //         //gDeviceSelfTest = cDST_SHORT_NVM_INTEGRITY;
    //         break;

    //     case cDST_SHORT_NVM_INTEGRITY:  // 5 NVM integrity
    //         //ipc send
    //         gDeviceSelfTest = cDST_DONE;  //Completion
    //         gCurrDSTCompletion+=20;
    //         break;

    //     case cDST_EXTEN_DATA_INTEGRITY:  // 6 Data Integrity
    //         gCurrDSTsegmentFail = 0;
    //         //ipc send
    //         pCmd.internal.opc = cIpcOpcBeDataIntegrity;
    //         pCmd.internalOnly = 1;
    //         pCmd.pCallBack = (IpcCallback_t)&DST_callback;
    //         result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pCmd);
    //         //gDeviceSelfTest = cDST_EXTEN_MEDIA_CHECK;
    //         break;

    //     case cDST_EXTEN_MEDIA_CHECK:  // 7 Media Check
    //         //ipc send
    //         pCmd.internal.opc = cIpcOpcBeMediaCheck;
    //         pCmd.internalOnly = 1;
    //         pCmd.pCallBack = (IpcCallback_t)&DST_callback;
    //         result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pCmd);
    //         //gDeviceSelfTest = cDST_EXTEN_DRIVE_LIFE;
    //         break;

    //     case cDST_EXTEN_DRIVE_LIFE:  // 8 Drive Life
    //         //ipc send
    //         gDeviceSelfTest = cDST_EXTEN_SMART_CHECK;
    //         gCurrDSTCompletion+=25;
    //     case cDST_EXTEN_SMART_CHECK:  // 9 SMART Check
    //     #if CO_SUPPORT_LOGPAGE_SMART
    //         CriticalWarningCheck();
    //     #endif
    //         if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
    //         {
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion+=25;

    //     case cDST_DONE: //Ipcc error and set gDeviceSelfTest to cDST_DONE
    //         break;
    //     default:
    //         gDeviceSelfTest = cDST_INIT;
    // }

    /*if (gDeviceSelfTest == cDST_DONE)
    {
        gDeviceSelfTest                                 = cDST_INIT;
        if(gCurrDSTsegmentFail)
        {
            DST_Completion(cDSTCompletedSegmentNum);
            NvmeCmd_AsynchronousEventPeek(0, cErrorStatus, cEcAerDiagnosticFailure);
        }
        else
        {
            DST_Completion(cDSTCompleted);
        }
    }*/
}

void DST_callback(IpcAdminStatusEntry_t* pHcmdMsg){
    switch (gDeviceSelfTest)
    {        
        case cDST_SHORT_PLP_CAP_TEST:  // 3 Volatile memory backup
            if(pHcmdMsg->param0 != cEcNoError)
            {
                Debug_Log(cLogCommon, cLogInfo, ("[DST] Device check PLP cap failed , DST end\n"));
                gCurrDSTsegmentFail = gDeviceSelfTest;
                gDeviceSelfTest = cDST_DONE;
            }
            else
            {
                gDeviceSelfTest = cDST_DONE;
            }
            break;
        default:
            break;
    }
    // switch (gDeviceSelfTest)  //1-5 short, 6-9 extended
    // {
    //     case cDST_SHORT_VOLATILE_MEMORY:  // 3 Volatile memory backup
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion+=20;
    //         break;

    //     case cDST_SHORT_METADATA_VALIDATION:  // 4 Metadata validation
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion+=20;
    //         break;
    // #if 0
    //     case cDST_SHORT_NVM_INTEGRITY:  // 5 NVM integrity
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion+=20;
    //         gDeviceSelfTest = cDST_DONE;
    //         break;
    // #endif
    //     case cDST_EXTEN_DATA_INTEGRITY:  // 6 Data Integrity
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion = 25;
    //         break;

    //     case cDST_EXTEN_MEDIA_CHECK:  // 7 Media Check
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion += 25;
    //         break;
    // #if 0
    //     case cDST_EXTEN_DRIVE_LIFE:  // 8 Drive Life
    //         if(pHcmdMsg->param0){
    //             gCurrDSTsegmentFail = gDeviceSelfTest;
    //             gDeviceSelfTest = cDST_DONE;
    //         }else
    //             gDeviceSelfTest++;
    //         gCurrDSTCompletion += 25;
    //         break;
    // #endif
    //     default:
    //         break;
    // }
    DST_ProcessCenter();
}


void DSTOperationTimer()
{
    U64 CurrentTestTime;
    U64 TestTime = 0;
    U8 TimeOutFlag = FALSE;

    if (!gCurrDSTOperationImmed || !gCurrDSTOperation) return;

    CurrentTestTime = HalTimer_GetElapsedTimeMsec(gCurrDSTTime);

    if (gCurrDSTOperation == cDST_SHORT)
    {
        TestTime = ShortDSTTimems;
    }
    else if (gCurrDSTOperation == cDST_EXTENDED)
    {
        TestTime = ExtenDSTTimems;
    }

    if (CurrentTestTime >= TestTime)
    {
        TimeOutFlag = TRUE;
    }

    if (gCurrDSTsegmentFail)
    {
        gDeviceSelfTest                                 = cDST_INIT;
        DST_Completion(cDSTCompletedSegmentNum);
        NvmeCmd_AsynchronousEventPeek(0, cErrorStatus, cEcAerDiagnosticFailure);
    }
    else if (TimeOutFlag)
    {
        gDeviceSelfTest                                 = cDST_INIT;
        //D_PRINTF("DSTOperation  TimeOut  %8X  \n",CurrentTestTime);
        DST_Completion(cDSTCompleted);
    }
    else
    {
        gCurrDSTCompletion = (100 * CurrentTestTime / TestTime);
    }
}