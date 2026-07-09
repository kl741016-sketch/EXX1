/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
//=============================================================================
//
//! Flash Translation Layer
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrq.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"
#include "Ftl.h"

#include "Taa.h"
#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "FirmwareConfig.h"
//#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
//#include "Multichunk.h"
#include "Fio.h"
//#include "Cache.h"
#include "LutMain.h"
#include "LutProcessorIpc.h"
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    #include "Raid.h"
#endif
#if (LUT_TRACELOG_ENABLE == TRUE)
#include "TraceLogRecord.h"
#endif
//#define _CPU_FUNC_ CPU_FUNC_LUT_MAIN


//#include "LutMsg.h"
#include "SsLog.h"
#include "FtlSpor.h"


//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

static void         SsLog_GlobalVarAlloc(void);

void                SsLogInit_MasterShareSporInfo(void);
void                SsLogInit_SsLogFlushInfo(FtlSsLogFlushInfo_t* pInfo , uint32_t type , uint32_t groupIdx);

void                SsLogMaster_TriggerSpor(uint8_t trigger);


void                SsLogDbg_ProcDmaL2PCopy(uint32_t idx,uint32_t cnt);
void                SsLogDbg_DumpLastSsLog(uint32_t groupIdx);
void                SsLog_RebuildPaaAddr();
void                FTL_LogMask(FtlLog_t* pLog , uint8_t type , uint32_t destSru);
void                SsLogError_Init(FtlLogErrorTable_t* pSsLogTable);
void                SsLogError_Sys(FtlLogErrorTable_t* pSsLogTable ,uint8_t read);
uint32_t            SsLogError_TopErrorQueue(FtlLogErrorTable_t* pSsLogTable);
void                SsLogError_ReleaseErrorQueue(FtlLogErrorTable_t* pSsLogTable ,uint32_t miniSru);
void                SsLogError_PopErrorQueue(FtlLogErrorTable_t* pSsLogTable);
void                SsLogError_PushErrorQueue(FtlLogErrorTable_t* pSsLogTable,uint32_t ssLogIdx ,uint16_t pool, Paa_t errorPaa ,Paa_t remapPaa);
void                SsLogError_DumpErrorQueue(FtlLogErrorTable_t* pSsLogTable);
uint8_t             SsLogError_IsErrorRemapPaa(FtlLogErrorTable_t* pSsLogTable , Paa_t paa);
uint8_t             SsLogError_IsErrorPaa(FtlLogErrorTable_t* pSsLogTable ,uint32_t ssLogIdx ,uint16_t pool, Paa_t paa , Paa_t* pRemapPaa);
uint8_t             SsLogError_IsErrorPrevPaa(FtlLogErrorTable_t* pSsLogTable ,uint32_t ssLogIdx ,uint16_t pool, Paa_t paa , Paa_t* pRemapPaa);

void                SsLogSys_WriteSysInfoPaa(uint32_t idx ,HeaderInfo_t* sPaa , Paa_t* paa);
Paa_t               SsLog_GetPlpFreePage();
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------


FtlLogAcrInfo_t*    gFtlLogAcrInfo;
FtlLogInfo_t        gFtlLogInfo[FTL_LOG_GROUP_CNT];
FtlLogQueueMgr_t    gLogQueueMgr;
Paa_t               gLastLogPaa[FTL_LOG_GROUP_CNT];
FtlSporInfo_t*      gSporInfo;
uint8_t             gLogDtcmCnt = FTL_LOG_DTCM_COUNT;
FtlLogErrorTable_t  gLogErrorTable;
uint8_t             gStopUpdateLog;
//FtlMasterSporMgr_t  gMastSporMgr;

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//---------------------------------------------------------
// Function type 1.SsLog Init
//---------------------------------------------------------
DRAM_CODE Error_t SsLog_OneTimeInit(InitBootMode_t initMode)
{
    SsLog_GlobalVarAlloc();
    SsLog_GlobalVarInit(initMode);
    SsLogSys_LoadSporInfo(initMode);
    return cEcNoError;
}

DRAM_CODE static void SsLog_GlobalVarAlloc(void)
{
    //-----------------------------------------------  DTCM  -----------------------------------------------
    gLogQueueMgr.table          = (uint32_t*)           MEM_AllocDtcm(                      sizeof(uint32_t)         * FTL_LOG_POOL_COUNT * FTL_LOG_FLUSH_MAX         , 8);
    gLogQueueMgr.logJob         = (FtlLogFlushJob_t*)   MEM_AllocDtcm(                      sizeof(FtlLogFlushJob_t) * FTL_LOG_POOL_COUNT                             , 8);
    //-----------------------------------------------  DRAM  -----------------------------------------------
    gSporInfo                   =                       DDR_AllocBuffer("gSporInfo"        , sizeof(FtlSporInfo_t)                                                    , 8);
    gLogQueueMgr.pLogBuffer     = (uint8_t*)            DDR_AllocBuffer("logBuffer"        , FTL_LOG_SIZE            * FTL_LOG_POOL_COUNT                             , 8);
    //------------------------------------------------------------------------------------------------------
    gFtlLogAcrInfo              = (FtlLogAcrInfo_t*)    MEM_AllocDtcm(                      sizeof(FtlLogAcrInfo_t)  * ACR_MAX_TAA_UPD_BUF_CNT                           , 8);

    for(uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ;idx++)
    {
        MEM_CLR(&gFtlLogInfo[idx]                    , sizeof(FtlLogInfo_t));
        gFtlLogInfo[idx].dtcmLog = (FtlLog_t*)          MEM_AllocDtcm(                      sizeof(FtlLog_t)         * FTL_LOG_DTCM_COUNT                             , 8);
    }
    gFtlLogInfo[0].ssLogInfo[FTL_SPOR_PHASE_L2P].pbaAddr = (Paa_t *)DDR_AllocBuffer("L2PSporAddr0" , sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * FTL_SS_FLUSH_TIME  , 8);
    gFtlLogInfo[0].ssLogInfo[FTL_SPOR_PHASE_LOG].pbaAddr = (Paa_t *)DDR_AllocBuffer("LogSporAddr0" , sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * FTL_LOG_FLUSH_TIME , 8);
    gFtlLogInfo[1].ssLogInfo[FTL_SPOR_PHASE_L2P].pbaAddr = (Paa_t *)DDR_AllocBuffer("L2PSporAddr1" , sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * FTL_SS_FLUSH_TIME  , 8);
    gFtlLogInfo[1].ssLogInfo[FTL_SPOR_PHASE_LOG].pbaAddr = (Paa_t *)DDR_AllocBuffer("LogSporAddr1" , sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * FTL_LOG_FLUSH_TIME , 8);
    smLutDramSporInfo = 0;
}

DRAM_CODE void SsLog_GlobalVarInit(InitBootMode_t initMode)
{
    //------------------------------------------------------------------
    FtlLogInfo_t* pLogInfo;
    MEM_CLR(gSporInfo                    , sizeof(FtlSporInfo_t));

    MEM_CLR(gLogQueueMgr.pLogBuffer      , ALIGN_CEIL(FTL_LOG_SIZE             * FTL_LOG_POOL_COUNT                     , 8));
    MEM_CLR(gLogQueueMgr.table           , ALIGN_CEIL(sizeof(uint32_t)         * FTL_LOG_POOL_COUNT * FTL_LOG_FLUSH_MAX , 8));
    MEM_SET(gLogQueueMgr.table           , BYTE_MASK ,sizeof(uint32_t)         * FTL_LOG_POOL_COUNT * FTL_LOG_FLUSH_MAX);
    MEM_CLR(&gLogQueueMgr.queueInfo[0]   ,            sizeof(FtlQueueInfo_t)   * FTL_LOG_FLUSH_MAX);
    MEM_CLR(gLogQueueMgr.logJob          ,            sizeof(FtlLogFlushJob_t) * FTL_LOG_POOL_COUNT);

    for(uint8_t idx = 0 ; idx < FTL_LOG_POOL_COUNT ;idx++)
    {
        gLogQueueMgr.logJob[idx].idx  = idx;
        gLogQueueMgr.logJob[idx].pLog = (FtlLog_t*)&gLogQueueMgr.pLogBuffer[(idx * FTL_LOG_SIZE)];
        SsLogQueue_PushLogFlushQueue(FTL_LOG_FLUSH_FREE_POOL , idx);
    }
    gLogQueueMgr.debug = 0;

    for(uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ; idx++)
    {
        pLogInfo                     = &gFtlLogInfo[idx];
        pLogInfo->dtcmIdx            = 0;
        pLogInfo->ssIdx              = 0;
        pLogInfo->l2pIdx             = 0;
        pLogInfo->grpIdx             = idx;
        pLogInfo->totalSsLogFlushCnt = 0;
        for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        {
            SsLogInit_SsLogFlushInfo(&pLogInfo->ssLogInfo[type] , type , idx);
        }
    }
    SsLogError_Init(&gLogErrorTable);
    gStopUpdateLog = FALSE;
}

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
DRAM_CODE void SsLog_StoreToStatic(WarmBootBackUpSsLog_t* ptr)
{
    #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
    //SsLogSys_PLP(FALSE);
    #endif
    MEM_COPY((void*)&ptr->all[0]                    , gLogQueueMgr.logJob[gFtlLogInfo[0].jobIdx].pLog               , FTL_LOG_SIZE);
    MEM_COPY((void*)&ptr->all[FTL_LOG_SIZE]         , gLogQueueMgr.logJob[gFtlLogInfo[1].jobIdx].pLog               , FTL_LOG_SIZE);

    // -------------------------- RAID -------------------------
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    for (uint8_t type = MINIRU_STATE_POR; type < MINIRU_STATE_MAX; type++)
    {
        RaidReq_t* pRaidReq = gRaidReqInfo->head[type];
        uint32_t idx, caIdx, readbuf, raidbuf, oldBufAdr, newBufAdr;
        uint8_t cnt = FTL_PLANE_NUM * FTL_FRAG_NUM;

        if (pRaidReq != NULL)
        {
            raidbuf = ((uint32_t)smRaidSlcBuff + ((pRaidReq->raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
            caIdx   = (type - MINIRU_STATE_POR) * gNfInfo.sizeFullPage * FTL_PLANE_NUM;
            readbuf = (uint32_t)&ptr->raidSlcData[(caIdx >> 2)];

            for (uint8_t idx = 0; idx < cnt; idx++)
            {
                oldBufAdr = raidbuf + (idx * ((gNfInfo.sizeFrag + 8))) + 8;
                newBufAdr = readbuf + (idx * gNfInfo.sizeFrag);
                MEM_COPY((void*)newBufAdr, (void*)oldBufAdr, gNfInfo.sizeFrag);
            }
        }
    }
    #endif
    // ---------------------------------------------------------
    // Debug_Log(cLogSysInfo, cLogInfo, ("[SLOG] Mgr Backup Done\n"));
}

DRAM_CODE void SsLog_LoadFromStatic(WarmBootBackUpSsLog_t* ptr)
{

    MEM_COPY(gLogQueueMgr.logJob[gFtlLogInfo[0].jobIdx].pLog   ,(void*)&ptr->all[0]                                 , FTL_LOG_SIZE);
    MEM_COPY(gLogQueueMgr.logJob[gFtlLogInfo[1].jobIdx].pLog   ,(void*)&ptr->all[FTL_LOG_SIZE]                      , FTL_LOG_SIZE);
    // -------------------------- RAID -------------------------
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    for (uint8_t flushType = MINIRU_STATE_POR; flushType < MINIRU_STATE_MAX; flushType++)
    {
        if(!FTL_CURRENT_HEADER_SLC_NEW(flushType))
        {
            RaidReq_t* pRaidReq;
            FioReq_t*  pReq;
            uint32_t   caIdx, addr;

            Raid_GetRaidGroup(flushType, gFtlCurHdr[flushType].blk, gFtlCurHdr[flushType].page, gFtlCurHdr[flushType].die);
            ASSERT(gRaidReqInfo->head[flushType] != NULL);

            caIdx = (flushType - MINIRU_STATE_POR) * gNfInfo.sizeFullPage * FTL_PLANE_NUM;
            addr  = (uint32_t)&ptr->raidSlcData[(caIdx >> 2)];

            pRaidReq                  = gRaidReqInfo->head[flushType];
            pReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            pReq->pMsgHost            = NULL;
            pReq->reqHdr.op           = cReqMediaWriteSlc;
            pReq->reqHdr.cpuId        = _CPU_FUNC_;
            pReq->reqHdr.die          = MINIRU_TO_DIE(gFtlCurHdr[flushType].blk, 0);
            pReq->sq.css              = BE_REQ_XORONLY;
            pReq->sq.flag             = FIO_F_NO_MKERR;
            pReq->sq.paaCnt           = FTL_PLANE_NUM * FTL_FRAG_NUM;
            pReq->reqHdr.readFlowCtrl = cXferFwll;
            pReq->reqHdr.auFmt        = cMediaAuFmtE2e512BAux;

            pReq->sq.raidCmd          = RAID_CMD_XORONLY;
            pReq->sq.raidGroup        = pRaidReq->raidGroup;
            pReq->sq.paaAddr          = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
            pReq->sq.bufAddr          = (addr >> SSD_ADDR_SHIFT);
            pReq->sq.auxAddr          = ((uint32_t)gFtlAuxBufAddr);
            pReq->miniState           = flushType;
            gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)].all = 0;
            FIO_PushReq((FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die)), pReq);
        }
    }
    #endif
    smTrimTag = TRUE;
    // ---------------------------------------------------------
    // Debug_Log(cLogSysInfo, cLogInfo, ("[SLOG] Mgr Restore Done\n"));
}
#endif

DRAM_CODE void SsLogInit_SsLogFlushInfo(FtlSsLogFlushInfo_t* pInfo , uint32_t type , uint32_t groupIdx)
{
    pInfo->type           = type;
    pInfo->flushTime      = 0;
    pInfo->MAX_FLUSH_TIME = (type == FTL_SPOR_PHASE_L2P)? FTL_SS_FLUSH_TIME : FTL_LOG_FLUSH_TIME;
    pInfo->groupIdx       = groupIdx;

    MEM_CLR(pInfo->pbaAddr            , ALIGN_CEIL(sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * pInfo->MAX_FLUSH_TIME , 8));
    MEM_SET(pInfo->pbaAddr , 0xFF     ,            sizeof(Paa_t) * FTL_MAX_SS_ALLOC_COUNT * pInfo->MAX_FLUSH_TIME);
}

DRAM_CODE void SsLogInit_MasterShareSporInfo(void)
{
    gSporInfo->gFtlLink        = gFtlLink;
    smLutDramSporInfo = (uint32_t)gSporInfo;

    Debug_Log(cLogFtl, cLogInfo, ("[SLOG]  Share Done n"));
    //gSporInfo->reqState[1] = FTL_SPOR_REQ_ISSUE;
}
//---------------------------------------------------------
// Function type 2.SsLog Nand relative functions
//---------------------------------------------------------
DRAM_CODE void SsLogNand_LoadLastLog(void)//rebuild Last Log
{
    uint64_t dramAddr;
    uint32_t MAX_TIME = 1000000;
    uint8_t groupIdx  = 0 , plane    = 0;

    gLogRbBuffer.rbReadDoneCnt = 0;
    while(MAX_TIME--)
    {
            //-------------Read last log from NAND-------------
        if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] && groupIdx < FTL_LOG_GROUP_CNT)
        {
            gLastLogPaa[groupIdx].b.plane = plane;

            dramAddr = ((uint64_t)gLogQueueMgr.logJob[gFtlLogInfo[groupIdx].jobIdx].pLog) + plane * 16 * KBYTE;

            //SsLogSys_ReadSysInfoPaa(groupIdx , &SYSINFO->d.FtlData.d.lastLogPaa[groupIdx] , &paa );
            SsLog_ReadNandJob(gLastLogPaa[groupIdx], dramAddr,MINIRU_STATE_LAST_LOG, BE_REQ_SPOR);// ,FTL_LAST_LOG_SPOR_CMD_START + (groupIdx * FTL_PLANE_NUM + plane));

            if(++plane >= FTL_PLANE_NUM)
            {
                plane = 0;
                groupIdx++;
            }
        }
        FtlSpor_ProcMediaReq();
        FtlSpor_ProcMediaDone();

        if(gLogRbBuffer.rbReadDoneCnt == FTL_LOG_GROUP_CNT * FTL_PLANE_NUM) break;
    }
    if(gLogRbBuffer.rbReadDoneCnt < FTL_LOG_GROUP_CNT * FTL_PLANE_NUM) ASSERT(0);

    if (MINI_SRU_POOL_CNT(MINIRU_STATE_LAST_LOG))
    {
        FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_LAST_LOG(4) , MINI_SRU_POOL_CNT(MINIRU_STATE_LAST_LOG));
        MiniRU_ReleaseMiniRu(MINIRU_STATE_LAST_LOG);
    }

}

