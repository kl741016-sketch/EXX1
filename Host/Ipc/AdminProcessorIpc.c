// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file AdminProcessorIpc.c
//! @brief Source file for Host Admin Command Processor(M7-Core0) IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemIo.h"
#include "Debug.h"
#include "Fio.h"
#include "HalCpu.h"
#include "MessageTypes.h"
#include "ErrorCodes.h"

#include "Ipc.h"
#include "AdminProcessorIpc.h"
#include "HostAdminVar.h"
#include "HalNvmeDatm.h"
#include "NvmeGetLogPage.h"
#include "NvmeIoCmds.h"
#include "NvmeSrsHostIF.h"
#include "NvmeReset.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "Telemetry.h"
#include "RegPmu.h"
#include "HalIrqNvic.h"
#include "HalPmu.h"
#include "FirmwareConfig.h"
#include "WorkLoadLogRecord.h"
#include "TraceLogRecord.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HostAdmin_HandleNotSupport(IPCCHp2Ad_t* pMsg);

typedef Error_t (*AdminMsgHandler_t)(IPCCHp2Ad_t*);

typedef struct
{
    AdminMsgHandler_t  fptr;
    uint32_t		 attr;
} AdminMsgFucTbl_t;

// TODO: This table, only use HostAdmin_HandleResetEvent()
// TODO: Remove table & admin queue pop push flow
const AdminMsgFucTbl_t gAdminProcMsgFuncTable[cHost2AdminOpCount] =
{
    {(AdminMsgHandler_t)HostAdmin_HandleTrimEvent        , NULL },  // cHostOpTrim
    //{(AdminMsgHandler_t)HostAdmin_HandleWuncEvent      , NULL },  // cHostOpWunc
    {(AdminMsgHandler_t)HostAdmin_HandleResetEvent       , NULL },  // cHostOpResetCpl
    {(AdminMsgHandler_t)HostAdmin_HandleTrimEvent        , NULL },  // cHostOpReWrite
};
COMPILE_ASSERT(sizeof(gAdminProcMsgFuncTable) == (sizeof(AdminMsgFucTbl_t) * cHost2AdminOpCount), "gAdminProcMsgFuncTable size ERROR");


//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define ADMIN_C0IPC_QUEUE_ENTRY_COUNT           8


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
// static void SetupIpccQueue(&IpccQueueType_t queueType, uint32_t localId, uint32_t hwQid);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const IpccQueueId_t adminSqMapping[] =
{
    cIpccQ_Ad2Hp_AdCmd,                   /// cAdHp_SqAdminStatus
    cIpccQ_Ad2Da0_AdCmd,                   /// cAdDa0_SqAdminStatus
    cIpccQ_Ad2Da1_AdCmd,                   /// cAdDa1_SqAdminStatus
    cIpccQ_Ad2Lut_AdCmd,                  /// cAdLut_SqAdminStatus
    cIpccQ_Ad2B0_AdCmd,                   /// cAdB0_SqAdminStatus
    cIpccQ_Ad2Ex_SyncCmd,                 /// cAdEx_SqSyncCmd
    // Tracelog
    cIpccQ_Ad2Ex_TraceLogCmd,             /// cAdEx_SqTraceLogCmd
    cIpccQ_Ad2Ex_TraceLogFlushShutdown,   /// cAdEx_SqTraceLogFlushShutdown
    cIpccQ_Ad2Ex_TraceLogRead,            /// cAdEx_SqTraceLogRead
    cIpccQ_Ad2Ex_TraceLogActive,          /// cAdEx_SqTraceLogActive
    cIpccQ_Ad2Hp_PlpMrk,                  /// cAdHp_SqPlpMrk
};

