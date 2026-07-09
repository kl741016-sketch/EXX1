/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file Fio.c
//! @brief Source file for Flash IO
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#include "Fio.h"
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN || _CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "BufMgr.h"
#include "Ftl.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

#ifdef KIC_IMPROVE_PUSH_POP
#define FIO_REQWAIT_MASK (BITS( (FIO_REQ_POOL_HALT-1), FIO_REQ_POOL_WAIT_BE0_IPC))
#endif /* KIC_IMPROVE_PUSH_POP */

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if (LOADER  == DISABLE)
FioReqInfo_t* gFioReqInfo;

FioReq_t      gFioReqBuf[FIO_MAX_REQ_NUM];
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
uint32_t*     gFioLaaAddrBuf;
Paa_t*        gFioPaaBuf;
#if (BUFF_PERF_MEDIA_CHK)
FioTimeInfo_t* gFioTimeMonitor;
#endif
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
Aux_t*        gFioAuxBuf;
#endif
#else
IDS_DATA Paa_t*        gFioPaaBuf;
#endif

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_CODE Error_t FIO_OneTimeInit(void)
{
#if (LOADER  == DISABLE)
    uint32_t idx;
    gFioReqInfo = MEM_AllocDtcm(sizeof(FioReqInfo_t), 8);

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #if (BUFF_PERF_MEDIA_CHK)
    gFioTimeMonitor = MEM_AllocDtcm(sizeof(FioTimeInfo_t) * FIO_MAX_REQ_NUM, 8);
    MEM_CLR(gFioTimeMonitor, sizeof(FioTimeInfo_t) * FIO_MAX_REQ_NUM);
    #endif
    #endif

    MEM_CLR(gFioReqInfo, sizeof(FioReqInfo_t));
    MEM_CLR(gFioReqBuf,  sizeof(FioReq_t) * FIO_MAX_REQ_NUM);

    for (idx = 0; idx < FIO_MAX_REQ_NUM; idx++)
    {
        gFioReqBuf[idx].reqHdr.rid   = idx;
        gFioReqBuf[idx].reqHdr.cpuId = _CPU_FUNC_;
        if (idx < FIO_MAX_REQ_NUM)
        {
            if (idx == 0)
            {
                gFioReqBuf[idx].prev = NULL;
                gFioReqBuf[idx].next = &gFioReqBuf[idx + 1];
            }
            else if (idx == FIO_MAX_REQ_NUM - 1)
            {
                gFioReqBuf[idx].prev = &gFioReqBuf[idx - 1];
                gFioReqBuf[idx].next = NULL;
            }
            else
            {
                gFioReqBuf[idx].prev = &gFioReqBuf[idx - 1];
                gFioReqBuf[idx].next = &gFioReqBuf[idx + 1];
            }
        }
    }

    gFioReqInfo->head[FIO_REQ_POOL_FREE]   = &gFioReqBuf[0];
    gFioReqInfo->tail[FIO_REQ_POOL_FREE]   = &gFioReqBuf[FIO_MAX_REQ_NUM - 1];
    gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] = FIO_MAX_REQ_NUM;

    // TODO: Allocate below Buf if Data Core needed !

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    // Alloc PAA / LAA Buf for Req & TAA Using
    gFioPaaBuf     = MEM_AllocSids(  (sizeof(Paa_t)    * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ), 8);
    MEM_SET(gFioPaaBuf     , BYTE_MASK, (sizeof(Paa_t) * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ));
    #endif
#else
    gFioPaaBuf     = MEM_AllocSids(  (sizeof(Paa_t)    * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ), 8);
    MEM_SET(gFioPaaBuf     , BYTE_MASK, (sizeof(Paa_t) * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ));
#endif
    return cEcNoError;
}

