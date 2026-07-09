#pragma once
// ============================================================================
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================
//
//! Flash Translation Layer Manager API header
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Fio.h"
#include "Taa.h"
#include "HalXorQueue.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FtlCommon.h"
#include "NandPkg.h"
#include "Ftl.h"
#include "FtlSpor.h"
#include "Acr.h"
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define FTL_LOG_FLUSH_ENABLE            (TRUE)
#define FTL_LOG_FLUSH_DEBUG             (FALSE)
#define FTL_ISSUE_SPOR_GROUP_CNT        (FTL_LOG_GROUP_CNT)
#define FTL_SSLOG_DEBUG                 (FALSE)

//--------------LOG_FLUSH_INFO---------------------
#define FTL_LOG_POOL_COUNT              (32)
#define FTL_LOG_FIO_CMD_START           (16)
#define FTL_LAST_LOG_PLP_CMD_START      (10000)
//#define FTL_LAST_LOG_SPOR_CMD_START     (2000)
#define FTL_LOG_PP_COUNT                (2)


#if (_GENERATION_ == GENERATION_VAIL_B0)
#define FTL_LOG_DTCM_COUNT              (40)
#else
#define FTL_LOG_DTCM_COUNT              (80)
#endif
#define SSLOG_WRTIE_ERROR_MAX           (64)
// #if (_NAND_CAP_ == TSB_BICS6_CTLC_1024G_8TB)
//     #if (_GENERATION_ == GENERATION_VAIL_B0)
//         #define FTL_SS_SRU_MAX_COUNT            (37) // 8T
//         #define FTL_LOG_SRU_MAX_COUNT           (7)
//     #else
//         #define FTL_SS_SRU_MAX_COUNT            (20) // 8T
//         #define FTL_LOG_SRU_MAX_COUNT           (4)
//     #endif
// #else
//     #if (_GENERATION_ == GENERATION_VAIL_B0)
//         #define FTL_SS_SRU_MAX_COUNT            (20) // 4T
//         #define FTL_LOG_SRU_MAX_COUNT           (4)
//     #else
//         #define FTL_SS_SRU_MAX_COUNT            (10) // 4T
//         #define FTL_LOG_SRU_MAX_COUNT           (3)
//     #endif
// #endif
// #define SSLOG_SRU_MAX_CNT(type)         ((type == FTL_SPOR_PHASE_L2P)? FTL_SS_SRU_MAX_COUNT : FTL_LOG_SRU_MAX_COUNT)
#define FLUSH_TIME_MAX_CNT_BIT                     (3)
#define FLUSH_TIME_MAX_CNT                         (1 << FLUSH_TIME_MAX_CNT_BIT)

#define FTL_FIO_SSLOG_JOB(flushIdx)                ((flushIdx - FTL_LOG_FIO_CMD_START) >> FLUSH_TIME_MAX_CNT_BIT)
#define FTL_FIO_SSLOG_SUBIDX(flushIdx)             ((flushIdx - FTL_LOG_FIO_CMD_START) %  FLUSH_TIME_MAX_CNT)
#define FTL_FIO_SSLOG_GET_FLUSH_IDX(ssIdx ,subIdx) ((ssIdx << FLUSH_TIME_MAX_CNT_BIT) + subIdx + FTL_LOG_FIO_CMD_START)

#define FTL_GET_LOG_GROUP(fragId)       (fragId / (SPOR_FRAG_COUNT >> FTL_LOG_GROUP_CNT_BIT))//(fragId & (FTL_LOG_GROUP_CNT - 1))
#define FTL_UPDATE_LINK_LOG(fragId , queueType , linkData)                        (FTL_UpdateLog(fragId , queueType           , 0     , linkData   , 0      , 0    ,0))
#define FTL_UPDATE_16T_LOG(fragId ,  queueType ,  offset,  all32,  pbaCnt , frag) (FTL_UpdateLog(fragId , queueType           , offset, all32      , pbaCnt , frag ,0))
#define FTL_UPD_16T_ACRLOG(fragId ,  queueType ,  offset,  all32,  pbaCnt , frag) (FTL_UpdateLog(fragId , queueType           , offset, all32      , pbaCnt , frag ,1))
#define FTL_UPDATE_4T8T_LOG(fragId ,  queueType ,  offset,  all32,  pbaCnt)       (FTL_UpdateLog(fragId , queueType           , offset, all32      , pbaCnt , 0    ,0))
#define FTL_UPD_4T8T_ACRLOG(fragId ,  queueType ,  offset,  all32,  pbaCnt)       (FTL_UpdateLog(fragId , queueType           , offset, all32      , pbaCnt , 0    ,1))