const IpccQueueId_t adminCqMapping[] =
{
    cIpccQ_Hp2Ad_AdCmd,                   /// cHp2Ad_CqAdminStatus
    cIpccQ_Ex2Ad_TcgCmd,                  /// cEx2Ad_CqTcgStatus
    cIpccQ_Ex2Ad_AdCmd,                   /// cEx2Ad_CqAdminStatus
    cIpccQ_Da02Ad_AdCmd,                   /// cDa02Ad_CqAdminStatus
    cIpccQ_Da12Ad_AdCmd,                   /// cDa12Ad_CqAdminStatus
    cIpccQ_Lut2Ad_AdCmd,                   /// cLut2Ad_CqAdminStatus
    cIpccQ_B02Ad_AdCmd,                   /// cB02Ad_CqAdminStatus
    cIpccQ_Hp2Ad_LatMonCmd,               /// cHp12Ad_CqLatMonStatus
    cIpccQ_Da02Ad_LatMonCmd,
    cIpccQ_Da12Ad_LatMonCmd,              /// cDa12Ad_CqLatMonStatus
    cIpccQ_Ex2Ad_SyncCmd,                 /// cExAd_CqSyncCmd

    cIpccQ_Hp2Ad_MonCmd,                  /// cHpAd_CqMonCmd
    // Tracelog
    cIpccQ_Ex2Ad_TraceLogFlushShutdown,   /// cExAd_SqTraceLogFlushShutdown
    cIpccQ_Ex2Ad_TraceLogRead,            /// cExAd_SqTraceLogRead
    cIpccQ_Ex2Ad_TraceLogActive,          /// cExAd_SqTraceLogActive
};

const IpccQueueInfo_t adminQueueConfig[] =
{
    //===SQ
    {.qId = cIpccQ_Ad2Ex_AdCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},
    {.qId = cIpccQ_Ad2Hp_AdCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 256},
    {.qId = cIpccQ_Ad2Hp_IoCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize =  32},
    {.qId = cIpccQ_Ad2Da0_AdCmd,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 256},
    {.qId = cIpccQ_Ad2Da1_AdCmd,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 256},
    {.qId = cIpccQ_Ad2Lut_AdCmd,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},
    {.qId = cIpccQ_Ad2Buffer_AdCmd, .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},
    {.qId = cIpccQ_Ad2B0_AdCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},
    {.qId = cIpccQ_Ad2B1_AdCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},
    {.qId = cIpccQ_Ad2B2_AdCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128},

    // Sync
    {.qId = cIpccQ_Ad2Ex_SyncCmd,   .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // Tracelog
    {.qId = cIpccQ_Ad2Ex_TraceLogCmd,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogFlushShutdown,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogRead,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogActive,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)         , .qSize = 32},
    // Plp Marker
    {.qId = cIpccQ_Ad2Hp_PlpMrk,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize =  32},

    //===CQ
    {.qId = cIpccQ_Hp2Ad_IoCmd,     .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Ad_t)             , .qSize = 512},
    {.qId = cIpccQ_Ex2Ad_TcgCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 128},
    {.qId = cIpccQ_Ex2Ad_AdCmd,     .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 128},
    {.qId = cIpccQ_Hp2Ad_AdCmd,     .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Hp2Ad_CrDeQueue, .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Da02Ad_AdCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Da12Ad_AdCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Lut2Ad_AdCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 128},
    {.qId = cIpccQ_Buffer2Ad_Cpl,   .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 128},
    {.qId = cIpccQ_B02Ad_AdCmd,     .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 128},
    {.qId = cIpccQ_Hp2Ad_LatMonCmd, .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcHostOPCLatencyMon_MSG), .qSize = 512},
    {.qId = cIpccQ_Da02Ad_LatMonCmd,.qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcDataOPCLatencyMon_MSG), .qSize = 512},
    {.qId = cIpccQ_Da12Ad_LatMonCmd,.qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcDataOPCLatencyMon_MSG), .qSize = 512},
    // Misc
    {.qId = cIpccQ_Hp2Ad_Misc ,   .qType = cIpccConsumerQueue,   .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)               , .qSize = 128},
    // Sync
    {.qId = cIpccQ_Ex2Ad_SyncCmd,   .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},

    // Monitor
    {.qId = cIpccQ_Hp2Ad_MonCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128, .qIrqEnable = 1},
    // Tracelog
    {.qId = cIpccQ_Ex2Ad_TraceLogFlushShutdown,  .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)    , .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TraceLogRead,  .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TraceLogActive,  .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},
