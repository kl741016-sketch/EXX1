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
//! @file MediaIpc.c
//! @brief Source file for All Media Core IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Cache.h"

#include "Media.h"
#include "MediaIpc.h"
#include "DeviceProperty.h"
#include "MemoryMapShared.h"
#include "FirmwareVersion.h"
#include "Telemetry.h"
#if (DEBUGDUMP_ENABLE == ENABLE)
#include "DebugDumpRecord.h"
#endif

#if ((MEDIA_READRETRY==TRUE))
#include "ReadRetry.h"
#endif
#include "MediaTest.h"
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
const IpccQueueId_t jobSqMapping[] =
{
#if (_CORE_ == 0)
    cIpccQ_B02Da1_ReqCmd,               /// cBeEg_SqReqCmd
    cIpccQ_B02Da0_ReqCmd,
    cIpccQ_B02Lut_ReqCmd,              /// cBeLut_SqReqCmd
    cIpccQ_B02Lut_NpdCmd,              /// cBeLut_SqNpdCmd
    cIpccQ_B02Ex_SyncCmd,              /// cBeEx_SqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_B02Ad_AdCmd,                /// cB0Ad_SqAdminStatus
    #endif
    cIpccQ_B02B1_SyncCmd,              /// cBwBx_SqSyncCmd
    cIpccQ_B02B2_SyncCmd,              /// cBwBy_SqSyncCmd
    // Tracelog
    cIpccQ_B02Ex_TraceLogCmd,          /// cBeEx_SqTraceLogCmd
    cIpccQ_B02Ex_TraceLogNandAccess,   /// cBeEx_SqTraceLogNandAccess
    cIpccQ_B02Hp_PlpMrk,               /// cBeHp_SqPlpMrk
#elif (_CORE_ == 1)
    cIpccQ_B12Da1_ReqCmd,               /// cBeEg_SqReqCmd
    cIpccQ_B12Da0_ReqCmd,
    cIpccQ_B12Lut_ReqCmd,              /// cBeLut_SqReqCmd
    cIpccQ_B12Lut_NpdCmd,              /// cBeLut_SqNpdCmd
    cIpccQ_B12Ex_SyncCmd,              /// cBeEx_SqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_B12Ad_AdCmd,                /// cB1Ad_SqAdminStatus
    #endif
    cIpccQ_B12B0_SyncCmd,              /// cBwBx_SqSyncCmd
    cIpccQ_B12B2_SyncCmd,              /// cBwBy_SqSyncCmd
    // Tracelog
    cIpccQ_B12Ex_TraceLogCmd,          /// cBeEx_SqTraceLogCmd
    cIpccQ_B12Ex_TraceLogNandAccess,   /// cBeEx_SqTraceLogNandAccess
    cIpccQ_B12Hp_PlpMrk,               /// cBeHp_SqPlpMrk
#elif (_CORE_ == 3)
    cIpccQ_B22Da1_ReqCmd,               /// cBeEg_SqReqCmd
    cIpccQ_B22Da0_ReqCmd,
    cIpccQ_B22Lut_ReqCmd,              /// cBeLut_SqReqCmd
    cIpccQ_B22Lut_NpdCmd,              /// cBeLut_SqNpdCmd
    cIpccQ_B22Ex_SyncCmd,              /// cBeEx_SqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_B22Ad_AdCmd,                /// cBeAd_SqReqCmd
    #endif
    cIpccQ_B22B0_SyncCmd,              /// cBwBx_SqSyncCmd
    cIpccQ_B22B1_SyncCmd,              /// cBwBy_SqSyncCmd
    // Tracelog
    cIpccQ_B22Ex_TraceLogCmd,          /// cBeEx_SqTraceLogCmd
    cIpccQ_B22Ex_TraceLogNandAccess,   /// cBeEx_SqTraceLogNandAccess
    cIpccQ_B22Hp_PlpMrk,               /// cBeHp_SqPlpMrk
#endif
};

