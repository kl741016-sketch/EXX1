/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//
//=============================================================================
//
//! P2L
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "Taa.h"
#include "HalTaa.h"

#include "BufferMain.h"
#include "BufferMsg.h"
#include "BufMgr.h"

#include "reclainUnitManager.h"
#include "P2L.h"
#include "Gc.h"
#include "BufferProcessorIpc.h"
#include "Timer.h"
#include "SharedVarsSoc.h"
#include "TraceLogRecord.h"
#include "DebugDump.h"

#if (ENABLE_GC == TRUE)
#include "Raid.h"
#endif
#if (PLP_SERVICE_TEST)
#include "miniReclainUnitManager.h"
#include "SharedVarsSoc.h"
#include "FtlSpor.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#endif
MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
void P2L_RestoreInfo(uint32_t stream);
void P2l_LastPbaJumpNext(P2LPba4B_t* lastpba , uint32_t planeIdx);
#if (P2L_AUX_READ_COMPARE == TRUE)
void P2lDbg_LaaCmp(P2LBuffer_t info , int index , int p2lBufIdx);
void P2lDbg_LastPaaCmp(P2LPba4B_t srcPba);
#endif
void P2L_AuxTraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5 , uint32_t p6);
void P2L_DumpJobLog(void);

#if (AUXREAD_ENABLE == TRUE)
void     P2L_AuxDone_AuxDummy(uint16_t laaBufIdx);
#if (VPINFO_ENABLE == TRUE)
uint8_t  P2L_Aux_3PlaneCheck(P2LPba4B_t* lastPba , uint32_t plane , uint32_t parityPu);
#endif
#endif
//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
#if (PLP_SERVICE_TEST)
//---------Plp variables--------------
uint8_t         gPlpP2LDCnt[MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM];
uint8_t         gPlpP2LICnt[MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM];
#endif
//---------------  point  ---------------
//-------------  DTCM  -------------
P2LInfo_t*      gP2LInfo;
P2LInfo_t*      gP2LInfoRead;
//-------------  DRAM  -------------
P2LInfo_t*      gP2LTlcInfo;

uint32_t*       gP2LBuffer;
//-------------  P2L Flush Job  -------------
uint32_t*       gP2LFlushJob;
uint32_t        gP2LFlushJobCnt;
uint32_t        gP2LFlushJobBmp;
uint32_t        gP2LFlushAddr[MAX_STREAM_NUM];
uint32_t        gP2LResetAddr[MAX_STREAM_NUM];
//---------------------------------------

P2lTaaCheck_t*  gP2LTaaCheck;
Aux_t*          gP2LAuxBufAddr;
Aux_t*          gP2L8BAuxBuf;
P2LPba4B_t*     gP2LUpdPba;
P2LTable_t*     gP2LTblRead;
uint32_t*       gP2LReadBuff;
uint8_t*        gP2LReadIdsBuff;

//---------------------------------------
P2lTaaBuf_t     gP2lTaaChkMgr;
P2lCheck_t      gP2LCheck;
uint32_t        gUpdateIdx[MAX_STREAM_NUM]   = {0};
uint16_t        gDummyVac[MAX_STREAM_NUM];
uint8_t         gP2LFlushCnt[MAX_STREAM_NUM] = {0};
uint8_t         gP2LPendQueue[cP2lWaitCnt][(P2L_CHK_TAA_BUFFER_CNT + 1)] = {0};
uint8_t         gP2LPendJobHead[cP2lWaitCnt] = {0}, gP2LPendJobTail[cP2lWaitCnt] = {0}, gP2LPendJobCount[cP2lWaitCnt] = {0};

//---------------  AUX  ---------------
#if (AUXREAD_ENABLE == TRUE)
uint8_t*        gAuxReadDataBuf;
#if (TEST_P2L_FAIL == TRUE)
uint8_t         gP2lFail[129];
uint32_t        gP2lFailCnt;
#endif
#endif

//---------------  SD  ---------------
ShutdownInfo_t  gShutdownInfo;

TimerTick_t     gLastTickBuf;
TimerTick_t     gLastTickBufAll;

//---------------  RAID  ---------------
uint8_t         gP2LErrorHandling;
uint16_t        gP2LRecovCurrDie = WORD_MASK;

#if (POR_RAID_RECOV_DEBUG_TEST)
uint8_t         gPorRaidTest[4];
#endif
#if (P2L_AUX_TEST_DUMP == TRUE)
uint32_t        gErrorAduCnt = 0;
uint32_t        gAuxReadDump = false;
#endif
#if (P2L_AUX_READ_COMPARE == TRUE)
uint8_t*        gP2LReadAuxBuff;
#endif
//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_CODE void P2l_GlobalVarAlloc(void)
{
    //-----------------------------------------------  DTCM  -----------------------------------------------
    gP2LInfo         = (P2LInfo_t*)     MEM_AllocSids(                      sizeof(P2LInfo_t)          * MAX_P2L_TABLE_ALL_NUM  * MAX_STREAM_NUM                    , 8);
    gP2LInfoRead     = (P2LInfo_t*)     MEM_AllocDtcm(                      sizeof(P2LInfo_t)          * MAX_P2L_TABLE_ALL_NUM                                      , 8);
    gP2LReadIdsBuff  = (uint8_t*)       MEM_AllocSids(                      P2L_READ_TOT_BUF_SIZE_PER_PU                        * PU_PER_PL_CNT                     , 8);
    gP2LUpdPba       = (P2LPba4B_t*)    MEM_AllocDtcm(                      sizeof(P2LPba4B_t)         * MAX_PL_PER_RU          * MAX_STREAM_NUM                    , 8);
    gP2LTaaCheck     = (P2lTaaCheck_t*) MEM_AllocDtcm(                      sizeof(P2lTaaCheck_t)      * P2L_CHK_TAA_BUFFER_CNT                                     , 8);
    gP2LFlushJob     = (uint32_t*)      MEM_AllocDtcm(                      sizeof(uint32_t)           * P2L_PU_SIZE_MAX_IDX                                        , 8);
    //-----------------------------------------------  DRAM  -----------------------------------------------
    gP2LTlcInfo      = (P2LInfo_t*)     DDR_AllocBuffer("gP2LTlcInfo"     , sizeof(P2LInfo_t)          * MAX_P2L_TABLE_ALL_NUM  * gNfInfo.numBlockLogical           , 8);
    gP2LBuffer       = (uint32_t*)      DDR_AllocBuffer("gP2LBuffer"      , CACHE_MAXIMUM_SIZE         * MAX_AU_CNT_PER_WL      * P2L_PU_SIZE_MAX_IDX               , 8);
    gP2LAuxBufAddr   = (Aux_t *)        MEM_AllocSids(                      sizeof(Aux_t)              * MAX_PL_PER_RU          * TLC_VALID_ADU_PER_PL              , 8);
    gP2L8BAuxBuf     = (Aux_t *)        MEM_AllocSids(                      sizeof(Aux_t)              * MAX_PL_PER_RU          * TLC_VALID_ADU_PER_PL              , 8);
    gP2LReadBuff     = (uint32_t*)      DDR_AllocBuffer("gP2LReadBuff"    , P2L_READ_TOT_BUF_SIZE_PER_PU * MAX_DIE_NUM                                              , 8);

    //-----------------------------------------------  AUX  -----------------------------------------------
    #if (AUXREAD_ENABLE == TRUE)
    gAuxReadDataBuf  = (uint8_t*)      DDR_AllocBuffer("gAuxReadDataBuf" , sizeof(uint8_t)             * P2L_READ_TOT_BUF_SIZE_PER_PU                               , 8);
    #endif
    #if (P2L_AUX_READ_COMPARE == TRUE)
    gP2LReadAuxBuff     = (uint8_t*)       DDR_AllocBuffer("gP2LReadAuxBuff" , P2L_READ_TOT_BUF_SIZE_PER_PU * P2L_READ_BUFF_CNT , 8);
    #endif
}

DRAM_CODE void P2l_GlobalVarInit(InitBootMode_t initMode)
{
    //-----------------------------------------------  DTCM  -----------------------------------------------
    if(initMode != cInitBootFwUpdated)
    {
        MEM_CLR(gP2LInfo                            , sizeof(P2LInfo_t)               * MAX_P2L_TABLE_ALL_NUM * MAX_STREAM_NUM);
        MEM_CLR(&gUpdateIdx[0]                      , sizeof(uint32_t)                * MAX_STREAM_NUM);
        MEM_CLR(gP2LFlushCnt                        , sizeof(uint8_t)                 * MAX_STREAM_NUM);
    }
    MEM_CLR(gP2LInfoRead                            , sizeof(P2LInfo_t)               * MAX_P2L_TABLE_ALL_NUM);
    MEM_CLR(&gDummyVac[0]                           , sizeof(uint16_t)                * MAX_STREAM_NUM);
    MEM_CLR(&gP2LCheck                              , sizeof(P2lCheck_t));
    MEM_CLR(gP2LTaaCheck                            , sizeof(P2lTaaCheck_t)           * P2L_CHK_TAA_BUFFER_CNT);

    MEM_SET(gP2LUpdPba      , 0xFF                  , sizeof(P2LPba4B_t)              * MAX_PL_PER_RU         * MAX_STREAM_NUM);
    MEM_CLR(&gP2lTaaChkMgr                          , sizeof(P2lTaaBuf_t));
    MEM_CLR(&gShutdownInfo                          , sizeof(ShutdownInfo_t));
    MEM_CLR(gP2LFlushJob                            , sizeof(uint32_t)                * P2L_PU_SIZE_MAX_IDX);

    //-----------------------------------------------  DRAM  -----------------------------------------------
    Buffer_ProcMemSet((uint32_t)gP2LTlcInfo         , ALIGN_CEIL(sizeof(P2LInfo_t)    * MAX_P2L_TABLE_ALL_NUM * gNfInfo.numBlockLogical                  , 8) , 0);
    Buffer_ProcMemSet((uint32_t)gP2LTlcInfo         , ALIGN_CEIL(sizeof(P2LInfo_t)    * MAX_P2L_TABLE_ALL_NUM * gNfInfo.numBlockLogical                  , 8) , DWORD_MASK);
    Buffer_ProcMemSet((uint32_t)gP2LReadIdsBuff     , ALIGN_CEIL(P2L_READ_TOT_BUF_SIZE_PER_PU                 * PU_PER_PL_CNT                            , 8) , 0);
    #if (P2L_AUX_READ_COMPARE == TRUE)
    Buffer_ProcMemSet((uint32_t)gP2LReadAuxBuff     , ALIGN_CEIL(P2L_READ_TOT_BUF_SIZE_PER_PU * P2L_READ_BUFF_CNT                                        , 8) , 0);
    //Buffer_ProcMemSet((uint32_t)pP2LReadDbgTable    , ALIGN_CEIL(sizeof(P2LTable_t)                    , 8) , 0);
    #endif
    Buffer_ProcMemSet((uint32_t)gP2LBuffer          , ALIGN_CEIL(CACHE_MAXIMUM_SIZE   * MAX_AU_CNT_PER_WL     * P2L_PU_SIZE_MAX_IDX                      , 8) , DWORD_MASK);
    Buffer_ProcMemSet((uint32_t)gP2LAuxBufAddr      , ALIGN_CEIL(sizeof(Aux_t)        * MAX_PL_PER_RU         * TLC_VALID_ADU_PER_PL                     , 8) , 0);
    Buffer_ProcMemSet((uint32_t)gP2L8BAuxBuf        , ALIGN_CEIL(sizeof(Aux_t)        * MAX_PL_PER_RU         * TLC_VALID_ADU_PER_PL                     , 8) , 0);
    Buffer_ProcMemSet((uint32_t)gP2LReadBuff        , ALIGN_CEIL(P2L_READ_TOT_BUF_SIZE_PER_PU * MAX_DIE_NUM                                              , 8) , 0);

    #if (AUXREAD_ENABLE == TRUE)
    Buffer_ProcMemSet((uint32_t)gAuxReadDataBuf     , ALIGN_CEIL(sizeof(uint8_t)      * P2L_READ_TOT_BUF_SIZE_PER_PU                                     , 8) , 0);
    #endif
    Buffer_ProcMemSet((uint32_t)gP2LAuxBufAddr      , ALIGN_CEIL(sizeof(Aux_t)        * MAX_PL_PER_RU         * TLC_VALID_ADU_PER_PL                     , 8) , DWORD_MASK);

    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr); // To do: improve POR rebuild performance
    //-----------------------------------------------------------------------------------------------------
    gShutdownInfo.oldPu = WORD_MASK;
    gLastTickBuf        = 0;
    gP2LErrorHandling   = FALSE;

    uint32_t totalCnt = gP2lTaaChkMgr.checkCnt = P2L_CHK_TAA_BUFFER_CNT;

    for (uint32_t i = 0; i < P2L_CHK_TAA_BMP_CNT; i++)
    {
        for (uint32_t j = 0; j < 32; j++)
        {
            gP2lTaaChkMgr.checkBmp[i] |= BIT(j);
            if (--totalCnt == 0) break;
        }
    }

    #if (POR_RAID_RECOV_DEBUG_TEST)
    for(uint8_t i = 0 ; i < 4 ;i++)
    {
        SRAND(HalTimer_ReadGlobalTimerTick());
        gPorRaidTest[i] = (RANDOM(2) + 1);
        Debug_Log(cLogSysInfo, cLogInfo, ("[P2L ] i|%2d test|%2d\n", i, gPorRaidTest[i]));
    }
    #endif
}

DRAM_CODE void P2L_StoreToStatic(WarmBootBackUpP2L_t* ptr)
{
    PlacementMgr_t* plmtMgr;
    uint32_t plmtID, size, offset;

    offset = PU_PER_PL_CNT;
    // -------------------------- P2L --------------------------
    MEM_COPY((void*)&ptr->p2lInfo[0]     , gP2LInfo         , sizeof(P2LInfo_t)  * MAX_P2L_TABLE_ALL_NUM * MAX_STREAM_NUM);

    for(uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr = &PLMTMGR(plmtID);
        if(IS_CUR_PLMT_NEW(plmtID)) continue;

        uint64_t srcAddr = (uint64_t)gP2LFlushAddr[stream];
        uint64_t dstAddr = (uint64_t)&ptr->buffer[(stream * offset)];
        size   = PLMT_OPEN_STREAM_FMT_16K(stream) * offset;
        HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, (U32)size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, 0);
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}

DRAM_CODE void P2L_LoadFromStatic(WarmBootBackUpP2L_t* ptr)
{
    PlacementMgr_t* plmtMgr;
    uint32_t plmtID, size, offset;

    offset = PU_PER_PL_CNT;

    MEM_COPY(gP2LInfo         , (void*)&ptr->p2lInfo[0]       , sizeof(P2LInfo_t)  * MAX_P2L_TABLE_ALL_NUM * MAX_STREAM_NUM);
    for(uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr = &PLMTMGR(plmtID);
        if(IS_CUR_PLMT_NEW(plmtID)) continue;

        gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
        uint64_t srcAddr = (uint64_t)&ptr->buffer[(stream * offset)];
        uint64_t dstAddr = (uint64_t)gP2LFlushAddr[stream];
		size   = PLMT_OPEN_STREAM_FMT_16K(stream) * offset;
        HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, (U32)size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, 0);
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);

        gUpdateIdx[stream]   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
        gP2LFlushCnt[stream] = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;
        Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] Restore S|%1d FlushCnt|%3d update|%3d\n", stream, gP2LFlushCnt[stream], gUpdateIdx[stream]));

        if((stream == GC_STREAM_ID) && (plmtMgr->paaL.page == 0) && (plmtMgr->paaL.ofst == 0) && (plmtMgr->puIdx == gBadDieInfo[GC_STREAM_ID].firstDataDie))
        {
            P2L_TlcInfoInit(stream);
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] SPEC GC For CA3\n"));
        }

    }
}

uint32_t P2L_PopJob(void)
{
    uint32_t idx;

    ASSERT(gP2LFlushJobCnt);
    ASSERT(gP2LFlushJobBmp);

    idx = GET_FIRST_ACT_BIT_FROM_BMP(gP2LFlushJobBmp);
    gP2LFlushJobBmp &= ~(BIT(idx));
    gP2LFlushJobCnt--;

    // MEM_SET((uint32_t*)P2L_FLUSH_JOB_ADDR(idx), 0xAA, CACHE_MAXIMUM_SIZE * MAX_AU_CNT_PER_WL);

    return idx;
}

void P2L_PushJob(uint32_t idx)
{
    uint32_t offset = BIT(idx);
    if(gP2LFlushJobBmp & offset)
    {
        Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] Error Idx|%2d PUSH\n", idx));
        P2L_DumpJobLog();
        ASSERT(0);
    }
    gP2LFlushJobBmp |= offset;
    gP2LFlushJobCnt++;
}

DRAM_CODE void P2L_FlushJobInit(void)
{
    gP2LFlushJobCnt = 0;
    gP2LFlushJobBmp = 0;
    MEM_SET(&gP2LFlushAddr[0], 0xFF, sizeof(uint32_t) * MAX_STREAM_NUM);
    MEM_SET(&gP2LResetAddr[0], 0xFF, sizeof(uint32_t) * MAX_STREAM_NUM);

    for(uint32_t idx = 0; idx < P2L_PU_SIZE_MAX_IDX; idx++)
    {
        P2L_PushJob(idx);
    }
}

