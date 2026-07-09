/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file Raid.c
//! @brief Source file for raid.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "Raid.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#if ((_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN))
#include "miniReclainUnitManager.h"
#include "Ftl.h"
#include "DeviceTypes.h"
#include "FtlSpor.h"
#include "Fio.h"
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "P2L.h"
#include "PlacementCtrl.h"
#include "BufferMain.h"
#endif

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
RaidReqInfo_t* gRaidReqInfo;
RaidReq_t*     gRaidReqBuf;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
uint16_t*       gRaidRecoverDieIssueMax; // use for raid recovery (plp block no close wl)
#endif
//RaidReq_t      gRaidReqBuf[RAID_MAX_REQ_NUM];
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
DRAM_CODE void Raid_ReqInit(void)
{
    uint32_t idx;
    gRaidReqInfo = MEM_AllocDtcm(sizeof(RaidReqInfo_t)                  , 4);
    gRaidReqBuf  = MEM_AllocDtcm(sizeof(RaidReq_t) * RAID_MAX_REQ_NUM   , 4);

    MEM_CLR(gRaidReqInfo, sizeof(RaidReqInfo_t));
    MEM_CLR(gRaidReqBuf,  sizeof(RaidReq_t) * RAID_MAX_REQ_NUM);

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    gRaidRecoverDieIssueMax = (uint16_t*) DDR_AllocBuffer("RaidDieIssueMax", sizeof(uint16_t) * RAID_MAX_REQ_NUM, 8);
    MEM_CLR(gRaidRecoverDieIssueMax, sizeof(uint16_t) * RAID_MAX_REQ_NUM);
    #endif

    for (idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            gRaidReqBuf[idx].raidGroup = idx;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_BUFF;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_BUFF + RAID_REQ_NUM_RECOVER;
        #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_TLC;
        #endif

        if (idx < RAID_MAX_REQ_NUM)
        {
            if (idx == RAID_MAX_REQ_NUM - 1)
            {
                gRaidReqBuf[idx].next = NULL;
            }
            else
            {
                gRaidReqBuf[idx].next = &gRaidReqBuf[idx + 1];
            }
        }
    }

    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        gRaidReqInfo->head[RAID_REQ_POOL_FREE]       = &gRaidReqBuf[0];
        gRaidReqInfo->tail[RAID_REQ_POOL_FREE]       = &gRaidReqBuf[RAID_MAX_REQ_NUM - 1];
        gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]     = RAID_MAX_REQ_NUM;
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        gRaidReqInfo->head[RAID_REQ_POOL_SLC_FREE]   = &gRaidReqBuf[0];
        gRaidReqInfo->tail[RAID_REQ_POOL_SLC_FREE]   = &gRaidReqBuf[RAID_MAX_REQ_NUM - 1];
        gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE] = RAID_MAX_REQ_NUM;
    #endif
}

RaidReq_t* Raid_PopReqHead(RaidReqPool_t pool)
{
    RaidReq_t* pRaidReq;

    ASSERT(gRaidReqInfo->reqCnt[pool]);

    pRaidReq = gRaidReqInfo->head[pool];

    if (pRaidReq == gRaidReqInfo->tail[pool])
    {
        gRaidReqInfo->head[pool] = gRaidReqInfo->tail[pool] = NULL;
    }
    else
    {
        gRaidReqInfo->head[pool] = pRaidReq->next;
    }

    pRaidReq->next = NULL;

    gRaidReqInfo->reqCnt[pool]--;

    return pRaidReq;
}

void Raid_PushReq(RaidReqPool_t pool, RaidReq_t* pRaidReq)
{
    if (gRaidReqInfo->tail[pool] == NULL)
    {
        gRaidReqInfo->head[pool] = gRaidReqInfo->tail[pool] = pRaidReq;
    }
    else
    {
        gRaidReqInfo->tail[pool]->next = pRaidReq;
        gRaidReqInfo->tail[pool]       = pRaidReq;
    }

    gRaidReqInfo->reqCnt[pool]++;
}

