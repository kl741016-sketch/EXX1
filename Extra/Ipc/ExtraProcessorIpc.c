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
//! @file Extra PorcessorIpc.c
//! @brief Source file for Extra Core IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "Telemetry.h"
#include "WorkLoadLog.h"
#include "ExtraProcessorIpc.h"
#include "FwConfig.h"
#include "HalCpuSysTickM7.h"
#include "SysInfo.h"
#include "SmbusI2c.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#if (DEBUGDUMP_ENABLE)
#include "DebugDumpRecord.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

#if (_CLUSTER_ == _EX_CLUSTER_)
extern Stat_Smbus_t gSmbusStats;
#endif



// NOTE: This Sq.Cq Need to be 1.1 Mapping
const IpccQueueId_t extraSqMapping[] =
{
    cIpccQ_Ex2Ad_AdCmd,                   /// cExAd_SqAdCmd
    cIpccQ_Ex2Hp_TcgCmd,                  /// cExHp_SqTcgCmd
    cIpccQ_Ex2Ad_TcgCmd,                  /// cExAd_SqTcgCmd

    cIpccQ_Ex2Hp_SyncCmd,                 /// cExHp_SqSyncCmd
    cIpccQ_Ex2Da0_SyncCmd,                 /// cExD0_SqSyncCmd
    cIpccQ_Ex2Da1_SyncCmd,                 /// cExD1_SqSyncCmd
    cIpccQ_Ex2B0_SyncCmd,                 /// cExB0_SqSyncCmd
    cIpccQ_Ex2B1_SyncCmd,                 /// cExB1_SqSyncCmd
    cIpccQ_Ex2B2_SyncCmd,                 /// cExB2_SqSyncCmd
    cIpccQ_Ex2Ad_SyncCmd,                 /// cExAd_SqSyncCmd
    cIpccQ_Ex2Lut_SyncCmd,                /// cExLut_SqSyncCmd
    cIpccQ_Ex2Buffer_SyncCmd,             /// cEx2Buffer_SqSyncCmd
    // Tracelog
    cIpccQ_Ex2Ex_TraceLogCmd,             /// cExEx_SqTraceLogCmd
    cIpccQ_Ex2Ad_TraceLogFlushShutdown,   /// cExAd_SqTraceLogFlushShutdown
    cIpccQ_Ex2Ad_TraceLogRead,            /// cExAd_SqTraceLogRead
    cIpccQ_Ex2Ad_TraceLogActive,          /// cExAd_SqTraceLogActive
    cIpccQ_Ex2B0_TraceLogNandAccess,      /// cExB0_SqTraceLogNandAccess
    cIpccQ_Ex2B1_TraceLogNandAccess,      /// cExB1_SqTraceLogNandAccess
    cIpccQ_Ex2B2_TraceLogNandAccess,      /// cExB2_SqTraceLogNandAccess
    cIpccQ_Ex2Hp_PlpMrk,                  /// cExHp_SqPlpMrk
};