DRAM_CODE void P2L_OneTimeInit(InitBootMode_t initMode)
{
    P2l_GlobalVarAlloc();
    P2l_GlobalVarInit(initMode);
    P2L_FlushJobInit();
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
DRAM_CODE uint8_t P2L_ErrorHandleRaid(FioReq_t* pReq)
{
    void* pEntry;
    FioReq_t* pXorReq, *pXorDoneReq, *pParityReq, *pDataOutReq;
    RaidReq_t* pRaidReq;
    MsgReqCq_t* pMsg;
    uint32_t raidGroup, sru;
    uint16_t waitCnt, issueCnt, xorCnt, dataOutCnt;
    uint8_t localQID, waitPool, idx, recovered;

    gP2LErrorHandling = TRUE;
    xorCnt = dataOutCnt = 0;
    pReq->sq.readRaidGroup = BYTE_MASK;
    sru = ((FtlFragPba4B_t)pReq->sq.paaAddr).b.block;

    while (xorCnt < (SRU_NODE_VALID_PU_CNT(sru) - 1))
    {
        //---------------- Send Msg to Media -------------------
        PlmtCtrl_ProcIssueRaidRecovery(pReq);

        localQID    = (cBufferB0_SqIoCmd + BE_CORE_ID(gP2LRecovCurrDie));
        waitPool    = (BE_CORE_ID(gP2LRecovCurrDie) + FIO_REQ_POOL_WAIT_BE0_IPC);
        waitCnt  = gFioReqInfo->reqCnt[waitPool];
        ASSERT(waitCnt <= 1);

        if ((waitCnt > 0) && ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL))
        {
            pXorReq = FIO_PopReqHead(waitPool);
            MEM_COPY((void*)pEntry, (void*)&(pXorReq->reqHdr), sizeof(MsgReqSq_t));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
        }


        //---------------- Receive Msg from Media ----------------
        localQID = (cB0Buffer_CqReqDone + BE_CORE_ID(gP2LRecovCurrDie));
        if ((pMsg = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
        {
            pXorDoneReq = &gFioReqBuf[pMsg->reqHdr.rid];

            if (pXorDoneReq->sq.css == BUFF2BE_RAIDXOR)
            {
                if (pMsg->reqHdr.status)
                {
                    PlmtCtrl_ProcReqErrXor(pXorDoneReq);
                    gP2LErrorHandling = FALSE;
                    gP2LRecovCurrDie  = WORD_MASK;
                    return FALSE;
                }
                else
                {
                    PlmtCtrl_ProcReqDoneXor(pXorDoneReq);
                }
                HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                xorCnt++;
            }
            else
            {
                DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
            }
        }
    }

    while (dataOutCnt < 1)
    {
        //---------------- Send Msg to Media -------------------
        localQID = (cBufferB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die));
        waitPool = (FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die));
        waitCnt  = gFioReqInfo->reqCnt[waitPool];
        ASSERT(waitCnt <= 1);

        if ((waitCnt > 0) && ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL))
        {
            pParityReq = FIO_PopReqHead(waitPool);
            MEM_COPY((void*)pEntry, (void*)&(pParityReq->reqHdr), sizeof(MsgReqSq_t));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
        }

        //---------------- Receive Msg from Media ----------------
        localQID = (cB0Buffer_CqReqDone + BE_CORE_ID(pReq->reqHdr.die));
        if ((pMsg = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
        {
            pDataOutReq = &gFioReqBuf[pMsg->reqHdr.rid];

            if (pDataOutReq->sq.css == BUFF2BE_RAIDDATAOUT)
            {
                if (pMsg->reqHdr.status)
                {
                    PlmtCtrl_ProcReqErrDataOut(pDataOutReq);
                    gP2LErrorHandling = FALSE;
                    gP2LRecovCurrDie  = WORD_MASK;
                    return FALSE;
                }
                else
                {
                    PlmtCtrl_ProcReqDoneDataOut(pDataOutReq);
                }
                HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                dataOutCnt++;
            }
            else
            {
                DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
            }
        }
    }

    gP2LErrorHandling = FALSE;
    return TRUE;
}
#endif

DRAM_CODE void P2L_ErrorHandleAux(uint16_t die, uint16_t block, uint16_t wl, uint8_t stream)
{
#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
    PlacementMgr_t* plmtMgr;
    uint32_t plmtID, leftVac, sendCnt, maxCnt;
    uint16_t servPu, servRu, orderOfst, pu, startPu, endPu, wlCnt, count;

    servPu  = SRU_PU_ID;
    servRu  = block;
    startPu = 0;
    endPu   = SRU_PU_ID;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr = &PLMTMGR(plmtID);

    SRU_NODE_ERR_ST(servRu) = GC_ERROR_H;
    PlmtCtrl_PushRu(servRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
    // reset dieRaid
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    RaidReq_t* pRaidReq = Raid_PopReqHead(stream);
    Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);
    #endif

    // reset P2L
    gUpdateIdx[stream]    = 0;
    gP2LFlushCnt[stream]  = 0;

    // reset vac
    leftVac = ((SRU_NODE_VALID_PU_CNT(block) - 1) * (P2L_LAST_WL - wl) * P2L_PU_PER_AUCNT);

    Debug_Log(cLogMediaBuffer, cLogInfo, ("[P2L RB EH] NM Aux: servPu|%3X servRu|%4x die|%3X blk|%4X wl|%4x. vac|%d leftVac|%d\n",
        servPu, servRu, die, block, wl, SRU_VAC(servRu), leftVac ));

    while (leftVac > 0)
    {
        sendCnt = MIN(WORD_MASK, leftVac);
        PlmtCtrl_UpdateVac(servRu, 0, sendCnt);
        leftVac -= sendCnt;

        // Debug_Log(cLogMediaBuffer, cLogInfo, ("[P2L RB EH] VAC: servPu|%3X servRu|%4x vac|%d leftVac|%d sendCnt|%d\n",
        //     servPu, servRu, SRU_VAC(servRu), leftVac, sendCnt ));
    }

    // reset order flush
    for (pu = startPu; pu < endPu; pu++)
    {
        orderOfst = (pu + stream * gNfInfo.numDie);
        gFlushOrder[orderOfst] = 0;
    }

    // reset plmtMgr
    plmtMgr->paaL.ru = INVALID_RU;
#endif
}

DRAM_CODE void P2L_LastTablePOR(P2LPba4B_t p2lTblPba, uint8_t stream)
{
    FioReq_t* pReq;
    uint32_t diff, addr, destStream;
    uint16_t die, block, flushIdx, rid = WORD_MASK;
    uint8_t localQID, p2lIssueCnt = 0, p2lDoneCnt = 0, planeIdx = 0;
    uint8_t readCnt, restIdx, planeCnt, plBmp, errorCnt = 0;


    die      = p2lTblPba.die;
    block    = p2lTblPba.block;

    if (stream == GC_STREAM_ID)
    {
        destStream = SRU_NODE_STRM(block);
    }
    else
    {
        destStream = stream;
    }

    diff     = gUpdateIdx[stream];
    readCnt  = (diff / P2L_ALIGN_16K);
    restIdx  = (diff % P2L_ALIGN_16K);

    #if (VPINFO_ENABLE == TRUE)
    planeCnt = PU_RU_NODE_V_PLCNT(die, block);
    plBmp    = PU_RU_NODE_V_PLBMP(die, block);
    #else
    planeCnt = MAX_PL_PER_RU;
    #endif

    readCnt  = (restIdx == 0)? readCnt : (readCnt + 1);
    addr     = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
    gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
    while(p2lDoneCnt < readCnt)
    {
        //---------------- Send Msg to Media -------------------
        if (p2lIssueCnt < readCnt)
        {
            void*     pEntry;

            localQID = (cBufferB0_SqIoCmd + BE_CORE_ID(die));
            pEntry   = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
            if (pEntry != NULL)
            {
                FtlFragPba4B_t paaAddr;
                // uint32_t dataSize;
                uint32_t msbPba = 0;

                paaAddr.b.clst            = 0;
                paaAddr.b.pageType        = p2lTblPba.pageType;
                paaAddr.b.plane           = p2lTblPba.plane;
                paaAddr.b.block           = p2lTblPba.block;
                paaAddr                   = FTL_FillPaaWl(paaAddr, &msbPba, p2lTblPba.wl, p2lTblPba.die);

                #if (P2L_DEBUG_SHUTDOWN == TRUE)
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] p2lData: wl|%4x pl|%2x blk|%4x die|%2x pT|%2x p2lIssueCnt|%2d\n",
                    p2lTblPba.wl, p2lTblPba.plane, p2lTblPba.block, p2lTblPba.die, p2lTblPba.pageType, p2lIssueCnt ));
                #endif

                pReq                      = PlmtCtrl_PopFioReq(cReqMediaReadP2l, BUFF2BE_P2LREAD, p2lIssueCnt, 0, destStream);
                pReq->reqHdr.readFlowCtrl = cXferFwll;
                pReq->sq.paaCnt           = gNfInfo.numFrag;
                pReq->sq.paaAddr          = (gFtlMsbEnable)? FTL_FillFioPaaAddr(paaAddr, msbPba) : paaAddr.all32;
                pReq->reqHdr.die          = p2lTblPba.die;
                pReq->sq.bufAddr          = ((uint32_t)addr + (p2lIssueCnt * PLMT_OPEN_STREAM_FMT_16K(stream))) >> SSD_ADDR_SHIFT;
                pReq->sq.auxAddr          = ((uint32_t)gP2LAuxBufAddr);

                // dataSize = (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t));
                MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

                HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
                p2lIssueCnt++;

                if (++planeIdx >= planeCnt)
                {
                    planeIdx = 0;
                    p2lTblPba.pageType++;
                }
                #if (VPINFO_ENABLE == TRUE)
                p2lTblPba.plane = FTL_GET_PLIDX(plBmp, planeIdx);
                #else
                p2lTblPba.plane = planeIdx;
                #endif
            }
        }

        //---------------- Receive Msg from Media ----------------
        localQID = (cB0Buffer_CqReqDone + BE_CORE_ID(die));

        MsgReqCq_t* pMsg = (MsgReqCq_t*)HalIpcc_PopConsumerQueueEntry(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));

        if (pMsg != NULL)
        {
            pReq = &gFioReqBuf[pMsg->reqHdr.rid];
            pReq->reqHdr.status = pMsg->reqHdr.status;

            if (pReq->sq.css == BUFF2BE_P2LREAD)
            {
                #if (POR_RAID_RECOV_DEBUG_TEST)
                if (((stream >= 0) && (stream <= 3)) && (pReq->sq.flushIdx == 1) && (gPorRaidTest[2] == 2)) // (stream >= 0) && (stream <= 3)
                {
                    pReq->reqHdr.status = 1;
                }
                #endif

                if (pReq->reqHdr.status)
                {
                    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Data ReadFail: stream|%2d rid|%2d SRU|0x%4X\n", stream, pMsg->reqHdr.rid, block));
                    rid = (errorCnt == 0)? (pMsg->reqHdr.rid) : (rid);
                    errorCnt++;
                }
                else
                {
                    MEM_COPY( (uint8_t*)((uint32_t)gP2LFlushAddr[stream] + pReq->sq.flushIdx * PLMT_OPEN_STREAM_FMT_16K(stream)),
                              (uint8_t*)((uint32_t)(pReq->sq.bufAddr << SSD_ADDR_SHIFT)),
                              PLMT_OPEN_STREAM_FMT_16K(stream));
                }

                p2lDoneCnt++;
                if (rid == pMsg->reqHdr.rid)
                {
                    HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                }
                else
                {
                    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                    HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                }
            }
            else
            {
                DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
            }
        }
    }

    if (errorCnt > 0)
    {
        pReq = &gFioReqBuf[rid];

        // RAID Recovery
        if (errorCnt == 1)
        {
            // dieRaid recovery
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Data ReadFail raid: rid|%2d flushIdx|%2d\n",
                rid, pReq->sq.flushIdx));

            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if (P2L_ErrorHandleRaid(pReq) == TRUE)
            {
                errorCnt--;
                MEM_COPY( (uint8_t*)((uint32_t)gP2LFlushAddr[stream] + pReq->sq.flushIdx * PLMT_OPEN_STREAM_FMT_16K(stream)),
                          (uint8_t*)((uint32_t)(pReq->sq.bufAddr << SSD_ADDR_SHIFT)),
                          PLMT_OPEN_STREAM_FMT_16K(stream) );
            }
            #endif
        }

        #if (POR_RAID_RECOV_DEBUG_TEST)
        if (gPorRaidTest[3] == 2)
        {
            errorCnt = 1; // test for raid and aux;
        }
        #endif

        // AUX Recovery
        if (errorCnt >= 1)
        {
            if (errorCnt > (gNfInfo.numPlane * gNfInfo.numProgUnit)) ASSERT(0);

            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Data ReadFail aux: flushIdx|%2d\n", pReq->sq.flushIdx));
            P2L_ErrorHandleAux(die, block, p2lTblPba.wl, stream);
        }

        pReq->reqHdr.status = 0;
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    P2L_PushJob(P2L_FLUSH_JOB_IDX(addr));
}

DRAM_CODE void P2L_RestoreInfo(uint32_t stream)
{
    uint16_t lastTblDie;
    uint16_t lastDie;
    uint16_t secLastDie;

    gUpdateIdx[stream]   = SYSINFO->d.FtlData.d.P2LInfo[stream].updateIdx;
    gP2LFlushCnt[stream] = SYSINFO->d.FtlData.d.P2LInfo[stream].flushCnt;
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt = SYSINFO->d.FtlData.d.P2LInfo[stream].totalCnt;

    lastTblDie = gP2LInfo[ P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
    lastDie    = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 1)) ].pba.die;
    secLastDie = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 2)) ].pba.die;

    if (lastDie == lastTblDie)
    {
        gP2LFlushCnt[stream]--;
    }
    else if (secLastDie == lastTblDie)
    {
        gP2LFlushCnt[stream] -= 2;
    }
    gP2LFlushAddr[stream] = gP2LResetAddr[stream];
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] Restore S|%1d FlushCnt:%d update:%d.\n", stream, gP2LFlushCnt[stream], gUpdateIdx[stream]));
}

DRAM_CODE void P2L_InfoPOR(FtlFragPba4B_t paaAddr, uint8_t stream, uint16_t plmtID, uint8_t msbPba)
{
    FioReq_t* pReq;
    P2LPba4B_t p2lTblPba;
    uint32_t destStream;
    uint16_t lastTblDie, sysinfoDie = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die, rid = WORD_MASK;
    uint8_t localQID, p2lIssueCnt = 0, p2lDoneCnt = 0, errorCnt = 0;

    if (stream == GC_STREAM_ID)
    {
        uint32_t sru = paaAddr.b.block;
        destStream = SRU_NODE_STRM(sru);
    }
    else
    {
        destStream = stream;
    }

    while(p2lDoneCnt < 1)
    {
        //---------------- Send Msg to Media -------------------
        if (p2lIssueCnt < 1)
        {
            localQID     = (cBufferB0_SqIoCmd + BE_CORE_ID(sysinfoDie));
            void* pEntry = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));

            if (pEntry != NULL)
            {
                uint32_t dataSize = (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t));

                pReq                        = PlmtCtrl_PopFioReq(cReqMediaReadP2l, BUFF2BE_P2LREAD, (MAX_P2L_TABLE_ALL_NUM - 1), 0, destStream);
                pReq->sq.paaAddr            = (gFtlMsbEnable)? FTL_FillFioPaaAddr(paaAddr, msbPba) : paaAddr.all32;
                pReq->sq.paaCnt             = gNfInfo.numFrag;
                pReq->reqHdr.readFlowCtrl   = cXferFwll;
                pReq->reqHdr.die            = sysinfoDie;
                pReq->sq.bufAddr            = ((uint32_t)&gP2LReadBuff[P2L_GET_READ_BUF_IDX(0)]) >> SSD_ADDR_SHIFT;
                pReq->sq.auxAddr            = ((uint32_t)gP2LAuxBufAddr);

                MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

                HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
                p2lIssueCnt++;
            }
        }

        //---------------- Receive Msg from Media ----------------
        localQID = (cB0Buffer_CqReqDone + BE_CORE_ID(sysinfoDie));
        MsgReqCq_t* pMsg = (MsgReqCq_t*)HalIpcc_PopConsumerQueueEntry(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));

        if (pMsg != NULL)
        {
            pReq = &gFioReqBuf[pMsg->reqHdr.rid];
            // Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L] Css|%2d\n", pReq->sq.css));
            if (pReq->sq.css == BUFF2BE_P2LREAD)
            {
                #if (POR_RAID_RECOV_DEBUG_TEST == TRUE)
                if (((stream >= 0) && (stream <= 3)) && (gPorRaidTest[0] == 2))
                {
                    pMsg->reqHdr.status = 1;
                }
                #endif

                if (pMsg->reqHdr.status)
                {
                    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Info ReadFail: stream|%2d porCnt|%2d\n", stream, SYSINFO->d.FtlData.d.porCnt));

                    gUpdateIdx[stream]    = SYSINFO->d.FtlData.d.P2LInfo[stream].updateIdx;
                    lastTblDie            = SYSINFO->d.FtlData.d.P2LInfo[stream].lastDie;
                    gP2LFlushCnt[stream]  = SYSINFO->d.FtlData.d.P2LInfo[stream].flushCnt;

                    rid = pMsg->reqHdr.rid;
                    errorCnt++;
                }
                else
                {
                    MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]),
                        (uint8_t*)(&gP2LReadBuff[P2L_GET_READ_BUF_IDX(0)]), sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);

                    gUpdateIdx[stream]   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
                    lastTblDie           = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
                    gP2LFlushCnt[stream] = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;

                    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                }

                #if (P2L_DEBUG_SHUTDOWN == TRUE)
                uint32_t totalCnt = (pMsg->reqHdr.status)? SYSINFO->d.FtlData.d.P2LInfo[stream].totalCnt :
                    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt;

                Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] gUpdateIdx  |%6d\n", gUpdateIdx[stream] ));
                Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] lastTblDie  |%6d\n", lastTblDie ));
                Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] gP2LFlushCnt|%6d\n", gP2LFlushCnt[stream] ));
                Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] totalCnt    |%6d\n", totalCnt ));
                // for(uint8_t i = 0; i < gP2LFlushCnt[stream]; i++)
                // {
                //     Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] gP2LInfo[%2d]|%8x\n", i, gP2LInfo[P2L_INFO_ID(stream, i)] ));
                // }
                #endif
            }
            else
            {
                DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
            }
            p2lDoneCnt++;
            HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
        }
    }

    if (errorCnt == 1)
    {
        // RAID recovery
        pReq = &gFioReqBuf[rid];
        Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Info ReadFail raid: rid|%2d flushIdx|%2d\n", rid, pReq->sq.flushIdx));

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        if (P2L_ErrorHandleRaid(pReq) == TRUE)
        {
            errorCnt--;
            MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]),
                (uint8_t*)(&gP2LReadBuff[0]), sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);
        }
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

        #if (POR_RAID_RECOV_DEBUG_TEST)
        if (gPorRaidTest[1] == 2)
        {
            errorCnt = 1; // test for aux;
        }
        #endif

        // AUX recovery
        if (errorCnt == 1)
        {
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB EH] Info ReadFail aux: flushIdx|%2d\n", pReq->sq.flushIdx));
            P2L_ErrorHandleAux(sysinfoDie, paaAddr.b.block, paaAddr.b.wl, stream);
            return;
        }
    }

    if (lastTblDie > PU_NUM_PER_SPU) ASSERT(0);

    uint16_t lastDie    = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 1)) ].pba.die;
    uint16_t secLastDie = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 2)) ].pba.die;

    P2LPba4B_t lastPba  = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 1)) ].pba;
    P2LPba4B_t secPba   = gP2LInfo[ P2L_INFO_ID(stream, (gP2LFlushCnt[stream] - 2)) ].pba;

    if (lastDie == lastTblDie)
    {
        p2lTblPba = lastPba;
        gP2LFlushCnt[stream]--;
    }
    else if (secLastDie == lastTblDie)
    {
        p2lTblPba = secPba;
        gP2LFlushCnt[stream] -= 2;
    }
    else
    {
        DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
    }

    #if (P2L_DEBUG_SHUTDOWN == TRUE)
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] Real: gP2LFlushCnt|%2d p2lTblPba|%x\n", gP2LFlushCnt[stream], p2lTblPba ));
    #endif

    P2L_LastTablePOR(p2lTblPba, stream);
}

DRAM_CODE void P2L_RebuildStart(void)
{
    FtlFragPba4B_t paaAddr;
    P2LPba4B_t p2lTblPba;
    uint32_t pu, page, sru;
    uint32_t plmtID, infoDie;
    uint32_t stream, msbPba = 0;
    PlacementMgr_t* plmtMgr;

    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogP2lRebuild_t traceLogP2lRebuild = {0};
	#endif

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr = &PLMTMGR(plmtID);

        if (IS_CUR_PLMT_NEW(plmtID))
        {
            continue;
        }

        if ((plmtMgr->paaL.page == 0) && (plmtMgr->puIdx == gBadDieInfo[stream].firstDataDie))
        {
            gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
            gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt = SRU_VAC(plmtMgr->paaL.ru);
            #if (VPINFO_ENABLE)
            // 4T 3PL handle
            uint32_t p3Cnt, maxPuNum, p3VacCnt;
            maxPuNum = (gBadDieInfo[stream].maxDieCnt + 1); // add Raid die
            p3Cnt    = (maxPuNum - gSRUFullPlaneCnt[plmtMgr->paaL.ru]);
            p3VacCnt = p3Cnt * gNfInfo.numFrag * TLC_PAGE_NUM;
            gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt += p3VacCnt;
            Debug_Log(cLogSpor, cLogInfo, ("[P2L POR] ST|%d MaxPuNum|%02x p3Cnt|%d VAC|%d\n", stream, maxPuNum, p3Cnt, p3VacCnt));
            #endif
            Debug_Log(cLogSpor, cLogInfo, ("[P2L POR] Set Total Cnt ST|%d PU|%02x VAC|%d\n", stream, gBadDieInfo[stream].firstDataDie, SRU_VAC(plmtMgr->paaL.ru)));
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = stream|0xFFFF0000;
            traceLog.dw[1] = SRU_VAC(plmtMgr->paaL.ru);
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LSetVac, &traceLog, sizeof(uint32_t) * 2);
            #endif
            continue;
        }
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] p2lSysInfo: stream|%2d plmtId|%3d pg|0x%4X Pl|0x%2x B|0x%3x D|0x%2x\n",
            stream, plmtID,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].page,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].blk,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die ));

        //Tracelog
        #if (BUF_TRACELOG_ENABLE == TRUE)
        traceLogP2lRebuild.stream   = stream;
        traceLogP2lRebuild.plmtID   = plmtID;
        traceLogP2lRebuild.sysPage  = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].page;
        traceLogP2lRebuild.sysPl    = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane;
        traceLogP2lRebuild.sysBlk   = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].blk;
        traceLogP2lRebuild.sysDie   = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die;
        TRACELOG_RECORD_INFO(cTrP2lRebuild, &traceLogP2lRebuild, sizeof(TraceLogP2lRebuild_t));
        #endif

        pu   = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die;
        page = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].page;

        paaAddr.b.clst     = 0;
        paaAddr.b.plane    = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane;
        paaAddr.b.pageType = (gNfInfo.numProgUnit - 1);
        paaAddr.b.block    = SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].blk;
        paaAddr            = FTL_FillPaaWl(paaAddr, &msbPba, (page / gNfInfo.numProgUnit), pu);

        #if (P2L_DEBUG_SHUTDOWN == TRUE)
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] paaAddr: wl|%4x pl|%2x blk|%4x ch|%2x clst|%2x pT|%2x ce|%2x lun|%2x\n",
            paaAddr.b.wl,     paaAddr.b.plane,      paaAddr.b.block,  paaAddr.b.ch,
            paaAddr.b.clst,   paaAddr.b.pageType,   paaAddr.b.ce,     paaAddr.b.lun  ));
        #endif

        infoDie = gNfInfo.numDie - 1;

        while (CHK_PU_VALID(infoDie, stream) == FALSE)
        {
            infoDie--;
        }

        sru = PLMTMGR(plmtID).paaL.ru;

        if (infoDie != pu)
        {
            DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
        }

        P2L_InfoPOR(paaAddr, stream, plmtID, msbPba);
    }
}

//-----------------------------------------------------------------------------
/**
    P2L Runtime
**/
//-----------------------------------------------------------------------------
void P2L_FillFlushCnt(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    uint32_t ru = plmtMgr->paaL.ru;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t plBmp = plmtMgr->validPlInfo[plmtMgr->puIdx].bmp;
    #endif
    P2LInfo_t *pP2LInfo = &gP2LInfo[P2L_INFO_ID(stream, gP2LFlushCnt[stream])];

    pP2LInfo->pba.wl       = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
    #if (VPINFO_ENABLE == TRUE)
    pP2LInfo->pba.plane    = FTL_GET_PLIDX(plBmp, 0);
    #else
    pP2LInfo->pba.plane    = 0;
    #endif
    pP2LInfo->pba.block    = ru;
    pP2LInfo->pba.die      = plmtMgr->puIdx;
    pP2LInfo->pba.pageType = (plmtMgr->paaL.page % gNfInfo.numProgUnit);
}

void P2L_SporRebuildFlush(Paa_t* dataPba, uint8_t stream, uint32_t plmtID) // dataPba
{
    FioReq_t* pReq;
    uint16_t ru      = dataPba->b.block, destStream, streamOrigin;
    uint16_t die     = LEH_TO_DIE(dataPba->b.lun, dataPba->b.ce, dataPba->b.ch);
    uint16_t page    = dataPba->b.page;
    uint8_t planeCnt = MAX_PL_PER_RU;

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;
    destStream = (stream == GC_STREAM_ID || stream == GC_STREAM_ID_CLOSE)? SRU_NODE_STRM(ru) : stream;
    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_P2LWRITE, gP2LFlushCnt[streamOrigin], plmtID, destStream); // BUFF2BE_SPOR_W
    pReq->reqHdr.die    = die;
    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plInfo     = PU_RU_NODE_V_PLINFO(die, ru);
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif
    pReq->sq.paaL.all32 = ru | (page << RU_BITS);
    pReq->sq.auxAddr    = ((uint32_t)gP2LAuxBufAddr);

    pReq->sq.raidCmd    = RAID_CMD_XOR;
    pReq->sq.raidGroup  = Raid_FindRaidGroup(streamOrigin, ru, (page / gNfInfo.numProgUnit));
    pReq->sq.bufAddr    = (gP2LFlushAddr[streamOrigin]) >> SSD_ADDR_SHIFT;



    if (stream == GC_STREAM_ID_CLOSE)
    {
        Buffer_OrderFlushReq(pReq, GC_STREAM_ID);
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[SPOR] GC CLOSE SRU P2L FLUSH\n"));
    }
    else
    {
        gP2LFlushCnt[stream]++;
        Buffer_OrderFlushReq(pReq, stream);
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[SPOR] Up|%8X Cnt|%3d\n",
        gUpdateIdx[stream], gP2LFlushCnt[stream]));
    }
}

void P2L_ProcRead(FtlFragPba4B_t pba, uint32_t die, uint32_t p2lTblIdx)
{
    FioReq_t* pReq;
    uint32_t waitPool, bmp;
    uint32_t p2lBufIdx, destStream = gGcStateInfo.stream, paaCnt = gNfInfo.numFrag;

    if (p2lTblIdx == P2L_TLC_INFO_TOTAL_IDX) p2lBufIdx = 0;
    else
    {
        p2lBufIdx = gP2LCheck.b.nextIssBufIdx;

        if (++gP2LCheck.b.nextIssBufIdx == PU_PER_PL_CNT) gP2LCheck.b.nextIssBufIdx = 0;
    }

    pReq                      = PlmtCtrl_PopFioReq(cReqMediaReadP2l, BUFF2BE_P2LREAD, p2lTblIdx, 0, destStream);
    pReq->sq.paaAddr          = (gFtlMsbEnable)? FTL_FillFioPaaAddr(pba, gP2LCheck.b.msbPba) : pba.all32;
    pReq->sq.paaCnt           = paaCnt;
    pReq->reqHdr.readFlowCtrl = cXferFwll;
    pReq->reqHdr.die          = die;
    pReq->sRu                 = gGcStateInfo.srcRu;
    pReq->sq.bufAddr          = ((uint32_t)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU]) >> SSD_ADDR_SHIFT;
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
    FIO_PushReq(waitPool, pReq);
    gP2LCheck.b.mediaIssueCnt++;

    // Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L] Pba|%8X wl|%3d pl|%1d blk|%4X die|%3X PT|%1d\n", pba.all32, pba.b.wl,
    //                                 pba.b.plane,
    //                                 pba.b.block,
    //                                 puId,
    //                                 pba.b.pageType));

    #if (ENABLE_GC == TRUE)
    GC_IncReadCount(gGcStateInfo.srcRu, paaCnt, GC_R_INC_P2L_READ);
    #endif
}