DRAM_CODE Paa_t SsLogNand_BadBlockHandle(Paa_t paa , uint16_t pool)
{
    uint32_t cMini_Ru_Per_PU = MINISRU_PER_PU;
    while(FTL_ChkBadBlock(paa))
    {
        uint32_t pu = LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch);
        Debug_Log(cLogFtl, cLogDebug, ("[SLOG][BAD] Avoid bad block paa %8X ru.pu |0x%2X %2d \n", paa.all, paa.b.block, pu));
        paa = FTL_GetFreePage(pool);
        pu  = LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch);
        Debug_Log(cLogFtl, cLogDebug, ("[SLOG][BAD] Find Next paa %8X ru.pu |0x%2X %2d \n", paa.all, paa.b.block, pu));
        // for(uint32_t pu = paa.b.ch + 1 ; pu < cMini_Ru_Per_PU ; pu++)
        // for(uint32_t pu = paa.b.ch + 1 ; pu < gSlcBadBlk[paa.b.block].raidPu ; pu++)
        // {
        //     Debug_Log(cLogFtl ,cLogInfo,("[SLOG] avoid bad block %8X pu %d\n" , paa.all , pu ));
        //     paa.b.ch = pu;
        //     if(!FTL_ChkBadBlock(paa))
        //     {
        //         break;
        //     }
        // }
    }
    return paa;
}
void SsLogNand_WriteNandJob(Paa_t paa, uint64_t addr , uint32_t cmd , uint32_t flushType)
{
    FioReq_t* pReq;
    uint32_t waitPool;


    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    //pReq->hdr.rid    = cmdIdx;
    pReq->sq.flushIdx = cmd;
    SsLog_FioJobFill(pReq, paa, addr, true, (uint32_t)gSporAuxBufAddr, BE_REQ_SSLOG, flushType);
    //D_PRINTF("[FTL][NAND]pReq rid|%d addr|%8X die | %d\n",pReq->hdr.rid , (uint32_t)pReq,pReq->sq.die);
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);
}

static inline void SSLogNand_FlushAllocNandJob(FtlSsLogFlushInfo_t* pSsLogFlushInfo , FtlLogFlushJob_t* pLogJob , uint32_t flushOpenBlk)
{
    Paa_t paa;
    uint64_t dramAddr = 0;
    uint32_t paaIdx , flushIdx , subIdx;
    paa                  = pSsLogFlushInfo->paa;
    dramAddr             = (pSsLogFlushInfo->type == FTL_SPOR_PHASE_LOG)?  (uint64_t)pLogJob->pLog :  SsLog_FindSsDramAddr(SSLOG_W,pLogJob->grpIdx , pLogJob->l2pIdx , pSsLogFlushInfo->flushTime,0);
    paaIdx               = FTL_SSLOG_PBAIDX(pLogJob->ssIdx ,pSsLogFlushInfo->flushTime ,pSsLogFlushInfo->MAX_FLUSH_TIME);//(flushType == FTL_SS_LOG)?  FTL_LOG_PBAIDX(groupIdx , pLogInfo->ssIdx) : FTL_SS_PBAIDX(groupIdx , pLogInfo->ssIdx , pLogInfo->ssflushTime);////FTL__SSLOG_PBA(groupIdx , pLogInfo->ssIdx , flushIdx);
    subIdx               = (pSsLogFlushInfo->type == FTL_SPOR_PHASE_LOG)?  FTL_SS_FLUSH_TIME       : pSsLogFlushInfo->flushTime;
    flushIdx             = FTL_FIO_SSLOG_GET_FLUSH_IDX(pLogJob->idx , subIdx);
    pSsLogFlushInfo->pbaAddr[paaIdx] = paa;

    //D_PRINTF("[SLOG][W]jIdx|%d ssIdx|%d idx|%d pg %2dblk%2X\n" ,pLogJob->idx ,pLogJob->ssIdx,paaIdx,paa.b.block,paa.b.page);
    SsLogNand_WriteNandJob(paa, dramAddr, flushIdx , flushOpenBlk);

    pSsLogFlushInfo->flushTime++;
    gDbgSporMgr.dgFlushIssue++;
    gLogQueueMgr.issueCnt++;

    SYSINFO->d.FtlData.d.ftlWritePageCnt += FTL_PLANE_NUM;
}
#if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
DRAM_CODE void SSLogNand_LastLogFlushErrorNandJob(FioReq_t* pReq)
{
    uint32_t groupIdx;
    FtlSsLogFlushInfo_t* pSsLogFlushInfo;
    Paa_t errorPaa;
    Paa_t paa                 = SsLog_GetPlpFreePage();
    groupIdx                  = pReq->sq.flushIdx - FTL_LAST_LOG_PLP_CMD_START;


    //FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(15) , paaIdx , errorPaa.all , errorPaa.b.block , errorPaa.b.page);
    FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(16) , pReq->sq.flushIdx ,  paa.all     , paa.b.block , paa.b.page);

    D_PRINTF("[SLOG][ERROR] last log Write error! %d %d x%8X\n" ,pReq->sq.flushIdx , groupIdx ,  paa.all );
    SsLogNand_WriteNandJob(paa, pReq->sq.bufAddr << SSD_ADDR_SHIFT, pReq->sq.flushIdx , pReq->miniState);
    SsLogSys_WriteSysInfoPaa(10+groupIdx , &SYSINFO->d.FtlData.d.lastLogPaa[groupIdx] , &paa);
}
#endif
DRAM_CODE void SSLogNand_FlushErrorNandJob(FioReq_t* pReq)
{
    FtlSsLogFlushInfo_t* pSsLogFlushInfo;
    FtlLogFlushJob_t* pLogJob = &gLogQueueMgr.logJob[FTL_FIO_SSLOG_JOB(pReq->sq.flushIdx)];
    Paa_t errorPaa;
    Paa_t paa                 = FTL_GetFreePage(pReq->miniState);
    paa                       = SsLogNand_BadBlockHandle(paa , pReq->miniState);
    uint32_t ssLogsubIdx      = FTL_FIO_SSLOG_SUBIDX(pReq->sq.flushIdx);
    uint32_t paaIdx;

    if (ssLogsubIdx >= FTL_SS_FLUSH_TIME)
    {
        pSsLogFlushInfo              = &gFtlLogInfo[pLogJob->grpIdx].ssLogInfo[FTL_SPOR_PHASE_LOG];
        paaIdx = FTL_SSLOG_PBAIDX(pLogJob->ssIdx ,0           ,FTL_LOG_FLUSH_TIME); //log
    }
    else
    {
        pSsLogFlushInfo              = &gFtlLogInfo[pLogJob->grpIdx].ssLogInfo[FTL_SPOR_PHASE_L2P];
        paaIdx = FTL_SSLOG_PBAIDX(pLogJob->ssIdx ,ssLogsubIdx ,FTL_SS_FLUSH_TIME);//ss
    }
    D_PRINTF("[SLOG][ERROR] JobIdx | %d flushIdx|%d \n" ,FTL_FIO_SSLOG_JOB(pReq->sq.flushIdx),ssLogsubIdx);

    errorPaa            = pSsLogFlushInfo->pbaAddr[paaIdx];
    D_PRINTF("[SLOG][ERROR] Find write error in paaIdx |%5d err Paa 0x%8X mru|0x%2X pg |%d rmp Paa 0x%8X mru|0x%2X pg |%d\n"
    ,paaIdx
    , errorPaa.all , errorPaa.b.block , errorPaa.b.page
    , paa.all , paa.b.block , paa.b.page
    );

    FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(5) , paaIdx , errorPaa.all , errorPaa.b.block , errorPaa.b.page);
    FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(6) , paaIdx ,  paa.all     , paa.b.block , paa.b.page);
    if(SsLogError_IsErrorRemapPaa(&gLogErrorTable , errorPaa))
    {
        D_PRINTF("[SLOG][ERROR] remap error! \n");
    }
    pSsLogFlushInfo->pbaAddr[paaIdx] = paa;
    //D_PRINTF("[SLOG][ERROR] Insert write remap Paa 0x%8X mru|0x%2X pg |%d\n" ,paa.all , paa.b.block , paa.b.pagminiStatee);
    SsLogError_PushErrorQueue(&gLogErrorTable , paaIdx ,pReq->miniState, errorPaa ,paa);
    SsLogNand_WriteNandJob(paa, pReq->sq.bufAddr << SSD_ADDR_SHIFT, pReq->sq.flushIdx , pReq->miniState);

}
//---------------------------------------------------------
// Function type 3.SsLog Queue relative functions
//---------------------------------------------------------
void SsLogQueue_GetNextSsIdx(FtlLogInfo_t* pLogInfo)
{
    if(++pLogInfo->ssIdx >= FTL_MAX_SS_COUNT)//change to next Ss
    {
        pLogInfo->ssIdx  = 0;
        SYSINFO->d.FtlData.d.sslogPeriodTimes++;
        FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_FLUSH_LOG(0) ,SYSINFO->d.FtlData.d.sslogPeriodTimes);// paaIdx ,  paa.all     , paa.b.block , paa.b.page);
        // Debug_Log(cLogFtl ,cLogInfo,("[SLOG] Period Done\n"));
    }
    if(pLogInfo->totalSsLogFlushCnt < FTL_MAX_SS_COUNT)
    {
        pLogInfo->totalSsLogFlushCnt++;
    }
    if(++pLogInfo->l2pIdx >= FTL_MAX_L2P_COUNT)
    {
        pLogInfo->l2pIdx = 0;
    }
}

void SsLogQueue_AssignNewLogBuffer(FtlLogInfo_t* pLogInfo)
{
    FtlLogFlushJob_t* pLogJob;
    pLogInfo->jobIdx       = SsLogQueue_PopLogFlushQueue(FTL_LOG_FLUSH_FREE_POOL);
    pLogJob                = &gLogQueueMgr.logJob[pLogInfo->jobIdx];
    pLogJob->logCnt        = 0;
    pLogJob->ssIdx         = pLogInfo->ssIdx;//current job get current ssIdx
    pLogJob->l2pIdx        = pLogInfo->l2pIdx;
    pLogJob->issueCnt      = 0;
    pLogJob->doneCnt       = 0;
    pLogJob->grpIdx        = pLogInfo->grpIdx;
    pLogInfo->pLog         = pLogJob->pLog;
    pLogInfo->pLogCnt      = &pLogJob->logCnt;

    #if (FTL_SSLOG_DEBUG == TRUE)
    if(gLogQueueMgr.debug == 1 || pLogInfo->ssIdx % 500 == 0)
    {
        if(gLogQueueMgr.debug == 2)
        {
            D_PRINTF("[FTL]STOP flush SsLog  pLog=%8X, pLogCnt=%2d, jobIdx=%2d pool free %2d issue %2d Cnt\n"
            , pLogInfo->pLog, *pLogInfo->pLogCnt, pLogInfo->jobIdx,gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt,gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt);
        }
        else
        {
            D_PRINTF("[FTL]Flush SsLog  pLog=%8X, pLogCnt=%2d, jobIdx=%2d pool free %2d issue %2d Cnt\n"
            , pLogInfo->pLog, *pLogInfo->pLogCnt, pLogInfo->jobIdx,gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt,gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt);
        }


        SsLogDbg_DumpLastSsLog(pLogInfo->grpIdx);
       FtlSsLogFlushInfo_t* pFlushInfo = &pLogInfo->ssLogInfo[FTL_SPOR_PHASE_L2P];
        D_PRINTF("[FTL]ru.ch.page|%2d.%1d.%3d "
        ,pFlushInfo->paa.b.block
        ,pFlushInfo->paa.b.ch
        , pFlushInfo->paa.b.page);
        // D_PRINTF("lastQueue cnt|%d top %d "
        // ,pFlushInfo->lastPaaInfo.cnt
        // ,pFlushInfo->topLastPaa
        // );
        D_PRINTF("mSruCnt SS|%d FREE|%d "
        ,MINI_SRU_POOL_CNT(MINIRU_STATE_SS_L2P + pLogInfo->grpIdx)
        ,MINI_SRU_POOL_CNT(MINIRU_STATE_FREE)
        );

        //D_PRINTF("ER %d ERhead 0x%8X\n",gMiniSruMgr->eraseMiniSruCnt,gMiniSruMgr->eraseHead);
    }
    #endif
}
DRAM_CODE void SsLogQueue_InitAllocLogQueue()
{
    FtlLogInfo_t* pLogInfo;
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {
        pLogInfo = &gFtlLogInfo[groupIdx];
        SsLogQueue_AssignNewLogBuffer(pLogInfo);
    }
}
//-----------------------------------------------------------------------------
/**
    FTL SsLog Flush
    @param[in]  pLogInfo      : flush log Info
**/
//-----------------------------------------------------------------------------
void SsLogQueue_LogFlush(FtlLogInfo_t* pLogInfo)
{
    //D_PRINTF("[SLOG][T] Jidx %d\n", pLogInfo->jobIdx);
    SsLogQueue_PushLogFlushQueue(FTL_LOG_FLUSH_ISSUE_POOL , pLogInfo->jobIdx);//(last job save ssIdx - 1)
    SsLogQueue_GetNextSsIdx(pLogInfo);
    SsLogQueue_AssignNewLogBuffer(pLogInfo);
}

