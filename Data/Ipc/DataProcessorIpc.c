/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"

#include "DataProcessorIpc.h"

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
const IpccQueueId_t data1SqMapping[] =
{
    cIpccQ_Da12Ad_AdCmd,                   /// cDa1Ad_SqAdCmd
    cIpccQ_Da12Ad_LatMonCmd,               /// cDa1Ad_SqLatMonCmd
    cIpccQ_Da12Ex_SyncCmd,                 /// cDa1Ex_SqSyncCmd
    cIpccQ_Da12Hp_IoCmd,                   /// cDa1Hp_SqIoCmd
    cIpccQ_Da12B0_ReqCmd,                  /// cDa1B0_SqReqCmd
    cIpccQ_Da12B1_ReqCmd,                  /// cDa1B1_SqReqCmd
    cIpccQ_Da12B2_ReqCmd,                  /// cDa1B2_SqReqCmd
    // Tracelog
    cIpccQ_Da12Ex_TraceLogCmd,             /// cDa1Ex_SqTraceLogCmd
    cIpccQ_Da12Hp_PlpMrk,                  /// cDa1Hp_SqPlpMrk
};

const IpccQueueId_t data1CqMapping[] =
{
    cIpccQ_Ad2Da1_AdCmd,                   /// cAdDa1_CqAdCmd
    cIpccQ_Ex2Da1_SyncCmd,                 /// cExDa1_CqSyncCmd
    cIpccQ_Hp2Da1_MonCmd,                  /// cHpDa1_CqMonCmd
    cIpccQ_Hp2Da1_IoCmd,                   /// cHpDa1_CqIoCmd
    cIpccQ_Lut2Da1_IoCmd,                  /// cLutDa1_CqIoCmd
    cIpccQ_B02Da1_ReqCmd,                  /// cB0Da1_CqReqCmd
    cIpccQ_B12Da1_ReqCmd,                  /// cB1Da1_CqReqCmd
    cIpccQ_B22Da1_ReqCmd,                  /// cB2Da1_CqReqCmd
};

const IpccQueueInfo_t data1QueueConfig[] =
{
    // === SQ
    // Admin
    {.qId = cIpccQ_Da12Ad_AdCmd        , .qType = cIpccProducerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Da12Ad_LatMonCmd    , .qType = cIpccProducerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcDataOPCLatencyMon_MSG), .qSize = 512},
    // Sync
    {.qId = cIpccQ_Da12Ex_SyncCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // I/O
    {.qId = cIpccQ_Da12Hp_IoCmd        , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)             , .qSize = 1024},
    {.qId = cIpccQ_Da12Buffer_IoCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 1024},
    {.qId = cIpccQ_Da12Buffer_OpenWl   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 1024},
    {.qId = cIpccQ_Da12Lut_IoCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcReadUncInfo_t)        , .qSize = 1024},
    {.qId = cIpccQ_Da12Lut_L2pCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcRwUpdtMSB_t)          , .qSize = 1024},

    {.qId = cIpccQ_Da12B0_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},
    {.qId = cIpccQ_Da12B1_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},
    {.qId = cIpccQ_Da12B2_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},

    {.qId = cIpccQ_Da12Hp_RstCpl       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)             , .qSize = 128},
    // Tracelog
    {.qId = cIpccQ_Da12Ex_TraceLogCmd  , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},

    // Plp Marker
    {.qId = cIpccQ_Da12Hp_PlpMrk       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    // === CQ
    // Admin
    {.qId = cIpccQ_Ad2Da1_AdCmd        , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 256},
    // Sync
    {.qId = cIpccQ_Ex2Da1_SyncCmd      , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // Monitor
    {.qId = cIpccQ_Hp2Da1_MonCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128, .qIrqEnable = 1},
    // I/O
    {.qId = cIpccQ_Hp2Da1_IoCmd        , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Da_t)             , .qSize = 1024},
    {.qId = cIpccQ_Lut2Da1_IoCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCLut2Da_t)            , .qSize =  256},
    {.qId = cIpccQ_Buffer2Data1_IoCmd  , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t)            , .qSize =  1024},

    {.qId = cIpccQ_B02Da1_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 256},
    {.qId = cIpccQ_B12Da1_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 256},
    {.qId = cIpccQ_B22Da1_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 256},
    // Misc
    {.qId = cIpccQ_Hp2Da1_Misc         , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)               , .qSize = 128},
};
COMPILE_ASSERT(sizeof(data1QueueConfig) == (sizeof(IpccQueueInfo_t) * (cDa1NumberOfSqId + cDa1NumberOfCqId)), "data1QueueConfig size ERROR");