#define FTL_UPDATE_UNC_PLP_LOG(fragId , offset , pbaCnt)                          (FTL_UpdateLog(fragId , FTL_LOG_TYPE_UPDATE , offset, FTL_UNC_PLP, pbaCnt , 0    ,0))
#define FTL_UPDATE_TRIM_LOG(fragId ,queueType, offset , trimSize) \
({ \
    FtlSporTrimInfo_t trimLogInfo; \
    trimLogInfo.tr.type = SSLOG_TRIM_NORMAL; \
    trimLogInfo.tr.size = trimSize; \
    FTL_UpdateLog(fragId , queueType , offset, trimLogInfo.all32 , 0 , 0    ,0); \
})
#define FTL_UPDATE_FMT_LOG(fragId  , formatTime) \
({ \
    FtlSporTrimInfo_t trimLogInfo; \
    trimLogInfo.fm.type              = SSLOG_TRIM_FORMAT; \
    trimLogInfo.fm.formatClearAllCnt = formatTime; \
    FTL_UpdateLog(fragId , FTL_LOG_TYPE_TRIM , 0, trimLogInfo.all32 , 0 , 0    ,0); \
})
//--------------------------------------------------


#define FTL_SSLOG_FLUSH_TIME            (FTL_SS_FLUSH_TIME + FTL_LOG_FLUSH_TIME)


#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)


//  enum definitions:
//-----------------------------------------------------------------------------
//! @brief: FTL LogFlush Queue Type
enum
{
    FTL_LOG_FLUSH_FREE_POOL = 0,
    FTL_LOG_FLUSH_ISSUE_POOL,
    FTL_LOG_FLUSH_MAX
};
enum
{
    FTL_LOG_FLUSH_PHASE_IDLE      = 0,
    FTL_LOG_FLUSH_PHASE_L2P_START ,
    FTL_LOG_FLUSH_PHASE_LOG_START ,
    FTL_LOG_FLUSH_PHASE_ISSUE     ,
    FTL_LOG_FLUSH_PHASE_MAX      ,
};
//#endif

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

typedef struct FtlLogFlushJob
{

    FtlLog_t*    pLog;

    uint32_t ssIdx       : 16;
    uint32_t l2pIdx      : 16;

    uint32_t idx         :  8;
    uint32_t issueCnt    :  3;  //ssLog Flush issue Job Cnt
    uint32_t doneCnt     :  3;  //ssLog Flush done Job Cnt
    uint32_t grpIdx      :  2;
    uint32_t acrIssueCnt : 16;

    uint32_t acrDoneCnt  : 16;
    uint32_t resv        : 16;

    uint32_t logCnt;
}FtlLogFlushJob_t;
COMPILE_ASSERT((sizeof(FtlLogFlushJob_t) == 20), "FtlLogFlushJob_t shall be 20 b size");