DRAM_CODE void SsLogQueue_LastLogFlushCheck(void)
{
    FtlLogInfo_t* pLogInfo;
    for(uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ; idx++)
    {
        pLogInfo = &gFtlLogInfo[idx];
        if ((*pLogInfo->pLogCnt)>= FTL_LOG_COUNT)
        {
            Debug_Log(cLogFtl, cLogInfo, ("[SLog] Last log grp %d Flush!\n" , idx));

            FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_MASK_LOG(5)  , idx );
            SsLogQueue_LogFlush(pLogInfo);
        }
    }
}
void SsLogQueue_ProcFlushReq()
{
    if(gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt)
    {
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if (!gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]) return;
        #endif

        if (!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] || !MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE)) return;


        FtlSsLogFlushInfo_t* pFlushInfo;

        uint32_t jobIdx , flushType , flushOpenBlk, flushState = gLogQueueMgr.flushState;

        if(flushState == FTL_LOG_FLUSH_PHASE_IDLE)
        {
            jobIdx                               = FTL_TopLogFlushQueue(FTL_LOG_FLUSH_ISSUE_POOL);
            gLogQueueMgr.pJobHead                = &gLogQueueMgr.logJob[jobIdx];
            //D_PRINTF("[SLOG][I] Jidx %d ssIdx %d\n",gLogQueueMgr.pJobHead->idx , gLogQueueMgr.pJobHead->ssIdx);
            if(gLogQueueMgr.pJobHead->acrIssueCnt > gLogQueueMgr.pJobHead->acrDoneCnt)//stop flush if acrTaa not done
            {
                return;
            }
            gLogQueueMgr.pJobHead->acrIssueCnt   = gLogQueueMgr.pJobHead->acrDoneCnt = 0;
            flushState                           = FTL_LOG_FLUSH_PHASE_L2P_START;
        }

        if(flushState == FTL_LOG_FLUSH_PHASE_L2P_START)
        {
            gLogQueueMgr.pFlushInfo              = &gFtlLogInfo[gLogQueueMgr.pJobHead->grpIdx].ssLogInfo[FTL_SPOR_PHASE_L2P];
            gLogQueueMgr.pFlushInfo->flushTime   = 0;
            flushState                           = FTL_LOG_FLUSH_PHASE_ISSUE;
        }
        if(flushState == FTL_LOG_FLUSH_PHASE_LOG_START)
        {
            gLogQueueMgr.pFlushInfo              = &gFtlLogInfo[gLogQueueMgr.pJobHead->grpIdx].ssLogInfo[FTL_SPOR_PHASE_LOG];
            gLogQueueMgr.pFlushInfo->flushTime   = 0;
            flushState                           = FTL_LOG_FLUSH_PHASE_ISSUE;
        }
        if(flushState == FTL_LOG_FLUSH_PHASE_ISSUE)
        {
            pFlushInfo                    = gLogQueueMgr.pFlushInfo;

            flushType                     = (pFlushInfo->type == FTL_SPOR_PHASE_L2P)? MINIRU_STATE_SS_L2P : MINIRU_STATE_SS_LOG;
            flushOpenBlk                  = flushType + gLogQueueMgr.pJobHead->grpIdx;
            pFlushInfo->paa               = FTL_GetFreePage(flushOpenBlk);
            pFlushInfo->paa               = SsLogNand_BadBlockHandle(pFlushInfo->paa ,flushOpenBlk);

            SSLogNand_FlushAllocNandJob(pFlushInfo , gLogQueueMgr.pJobHead , flushOpenBlk);

            if(pFlushInfo->flushTime >= pFlushInfo->MAX_FLUSH_TIME)
            {
                if(MINI_SRU_POOL_CNT(flushOpenBlk) > 0)//relase mini sru
                {
                    uint32_t paaIdx         = FTL_SSLOG_PBAIDX(gFtlLogInfo[gLogQueueMgr.pJobHead->grpIdx].ssIdx,0,pFlushInfo->MAX_FLUSH_TIME);
                    Paa_t paa               = pFlushInfo->pbaAddr[paaIdx];
                    if((paa.b.block < SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT) && (MINI_SRU_POOL_HEAD(flushOpenBlk) != paa.b.block))
                    {
                        //D_PRINTF("[SLOG][REL] release mini blk 0x%2X\n",MINI_SRU_POOL_HEAD(flushOpenBlk));
                        SsLogError_ReleaseErrorQueue(&gLogErrorTable ,  MINI_SRU_POOL_HEAD(flushOpenBlk));
                        MiniRU_ReleaseMiniRu(flushOpenBlk);
                    }
                }
                if(pFlushInfo->type == FTL_SPOR_PHASE_L2P)
                {
                    flushState = FTL_LOG_FLUSH_PHASE_LOG_START;
                }
                else
                {
                    jobIdx = SsLogQueue_PopLogFlushQueue(FTL_LOG_FLUSH_ISSUE_POOL);
                    flushState = FTL_LOG_FLUSH_PHASE_IDLE;
                    if(gLogQueueMgr.pJobHead != &gLogQueueMgr.logJob[jobIdx]) ASSERT(0);
                }
            }
        }
        gLogQueueMgr.flushState = flushState;
    }
}
//---------------------------------------------------------
// Function type 4. PLP & sysinfo functions
//---------------------------------------------------------
DRAM_CODE void SsLogSys_ReadSysInfoPaa(uint32_t idx ,HeaderInfo_t* sPaa , Paa_t* paa)
{
    paa->b.block = sPaa->blk;
    paa->b.page  = sPaa->page;
    paa->b.lun   = DIE_TO_LN(sPaa->die);
    paa->b.ce    = DIE_TO_CE(sPaa->die);
    paa->b.ch    = DIE_TO_CH(sPaa->die);
    paa->b.plane = sPaa->plane;
    FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_LAST_LOG(1) ,idx, paa->all,paa->b.block, paa->b.page , LEH_TO_DIE(paa->b.lun ,paa->b.ce,paa->b.ch));
    Debug_Log(cLogMediaFtlLut, cLogDebug, ("[SLOG] SPOR SsLog Idx|%d  Complete B|%4X Wl|%3d D|%3d %3d Pl|%1d\n",
    idx ,paa->b.block, paa->b.page, LEH_TO_DIE(paa->b.lun ,paa->b.ce,paa->b.ch),sPaa->die,paa->b.plane));
}
void SsLogSys_WriteSysInfoPaa(uint32_t idx ,HeaderInfo_t* sPaa , Paa_t* paa)
{
    sPaa->blk   = paa->b.block;
    sPaa->page  = paa->b.page;
    sPaa->die   = LEH_TO_DIE(paa->b.lun , paa->b.ce, paa->b.ch);
    sPaa->plane = paa->b.plane;

    Debug_Log(cLogMediaFtlLut, cLogDebug, ("[SLOG] PLP SsLog Idx|%d  Complete B|%4X Wl|%3d D|%3d Pl|%1d\n",
    idx ,paa->b.block, paa->b.page, LEH_TO_DIE(paa->b.lun , paa->b.ce, paa->b.ch), paa->b.plane));
}
uint32_t SsLogSys_SetRebuildInfoFromLogInfo(FtlLogInfo_t* pSsLogInfo)
{
    if(pSsLogInfo->totalSsLogFlushCnt == FTL_MAX_SS_COUNT)
    {
        return pSsLogInfo->ssIdx;
    }
    else
    {
        return 0;
    }
}