#if (SUPPORT_READ_ONLY_MODE)
    // Enter read only mode
    {.qId = cIpccQ_Buffer2Ad_ReadOnly,.qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =  32}
#endif
};
COMPILE_ASSERT(sizeof(adminQueueConfig) == (sizeof(IpccQueueInfo_t) * (cAdNumOfAllSqId + cAdNumOfAllCqId)), "adminQueueConfig size ERROR");

HalFwQueueMgr64B_t* gAdminIpccSqMgr[cAdNumOfAllSqId];
HalFwQueueMgr64B_t* gAdminIpccCqMgr[cAdNumOfAllCqId];

IpccQueueMgr_t gLocalQueueMgr;
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern HostAdminCmdCtx_t       *gHostAdminCmd;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
extern void AdminSysInfoSync(void* pIpcEntry);

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Protocol core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
IDS_CODE void HostAdmin_InitIpccQueue(void)
{
    uint32_t qIdx;
    uint32_t totalQNum = cAdNumOfAllSqId + cAdNumOfAllCqId;

    gLocalQueueMgr.sqNum = cAdNumOfAllSqId;
    gLocalQueueMgr.cqNum = cAdNumOfAllCqId;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gAdminIpccSqMgr;
    gLocalQueueMgr.cqMgr = gAdminIpccCqMgr;

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        //Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &adminQueueConfig[qIdx]));
        SetupIpccQueue(&adminQueueConfig[qIdx], &gLocalQueueMgr);
    }

    Ipc_SetQueueInitDoneBmp();

}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc

    @param[in]  qid                      Ipc User queue ID
    @param[in]  pAdminCmdEntry           pointer to the admin command entry structure

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
Error_t HostAdmin_SendIpcMessage(AdIpcSqId_t qid, IpcAdminCmdEntry_t* pAdminCmdEntry)
{
    IpcAdminCmdEntry_t* pEntry = NULL;
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;
    //TODO : Admin no IPCC resource Need to pending?
    if (pAdminCmdEntry == NULL) return cEcError;

    //pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
    //if (pEntry == NULL) return cEcError;
    while(1){
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
        if (pEntry != NULL) break;
        HalCpu_DelayUsec(100);
        //Debug_Log(cLogHost, cLogAllLevels, ("[ADMI] IPCC send qid|%u Entry=NULL\n", qid));
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
            if(timer > 20000)
            {
                lastTick = HalTimer_ReadGlobalTimerTick();
                Debug_Log(cLogHost, cLogAllLevels, ("[ADMI] IPCC send qid|%u opCode|%X cid|%X\n", qid, pAdminCmdEntry->opCode, pEntry->hostCmdId));
                //ASSERT(0);
            }
    }
    Mrvl_MemCopy8U32((uint32_t *)pEntry, (uint32_t *)pAdminCmdEntry);
    //Debug_DumpMemU32((uint32_t)pEntry, sizeof(IpcAdminCmdEntry_t)); /// For bring up IPCC
    // if (pAdminCmdEntry->internalOnly)
    // {
    //     Debug_Log(cLogHost, cLogAllLevels, ("[ADMI] IPCC send qid|%u opCode|%X cid|%X opc|%x\n", qid, pAdminCmdEntry->opCode, pEntry->hostCmdId, pEntry->internal.opc));
    // }
    // else
    // {
    //     Debug_Log(cLogHost, cLogAllLevels, ("[ADMI] IPCC send qid|%u opCode|%X cid|%X\n", qid, pAdminCmdEntry->opCode, pEntry->hostCmdId));
    // }
    // Debug_DumpMemU32PerLine((uint32_t)pEntry, sizeof(IpcAdminCmdEntry_t), 32);

    HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));

    return cEcNoError;
}