const IpccQueueId_t jobCqMapping[] =
{
#if (_CORE_ == 0)
    cIpccQ_Da12B0_ReqCmd,               /// cEgBe_CqReqCmd
    cIpccQ_Da02B0_ReqCmd,
    cIpccQ_Lut2B0_IoCmd,               /// cLutBe_CqReqCmd
    cIpccQ_Lut2B0_NpdCmd,              /// cLutBe_CqNpdCmd
    cIpccQ_Hp2B0_MonCmd,               /// cHpBe_CqMonCmd
    cIpccQ_Ex2B0_SyncCmd,              /// cExBe_CqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_Ad2B0_AdCmd,                /// cB02Ad_CqAdminStatus
    #endif
    cIpccQ_B12B0_SyncCmd,              /// cBwBx_CqSyncCmd
    cIpccQ_B22B0_SyncCmd,              /// cBwBy_CqSyncCmd
    // Tracelog
    cIpccQ_Ex2B0_TraceLogNandAccess,   /// cExBe_CqTraceLogNandAccess
#elif (_CORE_ == 1)
    cIpccQ_Da12B1_ReqCmd,               /// cEgBe_CqReqCmd
    cIpccQ_Da02B1_ReqCmd,
    cIpccQ_Lut2B1_IoCmd,               /// cLutBe_CqReqCmd
    cIpccQ_Lut2B1_NpdCmd,              /// cLutBe_CqNpdCmd
    cIpccQ_Hp2B1_MonCmd,               /// cHpBe_CqMonCmd
    cIpccQ_Ex2B1_SyncCmd,              /// cExBe_CqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_Ad2B1_AdCmd,                /// cAdBe_CqAdCmd
    #endif
    cIpccQ_B02B1_SyncCmd,              /// cBwBx_CqSyncCmd
    cIpccQ_B22B1_SyncCmd,              /// cBwBy_CqSyncCmd
    // Tracelog
    cIpccQ_Ex2B1_TraceLogNandAccess,   /// cExBe_CqTraceLogNandAccess
#elif (_CORE_ == 3)
    cIpccQ_Da12B2_ReqCmd,               /// cEgBe_CqReqCmd
    cIpccQ_Da02B2_ReqCmd,
    cIpccQ_Lut2B2_IoCmd,               /// cLutBe_CqReqCmd
    cIpccQ_Lut2B2_NpdCmd,              /// cLutBe_CqNpdCmd
    cIpccQ_Hp2B2_MonCmd,               /// cHpBe_CqMonCmd
    cIpccQ_Ex2B2_SyncCmd,              /// cExBe_CqSyncCmd
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    cIpccQ_Ad2B2_AdCmd,                /// cAdBe_CqAdCmd
    #endif
    cIpccQ_B02B2_SyncCmd,              /// cBwBx_CqSyncCmd
    cIpccQ_B12B2_SyncCmd,              /// cBwBy_CqSyncCmd
    // Tracelog
    cIpccQ_Ex2B2_TraceLogNandAccess,   /// cExBe_CqTraceLogNandAccess
#endif
};

const IpccQueueInfo_t jobQueueConfig[] =
{
#if (_CORE_ == 0)
    //// SQ
    {.qId = cIpccQ_B02Da1_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)             , .qSize =  512},
    {.qId = cIpccQ_B02Da0_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)             , .qSize =  512},
    {.qId = cIpccQ_B02Lut_ReqCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B02Lut_NpdCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B02Buffer_ReqCmd  , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 1024},
    {.qId = cIpccQ_B02Ex_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize =  128},
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    {.qId = cIpccQ_B02Ad_AdCmd       , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize =  128},
    #endif
    {.qId = cIpccQ_B02B1_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B02B2_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Tracelog
    {.qId = cIpccQ_B02Ex_TraceLogCmd        , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)    , .qSize =  32},
    {.qId = cIpccQ_B02Ex_TraceLogNandAccess , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)       , .qSize =  128},

    // Plp Marker
    {.qId = cIpccQ_B02Hp_PlpMrk      , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize =  32},
    //// CQ
    {.qId = cIpccQ_Da02B0_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)             , .qSize = 256},
    {.qId = cIpccQ_Da12B0_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)             , .qSize = 256},
    {.qId = cIpccQ_Lut2B0_IoCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 256},
    {.qId = cIpccQ_Lut2B0_NpdCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 256},
    {.qId = cIpccQ_Buffer2B0_IoCmd   , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 1024},
    {.qId = cIpccQ_Hp2B0_MonCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                , .qSize =  128 , .qIrqEnable = 1},
    {.qId = cIpccQ_Ex2B0_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize =  128},
    #if (_CACHE_ != CACHE_RAMDRIVE && _CORE_ == ADMIN_TO_BE_CPU)
    {.qId = cIpccQ_Ad2B0_AdCmd       , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    #endif
    {.qId = cIpccQ_B12B0_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B22B0_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Misc
    {.qId = cIpccQ_Hp2B0_Misc     , .qType = cIpccConsumerQueue     , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)                , .qSize =  128},
    // Tracelog
    {.qId = cIpccQ_Ex2B0_TraceLogNandAccess    , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)           , .qSize =  128},