#if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
void SsLogSys_LogMask(uint8_t groupIdx)
{
    //------------copy dtcm log to buffer----------------------------------------------------
    FtlLogInfo_t* pLogInfo             = &gFtlLogInfo[groupIdx];

    if(pLogInfo->dtcmIdx != 0)
    {
        for(uint8_t dtcmIdx = pLogInfo->dtcmIdx; dtcmIdx < FTL_LOG_DTCM_COUNT; dtcmIdx++)
        {
            FTL_LogMask(&pLogInfo->dtcmLog[dtcmIdx],1 , 0);
        }
        uint32_t dramlogIdx = (*pLogInfo->pLogCnt);
        MEM_COPY(&gLogQueueMgr.logJob[gFtlLogInfo[groupIdx].jobIdx].pLog[dramlogIdx] , pLogInfo->dtcmLog , sizeof(FtlLog_t) * FTL_LOG_DTCM_COUNT);
        (*pLogInfo->pLogCnt) += FTL_LOG_DTCM_COUNT;
        Debug_Log(cLogFtl, cLogInfo, ("[FTL ] LastLog C| %d F LC| %d\n"
        ,gLogDtcmCnt - pLogInfo->dtcmIdx,*pLogInfo->pLogCnt));

        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_MASK_LOG(0) ,gLogDtcmCnt - pLogInfo->dtcmIdx, *pLogInfo->pLogCnt);
        pLogInfo->dtcmIdx = 0;


    }
}
Paa_t SsLog_GetPlpFreePage(void)
{
    Paa_t    paa;

    paa.all      = 0;
    paa.b.lun    = DIE_TO_LN(gPlpSPORInfo.die);
    paa.b.ce     = DIE_TO_CE(gPlpSPORInfo.die);
    paa.b.ch     = DIE_TO_CH(gPlpSPORInfo.die);
    paa.b.plane  = gPlpSPORInfo.plane;
    paa.b.page   = gPlpSPORInfo.page;
    paa.b.block  = gPlpSPORInfo.blk;

    while (FTL_ChkBadBlock(paa))
    {
        if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
        {
            gPlpSPORInfo.die = 0;
            gPlpSPORInfo.page++;
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            Lut_PlpPopPushRaidReq();
            #endif
        }
        paa.b.lun    = DIE_TO_LN(gPlpSPORInfo.die);
        paa.b.ce     = DIE_TO_CE(gPlpSPORInfo.die);
        paa.b.ch     = DIE_TO_CH(gPlpSPORInfo.die);
    }
    if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
    {
        gPlpSPORInfo.die = 0;
        gPlpSPORInfo.page++;
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Lut_PlpPopPushRaidReq();
        #endif
    }
    return paa;
}
void SsLogSys_Shutdown()
{
    Paa_t*  paa;
    FtlSsLogFlushInfo_t* pInfo;
    uint32_t paaIdx;
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLastLogSsLog_t traceLogSsLog;
    #endif
    D_PRINTF("[SHUT] flush Cnt %d\n" , gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt);
    do
    {
        SsLogQueue_ProcFlushReq();
    } while (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt);

    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {
        SYSINFO->d.FtlData.d.lastLogCnt[groupIdx]               = (*gFtlLogInfo[groupIdx].pLogCnt);
    //------------save ssLogHeader to sysinfo-----------
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].groupIdx = groupIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].ssIdx    = gFtlLogInfo[groupIdx].ssIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].l2pIdx   = gFtlLogInfo[groupIdx].l2pIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].totalSsLogFlushCnt = gFtlLogInfo[groupIdx].totalSsLogFlushCnt;
         #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogSsLog.lastSsIdx[groupIdx]         = gFtlLogInfo[groupIdx].ssIdx;
        traceLogSsLog.lastL2PIdx[groupIdx]        = gFtlLogInfo[groupIdx].l2pIdx;
        traceLogSsLog.lastTotalFlushCnt[groupIdx] = gFtlLogInfo[groupIdx].totalSsLogFlushCnt;
        #endif
        //-----------Save rb start pba---------
        //Debug_Log(cLogFtl, cLogInfo, ("[SLOG]Write Rebuild Start paa\n"));
        uint32_t startSsIdx = SsLogSys_SetRebuildInfoFromLogInfo( &gFtlLogInfo[groupIdx]);
        for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        {
            uint8_t idx    = groupIdx * FTL_SPOR_PHASE_MAX + type;
            pInfo          = &gFtlLogInfo[groupIdx].ssLogInfo[type];
            paaIdx         = FTL_SSLOG_PBAIDX(startSsIdx,0,pInfo->MAX_FLUSH_TIME);
            pInfo->paa     = pInfo->pbaAddr[paaIdx];

            SsLogSys_WriteSysInfoPaa(idx , &SYSINFO->d.FtlData.d.SporPaa[idx] , &pInfo->paa);
            paa            = &pInfo->paa;
            Debug_Log(cLogFtl, cLogDebug, ("[SLOG] PLP SsLog Idx|%d  Complete B|%4X Wl|%3d D|%3d Pl|%1d\n",
            idx ,paa->b.block, paa->b.page, LEH_TO_DIE(paa->b.lun , paa->b.ce, paa->b.ch), paa->b.plane));
            Debug_Log(cLogFtl, cLogDebug, ("[SLOG] t|%d PI%d P 0x%8X\n",type,paaIdx,pInfo->paa));
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogSsLog.lastPaaIdx[idx]  = paaIdx;
            traceLogSsLog.lastPaa[idx]     = pInfo->paa.all;
            #endif
        }
    }
    for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
    {
        Debug_Log(cLogFtl, cLogDebug, ("[LUT ] PF T|%1d B|%4X W|%3d D|%3d Pl|%1d\n", type,
        gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));
    }
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TRACELOG_RECORD_INFO(cTrTraceLastLog, &traceLogSsLog, sizeof(TraceLastLogSsLog_t));
    #endif
    SsLogError_Sys(&gLogErrorTable , false); //save logError Table
    SYSINFO->d.FtlData.d.SporTag = TRUE;
    gStopUpdateLog = TRUE;
}
void SsLogSys_PLP(uint8_t flushLastLog)
{
    FtlSsLogFlushInfo_t* pInfo;
    uint32_t paaIdx;
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLastLogSsLog_t traceLogSsLog;
    #endif
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {
        #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
        #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogSsLog.lastLogDtcmCnt[groupIdx]     = gFtlLogInfo[groupIdx].dtcmIdx;
        traceLogSsLog.lastLogDramCnt[groupIdx]     = (*gFtlLogInfo[groupIdx].pLogCnt);
        #endif
        SsLogSys_LogMask(groupIdx);
        #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogSsLog.lastLogCnt[groupIdx]     = (*gFtlLogInfo[groupIdx].pLogCnt);
        #endif
        #endif
        //-------------Flush last log-------------

        if(flushLastLog)
        {
            if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
            {
                // Paa_t paa                              = FTL_GetFreePage(MINIRU_STATE_LAST_LOG);
                Paa_t paa                              = SsLog_GetPlpFreePage();
                uint64_t dramAddr                      = (uint64_t)gLogQueueMgr.logJob[gFtlLogInfo[groupIdx].jobIdx].pLog;
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogSsLog.lastLogPaa[groupIdx]     = paa.all;
                traceLogSsLog.lastLogJob[groupIdx]     = gFtlLogInfo[groupIdx].jobIdx;
                #endif
                Debug_Log(cLogFtl, cLogInfo, ("[SLOG] idx|%d addr %2X.%8X paa|%8X\n",gFtlLogInfo[groupIdx].jobIdx,FTL_DUMP64(dramAddr),paa));
                SsLogNand_WriteNandJob(paa, dramAddr ,FTL_LAST_LOG_PLP_CMD_START + groupIdx , RAID_REQ_POOL_SLC_PLP);
                SsLogSys_WriteSysInfoPaa(10+groupIdx , &SYSINFO->d.FtlData.d.lastLogPaa[groupIdx] , &paa);
                //D_PRINTF("[SLOG]lastLog: pu %d cnt : %d\n" , SYSINFO->d.FtlData.d.lastLogPaa[groupIdx].die, SYSINFO->d.FtlData.d.lastLogCnt[groupIdx]);
            }
            else
            {
                ASSERT(0);
            }
        }
        else
        {
            SsLogQueue_LastLogFlushCheck();
        }
        SYSINFO->d.FtlData.d.lastLogCnt[groupIdx]               = (*gFtlLogInfo[groupIdx].pLogCnt);
        //----------------------------------------------

        //------------save ssLogHeader to sysinfo-----------
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].groupIdx = groupIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].ssIdx    = gFtlLogInfo[groupIdx].ssIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].l2pIdx   = gFtlLogInfo[groupIdx].l2pIdx;
        SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].totalSsLogFlushCnt = gFtlLogInfo[groupIdx].totalSsLogFlushCnt;
         #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogSsLog.lastSsIdx[groupIdx]         = gFtlLogInfo[groupIdx].ssIdx;
        traceLogSsLog.lastL2PIdx[groupIdx]        = gFtlLogInfo[groupIdx].l2pIdx;
        traceLogSsLog.lastTotalFlushCnt[groupIdx] = gFtlLogInfo[groupIdx].totalSsLogFlushCnt;
        #endif
        //-----------Save rb start pba---------
        //Debug_Log(cLogFtl, cLogInfo, ("[SLOG]Write Rebuild Start paa\n"));
        uint32_t startSsIdx = SsLogSys_SetRebuildInfoFromLogInfo( &gFtlLogInfo[groupIdx]);
        for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        {
            uint8_t idx    = groupIdx * FTL_SPOR_PHASE_MAX + type;
            pInfo          = &gFtlLogInfo[groupIdx].ssLogInfo[type];
            paaIdx         = FTL_SSLOG_PBAIDX(startSsIdx,0,pInfo->MAX_FLUSH_TIME);
            pInfo->paa     = pInfo->pbaAddr[paaIdx];

            SsLogSys_WriteSysInfoPaa(idx , &SYSINFO->d.FtlData.d.SporPaa[idx] , &pInfo->paa);
            Debug_Log(cLogFtl, cLogDebug, ("[SLOG] t|%d PI%d P 0x%8X\n",type,paaIdx,pInfo->paa));
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogSsLog.lastPaaIdx[idx]  = paaIdx;
            traceLogSsLog.lastPaa[idx]     = pInfo->paa.all;
            #endif
        }
    }
    for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
    {
            Debug_Log(cLogFtl, cLogDebug, ("[LUT ] PF T|%1d B|%4X W|%3d D|%3d Pl|%1d\n", type,
            gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));
    }
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TRACELOG_RECORD_INFO(cTrTraceLastLog, &traceLogSsLog, sizeof(TraceLastLogSsLog_t));
    #endif
    SsLogError_Sys(&gLogErrorTable , false); //save logError Table
    SYSINFO->d.FtlData.d.SporTag = TRUE;
    gStopUpdateLog = TRUE;
}
#endif
DRAM_CODE static void SsLogSys_LoadMiniSruCurHdr()
{
    //Debug_Log(cLogFtl, cLogInfo, ("[FTL] SPOR  Build\n"));
    for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
    {
        gFtlCurHdr[type].blk   = SYSINFO->d.FtlData.d.Info[type].blk;
        gFtlCurHdr[type].page  = SYSINFO->d.FtlData.d.Info[type].page;
        gFtlCurHdr[type].die   = SYSINFO->d.FtlData.d.Info[type].die;
        gFtlCurHdr[type].plane = SYSINFO->d.FtlData.d.Info[type].plane;
        //Debug_Log(cLogFtl, cLogInfo, ("[FTL] HT%1d B|%4X Wl|%3d D|%2d P|%1d\n",
        //    type, gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));

        FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_INIT_LOG(2) , type,gFtlCurHdr[type].blk, gFtlCurHdr[type].page , gFtlCurHdr[type].die);
    }

}
DRAM_CODE static void SsLogSys_LoadSsLogHeaderInfo()
{
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {

        //Debug_Log(cLogFtl, cLogInfo, ("[SLOG] Read Sys for group |%d \n" , groupIdx));
        //------------rebuild ssLogHeader from sysinfo-----------
        gFtlLogInfo[groupIdx].ssIdx              = SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].ssIdx;
        gFtlLogInfo[groupIdx].l2pIdx             = SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].l2pIdx;
        gFtlLogInfo[groupIdx].totalSsLogFlushCnt = SYSINFO->d.FtlData.d.lastSsLogHeader[groupIdx].totalSsLogFlushCnt;

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SPOR] HdrInfo SS|%d ssIdx|%d l2pIdx|%d FlushCnt|%d logCnt|%d\n",
            groupIdx, gFtlLogInfo[groupIdx].ssIdx,gFtlLogInfo[groupIdx].l2pIdx
            , gFtlLogInfo[groupIdx].totalSsLogFlushCnt , *gFtlLogInfo[groupIdx].pLogCnt));

        FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_INIT_LOG(1) ,groupIdx, gFtlLogInfo[groupIdx].ssIdx , gFtlLogInfo[groupIdx].l2pIdx , gFtlLogInfo[groupIdx].totalSsLogFlushCnt);
    }
}
DRAM_CODE static void SsLogSys_LoadSsLogHeaderPaa()
{
    FtlSsLogFlushInfo_t* pInfo;
    uint32_t paaIdx , idx;
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {

        uint32_t startSsIdx = SsLogSys_SetRebuildInfoFromLogInfo( &gFtlLogInfo[groupIdx]);

        for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        {
            pInfo          = &gFtlLogInfo[groupIdx].ssLogInfo[type];
            paaIdx         = FTL_SSLOG_PBAIDX(startSsIdx,0,pInfo->MAX_FLUSH_TIME);
            idx            = groupIdx * FTL_SPOR_PHASE_MAX + type;

            SsLogSys_ReadSysInfoPaa(idx , &SYSINFO->d.FtlData.d.SporPaa[idx] , &pInfo->paa );

            pInfo->pbaAddr[paaIdx] = pInfo->paa;
            Debug_Log(cLogFtl, cLogDebug,("[SLOG] HderPaa group|%d type|%d paaIdx %d paa 0x%8X\n",groupIdx ,type,paaIdx,pInfo->paa));
            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_MASK_LOG(7) ,groupIdx,type ,paaIdx,pInfo->paa.all );
            //Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SLOG] SPOR SsLog Idx|%d type %d Complete B|%4X Wl|%3d D|%3d Pl|%1d\n",
            //groupIdx ,type ,pInfo->paa.b.block, pInfo->paa.b.page, LEH_TO_DIE(pInfo->paa.b.lun , pInfo->paa.b.ce, pInfo->paa.b.ch), pInfo->paa.b.plane));
        }

    }
}
DRAM_CODE static void SsLogSys_LoadSsLogLastLogPaa(void)
{
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {
        SsLogSys_ReadSysInfoPaa(groupIdx , &SYSINFO->d.FtlData.d.lastLogPaa[groupIdx] , &gLastLogPaa[groupIdx]);
    }
}
DRAM_CODE static void SsLogSys_LoadSsLogLastLogCnt(void)
{
    for(uint8_t groupIdx = 0; groupIdx < FTL_LOG_GROUP_CNT; groupIdx++)
    {
        (*gFtlLogInfo[groupIdx].pLogCnt)         = SYSINFO->d.FtlData.d.lastLogCnt[groupIdx];
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SLOG]LastLog idx %d cnt|%d\n",groupIdx, *gFtlLogInfo[groupIdx].pLogCnt ));

        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_MASK_LOG(1) ,groupIdx, *gFtlLogInfo[groupIdx].pLogCnt);
    }
}
DRAM_CODE void SsLogSys_LoadSporInfo(InitBootMode_t initMode)
{
    D_PRINTF("[SLOG] spor enable state |%d %d\n" , SYSINFO->d.FtlData.d.SporTag , gShutDownType);
    FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_INIT_LOG(0) ,SYSINFO->d.FtlData.d.SporTag, gShutDownType);
    if ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) || (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG) || (initMode == cInitBootFwUpdated))
    {

        FTL_LoadSysFTLInfo();
        SsLogSys_LoadMiniSruCurHdr();
        SsLogSys_LoadSsLogHeaderInfo();
        SsLogSys_LoadSsLogHeaderPaa();
        SsLogQueue_InitAllocLogQueue();
        SsLogSys_LoadSsLogLastLogCnt();
        SsLogError_Sys(&gLogErrorTable,true);//load log error table
        if (initMode != cInitBootFwUpdated && gShutDownType == cShutDownTypeSpor)
        {
            SsLogSys_LoadSsLogLastLogPaa();
            SsLogNand_LoadLastLog();
        }
        SsLog_RebuildPaaAddr();
        D_PRINTF("[SLOG] smMaxEsn %d\n",smMaxEsn);
    }
    else//KSI
    {
        SsLogQueue_InitAllocLogQueue();
    }

    SYSINFO->d.FtlData.d.SporTag = FALSE;
    //D_PRINTF("[SLOG] FTL SPOR Read Done!\n");
}
DRAM_CODE void SsLogMaster_TriggerSporCmd(uint8_t trigger)
{
    if (trigger >= 3)//finfo 3 5 4 3 -> issue & check L2P
    {
        #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
        SsLogSys_LogMask(0);
        SsLogSys_LogMask(1);
        #endif
         #if (FTL_SPOR_DEBUG == TRUE)
        D_PRINTF("Dma L2P Copy L2P\n");
        SsLogDbg_ProcDmaL2PCopy(0,0);
        SsLogDbg_ProcDmaL2PCopy(0,1);
        #endif
        FTL_InitLink();
        gDbgSporMgr.checkMode = true;
    }
    else
    {
        gDbgSporMgr.checkMode = false;
    }
    if(trigger % 3 == 0 )//finfo 3 5 4 0 -> issue LUT rebuild
    {
        gSporInfo->reqState[0]  = FTL_SPOR_REQ_ISSUE;
        gSporInfo->rbSsGroup[0] = 0;
        //gSporInfo->issueSporReqCnt = 1;
    }
    else if(trigger %3 == 1)//finfo 3 5 4 1 -> issue BUFFER rebuild
    {
        gSporInfo->reqState[1]  = FTL_SPOR_REQ_ISSUE;
        gSporInfo->rbSsGroup[1] = 0;
        //gSporInfo->issueSporReqCnt = 1;
    }
    else if(trigger %3 == 2)//finfo 3 5 4 2 -> issue BOTH rebuild
    {
        for(uint8_t idx = 0 ; idx < FTL_ISSUE_SPOR_GROUP_CNT ;idx++)
        {
            gSporInfo->reqState[idx]  = FTL_SPOR_REQ_ISSUE;
            gSporInfo->rbSsGroup[idx] = idx;
        }
       // gSporInfo->issueSporReqCnt = FTL_ISSUE_SPOR_GROUP_CNT;
    }
}
DRAM_CODE void SsLogRebuildPaa_Set(FtlLogPaaMgr_t* pFtlLogPaaMgr , Paa_t paa ,uint32_t miniSruPool , uint32_t miniSru,uint32_t pu )
{
    pFtlLogPaaMgr->paa         = paa;
    pFtlLogPaaMgr->miniSruPool = miniSruPool;
    pFtlLogPaaMgr->miniSru     = miniSru;
    pFtlLogPaaMgr->pu          = pu;
}
DRAM_CODE void SsLogRebuildPaa_Next(FtlLogPaaMgr_t* pFtlLogPaaMgr , uint32_t ss , uint32_t flushIdx)
{
    #if (LUT_TRACELOG_ENABLE)
    TraceSsLog_t traceSsLog;
    #endif
    Paa_t paa            = pFtlLogPaaMgr->paa;
    uint32_t miniSruPool = pFtlLogPaaMgr->miniSruPool;
    uint32_t sru         = pFtlLogPaaMgr->miniSru;
    uint32_t die         = pFtlLogPaaMgr->pu;
    if (++die >= gSlcBadBlk[sru].raidPu) // MINISRU_PER_PU
    {
        die = 0;
        if (++paa.b.page >= gNfInfo.numWl)//change to next miniSru
        {
            if(sru == gFtlCurHdr[miniSruPool].blk)
            {
                Debug_Log( cLogFtl,cLogInfo, ("[SLOG] idx|%d.%d Reused open blk error! %4X\n",ss,flushIdx, gFtlCurHdr[miniSruPool].blk));
                ASSERT(0);
            }
            paa.b.page          = 0;
            sru = MINI_SRU_NODE_NEXT(sru);
            if (sru > SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT)
            {
                FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_INIT_LOG(10) ,ss,flushIdx,miniSruPool, gFtlCurHdr[miniSruPool].blk);
                sru = gFtlCurHdr[miniSruPool].blk;
            }
            else
            {
                FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_INIT_LOG(11) ,ss,sru);//,miniSruPool, gFtlCurHdr[miniSruPool].blk);
            }
            Debug_Log( cLogFtl,cLogInfo, ("[SLOG] idx |%d %d -> sru|0x%2x POOL|%d\n",ss,flushIdx, sru , miniSruPool));
            paa.b.block = sru;
            #if (LUT_TRACELOG_ENABLE)
            traceSsLog.logId       = 0;
            traceSsLog.paaIdx      = ss;
            traceSsLog.rebuildRU   = sru;
            traceSsLog.rebuildPool = miniSruPool;
            TRACELOG_RECORD_INFO(cTrLutSslog, &traceSsLog, sizeof(TraceSsLog_t));
            #endif
        }
    }
    paa.b.ch  = DIE_TO_CH(die);
    paa.b.ce  = DIE_TO_CE(die);
    paa.b.lun = DIE_TO_LN(die);
    //paa       = SsLogNand_BadBlockHandle(paa);

    pFtlLogPaaMgr->paa         = paa;
    pFtlLogPaaMgr->miniSruPool = miniSruPool;
    pFtlLogPaaMgr->miniSru     = sru;
    pFtlLogPaaMgr->pu          = die;
}
DRAM_CODE void SsLog_RebuildPaaAddr()
{
    //FtlSpor_SetRebuildInfoFromLogInfo();.
    #if (LUT_TRACELOG_ENABLE)
    TraceSsLog_t traceSsLog;
    #endif
    //FtlSpor_SetRebuildInfoFromLogInfo();
    FtlLogPaaMgr_t       ftlLogPaaMgr;
    FtlSsLogFlushInfo_t* pInfo;
    Paa_t                paa;
    uint32_t             paaIdx,startSsIdx  , openSruType , miniSruPool , flushType;
    uint32_t             cMini_Ru_Per_PU = MINISRU_PER_PU;

    for (uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ; idx++)
    {
        for (uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        {
            startSsIdx     = (gFtlLogInfo[idx].totalSsLogFlushCnt == FTL_MAX_SS_COUNT)? gFtlLogInfo[idx].ssIdx : 0;
            pInfo          = &gFtlLogInfo[idx].ssLogInfo[type];
            paaIdx         = FTL_SSLOG_PBAIDX(startSsIdx,0,pInfo->MAX_FLUSH_TIME);
            paa            = pInfo->pbaAddr[paaIdx];
            openSruType    = (type == FTL_SPOR_PHASE_L2P)? MINIRU_STATE_SS_L2P : MINIRU_STATE_SS_LOG;
            miniSruPool    = openSruType + idx;
            flushType      = type * FTL_LOG_GROUP_CNT + idx;

            SsLogRebuildPaa_Set(&ftlLogPaaMgr , paa , miniSruPool , paa.b.block , LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch));


            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_INIT_LOG(3) ,idx, type  ,paa.all    , gFtlLogInfo[idx].totalSsLogFlushCnt);
            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_INIT_LOG(4) ,0  , paaIdx,paa.b.block, flushType);
            Debug_Log( cLogFtl,cLogInfo, ("[SLOG][%d %d] RB start miniSru %2X closs H.C|%2X.%d open MiniSru|%2X\n"
            ,idx,type,ftlLogPaaMgr.miniSru,MINI_SRU_POOL_HEAD(miniSruPool) , MINI_SRU_POOL_CNT(miniSruPool),gFtlCurHdr[miniSruPool].blk ));

            for(uint32_t ss = 0 ; ss < gFtlLogInfo[idx].totalSsLogFlushCnt  ;ss++)
            {
                for(uint32_t flushIdx = 0 ; flushIdx < pInfo->MAX_FLUSH_TIME ; flushIdx++)
                {
                    paa = ftlLogPaaMgr.paa;
                    Paa_t tmpPaa , remapPaa;
                    if(SsLogError_IsErrorPaa(&gLogErrorTable,paaIdx ,miniSruPool , paa ,&remapPaa))
                    {
                        tmpPaa.all = remapPaa.all;
                    }
                    else if(SsLogError_IsErrorRemapPaa(&gLogErrorTable,paa))
                    {
                        ASSERT(0);
                    }
                    else
                    {
                        tmpPaa.all = paa.all;
                    }
                    if(paa.b.block == gFtlCurHdr[miniSruPool].blk)
                    {
                        if(paa.b.page > gFtlCurHdr[miniSruPool].page || ((paa.b.page == gFtlCurHdr[miniSruPool].page) &&ftlLogPaaMgr.pu > gFtlCurHdr[miniSruPool].die))
                        {
                            Debug_Log( cLogFtl,cLogInfo, ("[SLOG] idx | paaIdx %4d paa %8X RU.PU.PG| %2X %d %d (%d %d %d %d)\n",
                            paaIdx,paa.all,paa.b.block,ftlLogPaaMgr.pu, paa.b.page , ss , gFtlLogInfo[idx].totalSsLogFlushCnt ,flushIdx ,pInfo->MAX_FLUSH_TIME));

                            FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(2) , paaIdx,paa.all                              ,paa.b.block  ,ftlLogPaaMgr.pu         , paa.b.page);
                            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ASSERT_LOG(2) , ss    , gFtlLogInfo[idx].totalSsLogFlushCnt ,flushIdx     ,pInfo->MAX_FLUSH_TIME);

                            uint32_t param[6] = {3, 5, 1, idx, type,0};
                            FTL_DumpSporInfo(&param[0]);
                            ASSERT(0);
                        }
                    }

                    pInfo->pbaAddr[paaIdx] = tmpPaa;
                    if(tmpPaa.all == remapPaa.all)
                    {
                        Debug_Log(cLogFtl ,cLogInfo ,("[SLOG] Remap Paa idx:%d PBA:ans|ch.ce.lun:%d.%d.%d page:%4d ru:%4d  paa:%8X\n "
                        ,paaIdx,tmpPaa.b.ch,tmpPaa.b.ce,tmpPaa.b.lun,tmpPaa.b.page,tmpPaa.b.block, tmpPaa.all));
                        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ERROR_LOG(10)  ,paaIdx,tmpPaa.b.ch,tmpPaa.b.ce,tmpPaa.b.lun,tmpPaa.b.page);
                        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_ERROR_LOG(10)  ,tmpPaa.b.block, tmpPaa.all);
                    }
                    if (paa.b.page % 200 == 0 && paa.b.ch == 0 && paa.b.ce == 0 && paa.b.lun == 0)
                    {
                        Debug_Log(cLogFtl ,cLogDebug ,("[SLOG] PaaAddr idx:%d PBA:ans|ch.ce.lun:%d.%d.%d page:%4d ru:0x%2X  paa:%8X\n "
                        ,paaIdx,paa.b.ch,paa.b.ce,paa.b.lun,paa.b.page,paa.b.block, paa.all));

                        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_INIT_LOG(5)  ,paaIdx,paa.b.ch,paa.b.ce,paa.b.lun,paa.b.page);
                        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_INIT_LOG(5)  ,paa.b.block, paa.all);
                    }
                    if (++paaIdx >= FTL_MAX_SS_COUNT * pInfo->MAX_FLUSH_TIME)
                    {
                        paaIdx = 0;//Change To Next SsLog Round
                        FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_INIT_LOG(6)  ,paaIdx);
                    }
                    if (ss >= gFtlLogInfo[idx].totalSsLogFlushCnt - 1 && flushIdx >= pInfo->MAX_FLUSH_TIME - 1)
                    {
                        Debug_Log( cLogFtl,cLogInfo, ("[SLOG][%d %d] RB done | last ssIdx %d\n",idx,type , ss));

                        FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_INIT_LOG(7)  ,idx,type , ss);
                        break;
                    }

                    SsLogRebuildPaa_Next(&ftlLogPaaMgr ,ss ,flushIdx);
                    while(SsLogError_IsErrorRemapPaa(&gLogErrorTable,ftlLogPaaMgr.paa) || (FTL_ChkBadBlock(ftlLogPaaMgr.paa)))
                    {
                        Paa_t tPaa;
                        if(SsLogError_IsErrorPrevPaa(&gLogErrorTable,paaIdx ,miniSruPool , ftlLogPaaMgr.paa ,&tPaa))
                        {
                            break;
                        }
                        if (SsLogError_IsErrorRemapPaa(&gLogErrorTable,ftlLogPaaMgr.paa))
                        {
                            Debug_Log( cLogFtl,cLogInfo, ("[SLOG][RMAP] Skip remap paa %8X pu.ru.pg %2d.%2X.%3d\n"
                            ,ftlLogPaaMgr.paa,ftlLogPaaMgr.pu,ftlLogPaaMgr.paa.b.block , ftlLogPaaMgr.paa.b.page));

                            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(20)  ,ftlLogPaaMgr.paa.all,ftlLogPaaMgr.pu,ftlLogPaaMgr.paa.b.block , ftlLogPaaMgr.paa.b.page);
                        }
                        else if(FTL_ChkBadBlock(ftlLogPaaMgr.paa))
                        {
                            Debug_Log( cLogFtl,cLogInfo, ("[SLOG][BAD ] Skip bad  paa %8X pu.ru.pg %2d.%2X.%3d\n"
                            ,ftlLogPaaMgr.paa,ftlLogPaaMgr.pu,ftlLogPaaMgr.paa.b.block , ftlLogPaaMgr.paa.b.page));

                            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(21)  ,ftlLogPaaMgr.paa.all, ftlLogPaaMgr.pu, ftlLogPaaMgr.paa.b.block , ftlLogPaaMgr.paa.b.page);
                        }
                        SsLogRebuildPaa_Next(&ftlLogPaaMgr,ss ,flushIdx);
                    }
                }
            }
        }
    }
    //Debug_Log( cLogFtl,cLogInfo, ("[SLOG] ======================= Paa Address Table Rebuild Done ========================\n"));
}
DRAM_CODE void SsLogMaster_TriggerSpor(uint8_t trigger)
{
    //gSporInfo->pMiniSruBuffer  = gMiniSruMgr->pMiniSruNode;

    //gSporInfo->doneSporReqCnt     = 0;
    //gSporInfo->doneSsReqCnt       = 0;
    gSporInfo->doneSporTag[FTL_PLP_LUT]     = gSporInfo->doneSporTag[FTL_PLP_BUF] = 0;
    gSporInfo->doneSsTag[FTL_PLP_LUT]       = gSporInfo->doneSsTag[FTL_PLP_BUF]   = 0;
    for(uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ; idx++)
    {
        // for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
        // {
        //     uint32_t openSruType     = (type == FTL_SPOR_PHASE_L2P)? MINIRU_STATE_SS_L2P : MINIRU_STATE_SS_LOG;
        //     uint32_t openSru         = openSruType + idx;
        //     uint32_t flushType       = type * FTL_LOG_GROUP_CNT + idx;
        //     uint32_t sru             = MINI_SRU_POOL_HEAD(openSru);

            //gSporInfo->headSru[flushType].listCnt = 0;
            //gSporInfo->headSru[flushType].openSru  = gFtlCurHdr[openSru].blk;
            //gSporInfo->headSru[flushType].headSru  = gMiniSruMgr->ruListInfo[openSru].head;



            // for(int i = 0 ; i < MINI_SRU_POOL_CNT(openSru);i++)
            // {
            //     if(sru > SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT)
            //     {
            //         break;
            //     }
            //     else
            //     {
            //         gSporInfo->headSru[flushType].rbSruList[gSporInfo->headSru[flushType].listCnt++] = sru;
            //         //idx
            //         //D_PRINTF("%d,",sru);
            //         sru = MINI_SRU_NODE_NEXT(sru);
            //     }
            // }
            // gSporInfo->headSru[flushType].rbSruList[gSporInfo->headSru[flushType].listCnt++] = gFtlCurHdr[openSru].blk;

            // D_PRINTF("flushType %d: cnt %d = [",flushType,gSporInfo->headSru[flushType].listCnt);
            // for(int i = 0 ; i < gSporInfo->headSru[flushType].listCnt ; i++)
            // {
            //     D_PRINTF("%d ,",gSporInfo->headSru[flushType].rbSruList[i]);
            // }
            // D_PRINTF("]\n");
        //}
        if(trigger >= 3)//finfo 3 5 4 3 -> issue & check L2P
        {
            #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
            SsLogSys_LogMask(idx);
            #endif
        }
        gSporInfo->lastLogCnt[idx] = (*gFtlLogInfo[idx].pLogCnt);
    }
    MEM_COPY(&gSporInfo->pLogInfo[0],&gFtlLogInfo[0],sizeof(FtlLogInfo_t) * FTL_LOG_GROUP_CNT);
    SsLogMaster_TriggerSporCmd(trigger);


    Debug_Log(cLogFtl, cLogDebug, ("[SLOG]===================   Trigger Spor===================  \n"));
}
//---------------------------------------------------------
// Function type 7. SsLog Update Log functions
//---------------------------------------------------------
void FTL_LogMask(FtlLog_t* pLog , uint8_t type , uint32_t destSru)
{
    if(type)
    {
        pLog->fragId = (1 << (32 - FTL_ENTRY_COUNT_BIT)) - 1;
    }
    if(type == 0)
    {
        pLog-> offset = destSru;
    }
    if(pLog->pbaCnt != 1 && type == 0)
    {
        ASSERT(0);
    }
    pLog->all32  = DWORD_MASK;
    pLog->all    = BYTE_MASK;
}
void FTL_UpdateAcrLog(uint32_t fragId, uint32_t offset, uint32_t newPba, uint8_t msbPba , uint8_t bufIdx , uint8_t taaIdx)
{
    FtlLogInfo_t*     pLogInfo;
    FtlLogFlushJob_t* pLogJob;
    FtlLogAcr_t*      pLogAcr;
    uint32_t      groupIdx             = FTL_GET_LOG_GROUP(fragId);
    uint32_t      logIdx;

    #if FTL_SPOR_SPLIT_1024_2_CORE == (TRUE)
    groupIdx = (fragId >= 1024)? 1 : 0;
    #endif

    pLogAcr       = &gFtlLogAcrInfo[bufIdx].logAcr[taaIdx];
    pLogInfo      = &gFtlLogInfo[groupIdx];
    pLogJob       = &gLogQueueMgr.logJob[pLogInfo->jobIdx];


    pLogAcr->logIdx  = (*pLogInfo->pLogCnt) + pLogInfo->dtcmIdx;
    pLogAcr->jobIdx  = pLogInfo->jobIdx;
    pLogAcr->groupId = groupIdx;

    //gFtlLogAcrInfo[bufIdx].issueCnt++;
    pLogJob->acrIssueCnt++;

    FTL_UPD_4T8T_ACRLOG(fragId, FTL_LOG_TYPE_UPDATE, offset, newPba, 1);
}
// uint32_t gAcrDDRMackCnt   = 0;
// uint32_t gAcrDTCMCnt      = 0;
// uint32_t gAcrFLUSHMackCnt = 0;
void FTL_MaskUnmatchAcrLog(uint8_t bufIdx , uint8_t taaIdx , uint32_t destSru)
{
    FtlLogFlushJob_t* pLogJob;
    FtlLogInfo_t*     pLogInfo;
    FtlLogAcr_t*      pLogAcr;
    uint32_t      logIdx;

    pLogAcr         = &gFtlLogAcrInfo[bufIdx].logAcr[taaIdx];
    pLogInfo        = &gFtlLogInfo[pLogAcr->groupId];
    pLogJob         = &gLogQueueMgr.logJob[pLogAcr->jobIdx];
    logIdx          = pLogAcr->logIdx;

    //acrLog in DRAM current log buffer or in flush buffer
    if(logIdx < (*pLogInfo->pLogCnt) || pLogAcr->jobIdx != pLogInfo->jobIdx)
    {
        //gAcrDDRMackCnt++;
        //D_PRINTF("[ACR ][LOG] Mark DRAM log ss = %d cnt %d SRU|%X\n",pLogJob->ssIdx,gAcrDDRMackCnt,destSru);
        //SsLog_DumpLog(logIdx, &pLogJob->pLog[logIdx] );
        FTL_LogMask(&pLogJob->pLog[logIdx],0 , destSru);
    }
    //acrLog in DRCM BUFFER
    else if(pLogAcr->jobIdx == pLogInfo->jobIdx && logIdx >= (*pLogInfo->pLogCnt)&& logIdx < (pLogInfo->dtcmIdx + (*pLogInfo->pLogCnt)))
    {

        uint32_t dtcmOffset = logIdx - (*pLogInfo->pLogCnt);
        //gAcrDTCMCnt++;
        //D_PRINTF("[ACR ][LOG] Mark DTCM log ss = %d dtcm Idx %d cnt %d SRU|%X\n"
        //,pLogJob->ssIdx , dtcmOffset ,gAcrDTCMCnt , destSru);
        //SsLog_DumpLog(logIdx, &pLogInfo->dtcmLog[dtcmOffset]);
        FTL_LogMask(&pLogInfo->dtcmLog[dtcmOffset],0 , destSru);
    }
    else
    {
         D_PRINTF("[ACR ][LOG] Mark DRAM logIdx %d %d jobIdx %d %d\n",logIdx,(*pLogInfo->pLogCnt),pLogAcr->jobIdx , pLogInfo->dtcmIdx);
        ASSERT(0);
    }

}
void FTL_AcrLogDone(uint8_t bufIdx , uint8_t taaIdx)
{
    //++gFtlLogAcrInfo[bufIdx].doneCnt;
    FtlLogFlushJob_t* pLogJob;
    FtlLogAcr_t*      pLogAcr;

    pLogAcr         = &gFtlLogAcrInfo[bufIdx].logAcr[taaIdx];
    pLogJob         = &gLogQueueMgr.logJob[pLogAcr->jobIdx];

    pLogJob->acrDoneCnt++;
    // if(++gFtlLogAcrInfo[bufIdx].doneCnt == gFtlLogAcrInfo[bufIdx].issueCnt)
    // {
    //     gFtlLogAcrInfo[bufIdx].issueCnt = gFtlLogAcrInfo[bufIdx].doneCnt = 0;
    //     pLogJob->acrLock = FALSE;
    // }
}
//-----------------------------------------------------------------------------
/**
    Update Ftl Log

    @param[in]  fragId    update fragment's Id.
    @param[in]  queueType log type is update ,trim or queue pop/push.  reference to enum FTL_LOG_MAX
    @param[in]  offset    0~ 8192 fragmnet offset for update,trim log type.
    @param[in]  all32     log update data. if logType = trim it's mean trim size. if log type = update it's will assign logLsbPba else it's assgined Fraglink
    @param[in]  pbaCnt    0~32   update pba cnt. it's used only for pba update type
    @param[in]  ce        update pba ce.it's used only for pba update type
**/
//-----------------------------------------------------------------------------
void FTL_UpdateLog(uint32_t fragId , uint8_t queueType , uint32_t offset, uint32_t all32, uint8_t pbaCnt , uint8_t frag , uint8_t acrLog)
{
    // Test Mask , Runtime will assert with no flush log.
    //uint32_t logIdx = gFtlLogInfo.dtcmIdx;

    FtlLog_t      log;

    uint32_t      dramlogIdx ,groupIdx             = FTL_GET_LOG_GROUP(fragId);
    uint32_t      dtcmIdx;

    #if FTL_SPOR_SPLIT_1024_2_CORE == (TRUE)
    groupIdx = (fragId >= 1024)? 1 : 0;
    #endif
    FtlLogInfo_t* pLogInfo             = &gFtlLogInfo[groupIdx];
    if (gStopUpdateLog)
    {
        D_PRINTF("[SLOG]Warning! fragId|%d q|%d offset|%d all32|%8X pbaCnt|%d clust|%d acrLog |%d stop|%d\n" , fragId ,queueType,offset ,all32 ,pbaCnt , frag ,acrLog, gStopUpdateLog);
        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(60)  ,fragId,queueType,offset ,all32 , pbaCnt);
        FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_ASSERT_LOG(60)  , frag ,acrLog, gStopUpdateLog);

        gStopUpdateLog = 0;
    }
    if (fragId >= SPOR_FRAG_COUNT || offset >= FTL_ENTRY_COUNT || pbaCnt > 32 || frag > 4)
    {
        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(50)  ,fragId,queueType,offset ,all32 , pbaCnt);
        FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_ASSERT_LOG(50)  , frag ,acrLog, gStopUpdateLog);
        D_PRINTF("[SLOG] fragId|%d q|%d offset|%d all32|%8X pbaCnt|%d clust|%d acrLog |%d stop|%d\n" , fragId ,queueType,offset ,all32 ,pbaCnt , frag ,acrLog, gStopUpdateLog);
        ASSERT(0);
    }
    log.fragId   = fragId;
    log.offset   = offset;
    log.all32    = all32;

    if (queueType == FTL_LOG_TYPE_UPDATE)
    {
        log.pbaCnt  = pbaCnt;
        log.hsbPage = frag;
        log.acrLog  = acrLog;
    }
    else if (queueType < FTL_LOG_MAX)
    {
        log.queueType = queueType;
        log.zero      = 0;
        if(queueType == FTL_LOG_TYPE_TRIM || queueType == FTL_LOG_TYPE_UNC)
        {
            if(log.all32 == 0 ) ASSERT(0);
        }

    }
    else
    {
        Debug_Log( cLogFtl,cLogError, ("Invalid queueType %d\n",queueType));
        ASSERT(0);
    }
    //pLogInfo->pLog[*pLogInfo->pLogCnt] = log;//DDR COPY

    dtcmIdx = pLogInfo->dtcmIdx;
    pLogInfo->dtcmLog[dtcmIdx] = log;
    if (++dtcmIdx >= FTL_LOG_DTCM_COUNT || ((*pLogInfo->pLogCnt) + dtcmIdx >= FTL_LOG_COUNT))
    {
        if ((*pLogInfo->pLogCnt)>= FTL_LOG_COUNT || (*pLogInfo->pLogCnt) + dtcmIdx > FTL_LOG_COUNT)
        {
            Debug_Log(cLogFtl, cLogError, ("[FTL ] logCnt %d dtcmIdx %d\n" , *pLogInfo->pLogCnt ,dtcmIdx ));
            ASSERT(0);
        }
        dramlogIdx = (*pLogInfo->pLogCnt);
        MEM_COPY(&pLogInfo->pLog[dramlogIdx] , pLogInfo->dtcmLog , sizeof(FtlLog_t) * dtcmIdx);
        (*pLogInfo->pLogCnt) += dtcmIdx;
        dtcmIdx = 0;

        if ((*pLogInfo->pLogCnt)>= FTL_LOG_COUNT)
        {
            SsLogQueue_LogFlush(pLogInfo);
        }
    }
    pLogInfo->dtcmIdx = dtcmIdx;
}