const IpccQueueInfo_t data0QueueConfig[] =
{
    //===SQ
    // Admin
    {.qId = cIpccQ_Da02Ad_AdCmd        , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 512},
    {.qId = cIpccQ_Da02Ad_LatMonCmd    , .qType = cIpccProducerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcDataOPCLatencyMon_MSG), .qSize = 512},
    // Sync
    {.qId = cIpccQ_Da02Ex_SyncCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 512},
    // I/O
    {.qId = cIpccQ_Da02Hp_IoCmd        , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)             , .qSize = 1024},
    {.qId = cIpccQ_Da02Buffer_IoCmd    , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 1024},
    {.qId = cIpccQ_Da02Buffer_OpenWl   , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 1024},
    {.qId = cIpccQ_Da02Lut_IoCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcReadUncInfo_t)        , .qSize = 1024},
    {.qId = cIpccQ_Da02Lut_L2pCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcRwUpdtMSB_t)          , .qSize = 1024},

    {.qId = cIpccQ_Da02B0_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},
    {.qId = cIpccQ_Da02B1_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},
    {.qId = cIpccQ_Da02B2_ReqCmd       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 512},

    {.qId = cIpccQ_Da02Hp_RstCpl       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)              , .qSize = 128},

    // Tracelog
    {.qId = cIpccQ_Da02Ex_TraceLogCmd  , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)           , .qSize = 32},

    // Plp Marker
    {.qId = cIpccQ_Da02Hp_PlpMrk       , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    //===CQ
    {.qId = cIpccQ_Ad2Da0_AdCmd        , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 128,},
    // Sync
    {.qId = cIpccQ_Ex2Da0_SyncCmd      , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // Monitor
    {.qId = cIpccQ_Hp2Da0_MonCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128, .qIrqEnable = 1},
    // I/O
    {.qId = cIpccQ_Hp2Da0_IoCmd        , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Da_t)             , .qSize = 1024},
    {.qId = cIpccQ_Lut2Da0_IoCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCLut2Da_t)            , .qSize =  256},
    {.qId = cIpccQ_Buffer2Data0_IoCmd  , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t)            , .qSize =  1024},

    {.qId = cIpccQ_B02Da0_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 512},
    {.qId = cIpccQ_B12Da0_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 512},
    {.qId = cIpccQ_B22Da0_ReqCmd       , .qType = cIpccConsumerQueue,  .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 512},
    // Misc
    {.qId = cIpccQ_Hp2Da0_Misc         , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)               , .qSize = 128},
};
COMPILE_ASSERT(sizeof(data0QueueConfig) == (sizeof(IpccQueueInfo_t) * (cDa0NumberOfSqId + cDa0NumberOfCqId)), "data0QueueConfig size ERROR");

#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
HalFwQueueMgr64B_t* gDa1IpccSqMgr[cDa1NumberOfSqId];
HalFwQueueMgr64B_t* gDa1IpccCqMgr[cDa1NumberOfCqId];
IpccQueueMgr_t      gData1QueueMgr;
#else
HalFwQueueMgr64B_t* gDa0IpccSqMgr[cDa0NumberOfSqId];
HalFwQueueMgr64B_t* gDa0IpccCqMgr[cDa0NumberOfCqId];
IpccQueueMgr_t      gData0QueueMgr;
#endif