#elif (_CORE_ == 1)
    //// SQ
    {.qId = cIpccQ_B12Da1_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  512},
    {.qId = cIpccQ_B12Da0_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  512},
    {.qId = cIpccQ_B12Lut_ReqCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B12Lut_NpdCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B12Buffer_ReqCmd  , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 1024},
    {.qId = cIpccQ_B12Ex_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize =  128},
    #if (_CACHE_ != CACHE_RAMDRIVE)
    {.qId = cIpccQ_B12Ad_AdCmd       , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize =  128},
    #endif
    {.qId = cIpccQ_B12B0_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B12B2_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Tracelog
    {.qId = cIpccQ_B12Ex_TraceLogCmd        , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)    , .qSize =  32},
    {.qId = cIpccQ_B12Ex_TraceLogNandAccess , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)       , .qSize =  128},
    // Plp Marker
    {.qId = cIpccQ_B12Hp_PlpMrk      , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize =  32},

    //// CQ
    {.qId = cIpccQ_Da02B1_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 256},
    {.qId = cIpccQ_Da12B1_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 256},
    {.qId = cIpccQ_Lut2B1_IoCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 256},
    {.qId = cIpccQ_Lut2B1_NpdCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 256},
    {.qId = cIpccQ_Buffer2B1_IoCmd   , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 1024},
    {.qId = cIpccQ_Hp2B1_MonCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                 , .qSize = 128 , .qIrqEnable = 1},
    {.qId = cIpccQ_Ex2B1_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)                , .qSize = 128},
    #if (_CACHE_ != CACHE_RAMDRIVE)
    {.qId = cIpccQ_Ad2B1_AdCmd       , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    #endif
    {.qId = cIpccQ_B02B1_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B22B1_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Misc
    {.qId = cIpccQ_Hp2B1_Misc     , .qType = cIpccConsumerQueue     , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)                , .qSize =  128},

    // Tracelog
    {.qId = cIpccQ_Ex2B1_TraceLogNandAccess    , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)           , .qSize =  128},
