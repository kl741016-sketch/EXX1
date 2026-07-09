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
#include "RMWrite.h"
#include "Fio.h"
#include "Ftl.h"
#include "BufferMain.h"
#include "PlacementCtrl.h"
#include "reclainUnitManager.h"
#include "P2L.h"
#include "TraceLogRecord.h"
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
#if(RMW_ENABLE == TRUE)
RMWmgr_t    gRMWmgr[BUFMSG_CNT];
CSTR        laaStr[] = {"startLaa", "endLaa"};
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------
#if (TRIM_UNALIGN_ENABLE == TRUE)
void     RMWrite_TrimClrWbuff(uint32_t msgIdx, uint32_t laaType, MsgRW_t* pWriteMsg, uint32_t nodata);
uint32_t RMWrite_TrimCalculateNb(MsgRW_t *pMsg);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
RMW_sts RMWrite_CheckFTL(uint32_t msgIdx, RMW_laa laaType, uint32_t laa)
{
    TaaSqEntry_t*    pTaaSq    = NULL;
    Error_t          errCode   = cEcNoError;
    MsgRW_t*         pWriteMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(msgIdx);
    uint32_t         LaaS, LaaE, EntryS, EntryE, fragIdS, fragIdE, idxS, idxE, preFragIdS, offset = 0, bmpCnt, ssdCnt, hCmdIdx;

    ssdCnt  = 1;
    hCmdIdx = pWriteMsg->xferEntry.hostCmdId;
    LaaS    = laa >> FTL_ENTRY_COUNT_BIT;
    EntryS  = FTL_ROOT_START_ENTRY(pWriteMsg->xferEntry.nsId) + LaaS;
    fragIdS = RMW_MGR_FRAG(msgIdx, laaType) = gFtlTable[EntryS];
    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d Laa|%X CheckFTL\n", msgIdx, laaType, laa));
    if ((fragIdS == FTL_UNMAP) || (fragIdS == FTL_UNC))//Dummy case!!!!
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d Dum\n", msgIdx, laaType));
        RMW_MGR_STS(msgIdx, laaType) = RMW_NO_4k_DATA;
        pWriteMsg->xferEntry.ioWt.trimFree = TRUE;
        return RMW_MGR_STS(msgIdx, laaType);
    }

    if(gFtlMsbEnable)
    {
        uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
        uint32_t idxS      = FTL_GET_BMP_IDX(fragIdS, fragEntry);
        RMW_MGR_MSB(msgIdx, laaType) = (gFtlMsbBmp[idxS] & BIT(laa & 31)) ? 1 : 0;
    }

    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    if (pTaaSq == NULL)
    {
        ASSERT(0);
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] TAA Not enough\n"));
        RMW_MGR_STS(msgIdx, laaType) = RMW_CHECK_FTL;
        return RMW_STS_END;
    }

    uint64_t taaAddr  = FTL_PBA_ADDR(fragIdS, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT));
    taaAddr           = TAA_ADDR_CONVERT(taaAddr);

    TAACMD_t cmd = {0};
    cmd.common.opCode = cTAA_ReadL2p;
    cmd.rmw.laatype   = laaType;
    cmd.rmw.msgIdx    = GET_MSG_IDX_FROM_PTR(pWriteMsg);

    pTaaSq->field.FUNCTION  = cTaaRandomRead;
    pTaaSq->field.CMD_ID    = cmd.all16;
    pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
    pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);
    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d TAAI\n", msgIdx, laaType));
    HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
    gTaaCnt--;
    RMW_MGR_STS(msgIdx, laaType) = RMW_CHECKING_FTL;
    return RMW_MGR_STS(msgIdx, laaType);
}