DRAM_CODE Error_t HostAdmin_HandleNotSupport(IPCCHp2Ad_t* pMsg)
{
    Error_t result = cEcNoError;
    Debug_Log(cLogCommon, cLogError, ("Error Host to Admin Io Handle Op 0x%x\n", pMsg->hdr.b.opCode));
    ASSERT(0);
    return result;
}
//-----------------------------------------------------------------------------
/**
    @brief Handle Trim Msg from C0C0

    @param[in]  pMsg

    @return     result
**/
//-----------------------------------------------------------------------------
ITCM_CODE Error_t HostAdmin_HandleTrimEvent(IPCCHp2Ad_t* pMsg)
{
    Error_t result = cEcNoError;
    uint16_t  hwAdminSlot = 0;
    uint16_t  hostCmdId, funcID;
    MsgTrimCmd_t *pTrim = (MsgTrimCmd_t *)pMsg;


    ASSERT(0);
    hwAdminSlot = HalNvme_DatmGetAvailableAdminCommandIndex();

    //hwAdminSlot = (uint16_t)(FFS(~rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM));

    if(hwAdminSlot < ADMIN_MAX_CMD_CNT)
    {
        volatile NvmeHwAdmCmd_t* pHwAcmd = (NvmeHwAdmCmd_t*)&rNvmeHwAdmCmd[hwAdminSlot];

        MEM_COPY((void*)&pHwAcmd->PRP1_LO, (void*)&pTrim->prp1_Lo, sizeof(uint32_t) * 4);

        hostCmdId = NVME_GET_HOST_COMMAND_INDEX(pTrim->hostCmdId);
        funcID    = NVME_GET_FUNCTION_INDEX(pTrim->hostCmdId);
        // D_PRINTF("[AD]Trim|%d SSD|%d Size|%d\n", hostCmdId, pTrim->ssdIndex, pTrim->transferSize);

        // Start Transfer
        pHwAcmd->AB      = 0;                                      //it may be set in somewhere
        pHwAcmd->RWMODE  = cXferH2d;                              // Read/Write operation, 0 = Read, 1 = Write.
        pHwAcmd->RM      = 1;
        pHwAcmd->WM      = 1;                                     // Use SSD
        #if (_GENERATION_ == GENERATION_VAIL_B0)
        pHwAcmd->SM      = 0;
        #endif
        pHwAcmd->JU      = 1;                                     // Use R1.0 type SSD
        pHwAcmd->POINTER = pTrim->ssdIndex;
        pHwAcmd->NDW     = (pTrim->transferSize / sizeof(uint32_t));                   // Transfer DW Count
        pHwAcmd->FID     = funcID;

        // HalNvme_DatmSetAdminCommandCiabm(hwAdminSlot);
        BIT_SET(adminCmdCiabm, BIT(hwAdminSlot));
        //Activate Admin Command data transfer
        HalNvme_DatmActivateAdminCommand(hwAdminSlot);
        ADMIN_SET_XFER_MSG(hwAdminSlot, pMsg);
    }
    else
    {
        result = cEcNotReady;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Handle Reset Msg from C0C0

    @param[in]  pMsg

    @return     result
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HostAdmin_HandleResetEvent(IPCCHp2Ad_t* pMsg)
{
    Error_t result = cEcNoError;
    MsgReset_t* pResetMsg = (MsgReset_t*)pMsg;

    BA_CLR_U32_L2M((uint32_t*)gNvmeIfMgr.syncHostReset, pResetMsg->fid);
    uint8_t ResetType = NVMe_GetResetType(pResetMsg->fid, cCurrentReset);
    Debug_Log(cLogCommon, cLogInfo,("%s fid=%d gNvmeIfMgr.syncHostReset[0]_[1]=%x_%1x, ResetType:%x\n", __FUNCTION__, pResetMsg->fid, gNvmeIfMgr.syncHostReset[0], gNvmeIfMgr.syncHostReset[1], ResetType));

    if(cNvmeControllerReset == ResetType)
    {
        gNvmeIfMgr.tele.num_Ctrl_Rst_DuringCmd = gNvmeIfMgr.tele.num_Ctrl_Rst_DuringCmd + pResetMsg->Rst_DuringCmd;
    }
    else if(cNvmeSubsystemReset == ResetType)
    {
        gNvmeIfMgr.tele.num_nssr_DuringCmd = gNvmeIfMgr.tele.num_nssr_DuringCmd+pResetMsg->Rst_DuringCmd;
    }
    Debug_Log(cLogNvme, cLogInfo, ("SyncResetCompletion fid:%d\n", pResetMsg->fid));
    ADMIN_FREE_MSG(pMsg);
    return result;
}

DRAM_CODE Error_t AdminExtra_SendBackMiMessage(MsgMi_t* pRespMsg)
{
    void* pEntry = NULL;

    ASSERT(pRespMsg != NULL);

    // Jira 363 Workaround
    if(!HalIpcc_IsEnabled() || !(CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraIPCCDone)))
        return cEcNoError;

    pEntry = (MsgMi_t*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgMi_t));

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        Debug_Log(cLogHost, cLogAllLevels, ("[Admin] IPCC send idx|%u\n", cAdEx_SqSyncCmd));
        //Mrvl_MemCopy8U32((uint32_t *)pEntry, (uint32_t *)pRespMsg);
        MEM_COPY(pEntry, pRespMsg, sizeof(MsgMi_t));
        HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgMi_t));
        return cEcNoError;
    }
}