#elif (_CORE_ == 3)
    //// SQ
    {.qId = cIpccQ_B22Da1_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  512},
    {.qId = cIpccQ_B22Da0_ReqCmd      , .qType = cIpccProducerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  512},
    {.qId = cIpccQ_B22Lut_ReqCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B22Lut_NpdCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize =  256},
    {.qId = cIpccQ_B22Buffer_ReqCmd  , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)              , .qSize = 1024},
    {.qId = cIpccQ_B22Ex_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)               , .qSize =  128},
    #if (_CACHE_ != CACHE_RAMDRIVE)
    {.qId = cIpccQ_B22Ad_AdCmd       , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t)   , .qSize =  128},
    #endif
    {.qId = cIpccQ_B22B0_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B22B1_SyncCmd     , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Tracelog
    {.qId = cIpccQ_B22Ex_TraceLogCmd        , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t)    , .qSize =  32},
    {.qId = cIpccQ_B22Ex_TraceLogNandAccess , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t)       , .qSize =  128},
    // Plp Marker
    {.qId = cIpccQ_B22Hp_PlpMrk      , .qType = cIpccProducerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t)         , .qSize =  32},

    //// CQ
    {.qId = cIpccQ_Da02B2_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 256},
    {.qId = cIpccQ_Da12B2_ReqCmd      , .qType = cIpccConsumerQueue , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)              , .qSize = 256},
    {.qId = cIpccQ_Lut2B2_IoCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 256},
    {.qId = cIpccQ_Lut2B2_NpdCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 256},
    {.qId = cIpccQ_Buffer2B2_IoCmd   , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)               , .qSize = 1024},
    {.qId = cIpccQ_Hp2B2_MonCmd      , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t)                 , .qSize = 128 , .qIrqEnable = 1},
    {.qId = cIpccQ_Ex2B2_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgSync_t)                , .qSize = 128},
    #if (_CACHE_ != CACHE_RAMDRIVE)
    {.qId = cIpccQ_Ad2B2_AdCmd       , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    #endif
    {.qId = cIpccQ_B02B2_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    {.qId = cIpccQ_B12B2_SyncCmd     , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t)      , .qSize =  128},
    // Misc
    {.qId = cIpccQ_Hp2B2_Misc     , .qType = cIpccConsumerQueue     , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t)                , .qSize =  128},

    // Tracelog
    {.qId = cIpccQ_Ex2B2_TraceLogNandAccess    , .qType = cIpccConsumerQueue  , .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t)           , .qSize =  128},
#endif
};
COMPILE_ASSERT(sizeof(jobQueueConfig) == (sizeof(IpccQueueInfo_t) * (cBeIpcNumberOfSq + cBeIpcNumberOfCq)), "jobQueueConfig size ERROR");

HalFwQueueMgr64B_t* gBeIpccSqMgr[cBeIpcNumberOfSq];
HalFwQueueMgr64B_t* gBeIpccCqMgr[cBeIpcNumberOfCq];
IpccQueueMgr_t      gLocalQueueMgr;

typedef struct ManuInfoPage0_t{
    U32 signature[4];
    U32 CRC0;
    U32 CRC1;
    U32 CRC2;
    U32 rsvd0;
    U32 ModelVer;
    U32 rsvd1[3];
    U32 MST[2];
    U32 HRT[2];
    U32 DevicePropertyVer;  //0x40
    U32 NandCapacity;

}ManuInfoPage0_t;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Media side allocate the IPC queue buffer and configure the IPC queues' information,
    including HW and FW information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MediaIpc_InitQueue(void)
{
    uint32_t qIdx;
    uint32_t totalQNum = cBeIpcNumberOfSq + cBeIpcNumberOfCq;

    gLocalQueueMgr.sqNum = cBeIpcNumberOfSq;
    gLocalQueueMgr.cqNum = cBeIpcNumberOfCq;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gBeIpccSqMgr;
    gLocalQueueMgr.cqMgr = gBeIpccCqMgr;

    //Debug_Log(cLogCommon, cLogAllLevels,("IPC init config=%X\n", &jobQueueConfig[0]));

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogCommon, cLogAllLevels,("IPC init idx=%u hwQid=%X\n", qIdx, jobQueueConfig[qIdx].qId));
        SetupIpccQueue(&jobQueueConfig[qIdx], &gLocalQueueMgr);
    }

    Ipc_SetQueueInitDoneBmp();

    Debug_Log(cLogMediaNandCh, cLogInfo, ("MediaIpc_InitQueue done\n"));
}