//---------------SSlog PaaAddr Rebuild -----------------------------------
DRAM_CODE void SsLogError_Init(FtlLogErrorTable_t* pSsLogTable)
{
    pSsLogTable->queueInfo.cnt = pSsLogTable->queueInfo.head = pSsLogTable->queueInfo.tail = 0;
    for(uint32_t i = 0; i < SSLOG_WRTIE_ERROR_MAX; i++)
    {
        pSsLogTable->ssLogKey[i].pool   = 0;
        pSsLogTable->ssLogKey[i].paaIdx   = 0;
        pSsLogTable->ssLogRemapPaa[i].all = FTL_UNMAP;
        pSsLogTable->ssLogErrorPaa[i].all = FTL_UNMAP;
    }
}
DRAM_CODE void SsLogError_Sys(FtlLogErrorTable_t* pSsLogTable ,uint8_t read)
{

    if(read)
    {
        MEM_COPY(pSsLogTable , &SYSINFO->d.FtlData.d.sysFtlLogErrorTable, (sizeof(FtlLogErrorTable_t)));
        D_PRINTF("[SLOG][ERROR] load errcnt| %d \n" , pSsLogTable->queueInfo.cnt);
    }
    else
    {
        MEM_COPY(&SYSINFO->d.FtlData.d.sysFtlLogErrorTable ,  pSsLogTable, (sizeof(FtlLogErrorTable_t)));
        D_PRINTF("[SLOG][ERROR] save errcnt| %d \n" , SYSINFO->d.FtlData.d.sysFtlLogErrorTable.queueInfo.cnt);
    }
}
DRAM_CODE uint8_t SsLogError_IsErrorPaa(FtlLogErrorTable_t* pSsLogTable ,uint32_t ssLogIdx ,uint16_t pool, Paa_t paa , Paa_t* pRemapPaa)
{
    uint32_t i   = pSsLogTable->queueInfo.head;
    uint32_t cnt = pSsLogTable->queueInfo.cnt;
    while(cnt--)
    {
        if (pSsLogTable->ssLogKey[i].paaIdx == ssLogIdx &&
            pSsLogTable->ssLogKey[i].pool == pool &&
        paa.b.block == pSsLogTable->ssLogErrorPaa[i].b.block &&
        paa.b.page == pSsLogTable->ssLogErrorPaa[i].b.page)
        {
            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(2) ,ssLogIdx, paa.all,paa.b.block, paa.b.page);
            D_PRINTF("[SLOG][ERROR] Find write error in ssIdx |%d Paa 0x%8X mru|0x%2X pg |%d\n" ,
            ssLogIdx, paa.all , paa.b.block , paa.b.page);
            (*pRemapPaa).all =  pSsLogTable->ssLogRemapPaa[i].all;
            return TRUE;
        }
        if(++i >= SSLOG_WRTIE_ERROR_MAX)  i = 0;
        if(i == pSsLogTable->queueInfo.tail) break;
    }
    return FALSE;
}
DRAM_CODE uint8_t SsLogError_IsErrorPrevPaa(FtlLogErrorTable_t* pSsLogTable ,uint32_t ssLogIdx ,uint16_t pool, Paa_t paa , Paa_t* pRemapPaa)
{
    uint32_t i   = pSsLogTable->queueInfo.head;
    uint32_t cnt = pSsLogTable->queueInfo.cnt;
    while(cnt--)
    {
        if (pSsLogTable->ssLogKey[i].pool == pool &&
        paa.b.block == pSsLogTable->ssLogErrorPaa[i].b.block &&
        paa.b.ch == pSsLogTable->ssLogErrorPaa[i].b.ch &&
        paa.b.ce == pSsLogTable->ssLogErrorPaa[i].b.ce &&
        paa.b.lun == pSsLogTable->ssLogErrorPaa[i].b.lun &&
        paa.b.page <= pSsLogTable->ssLogErrorPaa[i].b.page)
        {
            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ERROR_LOG(2) ,ssLogIdx, paa.all,paa.b.block, paa.b.page);
            D_PRINTF("[SLOG][ERROR] Find bad pu & ru but  current page %d <= error Page %d  still read in ssIdx |%d Paa 0x%8X mru|0x%2X pg |%d\n" ,
            paa.b.page , pSsLogTable->ssLogErrorPaa[i].b.page,ssLogIdx, paa.all , paa.b.block , paa.b.page);
            (*pRemapPaa).all =  pSsLogTable->ssLogRemapPaa[i].all;
            return TRUE;
        }
        if(++i >= SSLOG_WRTIE_ERROR_MAX)  i = 0;
        if(i == pSsLogTable->queueInfo.tail) break;
    }
    return FALSE;
}
DRAM_CODE uint8_t SsLogError_IsErrorRemapPaa(FtlLogErrorTable_t* pSsLogTable , Paa_t paa)
{
    ;
    uint32_t i   = pSsLogTable->queueInfo.head;
    uint32_t cnt = pSsLogTable->queueInfo.cnt;
    while(cnt--)
    {

        if (paa.b.block == pSsLogTable->ssLogRemapPaa[i].b.block &&
            paa.b.page == pSsLogTable->ssLogRemapPaa[i].b.page &&
            paa.b.ch == pSsLogTable->ssLogRemapPaa[i].b.ch &&
            paa.b.ce == pSsLogTable->ssLogRemapPaa[i].b.ce &&
            paa.b.lun == pSsLogTable->ssLogRemapPaa[i].b.lun
            )
        {
            FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_ERROR_LOG(1) , paa.all,paa.b.block, paa.b.page);
            D_PRINTF("[SLOG][ERROR] Find write remap Paa 0x%8X mru|0x%2X pg |%d\n" ,paa.all , paa.b.block , paa.b.page);
            return TRUE;
        }
        if(++i >= SSLOG_WRTIE_ERROR_MAX)  i = 0;
        if(i == pSsLogTable->queueInfo.tail) break;
    }
    return FALSE;
}
//----------------------------------------------------------------
DRAM_CODE void SsLogError_DumpErrorQueue(FtlLogErrorTable_t* pSsLogTable)
{
    uint32_t i   = pSsLogTable->queueInfo.head;
    uint32_t cnt = pSsLogTable->queueInfo.cnt;
    D_PRINTF("[SLOG][ERROR] H|%d|T|%d C|%d\n" , pSsLogTable->queueInfo.head , pSsLogTable->queueInfo.tail , pSsLogTable->queueInfo.cnt);

    for(uint32_t i = 0; i < SSLOG_WRTIE_ERROR_MAX; i++)
    {
        Paa_t paa    = pSsLogTable->ssLogErrorPaa[i];
        uint32_t pu1 = LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch);
        uint32_t ru1 = paa.b.block;
        uint32_t pg1 = paa.b.page;

        paa          = pSsLogTable->ssLogRemapPaa[i];
        uint32_t pu2 = LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch);
        uint32_t ru2 = paa.b.block;
        uint32_t pg2 = paa.b.page;
        D_PRINTF("[SLOG][ERROR] idx|%d paaIdx|%4d pool |%d paa err|0x%8X RU.PU.PG|%2X.%d.%4d rmp|0x%8X RU.PU.PG|%2X.%d.%4d\n"
         , i ,pSsLogTable->ssLogKey[i].paaIdx ,pSsLogTable->ssLogKey[i].pool
         , pSsLogTable->ssLogErrorPaa[i].all,ru1,pu1,pg1
         , pSsLogTable->ssLogRemapPaa[i].all,ru2,pu2,pg2);
    }


        //if(++i >= SSLOG_WRTIE_ERROR_MAX)  i = 0;
        //if(i == pSsLogTable->queueInfo.tail) break;
    //}
}
DRAM_CODE uint8_t SsLogError_IsFull()
{
    return gLogErrorTable.queueInfo.cnt >= 5;//== SSLOG_WRTIE_ERROR_MAX;
}
DRAM_CODE void SsLogError_PushErrorQueue(FtlLogErrorTable_t* pSsLogTable,uint32_t ssLogIdx ,uint16_t pool, Paa_t errorPaa ,Paa_t remapPaa)
{
    uint32_t offset;

    if(pSsLogTable->queueInfo.cnt >= SSLOG_WRTIE_ERROR_MAX)
    {
        Debug_Log(cLogFtl ,cLogError , ("[FTL][LOG] Push Queue Failed! cnt is fill up %d\n",pSsLogTable->queueInfo.cnt));
        smReadOnly = TRUE;
        return;// ASSERT(FALSE);
    }

    offset = pSsLogTable->queueInfo.tail;
    pSsLogTable->ssLogKey[offset].pool     = pool;
    pSsLogTable->ssLogKey[offset].paaIdx   = ssLogIdx;
    pSsLogTable->ssLogErrorPaa[offset].all = errorPaa.all;
    pSsLogTable->ssLogRemapPaa[offset].all = remapPaa.all;
    pSsLogTable->queueInfo.cnt++;
    //D_PRINTF("[SLOG][ERROR] Insert %d Cnt %d\n" ,offset,pSsLogTable->queueInfo.cnt);
    if(++pSsLogTable->queueInfo.tail >= SSLOG_WRTIE_ERROR_MAX)  pSsLogTable->queueInfo.tail = 0;
}
DRAM_CODE void SsLogError_PopErrorQueue(FtlLogErrorTable_t* pSsLogTable)
{
    uint32_t offset;

    offset =  pSsLogTable->queueInfo.head;

    if(pSsLogTable->queueInfo.cnt == 0)
    {
        ASSERT(FALSE);
    }
    //logJobIdx  = gLogQueueMgr.table[offset]; //get fragment Id from Ftl table queue
    pSsLogTable->ssLogKey[offset].paaIdx   = 0;
    pSsLogTable->ssLogKey[offset].pool     = 0;
    pSsLogTable->ssLogRemapPaa[offset].all = FTL_UNMAP;
    pSsLogTable->ssLogErrorPaa[offset].all = FTL_UNMAP;

    pSsLogTable->queueInfo.cnt--;
    if(++pSsLogTable->queueInfo.head >= SSLOG_WRTIE_ERROR_MAX)  pSsLogTable->queueInfo.head = 0;

    //return logJobIdx;
}
DRAM_CODE uint32_t SsLogError_TopErrorQueue(FtlLogErrorTable_t* pSsLogTable)
{
    uint32_t offset;

    offset =  pSsLogTable->queueInfo.head;

    if(pSsLogTable->queueInfo.cnt == 0)
    {
        ASSERT(FALSE);
    }
    return offset;
}
DRAM_CODE void SsLogError_ReleaseErrorQueue(FtlLogErrorTable_t* pSsLogTable ,uint32_t miniSru)
{
    if(pSsLogTable->queueInfo.cnt > 0)
    {
        uint32_t cnt = pSsLogTable->queueInfo.cnt;
        while(cnt--)
        {
            uint32_t offset = SsLogError_TopErrorQueue(pSsLogTable);
            uint32_t paaIdx = pSsLogTable->ssLogKey[offset].paaIdx;
            uint16_t pool   = pSsLogTable->ssLogKey[offset].pool;
            Paa_t    rmpPaa = pSsLogTable->ssLogRemapPaa[offset];
            Paa_t    paa    = pSsLogTable->ssLogErrorPaa[offset];

            SsLogError_PopErrorQueue(pSsLogTable);

            if(paa.b.block == miniSru)
            {
                uint16_t miniPu = LEH_TO_DIE(paa.b.lun,paa.b.ce,paa.b.ch);
                uint16_t pu     = MINIRU_TO_DIE(miniSru , miniPu);
                uint16_t sru    = MINIRU_TO_SRU(miniSru);
                FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_ERROR_LOG(0) , offset, pSsLogTable->queueInfo.cnt-1, miniSru);
                D_PRINTF("[SLOG][ERROR] Release %d cnt %d miniSru |0x%4X sru|0x%4x minipu %2d pu|%2d pg|%d\n"
                ,offset,pSsLogTable->queueInfo.cnt-1, miniSru,sru,miniPu ,pu , paa.b.page);

                #if(FTL_SPOR_WRITE_FAILED_INGORE == TRUE)
                FTL_SetBadBlock(sru, pu, cReqMediaWriteSlc);
                #endif
            }
            else
            {
                SsLogError_PushErrorQueue(pSsLogTable ,  paaIdx , pool , paa , rmpPaa);
            }
        }
    }
}
//---------------------------------------------------------
// Function type 6. SsLog Debug
//---------------------------------------------------------


 #if (FTL_SPOR_DEBUG == TRUE)