DRAM_CODE uint32_t Raid_XOR(uint32_t* pMsg, uint32_t css, uint32_t addr, uint32_t die, uint32_t raidGroup, uint32_t cmdId, uint8_t cnt, bool isSpor, bool fmtChg)
{
    FioReq_t* pXorReq;

    pXorReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pXorReq->pMsgHost            = pMsg;
    pXorReq->reqHdr.op           = cReqMediaRaidXOR;
    pXorReq->reqHdr.cpuId        = _CPU_FUNC_;
    pXorReq->reqHdr.die          = die;
    pXorReq->sq.css              = css;
    pXorReq->sq.sAu              = 0;
    pXorReq->sq.flag             = FIO_F_NO_MKERR;
    pXorReq->sq.cmdIdx           = cmdId;
    pXorReq->sq.paaCnt           = cnt;
    pXorReq->sq.raidCmd          = RAID_CMD_XOR;
    pXorReq->sq.raidGroup        = raidGroup;
    pXorReq->sq.paaAddr          = addr;
    pXorReq->reqHdr.readFlowCtrl = cXferFwll;

    if(raidGroup < RAID_REQ_NUM_TLC && !isSpor)
    {
        pXorReq->sq.flag         = FIO_F_NO_MKERR;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (fmtChg == TRUE)
        {
            pXorReq->reqHdr.auFmt    = ((MsgRW_t*)pMsg)->xferEntry.dataFormat + cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        }
        else
        {
            pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        }
        #else
        pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        #endif
    }
    else
    {
        pXorReq->sq.flag         = FIO_F_SLC;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (fmtChg == TRUE)
        {
            pXorReq->reqHdr.auFmt    = ((MsgRW_t*)pMsg)->xferEntry.dataFormat + cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        }
        else
        {
            pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        }
        #else
        pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        #endif
    }
    return (uint32_t)pXorReq;
}