typedef struct FtlLogQueueMgr
{
    FtlQueueInfo_t       queueInfo[FTL_LOG_FLUSH_MAX];                     // 12B * 2 = 24
    uint32_t*            table;                                            //  4B * 1 =  4
    FtlLogFlushJob_t*    logJob;                                           //  4B * 1 =  4
    uint8_t*             pLogBuffer;                                       //  4B * 1 =  4

    //------------Used in Log Flush------------
    uint32_t             flushState : 8;    //save state when log flush    //  4B * 1 =  4
    uint32_t             issueCnt   : 8;    //save log flush cnt
    uint32_t             debug      : 8;
    //------------Used in debug------------
    uint32_t             rsvd       : 8;

    FtlSsLogFlushInfo_t* pFlushInfo;        //save current flush log info  //  4B * 1 =  4
    FtlLogFlushJob_t*    pJobHead;          //save current flush log job   //  4B * 1 =  4
    //-----------------------------------------
}FtlLogQueueMgr_t;
COMPILE_ASSERT((sizeof(FtlLogQueueMgr_t) == 48), "shall be 48 bytes size");
typedef struct FtlMasterSporMgr
{
    uint8_t sporTrigger;
    uint8_t lastLogIssueCnt;
    uint8_t lastLogDoneCnt;
    uint8_t resv;
}FtlMasterSporMgr_t;
COMPILE_ASSERT(sizeof(FtlMasterSporMgr_t) == 4, "shall be 4 bytes size!");
typedef struct FtlLogAcr
{
    uint32_t logIdx   : 18;
    uint32_t jobIdx   : 10;
    uint32_t groupId  : 4;
}FtlLogAcr_t;
COMPILE_ASSERT(sizeof(FtlLogAcr_t) == 4, "shall be 4 bytes size!");
typedef struct FtlLogAcrInfo
{
    FtlLogAcr_t logAcr[ACR_MAX_TAA_OPERATE_CNT];
    // uint32_t issueCnt : 16;
    // uint32_t doneCnt  : 16;
}FtlLogAcrInfo_t;
COMPILE_ASSERT(sizeof(FtlLogAcrInfo_t) == 24 * 4, "shall be 96 bytes size!");
typedef struct FtlLogErrorKeyInfo
{
    uint32_t pool      : 5;
    uint32_t paaIdx    :27;
}FtlLogErrorKeyInfo_t;
COMPILE_ASSERT((sizeof(FtlLogErrorKeyInfo_t) == 4), "shall be 4 bytes size");
typedef struct FtlLogErrorTable
{
    FtlQueueInfo_t       queueInfo;
    FtlLogErrorKeyInfo_t ssLogKey[SSLOG_WRTIE_ERROR_MAX];
    Paa_t                ssLogRemapPaa[SSLOG_WRTIE_ERROR_MAX];
    Paa_t                ssLogErrorPaa[SSLOG_WRTIE_ERROR_MAX];
}FtlLogErrorTable_t;
COMPILE_ASSERT((sizeof(FtlLogErrorTable_t) == 780), "shall be 396 bytes size");
typedef struct FtlLogPaaMgr
{
    Paa_t paa;
    uint32_t miniSruPool;
    uint32_t miniSru;
    uint32_t pu;
}FtlLogPaaMgr_t;
COMPILE_ASSERT((sizeof(FtlLogPaaMgr_t) == 16), "shall be 16 bytes size");

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_SSLOG];
    struct{
        uint32_t    logJob[32768];      // Size = 128K    = 32768 * 4B
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        uint32_t    raidSlcData[114688]; // Size = 430K    = 18336 FullPage * 4 PL * 6 Type
        // uint32_t    rsvd[1024];
        #else
        uint32_t    rsvd[114688];
        #endif
    };
} WarmBootBackUpSsLog_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpSsLog_t) == WARM_BOOT_STS_SIZE_SSLOG, "Check SSLOG of structure!");
#if (LUT_TRACELOG_ENABLE)
// Trace Log Info struct
typedef struct TraceLastLogSsLog
{
    uint32_t    lastLogPaa[2];
    uint32_t    lastLogJob[2];
    uint32_t    lastLogDtcmCnt[2];
    uint32_t    lastLogDramCnt[2];
    uint32_t    lastLogCnt[2];

    uint32_t    lastSsIdx[2];
    uint32_t    lastL2PIdx[2];
    uint32_t    lastTotalFlushCnt[2];
    uint32_t    lastPaaIdx[4];
    uint32_t    lastPaa[4];
} TraceLastLogSsLog_t;
COMPILE_ASSERT(sizeof(TraceLastLogSsLog_t) == 4 * 24, "Check SSLOG of structure!");