DRAM_CODE void SsLogDbg_ProcDmaL2PCopy(uint32_t _idx ,uint32_t groupIdx)
{
    //-------------_Copy L2P----------
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);
    //uint64_t idx      = (uint64_t)_idx;
    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {
        uint32_t startFragId  = groupIdx * SPOR_GROUP_L2P_COUNT;
        uint64_t fromAddr     = FTL_FRAG_ADDR(startFragId);
        uint64_t toAddr       = gFtlFragStartAddr + DEBUG_SPOR_START_ADDR + ((uint64_t)groupIdx * FTL_DMA_COPY_FRAGMENT_CNT) * sizeof(FtlFrag_t);

        D_PRINTF("Start %d to %d (%d) Addr |%2X.%8X\n" , startFragId , startFragId + FTL_DMA_COPY_FRAGMENT_CNT , FTL_DMA_COPY_FRAGMENT_CNT , FTL_DUMP64(toAddr));
        if (!XOR_CQ_FREE_FASTPEEK() || !HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {
            while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
        }
        HalXor_ProcReq(cXorPatternFillCmd, 0, 0, toAddr, sizeof(FtlFrag_t), FTL_DMA_COPY_FRAGMENT_CNT, 0, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);

        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
        D_PRINTF("Clear Done\n");
        FTL_IssueHalXorJob(cXorCopyCmd, fromAddr, toAddr, sizeof(FtlFrag_t), FTL_DMA_COPY_FRAGMENT_CNT, 0, Lut_ProcXorCb);  //PBA_Low
        D_PRINTF("Completed\n");
    }
    //Copy Link-----------

    MEM_COPY(gDbgSporMgr.dgLink, gFtlLink, FTL_LINK_SIZE);

}
#endif
////DBINFO 9 0 0 {debug} }or FINFO 3 5 4{debug}
// DRAM_CODE void SsLog_Trigger(uint32_t* param)
// {
//     #if (FTL_SPOR_DEBUG == TRUE)
//     MEM_COPY(gDbgSporMgr.dgTable, gFtlTable, FTL_TABLE_SIZE);
//     #endif
//     //D_PRINTF("SsLog POR read Ss l2pIdx|%d SsIdx |%d\n" , gLogRbBuffer.rbL2pIdx ,gLogRbBuffer.rbSsIdx );