#if(RMW_HOLD_BUFF_ENABLE)
RMW_sts RMWrite_CheckHoldBuf(uint32_t msgIdx, RMW_laa laaType, uint32_t laa, uint64_t BUF_ADR)
{
    MsgRW_t*        pWriteMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(msgIdx);
    FtlFragPba4B_t* pba4B     = (FtlFragPba4B_t *)&RMW_MGR_PBA(msgIdx, laaType);
    uint32_t        fragIdS   = RMW_MGR_FRAG(msgIdx, laaType);
    uint32_t        msbPba    = 0, puId, wl;

    if(gFtlMsbEnable)
    {
        // uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
        // uint32_t idxS      = FTL_GET_BMP_IDX(fragIdS, fragEntry);

        msbPba       = RMW_MGR_MSB(msgIdx, laaType);//(gFtlMsbBmp[idxS] & BIT(laa & 31)) ? 1 : 0;
        wl           = (msbPba << FTL_FRAG_16T_WL_BITS) | pba4B->msb.wl;
        puId         = RMW_MGR_PUID(msgIdx, laaType) = LEH_TO_DIE(pba4B->msb.lun, pba4B->msb.ce, pba4B->msb.ch);
        pba4B->all32 = RMW_MGR_PBA(msgIdx, laaType)  = FTL_FillFioPaaAddr((FtlFragPba4B_t)pba4B->all32, msbPba); //pba4B will be changed
    }
    else
    {
        wl           = pba4B->b.wl;
        puId         = RMW_MGR_PUID(msgIdx, laaType) = LEH_TO_DIE(pba4B->b.lun, pba4B->b.ce, pba4B->b.ch);
    }

    uint32_t buffIdx = Buffer_Search(pba4B->b.block, (wl * (gNfInfo.numProgUnit)), puId);
    if (buffIdx >= BUF_DBG_1)
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d No Hold Buff Hit\n", msgIdx, laaType));
        RMW_MGR_STS(msgIdx, laaType) = RMW_READ_4k_ON_NAND;
        return RMW_MGR_STS(msgIdx, laaType);
    }

    uint32_t ofst       = Buffer_Getofst(buffIdx, laa, pba4B);
    uint32_t shift      = 3;
    uint32_t stream     = RMW_MGR_STRM(msgIdx, laaType);

    if (ofst == DWORD_MASK)
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Hold Buff|%d sts|%d Hit Laa(%x) Fail?????\n", buffIdx, gBuffEntry[buffIdx].sts, laa));
        RMW_MGR_STS(msgIdx, laaType) = RMW_READ_4k_ON_NAND;
        return RMW_MGR_STS(msgIdx, laaType);
    }

    // TODO
    // MediaBuildWriteReq gBuffEntry[buffIdx].sts = BUF_STS_FLUSHING
    // WriteCmdCallback   gBuffEntry[buffIdx].sts = BUF_STS_FLUSHDONE
    // while(gBuffEntry[buffIdx].sts == BUF_STS_FLUSHING)
    // {
    //     Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Buffer is Flushing, Waiting\n"));
    // }

    if (XOR_CQ_FREE_FASTPEEK() < BUFF_DMAC_RSVD_CNT)
    {
        #if (WRITE_PERFORMANCE_MONITOR)
        gWP8cnt++;
        #endif

        return RMW_STS_PENDING;
    }

    uint64_t dstAddr = BUF_ADR;
    uint64_t srcAddr = WBUFF_ADDR(buffIdx, ofst, stream);
    // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Hold Buff Hit %8s(%x), Copy:%x.%x<--%x.%x[%d:%d]\n", laaStr[laaType], laa, U64_TO_U32_H(dstAddr), U64_TO_U32_L(dstAddr), U64_TO_U32_H(srcAddr), U64_TO_U32_L(srcAddr), buffIdx, ofst));

    XorCQJobInfo_t* pXorJob = NULL;
    uint32_t lbaFmt  = (gStreamSsdSize[stream] >> shift), baNb   = pWriteMsg->xferEntry.ioWt.lbaNb, copySize, copyCnt = 1, maxCnt = (1 << shift), sLaaofst, eLaaofst;
    bool     secCopy = FALSE;
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
    {
        RMWrite_TrimClrWbuff(msgIdx, laaType, pWriteMsg, FALSE);
    }
    #endif
    do
    {
        if ((laaType == endLaa) || (secCopy))
        {
            eLaaofst    = pWriteMsg->xferEntry.ioWt.eLaaofst;
            copySize    = eLaaofst * lbaFmt;
            srcAddr    += (lbaFmt * (maxCnt - eLaaofst));
            dstAddr    += (lbaFmt * (maxCnt - eLaaofst));
            secCopy     = FALSE;
        }
        else
        {
            uint32_t sLaaofst, nb = pWriteMsg->xferEntry.nb;

            sLaaofst    = pWriteMsg->xferEntry.ioWt.sLaaofst;
            eLaaofst    = (nb == 1)? pWriteMsg->xferEntry.ioWt.eLaaofst : 0;
            copySize    = sLaaofst * lbaFmt;

            if (eLaaofst)
            {
                secCopy = TRUE;

                if (sLaaofst == 0) continue;
            }
        }

        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d WCX\n", msgIdx, laaType));

        // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Plmt Buff Hit %8s(%x), Copy:%x.%x<--%x.%x[%d:%d]\n", laaStr[laaType], laa, U64_TO_U32_H(dstAddr), U64_TO_U32_L(dstAddr), U64_TO_U32_H(srcAddr), U64_TO_U32_L(srcAddr), buffIdx));

        Error_t error = HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, (U32)copySize, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Buffer_ProcFillupXorCb);

        if (error)
        {
            Debug_Log(cLogRMW, cLogError, ("[RMW ] @ DMAC Error|%x, laaT|%d size|%d\n", error, laaType, copySize));
        }

        //Dest buf idx
        uint16_t destBufIdx = RMW_MGR_BUFFIDX(msgIdx, laaType);
        gWrBufInfo[destBufIdx].infRCnt++;

        //Src buf idx
        gDmaProcCnt[buffIdx]++;

        pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];
        pXorJob->jobParam.callBackArg[0] = msgIdx;
        pXorJob->jobParam.callBackArg[1] = (buffIdx | (destBufIdx << 16));
        pWriteMsg->wr.dmaCnt++;

        // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d I@\n", buffIdx));
    } while (secCopy);

    CLR_RMW_MGR_BMP(msgIdx, laaType);

    RMW_MGR_STS(msgIdx, laaType) = RMW_STS_END;
    return RMW_MGR_STS(msgIdx, laaType);
}
#endif

RMW_sts RMWrite_NandRead(uint32_t msgIdx, RMW_laa laaType, uint32_t laa, uint64_t BUF_ADR)
{
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (FIO_INTER_RSVD_CNT))
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] %s No Fio, Waiting\n", __FUNCTION__));
        return RMW_STS_END;
    }

    MsgRW_t*        pWriteMsg  = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(msgIdx);
    FtlFragPba4B_t* pba4B      = (FtlFragPba4B_t *)&RMW_MGR_PBA(msgIdx, laaType);

    FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    uint32_t  stream = RMW_MGR_STRM(msgIdx, laaType);

    pReq->pMsgHost            = (void*) pWriteMsg;
    pReq->reqHdr.op           = cReqMediaRead;
    pReq->reqHdr.cpuId        = (_CLUSTER_ * 4 + _CORE_);
    pReq->sq.css              = BUFF2BE_RMWREAD;
    pReq->sq.flag             = 0;
    pReq->sq.paaAddr          = pba4B->all32;
    pReq->sq.paaCnt           = 1;
    pReq->sq.laaType          = laaType;
    pReq->sq.msgIdx           = msgIdx;
    pReq->reqHdr.readFlowCtrl = cXferFwll;
    #if (CHECK_VALID_STREAM)
    ASSERT(stream < NORMAL_STREAM_COUNT);
    #endif
    pReq->reqHdr.auFmt        = gStreamAuFmt[stream]; // cMediaAuFmtE2e4KBAUX
    pReq->reqHdr.die          = RMW_MGR_PUID(msgIdx, laaType);
    pReq->sq.bufAddr          = (BUF_ADR) >> SSD_ADDR_SHIFT;
    pReq->sq.raidCmd          = RAID_CMD_NON;

    uint32_t waitPool     = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);
    RMW_MGR_STS(msgIdx, laaType) = RMW_READING_4k_ON_NAND;

    // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Start %s \n", __FUNCTION__));
    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d NAND\n", msgIdx, laaType));

    return RMW_MGR_STS(msgIdx, laaType);
}