#if (LOADER  == DISABLE)
//-----------------------------------------------------------------------------
/**
    Pop fio head request  from specific pool

    @param[in]  pool number
    @return     pReq
**/
//-----------------------------------------------------------------------------
FioReq_t* FIO_PopReqHead(FioReqPool_t pool)
{
    FioReq_t* pReq;

    ASSERT(gFioReqInfo->reqCnt[pool]);

    pReq = gFioReqInfo->head[pool];

    if (pReq == gFioReqInfo->tail[pool])
    {
        gFioReqInfo->head[pool] = gFioReqInfo->tail[pool] = NULL;

#ifdef KIC_IMPROVE_PUSH_POP
        BIT_CLR(gFioReqInfo->reqWaitBmap, (BIT(pool) & FIO_REQWAIT_MASK));
#endif /* #ifdef KIC_IMPROVE_PUSH_POP */
    }
    else
    {
        gFioReqInfo->head[pool] = pReq->next;
        pReq->next->prev        = NULL;
    }

    pReq->next = pReq->prev = NULL;

    gFioReqInfo->reqCnt[pool]--;
#if (_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN)
#ifndef KIC_IMPROVE_PUSH_POP
    if (gFioReqInfo->reqCnt[pool] == 0)
    {
        if ((pool >= FIO_REQ_POOL_WAIT_BE0_IPC) && (pool < FIO_REQ_POOL_HALT))
        {
            BIT_CLR(gFioReqInfo->reqWaitBmap, BIT(pool));
        }
    }
#endif  /* KIC_IMPROVE_PUSH_POP */
#endif

#if (NPD_FEATURE_ENABLE)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        if (gFioReqInfo->reqCnt[pool] == 0)
        {
            if ((pool >= FIO_REQ_POOL_WAIT_NPD_BE0_IPC) && (pool <= FIO_REQ_POOL_WAIT_NPD_BE2_IPC))
            {
                BIT_CLR(gFioReqInfo->reqWaitBmap, BIT(pool));
            }
        }
    #endif
#endif
    return pReq;
}

//-----------------------------------------------------------------------------
/**
    Push fio request into specific pool head

    @param[in]  pool number
    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void FIO_PushReqHead(FioReqPool_t pool, FioReq_t* pReq)
{
    if (gFioReqInfo->tail[pool] == NULL)
    {
        gFioReqInfo->head[pool] = gFioReqInfo->tail[pool] = pReq;
    }
    else
    {
        gFioReqInfo->head[pool]->prev = pReq;
        pReq->next                    = gFioReqInfo->head[pool];
        gFioReqInfo->head[pool]       = pReq;
    }

    gFioReqInfo->reqCnt[pool]++;
#if (_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN)
#ifdef KIC_IMPROVE_PUSH_POP
    gFioReqInfo->reqWaitBmap |= (BIT(pool) & FIO_REQWAIT_MASK);
#else /* KIC_IMPROVE_PUSH_POP */
    if ((pool >= FIO_REQ_POOL_WAIT_BE0_IPC) && (pool < FIO_REQ_POOL_HALT))
    {
        gFioReqInfo->reqWaitBmap |= BIT(pool);
    }
#endif /* KIC_IMPROVE_PUSH_POP */
#endif

#if (NPD_FEATURE_ENABLE)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        if ((pool >= FIO_REQ_POOL_WAIT_NPD_BE0_IPC) && (pool <= FIO_REQ_POOL_WAIT_NPD_BE2_IPC))
        {
            gFioReqInfo->reqWaitBmap |= BIT(pool);
        }
    #endif
#endif
}

//-----------------------------------------------------------------------------
/**
    Pop fio request from specific pool

    @param[in]  pool number
    @return     pReq
**/
//-----------------------------------------------------------------------------
FioReq_t* FIO_PopReq(FioReqPool_t pool, FioReq_t* pReq)
{
    ASSERT(gFioReqInfo->reqCnt[pool]);

    if ((pReq == gFioReqInfo->head[pool]) && (pReq == gFioReqInfo->tail[pool]))
    {
        gFioReqInfo->head[pool] = gFioReqInfo->tail[pool] = NULL;
    }
    else if (pReq == gFioReqInfo->head[pool])
    {
        gFioReqInfo->head[pool] = pReq->next;
    }
    else if (pReq == gFioReqInfo->tail[pool])
    {
        gFioReqInfo->tail[pool] = pReq->prev;
    }

    pReq->prev->next = pReq->next;
    pReq->next->prev = pReq->prev;

    pReq->next = pReq->prev = NULL;
    gFioReqInfo->reqCnt[pool]--;

#if (_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN)
    if (gFioReqInfo->reqCnt[pool] == 0)
    {
        if ((pool >= FIO_REQ_POOL_WAIT_BE0_IPC) && (pool < FIO_REQ_POOL_HALT))
        {
            BIT_CLR(gFioReqInfo->reqWaitBmap, BIT(pool));
        }
    }
#endif

#if (NPD_FEATURE_ENABLE)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        if (gFioReqInfo->reqCnt[pool] == 0)
        {
            if ((pool >= FIO_REQ_POOL_WAIT_NPD_BE0_IPC) && (pool <= FIO_REQ_POOL_WAIT_NPD_BE2_IPC))
            {
                BIT_CLR(gFioReqInfo->reqWaitBmap, BIT(pool));
            }
        }
    #endif
#endif
    return pReq;
}