//     SsLogMaster_TriggerSpor(param[3]);
// }

// void SsLog_RebuildLastLog()
// {
//     if(gLogRbBuffer.rbTable)
//     {

//         D_PRINTF("[SLOG] reset Table\n");
//         MEM_SET(gFtlTable, 0xFF, FTL_TABLE_SIZE);
//         MEM_CLR(&gFtlQueueInfo,sizeof(FtlQueueInfo_t)*FTL_ROOT_TABLE_POOL);
//         SsLog_FragmentRebuildTable(0,4096);
//     }
//     #if (FTL_SPOR_DEBUG == TRUE)
//     if(gDbgSporMgr.checkMode) SsLog_DbgProcDmaL2PCmp(2048 , 1);
//     #endif
// }
DRAM_CODE void SsLogDbg_DumpLastSsLog(uint32_t groupIdx)
{
    uint32_t l2pIdx , ssIdx;
    l2pIdx   = (gFtlLogInfo[groupIdx].l2pIdx == 0)? FTL_MAX_L2P_COUNT - 1 : gFtlLogInfo[groupIdx].l2pIdx - 1;
    ssIdx    = gFtlLogInfo[groupIdx].ssIdx;

    uint32_t poolList[2] = {MINIRU_STATE_SS_L2P +groupIdx,MINIRU_STATE_SS_LOG +groupIdx};

    for(int k = 0 ; k < 2;k++)
    {
        uint32_t pool = poolList[k];
        uint32_t sru = MINI_SRU_POOL_HEAD(pool);
        D_PRINTF("pool %d: cnt %d = [",pool,MINI_SRU_POOL_CNT(pool));
        for(int i = 0 ; i < MINI_SRU_POOL_CNT(pool);i++)
        {
            if(sru > SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT)
            {
                break;
            }
            else
            {
                D_PRINTF("%d,",sru);
                sru = MINI_SRU_NODE_NEXT(sru);
            }
        }
        D_PRINTF("]\n");
    }
    D_PRINTF("[SPOR] current:grp|%d rbl2pIdx|%d rbSsIdx |%d\n",groupIdx , l2pIdx ,ssIdx);
}
DRAM_CODE void FTL_DumpSporInfo(uint32_t* param)
{
    uint32_t rbL2pIdx   = (gFtlLogInfo[param[3]].l2pIdx == 0)? FTL_MAX_L2P_COUNT - 1 : gFtlLogInfo[param[3]].l2pIdx - 1;
    uint32_t rbSsIdx    = gFtlLogInfo[param[3]].ssIdx;
    uint32_t totalSsLogFlushCnt = gFtlLogInfo[param[3]].totalSsLogFlushCnt;
    FtlSsLogFlushInfo_t* pInfo      = &gFtlLogInfo[param[3]].ssLogInfo[param[4]];
    // uint32_t ssCnt = (param[2
    uint32_t ssIdx = 0 ;

    for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Ftl] T|%1d B|%4X Wl|%3d D|%3d Pl|%1d\n", type,
            gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));
    }

    Debug_Log( cLogFtl,cLogInfo, ("[SPOR] l2pIdx %d ssIdx %d cnt %d\n" , rbL2pIdx , rbSsIdx , totalSsLogFlushCnt));
    if(param[5] == 0)
    {
        for(ssIdx = 0 ; ssIdx < totalSsLogFlushCnt ; ssIdx++)
        {
            for(uint32_t rbFlushIdx = 0 ; rbFlushIdx < pInfo->MAX_FLUSH_TIME;rbFlushIdx++)
            {
                uint32_t paaIdx = FTL_SSLOG_PBAIDX(ssIdx , rbFlushIdx , pInfo->MAX_FLUSH_TIME);
                Paa_t* paa      = &pInfo->pbaAddr[paaIdx];
                D_PRINTF("[SLOG]ssIdx| %d paaIdx %d PBA:|ch.ce.lun:%d.%d.%d page:%4d ru:%4d  paa:%8X addr: 0X%8X\n",ssIdx
                ,paaIdx,paa->b.ch,paa->b.ce,paa->b.lun,paa->b.page,paa->b.block, paa->all , &pInfo->pbaAddr[paaIdx]);

                FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(30) , ssIdx ,paaIdx, paa->b.ch ,paa->b.ce ,paa->b.lun);
                FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ASSERT_LOG(30) , paa->b.page ,paa->b.block, paa->all  , (uint32_t)&pInfo->pbaAddr[paaIdx]);

            }
        }
    }
    else
    {
        for(ssIdx = 0 ; ssIdx < param[5] ; ssIdx++)
        {
            for(uint32_t rbFlushIdx = 0 ; rbFlushIdx < pInfo->MAX_FLUSH_TIME;rbFlushIdx++)
            {
                uint32_t paaIdx = FTL_SSLOG_PBAIDX(ssIdx , rbFlushIdx , pInfo->MAX_FLUSH_TIME);
                Paa_t* paa      = &pInfo->pbaAddr[paaIdx];
                D_PRINTF("[SLOG]ssIdx| %d paaIdx %d PBA:|ch.ce.lun:%d.%d.%d page:%4d ru:%4d  paa:%8X addr: 0X%8X\n",ssIdx
                ,paaIdx,paa->b.ch,paa->b.ce,paa->b.lun,paa->b.page,paa->b.block, paa->all , &pInfo->pbaAddr[paaIdx]);
            }
        }
    }

    //D_PRINTF("[MINI] eraseCnt  %d eraseHead 0x%8X\n",gMiniSruMgr->eraseMiniSruCnt,gMiniSruMgr->eraseHead);

    //CSTR poolMiniStr[MINIRU_STATE_MAX] = {"FREE", "LOG ", "SS  ", "CE  ", "ROOT", "DEF "};
    for(int pool = MINIRU_STATE_FREE; pool < MINIRU_STATE_MAX; pool++)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Pool | %d H|0x%4x T|0x%4x C|%4d\n"
        , pool
        , MINI_SRU_POOL_HEAD(pool)
        , MINI_SRU_POOL_TAIL(pool)
        , MINI_SRU_POOL_CNT(pool)));
    }
    D_PRINTF("miniSru\n");
    for(int ruId = 0; ruId < MINI_TOTAL_CNT; ruId++)
    {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4x-->0x%4x ST|%1d cnt|0x%4x \n"
            , ruId
            , MINI_SRU_NODE_NEXT(ruId)
            , MINI_SRU_NODE_ST(ruId)
            , MINI_SRU_NODE_EC(ruId)
            ));
    }
}
DRAM_CODE void SsLog_MonCmdTrigger(uint32_t* param)
{
    FtlLog_t* pLog;
    uint32_t cnt = param[3];
    if(cnt == 0) cnt = 32;
    if(param[2] == 0)//FINFO 3 5 0 {ssIdx} {type} {grpIdx}
    {
        //Lut_SsLogRebuildLastLog();
    }
    else if(param[2] == 1)//FINFO 3 5 1 {group} {type} {level}
    {
        FTL_DumpSporInfo(param);
    }
    else if(param[2] == 2)//SPOR SS FINFO 3 5 2 table Rebuild
    {
        #if (FTL_SPOR_DEBUG == TRUE)
        MEM_COPY(gDbgSporMgr.dgLink, gFtlLink, FTL_LINK_SIZE);

        D_PRINTF("BEFORE CLEAR TABLE\n");
        SsLog_DbgLinkTableCmp(gFtlLink , gDbgSporMgr.dgLink,1024, 0);
        MEM_SET(gFtlTable, 0xFF, FTL_TABLE_SIZE);
        MEM_CLR(&gFtlQueueInfo,sizeof(FtlQueueInfo_t)*FTL_ROOT_TABLE_POOL);

        D_PRINTF("BEFORE RB\n");
        SsLog_DbgLinkTableCmp(gFtlLink , gDbgSporMgr.dgLink ,1024, 0);

        SsLog_FragmentRebuildTable(0,1024);

        D_PRINTF("AFTER RB\n");
        SsLog_DbgLinkTableCmp(gFtlLink , gDbgSporMgr.dgLink ,1024, 0);
        #endif
    }
    else if(param[2] == 3 || param[2] == 4)//SPOR SS FINFO 3 5 4 ssLog Rebuild
    {
        //SsLog_Trigger(param);
    }
    else if(param[2] == 5)//FINFO 3 5 5 {grpIdx} dump current spor l2pIdx & SsIdx
    {
        SsLogDbg_DumpLastSsLog(param[3]);
    }
    else if(param[2] == 6)//FINFO 3 5 6
    {
        gDbgSporMgr.dgPrint = param[3];
        D_PRINTF("dgPrint %d\n",gDbgSporMgr.dgPrint);
    }
    else//finfo 3 5 6 {fragId}
    {
        // uint32_t kk = 0;
        // uint32_t prePa3[3] = {0,1,2};
        // FTL_DumpInfo(&prePa3[0]);
        // FTL_ProcDma(FTL_DMA_OP_PAGE_LOG , param[3] , 0 , 8192 , (FtlDmaAlloc_t)kk , 0);
        // prePa3[2] = 0;
        // FTL_DumpInfo(&prePa3[0]);
    }

}
// DRAM_CODE void SsLog_DumpAllLog(uint32_t cmd ,uint32_t sruOrFragid)
// {
//     uint8_t              showAll = FALSE;
//     FtlSsLogFlushInfo_t* pInfo;
//     Paa_t                paa;
//     uint32_t             paaIdx,startSsIdx  , openSruType , miniSruPool , flushType;
//     uint32_t             cMini_Ru_Per_PU = MINISRU_PER_PU;

//     for (uint8_t idx = 0 ; idx < FTL_LOG_GROUP_CNT ; idx++)
//     {
//         startSsIdx     = (gFtlLogInfo[idx].totalSsLogFlushCnt == FTL_MAX_SS_COUNT)? gFtlLogInfo[idx].ssIdx : 0;
//         pInfo          = &gFtlLogInfo[idx].ssLogInfo[FTL_SPOR_PHASE_LOG];
//         paaIdx         = FTL_SSLOG_PBAIDX(startSsIdx,0,pInfo->MAX_FLUSH_TIME);
//         showAll        = FALSE;
//         Debug_Log(cLogFtl ,cLogInfo ,("[SLOG][SHOW] start grp|%d paaIdx %d ssIdx %d cnt %d\n",idx, paaIdx , startSsIdx , gFtlLogInfo[idx].totalSsLogFlushCnt));

//         for(uint32_t readIdx = 0; readIdx <  gFtlLogInfo[idx].totalSsLogFlushCnt * pInfo->MAX_FLUSH_TIME ; readIdx++)
//         {
//             paa = pInfo->pbaAddr[paaIdx];
//             if (paa.b.page % 200 == 0 && paa.b.ch == 0 && paa.b.ce == 0 && paa.b.lun == 0)   Debug_Log(cLogFtl ,cLogInfo ,("[SLOG][SHOW] PaaAddr idx:%d PBA:ans|ch.ce.lun:%d.%d.%d page:%4d ru:0x%2X  paa:%8X\n ",paaIdx,paa.b.ch,paa.b.ce,paa.b.lun,paa.b.page,paa.b.block, paa.all));

//             for(uint32_t pl = 0 ; pl < FTL_PLANE_NUM ; pl++)
//             {
//                 paa.b.plane     = pl;
//                 uint64_t target =  ((uint64_t)gLogRbBuffer.logBuffer) + pl * FTL_READ_SIZE;

//                 SsLog_ReadNandJob(paa, target , flushType, BE_REQ_SSLOG_READ);
//                 gLogRbBuffer.rbReadDoneCnt = 0;

//                 while(gLogRbBuffer.rbReadDoneCnt == 0)
//                 {
//                     FtlSpor_ProcMediaReq();
//                     FtlSpor_ProcMediaDone();

//                 }
//             }
//             //======== dump Log Mode ==========
//             Debug_Log(cLogFtl, cLogInfo, ("[SPOR]  %d %dn" ,readIdx , paaIdx ));
//             for(uint32_t j = 0 ; j < FTL_LOG_COUNT ; j++)
//             {
//                 if(cmd == 2 && sruOrFragid == gLogRbBuffer.logBuffer[j].logLsbPba.b.block && gLogRbBuffer.logBuffer[j].pbaCnt > 0) showAll = TRUE;

//                 if((   cmd == 0 && sruOrFragid == gLogRbBuffer.logBuffer[j].fragId)
//                     || (cmd == 1 && sruOrFragid == gLogRbBuffer.logBuffer[j].logLsbPba.b.block)
//                     || (cmd == 2 && showAll))
//                     {
//                         SsLog_DumpLog(j, &gLogRbBuffer.logBuffer[j]);
//                     }
//             }

//             if (++paaIdx == FTL_MAX_SS_COUNT * pInfo->MAX_FLUSH_TIME) paaIdx = 0;
//         }
//     }
// }
// DRAM_CODE void FTL_InsertLogTest(uint32_t *param)
// {
//     //param[2]
//     FtlFragLink_t fraglink;
//     uint32_t      fragId;
//     uint32_t      offset ,lsbPba,msbPba;

//     fragId  = param[2];

//     switch (param[3])
//     {
//         case FTL_LOG_TYPE_LINK://finfo 3 1 {fragId} 0 {fragId} {laa} {nsId}
//         {
//             fraglink.tableId    = param[5];
//             fraglink.tableEntry = param[4] >> FTL_ENTRY_COUNT_BIT;

//             FTL_UPDATE_LINK_LOG(fragId , FTL_LOG_TYPE_LINK , fraglink.all32);
//             break;
//         }
//         case FTL_LOG_TYPE_TRIM:
//         {
//             FTL_UPDATE_TRIM_LOG(fragId, FTL_LOG_TYPE_TRIM,  param[4],1);
//             //FTL_UPDATE_4T8T_LOG(fragId ,  FTL_LOG_TYPE_TRIM ,  param[4],  1,  0);
//             break;
//         }
//         case FTL_LOG_TYPE_UPDATE://finfo 3 1 {fragId} 4  {offset} {pba} {frag} {cnt}
//         {
//             FTL_UPDATE_4T8T_LOG(fragId ,  FTL_LOG_TYPE_UPDATE ,  FTL_GET_2N_MOD(param[4], FTL_ENTRY_COUNT),  param[5],  param[6]);
//             break;
//         }
//         default:
//             break;
//     }
// }
// DRAM_CODE void SsLog_MonCmdInsertLog(uint32_t* param)
// {
//     switch (param[1])
//     {
//         case FTL_RB_LOG_CLEAR: //FINFO 3 0 {idx}
//         {
//             break;
//         }
//         case FTL_RB_LOG_INSERT: //FINFO 3 1 {Log_TYPE} {cnt}
//         {
//             Debug_Log(cLogFtl ,cLogInfo , ("[FTL ] [RB] insert new log\n"));
//             if(param[2] == 7)//FINFO 3 1 7 {cnt} (Randon write insert)
//             {
//                 FtlFragPba4B_t pba;
//                 uint32_t pa[8];
//                 uint32_t fragId  = 0;
//                 uint32_t laa     = 0;
//                 uint32_t offset  = 0;
//                 uint32_t fragCnt = 32;