void RMWrite_ProcReadCmplt(FioReq_t* pReq)
{
    MsgRW_t     *pWriteMsg = (MsgRW_t *)(pReq->pMsgHost);
    uint32_t     msgIdx  = pReq->sq.msgIdx;
    uint32_t     laaType = pReq->sq.laaType;

    ASSERT(GET_MSG_IDX_FROM_PTR(pWriteMsg) == msgIdx);

    uint32_t     laa     = RMW_MGR_LAA(msgIdx, laaType);
    uint32_t     stream  = RMW_MGR_STRM(msgIdx, laaType);
    uint32_t     BUF_ADR = RMW_MGR_BUF(msgIdx, laaType, stream);
    uint32_t     pba4B   = RMW_MGR_PBA(msgIdx, laaType);
    CLR_RMW_MGR_BMP(msgIdx, laaType);
    RMW_MGR_STS(msgIdx, laaType)  = RMW_STS_END;
    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d NAND_CPL\n", msgIdx, laaType));
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
    {
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d NAND_CPL\n", msgIdx, laaType));
        RMWrite_TrimClrWbuff(msgIdx, laaType, pWriteMsg, FALSE);
        if (CHK_RMW_MGR_BMP(msgIdx) == 0)
        {
            if (pWriteMsg->wr.wdrCnt == pWriteMsg->xferEntry.ioWt.trimdiv)
            {
                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d update 33\n", msgIdx, laaType));
                Buffer_TrimPushL2pUpdate(pWriteMsg);
            }
            else
            {
                pWriteMsg->xferEntry.ioWt.trimFree = TRUE;
            }
        }
    }
    else if ( (pWriteMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(msgIdx) == 0) )
    #else
    if ( (pWriteMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(msgIdx) == 0) )
    #endif
    {
        PlmtCtrl_TrasferOne(pWriteMsg);
        pWriteMsg->xferEntry.ioWt.noXfer = FALSE;
    }

    Debug_Log(cLogRMW, cLogDebug, ("[RMW ]NAND %8s(%x) on PBA(%x) to BUFADR|%x\n", laaStr[laaType], laa, pba4B, BUF_ADR));
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void RMWrite_ProcReadReqError(FioReq_t* pReq)
{
    MsgRW_t     *pWriteMsg = (MsgRW_t *)(pReq->pMsgHost);
    uint32_t     msgIdx    = pReq->sq.msgIdx;
    uint32_t     laaType   = pReq->sq.laaType;
    uint32_t     laa;
    uint32_t     pba4B     = RMW_MGR_PBA(msgIdx, laaType);     

    if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
    {
        uint32_t nb = RMWrite_TrimCalculateNb(pWriteMsg);
        laa = RMW_MGR_TRIMLAA(msgIdx, laaType, nb);
    }
    else
    {
        laa = RMW_MGR_LAA(msgIdx, laaType);
    }
    ASSERT(GET_MSG_IDX_FROM_PTR(pWriteMsg) == msgIdx);

    //Tracelog
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRMWErrInfo_t TraceLogRMWErrInfo = {0};

    TraceLogRMWErrInfo.laa     = laa;
    TraceLogRMWErrInfo.paa     = pReq->sq.paaAddr;
    TraceLogRMWErrInfo.laaType = laaType;
    TraceLogRMWErrInfo.status  = pReq->reqHdr.status;

    TRACELOG_RECORD_INFO(cTrReadModifyWriteError, &TraceLogRMWErrInfo, sizeof(TraceLogRMWErrInfo_t));
    #endif

    #if (RAID_FEATURE_ENABLE)
    #if (UNC_TABLE_ENABLE)
    if(UNCT_CHECK_DO_INSERT(0,
                            pWriteMsg->xferEntry.laa,
                            pWriteMsg->xferEntry.totalNlb,
                            0, 
                            pWriteMsg->xferEntry.nsId, 
                            pWriteMsg->xferEntry.dataFormat, 
                            UNCT_NDTP_RMW
                            ) == UNCT_NO_ERROR);
        else
        {
            //TODO Error handle for Resitering UNC Table
        }
    #endif
    RMW_MGR_STS(msgIdx, laaType) = RMW_NO_4k_DATA;
    RMWrite_Get4k(msgIdx, laaType);
    #else
    if (RMW_MGR_ECT(msgIdx)-- == 0)
    {
        Debug_Log(cLogRMW, cLogError, ("[RMW ]NAND %8s(%x) on PBA(%x) DIE(%x) FAIL!!!, No Data\n", laaStr[laaType], laa, pReq->sq.paaAddr, pReq->reqHdr.die));
        RMW_MGR_STS(msgIdx, laaType) = RMW_NO_4k_DATA;
        RMWrite_Get4k(msgIdx, laaType);
        #if (UNC_TABLE_ENABLE)
        if(UNCT_CHECK_DO_INSERT(0,
                                pWriteMsg->xferEntry.laa,
                                pWriteMsg->xferEntry.totalNlb,
                                0, 
                                pWriteMsg->xferEntry.nsId, 
                                pWriteMsg->xferEntry.dataFormat, 
                                UNCT_NDTP_RMW
                                ) == UNCT_NO_ERROR);
        else
        {
            //TODO Error handle for Resitering UNC Table
        }
        #endif
    }
    else if (pReq->reqHdr.status & FIO_S_BLANK_ERR)
    {
        Debug_Log(cLogRMW, cLogError, ("[RMW ]NAND %8s(%x) on PBA(%x) DIE(%x) Empty!!!, Retry\n", laaStr[laaType], laa, pReq->sq.paaAddr, pReq->reqHdr.die));
        RMW_MGR_STS(msgIdx, laaType) = RMW_READING_4k_ON_NAND;
        uint32_t waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);
    }
    else
    {
        Debug_Log(cLogRMW, cLogError, ("[RMW ]NAND %8s(%x) on PBA(%x) DIE(%x) FAIL!!!, Retry\n", laaStr[laaType], laa, pReq->sq.paaAddr, pReq->reqHdr.die));
        RMW_MGR_STS(msgIdx, laaType) = RMW_CHECK_FTL;
        RMWrite_Get4k(msgIdx, laaType);
    }
    #endif
}

