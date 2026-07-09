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
//! @file ProtocolProcessorIpc.c
//! @brief Source file for Host Protocol core(R8-1-Core0) IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "RegIpcc.h"
#include "HalIpcc.h"
#include "HalIrq.h"
#include "FiberScheduler.h"

#include "Host.h"
#include "Ipc.h"

#include "ProtocolProcessorIpc.h"
#include "SharedVarsSoc.h"
#include "NvmeFwia.h"
#include "Gc.h"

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
// void SetupIpccQueue(&IpccQueueInfo_t qInfo, IpccQueueMgr_t* queueMgr);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const IpccQueueId_t protocolSqMapping[] =
{
    cIpccQ_Hp2Ad_AdCmd,                   /// cHpAd_SqAdminStatus
    cIpccQ_Hp2Ex_SyncCmd,                 /// cHpEx_SqSyncCmd
    cIpccQ_Hp2Ad_LatMonCmd,
    cIpccQ_Hp2Ad_MonCmd,                  /// cHpAd_SqMonCmd
    cIpccQ_Hp2Da1_MonCmd,                 /// cHpEg_SqMonCmd
    cIpccQ_Hp2Lut_MonCmd,                 /// cHpLut_SqMonCmd
    cIpccQ_Hp2Da0_MonCmd,
    cIpccQ_Hp2Ex_MonCmd,
    cIpccQ_Hp2B0_MonCmd,                  /// cHpB0_SqMonCmd
    cIpccQ_Hp2B1_MonCmd,                  /// cHpB1_SqMonCmd
    cIpccQ_Hp2B2_MonCmd,                  /// cHpB2_SqMonCmd
    cIpccQ_Hp2Da1_IoCmd,
    cIpccQ_Hp2Da0_IoCmd,
    // Tracelog
    cIpccQ_Hp2Ex_TraceLogCmd,             /// cHpEx_TraceLogCmd
};

const IpccQueueId_t protocolCqMapping[] =
{
    cIpccQ_Ad2Hp_AdCmd,                   /// cAdHp_CqAdminStatus
    cIpccQ_Ex2Hp_TcgCmd,                  /// cExHp_CqTcgCmd
    cIpccQ_Ex2Hp_SyncCmd,                 /// cExHp_CqSyncCmd
    cIpccQ_Da12Hp_IoCmd,
    cIpccQ_Lut2Hp_IoCmd,                  /// cLutHp_CqIoCmd
    cIpccQ_Da02Hp_IoCmd,
    cIpccQ_Buffer2Hp_PlpMrk,
    cIpccQ_Lut2Hp_PlpMrk,                 /// cLutHp_CqPlpMrk
    cIpccQ_Da02Hp_PlpMrk,                 /// cDa0Hp_CqPlpMrk
    cIpccQ_Da12Hp_PlpMrk,                 /// cDa1Hp_CqPlpMrk
    cIpccQ_B02Hp_PlpMrk,                  /// cB0Hp_CqPlpMrk
    cIpccQ_B12Hp_PlpMrk,                  /// cB1Hp_CqPlpMrk
    cIpccQ_B22Hp_PlpMrk,                  /// cB2Hp_CqPlpMrk
    cIpccQ_Ad2Hp_PlpMrk,                  /// cAdHp_CqPlpMrk
    cIpccQ_Ex2Hp_PlpMrk,                  /// cExHp_CqPlpMrk
};

const IpccQueueId_t monSqMappingCPU[15] =
{// Refine it
    cIpccQueueEnd,
    cIpccQueueEnd,
    cIpccQ_Hp2Ad_MonCmd,
    cIpccQ_Hp2Da1_MonCmd,
    cIpccQ_Hp2Lut_MonCmd,
    cIpccQ_Hp2Da0_MonCmd,
    cIpccQ_Hp2Ex_MonCmd,
    cIpccQ_Hp2B0_MonCmd,
    cIpccQ_Hp2B1_MonCmd,
    cIpccQ_Hp2B2_MonCmd,
    cIpccQueueEnd,
    cIpccQueueEnd,
    cIpccQueueEnd,
    cIpccQueueEnd
};