void P2L_ProcFlush(PlacementMgr_t* plmtMgr, uint8_t stream, uint32_t plmtID, uint8_t lastDie)
{
    FioReq_t* pReq;
    uint32_t bufAddr, planeSet, tblIdx;
    uint32_t ru      = plmtMgr->paaL.ru, destStream;
    uint32_t Format_Size;

    #if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
    uint32_t planeCnt = PLMT_STREAM_PU_VPCNT(plmtID, plmtMgr->puIdx);
    #else
    uint32_t planeCnt = MAX_PL_PER_RU;
    #endif

    destStream = (stream == GC_STREAM_ID)? gBadDieInfo[stream].destStream : stream;

    #if (FTL_UPDATE_VAC == TRUE)
    gDummyVac[stream] += (P2L_AU_PER_PL_CNT * planeCnt);
    if(planeCnt == 3)
    {
        gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= P2L_AU_PER_PL_CNT;
        // Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PL3 S|%d SRU|0x%4x totalCnt|%x DUMMY|%x F|%2d\n", stream, ru, gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt, gDummyVac[stream], gP2LFlushCnt[stream]));
    }

    if (lastDie == TRUE)
    {
        // Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] LSD S|%d SRU|0x%4x totalCnt|%x DUMMY|%x F|%2d\n", stream, ru, gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt, gDummyVac[stream], gP2LFlushCnt[stream]));
        PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, gDummyVac[stream]);
        gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gDummyVac[stream];
    }
    #endif

    P2L_FillFlushCnt(plmtMgr, stream);

    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_P2LWRITE, gP2LFlushCnt[stream], plmtID, destStream);
    pReq->reqHdr.die    = plmtMgr->puIdx;

    #if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
    pReq->sq.plInfo     = PLMT_STREAM_PU_VPINFO(plmtID, plmtMgr->puIdx);
    pReq->sq.gcP2l      = (stream == GC_STREAM_ID) ? TRUE : FALSE;
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    pReq->sq.gcP2l      = (stream == GC_STREAM_ID) ? TRUE : FALSE;
    #endif

    pReq->sq.paaL.all32 = ru | (plmtMgr->paaL.page << RU_BITS);
    pReq->sq.auxAddr    = ((uint32_t)gP2LAuxBufAddr);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t* pRaidReq = NULL;
    pReq->sq.raidCmd = RAID_CMD_XOR;
    if ((gRaidReqInfo->tail[stream]->sRuIdx == plmtMgr->paaL.ru) && (gRaidReqInfo->tail[stream]->wlIdx == (plmtMgr->paaL.page / gNfInfo.numProgUnit)))
    {
        pReq->sq.raidGroup = gRaidReqInfo->tail[stream]->raidGroup;
    }
    else
    {
        pReq->sq.raidGroup = Raid_FindRaidGroup(stream, plmtMgr->paaL.ru, (plmtMgr->paaL.page / gNfInfo.numProgUnit));
    }
    // pReq->sq.raidGroup  = gRaidReqInfo->tail[stream]->raidGroup;
    #endif

    if (lastDie == TRUE)
    {
        #if (METADATA_FUNC_SUPPORT == TRUE)
        MEM_COPY((uint32_t*)(gP2LFlushAddr[stream] + (((planeCnt * gNfInfo.numProgUnit) - 1) * PLMT_OPEN_STREAM_FMT_16K(stream))),
            &gP2LInfo[P2L_INFO_ID(stream, 0)], (sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM));
        #else
        MEM_COPY((uint32_t*)(gP2LFlushAddr[stream] + (((planeCnt * gNfInfo.numProgUnit) - 1) * gNfInfo.numFrag * ADU_SIZE)),
            &gP2LInfo[P2L_INFO_ID(stream, 0)], (sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM));
        #endif

        MEM_COPY(&gP2LTlcInfo[(plmtMgr->paaL.ru * MAX_P2L_TABLE_ALL_NUM)],
            &gP2LInfo[P2L_INFO_ID(stream, 0)], (sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM));
    }

    bufAddr = gP2LFlushAddr[stream];
    pReq->sq.bufAddr = (bufAddr >> SSD_ADDR_SHIFT);

    Buffer_OrderFlushReq(pReq, stream);
    // Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] FLSH SRU|0x%4X PU|%2d Idx|%3d\n", plmtMgr->paaL.ru, plmtMgr->puIdx, gP2LFlushCnt[stream]));
    gP2LFlushCnt[stream]++;

    if (gP2LFlushCnt[stream] > MAX_P2L_TABLE_NUM)
    {
        ASSERT(0);
    }
}

void P2L_TlcInfoInit(uint8_t stream)
{
    gUpdateIdx[stream]   = 0;
    gP2LFlushCnt[stream] = 0;
    gDummyVac[stream]    = 0;
}

uint8_t P2L_FlushReq(PlacementMgr_t* plmtMgr, uint32_t plmtID, uint8_t stream)
{
    uint8_t  nextPu    = TRUE;
    uint32_t plmPU     = plmtMgr->puIdx;
    uint32_t P2LPu     = PU_NUM_PER_SPU - 2;
    uint32_t P2LInfoPu = PU_NUM_PER_SPU - 1;
    uint32_t raidDie;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    raidDie     = gBadDieInfo[stream].raidDie;
    P2LPu       = gBadDieInfo[stream].lastP2LDie;
    P2LInfoPu   = gBadDieInfo[stream].p2LInfoDie;
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (plmPU != raidDie)
    #endif
    {
        if ((plmtMgr->paaL.page == (TLC_PAGE_NUM - gNfInfo.numProgUnit)) && (plmPU == P2LInfoPu))
        {
            uint32_t *pP2Linfo = &gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;

            if (gUpdateIdx[stream])
            {
                *pP2Linfo++ = gUpdateIdx[stream];
                *pP2Linfo++ = plmPU;
                Debug_Log(cLogMediaFtlLut, cLogDebug, ("[P2L ] FLSH DATA TO INFO SRU|0x%4X PU|%2d Upd|%d\n",
                    plmtMgr->paaL.ru, plmPU, gUpdateIdx[stream]));
            }
            else
            {
                *pP2Linfo++ = gUpdateIdx[stream];
                *pP2Linfo++ = P2LPu;
            }
            gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx = (gP2LFlushCnt[stream] + 1);
            P2L_ProcFlush(plmtMgr, stream, plmtID, TRUE);
            P2L_TlcInfoInit(stream);
        }
        else if ( ((plmtMgr->paaL.page == (TLC_PAGE_NUM - gNfInfo.numProgUnit)) && (plmPU == P2LPu)) ||
            ((gUpdateIdx[stream] >= MAX_CNT_PER_DIE) && (gShutdownInfo.status == RUN_TIME)) )
        {
            #if 0
            if ((plmtMgr->paaL.page == (TLC_PAGE_NUM - gNfInfo.numProgUnit)) && (plmPU == P2LPu))
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] FLSH LAST DATA SRU|0x%4X PU|%2d Upd|%3d\n",
                    plmtMgr->paaL.ru, plmPU, gUpdateIdx[stream]));
            }
            #endif
            P2L_ProcFlush(plmtMgr, stream, plmtID, FALSE);
            #if (VPINFO_ENABLE == TRUE)
            uint32_t vpCnt   = PLMT_STREAM_PU_VPCNT(plmtID, plmPU);
            uint32_t dataCnt = (vpCnt * MAX_CNT_PER_PL);
            if ((vpCnt == (gNfInfo.numPlane - 1)) && (gUpdateIdx[stream] > dataCnt))
            {
                uint32_t addr = gP2LFlushAddr[stream];

                gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                #if (METADATA_FUNC_SUPPORT == TRUE)
                MEM_COPY((uint32_t*)(gP2LFlushAddr[stream]),
                         (uint32_t*)(addr + (((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit) * PLMT_OPEN_STREAM_FMT_16K(stream))),
                            PLMT_OPEN_STREAM_FMT_16K(stream) * gNfInfo.numProgUnit);
                #else
                MEM_COPY((uint32_t*)(gP2LFlushAddr[stream]),
                         (uint32_t*)(addr + (((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit) * gNfInfo.numFrag * ADU_SIZE)),
                            PLMT_OPEN_STREAM_FMT_16K(stream) * gNfInfo.numProgUnit);
                #endif
                if (gUpdateIdx[stream] > dataCnt) gUpdateIdx[stream] -= dataCnt;
            }
            else
            #endif
            {
                gUpdateIdx[stream]    = 0;
                gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
            }
        }
        else
        {
            nextPu = FALSE;
        }
    }

    return nextPu;
}

void P2L_UpdatePba(uint32_t plmtID, PlacementMgr_t *plmtMgr, uint16_t ru, uint8_t stream)
{
    P2LPba4B_t pba;
    AcrLbaInfo_t* addr;
    uint32_t   tblIdx, tblUpd, updateIdx;
    #if (VPINFO_ENABLE == TRUE)
    uint32_t   planeCnt = PLMT_STREAM_PU_VPCNT(plmtID, plmtMgr->puIdx);
    uint32_t   p3Idx    = (planeCnt == gNfInfo.numPlane)? gNfInfo.numPlane : FFS((~(PLMT_STREAM_PU_VPBMP(plmtID, plmtMgr->puIdx)) & FTL_PLBMP_MASK));
    #endif
    uint32_t   idx = P2L_UPD_PBA(stream);
    P2LPba4B_t *pP2LBuff = &gP2LUpdPba[idx];
    AcrLbaInfo_t data[ACR_MAX_AU_CNT_PER_WL];

    pba.wl       = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
    pba.pageType = 0;
    pba.block    = ru;
    pba.die      = plmtMgr->puIdx;
    pba.plane    = 0;
    *pP2LBuff    = pba;

    updateIdx = gUpdateIdx[stream];
    tblIdx    = updateIdx / P2L_ALIGN_16K;
    tblUpd    = updateIdx % P2L_ALIGN_16K;

    #if (VPINFO_ENABLE == TRUE)
    // if(planeCnt != gNfInfo.numPlane)
    // {
    //     Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] UPD 3PL SRU|0x%4X WL|%3d PU|%2d Idx|%1d\n", ru, pba.wl, plmtMgr->puIdx, p3Idx));
    // }
    uint32_t auId = 0, plane;
    for (uint32_t dataId = 0; dataId < ACR_MAX_AU_CNT_PER_WL; dataId++)
    {
        plane = ((dataId >> gNfInfo.bitsFrag) & gNfInfo.maskPlane);
        if(plane == p3Idx)
        {
            data[dataId].laa  = DWORD_MASK;
            data[dataId].nsId = BYTE_MASK;
        }
        else
        {
            data[dataId].laa  = gAuxDtcmBuff[AUXBUF_OFST(stream, auId)].wr.laa;
            data[dataId].nsId = gAuxDtcmBuff[AUXBUF_OFST(stream, auId)].wr.nsId;
            auId++;
        }
        // if(planeCnt != gNfInfo.numPlane)
        // {
        //     Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] Idx|%2d aux|%2d PL|%1d N|%2X Laa|%8X\n",
        //         dataId, auId, plane, data[dataId].nsId, data[dataId].laa));
        // }
    }
    #else
    for (uint32_t auId = 0; auId < ACR_MAX_AU_CNT_PER_WL; auId++)
    {
        data[auId].laa  = gAuxDtcmBuff[AUXBUF_OFST(stream, auId)].wr.laa;
        data[auId].nsId = gAuxDtcmBuff[AUXBUF_OFST(stream, auId)].wr.nsId;
    }
    #endif
    // addr      = &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)];
    addr = (AcrLbaInfo_t*)&data[0];

    ((P2LTable_t*)((uint32_t)gP2LFlushAddr[stream] + tblIdx * PLMT_OPEN_STREAM_FMT_16K(stream)))->idx[tblUpd].pba = gP2LUpdPba[idx];
    MEM_COPY(&((P2LTable_t*)((uint32_t)gP2LFlushAddr[stream] + tblIdx * PLMT_OPEN_STREAM_FMT_16K(stream)))->idx[tblUpd].data[0], addr, (sizeof(AcrLbaInfo_t) * P2L_AUCNT_PER_PU));
    updateIdx++;
    gUpdateIdx[stream] = updateIdx;

    if (gUpdateIdx[stream] >= (MAX_CNT_PER_DIE + 2))
    {
        ASSERT(0);
    }
}

FtlFragPba4B_t P2L_PbaFillFragPba(P2LPba4B_t pba)
{
    FtlFragPba4B_t fragPba = {0};

    fragPba.b.clst      = 0;
    fragPba.b.pageType  = pba.pageType;
    fragPba.b.plane     = pba.plane;
    fragPba.b.block     = pba.block;
    if (gFtlMsbEnable)
    {
        fragPba.msb.wl  = pba.wl;
        fragPba.msb.ch  = DIE_TO_CH(pba.die);
        fragPba.msb.ce  = DIE_TO_CE(pba.die);
        fragPba.msb.lun = DIE_TO_LN(pba.die);
    }
    else
    {
        fragPba.b.wl    = pba.wl;
        fragPba.b.ch    = DIE_TO_CH(pba.die);
        fragPba.b.ce    = DIE_TO_CE(pba.die);
        fragPba.b.lun   = DIE_TO_LN(pba.die);
    }
    return fragPba;
}

void P2L_PbaToFragPba(void)
{
    P2LPba4B_t pba = gP2LInfoRead[gP2LCheck.b.tblCnt].pba;

    gP2LCheck.pba      = P2L_PbaFillFragPba(pba);
    gP2LCheck.b.msbPba = (gFtlMsbEnable)? (pba.wl >> FTL_FRAG_16T_WL_BITS) : 0;
    gP2LCheck.b.plIdx  = 0;
}
//-----------------------------------------------------------------------------
/**
    P2L Shutdown
**/
//-----------------------------------------------------------------------------
void P2L_FillP2LInfo(PlacementMgr_t* plmtMgr, uint8_t stream, bool isShutDown)
{
    uint32_t flushIdx;
    uint32_t puId = plmtMgr->puIdx, raidDie;
    #if (VPINFO_ENABLE == TRUE)
    uint32_t planeCnt = plmtMgr->validPlInfo[puId].cnt;
    #else
    uint32_t planeCnt = MAX_PL_PER_RU;
    #endif

    flushIdx = planeCnt * MAX_CNT_PER_PL;
    if (gUpdateIdx[stream] >= flushIdx)
    {
        puId = gBadDieInfo[stream].p2LInfoDie;
        gUpdateIdx[stream] -= flushIdx;
        Debug_Log( cLogMediaFtlLut, cLogInfo, ("[SHUT] P2L DATA TO INFO PU|0x%3X WL|%3d UPD|%d\n",
            puId, (plmtMgr->paaL.page / gNfInfo.numProgUnit), gUpdateIdx[stream]));

        uint32_t addr = gP2LFlushAddr[stream];
        gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());

        #if (METADATA_FUNC_SUPPORT == TRUE)
        MEM_COPY((uint32_t*)(gP2LFlushAddr[stream]),
                 (uint32_t*)(addr + (((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit) * PLMT_OPEN_STREAM_FMT_16K(stream))),
                PLMT_OPEN_STREAM_FMT_16K(stream) * gNfInfo.numProgUnit);
        #else
        MEM_COPY((uint32_t*)(gP2LFlushAddr[stream]),
                    (uint32_t*)(addr + (((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit) * gNfInfo.numFrag * ADU_SIZE)),
                    PLMT_OPEN_STREAM_FMT_16K(stream) * gNfInfo.numProgUnit);
        #endif
        gP2LResetAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
        MEM_COPY((uint32_t*)gP2LResetAddr[stream], (uint32_t*)gP2LFlushAddr[stream], (CACHE_MAXIMUM_SIZE * MAX_AU_CNT_PER_WL));
    }
    else
    {
        gP2LResetAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
        MEM_COPY((uint32_t*)gP2LResetAddr[stream], (uint32_t*)gP2LFlushAddr[stream], (CACHE_MAXIMUM_SIZE * MAX_AU_CNT_PER_WL));
        gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
    }

    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32    = gUpdateIdx[stream];
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32     = puId;
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx = (gP2LFlushCnt[stream] + 1);

    #if (P2L_DEBUG_SHUTDOWN == TRUE)
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L SD] gUpdateIdx  |%6d\n", gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32      ));
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L SD] lastTblDie  |%6d\n", gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32       ));
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L SD] gP2LFlushCnt|%6d\n", gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx   ));
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L SD] totalCnt    |0x%8X\n", gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt));
    #endif
    gUpdateIdx[stream] = 0;
}

ATTR_ALWAYS_INLINE uint32_t P2L_FastPeekQueue()
{
    uint32_t value;

    value = gP2LPendQueue[cP2lWaitAcrJob][gP2LPendJobHead[cP2lWaitAcrJob]];

    return value;
}

ATTR_ALWAYS_INLINE void P2L_PopPendQueue()
{
    gP2LPendJobCount[cP2lWaitAcrJob]--;

    if(++gP2LPendJobHead[cP2lWaitAcrJob] >= (P2L_CHK_TAA_BUFFER_CNT + 1))  gP2LPendJobHead[cP2lWaitAcrJob] = 0;
}

ATTR_ALWAYS_INLINE void P2L_PushPendQueue(uint8_t value)
{
    gP2LPendQueue[cP2lWaitAcrJob][gP2LPendJobTail[cP2lWaitAcrJob]] = value;
    gP2LPendJobCount[cP2lWaitAcrJob]++;

    ASSERT(gP2LPendJobCount[cP2lWaitAcrJob] <= P2L_CHK_TAA_BUFFER_CNT);

    if(++gP2LPendJobTail[cP2lWaitAcrJob] >= (P2L_CHK_TAA_BUFFER_CNT + 1))  gP2LPendJobTail[cP2lWaitAcrJob] = 0;
}

DRAM_CODE void P2L_ShutdownP2L(PlacementMgr_t* plmtMgr, uint32_t plmtID, uint8_t stream, uint8_t isShutDown)
{
    // P2L Nml shutdown: Die 1
    P2L_ProcFlush(plmtMgr, stream, plmtID, FALSE);

    P2L_FillP2LInfo(plmtMgr, stream, isShutDown);
    PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);

    // P2L Nml shutdown: Die 2
    P2L_ProcFlush(plmtMgr, stream, plmtID, TRUE);
    P2L_TlcInfoInit(stream);

    // if (isShutDown)
    {
        #if (FTL_ENABLE_POR == TRUE)
        uint32_t ru      = plmtMgr->paaL.ru;

        #if (VPINFO_ENABLE == TRUE)
        uint8_t plBmp    = plmtMgr->validPlInfo[plmtMgr->puIdx].bmp;
        uint8_t planeCnt = PU_RU_NODE_V_PLCNT(plmtMgr->puIdx, ru);
        #endif

        SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].blk    = ru;
        SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].page   = plmtMgr->paaL.page;
        SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die    = plmtMgr->puIdx;

        #if (VPINFO_ENABLE == TRUE)
        SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane  = (plBmp == FTL_PLBMP_MASK)? (MAX_PL_PER_RU - 1) : FTL_GET_PLIDX(plBmp, FTL_PLBMP_LASTIDX);
        #else
        SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane  = (MAX_PL_PER_RU - 1); // last Plane
        #endif

        #if (P2L_DEBUG_SHUTDOWN == TRUE)
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L SD] Half complete: stream|%2d pu|%2d plmtID|%3d pg|0x%4x Pl|0x%2x B|0x%3x D|0x%3x\n",
            stream, ((plmtID - stream) / MAX_STREAM_NUM), plmtID,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].page,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].plane,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].blk,
            SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die  ));
        #endif

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        uint32_t raidDie;

        raidDie = gBadDieInfo[stream].raidDie;

        if (raidDie == (gNfInfo.numDie - 1))
        {
            ASSERT(SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die == gBadDieInfo[stream].p2LInfoDie);
        }
        else
        #endif
        {
            ASSERT(SYSINFO->d.FtlData.d.P2LInfoPba[plmtID].die == gBadDieInfo[stream].p2LInfoDie);
        }
        // aux gc;
        SYSINFO->d.FtlData.d.P2LInfo[stream].updateIdx = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
        SYSINFO->d.FtlData.d.P2LInfo[stream].lastDie   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
        SYSINFO->d.FtlData.d.P2LInfo[stream].flushCnt  = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;
        SYSINFO->d.FtlData.d.P2LInfo[stream].totalCnt  = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt;
        #endif

        P2L_RestoreInfo(stream);

        if ((isShutDown == FALSE) && (stream == GC_STREAM_ID))
        {
            gGcErrorInfo.p2lRestore = TRUE;
        }
    }

    PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, isShutDown);
}

//-----------------------------------------------------------------------------
/**
    P2L GC
**/
//-----------------------------------------------------------------------------
uint8_t P2L_TaaCheckBufAloc(void)
{
    uint32_t checkBmp;
    uint8_t  idx      = BYTE_MASK;

    for (uint32_t i = 0; i < P2L_CHK_TAA_BMP_CNT; i++)
    {
        checkBmp    = gP2lTaaChkMgr.checkBmp[i];

        if (checkBmp)
        {
            idx = GET_FIRST_ACT_BIT_FROM_BMP(checkBmp);
            gP2lTaaChkMgr.checkBmp[i] &= ~(BIT(idx));
            idx += (i * 32);
            break;
        }

    }
    if (idx == BYTE_MASK) ASSERT(0);
    gP2LTaaCheck[idx].all   = 0;
    gP2lTaaChkMgr.checkCnt--;

    return idx;
}

void P2L_TaaCheckBufRel(const uint8_t idx)
{
    uint32_t group = idx >> 5;

    gP2lTaaChkMgr.checkBmp[group] |= (BIT(idx & 31));
    gP2lTaaChkMgr.checkCnt++;
    if (gP2lTaaChkMgr.checkCnt > P2L_CHK_TAA_BUFFER_CNT * P2L_CHK_TAA_BMP_CNT) ASSERT(0);
}

static void P2L_InitAcrJob(AcrP2lJob_t* pP2lAcrJob, uint16_t servRu, FtlFragPba4B_t oldPba, uint8_t upPage)
{
    pP2lAcrJob->servRu      = servRu;
    pP2lAcrJob->upPage      = upPage;
    pP2lAcrJob->currReadIdx = 0;
    pP2lAcrJob->srcDone     = FALSE;
    pP2lAcrJob->gcProcDone  = FALSE;
    pP2lAcrJob->validBmp    = 0;
    pP2lAcrJob->oldPba      = oldPba;
}

#if (P2L_TAA_READ_FRAG == TRUE)
ATTR_ALWAYS_INLINE uint8_t P2L_TaaReadFragId(const uint8_t bufIdx, const uint8_t servId, const uint32_t entry, const uint8_t seqCnt)
{
    TaaSqEntry_t* pTaaSq = NULL;

    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

    if (pTaaSq != NULL)
    {
        uint64_t taaAddr;
        TAACMD_t cmd = {0};

        cmd.common.opCode       = cTAA_ReadFrag;
        cmd.p2l.buffIdx         = bufIdx;
        cmd.p2l.servId          = servId;
        cmd.p2l.seqCnt          = seqCnt;
        taaAddr                 = TAA_ADDR_CONVERT((uint64_t)&gFtlTable[entry]);

        pTaaSq->field.FUNCTION  = cTaaRandomRead;
        pTaaSq->field.CMD_ID    = cmd.all16;
        pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
        pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);

        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);

        gP2LTaaCheck[bufIdx].readFrag.fragRIssueCnt += seqCnt;
        gP2LCheck.b.taaCnt++;

        #if (ENABLE_GC == TRUE)
        GC_IncReadCount(gGcStateInfo.srcRu, seqCnt, GC_R_INC_TAA_FRAG);
        #endif
        gTaaCnt--;
    }
    else
    {
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[FTL ] ListTestCheck pTaaSq = NULL\n"));
        ASSERT(0);
    }
    return BMSG_CMD_COMPLETE;
}
#endif

