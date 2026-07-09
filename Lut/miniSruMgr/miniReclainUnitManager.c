// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
/*
    This computer program contains confidential and proprietary information,
    and may NOT be reproduced or transmitted, in whole or in part, in any form,
    or by any means electronic, mechanical, photo-optical, or otherwise, and
    may NOT be translated into another language without the express written
    permission from LITEON Corporation.
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================
//
//! @file
//! @brief reclaimUnit Manager code
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "reclainUnitManager.h"
#include "miniReclainUnitManager.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "IdlePowerDown.h"
#include "Ftl.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
DRAM_CODE CSTR poolMiniStr[MINIRU_STATE_MAX] = {"FREE", "RAID", "PLP ", "ERAS", "POR ", "SLG0", "SLG1", "SLP0", "SLP1", "LLG"};
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void     MiniRU_GlobalVarAlloc(void);
static void     MiniRU_InfoInit(void);
static void     MiniRU_ListInit(void);
static void     MiniRU_AdminRecoveryHandle(void);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//__align(4)
miniSRUMgr_t*  gMiniSruMgr;
miniSRUNode_t* gMiniSRuNodeBuff;
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------
extern NfInfo_t gNfInfo;

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    RU Initial
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MiniRU_OneTimeInit(InitBootMode_t initMode)
{
    MiniRU_GlobalVarAlloc();
    MiniRU_GlobalVarInit(initMode);
}

//-----------------------------------------------------------------------------
/**
    RU Global Variable Allocate

    @return N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE static void MiniRU_GlobalVarAlloc(void)
{
    gMiniSruMgr      =                  MEM_AllocDtcm(                      sizeof(miniSRUMgr_t)                                           , 4);
    gMiniSRuNodeBuff = (miniSRUNode_t *)DDR_AllocBuffer("gMiniSRuNodeBuff", sizeof(miniSRUNode_t) * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT    , 8);
}

//-----------------------------------------------------------------------------
/**
    SEF Global Variable Initialization

    @return N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE void MiniRU_GlobalVarInit(InitBootMode_t initMode)
{
    uint32_t puAddrOfst;
    uint16_t puId, ruId, pl;

    gMiniSruMgr->pMiniSruNode = gMiniSRuNodeBuff;
    gMiniSruMgr->issueCnt = gMiniSruMgr->doneCnt = gMiniSruMgr->miniDie = gMiniSruMgr->maxJob =  0;

    D_PRINTF("[MINI] PorQbtTag|%8X SporPbtTag|%8X\n", SYSINFO->d.FtlData.d.PorQbtTag, SYSINFO->d.FtlData.d.SporPbtTag);
    if ((initMode != cInitBootFwUpdated) && (initMode != cInitBootRecovery))
    {
        MEM_CLR(gMiniSRuNodeBuff , ALIGN_CEIL(sizeof(miniSRUNode_t) * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT, 8));
    }

    if((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) || (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG) || (initMode == cInitBootFwUpdated) || (initMode == cInitBootRecovery))
    {
        MEM_COPY(&gMiniSruMgr->ruListInfo[0]       , &SYSINFO->d.FtlData.d.Linfo[0]      , sizeof(miniSRUListInfo_t) * MINIRU_STATE_MAX);
        MEM_COPY(&gMiniSruMgr->pMiniSruNode[0]     , &SYSINFO->d.FtlData.d.MiniNode[0]   , sizeof(miniSRUNode_t)     * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT);
        //MEM_COPY(&gMiniSruMgr->eraseInfo           , &SYSINFO->d.FtlData.d.MiniEraseInfo , sizeof(uint32_t));
        if (smAdminModeRecoveryRebuild)
        {
            // Release all MiniSru except plp minisru
            MiniRU_AdminRecoveryHandle();
        }
    }
    else if(SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART || SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART)
    {
        MEM_COPY(&gMiniSruMgr->pMiniSruNode[0]     , &SYSINFO->d.FtlData.d.MiniNode[0]   , sizeof(miniSRUNode_t)     * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT);
        MiniRU_InfoInit();
        MiniRU_ListInit();
    }
    else
    {
        MiniRU_InfoInit();
        MiniRU_ListInit();
    }

    if (SYSINFO->d.FtlData.d.PorQbtTag != SI_TAG_QBT)
    {
        SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
    }
}

//-----------------------------------------------------------------------------
/**
    Block List Information Init

    @param[in]  initial
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MiniRU_InfoInit(void)
{
    uint16_t ruId, state;
    for (state = MINIRU_STATE_FREE; state < MINIRU_STATE_MAX; state++)
    {
        MINI_SRU_POOL_HEAD(state) = MINI_MASK;
        MINI_SRU_POOL_TAIL(state) = MINI_MASK;
        MINI_SRU_POOL_CNT(state)  = 0;
    }
    for(ruId = 0; ruId < (FTL_RU_TOTAL * SRU_PER_MINI_CNT); ruId++) // 17*4 = 68;
    {
        MINI_SRU_NODE_NEXT(ruId) = MINI_MASK;
    }
}
DRAM_CODE void MiniRU_ListInit(void)
{
    uint16_t ruId, puId, sruIdx, destSRU;

    #if (1) //(SMALL_SIZE_TEST == DISABLE)
    destSRU = FTL_RU_END;
    #else
    destSRU = SYSINFO_NAND_SBLK_COUNT;  // Need Check SSLOG Use mini -> 8 or 16 mini.
    if (MAX_DIE_NUM == 256)
    {
        destSRU += 2;
    }
    else if (MAX_DIE_NUM == 128)
    {
        destSRU += 3;
    }
    else
    {
        destSRU += 5;
    }
    #endif
    for(ruId = FTL_RU_START; ruId < destSRU; ruId++)
    {
        for(puId = 0; puId < SRU_PER_MINI_CNT; puId++)
        {
            sruIdx = (ruId - FTL_RU_START) * SRU_PER_MINI_CNT + puId;
            MiniRU_PushTail(MINIRU_STATE_FREE, sruIdx);
        }
    }
    D_PRINTF("[MINI] P|%s H|0x%3x T|0x%3x C|%3d\n"
    , poolMiniStr[MINIRU_STATE_FREE]
    , MINI_SRU_POOL_HEAD(MINIRU_STATE_FREE)
    , MINI_SRU_POOL_TAIL(MINIRU_STATE_FREE)
    , MINI_SRU_POOL_CNT(MINIRU_STATE_FREE));
}

DRAM_CODE void MiniRU_AdminRecoveryHandle(void)
{
    uint16_t state;
    for (state = MINIRU_STATE_POR_RAID; state < MINIRU_STATE_MAX; state++)
    {
        if (state == MINIRU_STATE_PLP) continue;
        while (MINI_SRU_POOL_CNT(state))
        {
            uint16_t miniSru = MiniRU_PopHead(state);
            MiniRU_PushTail(MINIRU_STATE_FREE, miniSru);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Pop head ru from selected pool

    @param[in]  pool
    @return  ru
**/
//-----------------------------------------------------------------------------
uint16_t MiniRU_PopHead(uint16_t pool)
{
    uint16_t ru = MINI_MASK;

    if (MINI_SRU_POOL_CNT(pool))
    {
        ru = MINI_SRU_POOL_HEAD(pool);

        if(ru > SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT )
        {
            D_PRINTF("ru | %4d\n" , ru);

            FTL_TRACELOG5(MINI_ERROR_TRACE_ID(0) , ru, pool,  MINI_SRU_POOL_CNT(pool), MINI_SRU_POOL_TAIL(pool));

            for(uint32_t ruId = 0; ruId < (MINI_TOTAL_CNT - FTL_RU_START * SRU_PER_MINI_CNT); ruId++)
            {
                FTL_TRACELOG5(MINI_ERROR_TRACE_ID(1) , ruId, MINI_SRU_NODE_NEXT(ruId), MINI_SRU_NODE_ST(ruId), MINI_SRU_NODE_EC(ruId));
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4x-->0x%4x ST|%1d E|0x%4x \n"
                    , ruId
                    , MINI_SRU_NODE_NEXT(ruId)
                    , MINI_SRU_NODE_ST(ruId)
                    , MINI_SRU_NODE_EC(ruId)
                    ));
            }
            ASSERT(0);
        }
        if (ru == MINI_SRU_POOL_TAIL(pool))
        {
            MINI_SRU_POOL_HEAD(pool) = MINI_SRU_POOL_TAIL(pool) = MINI_MASK;
        }
        else
        {
            MINI_SRU_POOL_HEAD(pool) = MINI_SRU_NODE_NEXT(ru);
        }
        MINI_SRU_NODE_NEXT(ru) = MINI_MASK;
        MINI_SRU_POOL_CNT(pool)--;
    }

    if(ru == MINI_MASK)
    {
        D_PRINTF("pool|%d run out of blk\n", pool);
        ASSERT(0);
    }
    return ru;
}