const IpccQueueId_t extraCqMapping[] =
{
    cIpccQ_Ad2Ex_AdCmd,                   /// cAdEx_CqAdCmd
    cIpccQ_Hp2Ex_SyncCmd,                 /// cHpEx_CqSyncCmd
    cIpccQ_Da02Ex_SyncCmd,                 /// cD0Ex_CqSyncCmd
    cIpccQ_Da12Ex_SyncCmd,                 /// cD1Ex_CqSyncCmd
    cIpccQ_B02Ex_SyncCmd,                 /// cB0Ex_CqSyncCmd
    cIpccQ_B12Ex_SyncCmd,                 /// cB1Ex_CqSyncCmd
    cIpccQ_B22Ex_SyncCmd,                 /// cB2Ex_CqSyncCmd
    cIpccQ_Ad2Ex_SyncCmd,                 /// cAdEx_CqSyncCmd
    cIpccQ_Lut2Ex_SyncCmd,                /// cLutEx_CqSyncCmd
    // Tracelog
    // Changing the order of the following will affect processing
    cIpccQ_Hp2Ex_TraceLogCmd,             /// cHpEx_CqTraceLogCmd
    cIpccQ_Da02Ex_TraceLogCmd,            /// cDa0Ex_CqTraceLogCmd
    cIpccQ_Buffer2Ex_TraceLogCmd,         /// cBufferEx_CqTraceLogCmd
    cIpccQ_Da12Ex_TraceLogCmd,            /// cDa1Ex_CqTraceLogCmd
    cIpccQ_B02Ex_TraceLogCmd,             /// cB0Ex_CqTraceLogCmd
    cIpccQ_B12Ex_TraceLogCmd,             /// cB1Ex_CqTraceLogCmd
    cIpccQ_Lut2Ex_TraceLogCmd,            /// cLutEx_CqTraceLogCmd
    cIpccQ_B22Ex_TraceLogCmd,             /// cB2Ex_CqTraceLogCmd
    cIpccQ_Ad2Ex_TraceLogCmd,             /// cAdEx_CqTraceLogCmd
    cIpccQ_Ex2Ex_TraceLogCmd,             /// cExEx_CqTraceLogCmd
    cIpccQ_Ad2Ex_TraceLogFlushShutdown,   /// cAdEx_CqTraceLogFlushShutdown
    cIpccQ_Ad2Ex_TraceLogRead,            /// cAdEx_CqTraceLogRead
    cIpccQ_Ad2Ex_TraceLogActive,          /// cAdEx_CqTraceLogActive
    cIpccQ_B02Ex_TraceLogNandAccess,      /// cB0Ex_CqTraceLogNandAccess
    cIpccQ_B12Ex_TraceLogNandAccess,      /// cB1Ex_CqTraceLogNandAccess
    cIpccQ_B22Ex_TraceLogNandAccess,      /// cB2Ex_CqTraceLogNandAccess
};

const IpccQueueInfo_t extraQueueConfig[] =
{
    // === SQ
    {.qId = cIpccQ_Ex2Ad_AdCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2Hp_TcgCmd     , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)          ,    .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TcgCmd     , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t),    .qSize = 128},
    // Sync
    {.qId = cIpccQ_Ex2Hp_SyncCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2Da0_SyncCmd   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2Da1_SyncCmd   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2B0_SyncCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2B1_SyncCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2B2_SyncCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2Ad_SyncCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ex2Lut_SyncCmd   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcIOMsg_t)      , .qSize = 64},
    {.qId = cIpccQ_Ex2Buffer_SyncCmd, .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCEx2Buffer_t) , .qSize = 128},
    // Wll
    {.qId = cIpccQ_Ex2Lut_WllCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)        , .qSize = 128},
    // Tracelog
    {.qId = cIpccQ_Ex2Ex_TraceLogCmd   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)   , .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TraceLogFlushShutdown   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)   , .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TraceLogRead   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)   , .qSize = 32},
    {.qId = cIpccQ_Ex2Ad_TraceLogActive   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)   , .qSize = 32},
    {.qId = cIpccQ_Ex2B0_TraceLogNandAccess   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)   , .qSize = 128},
    {.qId = cIpccQ_Ex2B1_TraceLogNandAccess   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)   , .qSize = 128},
    {.qId = cIpccQ_Ex2B2_TraceLogNandAccess   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)   , .qSize = 128},

    // Plp Marker
    {.qId = cIpccQ_Ex2Hp_PlpMrk     , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t) , .qSize = 32},
    // === CQ
    {.qId = cIpccQ_Ad2Ex_AdCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)       , .qSize = 128},
    // Sync
    {.qId = cIpccQ_Hp2Ex_SyncCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Da02Ex_SyncCmd   , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Da12Ex_SyncCmd   , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_B02Ex_SyncCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_B12Ex_SyncCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_B22Ex_SyncCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Ad2Ex_SyncCmd    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)       , .qSize = 128},
    {.qId = cIpccQ_Lut2Ex_SyncCmd   , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)        , .qSize = 32},
    // Misc
    {.qId = cIpccQ_Hp2Extra_Misc    , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)       , .qSize = 128},
     // Monitor
    {.qId = cIpccQ_Hp2Ex_MonCmd     , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)        , .qSize = 128, .qIrqEnable = 1},
    // Tracelog
    {.qId = cIpccQ_Hp2Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Da02Ex_TraceLogCmd   , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Buffer2Ex_TraceLogCmd, .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Da12Ex_TraceLogCmd   , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_B02Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_B12Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Lut2Ex_TraceLogCmd   , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_B22Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ex2Ex_TraceLogCmd    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogFlushShutdown    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogRead    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_Ad2Ex_TraceLogActive    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)  , .qSize = 32},
    {.qId = cIpccQ_B02Ex_TraceLogNandAccess    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)  , .qSize = 128},
    {.qId = cIpccQ_B12Ex_TraceLogNandAccess    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)  , .qSize = 128},
    {.qId = cIpccQ_B22Ex_TraceLogNandAccess    , .qType = cIpccConsumerQueue,  .qLoc = ((_CLUSTER_ * 4) + _CORE_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)  , .qSize = 128},
};
COMPILE_ASSERT(sizeof(extraQueueConfig) == (sizeof(IpccQueueInfo_t) * (cExNumberOfSqId + cExNumberOfCqId)), "extraQueueConfig size ERROR");