uint8_t P2L_TaaListCheck(const uint8_t bufIdx)
{
    TaaSqEntry_t* pTaaSq = NULL;
    uint32_t      taaCnt = gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt;

    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

    if (pTaaSq != NULL)
    {
        // issue TAA test and check
        uint64_t addr0, addr1;
        TAACMD_t cmd = {0};

        MEM_CLR(&pTaaSq->field.WR_RD_DATA_OR_MASK, (sizeof(uint32_t) * 3));
        cmd.common.opCode   = cTAA_CheckList;
        cmd.p2l.buffIdx     = bufIdx;

        addr0 = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)&gP2LTaaCheck[bufIdx].target[0]));  // L2P addr
        addr1 = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)&gP2LTaaCheck[bufIdx].oldPba[0]));  // Expect Buffer Addr(old pba)

        pTaaSq->field.FUNCTION  = cTaaListTestCheck;
        pTaaSq->field.LIST_LEN  = taaCnt;
        pTaaSq->field.CMD_ID    = cmd.all16;
        pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
        pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
        pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
        pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);

        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);

        gP2LCheck.b.taaCnt++;
        gTaaCnt--;
    }
    else
    {
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[FTL ] ListTestCheck pTaaSq = NULL\n"));
        ASSERT(0);
    }
    return BMSG_CMD_COMPLETE;
}

ATTR_ALWAYS_INLINE uint8_t P2L_CheckValid(const uint8_t checkCnt, P2LBuffer_t* info)
{
    FtlFragPba4B_t  oldPba[P2L_ACR_UPDATE_COUNT];   // 4
    AcrLbaInfo_t      data[P2L_ACR_UPDATE_COUNT];   // 8
    uint32_t        entry, nextEntry, nextLaa, nextNsid;
    uint32_t        taaCnt  = 0, bufIdx, seqCnt = 1, servCnt = 0, p2lBufIdx, invalidCnt = 0, nsId, laa;
    bool            alocBuf = FALSE, issueTaa = FALSE;

    for(uint32_t index = 0 ; index < checkCnt; index++)
    {
        nsId    = info->data[index].nsId;
        laa     = info->data[index].laa;

        if (laa >= GC_DUMMY_MASK) continue;
        else if (nsId >= FTL_NS_TOTAL_COUNT)
        {
            p2lBufIdx = gP2LCheck.b.currBufIdx;
            D_PRINTF("[P2L ] bufIdx|%d idx|%d acrIdx|%d\n" ,p2lBufIdx , gP2LCheck.b.index  , index);
            Debug_Log( cLogMediaFtlLut, cLogError, ("[P2L ] T|%8X.%8X Tbl|%3d Idx|%2d Pba|%8X RU|0x%4x WL|%3X CH.CE.LUN|%1X.%1d.%1d Pt|%1d Pl|%1d\n",
                gP2LCheck.totalCnt, gP2LCheck.b.count, gP2LCheck.b.tblCnt, gP2LCheck.b.index, gP2LCheck.pba,
                gP2LCheck.pba.b.block, gP2LCheck.pba.b.wl, gP2LCheck.pba.b.ch, gP2LCheck.pba.b.ce,
                gP2LCheck.pba.b.lun, gP2LCheck.pba.b.pageType, gP2LCheck.pba.b.plane));

            Debug_Log( cLogMediaFtlLut, cLogError, ("[P2L ] SRU|0x%4x N|%X Laa|%8X NSID Error >= %2x\n",
                gGcStateInfo.srcRu, nsId,
                laa, FTL_NS_TOTAL_COUNT));

            gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];

            for (uint32_t i =  0 ; i < 24 ; i++)
            {
                D_PRINTF("[P2L ] %d %8X %d\n",i,gP2LTblRead->idx[gP2LCheck.b.index].data[i].laa,gP2LTblRead->idx[gP2LCheck.b.index].data[i].nsId);
            }
            Debug_DumpMemU32((uint32_t)&gP2LTblRead->idx[gP2LCheck.b.index], 128);
            if(gP2LCheck.b.currBufIdx == 1) Debug_Log( cLogMediaFtlLut, cLogError, ("[P2L ] 5\n"));

            #if (LUT_TRACELOG_ENABLE == TRUE)
            TraceP2LAuxRead_t traceSsLog;
            traceSsLog.logId       = 0xAABBEE00;
            traceSsLog.sru         = gP2LCheck.totalCnt;
            traceSsLog.param1      = gP2LCheck.b.count;
            traceSsLog.param2      = gP2LCheck.b.tblCnt;
            traceSsLog.param3      = gP2LCheck.b.index;
            traceSsLog.param4      = gP2LCheck.pba.all32;
            TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceP2LAuxRead_t));
            traceSsLog.logId       = 0xAABBEE01;
            traceSsLog.sru         = gP2LTblRead->idx[gP2LCheck.b.index].data[0].nsId;
            traceSsLog.param1      = gP2LTblRead->idx[gP2LCheck.b.index].data[1].nsId;
            traceSsLog.param2      = gP2LTblRead->idx[gP2LCheck.b.index].data[2].nsId;
            traceSsLog.param3      = gP2LTblRead->idx[gP2LCheck.b.index].data[3].nsId;
            traceSsLog.param4      = gP2LTblRead->idx[gP2LCheck.b.index].data[4].nsId;
            TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceP2LAuxRead_t));
            traceSsLog.logId       = 0xAABBEE02;
            traceSsLog.sru         = gP2LTblRead->idx[gP2LCheck.b.index].data[0].laa;
            traceSsLog.param1      = gP2LTblRead->idx[gP2LCheck.b.index].data[1].laa;
            traceSsLog.param2      = gP2LTblRead->idx[gP2LCheck.b.index].data[2].laa;
            traceSsLog.param3      = gP2LTblRead->idx[gP2LCheck.b.index].data[3].laa;
            traceSsLog.param4      = gP2LTblRead->idx[gP2LCheck.b.index].data[4].laa;
            TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceP2LAuxRead_t));
            #endif

            ASSERT(0);
        }

        if (alocBuf == FALSE)
        {
            bufIdx  = P2L_TaaCheckBufAloc();
            alocBuf = TRUE;

            gP2LTaaCheck[bufIdx].servRu = gGcStateInfo.srcRu;
        }

        oldPba[taaCnt] = info->oldPba[index];
        //oldMsb[taaCnt] = info->oldMsb[index];
        data[taaCnt]   = info->data[index];

        entry    = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);

        if (index != (checkCnt - 1))
        {
            nextLaa  = info->data[(index + 1)].laa;
            nextNsid = info->data[(index + 1)].nsId;
            #if (TCG_ENABLE)
            if ((nextLaa < GC_DUMMY_MASK) && (nextNsid != FTL_TCG_NSID))
            #else
            if (nextLaa < GC_DUMMY_MASK)
            #endif
            {
                nextEntry = FTL_ROOT_START_ENTRY(nextNsid) + (nextLaa >> FTL_ENTRY_COUNT_BIT);

                if (entry == nextEntry)
                {
                    seqCnt++;
                }
                else
                {
                    issueTaa = TRUE;
                }
            }
            else
            {
                issueTaa = TRUE;
            }
        }
        else
        {
            issueTaa = TRUE;
        }

        taaCnt++;

        if (issueTaa == TRUE)
        {
            #if (P2L_TAA_READ_FRAG == TRUE)
            P2L_TaaReadFragId(bufIdx, (taaCnt - seqCnt), entry, seqCnt);
            #else
            uint64_t    taaAddr;
            uint32_t    fragId, servId = (taaCnt - seqCnt);
            bool        noFrag = FALSE;

            #if (TCG_ENABLE)
            fragId = (nsId != FTL_TCG_NSID)? gFtlTable[entry] : (FTL_TCG_FRAG + (laa >> FTL_ENTRY_COUNT_BIT));
            #else
            fragId = gFtlTable[entry];
            #endif
            if (fragId >= FTL_UNC)
            {
                fragId   = 0;
                entry    = 0;
                noFrag   = TRUE;
            }

            GC_IncReadCount(gGcStateInfo.srcRu, seqCnt, GC_R_INC_TAA_FRAG);

            gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt += seqCnt;

            while (seqCnt--)
            {
                if (noFrag == FALSE)
                {
                    servCnt++;
                }
                else
                {
                    data[servId].laa = DWORD_MASK;
                    #if (P2L_TAA_READ_FRAG == FALSE)
                    invalidCnt++;
                    #endif
                }

                taaAddr = FTL_PBA_ADDR(fragId, FTL_GET_2N_MOD(data[servId].laa, FTL_ENTRY_COUNT));
                taaAddr = TAA_ADDR_CONVERT(taaAddr);
                gP2LTaaCheck[bufIdx].target[servId] = taaAddr;

                servId++;
            }

            #endif
            seqCnt   = 1;
            issueTaa = FALSE;
        }
    }

    if (taaCnt)
    {
        MEM_COPY(&gP2LTaaCheck[bufIdx].oldPba[0], &oldPba[0], (sizeof(FtlFragPba4B_t) * taaCnt));
        MEM_COPY(&gP2LTaaCheck[bufIdx].data[0]  , &data[0]  , (sizeof(AcrLbaInfo_t)   * taaCnt));
        gP2LTaaCheck[bufIdx].oldMsb = info->oldMsb;;
    }

    #if (P2L_TAA_READ_FRAG == FALSE)
    if (servCnt)
    {
        P2L_TaaListCheck(bufIdx);
    }
    else
    {
        if(alocBuf) P2L_TaaCheckBufRel(bufIdx);
        GC_DecReadCount(gGcStateInfo.srcRu, invalidCnt, GC_R_DEC_TAA_FRAG);
    }
    #endif

    if (taaCnt) return BMSG_CMD_COMPLETE;
    else        return BMSG_CMD_POSTPONE;
}

ATTR_ALWAYS_INLINE void P2L_TaaReadFragCmplt(uint32_t fragId, const uint8_t bufIdx, uint8_t servId, uint8_t seqCnt)
{
    uint32_t entryIdx;

    gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt += seqCnt;

    while (seqCnt--)
    {
        if (fragId >= FTL_UNC)
        {
            fragId   = 0;
            entryIdx = 0;
            gP2LTaaCheck[bufIdx].data[servId].laa = DWORD_MASK;
        }
        else
        {
            entryIdx = FTL_GET_2N_MOD(gP2LTaaCheck[bufIdx].data[servId].laa, FTL_ENTRY_COUNT);
        }

        gP2LTaaCheck[bufIdx].target[servId] = (uint64_t)TAA_ADDR_CONVERT(FTL_PBA_ADDR(fragId, entryIdx));
        servId++;
    }

    if (gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt == gP2LTaaCheck[bufIdx].readFrag.fragRIssueCnt)
    {
        #if (P2L_TAA_COMPARE)
        P2L_TaaListCheck(bufIdx);
        #else

        if  ((gP2LPendJobCount[cP2lWaitAcrJob]) || \
                (P2L_TaaCheckCmplt(DWORD_MASK, gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt, bufIdx) == FALSE))
        {
            uint32_t pendValue = ((gP2LTaaCheck[bufIdx].readFrag.fragRDoneCnt << ACR_MAX_AU_CNT_PER_OLD_CMD) | ((DWORD_MASK) & (BIT(ACR_MAX_AU_CNT_PER_OLD_CMD) - 1)));
            gP2LTaaCheck[bufIdx].all = pendValue;
            P2L_PushPendQueue(bufIdx);

            gP2LCheck.b.chkPendCnt++;
        }
        #endif
    }
    gP2LCheck.b.taaCnt--;
}

bool P2L_TaaCheckCmplt(uint32_t status, const uint8_t p2lCnt, const uint8_t bufIdx)
{
    AcrP2lJob_t*    pP2lAcrJob      = NULL;
    uint32_t        servRu, jobOfst = 0, dummyCnt = 0, laa;
    FtlFragPba4B_t  oldPba;
    bool            srcDone         = FALSE, msbEnable = gFtlMsbEnable, msbNotMatch;

    if ( ((status) || (gP2LCheck.b.srcDone) || ((gP2LCheck.b.forceDone == TRUE))) && (ACR_FAST_PEEK_P2L_JOB(ACR_OLD_INFO_FREE_POOL) == 0) )
    {
        return (FALSE);
    }

    servRu = gP2LTaaCheck[bufIdx].servRu;

    if (gP2LCheck.b.check == FALSE)
    {
        oldPba = gP2LTaaCheck[bufIdx].oldPba[0];

        if (gP2LCheck.b.forceDone == TRUE)
        {
            GC_DecReadCount(servRu, p2lCnt, GC_R_DEC_TAA_FRAG);

            if ((gP2LCheck.b.taaCnt == 0) && (gP2LCheck.b.chkPendCnt == 0) && (gP2LCheck.b.mediaIssueCnt == 0))
            {
                gP2LCheck.b.forceDone   = FALSE;
                gP2LCheck.b.srcDone     = TRUE;
                Debug_Log(cLogGc, cLogInfo, ("[P2L ] SRU|0x%4x forceDone\n", servRu));
                goto srcDoneCheck;
            }
            P2L_TaaCheckBufRel(bufIdx);
            return (TRUE);
        }
    }

    for(uint32_t i = 0 ; i < p2lCnt; i++)
    {
        laa = gP2LTaaCheck[bufIdx].data[i].laa;

        if ((status & 1) && (laa != DWORD_MASK)) //match invalid vac for old pba
        {
            #if (ACR_MSB_CHK_AT_LUT == FALSE)
            if (msbEnable)
            {
                uint64_t l2pAddr;
                uint32_t fragId, fragEntry, msbPba;

                l2pAddr     = (gP2LTaaCheck[bufIdx].target[i] & (uint64_t)0x1FFFFFFFFF) - gFtlFragStartAddr;
                l2pAddr     = l2pAddr >> 2;
                fragId      = l2pAddr >> FTL_ENTRY_COUNT_BIT;
                fragEntry   = l2pAddr & (FTL_ENTRY_COUNT - 1);
                msbPba      = FTL_MSB_CHK_BMP(fragId, fragEntry)? 1 : 0;

                if (gP2LTaaCheck[bufIdx].oldMsb != msbPba)
                {
                    msbNotMatch = TRUE;
                }
                else
                {
                    msbNotMatch = FALSE;
                }
            }
            else
            #endif
            {
                msbNotMatch = FALSE;
            }

            if (msbNotMatch)
            {
                dummyCnt++;
                status >>= 1;
                continue;
            }

            if (pP2lAcrJob == NULL)
            {
                pP2lAcrJob = ACR_PopP2lJobHead(ACR_OLD_INFO_FREE_POOL);
                P2L_InitAcrJob(pP2lAcrJob, servRu, gP2LTaaCheck[bufIdx].oldPba[0], gP2LTaaCheck[bufIdx].oldMsb);
            }

            pP2lAcrJob->validBmp |= BIT(i);
            pP2lAcrJob->lbaInfo[jobOfst].laa    = laa;
            pP2lAcrJob->lbaInfo[jobOfst].nsId   = gP2LTaaCheck[bufIdx].data[i].nsId;
            // pP2lAcrJob->lbaInfo[jobOfst].fragId = fragId;
            jobOfst++;
        }
        else
        {
            dummyCnt++;
        }

        status >>= 1;
    }

    if (dummyCnt) GC_DecReadCount(servRu, dummyCnt, GC_R_DEC_TAA_COMPARE);

    srcDoneCheck :

    if ((gP2LCheck.b.srcDone) && (gP2LCheck.b.taaCnt == 0) && (gP2LCheck.b.chkPendCnt == 0))
    {
        if (pP2lAcrJob == NULL)
        {
            pP2lAcrJob = ACR_PopP2lJobHead(ACR_OLD_INFO_FREE_POOL);
            P2L_InitAcrJob(pP2lAcrJob, servRu, gP2LTaaCheck[bufIdx].oldPba[0], gP2LTaaCheck[bufIdx].oldMsb);
        }

        pP2lAcrJob->srcDone = TRUE;
    }

    if (pP2lAcrJob != NULL)
    {
        ACR_PushP2lJobTail(ACR_OLD_INFO_GCR_POOL, pP2lAcrJob);

        if (pP2lAcrJob->srcDone == TRUE)
        {
            if (gP2LCheck.b.srcDone) gP2LCheck.b.srcDone = FALSE;
            if (gGcStateInfo.srcDone == FALSE) gGcStateInfo.srcDone = TRUE;

            gP2LCheck.b.step    = P2L_READ_INFO;
            gP2LCheck.b.check   = FALSE;
            gP2LCheck.b.count   = 0;
        }
    }

    P2L_TaaCheckBufRel(bufIdx);

    return (TRUE);
}

