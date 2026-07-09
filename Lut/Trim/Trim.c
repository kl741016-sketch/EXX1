/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//
//! @file
//! @brief reclaimUnit Manager code
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

#include "Ftl.h"
#include "LutMain.h"
#include "Trim.h"
#include "SharedVarsSoc.h"
#include "SsLog.h"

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
#if (!CHK_FW_TYPE(FW_AGING))
void Trim_LookupRoot(MsgTrim_t *pMsg, uint32_t unc, uint32_t nsId, uint32_t laa, uint32_t cnt, uint32_t rand4K);
uint32_t Trim_AddTrimTable(uint32_t nsId, uint32_t laa, uint32_t unc);
void Trim_ClearL2P(MsgTrim_t *pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint32_t len, uint32_t unc);
void Trim_ClearPba(MsgTrim_t *pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint8_t unc, uint32_t rand4K);
uint32_t Trim_SetFragment(uint32_t fragId, uint32_t nsId, uint32_t laa);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//__align(4)
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
static void Trim_AddReqCnt(MsgTrim_t *pMsg)
{
    pMsg->xferEntry.reqCnt++;
}

void Trim_MinusReqCnt(MsgTrim_t *pMsg)
{
    pMsg->xferEntry.reqCnt--;
}

void Trim_SetListTaa(MsgTrim_t *pMsg, TrimInfo_t *trimInfo, uint32_t fragEntry, uint32_t writeLen, uint32_t opCode)
{
    FtlTaaInfo_t info = {0};
    FtlCMD_t cmd = {0};
    uint64_t taaAddr;
    uint64_t readAddr;
    uint64_t writeAddr;
    uint32_t offset;
    uint8_t  logType;

    cmd.opCode = opCode;
    cmd.taaIdx = Lut_PopQueue(cLcqTaaIndex);
    cmd.unc    = trimInfo->unc;
    offset     = (cmd.taaIdx * FTL_FLUSH_PAGE);

    taaAddr    = FTL_PBA_ADDR(trimInfo->fragId, fragEntry);
    readAddr   = (uint64_t)&gFtlReadPba[offset];
    writeAddr  = (trimInfo->unc)? (uint64_t)gUnc : (uint64_t)gUnmap;
    writeAddr  = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr(writeAddr));

    if (cmd.opCode == cLut_UpdateTrimListVac)
    {
        Trim_AddReqCnt(pMsg);
        info.msgIdx = FTL_MSG2OFST(pMsg);
    }
    info.trimEsn    = trimInfo->trimEsn;//smMaxEsn;
    info.nsId       = trimInfo->nsId;
    info.cnt        = writeLen;
    info.fragId     = trimInfo->fragId;
    info.fragEntry  = fragEntry;

    MEM_COPY(&gFtlTaaInfo[cmd.taaIdx].trimEsn, &info.trimEsn, sizeof(FtlTaaInfo_t));

    //if (cmd.opCode != cLut_UpdateBgTrimVac)

    if(!gFtlMsbEnable)
    {
        logType = (cmd.unc)? FTL_LOG_TYPE_UNC : FTL_LOG_TYPE_TRIM;
        FTL_UPDATE_TRIM_LOG(trimInfo->fragId, logType, fragEntry,writeLen);
        //FTL_UPDATE_4T8T_LOG(trimInfo->fragId, logType, fragEntry,writeLen , 0);
    }
    //---------------------------------------------------
    // send TAA.
    FTL_IssueTaaList(cTaaListExchange, cmd.all16, writeLen, taaAddr, readAddr, writeAddr);
    gTaaCnt--;
    //---------------------------------------------------
}
#if 0
ATTR_ALWAYS_INLINE void Trim_LookupRoot(MsgTrim_t *pMsg, uint32_t unc, uint32_t nsId, uint32_t laa, uint32_t cnt, uint32_t rand4K) // message need to check.
{
    TaaSqEntry_t* pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    FtlCMD_t cmd={0};
    FtlTaaInfo_t info = {0};
    uint64_t taaAddr;
    uint32_t rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);

    taaAddr = (uint64_t)&gFtlTable[rootEntry];
    cmd.opCode = cLut_TrimRoot;
    cmd.rand4K = rand4K;
    cmd.unc = unc;

    if (rand4K)
    {
        cmd.taaIdx = FTL_MSG2OFST(pMsg);
    }
    else
    {
        cmd.taaIdx = Lut_PopQueue(cLcqTaaIndex);

        info.nsId = nsId;
        info.msgIdx = FTL_MSG2OFST(pMsg);
        info.laa = laa;
        info.cnt = cnt;

        MEM_COPY(&gFtlTaaInfo[cmd.taaIdx].laa, &info.laa, sizeof(FtlTaaInfo_t));
    }
    //Trim_AddReqCnt(pMsg);
    // Send TAA
    FTL_IssueTaaRandom(cTaaRandomRead, pTaaSq, cmd.all16, taaAddr, 0);

    gTaaCnt-=2;

    if (!rand4K)
    {
        Trim_AddReqCnt(pMsg);
    }
}
#endif
ATTR_ALWAYS_INLINE void Trim_ClearPba(MsgTrim_t *pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint8_t unc, uint32_t rand4K)
{
    TaaSqEntry_t* pTaaSq;
    FtlCMD_t cmd = {0};
    FtlTaaInfo_t info = {0};
    uint64_t taaAddr;
    uint32_t pba;
    uint32_t fragEntry;
    uint8_t  logType, msbEnable = gFtlMsbEnable;

    fragEntry   = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
    taaAddr     = FTL_PBA_ADDR(fragId, fragEntry);
    cmd.opCode  = cLut_UpdateTrimVac4K;
    cmd.rand4K  = rand4K;
    cmd.unc     = unc;
    pba         = (unc) ? FTL_UNC : FTL_UNMAP;

    if (rand4K)
    {
        cmd.taaIdx = FTL_MSG2OFST(pMsg);
    }
    else
    {
        cmd.taaIdx = Lut_PopQueue(cLcqTaaIndex);

        info.msgIdx = FTL_MSG2OFST(pMsg);
        info.nsId = nsId;
        gFtlTaaInfo[cmd.taaIdx].dw1 = info.dw1;

        if (msbEnable)
        {
            info.fragId     = fragId;
            info.fragEntry  = fragEntry;
            gFtlTaaInfo[cmd.taaIdx].dw2 = info.dw2;
        }
        Trim_AddReqCnt(pMsg);
    }

    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    FTL_IssueTaaRandom(cTaaRandomExchange, pTaaSq, cmd.all16, taaAddr, pba);

    gTaaCnt--;
    // update Log
    if(!msbEnable)
    {
        logType = (cmd.unc)? FTL_LOG_TYPE_UNC : FTL_LOG_TYPE_TRIM;
        FTL_UPDATE_TRIM_LOG(fragId, logType, fragEntry,1);
        //FTL_UPDATE_4T8T_LOG(fragId, logType, fragEntry,1, 0);
    }
}