//-----------------------------------------------------------------------------
/**
    Push Tail ru from selected pool

    @param[in]  pool
    @return  ru
**/
//-----------------------------------------------------------------------------
void MiniRU_PushTail(uint16_t pool, uint16_t ru)
{
    if (MINI_SRU_POOL_CNT(pool) == 0)
    {
        MINI_SRU_POOL_HEAD(pool) = MINI_SRU_POOL_TAIL(pool) = ru;
    }
    else
    {
        uint16_t tailRu;
        tailRu = MINI_SRU_POOL_TAIL(pool);

        MINI_SRU_NODE_NEXT(tailRu) = ru;
        MINI_SRU_POOL_TAIL(pool)   = ru;

    }
    MINI_SRU_POOL_CNT(pool)++;
    MINI_SRU_NODE_ST(ru) = pool;
}
void MiniRU_ReleaseMiniRu(uint16_t pool)
{
    uint32_t oldMiniSru = MiniRU_PopHead(pool);
    MiniRU_PushTail(MINIRU_STATE_FREE, oldMiniSru);
}
void MiniRU_EraseFio(uint16_t miniSru, uint16_t puId)
{
    FioReq_t* pReq;
    Paa_t paa , gFastPaaBuff[gNfInfo.numPlane];
    uint16_t beCoreOfst, sru;

    pReq               = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->reqHdr.op    = cReqMediaEraseSlc;
    pReq->reqHdr.cpuId = _CPU_FUNC_;
    pReq->reqHdr.die   = puId;
    pReq->sq.cmdIdx    = miniSru;
    pReq->sq.paaCnt    = gNfInfo.numPlane;
    pReq->sq.css       = BE_REQ_SLCERASE;
    pReq->sq.flag      = FIO_F_NO_MKERR;
    pReq->reqHdr.auFmt = 0;
    pReq->sq.paaAddr   = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);
    beCoreOfst         = BE_CORE_ID(puId);

    paa.all     = 0;
    paa.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
    paa.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
    pReq->sRu   = MINIRU_TO_SRU(miniSru);
    sru         = pReq->sRu;

    for (uint8_t pl = 0; pl < gNfInfo.numPlane; pl++)
    {
        paa.b.plane = pl;
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sru, pl)];
        gFastPaaBuff[pl].all = paa.all;
        //Debug_Log(cLogFtl ,cLogInfo,("[mSRU] Erase SLC SRU|%2d mRu|%2d Pu|%3d CH.CE.Lun|%2d.%1d.%1d Plane|%1d -> Blk|%4X\n",
        //    sru, miniSru, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, pl, paa.b.block));
    }
    //D_PRINTF("[mSRU] -----------------------------------------------------\n");
    MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &gFastPaaBuff[0], sizeof(Paa_t) * gNfInfo.numPlane);
    FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + beCoreOfst, pReq);
}
void MiniRU_ProcPreErase(void)
{
    uint16_t eraseDone = MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE);
    uint16_t freeCnt = MINI_SRU_POOL_CNT(MINIRU_STATE_FREE);

    uint16_t miniSru = MINI_SRU_POOL_HEAD(MINIRU_STATE_FREE);

    if ((eraseDone <= MINISRU_PRE_ERASE_CNT) && (freeCnt > 0) &&
      (gMiniSruMgr->issueCnt < (gSlcBadBlk[miniSru].remainCnt + 1)) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]) &&
      (gMiniSruMgr->maxJob < MINISRU_MAX_ERASE_JOB))
    {
        uint16_t puId = MINIRU_TO_DIE(miniSru, gMiniSruMgr->miniDie);

        Paa_t paa = {};
        paa.b.block = miniSru;
        paa.b.ch    = DIE_TO_CH(gMiniSruMgr->miniDie);
        paa.b.ce    = DIE_TO_CE(gMiniSruMgr->miniDie);
        paa.b.lun   = DIE_TO_LN(gMiniSruMgr->miniDie);

        if (FTL_ChkBadBlock(paa) == FALSE)
        {
            MiniRU_EraseFio(miniSru, puId);
            gMiniSruMgr->issueCnt++;
            gMiniSruMgr->maxJob++;
        }
        else
        {
            D_PRINTF("[LUT] ChkBadBlk: eraseDone|%2d freeCnt|%2d miniSru|%4x issueCnt|%2d remainCnt|%2d reqCnt|%2d miniDie|%2d pu|%2d\n",
                eraseDone, freeCnt, miniSru, gMiniSruMgr->issueCnt,
                gSlcBadBlk[miniSru].remainCnt, gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE],
                gMiniSruMgr->miniDie, MINIRU_TO_DIE(miniSru, gMiniSruMgr->miniDie));
        }
        gMiniSruMgr->miniDie++;
    }
    else
    {
        if(gMiniSruMgr->issueCnt != 0 && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM)
        {
            D_PRINTF("[LUT] Warning!! Request miniSru Erase %d %d but no issue any fioJob %d\n",gMiniSruMgr->issueCnt , gMiniSruMgr->doneCnt,gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]);
        }
    }
}
DRAM_CODE void MiniRU_PreFormatVarInit(InitBootMode_t initMode)
{
    uint32_t puAddrOfst;
    uint16_t puId, ruId, pl;

    gMiniSruMgr->pMiniSruNode = gMiniSRuNodeBuff;
    gMiniSruMgr->issueCnt = gMiniSruMgr->doneCnt = gMiniSruMgr->miniDie = 0;

    if ((initMode != cInitBootFwUpdated) && (initMode != cInitBootRecovery))
    {
        MEM_CLR(gMiniSRuNodeBuff , ALIGN_CEIL(sizeof(miniSRUNode_t) * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT, 8));
    }
    D_PRINTF("[LUT ] MiniRU_InfoInit\n");
    MiniRU_InfoInit();
    D_PRINTF("[LUT ] MiniRU_ListInit\n");
    MiniRU_ListInit();

}
DRAM_CODE void MiniRU_DumpList(void)
{
    D_PRINTF("\n miniSru ListChk:\n");
    if (gIdleFlag) gIdleFlag = FALSE;
    uint32_t chkMiniSru[(MINI_TOTAL_CNT - FTL_RU_START * SRU_PER_MINI_CNT)];
    for(uint32_t idx = 0; idx < (MINI_TOTAL_CNT - FTL_RU_START * SRU_PER_MINI_CNT); idx++)
    {
        chkMiniSru[idx] = 0;
    }

    for(uint32_t pool = MINIRU_STATE_FREE; pool < MINIRU_STATE_MAX; pool++)
    {
        Debug_Log(cLogMediaFtlLut, cLogDebug, ("----------------------------------------------\n"));

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Pool|%1d H|0x%4X T|0x%4X C|%4d\n"
            , pool
            , MINI_SRU_POOL_HEAD(pool)
            , MINI_SRU_POOL_TAIL(pool)
            , MINI_SRU_POOL_CNT(pool)));

        uint32_t miniSru = MINI_SRU_POOL_HEAD(pool);
        while(miniSru != MINI_MASK)
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4X-->0x%4X ST|%1d cnt|%4d \n"
                , miniSru
                , MINI_SRU_NODE_NEXT(miniSru)
                , MINI_SRU_NODE_ST(miniSru)
                , MINI_SRU_NODE_EC(miniSru) ));

            chkMiniSru[miniSru] = 1;
            miniSru = MINI_SRU_NODE_NEXT(miniSru);
        }
        Debug_Log(cLogMediaFtlLut, cLogDebug, ("----------------------------------------------\n"));
    }

    Debug_Log(cLogMediaFtlLut, cLogInfo, ("\n"));
    for(uint32_t ruId = 0; ruId < (MINI_TOTAL_CNT - FTL_RU_START * SRU_PER_MINI_CNT); ruId++)
    {
        if ( chkMiniSru[ruId] == 0)
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4x-->0x%4x ST|%1d cnt|0x%4x \n"
                , ruId
                , MINI_SRU_NODE_NEXT(ruId)
                , MINI_SRU_NODE_ST(ruId)
                , MINI_SRU_NODE_EC(ruId)
                ));
        }
    }
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[MINI] issueCnt|%8x doneCnt|%2d miniDie|%2d maxJob|%2d \n\n",
        gMiniSruMgr->issueCnt,
        gMiniSruMgr->doneCnt,
        gMiniSruMgr->miniDie,
        gMiniSruMgr->maxJob ));

    Debug_Log(cLogMediaFtlLut, cLogDebug, ("----------------------------------------------\n"));
}