bool P2L_Sort(void)
{
    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
    P2LPba4B_t      pba[P2L_4PLANE];
    #endif
    P2LPba4B_t      p2lPba;
    FtlFragPba4B_t  oldPba;
    P2LBuffer_t     info;
    uint32_t        p2lStatus, index = gP2LCheck.b.index, goalWl, chkIdx = 0, status = BMSG_CMD_COMPLETE, plCnt = MAX_PL_PER_RU, checkCnt = plCnt * TLC_VALID_ADU_PER_PL, progUnit, fragNum;
    uint32_t        nextData = FALSE, msbPba = 0, p2lBufIdx = gP2LCheck.b.currBufIdx, issueMedia = FALSE;

    if (p2lBufIdx == 0xF)
    {
        if (((BIT(gP2LCheck.b.nextChkBufIdx)) & gP2LCheck.b.mediaDoneBmp) != 0)
        {
            p2lBufIdx = gP2LCheck.b.currBufIdx = gP2LCheck.b.nextChkBufIdx;
            if (++gP2LCheck.b.nextChkBufIdx == PU_PER_PL_CNT) gP2LCheck.b.nextChkBufIdx = 0;
        }
        else return (FALSE);
    }

    //Ready to read aux
    if ((gP2LCheck.errorBmp & (BIT(p2lBufIdx))) != 0)
    {
        //#if (P2L_AUX_TEST_DUMP == TRUE)
        D_PRINTF("[P2L ] error Issue!! in bmp %d\n" , gP2LCheck.b.currBufIdx);
        //#endif
        P2l_LastPbaJumpNext(&gP2LCheck.lastPlLastPba , gP2LCheck.b.currBufIdx);

        gP2LCheck.errorBmp &= ~(BIT(gP2LCheck.b.currBufIdx));
        gP2LCheck.b.p2lstatus   = P2L_FAIL;
        gP2LCheck.b.auxIssueIdx = 0;
        gP2LCheck.b.auxDoneCnt  = 0;
        gP2LCheck.b.step        = P2L_READ_AUX;
        return (FALSE);
    }

    p2lStatus = gP2LCheck.b.p2lstatus;

    if (p2lBufIdx >= P2L_READ_BUFF_CNT) ASSERT(0);

    gP2LTblRead      = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (p2lStatus == P2L_INFO_FAIL)
    {
        GcInfInfo_t* pInfBuf  = GC_FastChkInfBuf(gGcStateInfo.srcRu);
        uint32_t     parityPu = pInfBuf->parityPu;

        if (gP2LTblRead->idx[index].pba.die == parityPu)
        {
            #if (P2L_AUX_TEST_DUMP == TRUE)
            if (gAuxReadDump) D_PRINTF("[P2L ] info error p2l sort %d idx %d pu :%d %d wl:%d\n", gP2LCheck.b.currBufIdx , index , gP2LTblRead->idx[index].pba.die , parityPu , gP2LTblRead->idx[index].pba.wl);
            #endif
            P2L_AUX_TRACELOG(202  , gP2LCheck.b.currBufIdx , index     ,gP2LTblRead->idx[index].pba.die , parityPu , gP2LTblRead->idx[index].pba.wl);
            gP2LCheck.b.auxIssueIdx = 0;
            gP2LCheck.b.auxDoneCnt  = 0;
            gP2LCheck.b.step        = P2L_READ_AUX;

            if (gP2LTblRead->idx[index].pba.wl >= 0x1BF)
            {
                P2L_AUX_TRACELOG3(203  , gP2LTblRead->idx[index].pba.block , gP2LTblRead->idx[index].pba.wl);
                D_PRINTF("raid skip add count SRU|0x%4x WL|%4x\n",
                    gP2LTblRead->idx[index].pba.block,
                    gP2LTblRead->idx[index].pba.wl);
            }

            gP2LCheck.b.count += checkCnt;
            ASSERT(gP2LCheck.b.count <= gP2LCheck.totalCnt);
            if (gP2LCheck.b.count == gP2LCheck.totalCnt)
            {
                gP2LCheck.b.step    = P2L_SRC_RU_DONE;
                gP2LCheck.b.srcDone = TRUE;
                gP2LCheck.b.count   = 0;
                P2L_AUX_TRACELOG2(204  ,gGcStateInfo.srcRu);// , index     ,gP2LTblRead->idx[index].pba.die , parityPu , gP2LTblRead->idx[index].pba.wl);

                Debug_Log(cLogGc, cLogInfo, ("[P2L ] SRU|0x%4x Src Done~\n", gGcStateInfo.srcRu));
            }
            return (TRUE);
        }
    }
    #endif

    p2lPba = gP2LTblRead->idx[index].pba;

    oldPba = P2L_PbaFillFragPba(p2lPba);
    msbPba = (gFtlMsbEnable)? (p2lPba.wl >> FTL_FRAG_16T_WL_BITS) : 0;
    MEM_COPY(&info.data[0], &gP2LTblRead->idx[index].data[0], (sizeof(AcrLbaInfo_t) * P2L_ACR_UPDATE_COUNT));
    info.oldMsb = msbPba;

    #if (P2L_AUX_READ_COMPARE == TRUE)
    P2lDbg_LaaCmp(info ,  index ,  p2lBufIdx);
    #endif
    fragNum     = gNfInfo.numFrag;
    progUnit    = gNfInfo.numProgUnit;

    for(uint32_t pt = 0; pt < progUnit; pt++)
    {
        oldPba.b.pageType = pt;
        for(uint32_t pl = 0; pl < plCnt; pl++)
        {
            oldPba.b.plane = pl;
            for(uint32_t frag = 0; frag < fragNum; frag++)
            {
                oldPba.b.clst = frag;

                info.oldPba[chkIdx] = oldPba;

                if (++chkIdx == P2L_ACR_UPDATE_COUNT)
                {
                    status |= P2L_CheckValid(chkIdx, (P2LBuffer_t*)&info.oldPba[0]);
                    chkIdx = 0;
                    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
                    if ((pt != (progUnit - 1)) || (pl != (plCnt - 1)) || (frag != (fragNum - 1)))
                    {
                        MEM_COPY(&info.data[0],&gP2LTblRead->idx[index].data[P2L_ACR_UPDATE_COUNT], (sizeof(AcrLbaInfo_t) * P2L_ACR_UPDATE_COUNT));
                    }
                    #endif
                }
            }
        }
    }

    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    if (chkIdx)
    {
        status |= P2L_CheckValid(chkIdx, (P2LBuffer_t*)&info.oldPba[0]);
    }
    #endif
    gP2LCheck.b.count += checkCnt;

    #if (AUXREAD_ENABLE == TRUE)
    if ((p2lStatus == P2L_INFO_FAIL) || (p2lStatus == P2L_FAIL))
    {
        gP2LCheck.b.auxIssueIdx = 0;
        gP2LCheck.b.auxDoneCnt  = 0;
        gP2LCheck.b.step        = P2L_READ_AUX;
        // P2L_AUX_TRACELOG3(103  , gP2LCheck.b.currBufIdx , index);
    }
    #endif

    if (++index == P2L_ALIGN_16K)
    {
        #if (VPINFO_ENABLE == FALSE)
        if (gP2LCheck.b.tblCnt != gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx)
        #endif
        {
            issueMedia = TRUE;
            if (p2lStatus != P2L_INFO_FAIL)
            {
                P2LPba4B_t p2lpba;
                p2lpba      = gP2LTblRead->idx[P2L_ALIGN_16K - 1].pba;

                gP2LCheck.lastPlLastPba = p2lpba;

                #if (P2L_AUX_TEST_DUMP == TRUE)
                if(gAuxReadDump)
                {
                    P2LPba4B_t tmpP2lPba = gP2LCheck.lastPlLastPba;
                    P2l_LastPbaJumpNext(&tmpP2lPba , gP2LCheck.b.currBufIdx);

                    D_PRINTF("[P2L ]idx | %d CheckDone " ,gP2LCheck.b.currBufIdx);
                    D_PRINTF("lastPba ALL.RU.PU.W.PL|%8X.%3X.%2X.%3d.%1d  ",PL2_PBA_DUMP(gP2LCheck.lastPlLastPba));
                    D_PRINTF("guess   ALL.RU.PU.W.PL|%8X.%3X.%2X.%3d.%1d\n",PL2_PBA_DUMP(tmpP2lPba));
                }
                #endif
            }
        }
    }

    if ((issueMedia) || (gP2LCheck.b.count == gP2LCheck.totalCnt))
    {
        #if (VPINFO_ENABLE == TRUE)
        if (((gP2LCheck.b.tblCnt + 1) == gP2LCheck.b.lastTblIdx) && (gP2LCheck.b.count != gP2LCheck.totalCnt))
        {
            //Debug_Log(cLogGc, cLogInfo, ("[P2L ] TBL|%2d.%2d T|%8X.%8X\n",
            //    gP2LCheck.b.lastTblIdx, gP2LCheck.b.tblCnt, gP2LCheck.totalCnt, gP2LCheck.b.count));
            nextData = FALSE;
            index    = 0;

            #if (AUXREAD_ENABLE == TRUE)
            if (p2lStatus == P2L_FAIL)
            {
                gP2LCheck.b.step        = P2L_TAA_CHECK;
                gP2LCheck.b.p2lstatus   = P2L_PROCESSING;
                Debug_Log(cLogMediaFtlLut, cLogError, ("[P2L ] Jump 0\n"));
                P2L_AUX_TRACELOG4(205, 0, gP2LCheck.b.tblCnt, gP2LCheck.b.lastTblIdx);
            }
            #endif
        }
        else
        {
            nextData = TRUE;
        }
        #else
        nextData = TRUE;
        #endif
        gP2LCheck.b.mediaDoneBmp &= ~(BIT(p2lBufIdx));
        gP2LCheck.b.currBufIdx    = 0xF;
    }

    if (nextData)
    {
        bool changeIdx = FALSE, lastData = FALSE;

        if (gP2LCheck.b.count < gP2LCheck.totalCnt) lastData = TRUE;

        if (lastData)
        {
            if (p2lStatus != P2L_INFO_FAIL)
            {
                uint32_t plIdx    = gP2LCheck.b.plIdx;
                uint32_t p2lDataDie = gP2LInfoRead[gP2LCheck.b.tblCnt].pba.die;
                #if (VPINFO_ENABLE == TRUE)
                uint32_t planeCnt = gGcStateInfo.pSrcVpInfo[p2lDataDie].cnt;
                uint32_t plBmp    = gGcStateInfo.pSrcVpInfo[p2lDataDie].bmp;
                #else
                uint32_t planeCnt = MAX_PL_PER_RU;
                #endif

                if (++plIdx == planeCnt)
                {
                    uint32_t pageType = gP2LCheck.pba.b.pageType;
                    plIdx = 0;

                    if (++pageType == progUnit)
                    {
                        pageType  = 0;
                        changeIdx = TRUE;
                        gP2LCheck.b.tblCnt++;
                    }
                    gP2LCheck.pba.b.pageType = pageType;
                }

                gP2LCheck.b.plIdx   = plIdx;
                #if (VPINFO_ENABLE == TRUE)
                if ((gP2LCheck.b.tblCnt + 1) != gP2LCheck.b.lastTblIdx)
                {
                    gP2LCheck.pba.b.plane = FTL_GET_PLIDX(plBmp, plIdx);
                    gP2LCheck.b.step      = P2L_READ_PBA;

                    if (changeIdx)
                    {
                        P2L_PbaToFragPba();
                    }
                }
                #if (AUXREAD_ENABLE == TRUE)
                else if (p2lStatus == P2L_FAIL)
                {
                    gP2LCheck.b.step        = P2L_TAA_CHECK;
                    gP2LCheck.b.p2lstatus   = P2L_PROCESSING;
                    Debug_Log(cLogMediaFtlLut, cLogError, ("[P2L ] Jump 1\n"));
                    P2L_AUX_TRACELOG4(205, 1, gP2LCheck.b.tblCnt, gP2LCheck.b.lastTblIdx);
                }
                #endif
                #else
                gP2LCheck.pba.b.plane = plIdx;
                gP2LCheck.b.step      = P2L_READ_PBA;

                if (changeIdx)
                {
                    P2L_PbaToFragPba();
                }
                #endif
            }
        }
        else
        {
            if (gP2LCheck.b.count != gP2LCheck.totalCnt)
            {
                Debug_Log( cLogMediaFtlLut, cLogError, ("[P2L ] T|%8X.%8X Tbl|%3d Idx|%2d Pba|%8X RU|0x%4x WL|%3X CH.CE.LUN|%1X.%1d.%1d Pt|%1d Pl|%1d\n",
                gP2LCheck.totalCnt, gP2LCheck.b.count, gP2LCheck.b.tblCnt, index, gP2LCheck.pba,
                gP2LCheck.pba.b.block, gP2LCheck.pba.b.wl, gP2LCheck.pba.b.ch, gP2LCheck.pba.b.ce, gP2LCheck.pba.b.lun,
                gP2LCheck.pba.b.pageType, gP2LCheck.pba.b.plane));
                Debug_DumpMemU32((uint32_t)&gP2LTblRead->idx[index], 128);

                Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L ] SRU|0x%4x T|%8X C|%8X WL|%4d\n",
                    gP2LCheck.pba.b.block, gP2LCheck.totalCnt, gP2LCheck.b.count, p2lPba.wl));
                ASSERT(0);
            }

            gP2LCheck.b.step    = (status == BMSG_CMD_COMPLETE) ? P2L_WAIT_TAA_CPL : P2L_SRC_RU_DONE;
            gP2LCheck.b.srcDone = TRUE;
            gP2LCheck.b.count   = 0;
        }

        index = 0;
    }

    gP2LCheck.b.index = index;

    return (TRUE);
}

void P2L_ProcGcReq(void)
{
    BEGIN_BUFF_PERF_COUNTER();

    if (gP2LCheck.b.check == FALSE)
    {
        return;
    }

    #if (ENABLE_GC == TRUE)
    AcrP2lJob_t* pP2lAcrJob = NULL;
    #endif

    switch (gP2LCheck.b.step)
    {
        case P2L_READ_INFO:
        {
            if (gP2LCheck.b.mediaIssueCnt) break;

            uint32_t pba;
            uint32_t srcRu, cnt;

            #if (ENABLE_GC == TRUE)
            srcRu = gGcStateInfo.srcRu;
            #if (TCG_ENABLE)
            if(SRU_NODE_TCG(srcRu))
            {
                SRU_NODE_TCG(gGcStateInfo.destRu) = cRuTcgInuse;
            }
            #endif
            #endif

            cnt   = MAX_P2L_TABLE_ALL_NUM;
            pba   = gP2LTlcInfo[(srcRu * cnt)].pba.all32;

            gP2LCheck.b.forceDone       = FALSE;
            gP2LCheck.b.currBufIdx      = 0xF;
            gP2LCheck.b.nextChkBufIdx   = gP2LCheck.b.nextIssBufIdx = 0;

            #if (TEST_P2L_INFO_FAIL == FALSE && TEST_RANDOM_FAIL == FALSE && TEST_NAND_INFO == FALSE)
            if (pba != DWORD_MASK)
            {
                MEM_COPY(&gP2LInfoRead[0], &gP2LTlcInfo[(srcRu * cnt)], (sizeof(P2LInfo_t) * cnt));

                // parameter init
                gP2LCheck.b.tblCnt          = 0;
                gP2LCheck.b.count           = 0;
                gP2LCheck.b.index           = 0;
                gP2LCheck.b.p2lstatus       = P2L_SUCCESS;
                gP2LCheck.b.srcDone         = FALSE;
                gP2LCheck.b.auxDoneCnt      = 0;
                gP2LCheck.b.auxIssueIdx     = 0;
                gP2LCheck.b.seqP2lFail      = 0;
                gP2LCheck.lastDataPba.all32 = DWORD_MASK;
                gP2LCheck.totalCnt          = gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].totalCnt;
                gP2LCheck.b.step            = P2L_READ_PBA_FIRST;
                gP2LCheck.b.auxReadEmpty    = FALSE;
                gP2LCheck.b.mediaDoneBmp    = 0;
                gP2LCheck.errorBmp          = 0;
                gP2LCheck.lastPlLastPba.all32= DWORD_MASK;

                P2L_PbaToFragPba();

                #if (GC_DEBUG_MSG == TRUE)
                Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L ] DRAM SRU|0x%4X INFO TC|%8X\n", srcRu, gP2LCheck.totalCnt));
                for(uint8_t i = 0; i < MAX_P2L_TABLE_ALL_NUM; i++)
                {
                    Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L] Idx|%3d Pba|%8X wl|%3d pl|%1d blk|%4X die|%3X PT|%1d\n", i, gP2LInfoRead[i].pba.all32,gP2LInfoRead[i].pba.wl,
                                                        gP2LInfoRead[i].pba.plane,
                                                        gP2LInfoRead[i].pba.block,
                                                        gP2LInfoRead[i].pba.die,
                                                        gP2LInfoRead[i].pba.pageType));
                }
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X TotalCnt|%8X\n", P2L_TLC_INFO_TOTAL_IDX     , gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX], gP2LCheck.totalCnt));
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X\n"             , P2L_TLC_INFO_LAST_PU       , gP2LInfoRead[P2L_TLC_INFO_LAST_PU] ));
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X\n"             , P2L_TLC_INFO_TOTAL_IDX     , gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX]));
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] ---------------------------------------------------\n"));
                #endif

                #if (TEST_P2L_FAIL == TRUE)
                gP2lFail[pu] = TRUE;
                gP2lFailCnt = 0;
                #endif
            }
            else
            #endif
            {
                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT)
                {
                    FtlFragPba4B_t  srcPba = {0};
                    uint32_t        ru, tblNum;
                    uint32_t        plane, plBmp, planeCnt, p2lInfoDie, msbPba = 0, parityPu = DWORD_MASK;

                    p2lInfoDie  = (MAX_DIE_NUM - 1);

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    GcInfInfo_t*  pInfBuf  = GC_FastChkInfBuf(gGcStateInfo.srcRu);

                    parityPu = pInfBuf->parityPu;
                    #endif

                    while ((PU_RU_NODE_ST(p2lInfoDie, gGcStateInfo.srcRu) == RU_STATE_DEFECT) || (parityPu == p2lInfoDie))
                    {
                        p2lInfoDie--;
                    }

                    ru       = gGcStateInfo.srcRu;

                    #if (VPINFO_ENABLE == TRUE)
                    plBmp    = gGcStateInfo.pSrcVpInfo[p2lInfoDie].bmp;
                    planeCnt = gGcStateInfo.pSrcVpInfo[p2lInfoDie].cnt;
                    plane    = (plBmp == FTL_PLBMP_MASK) ? (MAX_PL_PER_RU - 1) : FTL_GET_PLIDX(plBmp, FTL_PLBMP_LASTIDX);
                    #else
                    plane    = MAX_PL_PER_RU - 1;
                    #endif
                    tblNum   = (MAX_P2L_TABLE_ALL_NUM - 1);

                    srcPba.b.clst     = 0;
                    srcPba.b.pageType = (gNfInfo.numProgUnit - 1);
                    srcPba.b.plane    = plane;
                    srcPba.b.block    = ru;
                    srcPba            = FTL_FillPaaWl(srcPba, &msbPba, (gNfInfo.numWl - 1), p2lInfoDie);

                    // parameter init
                    gP2LCheck.b.p2lstatus       = P2L_PROCESSING;
                    gP2LCheck.b.srcDone         = FALSE;
                    gP2LCheck.b.auxDoneCnt      = 0;
                    gP2LCheck.b.auxIssueIdx     = 0;
                    gP2LCheck.b.seqP2lFail      = 0;
                    gP2LCheck.lastDataPba.all32 = DWORD_MASK;
                    gP2LCheck.b.step            = P2L_READ_INFO_DONE;
                    gP2LCheck.b.msbPba          = msbPba;
                    gP2LCheck.b.auxReadEmpty    = FALSE;
                    gP2LCheck.b.count           = 0;
                    gP2LCheck.errorBmp          = 0;
                    gP2LCheck.lastPlLastPba.all32     = DWORD_MASK;

                    P2L_ProcRead(srcPba, p2lInfoDie, tblNum);
                    #if (GC_DEBUG_MSG == TRUE)
                    Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L ] NAND SRU|0x%4X PU|%3x INFO\n", srcRu, p2lInfoDie));
                    #endif
                }
            }

            gP2LCheck.b.forceDone = FALSE;
        }
        break;
        case P2L_READ_INFO_DONE:
        {
            // Wait to Media Done.
            if (P2L_SUCCESS == gP2LCheck.b.p2lstatus)
            {
                gP2LCheck.b.step            = P2L_READ_PBA_FIRST;
                gP2LCheck.b.mediaDoneBmp    = 0;
                if (gP2LInfoRead[(P2L_TLC_INFO_TOTAL_IDX)].infoIdx > MAX_P2L_TABLE_ALL_NUM)
                {
                    D_PRINTF("InfoIdx|%x MAX_P2L_TABLE|%x\n", gP2LInfoRead[(P2L_TLC_INFO_TOTAL_IDX)].infoIdx, MAX_P2L_TABLE_ALL_NUM);
                    ASSERT(0);
                }
            }
            #if (AUXREAD_ENABLE == TRUE)
            else if (P2L_INFO_FAIL == gP2LCheck.b.p2lstatus)
            {
                gP2LCheck.b.step = P2L_READ_AUX;
            }
            #endif
            break;
        }
        case P2L_READ_PBA_FIRST:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= (PU_PER_PL_CNT + 2))
            {
                uint32_t plIdx    = gP2LCheck.b.plIdx;
                uint32_t p2lDataDie = gP2LInfoRead[gP2LCheck.b.tblCnt].pba.die;
                #if (VPINFO_ENABLE == TRUE)
                uint32_t planeCnt = gGcStateInfo.pSrcVpInfo[p2lDataDie].cnt;
                uint32_t plBmp    = gGcStateInfo.pSrcVpInfo[p2lDataDie].bmp;
                #else
                uint32_t planeCnt = gNfInfo.numPlane;
                #endif

                while (gP2LCheck.b.mediaIssueCnt != (gNfInfo.numProgUnit * planeCnt))
                {
                    P2L_ProcRead(gP2LCheck.pba, p2lDataDie, gP2LCheck.b.tblCnt);

                    if (++plIdx == planeCnt)
                    {
                        uint32_t pageType = gP2LCheck.pba.b.pageType;
                        plIdx = 0;

                        if (++pageType == gNfInfo.numProgUnit)
                        {
                            pageType  = 0;
                            // gP2LCheck.b.tblCnt++;
                        }
                        gP2LCheck.pba.b.pageType = pageType;
                    }

                    gP2LCheck.b.plIdx   = plIdx;
                    #if (VPINFO_ENABLE == TRUE)
                    gP2LCheck.pba.b.plane = FTL_GET_PLIDX(plBmp, plIdx);
                    #else
                    gP2LCheck.pba.b.plane = plIdx;
                    #endif
                }

                gP2LCheck.pba.b.pageType = gNfInfo.numProgUnit - 1;
                #if (VPINFO_ENABLE == TRUE)
                gP2LCheck.b.plIdx        = planeCnt - 1;
                gP2LCheck.pba.b.plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.plIdx);
                #else
                gP2LCheck.b.plIdx        = gP2LCheck.pba.b.plane = MAX_PL_PER_RU - 1;
                #endif
                // P2L_PbaToFragPba();
                gP2LCheck.b.p2lstatus    = P2L_PROCESSING;
                gP2LCheck.b.step         = P2L_TAA_CHECK;

                #if (VPINFO_ENABLE == TRUE)
                P2LPba4B_t pba  = gP2LInfoRead[(gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx - 1)].pba;
                uint32_t lastPu = pba.die;

                if (lastPu == gP2LInfoRead[P2L_TLC_INFO_LAST_PU].all32)
                {
                    gP2LCheck.b.lastTblIdx = gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx + 1;
                }
                else
                {
                    gP2LCheck.b.lastTblIdx = gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx;
                }

                Debug_Log(cLogMediaFtlLut, cLogDebug, ("[P2L] INFO UPD|%3d LastPU|%3d.%3d LastTblIdx|%2d.%2d\n",
                    gP2LInfoRead[P2L_TLC_INFO_TOTAL_PU].all32,
                    gP2LInfoRead[P2L_TLC_INFO_LAST_PU].all32, lastPu,
                    gP2LCheck.b.lastTblIdx, gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx));
                #endif
            }
        }
        break;
        case P2L_READ_PBA:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT)
            {
                uint32_t p2lDataDie = gP2LInfoRead[gP2LCheck.b.tblCnt].pba.die;

                P2L_ProcRead(gP2LCheck.pba, p2lDataDie, gP2LCheck.b.tblCnt);
                gP2LCheck.b.step      = P2L_TAA_CHECK;
                gP2LCheck.b.p2lstatus = P2L_PROCESSING;
            }
        }
        break;
        case P2L_TAA_CHECK:
        {
            bool status;

            if (gP2LCheck.b.forceDone == TRUE) // Vac = 0 case
            {
                if ((gP2LCheck.b.taaCnt == 0) && (gP2LCheck.b.chkPendCnt == 0) && (gP2LCheck.b.mediaIssueCnt == 0))
                {
                    gP2LCheck.b.srcDone = TRUE;
                    gP2LCheck.b.step    = P2L_SRC_RU_DONE;
                }
                break;
            }

            uint32_t count = 0;
            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            uint32_t taaChkJobCnt = 2;
            #else
            uint32_t taaChkJobCnt = 1;
            #endif

            do
            {
                if (count++ >= P2L_ONE_SHOT_CNT)
                {
                    break;
                }

                if ((P2L_CHK_TAA_JOB_FREE_CNT() >= taaChkJobCnt) && ((gP2LCheck.b.mediaDoneBmp) || (gP2LCheck.b.currBufIdx != 0xF)) && (gTaaCnt > P2L_TAA_RSVD_CNT))
                {
                    if (P2L_Sort() == FALSE) break;
                }
                #if (GC_PERF_MONITOR)
                else
                {
                    if (P2L_CHK_TAA_JOB_FREE_CNT() == 0)
                    {
                        gGcPerfMon.noTaaBuf++;
                    }
                    if (gTaaCnt <= P2L_TAA_RSVD_CNT)
                    {
                        gGcPerfMon.noTaaCnt++;
                    }
                    break;
                }
                #endif
            } while ( (gP2LCheck.b.step == P2L_TAA_CHECK) && (gP2LCheck.b.srcDone == FALSE) );
        }
        break;
        #if (AUXREAD_ENABLE == TRUE)
        case P2L_READ_AUX:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT)
            {
                P2LPba4B_t*     lastPba;// =  &gP2LCheck.lastPlLastPba;
                P2LPba4B_t      srcPba;
                uint32_t        planeCnt, plBmp;
                uint32_t        sRu;
                uint32_t        p2lBufIdx = gP2LCheck.b.currBufIdx;
                bool            fillPba = FALSE;

                if(gP2LCheck.b.p2lstatus == P2L_INFO_FAIL)
                {
                    if (p2lBufIdx == 0xF)
                    {
                        p2lBufIdx = gP2LCheck.b.currBufIdx = gP2LCheck.b.nextChkBufIdx;
                        if (++gP2LCheck.b.nextChkBufIdx == P2L_READ_BUFF_CNT) gP2LCheck.b.nextChkBufIdx = 0;
                    }
                }

                if(p2lBufIdx == 0xF)
                {
                    GC_DumpInfo(GC_DUMP_P2L_STATUS, 0, 0 , GC_DUMP_LEVEL_ALL);
                    ASSERT(0);
                }

                if(gP2LCheck.b.p2lstatus == P2L_FAIL)           lastPba =  &gP2LCheck.lastPlLastPba;
                else if(gP2LCheck.b.p2lstatus == P2L_INFO_FAIL) lastPba =  &gP2LCheck.lastDataPba;
                else                                            ASSERT(0);
                sRu             = lastPba->block;
                srcPba.wl       = lastPba->wl;
                srcPba.plane    = lastPba->plane;
                srcPba.block    = lastPba->block;
                srcPba.die      = lastPba->die;
                srcPba.pageType = lastPba->pageType;

                #if (P2L_AUX_TEST_DUMP == TRUE)
                if(gAuxReadDump == 2)
                {
                    D_PRINTF("[P2L] P2L READ AUX idx|%d %d paa|%8X %d %d %d %d 0x%4X %d %d %d\n" ,gP2LCheck.b.currBufIdx,gP2LCheck.b.index
                     , srcPba , srcPba.wl ,srcPba.die , srcPba.block ,srcPba.plane , srcPba.pageType
                      , gP2LCheck.b.auxIssueIdx , gP2LCheck.b.auxDoneCnt , gP2lTaaChkMgr.checkCnt);
                }
                #endif
                #if (P2L_AUX_READ_COMPARE == TRUE)
                if(gP2LCheck.b.p2lstatus == P2L_FAIL) P2lDbg_LastPaaCmp(srcPba);
                #endif
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                GcInfInfo_t*    pInfBuf;
                uint32_t        parityPu;

                pInfBuf         = GC_FastChkInfBuf(gGcStateInfo.srcRu);
                parityPu        = pInfBuf->parityPu;

                if (parityPu != lastPba->die)
                #endif
                {
                    #if (VPINFO_ENABLE == TRUE)
                    if (lastPba->plane == 0 && P2L_Aux_3PlaneCheck(lastPba , lastPba->plane , parityPu))
                    {
                        lastPba->plane++;
                        srcPba.plane    = lastPba->plane;
                        fillPba         = TRUE;

                        #if (P2L_AUX_TEST_DUMP)
                        D_PRINTF("[P2L] First plane failed\n");
                        #endif
                    }
                    #endif
                    P2L_AUXRead(srcPba, lastPba->die, gP2LCheck.b.auxIssueIdx);
                }

                gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];
                gP2LCheck.b.auxplIdx = lastPba->plane;
                if (lastPba->pageType == 0)
                {
                    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
                    gP2LTblRead->idx[gP2LCheck.b.index].pba[gP2LCheck.b.auxplIdx].all32 = srcPba.all32;
                    #else
                    if ((gP2LCheck.b.auxplIdx == 0) || (fillPba))
                    {
                        if (fillPba)
                        {
                            srcPba.plane = 0;
                        }

                        gP2LTblRead->idx[gP2LCheck.b.index].pba.all32 = srcPba.all32;

                        Debug_Log(cLogAux, cLogDebug,("[P2L ][AUX]blk|%4x die|%3x pt|%d pl|%d wl|%d idx|%d\n",
                        gP2LTblRead->idx[gP2LCheck.b.index].pba.block,
                        gP2LTblRead->idx[gP2LCheck.b.index].pba.die,
                        gP2LTblRead->idx[gP2LCheck.b.index].pba.pageType,
                        gP2LTblRead->idx[gP2LCheck.b.index].pba.plane,
                        gP2LTblRead->idx[gP2LCheck.b.index].pba.wl,
                        gP2LCheck.b.index));
                    }
                    #endif
                }
                gP2LCheck.b.auxplIdx++;
                #if (VPINFO_ENABLE == TRUE)
                if (P2L_Aux_3PlaneCheck(lastPba , gP2LCheck.b.auxplIdx , parityPu)) gP2LCheck.b.auxplIdx++;
                #endif
                if (gP2LCheck.b.auxplIdx >= MAX_PL_PER_RU)
                {
                    gP2LCheck.b.auxplIdx = 0;
                    if (++lastPba->pageType >= gNfInfo.numProgUnit)
                    {
                        lastPba->pageType = 0;
                        lastPba->die++;

                        while ((PU_RU_NODE_ST(lastPba->die, sRu) == RU_STATE_DEFECT) && (lastPba->die < gNfInfo.numDie))
                        {
                            if (P2L_INFO_FAIL == gP2LCheck.b.p2lstatus)
                            {
                                gP2LCheck.b.count += MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
                            }
                            lastPba->die++;
                        }

                        gP2LCheck.b.step = P2L_AUX_TAA_CHECK;
                        // #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
                        // if (planeCnt < MAX_PL_PER_RU)
                        // {
                        //     gP2LTblRead->idx[gP2LCheck.b.index].pba[P2L_3PLANE].all32 = DWORD_MASK;
                        // }
                        // #endif

                        if (lastPba->die >= gNfInfo.numDie)
                        {
                            lastPba->die = 0;
                            lastPba->wl++;
                            while (PU_RU_NODE_ST(lastPba->die, sRu) == RU_STATE_DEFECT &&
                                    (lastPba->die < gNfInfo.numDie) &&
                                    (lastPba->wl < gNfInfo.numWl))
                            {
                                if (P2L_INFO_FAIL == gP2LCheck.b.p2lstatus)
                                {
                                    gP2LCheck.b.count += MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
                                }
                                lastPba->die++;
                            }
                        }
                        if (gP2LCheck.b.p2lstatus != P2L_INFO_FAIL)
                        {
                            AUX_CHECK_RAID_PU(lastPba);
                        }
                        lastPba->block = sRu;
                    }
                }
                // #if (VPINFO_ENABLE == TRUE)
                // // planeTbl = gGcStateInfo.pSrcVpInfo[lastPba->die];

                // //TODO : change plane
                // #else
                lastPba->plane = gP2LCheck.b.auxplIdx;
                //#endif
            }
        }
        break;
        case P2L_AUX_TAA_CHECK:
        {
            uint32_t    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
            P2LPba4B_t* lastPba = &gP2LCheck.lastDataPba;

            if (gP2LCheck.b.forceDone == TRUE) // Vac = 0 case
            {
                if (gP2LCheck.b.taaCnt == 0)
                {
                    gP2LCheck.b.srcDone = TRUE;
                    gP2LCheck.b.step    = P2L_SRC_RU_DONE;
                }
                break;
            }

            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            uint32_t taaChkJobCnt = 2;
            #else
            uint32_t taaChkJobCnt = 1;
            #endif

            if ((gP2LCheck.b.mediaIssueCnt == 0) && (P2L_CHK_TAA_JOB_FREE_CNT() >= taaChkJobCnt) && (gTaaCnt > P2L_TAA_RSVD_CNT) && (gP2LCheck.b.auxDoneCnt == gP2LCheck.b.auxIssueIdx))
            {
                uint32_t p2lBufIdx = gP2LCheck.b.currBufIdx;

                gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];

                // dest prog fail case --> insert p2l in middle wl --> cause last p2l read fail case
                if (gP2LCheck.b.auxReadEmpty)
                {
                    Debug_Log(cLogAux,cLogDebug,("AUX READ EMPTY DIE|%3x BLK|%4x WL|%4x\n",lastPba->die, lastPba->block, lastPba->wl));
                    gP2LCheck.b.step    = P2L_SRC_RU_DONE;
                    gP2LCheck.b.srcDone = TRUE;
                    gP2LCheck.b.count   = 0;
                    gP2LCheck.b.index   = 0;
                    break;
                }

                // skip p2l, parity case
                uint32_t firstPlane = 0;

                #if (VPINFO_ENABLE == TRUE)
                uint32_t firstPu    = gP2LTblRead->idx[gP2LCheck.b.index].pba.die;
                uint32_t plBmp      = gGcStateInfo.pSrcVpInfo[firstPu].bmp;
                firstPlane          = FTL_GET_PLIDX(plBmp, firstPlane);
                #endif

                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                GcInfInfo_t*  pInfBuf  = GC_FastChkInfBuf(gGcStateInfo.srcRu);
                uint32_t      parityPu = pInfBuf->parityPu;
                uint32_t checkParityPu = gP2LTblRead->idx[gP2LCheck.b.index].pba.die;

                // D_PRINTF("checkParityPu|%d parityPu|%d idx|%d\n",checkParityPu,parityPu,gP2LCheck.b.index);
                if (gP2LCheck.b.p2lstatus != P2L_INFO_FAIL &&
                    (gP2LTblRead->idx[gP2LCheck.b.index].data[firstPlane * gNfInfo.numFrag].laa == DWORD_MASK ||
                    checkParityPu == parityPu))
                #else
                if (gP2LCheck.b.p2lstatus != P2L_INFO_FAIL &&
                    gP2LTblRead->idx[gP2LCheck.b.index].data[firstPlane * gNfInfo.numFrag].laa == DWORD_MASK)
                #endif
                {
                    gP2LCheck.b.auxIssueIdx = 0;
                    gP2LCheck.b.auxDoneCnt  = 0;
                    gP2LCheck.b.step = P2L_READ_AUX;
                    return;
                }
                P2L_Sort();
            }
        }
        break;
        #endif
        case P2L_SRC_RU_DONE:
        {
            #if (ENABLE_GC == TRUE)
            if ((gP2LCheck.b.chkPendCnt == 0) && (gP2LCheck.b.taaCnt == 0) && (gP2LCheck.b.srcDone == TRUE) && ACR_FAST_PEEK_P2L_JOB(ACR_OLD_INFO_FREE_POOL))
            {
                FtlFragPba4B_t oldPba = {0};
                //Debug_Log(cLogMediaFtlLut , cLogInfo, ("[FTL ] Proc Read P2L Src End\n"));
                gP2LCheck.b.step    = P2L_READ_INFO;
                gP2LCheck.b.check   = FALSE;

                pP2lAcrJob = ACR_PopP2lJobHead(ACR_OLD_INFO_FREE_POOL);
                P2L_InitAcrJob(pP2lAcrJob, gGcStateInfo.srcRu, oldPba, 0);

                pP2lAcrJob->srcDone = TRUE;

                ACR_PushP2lJobTail(ACR_OLD_INFO_GCR_POOL, pP2lAcrJob);
                if (gGcStateInfo.srcDone == FALSE) gGcStateInfo.srcDone = TRUE;

                gP2LCheck.b.srcDone  = FALSE;
            }
            #endif
        }
        break;
        case P2L_WAIT_TAA_CPL:
        {
            #if (P2L_TAA_COMPARE == FALSE)
            if (gP2LCheck.b.forceDone) gP2LCheck.b.step = P2L_SRC_RU_DONE;
            #elif (P2L_TAA_READ_FRAG == FALSE)
            gP2LCheck.b.step = P2L_SRC_RU_DONE;
            #endif
        }
        break;
        default:
            ASSERT(0);
    }

    STAGE_BUFF_PERF_COUNTER(cBc_P2LProcRead);
}