const IpccQueueInfo_t protocolQueueConfig[] =
{
    // === SQ
    // Admin
    {.qId = cIpccQ_Hp2Ad_AdCmd     , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    {.qId = cIpccQ_Hp2Ad_IoCmd     , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Ad_t)             , .qSize = 512},
    {.qId = cIpccQ_Hp2Ad_LatMonCmd , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcHostOPCLatencyMon_MSG), .qSize = 512},
    {.qId = cIpccQ_Hp2Ad_CrDeQueue , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize = 256},
    // Sync
    {.qId = cIpccQ_Hp2Ex_SyncCmd   , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // Monitor
    {.qId = cIpccQ_Hp2Ad_MonCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2Da1_MonCmd   , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2Lut_MonCmd   , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2Da0_MonCmd   , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2Ex_MonCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2B0_MonCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2B1_MonCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2B2_MonCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},
    {.qId = cIpccQ_Hp2Buffer_MonCmd, .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize = 128},

    // I/O
    {.qId = cIpccQ_Hp2Da0_IoCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Da_t)             , .qSize = 1024},
    {.qId = cIpccQ_Hp2Da1_IoCmd    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCHp2Da_t)             , .qSize = 1024},
    {.qId = cIpccQ_Hp2Buffer_IoCmd , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcIOMsg_t)              , .qSize = 1024},

    // GC
    {.qId = cIpccQ_Hp2Buffer_GcReq , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(GcIpccMsg_t)             , .qSize = 64 },

    // Misc Event (Reset, FwCommit, Abort, ....)
    {.qId = cIpccQ_Hp2Buffer_Misc   , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2Lut_Misc      , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2Da0_Misc      , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2Da1_Misc      , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2B0_Misc       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2B1_Misc       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2B2_Misc       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2Extra_Misc    , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    {.qId = cIpccQ_Hp2Ad_Misc       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)              , .qSize = 128},
    // Tracelog
    {.qId = cIpccQ_Hp2Ex_TraceLogCmd       , .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)             , .qSize = 32},

    // === CQ
    // Admin
    {.qId = cIpccQ_Ad2Hp_AdCmd     , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize = 256},
    {.qId = cIpccQ_Ad2Hp_IoCmd     , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 32},
    // Tcg
    {.qId = cIpccQ_Ex2Hp_TcgCmd    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 32},
    // Sync
    {.qId = cIpccQ_Ex2Hp_SyncCmd   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize = 128},
    // I/O
    {.qId = cIpccQ_Da02Hp_IoCmd    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)             , .qSize = 1024},
    {.qId = cIpccQ_Da12Hp_IoCmd    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCDa2Hp_t)             , .qSize = 1024},
    {.qId = cIpccQ_Lut2Hp_IoCmd    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 1024},
    {.qId = cIpccQ_Buffer2Hp_IoCmd , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 32},

    // Reset
    {.qId = cIpccQ_Da02Hp_RstCpl   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReset2Hp_t)           , .qSize = 128},
    {.qId = cIpccQ_Da12Hp_RstCpl   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReset2Hp_t)           , .qSize = 128},
    {.qId = cIpccQ_Buffer2Hp_ReqCpl, .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReset2Hp_t)           , .qSize = 128},

    // Plp Marker
    {.qId = cIpccQ_Buffer2Hp_PlpMrk, .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_Lut2Hp_PlpMrk   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_Da02Hp_PlpMrk   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_Da12Hp_PlpMrk   , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_B02Hp_PlpMrk    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_B12Hp_PlpMrk    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_B22Hp_PlpMrk    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_Ad2Hp_PlpMrk    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    {.qId = cIpccQ_Ex2Hp_PlpMrk    , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize = 32},
    // UncTable Update
    {.qId = cIpccQ_Lut2Hp_Unc      , .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t)                , .qSize = 32},
    {.qId = cIpccQ_Buffer2Hp_IoError, .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint64_t)               , .qSize = 256},

};
COMPILE_ASSERT(sizeof(protocolQueueConfig) == (sizeof(IpccQueueInfo_t) * (cHpNumberOfSqId + cHpNumberOfCqId)), "protocolQueueConfig size ERROR");