//-----------------------------------------------------------------------------
/**
    Push fio request into specific pool

    @param[in]  pool number
    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void FIO_PushReq(FioReqPool_t pool, FioReq_t* pReq)
{
    if (gFioReqInfo->tail[pool] == NULL)
    {
        gFioReqInfo->head[pool] = gFioReqInfo->tail[pool] = pReq;
    }
    else
    {
        gFioReqInfo->tail[pool]->next = pReq;
        pReq->prev                    = gFioReqInfo->tail[pool];
        gFioReqInfo->tail[pool]       = pReq;
    }

    gFioReqInfo->reqCnt[pool]++;

#if (_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN)
#ifdef KIC_IMPROVE_PUSH_POP
    gFioReqInfo->reqWaitBmap |= (BIT(pool) & FIO_REQWAIT_MASK);
#else /* KIC_IMPROVE_PUSH_POP */
    if ((pool >= FIO_REQ_POOL_WAIT_BE0_IPC) && (pool < FIO_REQ_POOL_HALT))
    {
        gFioReqInfo->reqWaitBmap |= BIT(pool);
    }
#if (NPD_FEATURE_ENABLE)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        if ((pool >= FIO_REQ_POOL_WAIT_NPD_BE0_IPC) && (pool <= FIO_REQ_POOL_WAIT_NPD_BE2_IPC))
        {
            gFioReqInfo->reqWaitBmap |= BIT(pool);
        }
    #endif
#endif

#endif /* KIC_IMPROVE_PUSH_POP */
#endif
}