//                 Debug_Log(cLogFtl ,cLogInfo , ("[FTL ] [RB] insert 16K log\n"));

//                 pba.all32          = 0xC200F008;


//                 for(uint32_t i = 0 ; i < fragCnt ; i++)
//                 {
//                     pa[2] = i;
//                     pa[3] = FTL_LOG_TYPE_LINK;
//                     pa[4] = laa;
//                     pa[5] = 0;

//                     laa+= FTL_ENTRY_COUNT;
//                     fragId++;
//                     FTL_InsertLogTest(&pa[0]);
//                 }
//                 for(uint32_t i = fragCnt ; i < 100; i++)
//                 {
//                     pa[2] = i % fragCnt;
//                     pa[3] = FTL_LOG_TYPE_UPDATE;
//                     //pa[4] = (i / fragCnt) * 4;
//                     //pa[5] = C200F008 + i;
//                     //pa[6] = 2;
//                     //pa[7] = param[3];

//                     FTL_UPDATE_4T8T_LOG(i % fragCnt, FTL_LOG_TYPE_UPDATE,  (i / fragCnt) * 4, pba.all32, param[3]);
//                     //FTL_InsertLogTest(&pa[0]);
//                 }
//             }
//             else if(param[2] == 8)//FINFO 3 1 8 {cnt} (SeqWrite insert)
//             {
//                 uint32_t pa[8];
//                 uint32_t fragId  = 0;
//                 uint32_t laa     = 0;
//                 uint32_t offset  = 0;
//                 uint32_t fragCnt = 256;
//                 uint32_t cnt     = 0;
//                 for(uint32_t i = 0 ; i < fragCnt ; i++)
//                 {
//                     pa[2] = i;
//                     pa[3] = FTL_LOG_TYPE_LINK;
//                     pa[4] = laa;
//                     pa[5] = 0;    // nsid = 0
//                     laa+= FTL_ENTRY_COUNT;
//                     FTL_InsertLogTest(&pa[0]);
//                     cnt++;
//                     for(uint32_t j = 0 ; j < 255 ; j++)
//                     {
//                         pa[2] = i ;
//                         pa[3] = FTL_LOG_TYPE_UPDATE;
//                         pa[4] = j * param[3]; // offset
//                         pa[5] = 0x003300AA + j;
//                         pa[6] = 0;
//                         pa[7] = param[3];
//                         FTL_InsertLogTest(&pa[0]);
//                         cnt++;
//                         if(cnt >=1818)
//                             break;
//                     }
//                     if(cnt >=1818)
//                         break;
//                 }
//             }
//             else
//             {
//                 FTL_InsertLogTest(param);
//             }
//             break;
//         }
//     }
// }
DRAM_CODE void FTL_DumpLogCmd(uint32_t* param)
{
    FtlLog_t* pLog;
    FtlLogInfo_t* pLogInfo;

    uint8_t idx = param[2];
    pLogInfo               = &gFtlLogInfo[idx];

    Debug_Log(cLogFtl ,cLogInfo , ("[FTL] LogInfo current SS|%3d L2P |%3d jobIdx |%d\n",pLogInfo->ssIdx , pLogInfo->l2pIdx , pLogInfo->jobIdx));
    Debug_Log(cLogFtl ,cLogInfo , ("[FTL] logCnt|%d\n" , (*gFtlLogInfo[idx].pLogCnt)));
    for (uint32_t i = 0; i < (*pLogInfo->pLogCnt); i++)
    {
        pLog    = &pLogInfo->pLog[i];
        SsLog_DumpLog(i,pLog);
    }

    Debug_Log(cLogFtl ,cLogInfo , ("[FTL] dtcmlogCnt|%d\n" , (pLogInfo->dtcmIdx)));
    for (uint32_t i = 0; i < (pLogInfo->dtcmIdx); i++)
    {
        pLog    = &pLogInfo->dtcmLog[i];
        SsLog_DumpLog(i,pLog);
    }
}
DRAM_CODE void dumpFtlLogAcr(const FtlLogAcr_t *logAcr, int index)
{
    D_PRINTF("[SLOG][ACR]  FtlLogAcr[%d]: logIdx = %d, jobIdx = %d, groupId = %d\n",
           index, logAcr->logIdx, logAcr->jobIdx, logAcr->groupId);
}

DRAM_CODE void dumpFtlLogAcrInfo(const FtlLogAcrInfo_t *acrInfo)
{
    // D_PRINTF("[SLOG][ACR ]FtlLogAcrInfo: issueCnt = %d, doneCnt = %d\n",
    //        acrInfo->issueCnt, acrInfo->doneCnt);

    for (int i = 0; i < ACR_MAX_TAA_OPERATE_CNT; i++)
    {
        dumpFtlLogAcr(&acrInfo->logAcr[i], i);
    }
    D_PRINTF("==================================\n");
}
DRAM_CODE void FTL_DumpRebuild(uint32_t* param)
{
    switch (param[1])
    {
        case FTL_RB_LOG_CLEAR: //FINFO 3 0 {fragId}
        {
            // SsLogMaster_TriggerSpor(0);
            // gSporInfo->reqState[0]  = FTL_SPOR_REQ_ISSUE;
            // gSporInfo->rbSsGroup[0] = FTL_GET_LOG_GROUP(param[2]);
            // //gSporInfo->issueSporReqCnt = 1;
            // gLogRbBuffer.dbgLogMode = 1;
            // gLogRbBuffer.dbgFragId  = param[2];
            // FtlSpor_SporProc();
            break;
        }
        case FTL_RB_LOG_INSERT: //FINFO 3 1 {Log_TYPE} {cnt}
        {
            //SsLog_MonCmdInsertLog(param);
            break;
        }
        case FTL_RB_LOG_REBUILD_FRAGMENT: //FINFO 3 2 {grpId}
        {
            // for(int i = 0 ; i < 4 ;i++)
            // {
            //     FtlLogInfo_t* pLogInfo = &gFtlLogInfo[i];
            //     D_PRINTF("idx %d ssIdx %d l2pIdx\n",i,pLogInfo->ssIdx , pLogInfo->l2pIdx);
            // }
            // Debug_Log(cLogFtl ,cLogInfo , ("[FTL ] [RB] |Log Rebuild Fragment| Test : cnt|%d\n", *gFtlLogInfo[0].pLogCnt));
            // MEM_COPY(gLogRbBuffer.logBuffer,gFtlLogInfo[0].pLog ,sizeof(FtlLog_t) * FTL_LOG_COUNT);
            // gLogRbBuffer.logCnt = (*gFtlLogInfo[0].pLogCnt);

            // gDbgSporMgr.fragmentRbTag = true;
            //gFuncTrigger = true;
            break;
        }
        case FTL_RB_FRAGMENT_REBUILD_TABLE: //FINFO 3 3 {FragId} {Cnt}
        {
            // Debug_Log(cLogFtl ,cLogInfo , ("[FTL ] [RB] Fragment rebuild table Test from frag %d to frag %d\n",param[2],param[3]-param[2]-1));
            // //ex : FINFO A 3 0 4   |    Rebuild Table from fragId 0 to 3
            // SsLog_FragmentRebuildTable(param[2],param[3]);
            break;
        }
        case FTL_RB_LOG_PP_CHANGE: //FINFO 3 4 {idx}
        {
            break;
        }

        case FTL_RB_READ_SSLOG: //FINFO 3 5 {stage} {sIdx}
        {
            SsLog_MonCmdTrigger(param);
            break;
        }
        case FTL_RB_SLC_RW: //FINFO 3 6 {type} {paa} {opCode}
        {
            //FINFO A C 1 0 1 //flush Log L2P
            //FINFO A C 3 0 1 //flush SS  L2P
            //FINFO A C 1 0 0 //load  Log L2P
            Paa_t paa;
            paa.all = param[3];
            //gDebug  = true;
            gFtlPorInfo.size = 32 * KBYTE;
            gFtlPorInfo.addr = gFtlFragStartAddr;
            // if((param[2] > FTL_SSLOG_NONE) && (param[2] < FTL_MAX_SHUTDOWN_TYPE))
            // {
            //     FTL_FlushAccessTable(param[2], &paa, param[4]);
            // }
            break;
        }
        case FTL_RB_POR_REBUILD: //FINFO 3 7
        {
            gFtlPorInfo.type       = MINIRU_STATE_POR;
            gFtlPorInfo.addr       = gFtlFragStartAddr;
            gFtlPorInfo.size       = sizeof(FtlFrag_t) * FTL_FRAG_COUNT;

            FTL_RebuildTable();
            break;
        }
        case FTL_RB_SHUTDOWN: //FINFO 3 8
        {
            LutMsg_t*  pLutMsg = NULL;
            LutAdminCmdMsg_t* pMsg = (LutAdminCmdMsg_t*)pLutMsg;
            if (LutMsg_FastPeek(FMSG_POOL_FREE))
            {
                pLutMsg = LutMsg_PopHead(FMSG_POOL_FREE);

                pLutMsg->hdr.b.opCode = cLutOpShutDown;
                pMsg->sts.shutdown.stage = cShutDownStage_Ftl;
                gFtlPorInfo.type = MINIRU_STATE_POR;
                gFtlPorInfo.addr = gFtlFragStartAddr;
                gFtlPorInfo.size = sizeof(FtlFrag_t) * FTL_FRAG_COUNT;

                LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pLutMsg);
            }
            else
            {
                //Debug_Log(cLogFtl, cLogDebug, ("[FTL ] No Free MSG\n"));
            }
            // FTL_PorHandleTable(FTL_SLC_WRITE);
            break;
        }
        case 9 : //FINFO 3 9 {cnt}
        {
            uint32_t cnt = (param[2] > 0)? param[2] : 16;

            //FTL_LogSeqCheck(gFtlLogInfo.logCnt , 0);
            for (int i = 0; i < cnt; i++)
            {
                FTL_DumpLink( &gFtlLink[i] , i);
            }
            break;
        }
        case 10: // finfo 3 a
        {
            D_PRINTF("FTL_FRAG_COUNT = %u\n", FTL_FRAG_COUNT);
            D_PRINTF("FTL_SS_FRAG_GROUP_SIZE = %2X.%8X\n", FTL_DUMP64(FTL_SS_FRAG_GROUP_SIZE));
            D_PRINTF("FTL_SS_LINK_GROUP_SIZE = %8X\n", FTL_SS_LINK_GROUP_SIZE);
            D_PRINTF("FTL_SS_MSBP_GROUP_SIZE = %8X\n", FTL_SS_MSBP_GROUP_SIZE);

            D_PRINTF("FTL_SS_REAL_LINK_GROUP_SIZE = %8d\n", FTL_SS_REAL_LINK_GROUP_SIZE);

            D_PRINTF("FTL_MAX_64K_FRAG_COUNT = %u\n", FTL_MAX_64K_FRAG_COUNT);
            D_PRINTF("FTL_MAX_64K_LINK_COUNT = %u\n", FTL_MAX_64K_LINK_COUNT);
            D_PRINTF("FTL_MAX_64K_MSBP_COUNT = %u\n", FTL_MAX_64K_MSBP_COUNT);
            D_PRINTF("FTL_MAX_64K_L2P_COUNT = %u\n", FTL_MAX_64K_L2P_COUNT);

            D_PRINTF("FTL_MAX_L2P_COUNT = %u\n", FTL_MAX_L2P_COUNT);
            D_PRINTF("FTL_LINK_START_16K_IDX = %u\n", FTL_LINK_START_16K_IDX);
            D_PRINTF("FTL_MSBP_START_16K_IDX = %u\n", FTL_MSBP_START_16K_IDX);
            D_PRINTF("FTL_FRAG_START_16K_IDX = %u\n", FTL_FRAG_START_16K_IDX);
            D_PRINTF("FTL_DUMY_START_16K_IDX = %u\n", FTL_DUMY_START_16K_IDX);
            D_PRINTF("FTL_MAX_SS_COUNT = %u\n", FTL_MAX_SS_COUNT);
            D_PRINTF("RAW_SIZE_13_OP = %u\n", _RAW_SIZE_13_OP_);

            D_PRINTF("SPOR_DUMY_ADDR = %2X.%8X\n", FTL_DUMP64(SPOR_DUMY_ADDR));


            D_PRINTF("FTL_LINK_SIZE = 0x%8X\n" , FTL_LINK_SIZE);
            D_PRINTF("FTL_TMP_LINK_BUF_SIZE = 0x%8X\n" , FTL_TMP_LINK_BUF_SIZE);
            D_PRINTF("FTL_DUMMY_BUF_SIZE    = 0x%8X\n"    , FTL_DUMMY_BUF_SIZE);


            #if (VPINFO_ENABLE == TRUE)
            for(int die = 0 ; die < 8 ;die++)
            {
                for(int ru = 16 ; ru < 30 ;ru++)
                {
                    uint32_t vpTbl   = PU_RU_NODE_V_PLBMP(die,ru);
                    uint32_t vpCnt   = PU_RU_NODE_V_PLCNT(die,ru);

                    D_PRINTF("[FTL] pu %d ru %d vpTbl %d VpCnt |%d\n" , die , ru ,vpTbl,vpCnt);
                }
            }
            #endif

            //FTL_LogLockCheck(gFtlLogInfo.logCnt , 0);
            break;
        }
        case 11://FINFO 3 b
        {
            for (int i = 0; i < FTL_LOG_FLUSH_MAX; i++)
            {
                D_PRINTF("[SLOG] gLogQueueMgr.queueInfo[%d]: head = %u, tail = %u, cnt = %u\n"
                , i, gLogQueueMgr.queueInfo[i].head, gLogQueueMgr.queueInfo[i].tail, gLogQueueMgr.queueInfo[i].cnt);
                for (int j = 0; j < FTL_LOG_POOL_COUNT; j++)
                {
                    int offset = i * FTL_LOG_POOL_COUNT + j;
                    D_PRINTF("[SLOG] gLogQueueMgr.table[%d] %8X\n",offset,gLogQueueMgr.table[offset]);
                }
            }
            for (int i = 0; i < FTL_LOG_GROUP_CNT; i++)
            {
                D_PRINTF("[SLOG] pLogInfo.table:%d , %8X\n",i,gFtlLogInfo[i].jobIdx);
            }

            //-----Dump Job-------
            D_PRINTF("[SLOG] DumpJob\n");
            FtlLogFlushJob_t* pFlushJob;// = gLogQueueMgr.logJob;
            for (int i = 0; i < FTL_LOG_POOL_COUNT; i++)
            {
                D_PRINTF("[SLOG][%d]:", i);
                pFlushJob = &gLogQueueMgr.logJob[i];

                D_PRINTF("LogJob: pLog: %8X, ss|l2p: %u %u,jobIdx: %u, fio I|D:%u,%u,acr I|D %d %d, grpIdx: %u, logCnt: %u\n",
                pFlushJob->pLog, pFlushJob->ssIdx, pFlushJob->l2pIdx, pFlushJob->idx, pFlushJob->issueCnt, pFlushJob->doneCnt
                , pFlushJob->acrIssueCnt, pFlushJob->acrDoneCnt
                , pFlushJob->grpIdx, pFlushJob->logCnt);

            }
            for(int i = 0 ; i < 8 ; i++)
            {
                dumpFtlLogAcrInfo(&gFtlLogAcrInfo[i]);
            }
        }
        case 12: //finfo 3 c
        {
            SsLogError_DumpErrorQueue(&gLogErrorTable);
            break;
        }
        case 13://finfo 3 d {cmd} {sru || fragId}
        {
            //SsLog_DumpAllLog(param[2] ,param[3]);
            break;
        }
        default:
        {
            break;
        }
    }
}
#endif