void Trim_ClearL2P(MsgTrim_t *pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint32_t len, uint32_t unc)
{
    TrimInfo_t trimInfo;
    uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);

    trimInfo.fragId  = fragId;
    trimInfo.nsId    = nsId;
    trimInfo.unc     = unc;
    Trim_SetListTaa(pMsg, &trimInfo, fragEntry, len, cLut_UpdateTrimListVac);
}
uint32_t Trim_AddTrimTable(uint32_t nsId, uint32_t laa, uint32_t unc)
{
    uint32_t pushFree = FALSE;
    uint32_t rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
    uint32_t fragId = gFtlTable[rootEntry];

    if(fragId < FTL_UNC_PLP) // frag in root, move to trim queue.
    {
        uint32_t trimFragId = 0;
        FtlFragLink_t link;
        link.tableId = nsId;

        gTrimESN[fragId] = smMaxEsn;

        if (unc)
        {
            link.tableEntry = (laa >> FTL_ENTRY_COUNT_BIT);
            FTL_UPDATE_LINK_LOG(0 ,FTL_LOG_TYPE_TABLE_UNC ,link.all32 );
            trimFragId = BIT_SET(fragId, FTL_UNC_BIT);
            gFtlTable[rootEntry] = FTL_UNC; // modify root
        }
        else
        {
            trimFragId = BIT_CLR(fragId, FTL_UNC_BIT);
            gFtlTable[rootEntry] = FTL_UNMAP; // modify rootl
        }

        //TODO
        if (gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt < (FTL_HOST_FRAG_COUNT >> FTL_TRIM_FREESHIFT))
        {
            FTL_PushQueue(FTL_TRIM_TABLE_POOL, trimFragId);
            FTL_UpdateLink(FTL_TABLE_ID_TRIM, trimFragId,laa, nsId);  // Root to Trim
        }
        else
        {
            FTL_PushQueue(FTL_FREE_TABLE_POOL, fragId);
            FTL_UpdateLink(FTL_TABLE_ID_FREE, fragId,laa, nsId);  // Root to Free
            uint64_t taaAddr;
            taaAddr = FTL_PBA_ADDR(fragId, 0);
            FTL_UPDATE_TRIM_LOG(fragId, FTL_LOG_TYPE_TRIM, 0,FTL_ENTRY_COUNT);
            //FTL_UPDATE_4T8T_LOG(fragId, FTL_LOG_TYPE_TRIM, 0,FTL_ENTRY_COUNT , 0);
            Lut_ProcMemSet(taaAddr, ALIGN_CEIL(sizeof(FtlFragPba4B_t) * FTL_ENTRY_COUNT, 8) , FTL_UNMAP);

            while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
            pushFree = TRUE;
        }
        //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ][BG] Add Trim fragId|%8X->%8X lba|%8x nsid|%3d unc|%d TrimEsn:%x\n",fragId, fragId , laa, nsId, unc, gTrimESN[fragId]));
    }
    else  // frag in trim queue. special case) without updating link and log
    {
        if (((fragId == FTL_UNMAP) && (unc == FTL_TYPE_UNC)) ||
         ((fragId == FTL_UNC) && (unc == FTL_TYPE_TRIM)))
        {
            // modify root.
            if (unc == FTL_TYPE_TRIM)
            {
                gFtlTable[rootEntry] = FTL_UNMAP; // modify root
            }
            else
            {
                FtlFragLink_t link;
                link.tableId = nsId;
                link.tableEntry = (laa >> FTL_ENTRY_COUNT_BIT);
                FTL_UPDATE_LINK_LOG(0 ,FTL_LOG_TYPE_TABLE_UNC ,link.all32);
                gFtlTable[rootEntry] = FTL_UNC; // modify root
            }
            //don't need push to trim queue.
        }
        //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Root fragId|%8X->%8x lba|%8x nsid|%3d type|%d\n",fragId ,gFtlTable[rootEntry], laa ,nsId,unc));
    }
    return pushFree;
}
void Trim_BgTrimDone(void)
{
    // update trim nuse vac.

    if (++gTrimInfo.doneCnt >= (FTL_ENTRY_COUNT / FTL_TRIM_COPY_WEIGHT))
    {
        uint32_t pool = FTL_TRIM_TABLE_POOL;

        if (gFtlQueueInfo[pool].cnt)
        {
            uint32_t offset = (pool * FTL_FRAG_COUNT + gFtlQueueInfo[pool].head);

            if (gTrimInfo.fragId == gFtlTable[offset])
            {
                uint32_t fragId = 0;
                //uint32_t logType = 0;
                uint32_t unc;

                fragId  = FTL_PopQueue(FTL_TRIM_TABLE_POOL);
                unc     = GET_BIT(fragId, 31);
                BIT_CLR(fragId, FTL_UNC_BIT); //clear unc bit

                FTL_PushQueue( FTL_FREE_TABLE_POOL , fragId);

                //Debug_Log( cLogFtl, cLogInfo, ("[BGTrim] fradId:%d. nsId:%d To Free. TrimFrag:%d.\n", fragId,
                //    gFtlLink[fragId].tableId, gTrimInfo.fragId));
                //Debug_Log( cLogFtl, cLogInfo, ("[BGTrim] fradId:%d. nsId:%d\n", fragId, gFtlLink[fragId].tableId));
                // if(msbEnable)
                // {
                //     logType = (unc)? FTL_LOG_TYPE_UNC : FTL_LOG_TYPE_TRIM;
                //     FTL_Update16TLog(fragId , logType ,0, FTL_ENTRY_COUNT, 0 , 0);
                // }

                FTL_UpdateLink(FTL_TABLE_ID_FREE , fragId,0, 0);
                gTrimESN[fragId] = 0;

                //workloadlog
                SYSINFO->d.FtlData.d.backgroudnTrimFragmentCnt++;
            }
        }
        MEM_CLR(&gTrimInfo.trimEsn, sizeof(TrimInfo_t));
    }
}
void Trim_BgTrim(void)
{
    if ((gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt) && (!gStopBgTrim))
    {
        uint32_t fragEntry, issueCnt = gTrimInfo.issueCnt, cnt, maxCnt = FTL_ENTRY_COUNT / FTL_TRIM_COPY_WEIGHT;

        cnt = MIN(gTaaCnt, maxCnt);
        cnt = MIN(cnt, (maxCnt - issueCnt));
        //Debug_Log( cLogFtl, cLogInfo, ("[BGTrim] cnt:%d issueCnt:%d. gTaaCnt:%d\n", cnt, issueCnt, gTaaCnt));

        while ((cnt > 0) && (issueCnt < maxCnt) && (PLP_CHECK_STATUS(PLP_CHARGE)))
        {
            if (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt < 2) break;
            if (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) <= 1) break;
            if ((gTaaCnt < 10) || (gLutCount[cLcqTaaIndex] < 10)) break;

            if (!issueCnt)
            {
                uint32_t fragId = 0;
                uint32_t unc, offset, nsId;

                offset = (FTL_TRIM_TABLE_POOL * FTL_FRAG_COUNT) + gFtlQueueInfo[FTL_TRIM_TABLE_POOL].head;
                fragId = gFtlTable[offset];
                nsId   = gFtlLink[fragId].tableId;

                gTrimInfo.trimEsn = gTrimESN[fragId];
                gTrimInfo.unc     = 0;
                gTrimInfo.fragId  = fragId;
                gTrimInfo.nsId    = nsId;
            }
            fragEntry = issueCnt * FTL_TAA_MAX_XFER_COUNT;
            Trim_SetListTaa(NULL, &gTrimInfo, fragEntry, FTL_TAA_MAX_XFER_COUNT, cLut_UpdateBgTrimVac);
            issueCnt++;
            cnt --;
        }
        gTrimInfo.issueCnt = issueCnt;
        if (smTrimTag == FALSE) smTrimTag = TRUE;
    }
}
void Trim_MinusNuse(uint16_t taaIdx)
{
    LutMsg_t* pMsg;
    IpcIOMsg_t* pIoMsg;
    pMsg = (LutMsg_t*) FTL_OFST2MSG(gFtlTaaInfo[taaIdx].msgIdx);
    pIoMsg = (IpcIOMsg_t*) pMsg;
    gNuse[pIoMsg->xferEntry.nsId]--; // update NUSE.
}
uint32_t Trim_SetFragment(uint32_t fragId, uint32_t nsId, uint32_t laa)
{
    uint64_t taaAddr;
    uint32_t value = (fragId == FTL_UNMAP) ? FTL_UNMAP : FTL_UNC;
    uint32_t rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);

    fragId = FTL_PopQueue(FTL_FREE_TABLE_POOL);
    gFtlTable[rootEntry] = fragId; //update root table.
    taaAddr = FTL_PBA_ADDR(fragId, 0);

    Lut_ProcMemSet(taaAddr, ALIGN_CEIL(sizeof(FtlFragPba4B_t) * FTL_ENTRY_COUNT, 8) , value);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
    return fragId;
}
void Trim_DumpTrimESN()
{
    uint32_t validCnt = 0;
    for(uint32_t idx = 0; idx < FTL_HOST_FRAG_COUNT; (idx++))
    {
        if(gTrimESN[idx])
        {
            validCnt++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] fragId|%8X Trim|%8X\n",idx,gTrimESN[idx]));
        }
    }
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Valid Esn Cnt |%4d\n",validCnt));
}