#if (AUXREAD_ENABLE == TRUE)
DRAM_CODE void P2L_AUXRead(P2LPba4B_t pba, uint16_t pu, uint32_t laaBufIdx)
{
    uint32_t  beCoreOfst, waitPool, msbPba = 0;
    FioReq_t* pReq;
    FtlFragPba4B_t srcPba;
    uint32_t p2lBufIdx = gP2LCheck.b.currBufIdx, destStream = gGcStateInfo.stream;//pba.pageType * gNfInfo.numPlane + pba.plane;

    if(p2lBufIdx >= P2L_READ_BUFF_CNT || gP2LCheck.b.index >= P2L_ALIGN_16K) ASSERT(0);

    gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];

    srcPba.b.clst     = 0;
    srcPba.b.pageType = pba.pageType;
    srcPba.b.plane    = pba.plane;
    srcPba.b.block    = pba.block;
    srcPba            = FTL_FillPaaWl(srcPba, &msbPba, pba.wl, pba.die);

    Debug_Log(cLogAux, cLogDebug,("[AUX ] pl|%d pt|%d die|%3x wl|%x blk|%4x read\n",
            srcPba.b.plane, srcPba.b.pageType, LEH_TO_DIE(srcPba.b.lun,srcPba.b.ce,srcPba.b.ch), srcPba.b.wl, srcPba.b.block));

    pReq                       = PlmtCtrl_PopFioReq(cReqMediaReadP2l, BUFF2BE_GCAUXREAD, 0, 0, destStream);
    pReq->sq.paaCnt            = gNfInfo.numFrag;
    pReq->sq.bufAddr           = (((uint32_t)&gAuxReadDataBuf[0]) >> 2); // no use;
    pReq->reqHdr.die           = pu;
    pReq->reqHdr.readFlowCtrl  = cXferFwll;
    pReq->sq.flag             |= FIO_F_AUX;
    pReq->sq.auxAddr           = (uint32_t)&gP2L8BAuxBuf[laaBufIdx];//&gP2LTblRead->idx[gP2LCheck.b.index].data[laaBufIdx];
    pReq->sq.paaAddr           = (gFtlMsbEnable)? FTL_FillFioPaaAddr(srcPba, msbPba) : srcPba.all32;
    pReq->sRu                  = gGcStateInfo.srcRu;

    #if (ENABLE_GC == TRUE)
    GC_IncReadCount(gGcStateInfo.srcRu, pReq->sq.paaCnt, GC_R_INC_AUX_READ);
    #endif
    gP2LCheck.b.mediaIssueCnt++;
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);

    gP2LCheck.b.auxIssueIdx += gNfInfo.numFrag;
}
#endif

//-----------------------------------------------------------------------------
/**
    Buffer Manager P2L Request Done
**/
//-----------------------------------------------------------------------------
void P2L_ReqDone_Write(FioReq_t* pReq)
{
    uint32_t addr;
    uint32_t puId, ru;

    puId = SRU_PU_ID;
    ru   = pReq->sq.paaL.ru;

    #if (TEST_GCW_FAIL == TRUE)
    static   bool test  = FALSE;
    uint32_t servPu     = (pReq->plmtID / MAX_STREAM_NUM);
    uint32_t  stream     = (pReq->plmtID - servPu * MAX_STREAM_NUM);

    if (stream == GC_STREAM_ID)
    {
        uint32_t inc            = 30;
        uint32_t wlCnt          = gNfInfo.numDie;
        uint32_t testPara       = RANDOM(wlCnt * inc);
        bool     triggerError   = FALSE;

        if (testPara == 7)
        {
            triggerError = TRUE;
        }

        if ((triggerError) && (test == FALSE))
        {
            test = TRUE;
            P2L_ReqError_Write(pReq);
            PU_RU_NODE_PROG_ERROR(pReq->reqHdr.die, ru) = TRUE;
            SRU_NODE_PROG_ERROR(ru) = TRUE; //For open sRu use

            return;
        }

        if (test) test = FALSE;
    }
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (pReq->sq.raidCmd == RAID_CMD_XOR || ((pReq->sq.raidCmd == RAID_CMD_XORONLY) && (smBufferRebuildDone == FALSE)))
    {
        uint32_t plmtID, stream;

        plmtID  = pReq->plmtID;
        stream  = (plmtID - (plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM);
        PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, stream, plmtID, pReq);
    }
    else
    {
        ASSERT(0);
    }
    #endif
    addr = (uint32_t)pReq->sq.bufAddr;
    addr = addr << SSD_ADDR_SHIFT;
    P2L_PushJob(P2L_FLUSH_JOB_IDX(addr));
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#if (TEST_RANDOM_FAIL == TRUE)
uint32_t gFirstTime = 0;
#endif
void P2L_ReqDone_Read(FioReq_t* pReq)
{
    #if (TEST_P2L_INFO_FAIL == TRUE)
    P2L_ReqError_Read(pReq);
    return;
    #endif

    #if (TEST_RANDOM_FAIL == TRUE)
    if(gFirstTime < 1)
    {
        if(pReq->sq.flushIdx == P2L_TLC_INFO_TOTAL_IDX)
        {
            P2L_ReqError_Read(pReq);
            gFirstTime++;
            return;
        }
    }
    if (GetRandomNumber(1,10) % 2 == 0)
    {
        //if(++dbgColdTime >= 20 &&
        if(pReq->sq.flushIdx != P2L_TLC_INFO_TOTAL_IDX) D_PRINTF("[P2L ] Data Read Failed!\n");
        else                                            D_PRINTF("[P2L ] Info Read Failed!\n");


        //if(pReq->sq.flushIdx != P2L_TLC_INFO_TOTAL_IDX)
        {
            P2L_ReqError_Read(pReq);
            //if(dbgColdTime >= 30) dbgColdTime = 0;
            return;
        }
    }
    #endif

    P2LPba4B_t p2lpba;
    uint32_t planeCnt, p2lBufIdx;
    uint32_t destPool = FIO_REQ_POOL_FREE;
    uint32_t servRu  = pReq->sRu;
    uint32_t idx     = pReq->sq.flushIdx;

    if (idx == P2L_TLC_INFO_TOTAL_IDX)
    {
        MEM_COPY(&gP2LInfoRead[0], &gP2LReadIdsBuff[0], (sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM));

        gP2LCheck.b.tblCnt    = 0;
        gP2LCheck.b.count     = 0;
        gP2LCheck.b.index     = 0;
        gP2LCheck.totalCnt    = gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].totalCnt;

        P2L_PbaToFragPba();
    }
    else
    {
        #if (TEST_P2L_FAIL == TRUE)
        if (gP2lFail[servPu] == TRUE)
        {
            P2L_ReqError_Read(pReq);

            gP2lFailCnt++;
            #if (TEST_SEQ_P2L_FAIL == TRUE)
            if (gP2lFailCnt == 2)
            #endif
            {
                gP2lFail[servPu] = FALSE;
                gP2lFailCnt = 0;
            }
            return;
        }
        #endif

        p2lBufIdx   = ((pReq->sq.bufAddr << 2) - (uint32_t)gP2LReadIdsBuff) / P2L_READ_TOT_BUF_SIZE_PER_PU;
        gP2LCheck.b.mediaDoneBmp |= BIT(p2lBufIdx);

        if(p2lBufIdx >= P2L_READ_BUFF_CNT) ASSERT(0);
        gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];
        #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
        p2lpba      = gP2LTblRead->idx[P2L_ALIGN_16K - 1].pba[0];
        #else
        p2lpba      = gP2LTblRead->idx[P2L_ALIGN_16K - 1].pba;
        #endif

        gP2LCheck.lastDataPba  = p2lpba;

        #if (P2L_AUX_TEST_DUMP == TRUE)

        if(gAuxReadDump) D_PRINTF("[P2L ]idx | %d p2lDataPba|%8X  lastPba ru.pu.wl%X.%d.%d 0x%8X first| ru.pu.wl%X.%d.%d 0x%8X %d\n"
                        ,gP2LCheck.b.currBufIdx,
                         p2lpba.block,p2lpba.die,p2lpba.wl,p2lpba,
                         gP2LTblRead->idx[0].pba.block,gP2LTblRead->idx[0].pba.die,gP2LTblRead->idx[0].pba.wl,gP2LTblRead->idx[0].pba,
                         gP2LCheck.b.mediaIssueCnt);
        #endif
        gP2LCheck.b.seqP2lFail = FALSE;
        #if (TEST_P2L_FAIL == TRUE)
        gP2lFail[servPu] = TRUE;
        #endif
    }

    GC_DecReadCount(servRu, pReq->sq.paaCnt, GC_R_DEC_P2L);
    if(gP2LCheck.b.p2lstatus != P2L_FAIL) gP2LCheck.b.p2lstatus = P2L_SUCCESS;

    gP2LCheck.b.mediaIssueCnt--;
    FIO_PushReq(destPool, pReq);
}

DRAM_CODE void P2L_ReqError_Write(FioReq_t* pReq)
{
    uint16_t servPu = (pReq->plmtID / MAX_STREAM_NUM);
    uint8_t  stream = (pReq->plmtID - servPu * MAX_STREAM_NUM);

    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] SRU|0x%4x P2L Wrtie ERR Idx|%3d DIE|%3x PG|%3x\n",
                pReq->sq.paaL.ru,
                pReq->sq.flushIdx, pReq->reqHdr.die,
                (pReq->sq.paaL.page)));

    //Tracelog
    TraceLogGcCommonInfo_t traceLogInfo = {0};

    traceLogInfo.dw[0] = pReq->sq.paaL.ru;
    traceLogInfo.dw[1] = pReq->sq.flushIdx;
    traceLogInfo.dw[2] = pReq->reqHdr.die;
    traceLogInfo.dw[3] = pReq->sq.paaL.page;

    #if (BUF_TRACELOG_ENABLE)
    TRACELOG_RECORD_ERROR(cTrP2lProgError, &traceLogInfo, (sizeof(uint32_t) * 4));
    #endif

    if (stream == GC_STREAM_ID)
    {
        GC_ProcWriteError(pReq);
    }
    P2L_ReqDone_Write(pReq);
}

