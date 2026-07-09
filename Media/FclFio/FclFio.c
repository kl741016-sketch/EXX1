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
#include "MemorySection.h"
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#if (LOADER  == DISABLE) && (NPD_FEATURE_ENABLE == TRUE)
#include "Npd.h"
#endif

#include "Fio.h"
#include "FclFio.h"
#include "Media.h"
#include "RegAxiMon.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
FioJobInfo_t    *gFioJobInfo;
FioJob_t        *gFioJobBuf;
FioRRData_t     *gFioRRDataBuf;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
void Fio_PrintfJobInfo(FioJob_t *pJob, uint32_t count);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fio_OneTimeInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("[MEDI] Fio_OneTimeInit\n"));

    uint32_t idx;

    // Job Init
    gFioJobInfo = MEM_AllocDtcm(sizeof(FioJobInfo_t), 8);
    gFioJobBuf  = MEM_AllocDtcm((sizeof(FioJob_t)*FIO_MAX_JOB_NUM), 8);
    #if RR_DATA_DRAM //pRRData allocate Dram
    gFioRRDataBuf = DDR_AllocBuffer("pRRData", (sizeof(FioRRData_t) * FIO_MAX_JOB_NUM), 8);
    #else            //pRRData allocate Dtcm
    gFioRRDataBuf = MEM_AllocDtcm((sizeof(FioRRData_t)*FIO_MAX_JOB_NUM), 8);
    #endif

    MEM_CLR(gFioJobInfo, sizeof(FioJobInfo_t));
    MEM_CLR(gFioJobBuf,  sizeof(FioJob_t) * FIO_MAX_JOB_NUM);
    #if RR_DATA_DRAM //pRRData allocate Dram
    MEM_CLR(gFioRRDataBuf, ALIGN_CEIL(sizeof(FioRRData_t) * FIO_MAX_JOB_NUM, 8));
    #else            //pRRData allocate Dtcm
    MEM_CLR(gFioRRDataBuf, sizeof(FioRRData_t) * FIO_MAX_JOB_NUM);
    #endif

    #if (NPD_FEATURE_ENABLE)
    /// 0            ~ FIO_JOB_NUM - 1       : for FIO_JOB_POOL_FREE     (0 ~ 255)
    /// FIO_JOB_NUM  ~ FIO_MAX_JOB_NUM - 1   : for FIO_JOB_POOL_NPD_FREE (256 ~ 271)
    for (idx = 0; idx < FIO_MAX_JOB_NUM; idx++)
    {
        gFioJobBuf[idx].fid = idx;
        gFioJobBuf[idx].pRRData = &gFioRRDataBuf[idx];

        if ((idx == 0) || (idx == FIO_JOB_NUM))
        {
            gFioJobBuf[idx].prev = NULL;
            gFioJobBuf[idx].next = &gFioJobBuf[idx + 1];
        }
        else if ((idx == FIO_JOB_NUM - 1) || (idx == FIO_MAX_JOB_NUM - 1))
        {
            gFioJobBuf[idx].prev = &gFioJobBuf[idx - 1];
            gFioJobBuf[idx].next = NULL;
        }
        else
        {
            gFioJobBuf[idx].prev = &gFioJobBuf[idx - 1];
            gFioJobBuf[idx].next = &gFioJobBuf[idx + 1];
        }
        // #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
        // Debug_Log(cLogMedia, cLogInfo, ("i %4x f %4x p %x c %x n %x \n", idx, gFioJobBuf[idx].fid, gFioJobBuf[idx].prev, &gFioJobBuf[idx], gFioJobBuf[idx].next));
        // #endif
    }

    gFioJobInfo->head[FIO_JOB_POOL_FREE]   = &gFioJobBuf[0];
    gFioJobInfo->tail[FIO_JOB_POOL_FREE]   = &gFioJobBuf[FIO_JOB_NUM - 1];
    gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] = FIO_JOB_NUM;
    // #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    // Debug_Log(cLogMedia, cLogInfo, ("h %x t %x c %d \n",
    // gFioJobInfo->head[FIO_JOB_POOL_FREE], gFioJobInfo->tail[FIO_JOB_POOL_FREE], gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE]));
    // #endif

    gFioJobInfo->head[FIO_JOB_POOL_NPD_FREE]   = &gFioJobBuf[FIO_JOB_NUM];
    gFioJobInfo->tail[FIO_JOB_POOL_NPD_FREE]   = &gFioJobBuf[FIO_MAX_JOB_NUM - 1];
    gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE] = NPD_FIO_JOB_NUM;
    // #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    // Debug_Log(cLogMedia, cLogInfo, ("h %x t %x c %d \n",
    // gFioJobInfo->head[FIO_JOB_POOL_NPD_FREE], gFioJobInfo->tail[FIO_JOB_POOL_NPD_FREE], gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE]));
    // #endif

    #else
    for (idx = 0; idx < FIO_MAX_JOB_NUM; idx++)
    {
        gFioJobBuf[idx].fid = idx;
        gFioJobBuf[idx].pRRData = &gFioRRDataBuf[idx];

        if (idx == 0)
        {
            gFioJobBuf[idx].prev = NULL;
            gFioJobBuf[idx].next = &gFioJobBuf[idx + 1];
        }
        else if (idx == FIO_MAX_JOB_NUM - 1)
        {
            gFioJobBuf[idx].prev = &gFioJobBuf[idx - 1];
            gFioJobBuf[idx].next = NULL;
        }
        else
        {
            gFioJobBuf[idx].prev = &gFioJobBuf[idx - 1];
            gFioJobBuf[idx].next = &gFioJobBuf[idx + 1];
        }
    }

    gFioJobInfo->head[FIO_JOB_POOL_FREE]   = &gFioJobBuf[0];
    gFioJobInfo->tail[FIO_JOB_POOL_FREE]   = &gFioJobBuf[FIO_MAX_JOB_NUM - 1];
    gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] = FIO_MAX_JOB_NUM;
    #endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Pop fio job from specific pool

    @param[in]  pool number
    @return     pJob