DRAM_CODE uint32_t Raid_XOR_XFER(uint32_t* pMsg, uint32_t css, uint32_t addr, uint32_t die, uint32_t raidGroup, uint32_t cmdId, uint8_t cnt, uint32_t bufaddr, bool isSpor, uint32_t stream)
{
    FioReq_t* pXorReq;

    pXorReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pXorReq->pMsgHost            = pMsg;
    pXorReq->reqHdr.op           = cReqMediaRaidXOR;
    pXorReq->reqHdr.cpuId        = _CPU_FUNC_;
    pXorReq->reqHdr.die          = die;
    pXorReq->sq.css              = css;
    pXorReq->sq.cmdIdx           = cmdId;
    pXorReq->sq.paaCnt           = cnt;
    pXorReq->sq.raidCmd          = RAID_CMD_XOR;
    pXorReq->sq.raidGroup        = raidGroup;
    pXorReq->sq.paaAddr          = addr;
    pXorReq->reqHdr.readFlowCtrl = cXferFwll;
    pXorReq->sq.bufAddr          = (bufaddr >> SSD_ADDR_SHIFT);

    if (raidGroup < RAID_REQ_NUM_TLC && !isSpor)
    {
        pXorReq->sq.flag         = FIO_F_NO_MKERR;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        #if (CHECK_VALID_STREAM)
        ASSERT(stream < NORMAL_STREAM_COUNT);
        #endif
        pXorReq->reqHdr.auFmt    = gStreamAuFmt[stream]; // cMediaAuFmtE2e4KBAUX
        #else
        pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        #endif
    }
    else
    {
        pXorReq->sq.flag         = FIO_F_SLC;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        if (stream != BYTE_MASK)
        {
            if (stream == GC_STREAM_ID_CLOSE)
            {
                #if (CHECK_VALID_STREAM)
                ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                #endif
                pXorReq->reqHdr.auFmt   = gStreamAuFmt[gGcCloseRuStream];
            }
            else
            {
                #if (CHECK_VALID_STREAM)
                if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                #endif
                pXorReq->reqHdr.auFmt    = (stream == GC_STREAM_ID) ? gStreamAuFmt[gGcOpenRuStream] : gStreamAuFmt[stream];
            }

        }
        else
        #endif
        {
            ASSERT(stream == BYTE_MASK);
            pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        }
        #else
        pXorReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
        #endif
        pXorReq->stream = stream;
    }
    return (uint32_t)pXorReq;
}
DRAM_CODE uint32_t Raid_XorOnly(FioReq_t* pXorReq, uint32_t addr, uint32_t css)
{
    FioReq_t* pXorOnlyReq;
    pXorOnlyReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pXorOnlyReq->pMsgHost            = pXorReq->pMsgHost;
    pXorOnlyReq->reqHdr.op           = cReqMediaWriteSlc;
    pXorOnlyReq->reqHdr.cpuId        = _CPU_FUNC_;
    //pXorOnlyReq->reqHdr.die          = MINIRU_TO_DIE(gFtlCurHdr[flushType].blk, 0);
    pXorOnlyReq->sq.css              = css;
    pXorOnlyReq->sq.flag             = FIO_F_NO_MKERR;
    pXorOnlyReq->sq.paaCnt           = FTL_PLANE_NUM * FTL_FRAG_NUM;
    pXorOnlyReq->reqHdr.readFlowCtrl = cXferFwll;
    pXorOnlyReq->reqHdr.auFmt        = cMediaAuFmtE2e512BAux;
    pXorOnlyReq->sq.raidCmd          = RAID_CMD_XORONLY;
    pXorOnlyReq->sq.raidGroup        = pXorReq->sq.raidGroup;

    pXorOnlyReq->sq.bufAddr          = (addr >> SSD_ADDR_SHIFT);



    pXorOnlyReq->sq.cmdIdx           = pXorReq->sq.cmdIdx;
    pXorOnlyReq->sq.paaCnt           = pXorReq->sq.paaCnt;

    return (uint32_t)pXorOnlyReq;
    //FIO_PushReq((FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die)), pReq);
}
DRAM_CODE uint32_t Raid_ParityOut(FioReq_t* pReq, uint32_t addr, uint32_t css, uint32_t die, uint8_t auIdx, bool isSpor, bool fmtChg)
{
    FioReq_t* pParityReq;

    pParityReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pParityReq->pMsgHost            = pReq->pMsgHost;
    pParityReq->reqHdr.op           = cReqMediaRaidDataOut;
    pParityReq->reqHdr.cpuId        = _CPU_FUNC_;
    pParityReq->reqHdr.die          = die;
    pParityReq->sq.css              = css;
    pParityReq->sq.flag             = FIO_F_NO_MKERR;
    pParityReq->sq.cmdIdx           = pReq->sq.cmdIdx;
    pParityReq->sq.paaCnt           = pReq->sq.paaCnt;
    pParityReq->sq.paaAddr          = 0;
    pParityReq->sq.raidCmd          = RAID_CMD_PARITYOUT;
    pParityReq->sq.raidGroup        = pReq->sq.raidGroup;


    #if (METADATA_FUNC_SUPPORT == TRUE)
    if (fmtChg == TRUE)
    {
        pParityReq->reqHdr.auFmt     = ((MsgRW_t*)pParityReq->pMsgHost)->xferEntry.dataFormat + cMediaAuFmtE2e512BAux; // for BCRC test, need to be checked
    }
    else
    {
        pParityReq->reqHdr.auFmt     = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
    }
    #else
    pParityReq->reqHdr.auFmt         = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
    #endif

    if (isSpor)
    {
        pParityReq->sq.flag          = FIO_F_SLC;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (fmtChg == TRUE)
        {
            pParityReq->reqHdr.auFmt = ((MsgRW_t*)pParityReq->pMsgHost)->xferEntry.dataFormat + cMediaAuFmtE2e512BAux; // for BCRC test, need to be checked
        }
        else
        {
            pParityReq->reqHdr.auFmt = cMediaAuFmtE2e512BAux;
        }
        #else
        pParityReq->reqHdr.auFmt     = cMediaAuFmtE2e512BAux;
        #endif
    }
    if (addr != DWORD_MASK)
    {
        pParityReq->sq.bufAddr          = (addr >> SSD_ADDR_SHIFT);
        pParityReq->reqHdr.readFlowCtrl = cXferFwll;
    }
    else
    {
        pParityReq->sq.sAu = auIdx;
        pParityReq->reqHdr.readFlowCtrl = cXferHwll;
    }
    return (uint32_t)pParityReq;
}