RMW_sts RMWrite_Get4k(uint32_t msgIdx, RMW_laa laaType)
{
    MsgRW_t* pWriteMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(msgIdx);
    uint32_t stream    = RMW_MGR_STRM(msgIdx, laaType);
    uint64_t BUF_ADR   = RMW_MGR_BUF(msgIdx, laaType, stream);
    RMW_sts  status    = RMW_MGR_STS(msgIdx, laaType);
    uint32_t laa;
    FtlFragPba4B_t* pPba = NULL;
    bool noData = FALSE;

    ASSERT(laaType < cntLaa);

    if (pWriteMsg->xferEntry.nb == 1)
    {
        ASSERT((pWriteMsg->xferEntry.ioWt.sLaaofst + pWriteMsg->xferEntry.ioWt.eLaaofst) != 0);
    }
    else if (laaType == startLaa)
    {
        ASSERT(pWriteMsg->xferEntry.ioWt.sLaaofst != 0);
    }
    else
    {
        ASSERT(pWriteMsg->xferEntry.ioWt.eLaaofst != 0);
    }
    if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
    {
        uint32_t nb = RMWrite_TrimCalculateNb(pWriteMsg);
        laa = RMW_MGR_TRIMLAA(msgIdx, laaType, nb);
    }
    else
    {
        laa = RMW_MGR_LAA(msgIdx, laaType);
    }
    while (status != RMW_STS_END)
    {
        // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] %s sts|%d @\n", laaStr[laaType], RMW_MGR_STS(msgIdx, laaType)));

        switch (RMW_MGR_STS(msgIdx, laaType))
        {
            case RMW_CHECK_FTL:
                    status = RMWrite_CheckFTL(msgIdx, laaType, laa);
                break;
            case RMW_CHECKING_FTL:
                return RMW_MGR_STS(msgIdx, laaType);
            case RMW_CHECK_FTL_DONE:
                    pPba = (FtlFragPba4B_t *)&RMW_MGR_PBA(msgIdx, laaType);
                    // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Read %s FTL Done\n"
                    //                                "\tlaa|%x --> pba|%x       wl|%d plane|%d block|%d\n"
                    //                                "\t ch|%d    clst|%d pageType|%d    ce|%d   lun|%d\n",
                    //                                 laaStr[laaType],
                    //                                 laa,      pPba->all32, pPba->b.wl,       pPba->b.plane, pPba->b.block,
                    //                                 pPba->b.ch, pPba->b.clst,  pPba->b.pageType, pPba->b.ce,    pPba->b.lun
                    //                               )
                    // );

                    // if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d TAAD Pba|%X\n", msgIdx, laaType, pPba->all32));

                    if (pPba->all32 > FTL_UNC_MIN)
                    {
                        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] No Data\n"));
                        RMW_MGR_STS(msgIdx, laaType) = RMW_NO_4k_DATA;
                        noData = TRUE;
                        status = RMW_NO_4k_DATA;
                    }
                    else
                    {
                    #if(RMW_HOLD_BUFF_ENABLE)
                        RMW_MGR_STS(msgIdx, laaType) = RMW_CHECK_4k_ON_HOLD_BUFFER;

                        bool     waitDma = pWriteMsg->xferEntry.ioWt.waitDma;

                        pWriteMsg->xferEntry.ioWt.pendIngBmp |= (1 << laaType);

                        if (waitDma == FALSE)
                        {
                            pWriteMsg->xferEntry.ioWt.waitDma = TRUE;
                            #if (TRIM_UNALIGN_ENABLE == TRUE)
                            if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                            {
                                if (pWriteMsg->wr.wdrCnt == pWriteMsg->xferEntry.ioWt.trimdiv)
                                {
                                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d Push DAMC 000\n", msgIdx, laaType));
                                    BufferMsg_PushTail(BMSG_POOL_WAIT_DAMC, (BufferMsg_t*)pWriteMsg);
                                }
                            }
                            else if (pWriteMsg->wr.srvdLaaCnt >= pWriteMsg->xferEntry.nb) // Push to wait dmac pool when all laa buffer allocated.
                            #else
                            if (pWriteMsg->wr.srvdLaaCnt >= pWriteMsg->xferEntry.nb) // Push to wait dmac pool when all laa buffer allocated.
                            #endif
                            {
                                BufferMsg_PushTail(BMSG_POOL_WAIT_DAMC, (BufferMsg_t*)pWriteMsg);
                            }
                        }

                        status = RMW_STS_END;
                    #else
                        RMW_MGR_STS(msgIdx, laaType) = RMW_READ_4k_ON_NAND;
                        status = RMW_MGR_STS(msgIdx, laaType);
                    #endif
                    }
                break;
            case RMW_CHECK_4k_ON_HOLD_BUFFER:
                    status = RMWrite_CheckHoldBuf(msgIdx, laaType, laa, BUF_ADR);

                    if (status == RMW_STS_PENDING)
                    {
                        ASSERT(0);

                        bool     waitDma = pWriteMsg->xferEntry.ioWt.waitDma;

                        pWriteMsg->xferEntry.ioWt.pendIngBmp |= (1 << laaType);

                        if (waitDma == FALSE)
                        {
                            pWriteMsg->xferEntry.ioWt.waitDma = TRUE;
                            #if (TRIM_UNALIGN_ENABLE == TRUE)
                            if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                            {
                                if (pWriteMsg->wr.wdrCnt == pWriteMsg->xferEntry.ioWt.trimdiv)
                                {
                                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d Push DAMC 111\n", msgIdx, laaType));
                                    BufferMsg_PushTail(BMSG_POOL_WAIT_DAMC, (BufferMsg_t*)pWriteMsg);
                                }
                            }
                            else if (pWriteMsg->wr.srvdLaaCnt >= pWriteMsg->xferEntry.nb) // Push to wait dmac pool when all laa buffer allocated.
                            #else
                            if (pWriteMsg->wr.srvdLaaCnt >= pWriteMsg->xferEntry.nb) // Push to wait dmac pool when all laa buffer allocated.
                            #endif
                            {
                                BufferMsg_PushTail(BMSG_POOL_WAIT_DAMC, (BufferMsg_t*)pWriteMsg);
                            }
                        }

                        return RMW_STS_PENDING;
                    }
                    #if (TRIM_UNALIGN_ENABLE == TRUE)
                    else if ((status == RMW_STS_END) && (pWriteMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(msgIdx) == 0) && (pWriteMsg->xferEntry.opCode != cBufferOpTrimUnalign))
                    #else
                    else if ((status == RMW_STS_END) && (pWriteMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(msgIdx) == 0))
                    #endif
                    {
                        PlmtCtrl_TrasferOne(pWriteMsg);
                        pWriteMsg->xferEntry.ioWt.noXfer = FALSE;
                    }
                break;
            case RMW_READ_4k_ON_NAND:
                    status = RMWrite_NandRead(msgIdx, laaType, laa, BUF_ADR);
                break;
            case RMW_READING_4k_ON_NAND:
                return RMW_MGR_STS(msgIdx, laaType);
            case RMW_NO_4k_DATA:
                    // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] Empty Data\n"));
                    // SI_FILL_PATTERN(BUF_ADR, 4 * KBYTE, 0);
                    for (uint32_t idx = 0; idx < DeviceDataFormat_GetAuRatio(pWriteMsg->xferEntry.dataFormat); idx++)
                    {
                        MEM_COPY((uint64_t*)(BUF_ADR + (idx * CACHE_LBAFMT_SIZE(pWriteMsg->xferEntry.dataFormat))), smZeroBufAddr[pWriteMsg->xferEntry.nsId], CACHE_LBAFMT_SIZE(pWriteMsg->xferEntry.dataFormat));
                    }

                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d JXF\n", msgIdx, laaType));
                    status = RMW_MGR_STS(msgIdx, laaType) = RMW_STS_END;
                    CLR_RMW_MGR_BMP(msgIdx, laaType);
                    #if (UNC_TABLE_ENABLE)
                    if(UNCT_CHECK_DO_SEARCH(0, pWriteMsg->xferEntry.totalNlb, 0, pWriteMsg->xferEntry.laa, pWriteMsg->xferEntry.nsId, pWriteMsg->xferEntry.dataFormat, UNCT_NDTP_RMW))
                    {
                        noData = TRUE;
                    }
                    #endif
                    #if (TRIM_UNALIGN_ENABLE == TRUE)
                    if (pWriteMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                    {
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d RMW_NO_4k_DATA\n", msgIdx, laaType));
                        RMWrite_TrimClrWbuff(msgIdx, laaType, pWriteMsg, TRUE);
                        if ((pWriteMsg->xferEntry.ioWt.pendIngBmp == 0) && (CHK_RMW_MGR_BMP(msgIdx) == 0))
                        {
                            if ((noData) && (pWriteMsg->xferEntry.ioWt.noXfer))
                            {
                                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d update 44\n", msgIdx, laaType));
                                Buffer_TrimPushL2pUpdate(pWriteMsg);
                            }
                            else
                            {
                                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d set free\n", msgIdx, laaType));
                                pWriteMsg->xferEntry.ioWt.trimFree = TRUE;
                            }
                        }
                    }
                    else if ((noData == TRUE) && (CHK_RMW_MGR_BMP(msgIdx) == 0) && (pWriteMsg->xferEntry.ioWt.noXfer))
                    #else
                    if ((noData == TRUE) && (CHK_RMW_MGR_BMP(msgIdx) == 0) && (pWriteMsg->xferEntry.ioWt.noXfer))
                    #endif
                    {
                        PlmtCtrl_TrasferOne(pWriteMsg);
                        pWriteMsg->xferEntry.ioWt.noXfer = FALSE;
                    }
                break;
        }
    }
    return RMW_MGR_STS(msgIdx, laaType);
}