#if (_CACHE_ != CACHE_RAMDRIVE)
//-----------------------------------------------------------------------------
/**
    Host -send request to get device capacity

    @param[in] pCtx                 Context pointer

    @return error code
**/
//-----------------------------------------------------------------------------
void ShareDeviceCapacity(IpcAdminCmdEntry_t* pAdminCmd)
{
    // extern uint32_t Cache_GetDiskSize(DeviceDataFormatId_t id);
    uint64_t capacityInBytes;
    IpcAdminStatusEntry_t adminStsEntry;
    void* pEntry;

    #if (_MEDIA_ == MEDIA_NAND)
        uint64_t capSize;

    #if ((_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G) && (ENABLE_GC == TRUE) && (SMALL_SIZE_TEST == DISABLE))
        switch(gNfInfo.numDie)
        {
            case DIE_NUM_4T:
            {
                capSize = E2EDISK_CAP_DAT3_4TB;
                break;
            }
            case DIE_NUM_8T:
            {
                capSize = E2EDISK_CAP_DAT3_8TB;
                break;
            }
            case DIE_NUM_16T:
            {
                capSize = E2EDISK_CAP_DAT3_16TB;
                break;
            }
            default:
            {
                D_PRINTF("[SDC] numDie|%d\n", gNfInfo.numDie);
                ASSERT(0);
            }
        }
    #else
        capSize = E2EDISK_CAP;
    #endif

        uint32_t auSize = DeviceDataFormat_GetLbaDataSize(DEFAULT_DEVICEDATA_FORMAT);
        capacityInBytes = (capSize / DeviceDataFormat_GetLargestSupportedLmuTotalSize() * auSize * _deviceDataFormatList[DEFAULT_DEVICEDATA_FORMAT].auRatio);
    #else
        capacityInBytes = Cache_GetDiskSize(DEFAULT_DEVICEDATA_FORMAT);
    #endif

    // Send the ssd table information to DP0. The start SSD block index is 0. the SSD block number is half
    adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    adminStsEntry.clusterId = HalCpu_GetClusterId();
    adminStsEntry.coreId = HalCpu_GetCoreId();
    adminStsEntry.param0 = (uint32_t)capacityInBytes;
    adminStsEntry.param1 = capacityInBytes >> 32;

    pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    ASSERT(pEntry != NULL);

    Mrvl_MemCopyU32(pEntry, (uint32_t*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t) / 4);

    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    D_PRINTF("[MEDA] Share Device Cap|%X%X Bytes\n", U64_TO_U32_H(capacityInBytes) , U64_TO_U32_L(capacityInBytes));
}

//-----------------------------------------------------------------------------
/**
    Media receive Admin request to share Nand Information

    @param[in] pCtx                 Context pointer

    @return error code
**/
//-----------------------------------------------------------------------------
typedef struct NFID_t{
    U8 ch;
    U8 ce;
    U8 rsvd[2];
    U8 id[6];
    U8 rsvd1[2];
    U8 UID;
    U8 rsvd2[3];
}NFID_t;
extern NfInfo_t   gNfInfo;