DRAM_CODE void P2L_ReqError_Read(FioReq_t* pReq)
{
    FtlFragPba4B_t pba;
    uint8_t        planeCnt, plBmp;
    uint16_t       destPool = FIO_REQ_POOL_FREE, sRu;
    uint32_t       idx    = pReq->sq.flushIdx;
    P2LPba4B_t*    lastpba = &gP2LCheck.lastDataPba;

    pba.all32 = pReq->sq.paaAddr;
    sRu = pReq->sRu;
    if (idx == P2L_TLC_INFO_TOTAL_IDX)
    {
        gP2LInfoRead[P2L_TLC_INFO_TOTAL_IDX].infoIdx = MAX_P2L_TABLE_ALL_NUM - 1;
        gP2LCheck.b.p2lstatus = P2L_INFO_FAIL;
        gP2LCheck.b.auxplIdx = 0;
        lastpba->die      = 0;

        while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT)
        {
            gP2LCheck.b.count += MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
            lastpba->die++;
        }
        ASSERT(!(lastpba->die == MAX_DIE_NUM));

        lastpba->block    = sRu;
        #if (VPINFO_ENABLE == TRUE)
        // planeCnt          = PU_RU_NODE_V_PLCNT(lastpba->die, lastpba->block);
        // plBmp             = PU_RU_NODE_V_PLBMP(lastpba->die, lastpba->block);
        // lastpba->plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.auxplIdx);
        lastpba->plane    = 0;
        #else
        planeCnt          = MAX_PL_PER_RU;
        lastpba->plane    = 0;
        #endif
        lastpba->pageType = 0;
        lastpba->wl       = 0;

        gP2LCheck.totalCnt = MAX_DIE_NUM * MAX_AU_CNT_PER_RU;

        if (gFtlMsbEnable)
        {
            Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4X DIE|%3x Info fail [ch.ce.wl.lun.pl.clst.bk][%2d|%d|%4d|%d|%d|%d|%4x]\n",
                    sRu, pReq->reqHdr.die, pba.msb.ch, pba.msb.ce, pba.msb.wl, pba.msb.lun, pba.msb.plane, pba.msb.clst, pba.msb.block));

            P2L_AUX_TRACELOG(200  , sRu        , pReq->reqHdr.die     ,pba.msb.ch     , pba.msb.ce    , pba.msb.lun);
            P2L_AUX_TRACELOG5(201 , pba.msb.wl , pba.msb.plane      ,pba.msb.clst , pba.msb.block);
        }
        else
        {
            Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4X DIE|%3x Info fail [ch.ce.wl.lun.pl.clst.bk][%2d|%d|%4d|%d|%d|%d|%3x]\n",
                    sRu, pReq->reqHdr.die, pba.b.ch, pba.b.ce, pba.b.wl, pba.b.lun, pba.b.plane, pba.b.clst, pba.b.block));

            P2L_AUX_TRACELOG(200  , sRu      , pReq->reqHdr.die ,pba.b.ch     , pba.b.ce    , pba.b.lun);
            P2L_AUX_TRACELOG5(201 , pba.b.wl ,pba.b.plane     ,pba.b.clst , pba.b.block);
        }
    }
    else
    {
        #if (VPINFO_ENABLE == TRUE)
        uint32_t planeCnt;
        uint32_t planeTbl;
        #else
        uint8_t planeCnt = MAX_PL_PER_RU;
        #endif
        uint32_t planeIdx = ((pReq->sq.bufAddr << 2) - (uint32_t)gP2LReadIdsBuff) / P2L_READ_TOT_BUF_SIZE_PER_PU; //pba.b.pageType * planeCnt + pba.b.plane;
        gP2LCheck.errorBmp       |= BIT(planeIdx);
        gP2LCheck.b.mediaDoneBmp |= BIT(planeIdx);

        #if (P2L_AUX_READ_COMPARE == TRUE)
        MEM_COPY(&gP2LReadAuxBuff[planeIdx * P2L_READ_TOT_BUF_SIZE_PER_PU] ,
                 &gP2LReadIdsBuff[planeIdx * P2L_READ_TOT_BUF_SIZE_PER_PU] ,sizeof(P2LTable_t));
        MEM_CLR(&gP2LReadIdsBuff[planeIdx * P2L_READ_TOT_BUF_SIZE_PER_PU] ,sizeof(P2LTable_t));
        #endif
        P2L_AUX_TRACELOG4(100  , planeIdx , gP2LCheck.errorBmp     ,gP2LCheck.b.mediaDoneBmp);
        #if (P2L_AUX_TEST_DUMP == TRUE)
        D_PRINTF("[P2L] error In %d bmp %d %d\n" , planeIdx ,gP2LCheck.errorBmp , gP2LCheck.b.mediaDoneBmp);
        #endif


        //gP2LCheck.b.p2lstatus = P2L_FAIL;
        if (lastpba->all32 == DWORD_MASK) // first p2l fail
        {
            gP2LCheck.b.auxplIdx = 0;
            lastpba->wl       = 0;
            lastpba->die      = 0;

            while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT)
            {
                lastpba->die++;
            }
            ASSERT(!(lastpba->die >= MAX_DIE_NUM));

            lastpba->block    = sRu;
            #if (VPINFO_ENABLE == TRUE)
            // planeCnt          = PU_RU_NODE_V_PLCNT(lastpba->die, lastpba->block);
            // plBmp             = PU_RU_NODE_V_PLBMP(lastpba->die, lastpba->block);
            // lastpba->plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.auxplIdx);
            lastpba->plane    = 0;
            #else
            planeCnt          = MAX_PL_PER_RU;
            lastpba->plane    = 0;
            #endif
            lastpba->pageType = 0;// already 0
            if (gFtlMsbEnable)
            {
                Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4x first p2l fail [ch.ce.wl.lun.pl.clst.bk][%2d|%d|%4d|%d|%d|%d|%d]\n",
                        sRu,  pba.msb.ch, pba.msb.ce, pba.msb.wl, pba.msb.lun, pba.msb.plane, pba.msb.clst, pba.msb.block));
                P2L_AUX_TRACELOG(101  , sRu        , pReq->reqHdr.die     ,pba.msb.ch     , pba.msb.ce    , pba.msb.lun);
                P2L_AUX_TRACELOG5(102 , pba.msb.wl , pba.msb.plane      ,pba.msb.clst , pba.msb.block);
            }
            else
            {
                Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4x first p2l fail [ch.ce.wl.lun.pl.pT.clst.bk][%2d|%d|%4d|%d|%d|%d|%d|%d]\n",
                        sRu,
                        pba.b.ch, pba.b.ce, pba.b.wl, pba.b.lun, pba.b.plane, pba.b.pageType, pba.b.clst, pba.b.block));
                P2L_AUX_TRACELOG(101  , sRu      , pReq->reqHdr.die ,pba.b.ch     , pba.b.ce    , pba.b.lun);
                P2L_AUX_TRACELOG5(102 , pba.b.wl  ,pba.b.plane     ,pba.b.clst , pba.b.block);
            }
        }
        else
        {
            if (gFtlMsbEnable)
            {
                Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4x p2l fail [ch.ce.wl.lun.pl.clst.bk][%2d|%d|%4d|%d|%d|%d|%d] auxplIdx|%d seqP2lFail|%d\n",
                        sRu, pba.msb.ch, pba.msb.ce,
                        pba.msb.wl, pba.msb.lun, pba.msb.plane, pba.msb.clst, pba.msb.block,
                        gP2LCheck.b.auxplIdx,gP2LCheck.b.seqP2lFail));
                P2L_AUX_TRACELOG(101  , sRu        , pReq->reqHdr.die     ,pba.msb.ch     , pba.msb.ce    , pba.msb.lun);
                P2L_AUX_TRACELOG5(102 , pba.msb.wl , pba.msb.plane      ,pba.msb.clst , pba.msb.block);
            }
            else
            {
                Debug_Log(cLogAux, cLogInfo, ("[P2L ] SRU|0x%4x p2l fail [ch.ce.wl.lun.pl.pT.clst.bk][%2d|%d|%4d|%d|%d|%d|%d|%d] auxplIdx|%d seqP2lFail|%d\n",
                        sRu, pba.b.ch, pba.b.ce,
                        pba.b.wl, pba.b.lun, pba.b.plane, pba.b.pageType, pba.b.clst, pba.b.block,
                        gP2LCheck.b.auxplIdx,gP2LCheck.b.seqP2lFail));
                P2L_AUX_TRACELOG(101  , sRu      , pReq->reqHdr.die ,pba.b.ch     , pba.b.ce    , pba.b.lun);
                P2L_AUX_TRACELOG5(102 , pba.b.wl  ,pba.b.plane     ,pba.b.clst , pba.b.block);
            }

            if (gP2LCheck.b.seqP2lFail == FALSE)
            {
                gP2LCheck.b.auxplIdx = 0;

                lastpba->die++;

                while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT &&
                            (lastpba->die < gNfInfo.numDie) &&
                            (lastpba->wl < gNfInfo.numWl))
                {
                    lastpba->die++;
                }

                if (lastpba->die >= gNfInfo.numDie)
                {
                    lastpba->die = 0;
                    lastpba->wl++;
                    while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT &&
                            (lastpba->die < gNfInfo.numDie) &&
                            (lastpba->wl < gNfInfo.numWl))
                    {
                        lastpba->die++;
                    }

                    ASSERT(lastpba->wl != gNfInfo.numWl);
                }

                lastpba->block    = sRu;

                #if (VPINFO_ENABLE == TRUE)
                // planeCnt          = PU_RU_NODE_V_PLCNT(lastpba->die, lastpba->block);
                // plBmp             = PU_RU_NODE_V_PLBMP(lastpba->die, lastpba->block);
                // lastpba->plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.auxplIdx);
                lastpba->plane    = 0;
                #else
                planeCnt          = MAX_PL_PER_RU;
                lastpba->plane    = gP2LCheck.b.auxplIdx;
                #endif
                lastpba->pageType = 0; // already 0
            }
        }
        gP2LCheck.b.seqP2lFail = TRUE;
        Debug_Log(cLogAux,cLogDebug,("[P2L ] SRU|0x%4x lastpba -> DIE|%3x WL|%3x PL|%d PT|%d BK|%4x\n",
                        sRu,
                        lastpba->die, lastpba->wl, lastpba->plane, lastpba->pageType, lastpba->block));
    }
    gP2LCheck.b.mediaIssueCnt--;
    #if (ENABLE_GC == TRUE)
    GC_DecReadCount(pReq->sRu, pReq->sq.paaCnt, GC_R_DEC_P2L_ERR);
    #endif
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void P2l_LastPbaNext(P2LPba4B_t* lastpba)
{
    uint16_t       sRu;
    uint8_t        planeCnt, plBmp;
    sRu = lastpba->block;
    //if (gP2LCheck.b.seqP2lFail == FALSE)
    {
        gP2LCheck.b.auxplIdx = 0;
        lastpba->die++;
        while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT &&
                    (lastpba->die < gNfInfo.numDie) &&
                    (lastpba->wl < gNfInfo.numWl))
        {
            lastpba->die++;
        }
        if (lastpba->die >= gNfInfo.numDie)
        {
            lastpba->die = 0;
            lastpba->wl++;
            while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT &&
                    (lastpba->die < gNfInfo.numDie) &&
                    (lastpba->wl < gNfInfo.numWl))
            {
                lastpba->die++;
            }
            ASSERT(lastpba->wl != gNfInfo.numWl);
        }
        AUX_CHECK_RAID_PU(lastpba);
        lastpba->block    = sRu;
        #if (VPINFO_ENABLE == TRUE)
        // planeCnt          = PU_RU_NODE_V_PLCNT(lastpba->die, lastpba->block);
        // plBmp             = PU_RU_NODE_V_PLBMP(lastpba->die, lastpba->block);
        // lastpba->plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.auxplIdx);
        lastpba->plane    = 0;
        #else
        planeCnt          = MAX_PL_PER_RU;
        lastpba->plane    = gP2LCheck.b.auxplIdx;
        #endif
        lastpba->pageType = 0; // already 0
    }
}
DRAM_CODE void P2l_LastPbaJumpNext(P2LPba4B_t* lastpba , uint32_t planeIdx)
{
    uint16_t       sRu;
    uint8_t        planeCnt, plBmp;
    if (lastpba->all32 == DWORD_MASK) // first p2l fail
    {
        sRu                  = gGcStateInfo.srcRu;
        gP2LCheck.b.auxplIdx = 0;
        lastpba->wl          = 0;
        lastpba->die         = 0;
        while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT)
        {
            lastpba->die++;
        }
        AUX_CHECK_RAID_PU(lastpba);
        ASSERT(!(lastpba->die >= MAX_DIE_NUM));
        lastpba->block    = sRu;
        #if (VPINFO_ENABLE == TRUE)
        // planeCnt          = PU_RU_NODE_V_PLCNT(lastpba->die, lastpba->block);
        // plBmp             = PU_RU_NODE_V_PLBMP(lastpba->die, lastpba->block);
        // lastpba->plane    = FTL_GET_PLIDX(plBmp, gP2LCheck.b.auxplIdx);
        lastpba->plane    = 0;
        #else
        planeCnt          = MAX_PL_PER_RU;
        lastpba->plane    = 0;
        #endif
        lastpba->pageType = 0;// already 0
    }
    else
    {
        P2l_LastPbaNext(lastpba);
        // if(planeIdx == 0 )P2l_LastPbaNext(lastpba);
    }
}
//-----------------------------------------------------------------------------
/**
    Get P2L Info die
**/
//-----------------------------------------------------------------------------
uint16_t P2L_GetP2lInfoDie(uint32_t sRu)
{
    //TODO : PLP Check
    uint16_t p2lInfoDie = (PU_NUM_PER_SPU - 1), raidDie = WORD_MASK;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    raidDie = 0;

    while ((PU_RU_NODE_ST(raidDie, sRu) == RU_STATE_DEFECT) || ((PU_RU_NODE_V_PLCNT(raidDie, sRu)) != MAX_PL_PER_RU))
    {
        raidDie++;
    }
    #endif

    while ((PU_RU_NODE_ST(p2lInfoDie, sRu) == RU_STATE_DEFECT) || (raidDie == p2lInfoDie))
    {
        p2lInfoDie--;
    }

    return p2lInfoDie;
}

#if (PLP_SERVICE_TEST)
MODULE_SECTION_IDS
FioReq_t* P2L_PlpCopyReq(FioReq_t* pReq, bool fmtChg)
{
    uint32_t  stream       = pReq->plmtID;
    uint32_t  sru          = pReq->sq.paaL.ru;
    uint32_t  destStream   = (stream == GC_STREAM_ID)? SRU_NODE_STRM(sru) : stream;
    FioReq_t* pReqCpy      = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_P2LWRITE, pReq->sq.flushIdx, pReq->plmtID, destStream);
    pReqCpy->reqHdr.die    = pReq->reqHdr.die;

    #if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
    pReqCpy->sq.plInfo     = pReq->sq.plInfo;
    pReqCpy->sq.gcP2l      = pReq->sq.gcP2l;
    #else
    pReqCpy->sq.plCnt      = pReq->sq.plCnt;
    pReqCpy->sq.gcP2l      = pReq->sq.gcP2l;
    #endif

    pReqCpy->sq.paaL.all32 = pReq->sq.paaL.all32;
    pReqCpy->sq.auxAddr    = pReq->sq.auxAddr;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReqCpy->sq.raidCmd    = pReq->sq.raidCmd;
    pReqCpy->sq.raidGroup  = pReq->sq.raidGroup;
    #endif

    pReqCpy->sq.bufAddr = pReq->sq.bufAddr;

    return pReqCpy;
}
bool P2L_PlpFlushP2L(PlacementMgr_t* plmtMgr, uint8_t stream, uint32_t plmtID, uint32_t flushIdx, uint8_t lastDie)
{
    if ((!lastDie) && gPlpStateInfo.areaP2LD[stream].tag != PLP_TAG_P2LData)
    {
        gPlpStateInfo.areaP2LD[stream].tag = PLP_TAG_P2LData;
    }
    else if ((lastDie) && gPlpStateInfo.areaP2LI[stream].tag != PLP_TAG_P2LINFO)
    {
        gPlpStateInfo.areaP2LI[stream].tag = PLP_TAG_P2LINFO;
    }

    uint64_t  bAddr;
    uint32_t  buffOfset, aAddr, areaIdx;
    uint16_t  paaIdx, startPlane, planeCount, sRu, die;
    uint8_t   puId, puSize, slcPuSize, beCoreOfst, numReq;
    FioReq_t* pReq;
    Paa_t     paa, firstPaa;

    if (lastDie == TRUE)
    {
        // check IDS no excced last IDS address
        uint32_t addr, idsTailAddr;
        idsTailAddr = (uint32_t)IDS_ALLOCATOR.pFreeBufEnd1;
        addr        = (uint32_t)&gP2LInfo[P2L_INFO_ID(stream, 0)];
        // D_PRINTF("IDS Tail Addr:%x.%x\n", idsTailAddr, addr);
        ASSERT((addr + MAX_SLC_SIZE_PER_DIE_AUFMT) < idsTailAddr);
    }
    bAddr   = (lastDie == TRUE) ? (uint32_t)&gP2LInfo[P2L_INFO_ID(stream, 0)] :
        ((uint32_t)gP2LFlushAddr[stream] + (flushIdx / P2L_ALIGN_16K) * PLMT_OPEN_STREAM_FMT_16K(stream));
    areaIdx = (lastDie) ? (PlpP2LInfo + stream) : (PlpP2LData + stream);
    bAddr   >>= 2;
    aAddr   = ((uint32_t)gP2LAuxBufAddr);

    return PlmtCtrl_PlpBlkWrite(bAddr, aAddr, areaIdx, stream);
}

void P2L_PlpFillP2LInfo(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    uint32_t flushStart = 0;
    uint16_t totalPlane, lastPuPlIdx, lastPu, totalIdx;
    uint16_t puId = plmtMgr->puIdx;

    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32    = gUpdateIdx[stream];
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32     = puId;
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx = (gP2LFlushCnt[stream]);

    Debug_Log(cLogSpor, cLogDebug, ("[P2L Info T] N|%5d T|%5d\n",   P2L_TLC_INFO_TOTAL_PU,       gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32));
    Debug_Log(cLogSpor, cLogDebug, ("[P2L Info T] N|%5d L|%5d\n",   P2L_TLC_INFO_LAST_PU,        gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32));
    Debug_Log(cLogSpor, cLogDebug, ("[P2L Info T] N|%5d F|%5d\n",   P2L_TLC_INFO_TOTAL_IDX,      gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx));
    Debug_Log(cLogSpor, cLogDebug, ("[P2L Info T] N|%5d V|%X \n",   P2L_TLC_INFO_TOTAL_IDX,      gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt));
}

void P2L_PlpFlushP2LHandle(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    uint32_t  plmtID, remainP2LDieCnt, updateIdx=0, flushIdx=0;
    uint16_t  jobCnt, pu, puId = SRU_PU_ID;
    uint8_t   numReq, reqstream, streamOrigin;
    FioReq_t* pReq;

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;
    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 4) //max 3 data + 1 info
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
        PlmtCtrl_ProcMediaDone();
    }

    if (stream != GC_STREAM_ID_CLOSE)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
        if (gUpdateIdx[stream] != 0)
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo, ("[P2L ] pu|%02x of|%02x pg|%03x\n",plmtMgr->puIdx, plmtMgr->paaL.ofst, plmtMgr->paaL.page));
            #endif
        }

        updateIdx = gUpdateIdx[stream];

        ASSERT(updateIdx>=flushIdx);
        remainP2LDieCnt = updateIdx - flushIdx;
        Debug_Log(cLogSpor, cLogDebug, ("[P2L] UpdateIdx|%x FlushIdx|%x Remain|%x\n", updateIdx, flushIdx, remainP2LDieCnt));
        // flush P2L data
        if (remainP2LDieCnt > 0)
        {
            numReq = (remainP2LDieCnt / MAX_CNT_PER_DIE_PLP) + (remainP2LDieCnt % MAX_CNT_PER_DIE_PLP ? 1 : 0);
            for(uint8_t round = 0; round < numReq; round++)
            {
                while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
                {
                    PlmtCtrl_ProcMediaDone();
                }
                ASSERT(updateIdx>=flushIdx);
                while((P2L_PlpFlushP2L(plmtMgr, stream, plmtID, flushIdx, FALSE) != TRUE)){__nop();}
                flushIdx += MAX_CNT_PER_DIE_PLP;
            }
        }
        else
        {
            Debug_Log(cLogSpor, cLogDebug, ("[P2L ] No P2L Data Needed Flush\n"));
        }
    }

    // deal with already full p2l info req in pool by stream
    jobCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LI_FLUSH];
    while(jobCnt--)
    {
        pReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_P2LI_FLUSH);
        reqstream = (pReq->plmtID) - (CURR_PLMT_PU_ID * MAX_STREAM_NUM);

        if (reqstream == streamOrigin)
        {
            if (stream == GC_STREAM_ID)
            {
                uint8_t curGcStream = SRU_NODE_STRM(pReq->sq.paaL.ru);
                if (gGcOpenRuStream != curGcStream)
                {
                    if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = curGcStream;
                    ASSERT(gGcCloseRuStream == curGcStream);
                    FIO_PushReq(FIO_REQ_POOL_SPOR_P2LI_FLUSH, pReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                uint8_t curGcStream = SRU_NODE_STRM(pReq->sq.paaL.ru);
                if (gGcCloseRuStream != curGcStream)
                {
                    D_PRINTF("Wrong Stream|%d\n", curGcStream);
                    ASSERT(0);
                }
            }
            PlmtCtrl_PlpReqModify(pReq, PlpP2LInfo, stream);
            FIO_PushReq(FIO_REQ_POOL_FREE, pReq); // pReq would send to BE so need to free here

            // save pba info
            // FtlFragPba4B_t pba = {0};
            Paa_t pba = {0};
            pu        = pReq->reqHdr.die;
            pba.b.ch  = DIE_TO_CH(pu);
            pba.b.ce  = DIE_TO_CE(pu);
            pba.b.lun = DIE_TO_LN(pu);
            pba.b.page  = pReq->sq.paaL.page;
            pba.b.block = pReq->sq.paaL.ru;
            ASSERT(gPlpP2LICnt[stream] == 0);
            SYSINFO->d.MiscData.d.P2LInfoPba[stream] = pba.all;
            gPlpP2LICnt[stream]++;
            Debug_Log(cLogSpor, cLogInfo, ("P2LI St|%02x C|%02x pg|%03x pu|%02x\n", reqstream, gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LI_FLUSH], pba.b.page, pu));
        }
        else
        {
            // stream no match, push back
            FIO_PushReq(FIO_REQ_POOL_SPOR_P2LI_FLUSH, pReq);
        }
    }

    if (stream != GC_STREAM_ID_CLOSE)
    {
        // deal with remain p2l data and p2l info
        if (gUpdateIdx[stream] != 0 || gP2LFlushCnt[stream] != 0)
        {
            P2L_PlpFillP2LInfo(plmtMgr, stream);
            while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
            {
                PlmtCtrl_ProcMediaDone();
            }
            while((P2L_PlpFlushP2L(plmtMgr, stream, plmtID, flushIdx, TRUE) != TRUE)){__nop();}
        }
        else
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo, ("[P2L ] No save P2LI ST|%d\n", stream));
            #endif
        }
    }

}

void P2L_PlpP2lSyIn(uint8_t stream)
{
    // rebuild p2l
    SYSINFO->d.MiscData.d.sporFullP2LDCnt[stream] = gPlpP2LDCnt[stream];
    SYSINFO->d.MiscData.d.sporFullP2LICnt[stream] = gPlpP2LICnt[stream];
}
void P2L_PlpProcP2L(uint8_t stream)
{
    PlacementMgr_t *plmtMgr;
    FioReq_t* pReq;
    uint32_t plmtID;
    uint16_t jobCnt, pu;
    uint8_t  reqstream, streamOrigin;

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;

    // deal with already full p2l data req in pool by stream
    jobCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LD_FLUSH];
    while(jobCnt--)
    {
        pReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_P2LD_FLUSH);
        reqstream = (pReq->plmtID) - (CURR_PLMT_PU_ID * MAX_STREAM_NUM);
        if (reqstream == streamOrigin)
        {
            if (stream == GC_STREAM_ID)
            {
                uint8_t curGcStream = SRU_NODE_STRM(pReq->sq.paaL.ru);
                if (gGcOpenRuStream != curGcStream)
                {
                    if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = curGcStream;
                    ASSERT(gGcCloseRuStream == curGcStream);
                    FIO_PushReq(FIO_REQ_POOL_SPOR_P2LD_FLUSH, pReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                uint8_t curGcStream = SRU_NODE_STRM(pReq->sq.paaL.ru);
                if (gGcCloseRuStream != curGcStream)
                {
                    D_PRINTF("Wrong Stream|%d\n", curGcStream);
                    ASSERT(0);
                }
            }
            PlmtCtrl_PlpReqModify(pReq, PlpP2LData, stream);
            FIO_PushReq(FIO_REQ_POOL_FREE, pReq); // pReq would send to BE so need to free here

            // save pba info
            // FtlFragPba4B_t pba = {0};
            Paa_t pba   = {0};
            pu          = pReq->reqHdr.die;
            pba.b.ch    = DIE_TO_CH(pu);
            pba.b.ce    = DIE_TO_CE(pu);
            pba.b.lun   = DIE_TO_LN(pu);
            pba.b.page  = pReq->sq.paaL.page;
            pba.b.block = pReq->sq.paaL.ru;
            ASSERT(gPlpP2LDCnt[stream] < MAX_FULL_P2LD_CNT);
            SYSINFO->d.MiscData.d.P2LDataPba[gPlpP2LDCnt[stream] + (stream * MAX_FULL_P2LD_CNT)] = pba.all;
            gPlpP2LDCnt[stream]++;
            Debug_Log(cLogSpor, cLogInfo, ("[P2L ] P2LD St|%02x C|%02x pg|%03x pu|%02x\n", reqstream, gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LD_FLUSH], pba.b.page, pu));
        }
        else
        {
            // stream no match, push back
            FIO_PushReq(FIO_REQ_POOL_SPOR_P2LD_FLUSH, pReq);
        }
    }

    // deal with remain p2l data and p2l info
    plmtID   = PLMTID(CURR_PLMT_PU_ID, streamOrigin);
    plmtMgr  = &PLMTMGR(plmtID);
    P2L_PlpFlushP2LHandle(plmtMgr, stream);
    P2L_PlpP2lSyIn(stream);
}
#endif