#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
//-----------------------------------------------------------------------------
/**
    @brief Data1 core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Data1_IpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum = cDa1NumberOfSqId + cDa1NumberOfCqId;

    gData1QueueMgr.sqNum = cDa1NumberOfSqId;
    gData1QueueMgr.cqNum = cDa1NumberOfCqId;

    gData1QueueMgr.sqCnt = 0;
    gData1QueueMgr.cqCnt = 0;

    gData1QueueMgr.sqMgr = gDa1IpccSqMgr;
    gData1QueueMgr.cqMgr = gDa1IpccCqMgr;

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &engineQueueConfig[qIdx]));
        SetupIpccQueue(&data1QueueConfig[qIdx], &gData1QueueMgr);
    }

    Ipc_SetQueueInitDoneBmp();
}
#else
//-----------------------------------------------------------------------------
/**
    @brief Data0 core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Data0_IpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum = cDa0NumberOfSqId + cDa0NumberOfCqId;

    gData0QueueMgr.sqNum = cDa0NumberOfSqId;
    gData0QueueMgr.cqNum = cDa0NumberOfCqId;

    gData0QueueMgr.sqCnt = 0;
    gData0QueueMgr.cqCnt = 0;

    gData0QueueMgr.sqMgr = gDa0IpccSqMgr;
    gData0QueueMgr.cqMgr = gDa0IpccCqMgr;

    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] SQ|%X CQ|%X\n", gPpIpccSqMgr, gPpIpccCqMgr));
    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] glocalMgr ADDR|%X SQ|%X CQ|%X\n", &gLocalQueueMgr, (gLocalQueueMgr.sqMgr), (gLocalQueueMgr.cqMgr)));
    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] origin localMgr SQ|%X CQ|%X\n", gLocalQueueMgr.sqMgr[0], gLocalQueueMgr.cqMgr[0]));

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &dataCoreQueueConfig[qIdx]));
        SetupIpccQueue(&data0QueueConfig[qIdx], &gData0QueueMgr);
    }

    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] initDone localMgr SQ|%X CQ|%X\n", gLocalQueueMgr.sqMgr[0], gLocalQueueMgr.cqMgr[0]));


    Ipc_SetQueueInitDoneBmp();
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Engine Core Dump IPCC Queue Info

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)

DRAM_CODE

void Data1_DumpAllQueue(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    D_PRINTF("\n[DATA1] DumpIPCC Info\n");

    D_PRINTF("==SQ\n");
    for (idx = 0; idx < cDa1NumberOfSqId; idx++)
    {
        ptrIfEnPtr = gDa1IpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gDa1IpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gDa1IpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Unused|%X\n"
            , idx
            , data1SqMapping[idx]
            , gDa1IpccSqMgr[idx]
            , gDa1IpccSqMgr[idx]->queueMgr.sq.queueSize
            , ptrIfEnPtr,gDa1IpccSqMgr[idx]->queueMgr.sq.fwWrPtr
            , HalIpcc_GetProducerQueueAvailableSize(gDa1IpccSqMgr[idx]));
    }

    D_PRINTF("==CQ\n");
    for (idx = 0; idx < cDa1NumberOfCqId; idx++)
    {
        ptrIfEnPtr = gDa1IpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gDa1IpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gDa1IpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Used|%X\n"
            , idx
            , data1CqMapping[idx]
            , gDa1IpccCqMgr[idx]
            , gDa1IpccCqMgr[idx]->queueMgr.cq.queueSize
            , gDa1IpccCqMgr[idx]->queueMgr.cq.fwRdPtr
            , ptrIfEnPtr
            , HalIpcc_GetConsumerQueueAvailableSize(gDa1IpccCqMgr[idx]));
    }
}
#endif
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