IDS_CODE void HostAdmin_DisableIrq(void)
{
    HalIrqNvic_Disable(cIrqPerstFalling0);
    HalIrqNvic_Disable(cIrqPerstRising);
    HalIrqNvic_Disable(cIrqPciePort0);
    HalIrqNvic_Disable(cIrqPciePort1);
    HalIrqNvic_Disable(cIrqPerstFalling1);
    // HalPmu_CtrlGpioIntr(DISABLE, 0);
    // HalCpu_DisableIrq();
}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
IDS_CODE void HostAdmin_ProcessIpcMessage()
{
    IPCCHp2Ad_t* pMsg;
    Error_t      result = cEcNoError;
    uint32_t     qid;

    while (gAdminQcnt[cAdmQueueXferDone])
    {
        uint8_t msgIdx = ADMIN_PEEK_IPCC_QUEUE(cAdmQueueXferDone);
        pMsg   = ADMIN_INDEX2MSG(msgIdx);
        if (NvmeCmd_SendIoDone2Host(pMsg) == cEcNoError)
        {
            ADMIN_POP_IPCC_QUEUE(cAdmQueueXferDone);
        }
        else break;
    }

    //TODO : Need to consider other I/O Command
    while(gAdminMsgCnt && !IS_ADMIN_IPCC_TODO_QUEUE_FULL(cAdmQueueWait)) //while (gAdminMsgCnt)   // sriov, to avoid queue overflow
    {
        IPCCHp2Ad_t* pEntry;

        if ((pEntry = (IPCCHp2Ad_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cHp2Ad_CqIoCmd], sizeof(IPCCHp2Ad_t))) != NULL)
        {
            pMsg   = ADMIN_POP_MSG();
            ASSERT(pMsg != NULL);
            MEM_COPY(pMsg, pEntry, sizeof(IPCCHp2Ad_t));

            if ((gAdminQcnt[cAdmQueueWait]) || (gAdminProcMsgFuncTable[pMsg->hdr.b.opCode].fptr(pMsg) != cEcNoError)) //cEcNotReady
            {
                ADMIN_PUSH_IPCC_QUEUE(cAdmQueueWait, ADMIN_MSG2INDEX(pMsg));
            }
            Debug_Log(cLogCommon, cLogAllLevels, ("[ADMI] cHp2Ad_CqIoCmd OP=%d QC|%d\n", pMsg->hdr.b.opCode, gAdminQcnt[cAdmQueueWait]));

            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHp2Ad_CqIoCmd], sizeof(IPCCHp2Ad_t));
        }
        else break;
    }

    // Process Pending Queue
    while (gAdminQcnt[cAdmQueueWait] && (gXferCount < ADMIN_MAX_CMD_CNT))
    {
        //uint8_t msgIdx = ADMIN_POP_IPCC_QUEUE(cAdmQueueWait);
        uint8_t msgIdx = ADMIN_PEEK_IPCC_QUEUE(cAdmQueueWait);
        pMsg   = ADMIN_INDEX2MSG(msgIdx);

        if(gAdminProcMsgFuncTable[pMsg->hdr.b.opCode].fptr(pMsg) == cEcNoError) //cEcNotReady
        {
            ADMIN_POP_IPCC_QUEUE(cAdmQueueWait);
        }
        else break;
    }

    #if (0)
    void* pTraceLogMsg = NULL;
    if ((pTraceLogMsg = HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cExAd_CqTraceLogFlushShutdown], sizeof(MsgTraceLog_t))) != NULL)
    {
        if (HalNvme_ControllerGetShst(0) == cNvmeCcShStOccurring)
        {
            Debug_Log(cLogCommon, cLogInfo,("Nvme_ControlShutDownCpl fid:%x\n", 0));
            HalNvme_ControllerSetShst(0, cNvmeCcShStComplete);
        }

        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cExAd_CqTraceLogFlushShutdown], sizeof(MsgTraceLog_t));
    }
    #endif

    if (gAdminIfMgr.perfReqCnt == 0)
    {
        for (qid = cEx2Ad_CqAdminStatus; qid < cAdNumOfAdCmdCqId; qid++)
        {
            IpcAdminStatusEntry_t* pEntry;
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            void* PLatMonEntry;
            if(qid == cHpAd_CqLatMonStatus)
            {
                if((PLatMonEntry = HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[qid], sizeof(IpcHostOPCLatencyMon_MSG))))
                {
                    NvmeCmd_LatencyMonitorDoneMsg(PLatMonEntry , qid);
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[qid], sizeof(IpcHostOPCLatencyMon_MSG));
                }
                continue;
            }
            else if(qid == cDa1Ad_CqLatMonStatus || qid == cDa0Ad_CqLatMonStatus)
            {
                if((PLatMonEntry = HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[qid], sizeof(IpcDataOPCLatencyMon_MSG))))
                {
                    NvmeCmd_LatencyMonitorDoneMsg(PLatMonEntry , qid);
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[qid], sizeof(IpcDataOPCLatencyMon_MSG));
                }
                continue;
            }
            #endif
            while ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[qid], sizeof(IpcAdminStatusEntry_t))) != NULL)
            {
                //Todo: need review every core opcode.
                Debug_Log(cLogCommon, cLogAllLevels,("[ADMI] get Admin CQ %d (%dE,%dH,%dL,%dB) entry=%X cB|%X cB_State|%X State|%X OP=%d\n",
                        qid, cEx2Ad_CqAdminStatus, cHp2Ad_CqAdminStatus, cLut2Ad_CqAdminStatus, cBuf2Ad_CqAdminStatus,
                        pEntry, (uint32_t)pEntry->pCallBack, (uint32_t)pEntry->pCallBackState, pEntry->state, pEntry->opcode));

                if((pEntry->state) && (pEntry->pCallBackState != NULL))
                {
                    HostAdminCmdCtx_t* pHostCmd =  &gHostAdminCmd[pEntry->hostCmdId];
                    pEntry->pCallBackState(pHostCmd, pEntry);
                }
                else if (pEntry->pCallBack != NULL)
                {
                    pEntry->pCallBack(pEntry);
                }
                else
                {
                    switch(pEntry->opcode)
                    {
                        case cAdminOpcSysinfoSync:
                        {
                            AdminSysInfoSync(pEntry);
                        }
                            break;

                        case cAdminOpCommitAction:
                        {
                            FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
                            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
                            WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)pFwCfg->bootMode);
                            HostAdmin_DisableIrq();
                            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[qid], sizeof(IpcAdminStatusEntry_t));
                            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
                            // uint32_t* otfStatus = (uint32_t*)&(FirmwareConfig_GetFirmwareConfigPtr(FALSE)->otfStatus);
                            volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
                            HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
                        }
                            break;

                    #if (WORKLOADLOG_ENABLE == TRUE)
                        case cAdminOpcWorkLoadLog:
                        {
                            smWllRecordInfo.wllSaveOffset = pEntry->param0;
                            WorkLoadLogRecord_IrqHandler(0);
                        }
                            break;
                    #endif

                        case cAdminOpcThmlShutdown:
                        {
                            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

                            ipcAdminCmdEntry.opCode       = cBufferOpMisc;
                            ipcAdminCmdEntry.internal.opc = cBufMiscOpThermalShutdown;

                            HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
                        }
                            break;

                        case cAdminOpLbaAsynchronousEvent:
                        {
                            // LBA Asynchronous Event Request
                            uint64_t notifyAERFuncBmp, notifyAERFuncBmpH;
                            uint32_t notifyAERFuncBmpL;
                            uint32_t cmdId;
                            uint8_t  actBit;
                            uint8_t  result;
                            notifyAERFuncBmpH = pEntry->param0;
                            notifyAERFuncBmpL = pEntry->param1;
                            notifyAERFuncBmp  = (notifyAERFuncBmpH << 32) | notifyAERFuncBmpL;
                            while (notifyAERFuncBmp)
                            {
                                actBit = (__clzll(__rbitll(notifyAERFuncBmp)));      // Get first act bit from BMP
                                cmdId  = (actBit << cFunctionIndexShiftBit);
                                result = NvmeCmd_AsynchronousEventPeek(cmdId, cNotice, cLBAStatusInformationAlert);
                                Debug_Log(cLogFwImage, cLogInfo, ("Get AER|%x.%x cmdId|%x actBit|%x result|%x\n", U64_TO_U32_H(notifyAERFuncBmp), U64_TO_U32_L(notifyAERFuncBmp),
                                cmdId, actBit, result));
                                notifyAERFuncBmp &= ~(1ULL << actBit);      // Clear act bit
                            }
                        }
                            break;
                        #if TCG_ENABLE
                        case cAdminOpTcgReadLaa:
                        {
                            D_PRINTF("[ADMI] cAdminOpTcgReadLaa\n");
                            D_PRINTF("0x%X 0x%X 0x%X 0x%X\n", pEntry->param0, pEntry->param1, pEntry->param2, pEntry->param3);

                            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
                            ipcAdminCmdEntry.opCode = cMcTcgReadLaa;
                            ipcAdminCmdEntry.dw[0]  = pEntry->param0;// Laa and cnt
                            ipcAdminCmdEntry.dw[1]  = (pEntry->param1 + 0xC0000000);//buffer M7 to R8
                            ipcAdminCmdEntry.dw[2]  = pEntry->param2;
                            ipcAdminCmdEntry.dw[3]  = pEntry->param3;
                            HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
                        }
                            break;

                        case cAdminOpTcgWriteLaa:
                        {
                            // D_PRINTF("[ADMI] cAdminOpTcgWriteLaa\n");
                            // D_PRINTF("0x%X 0x%X 0x%X 0x%X\n", pEntry->param0, pEntry->param1, pEntry->param2, pEntry->param3);

                            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
                            ipcAdminCmdEntry.opCode = cBufferOpTcgWriteLaa;
                            ipcAdminCmdEntry.dw[0]  = pEntry->param0;// Laa and cnt
                            ipcAdminCmdEntry.dw[1]  = (pEntry->param1 + 0xC0000000);//buffer M7 to R8
                            ipcAdminCmdEntry.dw[2]  = pEntry->param2;
                            ipcAdminCmdEntry.dw[3]  = pEntry->param3;
                            HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
                        }
                            break;

                        case cAdminOpTcgRdWrLaaDone:
                        {
                            D_PRINTF("[ADMI] cAdminOpTcgRdWrLaaDone\n");
                            smTcgRdWrLaaDone = TRUE;
                        }
                            break;
                        #endif
                        default:
                            break;
                    }
                }

                // Update read pointer
                HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[qid], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
                Debug_Log(cLogCommon, cLogAllLevels,("[ADMI] update Admin CQ %d pointer\n", qid));
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc

    @param[in]  qid                     Ipc User queue ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
IDS_CODE Error_t HostAdmin_PollingMonMsg(void)
{
    AdminMon_ProcMonMsg();
    return cEcNoError;
}


Error_t HostAdmin_ResendIpccMsg(AdIpcSqId_t qID, HostAdminCmdCtx_t* pCmdCtx)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    MEM_COPY(&ipcAdminCmdEntry, &gAdminMiscInfo.reSendIpccInfo[pCmdCtx->intCmdId], sizeof(IpcAdminCmdEntry_t));

    result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    return result;
}


/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