#if (TRIM_UNALIGN_ENABLE == TRUE)
void RMWrite_TrimClrWbuff(uint32_t msgIdx, uint32_t laaType, MsgRW_t* pWriteMsg, uint32_t nodata)
{
    uint32_t stream  = RMW_MGR_STRM(msgIdx, laaType);
    uint64_t BUF_ADR = RMW_MGR_BUF(msgIdx, laaType, stream);
    uint64_t dstAddr = BUF_ADR;
    uint32_t shift   = 3;
    uint32_t maxCnt  = (1 << shift);
    uint32_t lbasize = (gStreamSsdSize[stream] >> shift);
    uint32_t clrcnt = 0;
    if (nodata)
    {
        clrcnt = maxCnt;
    }
    else if (pWriteMsg->xferEntry.nb == 1)
    {
        clrcnt  =  (maxCnt - pWriteMsg->xferEntry.ioWt.eLaaofst- pWriteMsg->xferEntry.ioWt.sLaaofst);
        dstAddr += (lbasize * pWriteMsg->xferEntry.ioWt.sLaaofst);
    }
    else if (laaType == startLaa)
    {
        clrcnt  = (maxCnt - pWriteMsg->xferEntry.ioWt.sLaaofst);
        dstAddr += (lbasize * pWriteMsg->xferEntry.ioWt.sLaaofst);
    }
    else if (laaType == endLaa)
    {
        clrcnt  = (maxCnt - pWriteMsg->xferEntry.ioWt.eLaaofst);
    }
    // D_PRINTF("[TRIM][CLR] M.T|%3d.%d s.e|%d.%d nsId|%d lbaf|%d lbasize|%d zerobufIdx|%x clrcnt|%d\n"
    //     , msgIdx, laaType, pWriteMsg->xferEntry.ioWt.sLaaofst, pWriteMsg->xferEntry.ioWt.eLaaofst
    //     , pWriteMsg->xferEntry.nsId, pWriteMsg->xferEntry.dataFormat, lbasize
    //     , ((pWriteMsg->xferEntry.nsId * cMaxNumberOfDeviceDataFormats) + pWriteMsg->xferEntry.dataFormat), clrcnt);
    for (uint32_t idx = 0; idx < clrcnt; idx ++)
    {
        MEM_COPY((void*)dstAddr, (smZeroBufAddr[pWriteMsg->xferEntry.nsId]), lbasize);
        // Debug_DumpMemU32((uint32_t)dstAddr, lbasize); // dump mda all data
        // D_PRINTF("===========idx|%d dst|%X%X\n", idx, U64_TO_U32_H(dstAddr), U64_TO_U32_L(dstAddr));
        dstAddr += lbasize;
    }
}

uint32_t RMWrite_TrimCalculateNb(MsgRW_t *pMsg)
{
    FioTrimFmt_t*   data;
    data  = (FioTrimFmt_t*)((uint32_t)NvmeCmd_GetTrimBufferPointer(pMsg->xferEntry.hostCmdId));
    uint64_t lbaStart   = data[pMsg->wr.srvdLaaCnt].lbaStart;
    uint64_t lbaLen     = data[pMsg->wr.srvdLaaCnt].lbaLen;
    uint32_t laaStart   = (uint32_t)(lbaStart >> 3);
    uint32_t nb         = ((lbaStart + lbaLen + 7) >> 3) - laaStart;
    return nb;
}
#endif