#if _CPU_FUNC_ != CPU_FUNC_DATA1_MAIN
HalFwQueueMgr64B_t* gPpIpccSqMgr[cHpNumberOfSqId];
HalFwQueueMgr64B_t* gPpIpccCqMgr[cHpNumberOfCqId];
IpccQueueMgr_t      gLocalQueueMgr;
#endif

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
//-----------------------------------------------------------------------------
/**
    @brief Protocol core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HostProtocol_HostIpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum = cHpNumberOfSqId + cHpNumberOfCqId;

    gLocalQueueMgr.sqNum = cHpNumberOfSqId;
    gLocalQueueMgr.cqNum = cHpNumberOfCqId;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gPpIpccSqMgr;
    gLocalQueueMgr.cqMgr = gPpIpccCqMgr;

    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] SQ|%X CQ|%X\n", gPpIpccSqMgr, gPpIpccCqMgr));
    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] glocalMgr ADDR|%X SQ|%X CQ|%X\n", &gLocalQueueMgr, (gLocalQueueMgr.sqMgr), (gLocalQueueMgr.cqMgr)));
    // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] origin localMgr SQ|%X CQ|%X\n", gLocalQueueMgr.sqMgr[0], gLocalQueueMgr.cqMgr[0]));

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &protocolQueueConfig[qIdx]));
        SetupIpccQueue(&protocolQueueConfig[qIdx], &gLocalQueueMgr);
    }
    Ipc_SetQueueInitDoneBmp();
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Send Ipc message thru Ipc

    @param[in]  qid                     Ipc User queue ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HostProtocol_SendIpccMsg(uint32_t qid, void* pData, uint32_t size)
{
    Error_t result = cEcNoError;

    if (pData == NULL)
    {
        return cEcBufferEmpty;
    }
    void* pEntry = HalIpcc_RequestProducerQueueEntry(gPpIpccSqMgr[qid], size);
    if (pEntry == NULL)
    {
        return cEcOutOfResources;
    }
    else
    {
        //Mrvl_MemCopyU32(pEntry, pData, size / 4);
        MEM_COPY(pEntry, pData, size);
    }
    HalIpcc_UpdateProducerQueueWrPtr(gPpIpccSqMgr[qid], size);
    return result;
}

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
//-----------------------------------------------------------------------------
/**
    @brief Send XferDone message thru Ipc

    @param[in]  qid                     Ipc User queue ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte
    @brief Send Mon Cmd message thru Ipc

    @param[in]  cpuId                   Target Cpu ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
Error_t HostProtocol_SendIpcMonMsg(uint8_t cpuId, void* pData, uint32_t size)
{
    HalFwQueueMgr64B_t* qid;
    Error_t   result;
    uint32_t  genIrq;
    uint16_t  clusterID;
    uint16_t  coreID;

    result    = cEcNoError;
    genIrq    = TRUE;
    clusterID = cpuId >> 2;
    coreID    = cpuId  % 4;

    if ((pData == NULL) || clusterID > _EX_CLUSTER_)
    {
        D_PRINTF("SendMonMsgOverflow cpuId|%02X\n", cpuId);
        return cEcError;
    }
    else
    {
        // D_PRINTF("[C0C0] Send cpuId|0x%02X|C%d|C%d\n", cpuId, clusterID, coreID);
    }

    switch (cpuId) {
        case CPU_FUNC_HOST_MAIN:
            D_PRINTF("cpuId|0x%02X|%d|%d Assert\n", cpuId, clusterID, coreID);
            ASSERT(0);
            break;
        case CPU_FUNC_DATA0_MAIN:
            qid = gPpIpccSqMgr[cHpDa0_SqMonCmd];
            break;
        case CPU_FUNC_DATA1_MAIN:
            qid = gPpIpccSqMgr[cHpDa1_SqMonCmd];
            break;
        case CPU_FUNC_BUFF_MAIN:
            qid = gPpIpccSqMgr[cHpBuffer_SqMonCmd];
            break;
        case CPU_FUNC_LUT_MAIN:
            qid = gPpIpccSqMgr[cHpLut_SqMonCmd];
            break;
        case CPU_FUNC_MEDIA_MAIN:
            qid = gPpIpccSqMgr[cHpB0_SqMonCmd];
            break;
        case CPU_FUNC_MEDIA_PARA0:
            qid = gPpIpccSqMgr[cHpB1_SqMonCmd];
            break;
        case CPU_FUNC_MEDIA_PARA1:
            qid = gPpIpccSqMgr[cHpB2_SqMonCmd];
            break;
        case CPU_FUNC_ADMIN_MAIN:
            qid = gPpIpccSqMgr[cHpAd_SqMonCmd];
            break;
        case CPU_FUNC_EXTRA_MAIN:
            qid = gPpIpccSqMgr[cHpEx_SqMonCmd];
            break;
        default:
            D_PRINTF("cpuId|0x%02X|%d|%d Assert\n", cpuId, clusterID, coreID);
            ASSERT(0);
            break;
    }

    void* pEntry = (void*)HalIpcc_RequestProducerQueueEntry((HalFwQueueMgr64B_t*)qid, size);

    if (pEntry == NULL)
    {
        D_PRINTF("[EGIN] NO IPCC Msg \n");
        result = cEcError;
    }
    else
    {
        Mrvl_MemCopyU32(pEntry, pData, size / 4);
        HalIpcc_UpdateProducerQueueWrPtr(qid, size);
    }

    return result;
}

DRAM_CODE void HostProtocol_SetFwCommitMsg(uint8_t cpuId, MsgMisc_t* pMsg)
{
    switch (cpuId) {
        case CPU_FUNC_DATA0_MAIN:
        case CPU_FUNC_DATA1_MAIN:
            pMsg->hdr.b.opCode = cMcFwCommit;
            break;
        case CPU_FUNC_BUFF_MAIN:
            pMsg->hdr.b.opCode = cBufferOpFwCommit;
            break;
        case CPU_FUNC_LUT_MAIN:
            pMsg->hdr.b.opCode = cLutOpFwCommit;
            break;
        case CPU_FUNC_MEDIA_MAIN:
        case CPU_FUNC_MEDIA_PARA0:
        case CPU_FUNC_MEDIA_PARA1:
            pMsg->hdr.b.opCode = cReqMediaFwCommit;
            break;
        case CPU_FUNC_ADMIN_MAIN:
            pMsg->hdr.b.opCode = cAdminOpCommitAction;
            break;
        case CPU_FUNC_EXTRA_MAIN:
            pMsg->hdr.b.opCode = cIpcOpcFwUpdtOTF;
            break;
        default:
            D_PRINTF("cpuId|0x%02X|%d|%d Assert\n", cpuId, _CLUSTER_, _CORE_);
            ASSERT(0);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Send XferDone message thru Ipc

    @param[in]  qid                     Ipc User queue ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte
    @brief Send Mon Cmd message thru Ipc

    @param[in]  cpuId                   Target Cpu ID
    @param[in]  pData                   pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
Error_t HostProtocol_SendMiscEventMsg(uint8_t cpuId, void* pData, uint32_t size)
{
    HalFwQueueMgr64B_t* qid;
    Error_t   result;
    uint32_t  genIrq;
    uint16_t  clusterID;
    uint16_t  coreID;

    result    = cEcNoError;
    genIrq    = TRUE;
    clusterID = cpuId >> 2;
    coreID    = cpuId  % 4;

    if ((pData == NULL) || clusterID > _EX_CLUSTER_)
    {
        D_PRINTF("SendMonMsgOverflow cpuId|%02X\n", cpuId);
        return cEcError;
    }
    else
    {
        Debug_Log(cLogHost, cLogInfo, ("[Misc] Ipcc|C%dC%d\n", clusterID, coreID));
    }

    switch (cpuId) {
        case CPU_FUNC_HOST_MAIN:
            D_PRINTF("cpuId|0x%02X|%d|%d Assert\n", cpuId, clusterID, coreID);
            ASSERT(0);
            break;
        case CPU_FUNC_DATA0_MAIN:
            qid = gPpIpccSqMgr[cHpDa0_SqIoCmd];
            break;
        case CPU_FUNC_DATA1_MAIN:
            qid = gPpIpccSqMgr[cHpDa1_SqIoCmd];
            break;
        case CPU_FUNC_BUFF_MAIN:
            qid = gPpIpccSqMgr[cHp2Buffer_Misc];
            break;
        case CPU_FUNC_LUT_MAIN:
            qid = gPpIpccSqMgr[cHp2Lut_Misc];
            break;
        case CPU_FUNC_MEDIA_MAIN:
            qid = gPpIpccSqMgr[cHp2B0_Misc];
            break;
        case CPU_FUNC_MEDIA_PARA0:
            qid = gPpIpccSqMgr[cHp2B1_Misc];
            break;
        case CPU_FUNC_MEDIA_PARA1:
            qid = gPpIpccSqMgr[cHp2B2_Misc];
            break;
        case CPU_FUNC_ADMIN_MAIN:
            qid = gPpIpccSqMgr[cHp2Ad_Misc];
            break;
        case CPU_FUNC_EXTRA_MAIN:
            qid = gPpIpccSqMgr[cHp2Extra_Misc];
            break;
        default:
            D_PRINTF("cpuId|0x%02X|%d|%d Assert\n", cpuId, clusterID, coreID);
            ASSERT(0);
            break;
    }

    void* pEntry = (void*)HalIpcc_RequestProducerQueueEntry((HalFwQueueMgr64B_t*)qid, size);

    if (pEntry == NULL)
    {
        D_PRINTF("[EGIN] NO IPCC Msg \n");
        result = cEcError;
    }
    else
    {
        Mrvl_MemCopyU32(pEntry, pData, size / 4);
        HalIpcc_UpdateProducerQueueWrPtr(qid, size);
    }
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Host Protocol IPCC Queue Info

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HostProtocol_DumpIpccInfo(void)
{
    uint8_t  sendCoreNo, recvCoreNo;
    uint32_t sendBase, recvBase;
    uint32_t idx;
    uint32_t sqW, sqR;
    uint32_t cqW, cqR;
    volatile IpccQueue_t* pQueueContext  = NULL;

    for (idx = 0; idx < cIpccQueueEnd; idx++)
    {
        pQueueContext = (volatile IpccQueue_t*)((uint32_t)(&rIpcc.ipccQ0SqCfg) + idx * 128);

        sendCoreNo = pQueueContext->sq.sqBaseAddr.b.LOCATION;
        sendBase   = pQueueContext->sq.sqBaseAddr.b.BASE_ADDR;
        sqW        = pQueueContext->sq.sqWrPtr.b.WR_PTR;
        sqR        = pQueueContext->sq.sqRdPtr.b.RD_PTR;

        recvCoreNo = pQueueContext->cq.cqBaseAddr.b.LOCATION;
        recvBase   = pQueueContext->cq.cqBaseAddr.b.BASE_ADDR;
        cqW        = pQueueContext->cq.cqWrPtr.b.WR_PTR;
        cqR        = pQueueContext->cq.cqRdPtr.b.RD_PTR;

        Debug_Log(cLogMonitor, cLogAllLevels, ("HwQid|%3u Send[CPU|%2d base|%X] Recv[CPU|%2d base|%X] rptr|%X.%X wptr|%X.%X\n", idx, sendCoreNo, sendBase, recvCoreNo, recvBase, sqR, cqR, sqW, cqW));
    }
}

void HostProtocol_DumpIpccLocalInfo(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    Debug_Log(cLogCommon, cLogAllLevels,("[Pp] Dump ipcc info\n"));

    Debug_Log(cLogCommon, cLogAllLevels,("SQ:\n"));
    for (idx = 0; idx < cHpNumberOfSqId; idx++)
    {
        if (gPpIpccSqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gPpIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gPpIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gPpIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X unused|%X\n", idx, gPpIpccSqMgr[idx], gPpIpccSqMgr[idx]->queueMgr.sq.queueSize, ptrIfEnPtr,gPpIpccSqMgr[idx]->queueMgr.sq.fwWrPtr, HalIpcc_GetProducerQueueAvailableSize(gPpIpccSqMgr[idx])));
        }
    }

    Debug_Log(cLogCommon, cLogAllLevels,("CQ:\n"));
    for (idx = 0; idx < cHpNumberOfCqId; idx++)
    {
        if (gPpIpccCqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gPpIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gPpIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gPpIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X used|%X\n", idx, gPpIpccCqMgr[idx], gPpIpccCqMgr[idx]->queueMgr.cq.queueSize, gPpIpccCqMgr[idx]->queueMgr.cq.fwRdPtr, ptrIfEnPtr, HalIpcc_GetConsumerQueueAvailableSize(gPpIpccCqMgr[idx])));
        }
    }
}
#endif
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
