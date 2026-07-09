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
//! @file EngineDbg.c
//! @brief Source file for Flash IO
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "Fio.h"
#include "Cache.h"
#include "LutProcessorIpc.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "LutDbg.h"
#include "Xor.h"
#include "LutMain.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
DRAM_DATA RecordWbkCnt_t   gRecordWbkCnt;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
void Issue_ScanDefect(uint32_t block, uint32_t page, uint32_t die, uint32_t* chkRepeatBuf, uint32_t issueCnt);
void Record_BadBlock(uint32_t dieGrp, uint32_t block, uint32_t page, uint32_t* chkRepeatBuf);
//-----------------------------------------------------------------------------
//  Imported Data Proto-type Without Header Include
//-----------------------------------------------------------------------------
extern Paa_t*        gFioPaaBuf;
extern NfInfo_t      gNfInfo;
//-----------------------------------------------------------------------------
//  Imported Function Proto-type Without Header Include
//--------

//-----------------------------------------------------------------------------
/**
    Lut Dbg OneTimeInit

    Input       : mode, die, block, waitJob
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void LutDbg_OneTimeInit(void)
{
    uint64_t addr, size;
    uint64_t len;

    smDbgBuf.rBuffer    = (uint8_t*)DDR_AllocBuffer("Lut Debug ReadBuffer", FIO_MAX_REQ_NUM * NAND_PAGE_SIZE, 8);
    smDbgBuf.wBuffer    = (uint8_t*)DDR_AllocBuffer("Lut Debug WriteBuffer", NAND_SUBPAGES_PER_WL * NAND_PAGE_SIZE * NAND_PLANES, 8);

    MEM_CLR((void *)smDbgBuf.rBuffer, ALIGN_CEIL(FIO_MAX_REQ_NUM * NAND_PAGE_SIZE, 8));
    MEM_CLR((void *)smDbgBuf.wBuffer, ALIGN_CEIL(NAND_SUBPAGES_PER_WL * NAND_PAGE_SIZE * NAND_PLANES, 8));

    #if (LOADER  == ENABLE)
    smDbgBuf.eccScanTbl = (uint16_t*)DDR_AllocBuffer("EccScanTable", (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)), 8);
    MEM_CLR((void *)smDbgBuf.eccScanTbl, ALIGN_CEIL((gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)), 8));
    #else
    smDbgBuf.eccScanTbl = (uint16_t*)DDR_AllocBuffer("EccScanTable", (gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)), 8);
    MEM_CLR((void *)smDbgBuf.eccScanTbl, ALIGN_CEIL((gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)), 8));
    #endif
}

//-----------------------------------------------------------------------------
/**
    Fill Erase PAAs

    @param[in]  pReq
    @param[in]  die
    @param[in]  blk

    @return     number of pma filled
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t Dbg_GenErasePaa(FioReq_t* pReq, uint16_t die, uint16_t blk)
{
    Paa_t    paa;
    uint16_t pl;
    Paa_t    PaaBuf[8];

    if (blk >= gNfInfo.numBlockLogical)
    {
        D_PRINTF("[Dbg ] Erase ErrPaa B|%4X\n", blk);
        ASSERT(FALSE);
    }

    paa.all     = 0;
    paa.b.ch    = DIE_TO_CH(die);
    paa.b.ce    = DIE_TO_CE(die);
    paa.b.lun   = DIE_TO_LN(die);
    paa.b.block = blk;

    for (pl = 0; pl < gNfInfo.numPlane; pl++)
    {
        paa.b.plane = pl;
        paa.b.block = blk;//FTL_GetRemapBlk(paa, blk);

        PaaBuf[pl].all = paa.all;
    }

    MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &PaaBuf[0], sizeof(Paa_t) * gNfInfo.numPlane);

    return gNfInfo.numPlane;
}

//-----------------------------------------------------------------------------
/**
    Wait for specific ipcc queue erase complete

    Input       : U16 specific queue, U8 force Wait complete
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_Wait_Complete(uint16_t mediaCqReq, uint8_t forceWait)
{
    Paa_t    paa;
    bool     cmplt = FALSE;

    //TODO : consider for timeout condition?
    do
    {
        MsgReqCq_t* pMsg;
        FioReq_t    *pCq;

        pMsg = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
        if (pMsg != NULL)
        {
            // Need to copy Cq Informatino to gFioReq
            pCq = &gFioReqBuf[pMsg->reqHdr.rid];

            FIO_PopReq(FIO_REQ_POOL_WAIT_DONE, pCq);

            // Only for Experiment
            // Push Bad Block to Bad Pool for Init
            if ((pMsg->error) && (pMsg->reqHdr.op == cReqMediaErase))
            {
                paa.all = *(uint32_t*) pCq->sq.paaAddr;
                // Push BLK to bad Pool
                // if (gBlkListTbl[paa.b.block].st.b.bad == FALSE)
                // {
                //     BlkMgr_PopPushList(BM_POOL_BAD, paa.b.block, BM_SORT_RULE_BY_TAIL);
                //     // D_PRINTF("BK|0x%x St|0x%x RID|%d\n", paa.b.block, gBlkListTbl[paa.b.block].st.b.bad, pMsg->reqHdr.rid);
                // }
            }
            // PCq Information is recorded in gFioReqBuf before issuing to media
            // And The information will not be updated after trkdone
            // gCbfCacheReqDone[pCq->sq.css](pCq);
            pCq->sq.flag = 0;
            // Release Preq without ReqDone function
            FIO_PushReq(FIO_REQ_POOL_FREE, pCq);
            cmplt   = TRUE;

            //D_PRINTF("[ENGI] Receive complete msg\n");
            HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
        }
    }while (cmplt == FALSE && forceWait == TRUE);
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg: Erase

    Input       : mode, die, block, waitJob
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint16_t Dbg_Erase(uint32_t mode, uint16_t die, uint16_t block, uint8_t waitJob)
{
    Error_t   error;
    FioReq_t  *pReq;
    uint8_t    plane, core, mediaCqReq, mediaSqReq;
    bool       complt = FALSE;
    MsgReqSq_t msgSq;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        // for (mediaCqReq = cB0Eg_CqReqCmd; mediaCqReq <= cB3Eg_CqReqCmd; mediaCqReq++)
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    pReq               = FIO_PopReqHead(FIO_REQ_POOL_FREE);

    pReq->sq.flag      = 0;
    pReq->reqHdr.cpuId = _CPU_FUNC_;
    core               = BE_CORE_ID(die);
    pReq->reqHdr.op    = (cReqMediaErase);
    pReq->reqHdr.die   = die;//FTL_GetRemapDie(pJob->dieLog, 0, blk);
    pReq->sq.paaCnt    = Dbg_GenErasePaa(pReq, die, block);
    pReq->sq.flag     |= FIO_F_NANDDBG;
    pReq->sq.css       = CACHE_NORMERASE;
    pReq->sq.paaAddr   = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);

    // Issue Job to media
    // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)) , (uint8_t*)(&(pReq->hdr)) , sizeof(FioReqHeader_t));
    // MEM_COPY((uint8_t*)(&(msgSq.sq))     , (uint8_t*)(&(pReq->sq))  , sizeof(FioReqSq_t));
    MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

    // D_PRINTF("ENGINE Send rid|%d.%d\n", msgSq.reqHdr.rid, msgSq.sq.ssdCnt);
    mediaSqReq  = core + cLutB0_SqIoCmd;
    mediaCqReq  = core + cB02Lut_CqReqDone;
    // D_PRINTF("[ENGI] Send Die|%3x core|%d Paa|%x\n", die, core, pReq->sq.paaAddr);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    while (error != cEcNoError)
    {
        Dbg_Wait_Complete(mediaCqReq, TRUE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }
    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List

    if (waitJob)
    {
        while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
        {
            // for (mediaCqReq = cB0Eg_CqReqCmd; mediaCqReq <= cB3Eg_CqReqCmd; mediaCqReq++)
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                mediaCqReq = cB02Lut_CqReqDone + idx;
                Dbg_Wait_Complete(mediaCqReq, FALSE);
            }
        }
    }

    return 0;
}

//-----------------------------------------------------------------------------
/**
    Erase all

    Input       : mode
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_EraseAll(uint32_t mode)
{
    TimerTick_t lastTick;
    uint16_t  block, die, plane, mediaCqReq;

    lastTick = HalTimer_ReadGlobalTimerTick();
    block = 0;
    die   = 0;

    D_PRINTF("[LUT] total phy block|%4x, total die num|%3x\n", gNfInfo.numBlockLogical, gNfInfo.numDie);
    // block = gBlkListInfo.head[BM_POOL_FREE];
    while (block != WORD_MASK)
    {
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            if ((die == 0) && ((block % 0x100) == 0)) D_PRINTF("E block 0x%4x\n", block);
            Dbg_Erase(mode, die, block, FALSE);
        }
        // block = gBlkListTbl[block].nxtBlk;
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        // for (mediaCqReq = cB0Eg_CqReqCmd; mediaCqReq <= cB3Eg_CqReqCmd; mediaCqReq++)
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    // block = SI_SLC_RU_PER_PU;
    // while (gBlkListTbl[block].st.b.bad == TRUE)
    // {
    //     block++;
    // }

    D_PRINTF("[LUT] ERASE ALL COMPLETE Time|%d ms\n", HalTimer_GetElapsedTimeMsec(lastTick));
    // // D_PRINTF("IssCnt|%d DonCnt|%d\n", gFtlMgr.eraseIssueCnt, gFtlMgr.eraseDoneCnt);
    // gPaaTest.b.block = block;
    // D_PRINTF("[ENGI] B|%4x\n", gPaaTest.b.block);
}

//-----------------------------------------------------------------------------
/**
    Scan Defect

    Input       : N/A
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_ScanDefect(void)
{
    uint32_t*  pSCF = NULL;
    uint32_t  ch, ce, lun, plane, block, page, issueCnt,  die, paaIdx, plstCnt, tick;
    uint32_t  dieGrp,subDie;
    uint8_t   isDivisible,isLastGrp;
    issueCnt = 0;
    pSCF     = (uint32_t*) smDbgBuf.wBuffer;

    D_PRINTF("Scan Defect Start\n");

    #if (SCANDEFCT_RECORD_GOODBK_ENABLE == FALSE)
    D_PRINTF("PLIST Record Bad Block\n");
    #else
    D_PRINTF("PLIST Record Good Block\n");
    #endif

    MEM_SET(smDbgBuf.wBuffer, 0xFF, NAND_SUBPAGES_PER_WL * NAND_PAGE_SIZE); // to avoid pSCF blk0 error case

    // Clear PList Info
    MEM_CLR(&SYSINFO->d.PList1, sizeof(tSI_PAYLOAD_PLIST));
    MEM_CLR(&SYSINFO->d.PList2, sizeof(tSI_PAYLOAD_PLIST));
    // MEM_CLR(&SYSINFO->d.PlistCnt.all[0], sizeof(tSI_PAYLOAD_PLSTCNT));

    tick = HalTimer_ReadGlobalTimerTick();

    isDivisible = ((gNfInfo.numDie % FIO_MAX_REQ_NUM == 0) ? TRUE : FALSE);


    for (block = 0; block < gNfInfo.numBlockPhysical; block++)
    {
        for (page = 0; page < gNfInfo.numPage; page += (gNfInfo.numPage - 1))
        {
            if (FIO_MAX_REQ_NUM < gNfInfo.numDie)
            {
                for (dieGrp = 0; dieGrp < SI_DIE_GROUP_NUM; dieGrp++)
                {
                    if (dieGrp == SI_DIE_GROUP_NUM - 1) isLastGrp = TRUE;
                    else                                isLastGrp = FALSE;

                    for (subDie = 0; subDie < (isLastGrp ? (isDivisible ? FIO_MAX_REQ_NUM : (gNfInfo.numDie % FIO_MAX_REQ_NUM)) : FIO_MAX_REQ_NUM); subDie++)
                    {
                        die = dieGrp * FIO_MAX_REQ_NUM + subDie;
                        Issue_ScanDefect(block, page, die, pSCF, issueCnt);
                        issueCnt++;
                    }

                    /// Record Bad Block
                    Record_BadBlock(dieGrp, block, page, pSCF);
                    issueCnt = 0;
                }
            }
            else
            {
                for (die = 0; die < gNfInfo.numDie; die++)
                {
                    Issue_ScanDefect(block, page, die, pSCF, issueCnt);
                    issueCnt++;
                }

                /// Record Bad Block
                Record_BadBlock(0, block, page, pSCF);
                issueCnt = 0;
            }
        }

        /// Record Plist1, Original Bad Block Count by Block
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            if (pSCF[die] == block)
            {
                #if ((SCANDEFCT_RECORD_GOODBK_ENABLE == FALSE) && (TEMP_WORKAROUND_DISABLE_PLIST == FALSE))
                ch	= DIE_TO_CH(die);
                ce	= DIE_TO_CE(die);
                lun = DIE_TO_LN(die);

                plstCnt = SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun];
                SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]++;

                if (plstCnt < SI_PLIST_MAX_COUNT)
                {
                    SYSINFO->d.PList1.d.wList[ch][ce][lun][plstCnt] = block;
                    // SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]++;
                    // D_PRINTF("pSCF[%d]|%d oriWcount[%d][%d][%d]|%d\n",die, pSCF[die],ch, ce, lun, SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]);
                    // D_PRINTF("PList1[%d][%d][%d][%d]| %d\n",ch, ce, lun, plstCnt, SYSINFO->d.PList1.d.wList[ch][ce][lun][plstCnt]);
                }
                else
                {
                    // D_PRINTF("CH=%1d DEV=%1d LUN=%1d Defect Over 512\n", ch, ce, lun);
                }
                #endif

                // Set Bad Block in PURUPL BITMAP
                SI_CLR_PU_RU_PL_BMP(die, (block >> gNfInfo.bitsPlane), (block & gNfInfo.maskPlane));

                gRecordWbkCnt.SIBB[die][(block & gNfInfo.maskPlane)]++;
            }
            #if (SCANDEFCT_RECORD_GOODBK_ENABLE == TRUE)
            else
            {
                ch	= DIE_TO_CH(die);
                ce	= DIE_TO_CE(die);
                lun = DIE_TO_LN(die);

                plstCnt = SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun];
                SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]++;

                if (plstCnt < SI_PLIST_MAX_COUNT)
                {
                    SYSINFO->d.PList1.d.wList[ch][ce][lun][plstCnt] = block;
                    // SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]++;
                    // D_PRINTF("pSCF[%d]|%d oriWcount[%d][%d][%d]|%d\n",die, pSCF[die],ch, ce, lun, SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]);
                    // D_PRINTF("PList1[%d][%d][%d][%d]| %d\n",ch, ce, lun, plstCnt, SYSINFO->d.PList1.d.wList[ch][ce][lun][plstCnt]);
                }
                else
                {
                    // D_PRINTF("CH=%1d DEV=%1d LUN=%1d GoodBK Over 512\n", ch, ce, lun);
                }
            }
            #endif
        }
    }

    // OBB in PLIST1
    MEM_COPY(&SYSINFO->d.PList1.all[0], &SYSINFO->d.PuRuPlBmp.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));
    MEM_COPY(&SYSINFO->d.PList2.all[0], &SYSINFO->d.PList1.all[0],    sizeof(tSI_PAYLOAD_PLIST));

    tick = HalTimer_GetElapsedTimeMsec(tick);

    D_PRINTF("[SCDF] Time|%5d ms\n", tick);

    //plst
    #if 0
    // for(ch = 0; ch < gNfInfo.numCh; ch++)
    // {
    //     for(ce = 0; ce < gNfInfo.numCe; ce++)
    //     {
    //         for(lun = 0; lun < gNfInfo.numLun; lun++)
    //         {
    //             for(plstCnt = 0; plstCnt < SI_PLIST_MAX_COUNT; plstCnt++)
    //             {
    //                 D_PRINTF("Scan Defcet Table CH.CE.LN|%d.%d.%d. plst1.Origin Wcount.Total Wcount|%d.%d.%d\n"
    //                         , ch, ce, lun
    //                         , SYSINFO->d.PList1.d.wList[ch][ce][lun][plstCnt]
    //                         , SYSINFO->d.PlistCnt.d.PListCntOrigin.wCount[ch][ce][lun]
    //                         , SYSINFO->d.PlistCnt.d.PListCntTotal.wCount[ch][ce][lun]);
    //             }
    //         }
    //     }
    // }
    //
    // D_PRINTF("=========================\n");
    // D_PRINTF("Erase Fail Bad Block Count\n");
    //
    // for (uint32_t die = 0; die < gNfInfo.numDie; die++)
    // {
    //     D_PRINTF("EIBB CNT Die[%d] ", die);
    //     for (uint32_t plane = 0; plane < 4; plane++)
    //     {
    //         D_PRINTF("PL[%d]|%d.", plane, gRecordWbkCnt.EIBB[die][plane]);
    //     }
    //     D_PRINTF("\n");
    // }
    //
    // D_PRINTF("=========================\n");
    // D_PRINTF("Scan Defect Bad Block Count\n");
    //
    // for (uint32_t die = 0; die < gNfInfo.numDie; die++)
    // {
    //     D_PRINTF("SIBB CNT Die[%d] ", die);
    //     for (uint32_t plane = 0; plane < 4; plane++)
    //     {
    //         D_PRINTF("PL[%d]|%d.", plane, gRecordWbkCnt.SIBB[die][plane]);
    //     }
    //     D_PRINTF("\n");
    // }
    SyIn_DumpPuRuPlBmp(0xA, 0, 0);
    #endif

    SYSINFO->d.Header.d.SubHeader[cSiAreaPList1].d.dwValidTag   = SI_TAG_PLIST1;
    // SI_SET_SUBHEADER_VALID(cSiAreaPList1);
    // SI_SET_SUBHEADER_VALID(cSiAreaPList2);
    // SYSINFO->d.Header.d.SubHeader[cSiAreaPlistCnt].d.dwValidTag = SI_TAG_PLSTCNT;

    D_PRINTF("Scan Defect Finish\n");
}

DRAM_CODE void Issue_ScanDefect(uint32_t block, uint32_t page, uint32_t die, uint32_t* chkRepeatBuf, uint32_t issueCnt)
{
    FioReq_t  *pReq;
    Paa_t      paa;
    MsgReqSq_t msgSq;
    uint32_t   paaIdx, mediaSqReq, mediaCqReq;

    if (chkRepeatBuf[die] != block)
    {
        pReq   = FIO_PopReqHead(FIO_REQ_POOL_FREE);

        pReq->sq.flag = 0;

        if (pReq == NULL) ASSERT(FALSE);

        paaIdx = FIO_GET_BUF_IDX(pReq->reqHdr.rid);

        paa.all     = 0;
        paa.b.plane = block & gNfInfo.maskPlane;
        paa.b.block = block >> gNfInfo.bitsPlane;
        paa.b.page  = page;
        paa.b.ch    = DIE_TO_CH(die);
        paa.b.ce    = DIE_TO_CE(die);
        paa.b.lun   = DIE_TO_LN(die);

        pReq->reqHdr.op            = (block < SI_SLC_RU_PER_PU) ? (cReqMediaScanDefectSlc) : (cReqMediaScanDefect);
        pReq->reqHdr.op            = (cReqMediaScanDefect);
        pReq->reqHdr.cpuId         = _CPU_FUNC_;

        pReq->reqHdr.die           = die;
        // pReq->sq.laaAddr           = NULL;
        pReq->sq.paaAddr           = (uint32_t)(paa.all);
        pReq->sq.flag             |= FIO_F_NANDDBG;
        pReq->sq.css               = BE_REQ_SI; // temp workaround //CACHE_AUTO;
        pReq->sq.paaCnt            = 4;
        pReq->reqHdr.auFmt         = cMediaAuFmtLong;
        pReq->reqHdr.readFlowCtrl  = cXferFwll;

        pReq->sq.bufAddr            = (((uint32_t) smDbgBuf.rBuffer) + (issueCnt * gNfInfo.sizeFullPage)) >> SSD_ADDR_SHIFT;
        MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

        mediaSqReq = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);

        while(LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t))){}
        FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List

        while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
        {
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                mediaCqReq = cB02Lut_CqReqDone + idx;
                Dbg_Wait_Complete(mediaCqReq, FALSE);
            }
        }
    }
}
DRAM_CODE void Record_BadBlock(uint32_t dieGrp, uint32_t block, uint32_t page, uint32_t* chkRepeatBuf)
{
    uint32_t dieChkIdx, buffPg, mediaCqReq;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    for (dieChkIdx = 0; dieChkIdx < MIN(gNfInfo.numDie, FIO_MAX_REQ_NUM); dieChkIdx++)
    {
        buffPg = dieChkIdx * gNfInfo.sizeFullPage;

        if ((chkRepeatBuf[dieGrp * FIO_MAX_REQ_NUM + dieChkIdx] != block) && ((smDbgBuf.rBuffer[buffPg] != 0xFF) || ((smDbgBuf.rBuffer[buffPg + gNfInfo.sizePage]) != 0xFF)))
        {
            chkRepeatBuf[dieGrp * FIO_MAX_REQ_NUM + dieChkIdx] = block;

            if ((smDbgBuf.rBuffer[buffPg] != 0x00) || ((smDbgBuf.rBuffer[buffPg + gNfInfo.sizePage]) != 0x00))
            {
                D_PRINTF("DONE ch.ce.ln.pg.bk|%d.%d.%d.%d.%d\n", DIE_TO_CH(dieChkIdx), DIE_TO_CE(dieChkIdx), DIE_TO_LN(dieChkIdx), page, block);
                D_PRINTF("First Byte\n");
                Debug_DumpMemU8(((uint32_t)&smDbgBuf.rBuffer[buffPg]), 1);
                D_PRINTF("Spare First Byte\n");
                Debug_DumpMemU8(((uint32_t)&smDbgBuf.rBuffer[buffPg + gNfInfo.sizePage]), 1);
            }
        }
    }
}
//-----------------------------------------------------------------------------
/**
    Lut Dbg: Read Page

    Input       : mode, die, plane, block, page
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_Read(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page)
{
    Error_t    error;
    MsgReqSq_t msgSq;
    FioReq_t  *pReq;
    uint32_t  paaIdx;
    uint32_t  mediaCqReq, mediaSqReq;

    /// Wait For Fio Request
    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    pReq   = FIO_PopReqHead(FIO_REQ_POOL_FREE);

    pReq->sq.flag      = 0;

    paaIdx = FIO_GET_BUF_IDX(pReq->reqHdr.rid);

    gFioPaaBuf[paaIdx].b.plane = plane;
    gFioPaaBuf[paaIdx].b.block = block;
    gFioPaaBuf[paaIdx].b.page  = page ;
    gFioPaaBuf[paaIdx].b.ch    = DIE_TO_CH(die);
    gFioPaaBuf[paaIdx].b.ce    = DIE_TO_CE(die);
    gFioPaaBuf[paaIdx].b.lun   = DIE_TO_LN(die);

    pReq->reqHdr.op            = (mode & DATA_DBG_MODE_SLC) ? cReqMediaReadSlc : cReqMediaRead;
    pReq->reqHdr.cpuId         = _CPU_FUNC_;
    pReq->reqHdr.die           = die;
    // pReq->sq.paaAddr           = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);
    pReq->sq.paaAddr           = gFioPaaBuf[paaIdx].all;
    pReq->sq.flag             |= FIO_F_NANDDBG;
    pReq->sq.css               = CACHE_AUTO;
    pReq->sq.paaCnt            = 4;
    pReq->reqHdr.auFmt         = (mode & DATA_DBG_MODE_SLC) ? cMediaAuFmtE2e4KBAux : cMediaAuFmtE2e4KBAux;
    pReq->reqHdr.readFlowCtrl  = cXferFwll;

    if (mode & DATA_DBG_MODE_ECC_SCAN) pReq->sq.flag |= FIO_F_ECCSCAN;

    pReq->sq.bufAddr   = ((uint32_t)smDbgBuf.rBuffer) >> SSD_ADDR_SHIFT;

    // Issue Job to media
    // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)), (uint8_t*)(&(pReq->hdr)), sizeof(FioReqHeader_t));
    // MEM_COPY((uint8_t*)(&(msgSq.sq)), (uint8_t*)(&(pReq->sq)), sizeof(FioReqSq_t));
    MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

    mediaSqReq = cLutB0_SqIoCmd + BE_CORE_ID(die);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));

    while (error != cEcNoError)
    {
        mediaCqReq = cB02Lut_CqReqDone + BE_CORE_ID(die);
        Dbg_Wait_Complete(mediaCqReq, TRUE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }

    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg: Read Block

    Input       : mode, die, plane, block
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_ReadBlock(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block)
{
    TimerTick_t lastTick;
    uint32_t    totalPage;
    uint16_t    mediaCqReq;

    lastTick = HalTimer_ReadGlobalTimerTick();

    totalPage = (mode & DATA_DBG_MODE_SLC) ? gNfInfo.numWl : gNfInfo.numPage;

    for (uint32_t page = 0; page < totalPage; page++)
    {
        Dbg_Read(mode, die, plane, block, page);
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        // for (mediaCqReq = cB0Eg_CqReqCmd; mediaCqReq <= cB3Eg_CqReqCmd; mediaCqReq++)
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    D_PRINTF("******[LUT] Read BLOCK COMPLETE Time|%d ms******\n", HalTimer_GetElapsedTimeMsec(lastTick));
}

//-----------------------------------------------------------------------------
/**
    Lut Db: Write Wl

    Input       : mode, die, plane, block, page
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_Write(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page)
{
    Error_t   error;
    FioReq_t  *pReq;
    MsgReqSq_t msgSq;
    MsgReqCq_t* pMsg;
    uint32_t  paaIdx;
    uint32_t mediaCqReq, mediaSqReq;
    uint8_t  lmu, frag, planeNum;
    uint8_t  offsetLmu, offsetPlane, PageLvl;

    if (mode & DATA_DBG_MODE_SLC)
    {
        offsetLmu = 3;
        PageLvl   = 1;
    }
    else
    {
        offsetLmu = 1;
        PageLvl   = 3;
    }

    planeNum = (mode & DATA_DBG_MODE_MULTI_PLANE) ? gNfInfo.numPlane : 1;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    pReq   = FIO_PopReqHead(FIO_REQ_POOL_FREE);

    pReq->sq.flag = 0;

    paaIdx = FIO_GET_BUF_IDX(pReq->reqHdr.rid);

    for (lmu = 0; lmu < gNfInfo.bitsPerCell; lmu += offsetLmu)
    {
        for (uint8_t planeCnt = 0; planeCnt < planeNum; planeCnt++)
        {
            gFioPaaBuf[paaIdx].b.plane = (plane + planeCnt);
            gFioPaaBuf[paaIdx].b.block = block;
            gFioPaaBuf[paaIdx].b.page  = page + lmu;
            gFioPaaBuf[paaIdx].b.ch    = DIE_TO_CH(die);
            gFioPaaBuf[paaIdx].b.ce    = DIE_TO_CE(die);
            gFioPaaBuf[paaIdx].b.lun   = DIE_TO_LN(die);

            paaIdx++;
        }
    }

    pReq->reqHdr.op     = (mode & DATA_DBG_MODE_SLC) ? cReqMediaWriteSlc : cReqMediaWrite;
    pReq->reqHdr.cpuId  = _CPU_FUNC_;
    pReq->reqHdr.die    = die;
    pReq->sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);
    pReq->sq.flag      |= FIO_F_NANDDBG;
    pReq->sq.css        = CACHE_AUTO;
    pReq->sq.paaCnt     = PageLvl * (gNfInfo.sizePage / CAU_SIZE) * planeNum;
    pReq->reqHdr.auFmt  = (mode & DATA_DBG_MODE_SLC) ? cMediaAuFmtE2e4KB : cMediaAuFmtE2e4KBAux;
    pReq->sq.bufAddr    = ((uint32_t)smDbgBuf.wBuffer) >> SSD_ADDR_SHIFT;

    // Issue Job to media
    // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)) , (uint8_t*)(&(pReq->hdr)) , sizeof(FioReqHeader_t));
    // MEM_COPY((uint8_t*)(&(msgSq.sq))     , (uint8_t*)(&(pReq->sq))  , sizeof(FioReqSq_t));
    MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

    mediaSqReq = cLutB0_SqIoCmd + BE_CORE_ID(die);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));

    while (error != cEcNoError)
    {
        mediaCqReq = cB02Lut_CqReqDone + BE_CORE_ID(die);
        Dbg_Wait_Complete(mediaCqReq, TRUE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }

    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Dbg_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg: Write Block

    Input       : mode, die, plane, block
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_WriteBlock(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block)
{
    TimerTick_t lastTick;
    uint32_t    page = 0, totalPage;
    uint16_t    mediaCqReq;
    uint8_t     done = FALSE, pageOfst;

    lastTick = HalTimer_ReadGlobalTimerTick();

    totalPage = (mode & DATA_DBG_MODE_SLC) ? gNfInfo.numWl : gNfInfo.numPage;
    pageOfst  = (mode & DATA_DBG_MODE_SLC) ? 1 : gNfInfo.bitsPerCell;

    while (done == FALSE)
    {
        Dbg_Write(mode, die, plane, block, page);

        page  += pageOfst;

        if (page >= totalPage)
        {
            done = TRUE;

            while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
            {
                // for (mediaCqReq = cB0Eg_CqReqCmd; mediaCqReq <= cB3Eg_CqReqCmd; mediaCqReq++)
                for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
                {
                    mediaCqReq = cB02Lut_CqReqDone + idx;
                    Dbg_Wait_Complete(mediaCqReq, FALSE);
                }
            }

            D_PRINTF("******[DATA1] Write BLOCK COMPLETE Time|%d ms******\n", HalTimer_GetElapsedTimeMsec(lastTick));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg: Read page/ Write Wl operation

    Input       : opCode, mode, die, plane, block, page
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_RWPage(uint16_t opCode, uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page)
{
    Dbg_GenPattern(opCode, mode);

    if (opCode == DATADBG_CMD_WRITE) Dbg_Write(mode, die, plane, block, page);
    else                             Dbg_Read(mode, die, plane, block, page);

    Dbg_DumpPattern(opCode, mode);
}

//-----------------------------------------------------------------------------
/**
    Gen Read/Write Pattern

    Input       : opCode, mode
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_GenPattern(uint16_t opCode, uint32_t mode)
{
    uint32_t pattern, auSize = gNfInfo.sizePage / gNfInfo.numFrag;
    uint8_t  auCount;
    uint8_t* pBuffer;

    if ((opCode == DATADBG_CMD_WRITE) || (opCode == DATADBG_CMD_WRITEBLK))
    {
        MEM_CLR(smDbgBuf.wBuffer, NAND_SUBPAGES_PER_WL * NAND_PAGE_SIZE);

        auCount = (mode & DATA_DBG_MODE_MULTI_PLANE) ? (gNfInfo.numFrag * gNfInfo.bitsPerCell * gNfInfo.numPlane) : (gNfInfo.numFrag * gNfInfo.bitsPerCell);
        pBuffer = smDbgBuf.wBuffer;

        SRAND(HalTimer_ReadGlobalTimerTick());
        pattern = RAND();
    }
    else if ((opCode == DATADBG_CMD_READ) || (opCode == DATADBG_CMD_READBLK))
    {
        MEM_CLR(smDbgBuf.rBuffer, FIO_MAX_REQ_NUM * NAND_PAGE_SIZE);

        auCount = gNfInfo.numFrag;
        pBuffer = smDbgBuf.rBuffer;
        pattern = 0xDEADBEEF;
    }

    uint8_t au = 0;
    do
    {
        MemFillU32(pBuffer, pattern, auSize);

        /// TAG
        MemFillU32(pBuffer, (0x000000 + au), 4);

        pBuffer += auSize;
        au++;

    } while (auCount--);
}

//-----------------------------------------------------------------------------
/**
    Dump Read/Write Pattern

    Input       : opCode, mode
    return      : N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Dbg_DumpPattern(uint16_t opCode, uint32_t mode)
{
    uint32_t pattern, auSize = gNfInfo.sizePage / gNfInfo.numFrag;
    uint8_t  auCount;
    uint8_t* pBuffer;

    if ((opCode == DATADBG_CMD_WRITE) || (opCode == DATADBG_CMD_WRITEBLK))
    {
        auCount = (mode & DATA_DBG_MODE_MULTI_PLANE) ? (gNfInfo.numFrag * gNfInfo.bitsPerCell * gNfInfo.numPlane) : (gNfInfo.numFrag * gNfInfo.bitsPerCell);
        pBuffer = smDbgBuf.wBuffer;
    }
    else if ((opCode == DATADBG_CMD_READ) || (opCode == DATADBG_CMD_READBLK))
    {
        auCount = gNfInfo.numFrag;
        pBuffer = smDbgBuf.rBuffer;
    }

    do
    {
        Debug_DumpMemU32CrossAu((uint32_t) pBuffer, auSize, 16);
        pBuffer += auSize;
    }
    while (--auCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Lut Ecc Scan Dump Info

    @param[in]: mode, die, targetplane, block

    @return
**/
// //-----------------------------------------------------------------------------
DRAM_CODE void Dbg_EccScanDump(uint32_t mode, uint32_t die, uint8_t targetplane, uint32_t block)
{
    uint16_t page, errbit;
    uint8_t  idx, plane, plnaeNum;

    plnaeNum =  (mode & DATA_DBG_MODE_MULTI_PLANE) ? gNfInfo.numPlane : 1;

    if (plnaeNum != 1)
    {
        D_PRINTF("[ECC ] plnaeNum error!\n");
        ASSERT(0);
    }
    else
    {
        D_PRINTF("[ECC ] PAA[CH%1d|CE%1d|LN%1d|PN|%1d|BK0x%3X]", DIE_TO_CH(die), DIE_TO_CE(die), DIE_TO_LN(die), targetplane, block);
        for (page = 0; page < gNfInfo.numPage; page++)
        {
            if (!(page % 3)) D_PRINTF("\n");

            D_PRINTF("(%03X)", page);
            for (idx = 0; idx < gNfInfo.numFrag; idx++)
            {
                errbit = smDbgBuf.eccScanTbl[page * gNfInfo.numFrag + idx];
                if      (errbit == 0xE00) D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                else if (errbit == 0xF00) D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                else                     D_PRINTF("%03X ", errbit);
            }
        }
        D_PRINTF("\n");
    }

    MEM_CLR((void*)smDbgBuf.eccScanTbl, (gNfInfo.numPage * gNfInfo.numFrag * sizeof(uint16_t)));
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg Center

    @param[in]: opCode, mode, die, plane, block, page

    @return error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE void LutDbg_Center(uint16_t opCode, uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page)
{
    switch (opCode)
    {
        case DATADBG_CMD_ERASE:
        {
            Dbg_Erase(mode, die, block, TRUE);
            break;
        }
        case DATADBG_CMD_WRITE:
        case DATADBG_CMD_READ:
        {
            Dbg_RWPage(opCode, mode, die, plane, block, page);
            break;
        }
        case DATADBG_CMD_ERASEALL:
        {
            Dbg_EraseAll(mode);
            break;
        }
        case DATADBG_CMD_WRITEBLK:
        {
            /// Gen pattern
            Dbg_GenPattern(opCode, mode);

            Dbg_WriteBlock(mode, die, plane, block);
            break;
        }
        case DATADBG_CMD_READBLK:
        {
            Dbg_ReadBlock(mode, die, plane, block);
            break;
        }
        case DATADBG_CMD_ECCSCAN:
        {
            D_PRINTF("Ecc Scan\n");
            mode |= DATA_DBG_MODE_ECC_SCAN;

            Dbg_ReadBlock(mode, die, plane, block);

            /// Dump Table
            Dbg_EccScanDump(mode, die, plane, block);
            break;
        }
        default:
        {
            break;
        }
    }
}