void ShareNandInfo(IpcAdminCmdEntry_t* pAdminCmd)
{
    uint64_t axiAddr = HalCpu_GetAxiAddr((uint64_t)&gFcl.nandPkgTopoInfo);
    uint8_t ch, ce;
    IpcAdminStatusEntry_t adminStsEntry;
    void* pEntry = NULL;
    NFID_t* pflashId;

    adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    *(uint64_t*)&(adminStsEntry.param0) = axiAddr;

    pflashId = (NFID_t*)pAdminCmd->internal.buffer;
    for(ch = 0; ch < gNfInfo.numCh; ch++)
    {
        for(ce = 0; ce < gNfInfo.numCe; ce++)
        {
            pflashId->ch = ch;
            pflashId->ce = ce;
            MEM_COPY((void*)&pflashId->id[0], (void*)&gFcl.nandPkgTopoInfo.nandId[0], 6);
            pflashId++;
        }
    }
    // Debug_DumpMemU8((uint32_t)pAdminCmd->internal.buffer, 128);
    pEntry = (IpcAdminStatusEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    ASSERT(pEntry != NULL);

    Mrvl_MemCopyU32(pEntry, (uint32_t*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t) / 4);

    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    Debug_Log(cLogMedia, cLogInfo, ("MEDA Send Nand Information to Admin\n"));
    Debug_Log(cLogMedia, cLogDebug, ("NId[0]|%d VIdx|%d NTyp|%d NMod|%d NSpd|%d TChC|%d ChB|%d ChM|%d TCEC|%d CEB|%d CEM|%d TLNC|%d LNB|%d LNM|%d\n",
        gFcl.nandPkgTopoInfo.nandId[0]   , gFcl.nandPkgTopoInfo.PkgVendorIdx , gFcl.nandPkgTopoInfo.nandIfType , gFcl.nandPkgTopoInfo.nandIfMode,
        gFcl.nandPkgTopoInfo.nandIfSpeed , gFcl.nandPkgTopoInfo.totalChCnt   , gFcl.nandPkgTopoInfo.chCntBits  , gFcl.nandPkgTopoInfo.chCntMask,
        gFcl.nandPkgTopoInfo.totalCeCnt  , gFcl.nandPkgTopoInfo.ceCntBits    , gFcl.nandPkgTopoInfo.ceCntMask  , gFcl.nandPkgTopoInfo.totalLunCnt,
        gFcl.nandPkgTopoInfo.lunCntBits  , gFcl.nandPkgTopoInfo.lunCntMask));
}


void ShareManuInfo(IpcAdminCmdEntry_t* pAdminCmd)
{
    IpcAdminStatusEntry_t adminStsEntry = {0};
    void* pEntry = NULL;
    uint32_t error    = 0;
    uint32_t offset   = pAdminCmd->internal.offset;
    uint32_t size     = pAdminCmd->internal.size;
    uint16_t pageSize = 12 * KBYTE;

    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;  // Device property

    if ((offset > (pageSize * 448)) || ((offset + size) > (pageSize * 448)))
    {
        error = TRUE;
    }


    while(size)
    {
        if (offset == 0)  // Page 0
        {
            ManuInfoPage0_t* pPage0 = pAdminCmd->internal.buffer;
            pPage0->signature[0] = 0x80193B00;
            pPage0->signature[1] = 0x60085020;
            pPage0->signature[2] = 0xCB2A073E;
            pPage0->signature[3] = 0x11435505;
            //pPage0->ModelVer     = 196608;  //  ??
            MEM_COPY(&pPage0->ModelVer, EX_PRODUCT_CODE, strlen(EX_PRODUCT_CODE));

            //pPage0->MST =
            //pPage0->HRT =
            pPage0->DevicePropertyVer = pDeviceproperty->signature.devicePropertyVersion;
            //pPage0->NandCapacity =

            //pPage0->CRC2 =    // Page 100-115
            //pPage0->CRC1 =    // Page 1
            pPage0->CRC0 = CalcCrc32((PVOID)(pPage0 + 0x20), (0x3000 - 0x20));  //Page 0 (0020h-2FFFh)
            Debug_Log(cLogMedia, cLogInfo, ("ManuInfo Page0\n"));
        }

        if ((offset / pageSize) == 1)  // Page 1
        {
            Debug_Log(cLogMedia, cLogInfo, ("ManuInfo Page1\n"));
        }


        size   -= pageSize;
        offset += pageSize;
    }

    adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    adminStsEntry.param0    = error;
    adminStsEntry.param1    = (uint32_t)pAdminCmd->internal.vuentry;
    adminStsEntry.param2    = pAdminCmd->internal.size;

    pEntry = (IpcAdminStatusEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    ASSERT(pEntry != NULL);
    Mrvl_MemCopyU32(pEntry, (uint32_t*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t) / 4);
    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
}

#endif


#if (CO_SUPPORT_SRS_KIOXIA_VUC)
DRAM_CODE void NandAccess(IpcAdminCmdEntry_t* pAdminCmd)
{
    void* pEntry = NULL;
    uint8_t *pHostBuffer = NULL;
    IpcAdminStatusEntry_t  msgNandVUC2Admin = {0};
    uint8_t msgTest;

    if(pAdminCmd->internal.nandCmd.cmd > cNandBlkMgrInfo)
    {
        FclTestCmd_t srsVucCmd = {0};
        FclTestCmd_t *pCmd ;
        pCmd = &srsVucCmd;

        GET_OP_FROM_SRS_CMD(srsVucCmd,pAdminCmd);
        srsVucCmd.field.planes  = pAdminCmd->internal.nandCmd.planes;
        srsVucCmd.field.channel = pAdminCmd->internal.nandCmd.channel;
        srsVucCmd.field.ce      = pAdminCmd->internal.nandCmd.ce;
        srsVucCmd.field.lun     = pAdminCmd->internal.nandCmd.lun;
        srsVucCmd.field.subPage = pAdminCmd->internal.nandCmd.subPage;
        // srsVucCmd->field.cmd = pAdminCmd->internal.nandCmd.chainType;
        srsVucCmd.field.attribute.bits.xlcMode = pAdminCmd->internal.nandCmd.opMode;
        srsVucCmd.field.wl      = pAdminCmd->internal.nandCmd.wl;
        srsVucCmd.field.plane   = pAdminCmd->internal.nandCmd.plane;
        srsVucCmd.field.block   = pAdminCmd->internal.nandCmd.block;
        srsVucCmd.field.startOffset = pAdminCmd->internal.nandCmd.startOffset;
        srsVucCmd.field.hostBuffer = (uint32_t) pAdminCmd->internal.nandCmd.bufferAddress;
        srsVucCmd.field.attribute.bits.srsEnable = SRSCmdEnable;
        if(pAdminCmd->internal.nandCmd.cmd == cNandRetryRead)
        {
            srsVucCmd.field.cmdshiftRd = pAdminCmd->internal.nandCmd.shiftReadVal;
        }

        if(pAdminCmd->internal.nandCmd.ecc == EccON)
        {
            srsVucCmd.field.attribute.bits.nandCmdMode = cNandCmdNormal;
            // D_PRINTF("srsVucCmd.field.attribute.bits.nandCmdMode = %d \n",cNandCmdNormal);
        }
        else
        {
            // D_PRINTF("srsVucCmd.field.attribute.bits.nandCmdMode = %d \n",cNandCmdLong);
            srsVucCmd.field.attribute.bits.nandCmdMode = cNandCmdLong;
        }

        if(pAdminCmd->internal.nandCmd.cmd == cNandSBRead)
        {
            srsVucCmd.field.attribute.bits.fsbDlaEnable = (pAdminCmd->internal.nandCmd.DLA == 0x1) ? 1 : 0;
            srsVucCmd.field.attribute.bits.llrNum       = pAdminCmd->internal.nandCmd.LlrTable;
            srsVucCmd.field.attribute.bits.Sb_Dump      = pAdminCmd->internal.nandCmd.SB_DUMP;
        }

        Debug_Log(cLogMedia, cLogInfo,(" NandAccess op|%xh,ch|%d,ce|%d,lun|%d,pl|%d,bl|%d,wl|%d,page|%d.FSB|%d.LLR|%d offset|%d SbD|%d\n",
                                    srsVucCmd.field.cmd,srsVucCmd.field.channel,srsVucCmd.field.ce,srsVucCmd.field.lun,
                                    srsVucCmd.field.plane,srsVucCmd.field.block,srsVucCmd.field.wl,
                                    srsVucCmd.field.subPage, srsVucCmd.field.attribute.bits.fsbDlaEnable, srsVucCmd.field.attribute.bits.llrNum,
                                    srsVucCmd.field.startOffset,srsVucCmd.field.attribute.bits.Sb_Dump
                                    ));
        MediaTest_ProcessFclTestCmd(pCmd);

        if ((pAdminCmd->internal.nandCmd.cmd == cNandRead) || (pAdminCmd->internal.nandCmd.cmd == cNandRetryRead) || (pAdminCmd->internal.nandCmd.cmd == cNandSBRead) || pAdminCmd->internal.nandCmd.cmd == cNandCMDResponse)
        {
            msgNandVUC2Admin.nandTest = TRUE;
            msgNandVUC2Admin.param1 = 0xAB;

            ///< Send Msg to Admin core
            pEntry = (IpcAdminStatusEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
            ASSERT(pEntry != NULL);
            Mrvl_MemCopyU32(pEntry, (uint32_t*)&msgNandVUC2Admin, sizeof(IpcAdminStatusEntry_t) / 4);
            HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
        }
    }

    return;
}
#endif
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