DRAM_CODE void RMWrite_DumpInfo(void)
{
    for (uint16_t msgIdx = 0; msgIdx < NUMBER_OF_HW_IO_CMD; msgIdx++)
    {
        MsgRW_t* pWriteMsg = (MsgRW_t* )GET_MSG_PTR_FROM_IDX(msgIdx);
        for(RMW_laa laaType = startLaa; laaType < cntLaa; laaType++)
        {
            uint32_t stream = RMW_MGR_STRM(msgIdx, laaType);

            Debug_Log(cLogRMW, cLogError, ("[RMW ] [%03d-%8s] LAA.PBA.IDX.OFST.STRM.BUF.STS.BMP [%x.%x.%d.%x.%x.(%x.%x).%x.%x]\n",
                msgIdx, laaStr[laaType]         ,
                RMW_MGR_LAA(msgIdx, laaType)    ,
                RMW_MGR_PBA(msgIdx, laaType)    ,
                RMW_MGR_BUFFIDX(msgIdx, laaType),
                RMW_MGR_BUFOFST(msgIdx, laaType),
                stream,
                U64_TO_U32_H(RMW_MGR_BUF(msgIdx, laaType, stream))    ,
                U64_TO_U32_L(RMW_MGR_BUF(msgIdx, laaType, stream))    ,
                RMW_MGR_STS(msgIdx, laaType),
                RMW_MGR_BMP(msgIdx) ));
        }
    }
}
//-----------------------------------------------------------------------------
/**
    RMWrite Check Wl is the same or not

    The same WL     : Decrease all wdr buffidx infRCnt, and redo write

    Not the same WL : do nothing
**/
//-----------------------------------------------------------------------------
DRAM_CODE void RMWrite_CheckAllocWL(FioReq_t* pReq)
{
    //check same wl?
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    uint32_t msgIdx     = pReq->sq.msgIdx;
    uint32_t laaType    = pReq->sq.laaType;
    uint32_t buffidx    = RMW_MGR_BUFFIDX(msgIdx, laaType);
    uint32_t pbaXor     = pReq->sq.paaAddr;
    uint32_t sru        = ((FtlFragPba4B_t*)&pbaXor)->b.block;
    uint32_t wl         = ((FtlFragPba4B_t*)&pbaXor)->b.wl;
    uint32_t paaL    = sru | ((wl * (gNfInfo.numProgUnit)) << RU_BITS);
    RMW_MGR_STS(msgIdx, laaType)  = RMW_READ_ERR_4k_ON_NAND;
    Debug_Log(cLogRMW, cLogInfo, ("[RMW] R Error M.T|%3d.%d CID|%3d Op|%2d SRU.WL R|%4X.%X errPU|%d wdr.flush|%d.%d buf[%d][%d][%d][%d] Get R error\n"
        , msgIdx, laaType, pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->xferEntry.opCode, sru, wl
        , pReq->reqHdr.die, pHcmdMsg->xferEntry.ioWt.rmwdrop, pHcmdMsg->wr.wdrCnt, pHcmdMsg->wr.flushBmp
        , pHcmdMsg->wr.bufIdx[0], pHcmdMsg->wr.bufIdx[1], pHcmdMsg->wr.bufIdx[2], pHcmdMsg->wr.bufIdx[3]));
    if (pHcmdMsg->xferEntry.ioWt.rmwdrop == FALSE)
    {
        uint32_t idx = 0;
        while (idx < pHcmdMsg->wr.wdrCnt)
        {
            buffidx = pHcmdMsg->wr.bufIdx[idx];
            if (gBuffEntry[buffidx].paaL == paaL)
            {
                pHcmdMsg->xferEntry.ioWt.rmwdrop = TRUE;//same wl , drop this rmw redo write
                Debug_Log(cLogRMW, cLogInfo, ("[RMW] R Error M.T|%3d.%d CID|%3d buf[%d]=%3d SRU.WL A|%4X.%X Op|%2d Hit Same WL\n", msgIdx, laaType, pHcmdMsg->xferEntry.hostCmdId, idx, buffidx, gBuffEntry[buffidx].paaL & (BIT(RU_BITS) - 1), (gBuffEntry[buffidx].paaL >> RU_BITS)/3, pHcmdMsg->xferEntry.opCode));
                break;
            }
            idx ++;
        }
    }
}