HalFwQueueMgr64B_t* gExIpccSqMgr[cExNumberOfSqId];
HalFwQueueMgr64B_t* gExIpccCqMgr[cExNumberOfCqId];

IpccQueueMgr_t gLocalQueueMgr;
bool           gWllRetry = false;

//-----------------------------------------------------------------------------
/**
    @brief Extra_IpcInitQueue core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Extra_IpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum = cExNumberOfSqId + cExNumberOfCqId;

    gLocalQueueMgr.sqNum = cExNumberOfSqId;
    gLocalQueueMgr.cqNum = cExNumberOfCqId;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gExIpccSqMgr;
    gLocalQueueMgr.cqMgr = gExIpccCqMgr;

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        SetupIpccQueue(&extraQueueConfig[qIdx], &gLocalQueueMgr);
    }

    Ipc_SetQueueInitDoneBmp();
}

//-----------------------------------------------------------------------------
/**
    @brief Extra Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID
    @param[in]  pMsg                    pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t Extra_SendSyncMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = (Msg_t*)HalIpcc_RequestProducerQueueEntry(gExIpccSqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gExIpccSqMgr[localQID], size);

        return cEcNoError;
    }
}


//-----------------------------------------------------------------------------
/**
    @brief Tcg msg seed to Extra ( Security Send command )

    @param[in]  pMsg                    pointer to the entry structure

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void  Extra_SendTcgMsg(void* pMsg)
{
    TcgMsg_t TcgMsg;
    uint8_t  NSSF;
    uint8_t  SPSP0;
    uint8_t  SPSP1;
    uint8_t  SECP;
    MEM_COPY(&TcgMsg, pMsg, sizeof(TcgMsg_t));

    NSSF = TcgMsg.NSSF;
    SPSP0 = TcgMsg.SPSP0;
    SPSP1 = TcgMsg.SPSP1;

    D_PRINTF("[debug]Extra_SendTcgMsg NSSF:%d SPSP0:%d\n",NSSF, SPSP0);
}

//-----------------------------------------------------------------------------
/**
    @brief Tcg msg seed to Extra ( Security Receive command )

    @param[in]  pMsg                    pointer to the entry structure

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void  Extra_ReceiveTcgMsg(void* pMsg)
{
        TcgMsg_t TcgMsg;
    uint8_t  NSSF;
    uint8_t  SPSP0;
    uint8_t  SPSP1;
    uint8_t  SECP;
    MEM_COPY(&TcgMsg, pMsg, sizeof(TcgMsg_t));

    NSSF = TcgMsg.NSSF;
    SPSP0 = TcgMsg.SPSP0;
    SPSP1 = TcgMsg.SPSP1;
    D_PRINTF("[debug]Extra_ReceiveTcgMsg NSSF:%d SPSP0:%d\n",NSSF, SPSP0);
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