#if (AUXREAD_ENABLE == TRUE)
#if (VPINFO_ENABLE == TRUE)
uint8_t  P2L_Aux_3PlaneCheck(P2LPba4B_t* lastPba , uint32_t plane ,uint32_t parityPu)
{
    VPINFO_t*  planeTbl      = &gGcStateInfo.pSrcVpInfo[lastPba->die];
    uint32_t   p3Idx        = (planeTbl->cnt == gNfInfo.numPlane)? gNfInfo.numPlane : FFS((~(planeTbl->bmp) & FTL_PLBMP_MASK));
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if(plane == p3Idx && (parityPu != lastPba->die) && planeTbl->cnt < gNfInfo.numPlane)
    {
        #if (P2L_AUX_TEST_DUMP)
        Debug_Log(cLogAux,cLogInfo,("[AUX ] BAD PLANE DIE|%3x BLK|%4x WL|%4x in PL|%3d I|%d D|%d\n",lastPba->die, lastPba->block, lastPba->wl , p3Idx , gP2LCheck.b.auxIssueIdx , gP2LCheck.b.auxDoneCnt));
        #endif
        P2L_AuxDone_AuxDummy(gP2LCheck.b.auxIssueIdx);
        gP2LCheck.b.auxIssueIdx += gNfInfo.numFrag;
        gP2LCheck.b.auxDoneCnt  += gNfInfo.numFrag;
        return TRUE;
    }
    #endif
    return FALSE;
}
#endif
void  P2L_AuxDone_AuxDummy(uint16_t laaBufIdx)
{
    uint32_t p2lBufIdx = gP2LCheck.b.currBufIdx;

    if(p2lBufIdx >= P2L_READ_BUFF_CNT || gP2LCheck.b.index >= P2L_ALIGN_16K) ASSERT(0);

    gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];

    for (uint8_t i = 0 ; i < gNfInfo.numFrag ; i++)
    {
        uint32_t offset = (laaBufIdx) + i;
        if(offset >= ACR_MAX_AU_CNT_PER_WL || gP2LCheck.b.index >= P2L_ALIGN_16K)
        {
            D_PRINTF("[AUX] Done %d %d %d %d %dlaa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i , offset ,gP2L8BAuxBuf[offset].wr.laa, gP2L8BAuxBuf[offset].wr.nsId);
            ASSERT(0);
        }
        gP2LTblRead->idx[gP2LCheck.b.index].data[offset].nsId = BYTE_MASK;
        gP2LTblRead->idx[gP2LCheck.b.index].data[offset].laa  = GC_DUMMY_MASK;
    }
}
void  P2L_AuxDone_AuxCopy(FioReq_t* pReq)
{
    uint8_t auxError = FALSE;
    uint16_t laaBufIdx = (pReq->sq.auxAddr - ((uint32_t)gP2L8BAuxBuf)) / (sizeof(Aux_t) * gNfInfo.numFrag);
    uint32_t p2lBufIdx = gP2LCheck.b.currBufIdx;

    if(p2lBufIdx >= P2L_READ_BUFF_CNT || gP2LCheck.b.index >= P2L_ALIGN_16K) ASSERT(0);

    gP2LTblRead = (P2LTable_t*)&gP2LReadIdsBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];
    
    if(pReq->reqHdr.status)
    {
        D_PRINTF("[AUX] auxAddr : 0x%8X status |%4d RID|%d\n" , pReq->sq.auxAddr , pReq->reqHdr.status , pReq->reqHdr.rid);
    }

    for (uint8_t i = 0 ; i < gNfInfo.numFrag ; i++)
    {
        uint32_t offset = (laaBufIdx * gNfInfo.numFrag) + i;
        if(offset >= ACR_MAX_AU_CNT_PER_WL || gP2LCheck.b.index >= P2L_ALIGN_16K || (gP2L8BAuxBuf[offset].wr.nsId >= FTL_NS_TOTAL_COUNT && gP2L8BAuxBuf[offset].wr.laa < GC_DUMMY_MASK))
        {
            auxError = TRUE;
            D_PRINTF("[AUX] error trigger!!! get wrong laa & nsid \n!!!");
            D_PRINTF("[AUX] auxAddr : %8X status |%4d\n" , pReq->sq.auxAddr , pReq->reqHdr.status);
            D_PRINTF("[AUX] P2L_AuxDone_AuxCopy curIdx %d index| %d laaBBufIdx/4 %d i |%d laa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i ,gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 0].wr.laa, gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 0].wr.nsId);
            D_PRINTF("[AUX] P2L_AuxDone_AuxCopy %d %d %d %d laa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i ,gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 1].wr.laa, gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 1].wr.nsId);
            D_PRINTF("[AUX] P2L_AuxDone_AuxCopy %d %d %d %d laa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i ,gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 2].wr.laa, gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 2].wr.nsId);
            D_PRINTF("[AUX] P2L_AuxDone_AuxCopy %d %d %d %d laa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i ,gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 3].wr.laa, gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + 3].wr.nsId);
            //ASSERT(0);


        }
        else
        {
            D_PRINTF("[AUX] auxAddr : %8X status |%4d\n" , pReq->sq.auxAddr , pReq->reqHdr.status);
            D_PRINTF("[AUX] P2L_AuxDone_AuxCopy curIdx %d index| %d laaBBufIdx/4 %d i |%d laa|%8X nsId|%d\n" ,p2lBufIdx, gP2LCheck.b.index ,laaBufIdx , i ,gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + i].wr.laa, gP2L8BAuxBuf[(laaBufIdx * gNfInfo.numFrag) + i].wr.nsId);
        }
        gP2LTblRead->idx[gP2LCheck.b.index].data[offset].nsId = gP2L8BAuxBuf[offset].wr.nsId;
        gP2LTblRead->idx[gP2LCheck.b.index].data[offset].laa  = gP2L8BAuxBuf[offset].wr.laa;
    }
    if(auxError)
    {
        for (uint8_t idx = 0; idx < gNfInfo.numFrag; idx++)
        {
            uint32_t offset = (laaBufIdx * gNfInfo.numFrag) + idx;

            gP2LTblRead->idx[gP2LCheck.b.index].data[offset].nsId = gP2L8BAuxBuf[offset].wr.nsId = 0;
            gP2LTblRead->idx[gP2LCheck.b.index].data[offset].laa  = gP2L8BAuxBuf[offset].wr.laa  = GC_DUMMY_MASK;
            D_PRINTF("[AUX] ReqError in Copy Brian ofst|%d ADDR |%8X\n" ,offset, gP2L8BAuxBuf[offset].wr.laa);
        }
    }
}
void  P2L_ReqDone_AUXRead(FioReq_t* pReq)
{
    uint16_t servRu = pReq->sRu;
    gP2LCheck.b.auxDoneCnt += gNfInfo.numFrag;
    P2L_AuxDone_AuxCopy(pReq);
    if (gP2LCheck.b.auxDoneCnt > gNfInfo.numFrag * gNfInfo.numProgUnit * gNfInfo.numPlane)
    {
        Debug_Log(cLogAux, cLogInfo, ("[AUX ] SRU|0x%4x read Cnt|%3d\n", servRu, gP2LCheck.b.auxDoneCnt));
        ASSERT(0);
    }

    #if (ENABLE_GC == TRUE)
    GC_DecReadCount(servRu, pReq->sq.paaCnt, GC_R_DEC_AUX);
    #endif
    gP2LCheck.b.mediaIssueCnt--;
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void P2L_ReqError_AUXRead(FioReq_t* pReq)
{
    uint16_t servRu = pReq->sRu;
    gP2LCheck.b.auxDoneCnt += gNfInfo.numFrag;

    if (pReq->reqHdr.status & FIO_S_BLANK_ERR)
    {
        // only prog fail error handle flow will happend aux readempty, por read fail
        gP2LCheck.b.auxReadEmpty = TRUE;

        Debug_Log(cLogAux, cLogInfo, ("[AUX ] SRU|0x%4x read empty DIE|%3x\n", servRu, pReq->reqHdr.die));
        P2L_AUX_TRACELOG3(300  , servRu , pReq->reqHdr.die);
    }
    else
    {
        Debug_Log(cLogAux, cLogInfo, ("[AUX ] SRU|0x%4x read fail  DIE|%3x\n", servRu, pReq->reqHdr.die));
        P2L_AUX_TRACELOG3(301  , servRu , pReq->reqHdr.die);
        // set leak pool flag
        SRU_NODE_AUXFAIL(servRu) = TRUE;
        Aux_t* pAuxPtr = (Aux_t*)pReq->sq.auxAddr;
        for (uint8_t idx = 0; idx < gNfInfo.numFrag; idx++)
        {
            (pAuxPtr + idx)->wr.laa = GC_DUMMY_MASK;
        }
        P2L_AuxDone_AuxCopy(pReq);
    }

    #if (ENABLE_GC == TRUE)
    GC_DecReadCount(servRu, pReq->sq.paaCnt, GC_R_DEC_AUX_ERR);
    #endif
    gP2LCheck.b.mediaIssueCnt--;
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#endif

//-----------------------------------------------------------------------------
/**
    P2L Dump Info : Vac Check
**/
//-----------------------------------------------------------------------------
DRAM_CODE void P2L_RebuildInfoDebug(uint8_t stream, uint32_t plmtID, uint16_t puId, uint16_t sRu, uint8_t needCycle)
{
    if (needCycle == TRUE) // open ru/sru
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Buf RB] gPlmtMgr: stId|%2d SRU|0x%4X Pu|%2d pg|0x%4x(wl0x%3x) of|%2d PlmtID|%3d nodeVac|%d\n",
            stream,
            gPlmtMgr[plmtID].paaL.ru,
            gPlmtMgr[plmtID].puIdx,
            gPlmtMgr[plmtID].paaL.page,
            (gPlmtMgr[plmtID].paaL.page / gNfInfo.numProgUnit),
            gPlmtMgr[plmtID].paaL.ofst,
            plmtID,
            SRU_VAC(gPlmtMgr[plmtID].paaL.ru) ));
    }
}

#if (P2L_AUX_READ_COMPARE == TRUE)
DRAM_CODE void P2lDbg_LaaCmp(P2LBuffer_t info , int index , int p2lBufIdx)
{
    P2LBuffer_t    info2;
    P2LTable_t*    pP2LReadDbgTable;
    uint32_t       errCnt = 0;
    if(gP2LCheck.b.p2lstatus  == P2L_FAIL)
    {
        pP2LReadDbgTable = (P2LTable_t*)&gP2LReadAuxBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];//gP2LReadAuxBuff

        MEM_COPY(&info2.data[0], &pP2LReadDbgTable->idx[index].data[0], (sizeof(Aux_t) * P2L_ACR_UPDATE_COUNT));

        if(gP2LTblRead->idx[index].pba.all32 !=  pP2LReadDbgTable->idx[index].pba.all32)
        {
            D_PRINTF("[P2L ][CHEK] %d %d paa %8X %8X Error!\n"
            ,p2lBufIdx,index, gP2LTblRead->idx[index].pba, pP2LReadDbgTable->idx[index].pba);
            D_PRINTF("[P2L ] CHK Failed!! idx %d %d %d wl %d pl %d ru.pu%d %d pt %d 0x%8X vs wl %d pl %d ru.pu%d %d pt %d 0x%8X\n"
            ,gP2LCheck.b.index, gP2LCheck.b.p2lstatus ,p2lBufIdx,
            gP2LTblRead->idx[index].pba.wl,
            gP2LTblRead->idx[index].pba.plane,
            gP2LTblRead->idx[index].pba.block,
            gP2LTblRead->idx[index].pba.die ,
            gP2LTblRead->idx[index].pba.pageType ,
            gP2LTblRead->idx[index].pba.all32,
            pP2LReadDbgTable->idx[index].pba.wl,
            pP2LReadDbgTable->idx[index].pba.plane,
            pP2LReadDbgTable->idx[index].pba.block ,
            pP2LReadDbgTable->idx[index].pba.die ,
            pP2LReadDbgTable->idx[index].pba.pageType ,
            pP2LReadDbgTable->idx[index].pba.all32);
            errCnt++;
        }
        for(int i = 0 ; i < P2L_ACR_UPDATE_COUNT ; i++)
        {
            #if (P2L_AUX_TEST_DUMP == TRUE)
            gErrorAduCnt++;
            #endif

            if(info.data[i].laa != info2.data[i].laa)
            {
                Debug_Log( cLogMediaFtlLut, cLogError, ("[P2L ] idx |%d %d Laa|%8X vs %8X ERROR!\n",index,i
                ,info.data[i].laa , info2.data[i].laa));
                errCnt++;
            }
        }
    }
    if(errCnt >= 1) ASSERT(0);
}
DRAM_CODE void P2lDbg_LastPaaCmp(P2LPba4B_t srcPba)
{
    uint32_t        p2lBufIdx = gP2LCheck.b.currBufIdx;
    P2LPba4B_t      cmpPba;
    if (srcPba.pageType == 0 && srcPba.plane == 0)
    {
        P2LTable_t* pBackUpTable  = (P2LTable_t*)&gP2LReadAuxBuff[p2lBufIdx * P2L_READ_TOT_BUF_SIZE_PER_PU];
        cmpPba                    = pBackUpTable->idx[gP2LCheck.b.index].pba;
        if (cmpPba.all32 != srcPba.all32)
        {
            D_PRINTF("[P2L ] AUX Read!! idx %d %d %d G|wl %d pl %d ru.pu%d %d pt %d 0x%8X A|wl %d pl %d ru.pu%d %d pt %d 0x%8X Error!!\n"
            ,gP2LCheck.b.index, gP2LCheck.b.p2lstatus ,p2lBufIdx,
            srcPba.wl,srcPba.plane, srcPba.block ,srcPba.die ,srcPba.pageType ,srcPba.all32,
            cmpPba.wl,cmpPba.plane, cmpPba.block ,cmpPba.die ,cmpPba.pageType ,cmpPba.all32);
            ASSERT(0);
        }
        // else
        // {
        //     D_PRINTF("[P2L ] AUX Read!! idx %d %d %d G|wl %d pl %d ru.pu%d %d pt %d 0x%8X A|wl %d pl %d ru.pu%d %d pt %d 0x%8X \n"
        //     ,gP2LCheck.b.index, gP2LCheck.b.p2lstatus ,p2lBufIdx,
        //     srcPba.wl,srcPba.plane, srcPba.block ,srcPba.die ,srcPba.pageType ,srcPba.all32,
        //     cmpPba.wl,cmpPba.plane, cmpPba.block ,cmpPba.die ,cmpPba.pageType ,cmpPba.all32);
        // }
    }
}
#endif
void P2L_AuxTraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6)
{
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceP2LAuxRead_t traceSsLog;
    traceSsLog.logId       = logId;
    traceSsLog.sru         = p2;
    traceSsLog.param1      = p3;
    traceSsLog.param2      = p4;
    traceSsLog.param3      = p5;//gLogRbBuffer.rbStartSsIdx;
    traceSsLog.param4      = p6;
    TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceP2LAuxRead_t));
    #endif
}
DRAM_CODE void P2L_DumpJobLog(void)
{
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] FlushJobBmp|%8X Cnt|%2d\n", gP2LFlushJobBmp, gP2LFlushJobCnt));
    Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] FlushJobBmp|%8X Cnt|%2d.%2d\n",
        gP2LFlushJobBmp, gP2LFlushJobCnt, CountNumberOfOnes(gP2LFlushJobBmp)));

    for (uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        if (gP2LFlushAddr[stream] == DWORD_MASK)
        {
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] FlushReq Stream|%2d Addr|%8X Idx|XX\n",
                stream, gP2LFlushAddr[stream]));
        }
        else
        {
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] FlushReq Stream|%2d Addr|%8X Idx|%2d\n",
                stream, gP2LFlushAddr[stream], P2L_FLUSH_JOB_IDX(gP2LFlushAddr[stream])));
        }
    }

    for (uint32_t i = 0; i < P2L_PU_SIZE_MAX_IDX; i++)
    {
        uint32_t act = (gP2LFlushJobBmp & BIT(i))? 1 : 0;
        Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L] Idx|%2d Addr|%8X Act|%1d\n",
            i, P2L_FLUSH_JOB_ADDR(i), act));
    }
}
DRAM_CODE void P2L_DumpInfo(uint32_t* param)
{
    Debug_Log( cLogFtl,cLogInfo, ("-----P2L Dump Info ----\n"));
    // DBINFO 6 X
    switch (param[1])
    {
        case P2L_DUMP_SET_END: // dbinfo 6 0
        {
            P2L_RebuildStart();
            break;
        }
        case P2L_DUMP_JOB_INFO: // dbinfo 6 1
        {
            Debug_Log( cLogFtl,cLogInfo, ("[P2L ] Host|%8X.%8X.%8X Gc|%8X FreeCnt|%2d\n", gP2LFlushAddr[HOST_STREAM_ID_4K], gP2LFlushAddr[HOST_STREAM_ID_4K8], gP2LFlushAddr[HOST_STREAM_ID_4K64], gP2LFlushAddr[GC_STREAM_COUNT], gP2LFlushJobCnt));
            break;
        }
        case P2L_DUMP_NODE_VAC: // dbinfo 6 2 {0}
        {
            uint32_t top = 16 + param[2] * 20;
            uint32_t stream = 0;
            for(uint32_t sru = top; sru < (top + 20); sru++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L RB2] Vac: sru|0x%3x nodeVac|0x%8x(%8d) \n",
                    sru,
                    SRU_VAC(sru),
                    SRU_VAC(sru) ));
            }
            break;
        }
        case P2L_DUMP_P2LINFO: // dbinfo 6 4
        {
            uint8_t stream = 0;
            for(uint8_t i = 0; i < 76; i++)
            {
                Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L RB] gP2LInfo[%2d]|0x%8x\n",
                    i, gP2LInfo[P2L_INFO_ID(stream, i)] ));
            }
            break;
        }
        case P2L_DUMP_SRUTBL: // dbinfo 6 5
        {
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[P2L ] gCurMaxEc|%d \n", gCurMaxEc));
            P2L_DumpJobLog();
            break;
        }
        case P2L_DUMP_RAID: // dbinfo 6 6 {level} {servPu} {stream}
        {
            uint32_t level  = param[2];
            uint32_t servPu = param[3];
            uint32_t stream = param[4];
            uint16_t   pool, count, idx;

            if (level == 0)
            {
                // raid debug
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                RaidReq_t* pRaidReq1;
                D_PRINTF("\n[RAID] == REQ INFO\n");
                for (pool = 0; pool < RAID_REQ_POOL_COUNT; pool++)
                {
                    count = 0;
                    pRaidReq1  = gRaidReqInfo->head[pool];
                    D_PRINTF("Pool[%2d] Cnt[%d]\n", pool, gRaidReqInfo->reqCnt[pool]);
                    while (pRaidReq1 != NULL)
                    {
                        D_PRINTF("WL.SRU.GRP.CNT|%4d.%4d.%2d.%3d\n", pRaidReq1->wlIdx, pRaidReq1->sRuIdx, pRaidReq1->raidGroup, pRaidReq1->reqDoneCnt);
                        pRaidReq1 = pRaidReq1->next;
                        count++;
                    }
                }
                D_PRINTF("\n");
                for (idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
                {
                    D_PRINTF("Idx[%2d] WL.SRU.GRP.CNT|%4d.%4d.%2d.%3d\n",
                        idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx, gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt);
                }
                #endif
            }
            else if (level == 1) // dbinfo 6 6 {1} {40} {0}
            {
                uint32_t plmtID;
                // plmtId debug
                plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_4K);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Plmt] Host 4K|%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
                    ,plmtID
                    ,gPlmtMgr[plmtID].puIdx
                    ,gPlmtMgr[plmtID].paaL.ru
                    ,gPlmtMgr[plmtID].paaL.page
                    ,gPlmtMgr[plmtID].paaL.ofst));

                plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_4K8);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Plmt] Host 4K8|%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
                    ,plmtID
                    ,gPlmtMgr[plmtID].puIdx
                    ,gPlmtMgr[plmtID].paaL.ru
                    ,gPlmtMgr[plmtID].paaL.page
                    ,gPlmtMgr[plmtID].paaL.ofst));

                plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_4K64);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Plmt] Host 4K64|%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
                    ,plmtID
                    ,gPlmtMgr[plmtID].puIdx
                    ,gPlmtMgr[plmtID].paaL.ru
                    ,gPlmtMgr[plmtID].paaL.page
                    ,gPlmtMgr[plmtID].paaL.ofst));

                plmtID = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Plmt] Gc|%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
                    ,plmtID
                    ,gPlmtMgr[plmtID].puIdx
                    ,gPlmtMgr[plmtID].paaL.ru
                    ,gPlmtMgr[plmtID].paaL.page
                    ,gPlmtMgr[plmtID].paaL.ofst));

                // orderFlush debug
            }
            else if (level == 2) // dbinfo 6 6 {2} {0} {0}
            {
                uint16_t pu, orderOfst;
                for(idx = 0; idx < MAX_STREAM_NUM; idx++)
                {
                    for (pu = 0; pu < MAX_DIE_NUM; pu++)
                    {
                        orderOfst = pu + idx * MAX_DIE_NUM;
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] ST|%2d PU|%3x Page|%3x\n", idx, pu, gFlushOrder[orderOfst]));
                    }
                }
            }
            else if (level == 3)
            {
                //fio debug
                FIO_DumpReqInfo(1);
                D_PRINTF("===\n");
                for (idx = 0; idx < BE_CPU_NUM; idx++)
                {
                    D_PRINTF(" gMediaReqCnt idx[%d] Cnt[%d]\n", idx, gMediaReqCnt[idx]);
                }
            }
            break;
        }
        case P2L_DUMP_POR: // dbinfo 6 7
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] PLANE_SIZE|%2d P2L_16K_PER_CNT|%d P2L_TOTAL_SIZE_PER_SRU|%d MAX_P2L_TABLE_NUM|%d\n",
                PLANE_SIZE,
                P2L_16K_PER_CNT,
                P2L_TOTAL_SIZE_PER_SRU,
                MAX_P2L_TABLE_NUM));

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] P2L_ShutdownP2L: MAX_PL_PER_RU|%2d gNfInfo.numPlane|%2d VPINFO_ENABLE|%d _NAND_MODEL_|%d\n",
                MAX_PL_PER_RU,
                gNfInfo.numPlane,
                VPINFO_ENABLE,
                _NAND_MODEL_     ));
            break;
        }
        case P2L_DUMP_AUX_DEBUG: // dbinfo 6 8 {open}
        {
            #if (P2L_AUX_TEST_DUMP == TRUE)
            gAuxReadDump = param[2];
             D_PRINTF("[P2L] Aux Debug %d\n" , gAuxReadDump);
            #endif
            break;
        }
        case P2L_DUMP_UPDATEIDX: // dbinfo 6 9 {type}
        {
            uint32_t stream = 0;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] before: stream|%d gUpdateIdx|%2d MAX_update|%d gP2LFlushCnt|%2d MAX_flushCnt|%d\n",
                stream, gUpdateIdx[stream], (MAX_CNT_PER_DIE), gP2LFlushCnt[stream], MAX_P2L_TABLE_NUM));

            if (param[2] == 1)
            {
                gUpdateIdx[stream] += MAX_CNT_PER_DIE;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] after: stream|%d gUpdateIdx|%2d MAX|%d\n",
                    stream, gUpdateIdx[stream], (MAX_CNT_PER_DIE)));
            }
            break;
        }
        case P2L_DUMP_FIRSTPBA: // dbinfo 6 A {type} {value}
        {
            uint8_t stream = 0;
            // gP2LInfo[P2L_INFO_ID(stream, 0)].pba;
            if (param[2] == 0) // pageType = 0
            {
                gP2LInfo[P2L_INFO_ID(stream, 0)].pba.pageType = param[3];
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] firstPba: pT|%2d \n",
                    gP2LInfo[P2L_INFO_ID(stream, 0)].pba.pageType ));
            }
            else if (param[2] == 1) // plane = 0
            {
                gP2LInfo[P2L_INFO_ID(stream, 0)].pba.plane = param[3];
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] firstPba: pL|%2d \n",
                    gP2LInfo[P2L_INFO_ID(stream, 0)].pba.plane ));
            }
            else if (param[2] == 2) // block = 0 ~ 0x67E
            {
                gP2LInfo[P2L_INFO_ID(stream, 0)].pba.block = param[3];
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] firstPba: blk|0x%4X \n",
                    gP2LInfo[P2L_INFO_ID(stream, 0)].pba.block ));
            }
            else if (param[2] == 3) // wl = 0 ~ 0x1c0
            {
                gP2LInfo[P2L_INFO_ID(stream, 0)].pba.wl = param[3];
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] firstPba: wl|0x%4x \n",
                    gP2LInfo[P2L_INFO_ID(stream, 0)].pba.wl ));
            }
            else if (param[2] == 4) // die = 0 ~ 0x100
            {
                gP2LInfo[P2L_INFO_ID(stream, 0)].pba.die = param[3];
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] firstPba: die|%3d \n",
                    gP2LInfo[P2L_INFO_ID(stream, 0)].pba.die ));
            }

            break;
        }
        default:
            break;
    }
}