/**
    RU Dump Manager
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MiniRU_DumpManager(uint32_t* param)
{
    uint16_t  error;
    uint16_t  count, ru;
    uint16_t  op,lv,puId,ruId,pool;
    op   = param[0];
    lv   = param[1];
    puId = param[2];
    ruId = param[3];
    pool = param[4];
    switch(op)
    {
        case cRuDumpRuList: // DMINI 0
        {
            for(pool = MINIRU_STATE_FREE; pool < MINIRU_STATE_MAX; pool++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("P|%4s H|0x%4x T|0x%4x C|%4d\n"
                , poolMiniStr[pool]
                , MINI_SRU_POOL_HEAD(pool)
                , MINI_SRU_POOL_TAIL(pool)
                , MINI_SRU_POOL_CNT(pool)));
            }
        }
        break;

        case cRuDumpPuNode: // DMINI 1
        {
            for(ruId = 0; ruId < (MINI_TOTAL_CNT - FTL_RU_START * SRU_PER_MINI_CNT); ruId++)
            {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4x-->0x%4x ST|%1d E|0x%4x \n"
                    , ruId
                    , MINI_SRU_NODE_NEXT(ruId)
                    , MINI_SRU_NODE_ST(ruId)
                    , MINI_SRU_NODE_EC(ruId)
                    ));
            }
        }
        break;
        case cRuDumpByList: // DMINI 2
        {
            MiniRU_DumpList();
        }
        break;
        case cSlcEraseCnt: // DMINI 3
        {
            uint32_t ruId, sru, die, maxEC, minEC, totalEC, totalUsed, avgEC, decimal;
            maxEC = avgEC = decimal = totalEC = totalUsed = 0;
            minEC = MINI_MASK;

            for(ruId = 0; ruId < (SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT); ruId++) // 0~40*4
            {
                // Debug_Log(cLogMediaFtlLut, cLogInfo, ("ruId|%3d EC|%3d\n", ruId, MINI_SRU_NODE_EC(ruId) ));

                // sru = MINIRU_TO_SRU(ruId);     // ((RU / SRU_PER_MINI_CNT) + FTL_RU_START)
                // die = MINIRU_TO_DIE(ruId, 0);  // (((RU % SRU_PER_MINI_CNT) * MINISRU_PER_DIE) + DIE)

                if(MINI_SRU_NODE_EC(ruId) > maxEC)
                {
                    maxEC = MINI_SRU_NODE_EC(ruId);
                }
                if(MINI_SRU_NODE_EC(ruId) < minEC)
                {
                    minEC = MINI_SRU_NODE_EC(ruId);
                }
                if(MINI_SRU_NODE_EC(ruId))
                {
                    totalEC += MINI_SRU_NODE_EC(ruId);
                    totalUsed++;
                }
            }
            if (totalUsed == 0) totalUsed++;
            avgEC = (totalEC / totalUsed);
            decimal = ((avgEC * 100) % 100);

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Slc Erase] maxEC|%3d minEC|%3d totalEC|%3d totalUsed|%3d avgEC|%3d.%3d\n",
                maxEC, minEC, totalEC, totalUsed, avgEC, decimal));
        }
        break;

        default:
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[RUINFO] Unsupport dump op|%3d\n"));
        break;
    }
}