#if ((_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN))
DRAM_CODE void Raid_ProcRecovery(FioReq_t* pReq)
{
    pReq->sq.readRaidGroup = BYTE_MASK;
    FIO_PushReq(FIO_REQ_POOL_SLC_RAID_RECOVERY, pReq);
}

// DRAM_CODE void Raid_ProcIssueSlcRecovery(FioReq_t* pReq, bool isPlp)
DRAM_CODE void Raid_ProcIssueSlcRecovery(FioReq_t* pReq, uint8_t status, uint8_t stream)
{
    RaidReq_t*      pRaidReq;
    FioReq_t*       pXorReq;
    Paa_t           paa, chkPaa;
    uint32_t        raidGroup;
    uint32_t        die, chkDie;
    uint32_t        raidIdx;
    uint32_t        maxDie;
    uint32_t        cmdId       = pReq->reqHdr.rid;
    uint32_t        dieErr      = pReq->reqHdr.die;
    uint32_t        sru         = pReq->sRu;
    uint16_t        startPlane, planeCount, miniRu;
    uint8_t         cnt         = pReq->sq.paaCnt;
    uint8_t         raidRsvdCnt = 0;
    #if  (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    uint16_t        css         = BE_REQ_RAIDXOR;
    uint8_t         pool        = RAID_REQ_POOL_SLC_FREE;
    #elif(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    uint16_t        css         = BUFF2BE_RAIDXOR;
    uint8_t         pool        = RAID_REQ_POOL_FREE;
    #endif

    if (pReq->sq.readRaidGroup == BYTE_MASK)
    {
        if (gRaidReqInfo->reqCnt[pool] <= raidRsvdCnt) return;

        pRaidReq                = Raid_PopReqHead(pool);
        pRaidReq->reqDoneCnt    = 0;
        pRaidReq->raidErr       = FALSE;
        pRaidReq->procDie       = MINISRU_GET_FIRST_DIE(dieErr);
        pReq->sq.readRaidGroup  = pRaidReq->raidGroup;
        raidGroup               = pReq->sq.readRaidGroup;
        #if  (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        raidIdx = raidGroup - RAID_REQ_NUM_TLC;
        #elif(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        raidIdx = raidGroup;
        #endif
        gRaidRecoverDieIssueMax[raidIdx] = pRaidReq->procDie + MINISRU_PER_DIE;
        if (status == RAID_PLP)
        {
            if ((gPlpStateInfo.plpLastRaidWl != WORD_MASK) && (gPlpStateInfo.plpLastRaidDie != BYTE_MASK))
            {
                if (gPlpStateInfo.plpLastRaidWl == ((Paa_t)pReq->sq.paaAddr).b.page)
                {
                    gRaidRecoverDieIssueMax[raidIdx] = gPlpStateInfo.plpLastRaidDie + 1;

                    D_PRINTF("[RAID] Hit last WL|%d.%d.%d\n", gPlpStateInfo.plpLastRaidWl, pRaidReq->procDie, gRaidRecoverDieIssueMax[raidIdx]);
                }
            }
        }
        else if (status == RAID_SSLOG)
        {
            uint32_t reqPuCnt = FtlSpor_FindLastSsFlushPuCnt(pReq , TRUE);
            gRaidRecoverDieIssueMax[raidIdx] = pRaidReq->procDie + reqPuCnt;//Add plpSlcParity
            Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID] Reocvery need pu Cnt %d maxPu | 0x%4X\n" , reqPuCnt , gRaidRecoverDieIssueMax[raidIdx]));
            #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(64) , reqPuCnt , gRaidRecoverDieIssueMax[raidIdx]);
            #endif
            // if(gRaidRecoverDieIssueMax[raidIdx] - pRaidReq->procDie == 1)
            // {
            //     D_PRINTF("[RAID][XOR_ONLY] rGp|%d pool|%d sm|%d\n" , pReq->sq.raidGroup ,pReq->miniState,smFtlRaidGroup[pReq->miniState - MINIRU_STATE_POR]  );

            //     uint32_t  raidBuf     = ((uint32_t)smRaidSlcBuff +  ((smFtlRaidGroup[pReq->miniState - MINIRU_STATE_POR] - RAID_REQ_NUM_TLC)* NAND_PLANES * gNfInfo.sizeFullPage));// ((pReq->sq.raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
            //     FioReq_t* pParityReq  =  (FioReq_t*)Raid_XorOnly(pReq, (uint32_t)raidBuf, BE_REQ_XORONLY);
            //     pParityReq->pMsgHost           = pReq;
            //     pParityReq->miniState          = pReq->miniState;
            //     pParityReq->sq.paaAddr         = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid)];

            //     #if(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            //     pParityReq->sq.auxAddr         = (uint32_t)gP2LAuxBufAddr;
            //     #elif(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            //     pParityReq->sq.auxAddr         = (uint32_t)gFtlAuxBufAddr;
            //     #endif
            //     gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid)].all = 0;
            //     FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(28) ,  pReq->sq.raidGroup , pParityReq->reqHdr.rid);
            //     D_PRINTF("Send dataout without any xor \n");
            //     FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
            //     return;
            // }
        }
        #if  (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        else if (status == RAID_POR)
        {
            gRaidRecoverDieIssueMax[raidIdx] = (pRaidReq->procDie + MINISRU_PER_DIE);
            if ((++gPorRaidRetryCnt) > FTL_POR_RAID_RETRY_CNT)
            {
                smPorReadFail = TRUE;
            }
            Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID] Recovery ID|%3d G|%2d Addr|%8X Err|%3X Proc|%3X Max|%3X SRU|0x%4X\n",
                cmdId, raidGroup, U64_TO_U32_L(pReq->sq.bufAddr << 2), dieErr, pRaidReq->procDie, gRaidRecoverDieIssueMax[raidIdx], sru));
        }
        #endif
        else
        {
            ASSERT(0);
        }
    }

    raidGroup  = pReq->sq.readRaidGroup;
    #if  (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    raidIdx    = raidGroup - RAID_REQ_NUM_TLC;
    #elif(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    raidIdx    = raidGroup;
    #endif
    paa.all    = pReq->sq.paaAddr;
    pRaidReq   = (RaidReq_t*)&gRaidReqBuf[raidIdx];
    die        = pRaidReq->procDie;
    maxDie     = gRaidRecoverDieIssueMax[raidIdx];
    miniRu     = ((sru - FTL_RU_START) * SRU_PER_MINI_CNT + (die / MINISRU_PER_DIE));
    startPlane = paa.b.plane;
    planeCount = startPlane + 1; // Single plane

    if(status == RAID_SSLOG && 
       FtlSpor_FindLastSsFlushPuCnt(pReq , FALSE) != MINISRU_PER_DIE &&
       die == dieErr && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 1)//when trigger in error PU , 
    {
        uint32_t xorXferBuf , miniPu , parityPu , miniRu ,paritySru;
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        xorXferBuf = GET_RAID_XOR_XFER_BUFF(raidGroup);
        #elif(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        ASSERT(smRaidXorXferBuff != DWORD_MASK);
        xorXferBuf = (uint32_t)((uint32_t)smRaidXorXferBuff + (raidGroup * gNfInfo.sizeFullPage));
        #endif
        pXorReq                   = (FioReq_t*)Raid_XOR_XFER((uint32_t*)pReq, css, paa.all, die, raidGroup, cmdId, cnt, xorXferBuf, TRUE, stream);
        uint8_t isSpor;
        if(SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG) isSpor = TRUE;
        else                                                isSpor = FALSE;

        paa                       = FtlSpor_GetOpenWlParityPaa(pReq->miniState, isSpor);
        miniPu                    = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
        parityPu                  = MINIRU_TO_DIE(paa.b.block, miniPu);
        miniRu                    = paa.b.block;
        paritySru                 = MINIRU_TO_SRU(paa.b.block);
        paa.b.lun                 = DIE_TO_LN(parityPu);
        paa.b.ce                  = DIE_TO_CE(parityPu);
        paa.b.ch                  = DIE_TO_CH(parityPu);

        for (uint8_t pl = startPlane; pl < planeCount; pl++)
        {
            paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(parityPu, paritySru, pl)];
            paa.b.plane = pl;
        }
        pXorReq->sq.paaAddr = paa.all;
        Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID][XOR] Push SPOR PLP RAID BUFFER Recovery XOR Raid Die|%3X.PARITY PU.MINI |%4X.%4X BLK.MINI| 0x%4X.0x%4X PG | 0x%4X PL|%d\n"
        , die,parityPu,miniPu,paritySru ,miniRu ,paa.b.page ,paa.b.plane));
        #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_XOR_LOG(65) , die , parityPu ,miniPu , paritySru  ,miniRu );
        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(65) , paa.b.page ,paa.b.plane );
        #endif
        FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pXorReq);
        die++;
    }
    else if (die < maxDie && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 1) // QD 1
    {
        Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID][XOR] issue pu | 0x%4X errorPu | 0x%4X maxPu | 0x%4X PL | %d\n" 
        ,die , dieErr , maxDie , startPlane));
        chkDie           = die & (MINISRU_PER_DIE - 1);
        chkPaa.all       = paa.all;
        chkPaa.b.lun     = DIE_TO_LN(chkDie);
        chkPaa.b.ce      = DIE_TO_CE(chkDie);
        chkPaa.b.ch      = DIE_TO_CH(chkDie);
        chkPaa.b.block   = miniRu;

        if ((die != dieErr) && (!FTL_ChkBadBlock(chkPaa)))
        {
            paa.b.lun  = DIE_TO_LN(die);
            paa.b.ce   = DIE_TO_CE(die);
            paa.b.ch   = DIE_TO_CH(die);

            uint32_t xorXferBuf;
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            xorXferBuf = GET_RAID_XOR_XFER_BUFF(raidGroup);
            #elif(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            ASSERT(smRaidXorXferBuff != DWORD_MASK);
            xorXferBuf = (uint32_t)((uint32_t)smRaidXorXferBuff + (raidGroup * gNfInfo.sizeFullPage));
            #endif
            pXorReq    = (FioReq_t*)Raid_XOR_XFER((uint32_t*)pReq, css, paa.all, die, raidGroup, cmdId, cnt, xorXferBuf, TRUE, stream);

            for (uint8_t pl = startPlane; pl < planeCount; pl++)
            {
                paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(die, sru, pl)];
                paa.b.plane = pl;
            }
            pXorReq->sq.paaAddr = paa.all;
            Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID][XOR]Push ROR/SPOR RAID Recovery XOR Die|%3X PL|%d ST|%d\n", die, paa.b.plane , status));
            #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_XOR_LOG(65) ,  die, paa.b.plane ,status);
            #endif
            if (status == RAID_POR)
            {
                #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                FIO_PushReq(FIO_REQ_POOL_POR_RAID_RECOVERY, pXorReq);
                #endif
            }
            else
            {
                FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pXorReq);
            }
        }
        die++;
    }
    pRaidReq->procDie = die;
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
void Raid_GetRaidGroup(uint16_t pool, uint16_t block, uint16_t page, uint16_t cnt)
{
    RaidReq_t* pRaidReq;

    if(cnt)
    {
        uint16_t puId = 0, reqDoneCnt = cnt;
        uint8_t chkBadPu;
        for(uint32_t puId = 0; puId < reqDoneCnt; puId++)
        {
            chkBadPu = GET_BIT(gSlcBadBlk[block].bmp, puId);
            if(chkBadPu) cnt--;
        }
        Debug_Log(cLogFtl ,cLogInfo, ("[RAID] SRU|%4X WL|%3X Cnt|%4X Pool|%X\n", block, page, cnt, pool));
    }
    pRaidReq = Raid_PopReqHead(RAID_REQ_POOL_SLC_FREE);
    pRaidReq->wlIdx         = page;
    pRaidReq->sRuIdx        = block;
    pRaidReq->reqDoneCnt    = cnt;
    Raid_PushReq(pool, pRaidReq);
}
#endif
#endif