//-----------------------------------------------------------------------------
/**
    dump flash I/O driver request info

    @param[in]  level
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != 2)
DRAM_CODE void FIO_DumpReqInfo(uint32_t level)
{
    FioReq_t* pReq;
    uint16_t  error = 0;
    uint16_t  pool;
    uint16_t  count;
    uint16_t  cid;

    #define FIO_REQ_ERR_COUNT_MISMATCH    B_0
    #define FIO_REQ_ERR_INVALID_ID        B_1
    #define FIO_REQ_ERR_NOT_DONE          B_2
    #define FIO_REQ_ERR_NOT_COMPLETE      B_3

    #define FIO_REQ_DUMP_ALL              0xA

    Debug_Log(cLogCommon, cLogInfo, ("\n[FIO ] == REQUEST INFO\n"));

    for (pool = 0; pool < FIO_REQ_POOL_COUNT; pool++)
    {
        error = 0;

        Debug_Log(cLogCommon, cLogInfo, ("P[%d] C[%d] Bmp[%d]\n", pool, gFioReqInfo->reqCnt[pool], gFioReqInfo->reqWaitBmap));

        if (gFioReqInfo->reqCnt[pool])
        {
            count = 0;
            pReq  = gFioReqInfo->head[pool];

            while (pReq && count < gFioReqInfo->reqCnt[pool])
            {
                if (pReq->reqHdr.rid >= FIO_MAX_REQ_NUM) error |= FIO_REQ_ERR_INVALID_ID;

                if (level)
                {
                    /*
                    D_PRINTF("== %4d: RID[%4d] OP[%2d] S[%04X] TAA I/D/C[%3d.%3d.%3d] AddrT|%X%X AddrS|%X%X\n",
                              count, pReq->reqHdr.rid,
                              pReq->reqHdr.op,
                              pReq->reqHdr.status,
                              pReq->taa.issueCnt, pReq->taa.doneCnt, pReq->taa.currIdx,
                              U64_TO_U32_H(pReq->taa.tarAddr), U64_TO_U32_L(pReq->taa.tarAddr),
                              U64_TO_U32_H(pReq->taa.srcAddr), U64_TO_U32_L(pReq->taa.srcAddr));*/
                    Debug_Log(cLogCommon, cLogInfo, ("== %4d: RID[%4d] OP[%2d] S[%04X] CSS[%d] \n",
                              count, pReq->reqHdr.rid,
                              pReq->reqHdr.op,
                              pReq->reqHdr.status,
                              pReq->sq.css
                              ));
                    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    if ((pool != FIO_REQ_POOL_FREE) && (pReq->sq.css == BUFF2BE_GCWRITE || pReq->sq.css == BUFF2BE_GCREAD))
                    {
                        FtlFragPba4B_t  readPba;

                        if (pReq->reqHdr.op == cReqMediaWrite)
                        {
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] W PU|%3x RU|0x%4x Page|%3x ,Buf Addr|%x Buf Idx|%4d time|%d us\n", pReq->reqHdr.die, pReq->sq.paaL.ru,
                                                                                    pReq->sq.paaL.page,
                                                                                    pReq->sq.bufAddr << 2,
                                                                                    pReq->sq.gcBufIdx));
                            #if (BUFF_PERF_MEDIA_CHK)
                            Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                            #endif
                        }
                        else
                        {
                            readPba.all32 = pReq->sq.paaAddr;

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] R PU|%3x RU|0x%4x Plane|%d WL|%3x PT|%d CL|%d CNT|%d, Buf Addr|%x Buf Idx|%4d\n",
                                                        pReq->reqHdr.die,
                                                        readPba.b.block,
                                                        readPba.b.plane,
                                                        readPba.b.wl,
                                                        readPba.b.pageType,
                                                        readPba.b.clst,
                                                        pReq->sq.paaCnt,
                                                        pReq->sq.bufAddr << 2,
                                                        pReq->sq.gcBufIdx));

                            #if (BUFF_PERF_MEDIA_CHK)
                            Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                            #endif
                        }
                        Debug_Log(cLogGc, cLogInfo, ("\n"));
                    }
                    else if(pReq->reqHdr.op == cReqMediaWrite)
                    {
                        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] W Css|%d, PU|%3x RU|0x%4x Page|%3x\n",
                                    pReq->sq.css,
                                    pReq->reqHdr.die,
                                    pReq->sq.paaL.ru,
                                    pReq->sq.paaL.page
                                 ));

                        #if (BUFF_PERF_MEDIA_CHK)
                        Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                        #endif
                    }
                    #endif
                }

                pReq = pReq->next;
                count++;
            }

            if (count != gFioReqInfo->reqCnt[pool]) error |= FIO_REQ_ERR_COUNT_MISMATCH;

            if (error)  Debug_Log(cLogCommon, cLogInfo, ("P[%2d]:%2d  ERR:%04X\n", pool, gFioReqInfo->reqCnt[pool], error));
            else        Debug_Log(cLogCommon, cLogInfo, ("P[%2d]:%2d  OK\n"      , pool, gFioReqInfo->reqCnt[pool]));
        }
    }

    if (level == FIO_REQ_DUMP_ALL)
    {
        for (count = 0; count < FIO_MAX_REQ_NUM; count++)
        {
            pReq = &gFioReqBuf[count];

            Debug_Log(cLogCommon, cLogInfo, ("== %4d: RID[%4d] OP[%2d] S[%04X] CSS[%d]\n",
                      count, pReq->reqHdr.rid,
                      pReq->reqHdr.op,
                      pReq->reqHdr.status,
                      pReq->sq.css
                      ));

        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            if (pReq->sq.css == BUFF2BE_GCWRITE || pReq->sq.css == BUFF2BE_GCREAD)
            {
                FtlFragPba4B_t  readPba;

                Debug_Log(cLogGc, cLogInfo, ("\n"));

                if (pReq->reqHdr.op == cReqMediaWrite)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] W PU|%3x RU|0x%4x Page|%3x ,Buf Addr|%x%x Buf Idx|%4d\n", pReq->reqHdr.die, pReq->sq.paaL.ru,
                                                                            pReq->sq.paaL.page,
                                                                            U64_TO_U32_H(pReq->sq.bufAddr << 2),
                                                                            U64_TO_U32_L(pReq->sq.bufAddr << 2),
                                                                            pReq->sq.gcBufIdx));
                    #if (BUFF_PERF_MEDIA_CHK)
                    Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                    #endif
                }
                else
                {
                    readPba.all32 = pReq->sq.paaAddr;

                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] R PU|%3x RU|0x%4x Plane|%d WL|%3x PT|%d CL|%d CNT|%d, Buf Addr|%x.%x Buf Idx|%4d\n",
                                                pReq->reqHdr.die,
                                                readPba.b.block,
                                                readPba.b.plane,
                                                readPba.b.wl,
                                                readPba.b.pageType,
                                                readPba.b.clst,
                                                pReq->sq.paaCnt,
                                                U64_TO_U32_H(pReq->sq.bufAddr << 2),
                                                U64_TO_U32_L(pReq->sq.bufAddr << 2),
                                                pReq->sq.gcBufIdx));

                    #if (BUFF_PERF_MEDIA_CHK)
                    Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                    #endif
                }
                Debug_Log(cLogGc, cLogInfo, ("\n"));
            }
            else if(pReq->reqHdr.op == cReqMediaWrite)
            {
                uint16_t bufIdx = (uint16_t)BUFADD_TO_IDX(pReq->sq.bufAddr << 2);

                Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] W Css|%d, PU|%3x RU|0x%4x Page|%3x BufIdx|%4d\n",
                            pReq->sq.css,
                            pReq->reqHdr.die,
                            pReq->sq.paaL.ru,
                            pReq->sq.paaL.page,
                            bufIdx
                         ));

                #if (BUFF_PERF_MEDIA_CHK)
                Debug_Log(cLogGc, cLogInfo, ("       time|%d us\n", gFioTimeMonitor[pReq->reqHdr.rid].time));
                #endif
            }
        #endif
        }
    }
}
#endif
#endif