#endif
#endif
//-------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern FtlLogQueueMgr_t     gLogQueueMgr;
extern FtlLogInfo_t         gFtlLogInfo[FTL_LOG_GROUP_CNT];
extern Paa_t                gLastLogPaa[FTL_LOG_GROUP_CNT];
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
Error_t             SsLog_OneTimeInit(InitBootMode_t initMode);
void                SsLogInit_SetSporTrigger(uint8_t value);
void                SsLogQueue_LastLogFlushCheck(void);
void                SsLogQueue_ProcFlushReq(void);
void                SsLog_FragmentRebuildTable(uint32_t fragCnt , uint32_t fragIdx);
void                SsLogSys_PLP(uint8_t flushLastLog);
void                SsLogSys_Shutdown();
void                SsLog_DumpLog(uint32_t idx , FtlLog_t* pLog);
void                SsLog_MonCmdTrigger(uint32_t* param);
void                SsLog_MonCmdInsertLog(uint32_t* param);
void                SsLogMaster_TriggerSpor(uint8_t trigger);
void                SsLogInit_MasterShareSporInfo(void);
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
void                SsLog_StoreToStatic(WarmBootBackUpSsLog_t* ptr);
void                SsLog_LoadFromStatic(WarmBootBackUpSsLog_t* ptr);
void                SsLog_GlobalVarInit(InitBootMode_t initMode);
void                SsLogSys_LoadSporInfo(InitBootMode_t initMode);
//void                SsLog_DumpAllLog(uint32_t cmd ,uint32_t sruOrFragid);
#endif
void                FTL_DumpRebuild(uint32_t* param);
void                FTL_DumpLogCmd(uint32_t* param);
void                FTL_DumpSporInfo(uint32_t* param);
//void                FTL_UpdateGcLog(FtlFragPba4B_t* pba ,uint64_t addr);
void                FTL_MaskUnmatchAcrLog(uint8_t bufIdx , uint8_t taaIdx,uint32_t destSru);
void                FTL_AcrLogDone(uint8_t bufIdx , uint8_t taaIdx);
void                FTL_UpdateAcrLog(uint32_t fragId, uint32_t offset, uint32_t newPba, uint8_t msbPba , uint8_t bufIdx , uint8_t taaIdx);
void                FTL_UpdateLog(uint32_t fragId , uint8_t queueType , uint32_t offset, uint32_t all32, uint8_t pbaCnt , uint8_t frag , uint8_t acrLog);
void                SSLogNand_FlushErrorNandJob(FioReq_t* pReq);
void                SSLogNand_LastLogFlushErrorNandJob(FioReq_t* pReq);
uint8_t             SsLogError_IsFull();
// void                FTL_Update16TLog(uint32_t fragId , uint8_t queueType , uint32_t offset, uint32_t all32, uint8_t pbaCnt , uint8_t frag);
// void                FTL_Update4T8TLog(uint32_t fragId , uint8_t queueType , uint32_t offset, uint32_t all32, uint8_t pbaCnt);
// void                FTL_UpdateLinkLog(uint32_t fragId ,uint8_t queueType, uint32_t linkData);
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
static uint32_t FTL_TopLogFlushQueue(uint32_t pool)
{
    uint32_t logJobIdx;
    uint32_t offset;

    offset = pool * FTL_LOG_POOL_COUNT + gLogQueueMgr.queueInfo[pool].head;

    if(gLogQueueMgr.queueInfo[pool].cnt == 0 || gLogQueueMgr.table[offset] > FTL_LOG_POOL_COUNT)
    {
        Debug_Log(cLogFtl ,cLogDebug , ("[FTL ] cnt|%d , pool |%d ,head | %d logJobIdx | %x\n",gLogQueueMgr.queueInfo[pool].cnt,pool,gLogQueueMgr.queueInfo[pool].head,gLogQueueMgr.table[offset]));
        ASSERT(FALSE);
    }
    return gLogQueueMgr.table[offset];
}
static uint32_t SsLogQueue_PopLogFlushQueue(uint32_t pool)
{
    uint32_t logJobIdx;
    uint32_t offset;

    offset = pool * FTL_LOG_POOL_COUNT + gLogQueueMgr.queueInfo[pool].head;

    if(gLogQueueMgr.queueInfo[pool].cnt == 0 || gLogQueueMgr.table[offset] > FTL_LOG_POOL_COUNT)
    {
        Debug_Log(cLogFtl ,cLogDebug , ("[FTL ] cnt|%d , pool |%d ,head | %d logJobIdx | %x\n",gLogQueueMgr.queueInfo[pool].cnt,pool,gLogQueueMgr.queueInfo[pool].head,gLogQueueMgr.table[offset]));
        ASSERT(FALSE);
    }
    logJobIdx  = gLogQueueMgr.table[offset]; //get fragment Id from Ftl table queue
    gLogQueueMgr.table[offset] = FTL_UNMAP;
    gLogQueueMgr.queueInfo[pool].cnt--;
    if(++gLogQueueMgr.queueInfo[pool].head >= FTL_LOG_POOL_COUNT)  gLogQueueMgr.queueInfo[pool].head = 0;

    return logJobIdx;
}
static void SsLogQueue_PushLogFlushQueue(uint32_t pool, uint32_t logJobIdx)
{
    uint32_t offset;

    if(gLogQueueMgr.queueInfo[pool].cnt >= FTL_LOG_POOL_COUNT)
    {
        Debug_Log(cLogFtl ,cLogDebug , ("[FTL] %d\n",gLogQueueMgr.queueInfo[pool].cnt));
        ASSERT(FALSE);
    }
    offset = pool * FTL_LOG_POOL_COUNT + gLogQueueMgr.queueInfo[pool].tail;
    gLogQueueMgr.table[offset] = logJobIdx;
    gLogQueueMgr.queueInfo[pool].cnt++;

    //D_PRINTF("[LOG][JOB] pool %d offset %d logJobIdx %d table %d\n",pool,offset ,logJobIdx , gLogQueueMgr.table[offset]);
    if(++gLogQueueMgr.queueInfo[pool].tail >= FTL_LOG_POOL_COUNT)  gLogQueueMgr.queueInfo[pool].tail = 0;
}
#endif