uint8_t Raid_FindRaidGroup(uint32_t stream, uint32_t sRuIdx, uint32_t wlIdx)
{
    RaidReq_t* pRaidReq = gRaidReqInfo->head[stream];
    uint8_t raidGroup;

    while (pRaidReq != NULL)
    {
        if ((pRaidReq->sRuIdx == sRuIdx) && (pRaidReq->wlIdx == wlIdx))
        {
            raidGroup = pRaidReq->raidGroup;
            //D_PRINTF("[RAID] RaidReq sRu.wl.Group|%d.%d.%d\n", sRuIdx, wlIdx, pRaidReq->raidGroup);
            break;
        }
        pRaidReq = pRaidReq->next;

        if (pRaidReq == NULL)
        {
            Debug_Log(cLogFtl ,cLogInfo, ("[RAID] no RaidReq with sRu.wl|%3d.%3d stream|%2d\n", sRuIdx, wlIdx, stream));
            ASSERT(0);
        }
    }
    return raidGroup;
}

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
DRAM_CODE void Raid_DumpInfo(void)
{
    RaidReq_t* pRaidReq;
    uint16_t   pool, count, idx;

    D_PRINTF("\n[RAID] == REQ INFO\n");

    for (pool = 0; pool < RAID_REQ_POOL_COUNT; pool++)
    {
        count     = 0;
        pRaidReq  = gRaidReqInfo->head[pool];

        D_PRINTF("Pool[%2d] Cnt[%d]\n", pool, gRaidReqInfo->reqCnt[pool]);
        while (pRaidReq != NULL)
        {
            D_PRINTF("WL.SRU.GRP.CNT|%4d.%4x.%2d.%3d\n", pRaidReq->wlIdx, pRaidReq->sRuIdx, pRaidReq->raidGroup, pRaidReq->reqDoneCnt);
            pRaidReq = pRaidReq->next;
            count++;
        }
    }
    D_PRINTF("\n");

    for (idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
    {
        D_PRINTF("Idx[%2d] WL.SRU.GRP.CNT|%4d.%4x.%2d.%3d\n", idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx, gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt);
    }

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    D_PRINTF("xor recovery count:%3d\n", gXorCnt);
    #endif
}
#endif
#endif
DRAM_CODE void Raid_ReqInitNoAlloc(void)
{
    uint32_t idx;

    MEM_CLR(gRaidReqInfo, sizeof(RaidReqInfo_t));
    MEM_CLR(gRaidReqBuf,  sizeof(RaidReq_t) * RAID_MAX_REQ_NUM);

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MEM_CLR(gRaidRecoverDieIssueMax, sizeof(uint16_t) * RAID_MAX_REQ_NUM);
    #endif

    for (idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            gRaidReqBuf[idx].raidGroup = idx;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_BUFF;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_BUFF + RAID_REQ_NUM_RECOVER;
        #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            gRaidReqBuf[idx].raidGroup = idx + RAID_REQ_NUM_TLC;
        #endif

        if (idx < RAID_MAX_REQ_NUM)
        {
            if (idx == RAID_MAX_REQ_NUM - 1)
            {
                gRaidReqBuf[idx].next = NULL;
            }
            else
            {
                gRaidReqBuf[idx].next = &gRaidReqBuf[idx + 1];
            }
        }
    }

    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        gRaidReqInfo->head[RAID_REQ_POOL_FREE]       = &gRaidReqBuf[0];
        gRaidReqInfo->tail[RAID_REQ_POOL_FREE]       = &gRaidReqBuf[RAID_MAX_REQ_NUM - 1];
        gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]     = RAID_MAX_REQ_NUM;
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        gRaidReqInfo->head[RAID_REQ_POOL_SLC_FREE]   = &gRaidReqBuf[0];
        gRaidReqInfo->tail[RAID_REQ_POOL_SLC_FREE]   = &gRaidReqBuf[RAID_MAX_REQ_NUM - 1];
        gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE] = RAID_MAX_REQ_NUM;
    #endif
}