DRAM_CODE void Trim_DumpInfo(uint32_t *param)
{
    //Debug_Log( cLogFtl,cLogInfo, ("-----TRIM Dump Info----\n"));

    switch (param[1])
    {
        case TRIM_ADD_TRIM_TABLE:
        {
            //Root table -> Free
            //Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Add Trim table test :\n\n"));
            //FTL_DumpFtlTable(FTL_ROOT_TABLE_POOL, 16, param[3]);
            //FTL_DumpFtlTable(FTL_TRIM_TABLE_POOL, 8, 0);
            //Debug_Log( cLogFtl,cLogInfo, ("------------------------------------------\n\n"));
            break;
        }
        case TRIM_SN: // FINFO 4 1
        {
            Trim_DumpTrimESN();
            // for(uint32_t idx = 0; idx < FTL_FRAG_COUNT; (idx++))
            // {
            //     if(gTrimESN[idx]) Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] fragId |%X Trim: %4d\n",idx,gTrimESN[idx]));
            //     // if()
            //     // Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Trim: |%1d |%1d |%1d |%1d |%1d |%1d |%1d |%1d\n",
            //     //     gTrimESN[idx], gTrimESN[idx + 1], gTrimESN[idx + 2], gTrimESN[idx + 3],
            //     //     gTrimESN[idx + 4], gTrimESN[idx + 5], gTrimESN[idx + 6], gTrimESN[idx + 7]));
            // }
            break;
        }
        default:
            break;
    }
}
#endif