**/
//-----------------------------------------------------------------------------
void Fio_PopSpecificJob(FioJob_t* pJob, FioJobPool_t pool)
{
    if ((pJob == gFioJobInfo->head[pool]) && (pJob == gFioJobInfo->tail[pool]))
    {
        gFioJobInfo->head[pool] = gFioJobInfo->tail[pool] = NULL;
    }
    else if (pJob == gFioJobInfo->head[pool])
    {
        gFioJobInfo->head[pool]        = pJob->next;
        gFioJobInfo->head[pool]->prev  = NULL;
    }
    else if (pJob == gFioJobInfo->tail[pool])
    {
        gFioJobInfo->tail[pool]        = pJob->prev;
        gFioJobInfo->tail[pool]->next  = NULL;
    }
    else
    {
        pJob->prev->next = pJob->next;
        pJob->next->prev = pJob->prev;
    }
    pJob->next = pJob->prev = NULL;
    gFioJobInfo->jobCnt[pool]--;
}

//-----------------------------------------------------------------------------
/**
    Pop fio job from specific pool

    @param[in]  pool number
    @return     pJob
**/
//-----------------------------------------------------------------------------
FioJob_t* Fio_PopJob(FioJobPool_t pool)
{
    FioJob_t* pJob;

    ASSERT(gFioJobInfo->jobCnt[pool]);

    pJob = gFioJobInfo->head[pool];

    if (pJob == gFioJobInfo->tail[pool])
    {
        gFioJobInfo->head[pool] = gFioJobInfo->tail[pool] = NULL;
    }
    else
    {
        gFioJobInfo->head[pool] = pJob->next;
        pJob->next->prev    = NULL;
    }

    pJob->next = pJob->prev = NULL;

    gFioJobInfo->jobCnt[pool]--;

    pJob->pool = FIO_JOB_POOL_NULL;

    return pJob;
}