DRAM_CODE bool RMWrite_CheckOtherLaa(FioReq_t* pReq, uint32_t msgIdx, uint32_t laaType)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    uint32_t chklaaType = (laaType == startLaa) ? endLaa : startLaa;
    uint32_t sts = RMW_MGR_STS(msgIdx, chklaaType);
    uint32_t totcnt;
    uint32_t ofst;
    Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d ChkT|%d sts|%d\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, chklaaType, sts));
    if ((sts == RMW_STS_END) || (sts == RMW_READ_ERR_4k_ON_NAND))//Other Laa read done (Pass or Fail)
    {
        uint32_t wdr = 0, normal = TRUE, bufIdx, wcnt;

        if (laaType == startLaa)
        {
            ofst = RMW_MGR_BUFOFST(msgIdx, startLaa);
        }
        else if (pHcmdMsg->xferEntry.ioWt.sLaaofst)
        {
            ofst = RMW_MGR_BUFOFST(msgIdx, startLaa);
        }
        else
        {
            ofst = RMW_MGR_BUFOFST(msgIdx, endLaa);
            normal = FALSE;//Need "reverse" decrease vac
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        if (pHcmdMsg->xferEntry.opCode == cBufferOpTrimUnalign)
        {
            totcnt = pHcmdMsg->xferEntry.ioWt.trimdiv;
            for (uint32_t idx = 0; idx < totcnt; idx++)
            {
                bufIdx = pHcmdMsg->wr.bufIdx[idx];
                if (bufIdx)
                {
                    //decrease vac
                    PlmtCtrl_UpdateVac((gBuffEntry[bufIdx].paaL & RU_MASK), 0, wcnt);
                    Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d tt|%d idx.wdr|%d.%d dec SRU|%4X vac|%d --\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, pHcmdMsg->xferEntry.totalNlb, wdr, pHcmdMsg->wr.wdrCnt, (gBuffEntry[bufIdx].paaL & RU_MASK), wcnt));
                }
                else
                {
                    ASSERT(0);
                }
            }
        }
        else
		#endif
        {
            totcnt = pHcmdMsg->xferEntry.totalNlb;
            if (normal)
            {
                while(totcnt)
                {
                    wcnt   = MIN((MAX_AU_CNT_PER_WL - ofst), totcnt);
                    bufIdx = pHcmdMsg->wr.bufIdx[wdr];
                    if (bufIdx)
                    {
                        //decrease vac
                        PlmtCtrl_UpdateVac((gBuffEntry[bufIdx].paaL & RU_MASK), 0, wcnt);
                        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d tt|%d idx.wdr|%d.%d dec SRU|%4X vac|%d --\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, pHcmdMsg->xferEntry.totalNlb, wdr, pHcmdMsg->wr.wdrCnt, (gBuffEntry[bufIdx].paaL & RU_MASK), wcnt));
                    }
                    else
                    {
                        ASSERT(0);
                    }

                    if (++wdr == pHcmdMsg->wr.wdrCnt)
                    {
                        break;
                    }
                    if (ofst + wcnt == MAX_AU_CNT_PER_WL)
                    {
                        ofst = 0;
                    }
                    else
                    {
                        ofst += wcnt;
                    }
                    totcnt -= wcnt;
                }
            }
            else
            {
                wdr  = pHcmdMsg->wr.wdrCnt - 1;//max -> 0
                wcnt = ofst + 1;
                while(totcnt)
                {
                    wcnt   = MIN(wcnt, totcnt);
                    bufIdx = pHcmdMsg->wr.bufIdx[wdr];
                    if (bufIdx)
                    {
                        //decrease vac
                        PlmtCtrl_UpdateVac((gBuffEntry[bufIdx].paaL & RU_MASK), 0, wcnt);
                        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d tt|%d idx.wdr|%d.%d dec SRU|%4X vac|%d --RV\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, pHcmdMsg->xferEntry.totalNlb, wdr, pHcmdMsg->wr.wdrCnt, (gBuffEntry[bufIdx].paaL & RU_MASK), wcnt));
                    }
                    else
                    {
                        ASSERT(0);
                    }
                    if (wdr == 0)
                    {
                        break;
                    }
                    wdr --;
                    totcnt -= wcnt;
                    wcnt = MAX_AU_CNT_PER_WL;
                }
            }
        }

        if (sts == RMW_READ_ERR_4k_ON_NAND)//Other Laa Read Fail
        {
            //Search specific pReq
            FioReq_t* pRMWReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
            while (pRMWReq)
            {
                if ((pRMWReq->sq.msgIdx == pReq->sq.msgIdx) && (pRMWReq->sq.laaType == chklaaType))
                {
                    FIO_PopReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                    FIO_PushReq(FIO_REQ_POOL_FREE, pRMWReq);
                    Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] Get Other pReq to free\n", pHcmdMsg->xferEntry.hostCmdId));
                    break;
                }
                pRMWReq = pRMWReq->next;
            }
            if (pRMWReq == NULL)
            {
                Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] not Get Other pReq XXX\n", pHcmdMsg->xferEntry.hostCmdId));
                ASSERT(0);
            }
            //clr other Laa RMW info
            CLR_RMW_MGR_BMP(msgIdx, chklaaType);
            RMW_MGR_STS(msgIdx, chklaaType) = RMW_STS_END;
        }
        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] CLR RMW info\n", pHcmdMsg->xferEntry.hostCmdId));
        return FALSE;
    }
    else //Other Laa is reading
    {
        return TRUE;
    }
}
//-----------------------------------------------------------------------------
/**
    RMWrite CheckOpenWL

    The same WL(Drop): Check flushBmp ->
                       Decrease vac (total = 1) ->
                       Check other Laa ->
                           1.Other Laa is Reading... -> Wait
                           2.Other Laa is Read Pass  -> Decrease vac
                           3.Other Laa is Read Fail  -> Decrease vac -> Pop RMW Other Laa req and free
                       Clear RMW info ->
                       Close WL -> Redo write cmd.
    Not the same WL  : Close WL -> Process Raid Recovery.
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool RMWrite_CheckOpenWL(FioReq_t* pReq)
{
    tBMSG_CMD_STATUS cmdStatus;
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    IpcCloseWL_t    closeWL = {0};
    uint32_t pbaXor  = pReq->sq.paaAddr;
    uint32_t sru     = ((FtlFragPba4B_t*)&pbaXor)->b.block;
    uint32_t wl      = ((FtlFragPba4B_t*)&pbaXor)->b.wl;
    uint32_t paaL    = sru | ((wl * (gNfInfo.numProgUnit)) << RU_BITS);
    uint32_t msgIdx  = pReq->sq.msgIdx;
    uint32_t laaType = pReq->sq.laaType;
    uint32_t bufIdx  = RMW_MGR_BUFFIDX(msgIdx, laaType);
    uint32_t ofst    = RMW_MGR_BUFOFST(msgIdx, laaType);
    uint32_t totcnt  = pHcmdMsg->xferEntry.nb;
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    if (pHcmdMsg->xferEntry.opCode == cBufferOpTrimUnalign)
    {
        if (pHcmdMsg->xferEntry.ioWt.trimdiv != pHcmdMsg->wr.wdrCnt)
        {
            return TRUE;
        }
    }
    else if (pHcmdMsg->xferEntry.totalNlb != pHcmdMsg->wr.srvdLaaCnt)
    #else
    if (pHcmdMsg->xferEntry.totalNlb != pHcmdMsg->wr.srvdLaaCnt)
    #endif
    {
        return TRUE;
    }
    if (pHcmdMsg->wr.dmaCnt != 0)
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d Hit dma return\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType));
        return TRUE;
    }
    if (pHcmdMsg->xferEntry.ioWt.noXfer == FALSE)
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d noxfer return\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType));
        return TRUE;
    }
    else if (pHcmdMsg->xferEntry.ioWt.waitDma)
    {
        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d wdma\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType));
    }


    if (pHcmdMsg->xferEntry.ioWt.rmwdrop == TRUE)
    {
        if (RMW_MGR_STS(msgIdx, laaType) != RMW_STS_END)
        {
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            if (pHcmdMsg->xferEntry.opCode == cBufferOpTrimUnalign)
            {
                if (pHcmdMsg->xferEntry.ioWt.trimdiv == 1)
                {
                    //decrease vac
                    PlmtCtrl_UpdateVac((gBuffEntry[bufIdx].paaL & RU_MASK), 0, 1);
                    Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d dec SRU|%4X vac|%d --4K\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, (gBuffEntry[bufIdx].paaL & RU_MASK), 1));
                }
                else if (RMWrite_CheckOtherLaa(pReq, msgIdx, laaType) == TRUE)
                {
                    return TRUE;
                }
            }
            #endif
            Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d flush|%x Check Start...\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, pHcmdMsg->wr.flushBmp));
            if (pHcmdMsg->xferEntry.totalNlb == 1)
            {
                //decrease vac
                PlmtCtrl_UpdateVac((gBuffEntry[bufIdx].paaL & RU_MASK), 0, 1);
                Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d dec SRU|%4X vac|%d --4K\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType, (gBuffEntry[bufIdx].paaL & RU_MASK), 1));
            }
            else if (RMWrite_CheckOtherLaa(pReq, msgIdx, laaType) == TRUE)
            {
                return TRUE;
            }
            for (uint8_t idx = 0; idx < pHcmdMsg->wr.wdrCnt; idx++)
            {
                uint32_t bufIdx = pHcmdMsg->wr.bufIdx[idx];
                if (gWrBufInfo[bufIdx].infRCnt == 0)
                {
                    Debug_Log(cLogRMW, cLogWarning, ("[RMW] R Error M.T|%3d.%d CID|%3d SRU|%4X WL|%X errPU|%d idx.wdr|%d.%d inf[%3d]= %d 4444XXX \n", msgIdx, laaType, pHcmdMsg->xferEntry.hostCmdId, sru, wl, pReq->reqHdr.die, idx, pHcmdMsg->wr.wdrCnt, bufIdx, gWrBufInfo[bufIdx].infRCnt));
                    ASSERT(0);
                }
                gWrBufInfo[bufIdx].infRCnt--;
            }
            CLR_RMW_MGR_BMP(msgIdx, laaType);
            RMW_MGR_STS(msgIdx, laaType)  = RMW_STS_END;
            Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] M.T|%3d.%d CLR RMW info\n", pHcmdMsg->xferEntry.hostCmdId, msgIdx, laaType));
        }
        //Check flushBmp
        while (pHcmdMsg->wr.flushBmp)
        {
            uint32_t idx = GET_FIRST_ACT_BIT_FROM_BMP(pHcmdMsg->wr.flushBmp);
            bufIdx = pHcmdMsg->wr.bufIdx[idx];
            if (gWrBufInfo[bufIdx].infRCnt == 0)
            {
                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT) return TRUE;
                BuffEntry_t   entry = gBuffEntry[bufIdx];
                PaaL_t        paaLF;
                paaLF.ru     = entry.paaL & (BIT(RU_BITS) - 1);
                paaLF.page   = entry.paaL >> RU_BITS;
                Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: Flush buf|%d\n", bufIdx));
                Buffer_ProcForceFlush(paaLF, entry.puIdx, bufIdx, pHcmdMsg->xferEntry.ioWt.stream);
                BIT_CLR(pHcmdMsg->wr.flushBmp, BIT(idx));
            }
            else
            {
                FioReq_t* pRMWReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
                D_PRINTF("FlushBmp wait inf SRU|0x%4X wl|%d buff|%d infRCnt|%d cnt|%d nnnnn \n", sru, wl, bufIdx, gWrBufInfo[bufIdx].infRCnt, gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY]);
                FIO_PopReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                return TRUE;
            }
        }
    }
    else
    {
        if (pHcmdMsg->xferEntry.totalNlb != 1)
        {
            uint32_t chklaaType;// = (laaType == startLaa) ? endLaa : startLaa;
            uint32_t chk = FALSE;
            if (laaType == startLaa)
            {
                chklaaType = endLaa;
                if (pHcmdMsg->xferEntry.ioWt.eLaaofst) chk = TRUE;
            }
            else
            {
                chklaaType = startLaa;
                if (pHcmdMsg->xferEntry.ioWt.sLaaofst) chk = TRUE;
            }
            if (chk)
            {
                uint32_t sts = RMW_MGR_STS(msgIdx, chklaaType);
                if ((sts != RMW_STS_END) && (sts != RMW_READ_ERR_4k_ON_NAND))//Other Laa read done (Pass or Fail)
                {
                    return TRUE;
                }
            }
        }
    }

    //Close WL
    closeWL.dw = (uint32_t)((cBufferOpCloseWL) | ((sru << OP_IPCBITS) | (wl << OTHER_SHIFT) | (3 << (OTHER_SHIFT + WL_IPCBITS))));
    cmdStatus = PlmtCtrl_CloseOpenWL((IpcCloseWL_t*)&closeWL);
    if (cmdStatus != BMSG_CMD_FREE)
    {
        return TRUE;
    }

    if (pHcmdMsg->xferEntry.ioWt.rmwdrop == TRUE)
    {
        //Redo write cmd
        pHcmdMsg->wr.wdrCnt     = 0;
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        if (pHcmdMsg->xferEntry.opCode != cBufferOpTrimUnalign)
        {
            pHcmdMsg->wr.srvdLaaCnt = 0;
        }
        #else
        pHcmdMsg->wr.srvdLaaCnt = 0;
        #endif
        pHcmdMsg->wr.flushBmp   = 0;
        pHcmdMsg->xferEntry.ioWt.noXfer  = FALSE;
        pHcmdMsg->xferEntry.ioWt.rmwdrop = FALSE;
        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pHcmdMsg);

        FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Same WL: CID[%3d] Clr Done and Redo write...End\n", pHcmdMsg->xferEntry.hostCmdId));
        return TRUE;
    }
    Debug_Log(cLogRMW, cLogDebug, ("[RAID] RMW Diff WL: CID|%3d A:ru.wl|%4X.%X R:ru.wl|%4X.%X Raid recovery Start...\n", pHcmdMsg->xferEntry.hostCmdId, gBuffEntry[bufIdx].paaL & (BIT(RU_BITS) - 1), (gBuffEntry[bufIdx].paaL >> RU_BITS) / (gNfInfo.numProgUnit), sru, wl));
    return FALSE;
}
#endif