//-----------------------------------------------------------------------------
/**
    Push fio job into specific pool

    @param[in]  pool number
    @param[in]  pJob
**/
//-----------------------------------------------------------------------------
void Fio_PushJob(FioJobPool_t pool, FioJob_t* pJob)
{
    if (pool == FIO_JOB_POOL_WAIT)
    {
        //pool = FIO_PoolDecider(pJob);
    }

    if (gFioJobInfo->tail[pool] == NULL)
    {
        gFioJobInfo->head[pool] = gFioJobInfo->tail[pool] = pJob;
    }
    else
    {
        gFioJobInfo->tail[pool]->next = pJob;
        pJob->prev                    = gFioJobInfo->tail[pool];
        gFioJobInfo->tail[pool]       = pJob;
    }

    pJob->pool = pool;
    gFioJobInfo->jobCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    Push fio job to the head of specific pool

    @param[in]  pool number
    @param[in]  pJob
**/
//-----------------------------------------------------------------------------
void FIO_PushJobToHead(FioJobPool_t pool, FioJob_t* pJob)
{
    if (gFioJobInfo->head[pool] == NULL)
    {
        gFioJobInfo->head[pool] = gFioJobInfo->tail[pool] = pJob;
    }
    else
    {
        gFioJobInfo->head[pool]->prev = pJob;
        pJob->next = gFioJobInfo->head[pool];
        gFioJobInfo->head[pool] = pJob;
    }

    pJob->pool = pool;
    gFioJobInfo->jobCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    Dump Job Info

    @param[in]  level

**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fio_DumpJobInfo(uint32_t level)
{
    FioJob_t* pJob;
    uint16_t error = 0;
    uint16_t pool;
    uint16_t count;
    uint16_t cid;

    #define FIO_JOB_ERR_COUNT_MISMATCH    B_0
    #define FIO_JOB_ERR_INVALID_ID        B_1
    #define FIO_JOB_ERR_NOT_DONE          B_2
    #define FIO_JOB_ERR_NOT_COMPLETE      B_3


    D_PRINTF("\n[FIO ] == JOB INFO\n");

    for (pool = 0; pool < FIO_JOB_POOL_COUNT; pool++)
    {
        error = 0;

        if (gFioJobInfo->jobCnt[pool])
        {
            count = 0;
            pJob  = gFioJobInfo->head[pool];

            D_PRINTF("Pool[%2d]\n", pool);

            while (pJob && count < gFioJobInfo->jobCnt[pool])
            {
                if (pJob->fid >= FIO_MAX_JOB_NUM) error |= FIO_JOB_ERR_INVALID_ID;

                if (level)
                {
                    Fio_PrintfJobInfo(pJob, count);
                }

                pJob = pJob->next;
                count++;
            }

            if (count != gFioJobInfo->jobCnt[pool]) error |= FIO_JOB_ERR_COUNT_MISMATCH;

            if (error)  D_PRINTF("P[%2d]:%2d  ERR:%04X\n", pool, gFioJobInfo->jobCnt[pool], error);
            else        D_PRINTF("P[%2d]:%2d  OK\n"      , pool, gFioJobInfo->jobCnt[pool]);
        }
    }

    if (level)
    {
        D_PRINTF("==Processing\n");

        for (count = 0; count < FIO_MAX_JOB_NUM; count++)
        {
            pJob = (FioJob_t*)&gFioJobBuf[count];

            if (pJob->pool== FIO_JOB_POOL_NULL)
            {
                Fio_PrintfJobInfo(pJob, count);
            }
        }
    }
}

DRAM_CODE void Fio_PrintfJobInfo(FioJob_t* pJob, uint32_t count)
{
    D_PRINTF("C|%3d JobAddr|%x OP|%2d FID|%4d RID|%4d CID|%3d CPUID|%2d Pool|%2d css|%3d xordonecnt|%d cbcnt|%d paaCnt|%d XorCnt|%d nsId|%d\n",
             count,
             (uint32_t)pJob,
             pJob->reqHdr.op,
             pJob->fid,
             pJob->reqHdr.rid,
             pJob->sq.cmdIdx,
             pJob->reqHdr.cpuId,
             pJob->pool,
             pJob->sq.css,
             pJob->xordonecnt,
             pJob->sq.cbcnt,
             pJob->sq.paaCnt,
             DeviceDataFormat_GetHlbuTotalSize(pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux),
             pJob->sq.nsId);

    if (pJob->reqHdr.op <= cReqMediaCmdTypeReadEnd)
    {
        if (pJob->reqHdr.op == cReqMediaReadSlc)
        {
            D_PRINTF("      die|%3d PL.BLK.PG|%d.%4d.%4d PaaAddr|%x AuId|%2d",
                    pJob->reqHdr.die,
                    ((Paa_t)pJob->sq.paaAddr).b.plane,
                    ((Paa_t)pJob->sq.paaAddr).b.block,
                    ((Paa_t)pJob->sq.paaAddr).b.page,
                    pJob->sq.paaAddr,
                    pJob->sq.sAu);
        }
        else
        {
            D_PRINTF("      die|%3d PL.BLK.WL.SPG.FR|%d.%4d.%3d.%d.%d PaaAddr|%x AuId|%2d",
                    pJob->reqHdr.die,
                    M_PAA_TO_PLANE(pJob->sq.paaAddr),
                    M_PAA_TO_BLOCK(pJob->sq.paaAddr),
                    M_PAA_TO_WL(pJob->sq.paaAddr),
                    M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
                    M_PAA_TO_FRAG(pJob->sq.paaAddr),
                    pJob->sq.paaAddr,
                    pJob->sq.sAu);
        }
    }
    else
    {
        if (pJob->reqHdr.op == cReqMediaWriteSlc || pJob->reqHdr.op == cReqMediaEraseSlc)
        {
            Paa_t paa;
            MEM_COPY((uint32_t*)(&paa), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t));
            D_PRINTF("      die|%3d PL.BLK.PG|%d.%4d.%4d AuId|%2d",
                    pJob->reqHdr.die,
                    paa.b.plane,
                    paa.b.block,
                    paa.b.page,
                    pJob->sq.sAu);
        }
        else
        {
            #if (VPINFO_ENABLE == TRUE)
            D_PRINTF("      die|%3d ru.page.ofst.plCnt|%4d.%4d.%2d.%2d AuId|%2d vpCnt.Bmp|%2d.%2d",
                    pJob->reqHdr.die,
                    pJob->sq.paaL.ru,
                    pJob->sq.paaL.page,
                    pJob->sq.paaL.ofst,
                    pJob->sq.paaL.plCnt,
                    pJob->sq.sAu,
                    pJob->sq.plCnt,
                    pJob->sq.plBmp);
            #else
            D_PRINTF("      die|%3d ru.page.ofst|%4d.%4d.%2d AuId|%2d",
                    pJob->reqHdr.die,
                    pJob->sq.paaL.ru,
                    pJob->sq.paaL.page,
                    pJob->sq.paaL.ofst,
                    pJob->sq.sAu);
            #endif
        }
    }

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    D_PRINTF(" Raid|%d.%d", pJob->sq.raidCmd, pJob->sq.raidGroup);
    #endif
    D_PRINTF("\n");
}

//-----------------------------------------------------------------------------
/**
    Dump Plp Fcl Info

    @param[in]  level

**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fio_DumpPlpFclInfo(void)
{
    uint16_t idx;
    CoreId_t coreId = HalCpu_GetCoreId();

    D_PRINTF("\n[FCL ] == FCLCMD INFO\n");

    D_PRINTF("RWCNT|%x\n", rAxiMon.axiOutboundPendingTransactionCounterMonitorPort0.all);

    D_PRINTF("BE[%d] FclCmd Use Count|%d\n", coreId, gFclCmdUsedCnt);

    for (idx = 0; idx < MAX_NUM_OF_FCL_CMD; idx++)
    {
        if ((gFcl.fclCmd[idx].pMediaCtx->status != cIoStateInvalid))
        {
            D_PRINTF(" I|%4d OP|%2d MOD[%d] PAA[%2d.%d.%d.%d.%4X.%3X.%d.%d] RAID[%d.%d.%d] BufAdr|%x.%x\n",
                     idx,
                     gFcl.fclCmd[idx].nandOp,
                     gFcl.fclCmd[idx].pMediaCtx->flowCtrl,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.channel,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.ce,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.lun,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.plane,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.block,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.page,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.offset,
                     gFcl.fclCmd[idx].pMediaCtx->auCount,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.rim,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.raidCmd,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.startRaidId,
                     gFcl.fclCmd[idx].pMediaCtx->pBuffer[0],
                     gFcl.fclCmd[idx].pMediaCtx->pBuffer[1]
                     );
        }
    }
    #if (LOADER == DISABLE)
    Scheduler_Dump(0);
    #endif
}
//-----------------------------------------------------------------------------
/**
    Dump Fcl Info

    @param[in]  level

**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fio_DumpFclInfo(uint32_t level)
{
    uint16_t idx;
    CoreId_t coreId = HalCpu_GetCoreId();

    D_PRINTF("\n[FCL ] == FCLCMD INFO\n");

    D_PRINTF("BE[%d] FclCmd Use Count|%d\n", coreId, gFclCmdUsedCnt);

    #if ((LOADER == DISABLE) && (MEDIA_TRACK_JOB_TIME))
    if (level == 0x87)
    {
        for (idx = 0; idx < FIO_MAX_JOB_NUM; idx++)
        {
            D_PRINTF(" idx : %3d | OP|%2d Die|%3d Time|%d ns\n", idx, gMediaTime[idx].op, gMediaTime[idx].die, gMediaTime[idx].time);
        }

        return;
    }
    #endif

    // if (level)
    {
        uint32_t idx;
        #if (_CORE_ == 0)
        idx = 0;
        #elif (_CORE_ == 1)
        idx = 1;
        #elif (_CORE_ == 3)
        idx = 2;
        #endif

        for ( ; idx < gNfInfo.numDie; idx += 3)
        {
            // if (gActiveDie[idx] != 0)
            {
                D_PRINTF("ActDie[%3d]| %d\n", idx, gActiveDie[idx]);
            }
        }
    }

#if (MEDIA_SUSPEND_DBG == ENABLE)
    for (idx = 0; idx < FW_MAX_SUPPORTED_CHANNELS; idx++)
    {
        if (gSuspendCnt[idx][0] || gSuspendCnt[idx][1] || gRdCnt[idx][0] || gRdCnt[idx][1])
            D_PRINTF("die[%d]|PS %d ES %d Rd %d SusRd %d\n", idx, gSuspendCnt[idx][0], gSuspendCnt[idx][1], gRdCnt[idx][0], gRdCnt[idx][1]);
    }
    MEM_CLR(&gSuspendCnt, sizeof(uint8_t) * FW_MAX_SUPPORTED_CHANNELS * 2);
    MEM_CLR(&gRdCnt, sizeof(uint32_t) * FW_MAX_SUPPORTED_CHANNELS * 2);
#endif

    D_PRINTF("\n");

    D_PRINTF("PendCnt|%d\n", gMediaNoIpccCnt);
    gMediaNoIpccCnt = 0;

    if (level == 0) return;

    for (idx = 0; idx < MAX_NUM_OF_FCL_CMD; idx++)
    {
        if (level || (gFcl.fclCmd[idx].pMediaCtx->status != cIoStateInvalid))
        {
            D_PRINTF(" I|%4d TID[0x%4X] JobIdx|%X OP|%2d MOD[%d] AuFmt[%2d] MMH[%d] RAID[%2x.%2x.%4x] PAA[%2d.%d.%d.%d.%4X.%3X.%d]\n",
                     idx,
                     gFcl.fclCmd[idx].attributes.bits.trackId,
                     gFcl.fclCmd[idx].jobIdx,
                     gFcl.fclCmd[idx].nandOp,
                     gFcl.fclCmd[idx].pMediaCtx->flowCtrl,
                     gFcl.fclCmd[idx].pMediaCtx->dataFormat,
                     gFcl.fclCmd[idx].pMediaCtx->MMH,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.rim,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.raidCmd,
                     gFcl.fclCmd[idx].pMediaCtx->raidInfo.startRaidId,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.channel,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.ce,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.lun,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.plane,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.block,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.page,
                     gFcl.fclCmd[idx].pMediaCtx->u.l2p.fields.offset);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    fio job Init

    @param[in]  pJob
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void FIO_JobInit(FioJob_t* pJob)
{
    pJob->sq            = (FioReqSq_t){0};
    pJob->fclIdx        = 0xFFFF;
    pJob->reqHdr.status = 0;
    pJob->error         = 0;
}
