/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! ACR MGR
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemIo.h"
#include "MemAlloc.h"
#include "reclainUnitManager.h"
#include "Fio.h"
#include "SharedVarsSoc.h"
#include "Gc.h"
#include "TraceLogRecord.h"

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "BufferProcessorIpc.h"
#include "PlacementCtrl.h"
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "LutProcessorIpc.h"
#include "LutMain.h"
#if (MCOD_WRITE_ENABLE == TRUE)
#include "Mcod.h"
#endif
#include "SsLog.h"
#endif
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
                    static  void    ACR_GlobalVarAlloc(void);
                    static  void    ACR_Init(uint32_t initial);
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    static  void    ACR_ProcException(GcL2pMsg_t* pGcMsg);
ATTR_ALWAYS_INLINE  static  void    ACR_ProcMcodInsert(GcL2pMsg_t* pGcMsg);
ATTR_ALWAYS_INLINE  static  void    ACR_ProcMcodCheck(GcL2pMsg_t* pGcMsg);
ATTR_ALWAYS_INLINE  static  void    ACR_ProcMcodDelete(GcL2pMsg_t* pGcMsg);
ATTR_ALWAYS_INLINE  static  void    ACR_ProcMcodWait(GcL2pMsg_t* pGcMsg);
#if (ACR_TAA_ACCESS_ROOT == TRUE)
ATTR_ALWAYS_INLINE  static  void    ACR_ProcRootAccess(GcL2pMsg_t* pGcMsg);
#endif
ATTR_ALWAYS_INLINE  static  void    ACR_ProcUpdateL2p(GcL2pMsg_t* pGcMsg);
                            // void    ACR_WaitSendIpcc(GcL2pMsg_t* pGcMsg);
                            void (*gCbfAcrUpd_Service[ACR_UPD_CNT]) (GcL2pMsg_t* pGcMsg) =
                                    {
                                        ACR_ProcException,
                                        #if (MCOD_WRITE_ENABLE == TRUE)
                                        ACR_ProcMcodDelete,
                                        ACR_ProcMcodInsert,
                                        ACR_ProcMcodCheck,
                                        ACR_ProcMcodWait,
                                        #endif
                                        #if (ACR_TAA_ACCESS_ROOT == TRUE)
                                        ACR_ProcRootAccess,
                                        #endif
                                        ACR_ProcUpdateL2p,
                                        ACR_WaitSendIpcc,
                                    };
#endif
//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
AcrOldPba*          gAcrOldPba;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
AcrP2lJob_t*        gAcrP2lJob;
AcrP2lJobInfo_t     gAcrP2LJobInfo;
uint32_t*           gAcrFreeBmp;
uint32_t*           gAcrDramAlign;
AcrOldPba           gFastOldAcrBuf;
uint16_t            gAcrFreeCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
AcrTaaUpdBuf_t*     gAcrTaaUpdBuf;
AcrTaaBuf_t         gAcrTaaBufMgr;
#if (ACR_TAA_ACCESS_ROOT == TRUE)
AcrTaaRootBuf_t*    gAcrTaaRootBuf;
AcrTaaRootMgr_t     gAcrTaaRootBufMgr;
#endif
AcrOldLbaInfo_t*    gAcrFastOldPba;
AcrOldPba           gFastOldAcrBuf;
uint32_t            gGcPool;
uint32_t            gMcodCnt = 0;
uint32_t            gAcrServiceCnt = 0;
uint32_t            gFastOldAcrBmp;
uint32_t            gAcrMaxServiceCnt[ACR_UPD_CNT] = {0};
uint32_t            gCurrAcrServiceCnt = 0;
bool                gAcrUseMcod;
#endif

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

MODULE_SECTION_CODE_DRAM
//-----------------------------------------------------------------------------
/**
    ACR - One time initialization

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
void ACR_OneTimeInit(InitBootMode_t initMode)
{
    ACR_GlobalVarAlloc();
    ACR_GlobalVarInit(GC_INIT_BOOT);
}

//-----------------------------------------------------------------------------
/**
    ACR - Global variable allocation

    @param[in]  InitMode
**/
//-----------------------------------------------------------------------------
static void ACR_GlobalVarAlloc(void)
{
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    gAcrP2lJob      = (AcrP2lJob_t*)    MEM_AllocDtcm(                            sizeof(AcrP2lJob_t)       * ACR_MAX_OLD_INFO_JOB_CNT                                              ,  8);
    gAcrFreeBmp     = (uint32_t*)       MEM_AllocDtcm(                            sizeof(uint32_t)          * ACR_MAX_UPD_JOB_GROUP                                                 ,  8);
    gAcrOldPba      = (AcrOldPba*)      MEM_AllocSids(                            sizeof(AcrOldPba)         * ACR_MAX_UPD_JOB_CNT                                                   ,  8);
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    gAcrTaaUpdBuf   = (AcrTaaUpdBuf_t*) MEM_AllocDtcm(                            sizeof(AcrTaaUpdBuf_t)    * ACR_MAX_TAA_UPD_BUF_CNT                                               ,  8);
    gAcrFastOldPba  = (AcrOldLbaInfo_t*)MEM_AllocItcm(                            sizeof(AcrOldLbaInfo_t)   * ACR_FAST_OLD_PBA_CNT                                                  ,  8);
    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    gAcrTaaRootBuf  = (AcrTaaRootBuf_t*)MEM_AllocDtcm(                            sizeof(AcrTaaRootBuf_t)   * ACR_MAX_TAA_ROOT_BUF_CNT                                              ,  8);
    #endif
#endif
}

//-----------------------------------------------------------------------------
/**
    ACR - Global variable initialization

    @param[in]  Level
**/
//-----------------------------------------------------------------------------
void ACR_GlobalVarInit(uint16_t level)
{
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    MEM_CLR(gAcrP2lJob      ,            sizeof(AcrP2lJob_t)        * ACR_MAX_OLD_INFO_JOB_CNT);
    MEM_CLR(gAcrFreeBmp     ,            sizeof(uint32_t)           * ACR_MAX_UPD_JOB_GROUP);
    MEM_SET(gAcrFreeBmp     , 0xFF,      sizeof(uint32_t)           * ACR_MAX_UPD_JOB_GROUP);
    MEM_CLR(gAcrOldPba      , ALIGN_CEIL(sizeof(AcrOldPba)          * ACR_MAX_UPD_JOB_CNT , 8));
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MEM_CLR(gAcrTaaUpdBuf       ,       sizeof(AcrTaaUpdBuf_t)      * ACR_MAX_TAA_UPD_BUF_CNT);
    MEM_CLR(gAcrFastOldPba      ,       sizeof(AcrOldLbaInfo_t)     * ACR_FAST_OLD_PBA_CNT);
    MEM_CLR(&gAcrTaaBufMgr      ,       sizeof(AcrTaaBuf_t));
    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    MEM_CLR(gAcrTaaRootBuf      ,       sizeof(AcrTaaRootBuf_t)     * ACR_MAX_TAA_ROOT_BUF_CNT);
    MEM_CLR(&gAcrTaaRootBufMgr  ,       sizeof(AcrTaaRootMgr_t));
    #endif
    #endif
    ACR_Init(level);
}

//-----------------------------------------------------------------------------
/**
    ACR - Address change request initialization

    @param[in]  Initial
**/
//-----------------------------------------------------------------------------
static void ACR_Init(uint32_t initial)
{
    GcIpccMsg_t* pEntry  = NULL;
    uint16_t     pu;
    uint8_t      stream;
    bool         waitIpcc = TRUE;

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    gAcrFreeCnt = ACR_MAX_UPD_JOB_CNT;

    // MEM_CLR(&gAcrP2LJobInfo, sizeof(AcrP2lJobInfo_t));
    MEM_CLR(&gAcrP2LJobInfo, sizeof(AcrP2lJobInfo_t));

    for (uint32_t index = 0; index < ACR_MAX_OLD_INFO_JOB_CNT; index++)
    {
        ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, &gAcrP2lJob[index]);
    }

    //Sync Acr
    while (waitIpcc)
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t))) != NULL)
        {
            pEntry->op              = GC_IPCC_SYNC_ACR;
            pEntry->sync.pOldPbaAcr = gAcrOldPba;

            Debug_Log(cLogGc, cLogInfo, ("[ACR ] BUF SEN LUT MSG OLD ACR ADDR|%x\n", gAcrOldPba));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t));
            waitIpcc = FALSE;
        }
    }

#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    uint16_t idx;

    while (waitIpcc)
    {
        if ((pEntry = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[cBuffer2Lut_CqGcReq], sizeof(GcIpccMsg_t)))!= NULL)
        {
            if (pEntry->op == GC_IPCC_SYNC_ACR)
            {
                gAcrOldPba  = pEntry->sync.pOldPbaAcr;
                Debug_Log(cLogGc, cLogInfo, ("[ACR ] LUT GET BUF MSG OLD ACR ADDR|%x\n", gAcrOldPba));
            }
            else ASSERT(0);

            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cBuffer2Lut_CqGcReq], sizeof(GcIpccMsg_t));
            waitIpcc = FALSE;
        }
    }

    for (idx = 0; idx < ACR_MAX_TAA_UPD_BUF_CNT; idx++)
    {
        gAcrTaaBufMgr.listBmp |= BIT(idx);
        gAcrTaaBufMgr.listCnt++;
    }

    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    for (idx = 0; idx < ACR_MAX_TAA_ROOT_BUF_CNT; idx++)
    {
        gAcrTaaRootBufMgr.rootBufBmp |= BIT(idx);
        gAcrTaaRootBufMgr.rootBufCnt++;
    }
    #endif

    for (idx = 0; idx < ACR_UPD_CNT; idx++)
    {
        // if ((idx == ACR_MCOD_INSERT) || (idx == ACR_L2P_ISSUE))
        if (idx == ACR_MCOD_INSERT)
        {
            gAcrMaxServiceCnt[idx] = 2;
        }
        else
        {
            gAcrMaxServiceCnt[idx] = 32;
        }
    }

    gGcPool             = GC_MSG_POOL_MCOD_INSERT;
    gFastOldAcrBmp      = (ACR_FAST_OLD_PBA_CNT == 32)? DWORD_MASK : BIT(ACR_FAST_OLD_PBA_CNT) - 1;
#endif
}

MODULE_SECTION_ITCM
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
//-----------------------------------------------------------------------------
/**
    ACR - Push P2l Job to specific pool

    @param[in]  Destination pool
    @param[in]  Pointer to acr job
**/
//-----------------------------------------------------------------------------
void ACR_PushP2lJobTail(const uint16_t pool, AcrP2lJob_t* pAcrJob)
{
    if (pAcrJob == NULL)
    {
        Debug_Log(cLogGc, cLogError, ("[ACR ] P|%d NULL MSG T\n", pool));
        ASSERT(0);
    }

    if (gAcrP2LJobInfo.tail[pool] == NULL)
    {
        gAcrP2LJobInfo.head[pool] = gAcrP2LJobInfo.tail[pool] = pAcrJob;
    }
    else
    {
        gAcrP2LJobInfo.tail[pool]->next = pAcrJob;
        gAcrP2LJobInfo.tail[pool]       = pAcrJob;
    }

    gAcrP2LJobInfo.msgCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    ACR - Get a p2l job from specific pool

    @param[in]  Specific pool
    @param[out] Pointer to acr p2l job
**/
//-----------------------------------------------------------------------------
AcrP2lJob_t* ACR_PopP2lJobHead(const uint16_t pool)
{
    ASSERT(gAcrP2LJobInfo.msgCnt[pool] != 0);

    AcrP2lJob_t* pAcrJob;

    pAcrJob = gAcrP2LJobInfo.head[pool];

    if (pAcrJob == gAcrP2LJobInfo.tail[pool])
    {
        gAcrP2LJobInfo.head[pool]   = gAcrP2LJobInfo.tail[pool] = NULL;
    }
    else
    {
        gAcrP2LJobInfo.head[pool]   = pAcrJob->next;
    }

    pAcrJob->next = NULL;

    gAcrP2LJobInfo.msgCnt[pool]--;

    ASSERT(pAcrJob != NULL);

    return pAcrJob;
}

//-----------------------------------------------------------------------------
/**
    ACR - Update Old information -> 1. Pba
                                    2. Laa
                                    3. Namespace id
                                    4. Pba msb (upper wl)

    @param[in]  Pointer to acr table
    @param[in]  Au offset at this acr table
    @param[in]  Laa
    @param[in]  Namespace id
    @param[in]  Old physical pba msb information (upper wl)
    @param[in]  Old physical pba information
    // @param[in]  fragId
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void ACR_UpdateOldInfo(AcrOldPba* pOldAcr, const uint32_t ofst, const uint32_t laa, const uint32_t nsId, const uint32_t upperWl, const FtlFragPba4B_t oldPba, const uint32_t maxCnt)
{
    #if (GC_TAA_UPDATE_ACR == TRUE)
    TaaSqEntry_t*   pTaaSq;
    TAACMD_t        cmd     = {0};
    uint64_t        taaAddr;
    uint32_t        value;

    for (uint32_t updIdx = 0; updIdx < ACR_MAX_TAA_WRITE_CNT; updIdx++)
    {
        pTaaSq  = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
        taaAddr = (uint64_t)&pOldAcr[ofst].param[updIdx];

        switch (updIdx)
        {
            case 0:
            {
                value   = oldPba.all32;
                break;
            }
            case 1:
            {
                value   = laa;
                break;
            }
            case 2:
            {
                value   = ((nsId) | (upperWl << 8));
                break;
            }
        }

        ASSERT(pTaaSq != NULL);
        taaAddr = TAA_ADDR_CONVERT(taaAddr);

        cmd.common.opCode                = cTAA_Write;
        pTaaSq->field.FUNCTION           = cTaaRandomWrite;
        pTaaSq->field.CMD_ID             = cmd.all16;
        pTaaSq->field.ADDR_0             = U64_TO_U32_L(taaAddr);
        pTaaSq->field.ADDR_0_HI          = U64_TO_U32_H(taaAddr);
        pTaaSq->field.WR_RD_DATA_OR_MASK = value;
        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
        gTaaCnt--;
    }
    #else
    gFastOldAcrBuf.oldPba[ofst] = oldPba;
    gFastOldAcrBuf.laa[ofst]    = laa;
    gFastOldAcrBuf.nsId[ofst]   = nsId;
    gFastOldAcrBuf.oldMsb[ofst] = upperWl;
    // gFastOldAcrBuf.fragId[ofst] = fragId;

    #if (ACR_OLD_INFO_DEBUG_MSG)
    Debug_Log(cLogGc, cLogInfo, ("[ACR ] ACR|%8d Old PU|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d LAA|%x\n",
                    (pOldAcr - gAcrOldPba),
                    LEH_TO_DIE(oldPba.b.lun, oldPba.b.ce, oldPba.b.ch),
                    oldPba.b.block,
                    oldPba.b.wl,
                    oldPba.b.pageType,
                    oldPba.b.plane,
                    oldPba.b.clst,
                    laa));
    #endif

    if (ofst == (maxCnt - 1))
    {
        MEM_COPY(&pOldAcr[0], &gFastOldAcrBuf, sizeof(AcrOldPba));

        if (gFastOldAcrBuf.uncBmp[0])
        {
            gFastOldAcrBuf.uncBmp[0] = 0;
        }

        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        if (gFastOldAcrBuf.uncBmp[1])
        {
            gFastOldAcrBuf.uncBmp[1] = 0;
        }
        #endif
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    ACR - Allocate an address change request table for update l2p

    @param[out] Acr index
**/
//-----------------------------------------------------------------------------
uint16_t ACR_Allocate()
{
    uint32_t acrBmp;
    uint16_t acrIdx = WORD_MASK, group, actBit;

    for (group = 0; group < ACR_MAX_UPD_JOB_GROUP; group++)
    {
        acrBmp = gAcrFreeBmp[group];

        if (acrBmp)
        {
            actBit  = GET_FIRST_ACT_BIT_FROM_BMP(acrBmp);
            acrIdx  = actBit + (32 * group);
            gAcrFreeBmp[group] &= ~(BIT(actBit));
            gAcrFreeCnt--;
            break;
        }
    }

    return acrIdx;
}

//-----------------------------------------------------------------------------
/**
    ACR - Release an address change request table

    @param[in]  Acr index
**/
//-----------------------------------------------------------------------------
void ACR_Release(const uint32_t acrIdx)
{
    uint32_t group = acrIdx >> 5;

    gAcrFreeBmp[group] |= (BIT((acrIdx & 31)));
    gAcrFreeCnt++;

    #if (GC_DEBUG_MSG == TRUE)
    Debug_Log(cLogGc, cLogInfo, ("[ACR ] Release -> Ofst|%5d idx|%d\n", idx));
    #endif
}

//-----------------------------------------------------------------------------
/**
    ACR - Get Old pba

    @param[in ] Start pba
    @param[in ] Pba offset
    @param[out] Read pba
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE FtlFragPba4B_t ACR_GetOldPba(const FtlFragPba4B_t startPba, uint32_t readIdx)
{
    FtlFragPba4B_t  readPba = startPba;
    #if (VPINFO_ENABLE == TRUE)
    VPINFO_t        vpInfo  = {0};
    #endif
    uint32_t        pu, plNum, plIdx;
    bool            sec = FALSE;

    if (gFtlMsbEnable)
    {
        pu              = LEH_TO_DIE(readPba.msb.lun, readPba.msb.ce, readPba.msb.ch);
    }
    else
    {
        pu              = LEH_TO_DIE(readPba.b.lun, readPba.b.ce, readPba.b.ch);
    }

    sec                 = (startPba.b.pageType == 0)? FALSE : TRUE;

    #if (VPINFO_ENABLE == TRUE)
    vpInfo              = gGcStateInfo.pSrcVpInfo[pu];

    if (sec)
    {
        uint32_t vpBmp, vpCnt = vpInfo.cnt, incCnt;

        if (vpCnt == gNfInfo.numPlane)
        {
            incCnt = ACR_MAX_AU_CNT_PER_OLD_CMD;
        }
        else
        {
            uint32_t numFrag = gNfInfo.numFrag;

            vpBmp = vpInfo.bmp;

            if ((vpBmp & 3) != 3)
            {
                incCnt = numFrag * 3 + numFrag;
            }
            else
            {
                incCnt = numFrag * 3 + numFrag * 2;
            }
        }

        readIdx        += incCnt;
    }

    #else
    if (sec) readIdx   += ACR_MAX_AU_CNT_PER_OLD_CMD;
    #endif
    plNum               = (readIdx >> 2);

    #if (VPINFO_ENABLE == TRUE)
    plIdx               = (plNum % vpInfo.cnt);
    readPba.b.plane     = FTL_GET_PLIDX(vpInfo.bmp, plIdx);
    readPba.b.pageType  = ((plNum / vpInfo.cnt) % FTL_PAGE_TYPE_NUM);
    #else
    plIdx               = (plNum & (FTL_PLANE_NUM - 1));
    readPba.b.plane     = plIdx;
    readPba.b.pageType  = ((plNum >> FTL_PLANE_BITS) % FTL_PAGE_TYPE_NUM);
    #endif
    readPba.b.clst      = FTL_GET_2N_MOD(readIdx, FTL_FRAG_NUM);

    //TODO : Upper Page Case
    return readPba;
}
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
//-----------------------------------------------------------------------------
/**
    ACR - Get a free mcod index

    @param[out] Mcod index(for mcod operation)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t ACR_GetMcodIdx(void)
{
    uint32_t freeBmp;
    uint16_t mcodIdx = WORD_MASK;
    uint8_t  mcodIdxGroup, actBit;

    for (mcodIdxGroup = 0; mcodIdxGroup < MAX_MCOD_INTERNAL_GROUP_CNT; mcodIdxGroup++)
    {
        freeBmp = gMcodFreeBmp[mcodIdxGroup];
        if (freeBmp)
        {
            actBit  = GET_FIRST_ACT_BIT_FROM_BMP(freeBmp);
            mcodIdx = actBit + (32 * mcodIdxGroup);
            gMcodFreeBmp[mcodIdxGroup] &= ~(BIT(actBit));
            gMcodFreeCnt--;
            break;
        }
    }

    ASSERT(mcodIdx != WORD_MASK);

    return mcodIdx;
}

//-----------------------------------------------------------------------------
/**
    ACR - Free a mcod index

    @param[in]  Mcod index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void ACR_FreeMcodId(const uint16_t mcodIdx)
{
    uint8_t  mcodIdxGroup, actBit;

    mcodIdxGroup = mcodIdx >> 5;
    actBit       = (mcodIdx & 31);
    gMcodFreeBmp[mcodIdxGroup] |= BIT(actBit);
    gMcodFreeCnt++;

    ASSERT(CountNumberOfOnesInArray(&gMcodFreeBmp[0], MAX_MCOD_INTERNAL_GROUP_CNT) == gMcodFreeCnt);
}

//-----------------------------------------------------------------------------
/**
    ACR - Taa list buffer allocate

    @param[out] Free taa list buffer index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t ACR_TaaListBufAloc(void)
{
    uint32_t listBmp = gAcrTaaBufMgr.listBmp, idx     = BYTE_MASK;

    ASSERT(listBmp != 0);

    idx = GET_FIRST_ACT_BIT_FROM_BMP(listBmp);
    gAcrTaaBufMgr.listBmp &= ~(BIT(idx));
    gAcrTaaBufMgr.listCnt--;

    return idx;
}

//-----------------------------------------------------------------------------
/**
    ACR - Release a taa list buffer

    @param[in]  Taa list buffer index
**/
//-----------------------------------------------------------------------------
void ACR_TaaListBufRel(const uint32_t idx)
{
    gAcrTaaBufMgr.listBmp |= (BIT(idx));
    gAcrTaaBufMgr.listCnt++;
}

#if (ACR_TAA_ACCESS_ROOT == TRUE)
//-----------------------------------------------------------------------------
/**
    ACR - Taa Root buffer allocate

    @param[out] Free taa root buffer index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint8_t ACR_TaaRootBufAloc(void)
{
    uint32_t rootBmp = gAcrTaaRootBufMgr.rootBufBmp;
    uint8_t  idx     = BYTE_MASK;

    ASSERT(rootBmp != 0);

    idx = GET_FIRST_ACT_BIT_FROM_BMP(rootBmp);
    gAcrTaaRootBufMgr.rootBufBmp &= ~(BIT(idx));
    gAcrTaaRootBufMgr.rootBufCnt--;

    return idx;
}

//-----------------------------------------------------------------------------
/**
    ACR - Release a taa root buffer

    @param[in]  Taa root buffer index
**/
//-----------------------------------------------------------------------------
void ACR_TaaRootBufRel(const uint8_t idx)
{
    gAcrTaaRootBufMgr.rootBufBmp |= (BIT(idx));
    gAcrTaaRootBufMgr.rootBufCnt++;
}
#endif

#if (MCOD_WRITE_ENABLE == TRUE)
//-----------------------------------------------------------------------------
/**
    ACR - Get mcod information

    @param[out] Mcod backup information
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE McodGcInfo_t ACR_GetMcodInfo(void)
{
    McodGcInfo_t gcMapInfo = {0};

    gcMapInfo = gMcodGcInfo[gMcodRPtr];

    if (++gMcodRPtr == MAX_MCOD_REQ_LUT_CNT) gMcodRPtr = 0;

    return gcMapInfo;
}

//-----------------------------------------------------------------------------
/**
    ACR - Get first update pba

    @param[in ] Pointer to gc l2p message
    @param[in ] update index
    @param[out] New pba information
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static AcrNewPba ACR_GetFirstNewPba(const GcL2pMsg_t* pGcMsg, const uint8_t index)
{
    AcrNewPba newInfo;
    #if (VPINFO_ENABLE == TRUE)
    VPINFO_t  vpInfo = pGcMsg->updVpInfo;
    #endif
    uint32_t  updIdx = index, plNum, plIdx;
    uint32_t  newMsb = 0;

    plNum                     = (updIdx >> 2);
    #if (VPINFO_ENABLE == TRUE)
    plIdx                     = (plNum % vpInfo.cnt);
    #else
    plIdx                     = (plNum & (gNfInfo.numPlane - 1));
    #endif
    newInfo.newPba.b.clst     = FTL_GET_2N_MOD(updIdx, FTL_FRAG_NUM);
    newInfo.newPba.b.block    = pGcMsg->destRu;
    #if (VPINFO_ENABLE == TRUE)
    newInfo.newPba.b.plane    = FTL_GET_PLIDX(vpInfo.bmp, plIdx);
    newInfo.newPba.b.pageType = ((plNum / vpInfo.cnt) % FTL_PAGE_TYPE_NUM);
    #else
    newInfo.newPba.b.plane    = plIdx;
    newInfo.newPba.b.pageType = ((plNum >> FTL_PLANE_BITS) % FTL_PAGE_TYPE_NUM);
    #endif
    newInfo.newPba            = FTL_FillPaaWl(newInfo.newPba, &newMsb, pGcMsg->updWl, pGcMsg->updPu);
    newInfo.newMsb            = newMsb;
    return newInfo;
}

//-----------------------------------------------------------------------------
/**
    ACR - Get update pba

    @param[in ] Pointer to gc l2p message
    @param[in ] update index
    @param[out] New pba information
**/
//-----------------------------------------------------------------------------
#if (VPINFO_ENABLE == TRUE)
ATTR_ALWAYS_INLINE static AcrNewPba ACR_GetNewPba(AcrNewPba firstNewPba, const uint32_t index, const uint32_t fragNum, VPINFO_t vpInfo)
#else
ATTR_ALWAYS_INLINE static AcrNewPba ACR_GetNewPba(AcrNewPba firstNewPba, const uint32_t index, const uint32_t maxPlNum, const uint32_t fragNum)
#endif
{
    AcrNewPba newInfo   = firstNewPba;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t    maxPlNum        = vpInfo.cnt, plNum, plIdx;
    uint32_t    pageType        = index / (maxPlNum * fragNum), clst = index & (fragNum - 1);
    plNum                       = (index >> 2);
    plIdx                       = (plNum % maxPlNum);
    newInfo.newPba.b.pageType   = pageType;
    newInfo.newPba.b.clst       = clst;
    newInfo.newPba.b.plane      = FTL_GET_PLIDX(vpInfo.bmp, plIdx);
    #else
    uint32_t  pageType          = index / (maxPlNum * fragNum), clst = index & (fragNum - 1), pl = (index / fragNum) % maxPlNum;

    newInfo.newPba.b.pageType   = pageType;
    newInfo.newPba.b.clst       = clst;
    newInfo.newPba.b.plane      = pl;
    #endif

    return newInfo;
}

//-----------------------------------------------------------------------------
/**
    ACR - Exception function

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
static void ACR_ProcException(GcL2pMsg_t* pGcMsg)
{
    ASSERT(0);
}

//-----------------------------------------------------------------------------
/**
    ACR - Insert mcod

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void ACR_ProcMcodInsert(GcL2pMsg_t* pGcMsg)
{
    McodSqEntry_t*      pEntry;
    AcrOldPba*          pOldPbaBuf  = NULL;
    AcrOldPba           fastOldAcrBuf;
    HalFwAvailBufAddr_t mcodLutInfo = {0};
    McodGcInfo_t        gcInfo      = {0};
    Error_t             error       = cEcNoError;
    uint32_t            currIdx     = pGcMsg->nextUpdIdx, laa, msgIdx, cnt = 0, offset, ru, pu, mcodSqCnt, nsId, maxCnt, servCnt, mcodIdx, acrMaxCnt, mcodFreeCnt = gMcodFreeCnt, fastOldAcrIdx, cmdId, updBmp = 0;
    bool                acrUseMcod  = gAcrUseMcod;

    servCnt     = (pGcMsg->mcodIssueCnt + pGcMsg->mcodDummyCnt);
    currIdx    += servCnt;
    msgIdx      = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);

    if (pGcMsg->acrCopy == FALSE)
    {
        #if (GC_LUT_PERF_MONITOR)
        pGcMsg->time[0] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
        pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
        #endif

        pOldPbaBuf  = ACR_GET_OLD_PTR(pGcMsg->acrIdx);

        if (gFastOldAcrBmp == 0)
        {
            #if (GC_PERF_MONITOR)
            gGcPerfMon.noFastBmp++;
            #endif
            return;
        }
        else
        {
            fastOldAcrIdx   = pGcMsg->fastOldAcr = GET_FIRST_ACT_BIT_FROM_BMP(gFastOldAcrBmp);
            gFastOldAcrBmp &= ~(BIT(fastOldAcrIdx));
        }

        acrMaxCnt       = ACR_MAX_TAA_OPERATE_CNT;
        maxCnt          = gGcMsgProcCnt[msgIdx] = MIN(acrMaxCnt, pGcMsg->currUpdCnt);


        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        ASSERT((currIdx % ACR_MAX_TAA_OPERATE_CNT == 0));
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx].laa[0], &pOldPbaBuf->laa[currIdx], (sizeof(uint32_t) * maxCnt));
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx].nsId[0], &pOldPbaBuf->nsId[currIdx], (sizeof(uint8_t) * maxCnt));
        #else
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx], &pOldPbaBuf->laa[currIdx], (sizeof(uint32_t) * maxCnt + maxCnt));
        #endif

        pGcMsg->acrCopy = TRUE;

        STAGE_GC_PERF_COUNTER(cGc_InsertCopyDone);
    }
    else
    {
        fastOldAcrIdx   = pGcMsg->fastOldAcr;
    }

    maxCnt  = gGcMsgProcCnt[msgIdx];
    cmdId   = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);
    cmdId  += MAX_MCOD_HOST_CNT;

    if ((acrUseMcod) && (mcodFreeCnt != 0))
    {
        mcodSqCnt = HalMcod_GetSqAvailableSize(gMcodSqMgr) / sizeof(McodSqEntry_t);
    }

    STAGE_GC_PERF_COUNTER(cGc_InsertStart);

    while (servCnt != maxCnt)
    {
        if (acrUseMcod)
        {
            // if ((mcodFreeCnt == 0) || (mcodSqCnt == 0) || ((gMcodCnt + cnt) >= 24))
            if ((mcodFreeCnt == 0) || (mcodSqCnt == 0))
            {
                #if (GC_PERF_MONITOR)
                if (mcodFreeCnt == 0)
                {
                    gGcPerfMon.noMcodIdxCnt++;
                }
                else
                {
                    gGcPerfMon.noMcodSqCnt++;
                }
                #endif

                if (cnt)
                {
                    HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t) * cnt);
                    gMcodCnt += cnt;
                }

                return;
            }

            nsId = gAcrFastOldPba[fastOldAcrIdx].nsId[servCnt];
        }

        laa = gAcrFastOldPba[fastOldAcrIdx].laa[servCnt];

        if (laa < GC_DUMMY_MASK)
        {
            if (acrUseMcod)
            {
                if (nsId >= FTL_NS_TOTAL_COUNT)
                {
                    Debug_Log( cLogMediaFtlLut, cLogError, ("[ACR ] N|%2d\n", nsId));
                    ASSERT(0);
                }

                mcodIdx             = ACR_GetMcodIdx();
                gcInfo.b.mcodIdx    = mcodIdx;
                gcInfo.b.servAu     = servCnt;
                gcInfo.b.opMode     = cMcodCmdInsert;

                pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);

                if (NULL != pEntry)
                {
                    pEntry->dw[0]               = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_GC_DW0_TYPE, cmdId);
                    pEntry->insertCmd.BLK_CNT   = 1;
                    pEntry->insertCmd.LAA_LOW   = laa;
                    pEntry->insertCmd.LAA_HIGH  = 0;
                    pEntry->insertCmd.NSID      = nsId;
                    // ASSERT(gMcodCmdInfo[gcInfo.b.mcodIdx] == DWORD_MASK);
                    // ASSERT(gMcodCmdMap[gcInfo.b.mcodIdx] == WORD_MASK);
                    MCOD_UPDGCINFO(gcInfo);
                    // HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));
                }
                else
                {
                    ASSERT(0);
                }

                pGcMsg->mcodIdx[servCnt] = mcodIdx;
                pGcMsg->issueIdxBmp     |= BIT(servCnt);
                pGcMsg->mcodIssueCnt++;
                cnt++;
                mcodSqCnt--;
                mcodFreeCnt--;
            }
            else
            {
                // pGcMsg->updAuBmp |= BIT(servCnt);
                updBmp |= BIT(servCnt);
            }
        }
        else //Decrease dummy vac
        {
            pGcMsg->dummyDecVac = TRUE;
            pGcMsg->mcodDummyCnt++;
        }
        servCnt++;
        currIdx++;
    }

    STAGE_GC_PERF_COUNTER(cGc_InsertLoopDone);

    if (acrUseMcod)
    {
        if (cnt)
        {
            HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t) * cnt);
            gMcodCnt += cnt;
        }
    }
    else
    {
        pGcMsg->updAuBmp = updBmp;
    }

    pGcMsg->acrCopy = FALSE;

    if (pGcMsg->mcodDummyCnt)
    {
        FTL_DecreaseVac(pGcMsg->destRu, pGcMsg->mcodDummyCnt, FTL_VAC_TYPE_IPC_INSERTDIFF);
        pGcMsg->dummyDecVac = FALSE;
    }

    if (((acrUseMcod) && (pGcMsg->mcodIssueCnt == 0)) || \
        ((acrUseMcod == FALSE) && (CountNumberOfOnes(pGcMsg->updAuBmp) == 0)))
    {
        pGcMsg->currUpdCnt  -= pGcMsg->mcodDummyCnt;
        pGcMsg->updDoneCnt  += pGcMsg->mcodDummyCnt;

        if (pGcMsg->currUpdCnt == 0)
        {
            GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_WAIT_IPCC, pGcMsg);
        }
        else pGcMsg->nextUpdIdx += pGcMsg->mcodDummyCnt;

        gFastOldAcrBmp |= BIT(fastOldAcrIdx);

        pGcMsg->mcodDummyCnt = 0;
        return;
    }

    STAGE_GC_PERF_COUNTER(cGc_InsertLoopDone_1);

    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    pGcMsg->rootFinish = FALSE;
    pGcMsg->rootBufIdx = BYTE_MASK;
    #endif

    // gAcrServiceCnt++;
    STAGE_GC_PERF_COUNTER(cGc_InsertLoopDone_2);

    if (acrUseMcod == TRUE)
    {
        GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_MCOD_WAIT, pGcMsg);
    }
    else
    {
        #if (ACR_TAA_ACCESS_ROOT == TRUE)
        GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_ROOT_ACCESS, pGcMsg);
        #else
        GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_L2P_UPDATE_ISSUE, pGcMsg);
        #endif
    }

    STAGE_GC_PERF_COUNTER(cGc_InsertAllDone);

    ASSERT(pGcMsg->mcodIssueCnt <= ACR_MAX_TAA_OPERATE_CNT);
}

//-----------------------------------------------------------------------------
/**
    ACR - Check mcod

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void ACR_ProcMcodCheck(GcL2pMsg_t* pGcMsg)
{
    AcrOldPba*      pOldPbaBuf  = NULL;
    IpcIoCmdEntry_t xferEntry   = {0};
    McodGcInfo_t    gcInfo      = {0};
    AcrOldPba       oldInfo     = {0};
    Error_t         error       = cEcNoError;
    uint32_t        laa, oldInfoIdx, cnt = 0, offset, currIdx = pGcMsg->nextUpdIdx, mcodIdx, mcodSqCnt, fastOldAcrIdx, idx  = 0, nsId;
    bool            plpEvent = gLutPlpEvent;

    if (pGcMsg->acrCopy == FALSE)
    {
        pOldPbaBuf  = ACR_GET_OLD_PTR(pGcMsg->acrIdx);

        if (gFastOldAcrBmp == 0)
        {
            #if (GC_PERF_MONITOR)
            gGcPerfMon.noFastBmp++;
            #endif
            return;
        }
        else
        {
            fastOldAcrIdx   = pGcMsg->fastOldAcr = GET_FIRST_ACT_BIT_FROM_BMP(gFastOldAcrBmp);
            gFastOldAcrBmp &= ~(BIT(fastOldAcrIdx));
        }


        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        ASSERT((currIdx % ACR_MAX_TAA_OPERATE_CNT == 0));
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx].laa[0], &pOldPbaBuf->laa[currIdx], (sizeof(uint32_t) * ACR_MAX_TAA_OPERATE_CNT));
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx].nsId[0], &pOldPbaBuf->nsId[currIdx], (sizeof(uint8_t) * ACR_MAX_TAA_OPERATE_CNT));
        #else
        MEM_COPY(&gAcrFastOldPba[fastOldAcrIdx], &pOldPbaBuf->laa[currIdx], (sizeof(uint32_t) * ACR_MAX_TAA_OPERATE_CNT + ACR_MAX_TAA_OPERATE_CNT));
        #endif

        pGcMsg->acrCopy = TRUE;

        STAGE_GC_PERF_COUNTER(cGc_InsertCopyDone);
    }
    else
    {
        fastOldAcrIdx   = pGcMsg->fastOldAcr;
    }

    mcodSqCnt   = HalMcod_GetSqAvailableSize(gMcodSqMgr) / sizeof(McodSqEntry_t);

    while (pGcMsg->checkAuBmp)
    {
        if (!plpEvent) // run time
        {
            if (mcodSqCnt == 0)
            {
                gMcodCnt += cnt;
                return;
            }

            idx                 = GET_FIRST_ACT_BIT_FROM_BMP(pGcMsg->checkAuBmp);
            oldInfoIdx          = (idx + currIdx);
            // oldInfo             = pOldPbaBuf[oldInfoIdx];
            // nsId                = oldInfo.nsId;
            // laa                 = oldInfo.laa;
            nsId                = gAcrFastOldPba[fastOldAcrIdx].nsId[oldInfoIdx];
            laa                 = gAcrFastOldPba[fastOldAcrIdx].laa[oldInfoIdx];
            mcodIdx             = pGcMsg->mcodIdx[idx];
            xferEntry.laa       = laa;
            xferEntry.totalNlb  = 1;
            xferEntry.hostCmdId = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);
            xferEntry.nsId      = nsId;
            gcInfo.b.servAu     = idx;
            gcInfo.b.mcodIdx    = mcodIdx;
            gcInfo.b.opMode     = cMcodCmdCheck;
            error               = MCOD_CHECK(xferEntry, gMcodCmdInfo[mcodIdx], gcInfo);
            ASSERT(error == cEcNoError);

            pGcMsg->mcodIssueCnt++;
            mcodSqCnt--;
            cnt++;
        }
        else // plp
        {
            // subtract VAC
            uint16_t idx = GET_FIRST_ACT_BIT_FROM_BMP(pGcMsg->checkAuBmp), ru = pGcMsg->destRu;

            FTL_DecreaseVac(ru, 1, FTL_VAC_TYPE_IPC_PLP);

            Debug_Log(cLogSpor, cLogDebug, ("[SPOR] PassCheck: idx|%02x SRU|0x%04x checkBmp|%x issueBmp|%x\n",
            idx, ru, pGcMsg->checkAuBmp, pGcMsg->issueIdxBmp));
        }

        pGcMsg->checkAuBmp  &= ~(BIT(idx));
        pGcMsg->issueIdxBmp |=  (BIT(idx));
    }

    if (!plpEvent)
    {
        gMcodCnt += cnt;
        GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_MCOD_WAIT, pGcMsg);
    }
    else
    {
        GC_L2pMsgPopPush(pGcMsg->step, GC_MSG_POOL_MCOD_DELETE, pGcMsg);
    }
}

//-----------------------------------------------------------------------------
/**
    ACR - Delete mcod

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void ACR_ProcMcodDelete(GcL2pMsg_t* pGcMsg)
{
    McodGcInfo_t gcInfo   = {0};
    Error_t      error    = cEcNoError;
    uint32_t     cnt = 0, cmdIdx, mcodSqCnt, mcodIdx, delIdx;

    cmdIdx      = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);
    cmdIdx     += MAX_MCOD_HOST_CNT;
    mcodSqCnt   = HalMcod_GetSqAvailableSize(gMcodSqMgr) / sizeof(McodSqEntry_t);

    while (pGcMsg->issueIdxBmp)
    {
        // if ((mcodSqCnt == 0) || ((gMcodCnt + cnt) >= 24))
        if (mcodSqCnt == 0)
        {
            if (cnt)
            {
                HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t) * cnt);
                pGcMsg->mcodIssueCnt+= cnt;
                pGcMsg->mcodDoneCnt += cnt;
                pGcMsg->mcodDelCnt  += cnt;
                gMcodCnt += cnt;
            }

            #if (GC_PERF_MONITOR)
            if (mcodSqCnt == 0)
            {
                gGcPerfMon.noMcodSqCnt++;
            }
            #endif

            return;
        }

        delIdx  = GET_FIRST_ACT_BIT_FROM_BMP(pGcMsg->issueIdxBmp);
        mcodIdx = pGcMsg->mcodIdx[delIdx];

        if (gMcodCmdMap[mcodIdx] == WORD_MASK)
        {
            Debug_Log(cLogGc, cLogError, ("[ACR ] Insert not yet \n"));
            ASSERT(0);
        }

        gcInfo.b.mcodIdx    = mcodIdx;
        gcInfo.b.servAu     = delIdx;
        gcInfo.b.opMode     = cMcodCmdDelete;
        // error               = MCOD_DELETE(cmdIdx, mcodIdx, gcInfo);

        McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);

        if (NULL != pEntry)
        {
            UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], cmdIdx, gMcodCmdMap[mcodIdx])
            MCOD_UPDGCINFO(gcInfo);
        }
        else
        {
            ASSERT(0);
        }

        mcodSqCnt--;

        pGcMsg->issueIdxBmp &= ~(BIT(delIdx));

        ASSERT(error == cEcNoError);

        // pGcMsg->mcodDoneCnt++;
        // pGcMsg->mcodDelCnt++;

        ACR_FreeMcodId(mcodIdx);

        gMcodCmdInfo[mcodIdx]      = DWORD_MASK;
        gMcodCmdMap[mcodIdx]       = WORD_MASK;
        cnt++;
    }

    if (cnt)
    {
        pGcMsg->mcodIssueCnt+= cnt;
        pGcMsg->mcodDoneCnt += cnt;
        pGcMsg->mcodDelCnt  += cnt;

        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t) * cnt);
    }

    uint32_t checkAuBmp = pGcMsg->checkAuBmp, doneCnt = pGcMsg->mcodDoneCnt, dummyCnt = pGcMsg->mcodDummyCnt, destPool;

    pGcMsg->updIssue = pGcMsg->updDone = FALSE;

    ASSERT(pGcMsg->issueIdxBmp == 0);

    #if (GC_LUT_PERF_MONITOR)
    pGcMsg->time[5] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
    pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
    #endif

    if (checkAuBmp == 0)
    {
        ASSERT(ACR_MAX_TAA_OPERATE_CNT >= (doneCnt + dummyCnt));

        pGcMsg->updDoneCnt   += (doneCnt + dummyCnt);
        pGcMsg->nextUpdIdx   += (doneCnt + dummyCnt);
        pGcMsg->currUpdCnt   -= (doneCnt + dummyCnt);
        pGcMsg->mcodDelCnt    = 0;
        pGcMsg->mcodIssueCnt  = 0;
        pGcMsg->mcodDoneCnt   = 0;
        pGcMsg->mcodDummyCnt  = 0;
    }

    pGcMsg->updAuBmp = 0;

    if (pGcMsg->currUpdCnt == 0)
    {
        destPool = GC_MSG_POOL_WAIT_IPCC;
    }
    else
    {
        destPool = ((checkAuBmp != 0)? GC_MSG_POOL_MCOD_CHECK : GC_MSG_POOL_MCOD_INSERT);

        #if (MCOD_WRITE_ENABLE == TRUE)
        if (destPool == GC_MSG_POOL_MCOD_CHECK)
        {
            uint32_t chkCnt = CountNumberOfOnes(pGcMsg->checkAuBmp);
            pGcMsg->mcodDoneCnt  -= chkCnt;
            pGcMsg->mcodIssueCnt -= chkCnt;
        }
        #else
        destPool = GC_MSG_POOL_L2P_UPDATE_ISSUE;
        #endif
    }

    ASSERT(pGcMsg->mcodIssueCnt <= ACR_MAX_TAA_OPERATE_CNT);
    GC_L2pMsgPopPush(pGcMsg->step, destPool, pGcMsg);
    gMcodCnt += cnt;

    #if (GC_LUT_PERF_MONITOR)
    pGcMsg->time[4] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
    pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
    #endif
}

//-----------------------------------------------------------------------------
/**
    ACR - Wait mcod

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void ACR_ProcMcodWait(GcL2pMsg_t* pGcMsg)
{
    uint32_t destPool = GC_MSG_POOL_FREE, chkCnt = 0;

    if (pGcMsg->mcodIssueCnt == pGcMsg->mcodDoneCnt)
    {
        chkCnt = CountNumberOfOnes(pGcMsg->checkAuBmp);
        pGcMsg->mcodIssueCnt = pGcMsg->mcodDoneCnt = (chkCnt + pGcMsg->mcodDelCnt);
        pGcMsg->issueIdxBmp &= ~(pGcMsg->checkAuBmp);

        if (pGcMsg->updAuBmp != 0)
        {
            #if (ACR_TAA_ACCESS_ROOT == TRUE)
            destPool = GC_MSG_POOL_ROOT_ACCESS;
            #else

            destPool = GC_MSG_POOL_L2P_UPDATE_ISSUE;
            #endif

            #if (GC_LUT_PERF_MONITOR)
            pGcMsg->time[1] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
            pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
            #endif
        }
        else
        {
            uint32_t fastOldAcrIdx   = pGcMsg->fastOldAcr;

            pGcMsg->updDone  = TRUE;
            destPool = GC_MSG_POOL_MCOD_DELETE;

            gFastOldAcrBmp |= BIT(fastOldAcrIdx);

            // Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fast Old Acr Rel : %d\n", fastOldAcrIdx));
        }

        GC_L2pMsgPopPush(pGcMsg->step, destPool, pGcMsg);
    }
}
#endif

#if (ACR_TAA_ACCESS_ROOT == TRUE)
//-----------------------------------------------------------------------------
/**
    ACR - access root

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void ACR_ProcRootAccess(GcL2pMsg_t* pGcMsg)
{
    TaaSqEntry_t*   pTaaSq;
    AcrOldPba*      pOldPbaBuf  = NULL;
    FtlCMD_t        cmd = {0};
    uint64_t        taaAddr;
    uint32_t        validBmp = pGcMsg->updAuBmp, rootEntry, nsId, laa;
    uint16_t        taaCnt = gTaaCnt, index, rootBufIdx = pGcMsg->rootBufIdx, fastOldAcrIdx;

    if (rootBufIdx == BYTE_MASK)
    {
        if (ACR_FAST_PEEK_ROOT_TAA_JOB_CNT() != 0)
        {
            pGcMsg->rootBufIdx = rootBufIdx = ACR_TaaRootBufAloc();
            gAcrTaaRootBuf[rootBufIdx].gcMsgIdx = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);
            gAcrTaaRootBuf[rootBufIdx].maxCnt   = CountNumberOfOnes(validBmp);
        }
        else
        {
            return;
        }
    }

    // pOldPbaBuf      = ACR_GET_OLD_PTR(pGcMsg->acrIdx);
    cmd.opCode      = cLut_LookupRoot;
    cmd.rootBufIdx  = rootBufIdx;
    cmd.gc          = TRUE;
    fastOldAcrIdx   = pGcMsg->fastOldAcr;

    while (validBmp)
    {
        if (taaCnt < 9)
        {
            pGcMsg->updAuBmp = validBmp;
            gTaaCnt          = taaCnt;
            return;
        }

        pTaaSq  = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

        if (pTaaSq == NULL)
        {
            pGcMsg->updAuBmp = validBmp;
            gTaaCnt          = taaCnt;
            return;
        }

        index           = GET_FIRST_ACT_BIT_FROM_BMP(validBmp);
        // laa             = pOldPbaBuf->laa[index];
        // nsId            = pOldPbaBuf->nsId[index];
        laa             = gAcrFastOldPba[fastOldAcrIdx].laa[index];
        nsId            = gAcrFastOldPba[fastOldAcrIdx].nsId[index];
        rootEntry       = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
        taaAddr         = (uint64_t)&gFtlTable[rootEntry];
        cmd.index       = index;
        // Send TAA
        FTL_IssueTaaRandom(cTaaRandomRead, pTaaSq, cmd.all16, taaAddr, 0);
        validBmp &= ~(BIT(index));
        taaCnt--;
    }

    pGcMsg->updAuBmp = validBmp;
    gTaaCnt          = taaCnt;

    GC_L2pMsgPop(GC_MSG_POOL_ROOT_ACCESS, pGcMsg);
}
#endif

//-----------------------------------------------------------------------------
/**
    ACR - issue update l2p

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void ACR_ProcUpdateL2p(GcL2pMsg_t* pGcMsg)
{
    if ((ACR_FAST_PEEK_UPD_TAA_JOB_CNT() == 0) || (gTaaCnt < LUT_TAA_RSVD_CNT) || (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt <= 2))
    {
        #if (GC_PERF_MONITOR)
        if (ACR_FAST_PEEK_UPD_TAA_JOB_CNT() == 0)
        {
            gGcPerfMon.noTaaListCnt++;
        }

        if (gTaaCnt < LUT_TAA_RSVD_CNT)
        {
            gGcPerfMon.noTaaCnt++;
        }

        if (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt <= 2)
        {
            gGcPerfMon.noLogCnt++;
        }
        #endif
        return;
    }

    AcrOldPba*      pOldPbaBuf  = NULL;
    AcrTaaUpdBuf_t  data;
    AcrOldPba       pOldPbaAcr;
    AcrNewPba       newInfo, firstNewInfo;
    FtlCMD_t        cmd = {0};
    uint64_t        addr0, addr1, addr2;
    uint32_t        lba, entryIdx, fragId, entry, validBmp = pGcMsg->updAuBmp, updIdx = pGcMsg->nextUpdIdx, msgIdx, offset, lastEntry = DWORD_MASK, copyUncGroup = 0, updDoneCnt = pGcMsg->updDoneCnt;
    uint32_t        destPool, fastOldAcrIdx, rootBufIdx, taaCnt = 0, index, bufIdx, ce, maxCnt, nsId, nextIdx, chkCnt, dummyCnt = 0, msbEnable = gFtlMsbEnable, msbPba, update, lastNsId = DWORD_MASK, maxPlNum = gNfInfo.numPlane, fragNum = gNfInfo.numFrag;
    bool            alocBuf = FALSE, uncEvent;

    #if (VPINFO_ENABLE == TRUE)
    VPINFO_t vpInfo = pGcMsg->updVpInfo;
    #endif

    msgIdx = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);
    maxCnt = MIN(ACR_MAX_TAA_OPERATE_CNT, pGcMsg->currUpdCnt);

    pOldPbaBuf      = ACR_GET_OLD_PTR(pGcMsg->acrIdx);
    fastOldAcrIdx   = pGcMsg->fastOldAcr;

    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    MEM_COPY(&pOldPbaAcr.oldPba[0], &pOldPbaBuf->oldPba[updIdx], (sizeof(FtlFragPba4B_t) * ACR_MAX_TAA_OPERATE_CNT));
    if (msbEnable)
    {
        MEM_COPY(&pOldPbaAcr.oldMsb[0], &pOldPbaBuf->oldMsb[updIdx], (sizeof(uint8_t) * ACR_MAX_TAA_OPERATE_CNT));
    }

    copyUncGroup = updIdx / ACR_MAX_TAA_OPERATE_CNT;

    pOldPbaAcr.uncBmp[copyUncGroup] = pOldPbaBuf->uncBmp[copyUncGroup];

    MEM_COPY(&pOldPbaAcr.laa[0], &gAcrFastOldPba[fastOldAcrIdx].laa[0], (ACR_MAX_TAA_OPERATE_CNT * sizeof(uint32_t)));
    MEM_COPY(&pOldPbaAcr.nsId[0], &gAcrFastOldPba[fastOldAcrIdx].nsId[0], (ACR_MAX_TAA_OPERATE_CNT * sizeof(uint8_t)));
    #else
    MEM_COPY(&pOldPbaAcr, pOldPbaBuf, (sizeof(AcrOldPba) - (ACR_MAX_AU_CNT_PER_WL * sizeof(uint32_t)) - (ACR_MAX_AU_CNT_PER_WL * sizeof(uint8_t))));
    MEM_COPY(&pOldPbaAcr.laa[0], &gAcrFastOldPba[fastOldAcrIdx], (ACR_MAX_AU_CNT_PER_WL * sizeof(uint32_t)) + (ACR_MAX_AU_CNT_PER_WL * sizeof(uint8_t)));
    #endif

    gFastOldAcrBmp |= BIT(fastOldAcrIdx);

    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    rootBufIdx = pGcMsg->rootBufIdx;
    #endif

    uncEvent     = pOldPbaAcr.uncBmp[copyUncGroup]? TRUE : FALSE;
    firstNewInfo = ACR_GetFirstNewPba(pGcMsg, 0);

    while (validBmp)
    {
        index       = GET_FIRST_ACT_BIT_FROM_BMP(validBmp);
        lba         = (pOldPbaAcr.laa[index]);
        nsId        = (pOldPbaAcr.nsId[index]);

        #if (ACR_TAA_ACCESS_ROOT == TRUE)
        fragId      = gAcrTaaRootBuf[rootBufIdx].fragId[index];
        #else

        if (nsId != lastNsId)
        {
            lastNsId = nsId;
            #if (TCG_ENABLE)
            entry    = lastEntry = (nsId != FTL_TCG_NSID)? FTL_ROOT_START_ENTRY(nsId) : 0;
            #else
            entry    = lastEntry = FTL_ROOT_START_ENTRY(nsId);
            #endif
        }
        else
        {
            entry   = lastEntry;
        }

        #if (TCG_ENABLE)
        if (nsId != FTL_TCG_NSID)
        {
        #endif
            entry   += (lba >> FTL_ENTRY_COUNT_BIT);
            fragId   = gFtlTable[entry];
        #if (TCG_ENABLE)
        }
        else
        {
            fragId   = FTL_TCG_FRAG + (lba >> FTL_ENTRY_COUNT_BIT);
        }
        #endif

        #endif

        #if (VPINFO_ENABLE == TRUE)
        newInfo = ACR_GetNewPba(firstNewInfo, (index + updDoneCnt), fragNum, vpInfo);
        #else
        newInfo = ACR_GetNewPba(firstNewInfo, (index + updDoneCnt), maxPlNum, fragNum);
        #endif
        update  = TRUE;

        BEGIN_GC_PERF_COUNTER();

        // if (CountNumberOfOnes(validBmp) != 1)
        // {
        //     chkCnt  = maxCnt - index - 1;

        //     while (chkCnt--)
        //     {
        //         nextIdx = GET_FIRST_ACT_BIT_FROM_BMP((validBmp & ~(BIT(index))));

        //         if ((pOldPbaAcr.laa[nextIdx]            == lba) &&
        //             (pOldPbaAcr.nsId[nextIdx]           == nsId) &&
        //             (pOldPbaAcr.oldPba[nextIdx].all32   == pOldPbaAcr.oldPba[index].all32) &&
        //             (pOldPbaAcr.oldMsb[nextIdx]         == pOldPbaAcr.oldMsb[index]))
        //         {
        //             TraceLogGcCommonInfo_t traceLogInfo = {0};

        //             traceLogInfo.dw[0] = pGcMsg->updPu;
        //             traceLogInfo.dw[1] = pGcMsg->acrIdx;
        //             traceLogInfo.dw[2] = LEH_TO_DIE(pOldPbaAcr.oldPba[index].b.lun, pOldPbaAcr.oldPba[index].b.ce, pOldPbaAcr.oldPba[index].b.ch);
        //             traceLogInfo.dw[3] = pOldPbaAcr.oldPba[index].b.block;
        //             traceLogInfo.dw[4] = pOldPbaAcr.oldPba[index].b.wl;
        //             traceLogInfo.dw[5] = pOldPbaAcr.oldPba[index].b.pageType;
        //             traceLogInfo.dw[6] = pOldPbaAcr.oldPba[index].b.plane;
        //             traceLogInfo.dw[7] = pOldPbaAcr.oldPba[index].b.clst;
        //             traceLogInfo.dw[8] = pOldPbaAcr.laa[index];

        //             #if (LUT_TRACELOG_ENABLE)
        //             TRACELOG_RECORD_INFO(cTrAcrHitSameLaa, &traceLogInfo, (sizeof(uint32_t) * 9));
        //             #endif

        //             Debug_Log(cLogGc, cLogInfo, ("[ACR ] PU|%3x ACR|%d Old PU|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d LAA|%x Hit@@\n",
        //                             pGcMsg->updPu,
        //                             pGcMsg->acrIdx,
        //                             LEH_TO_DIE(pOldPbaAcr.oldPba[index].b.lun, pOldPbaAcr.oldPba[index].b.ce, pOldPbaAcr.oldPba[index].b.ch),
        //                             pOldPbaAcr.oldPba[index].b.block,
        //                             pOldPbaAcr.oldPba[index].b.wl,
        //                             pOldPbaAcr.oldPba[index].b.pageType,
        //                             pOldPbaAcr.oldPba[index].b.plane,
        //                             pOldPbaAcr.oldPba[index].b.clst,
        //                             pOldPbaAcr.laa[index]));

        //             validBmp &= ~(BIT(nextIdx));

        //             dummyCnt++;
        //         }
        //     }
        // }

        if (fragId > FTL_FRAG_COUNT)
        {
            if (newInfo.newPba.b.block < FTL_BLOCK_NUM) dummyCnt++;
        }
        else
        {
            #if (ACR_MSB_CHK_AT_LUT == TRUE)
            if (msbEnable)
            {
                msbPba = (FTL_MSB_CHK_BMP(fragId, entryIdx))? 1 : 0;
                if (pOldPbaAcr.oldMsb[index] != msbPba)
                {
                    update = FALSE;
                    dummyCnt++;
                }
            }
            #endif

            if (update == TRUE)
            {
                if (alocBuf == FALSE)
                {
                    bufIdx  = ACR_TaaListBufAloc();
                    ASSERT(bufIdx < ACR_MAX_TAA_UPD_BUF_CNT);
                    alocBuf = TRUE;
                }

                if ((uncEvent) && (pOldPbaAcr.uncBmp[copyUncGroup] & BIT(index)))
                {
                    newInfo.newPba.all32    = FTL_UNC;
                    newInfo.newMsb          = 0;

                    Debug_Log(cLogGc, cLogInfo, ("[ACR ] Idx|%3d NS|%2d LAA|%x ofst|%2d unc!\n", pGcMsg->acrIdx, pOldPbaAcr.nsId[index], pOldPbaAcr.laa[index], (index + updIdx)));
                }

                entryIdx    = FTL_GET_2N_MOD(lba, FTL_ENTRY_COUNT);

                if (!msbEnable) FTL_UpdateAcrLog(fragId ,entryIdx , newInfo.newPba.all32, newInfo.newMsb, bufIdx, taaCnt);

                data.taaAdr[taaCnt] = (uint64_t)TAA_ADDR_CONVERT(FTL_PBA_ADDR(fragId, entryIdx));
                data.oldPba[taaCnt] = pOldPbaAcr.oldPba[index];
                data.newPba[taaCnt] = newInfo.newPba;

                if (msbEnable)
                {
                    data.oldMsb[taaCnt] = pOldPbaAcr.oldMsb[index];
                    data.newMsb[taaCnt] = newInfo.newMsb;
                }

                #if (ACR_OLD_INFO_DEBUG_MSG)
                Debug_Log(cLogGc, cLogInfo, ("[ACR ] ACR|%8d Old PU|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d LAA|%x\n",
                                pGcMsg->acrIdx,
                                LEH_TO_DIE(pOldPbaAcr.oldPba[index].b.lun, pOldPbaAcr.oldPba[index].b.ce, pOldPbaAcr.oldPba[index].b.ch),
                                pOldPbaAcr.oldPba[index].b.block,
                                pOldPbaAcr.oldPba[index].b.wl,
                                pOldPbaAcr.oldPba[index].b.pageType,
                                pOldPbaAcr.oldPba[index].b.plane,
                                pOldPbaAcr.oldPba[index].b.clst,
                                pOldPbaAcr.laa[index]));
                #endif
                taaCnt++;
            }
        }
        validBmp &= ~(BIT(index));
    }

    if (dummyCnt)
    {
        //Decrease destination vac immediately
        FTL_DecreaseVac(pGcMsg->destRu, dummyCnt, FTL_VAC_TYPE_IPC_ACRUPD);
    }

    pGcMsg->updIssue = TRUE;

    if (taaCnt)
    {
        TaaSqEntry_t* pTaaSq = NULL;

        pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

        if (pTaaSq != NULL)
        {
            uint32_t copySize = (msbEnable == FALSE)? (sizeof(AcrTaaUpdBuf_t) - (sizeof(uint8_t) * 2 * ACR_MAX_TAA_OPERATE_CNT)) : sizeof(AcrTaaUpdBuf_t);

            MEM_COPY(&gAcrTaaUpdBuf[bufIdx].taaAdr[0], &data.taaAdr[0], copySize);
            MEM_CLR(&pTaaSq->field.WR_RD_DATA_OR_MASK, (sizeof(uint32_t) * 3));

            cmd.opCode      = cLut_AcrUpdate;
            cmd.taaBufIdx   = bufIdx;
            cmd.gcMsgIdx    = GC_GET_IDX_FROM_L2P_MSG(pGcMsg);

            addr0 = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)&gAcrTaaUpdBuf[bufIdx].taaAdr[0]));  // L2P addr
            addr1 = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)&gAcrTaaUpdBuf[bufIdx].oldPba[0]));  // expect Buffer Addr(old pba)
            addr2 = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)&gAcrTaaUpdBuf[bufIdx].newPba[0]));  // new pba(buffer)

            pTaaSq->field.FUNCTION  = cTaaListTestSet;
            pTaaSq->field.LIST_LEN  = taaCnt;
            pTaaSq->field.CMD_ID    = cmd.all16;
            pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
            pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
            pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
            pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);
            pTaaSq->field.ADDR_2    = U64_TO_U32_L(addr2);
            pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(addr2);

            HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
            gTaaCnt--;
        }
        else
        {
            Debug_Log(cLogGc , cLogError, ("[ACR ] pTaaSq == NULL\n"));
            ASSERT(0);
        }
        pGcMsg->updDone = FALSE;
        destPool        = GC_MSG_POOL_L2P_UPDATE_ISSUE;
    }
    else
    {
        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        uint32_t currUpdCnt = pGcMsg->currUpdCnt;

        pGcMsg->updIssue = pGcMsg->updDone = FALSE;

        if (currUpdCnt >= ACR_MAX_TAA_OPERATE_CNT)
        {
            currUpdCnt -= ACR_MAX_TAA_OPERATE_CNT;
        }
        else
        {
            currUpdCnt = 0;
        }

        if (currUpdCnt == 0)
        {
            destPool = gAcrUseMcod? GC_MSG_POOL_MCOD_DELETE : GC_MSG_POOL_WAIT_IPCC;
        }
        else
        {
            pGcMsg->currUpdCnt      = currUpdCnt;
            pGcMsg->updDoneCnt     += ACR_MAX_TAA_OPERATE_CNT;
            pGcMsg->nextUpdIdx     += ACR_MAX_TAA_OPERATE_CNT;
            pGcMsg->mcodDummyCnt    = 0;
            pGcMsg->updAuBmp        = 0;

            destPool = GC_MSG_POOL_MCOD_INSERT;

            Debug_Log(cLogGc, cLogDebug, ("[ACR ] SRU|0x%4x currUpdCnt|%d QQ\n", pGcMsg->destRu, currUpdCnt));
        }
        #else
        pGcMsg->updDone = TRUE;
        destPool        = gAcrUseMcod? GC_MSG_POOL_MCOD_DELETE : GC_MSG_POOL_WAIT_IPCC;
        #endif
    }

    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    gAcrTaaRootBuf[rootBufIdx].maxCnt = gAcrTaaRootBuf[rootBufIdx].doneCnt = 0;
    ACR_TaaRootBufRel(rootBufIdx);
    #endif

    #if (GC_LUT_PERF_MONITOR)
    pGcMsg->time[2] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
    pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
    #endif

    if (destPool == GC_MSG_POOL_L2P_UPDATE_ISSUE)
    {
        GC_L2pMsgPop(destPool, pGcMsg);
    }
    else
    {
        GC_L2pMsgPopPush(pGcMsg->step, destPool, pGcMsg);
    }
}

//-----------------------------------------------------------------------------
/**
    ACR - Send Ipcc to Buffer Core

    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
void ACR_WaitSendIpcc(GcL2pMsg_t* pGcMsg)
{
    uint32_t* pEntry  = NULL;

    if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqGcReq], sizeof(uint32_t))) != NULL)
    {
        *pEntry = pGcMsg->acrIdx;

        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqGcReq], sizeof(uint32_t));

        gGcActInfo.acrUpdCnt--;
        #if (GC_PERF_MONITOR)
        gCurrAcrServiceCnt++;
        #endif

        #if (GC_LUT_PERF_MONITOR)
        pGcMsg->time[6] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
        pGcMsg->time[7] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->startTick);
        #endif

        GC_L2pMsgPushTail(GC_MSG_POOL_FREE, pGcMsg);
    }
    else
    {
        GC_L2pMsgPushTail(GC_MSG_POOL_WAIT_IPCC, pGcMsg);
    }
}

//-----------------------------------------------------------------------------
/**
    ACR - Process l2P update request
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void ACR_ProcUpdateReq(void)
{
    if (gGcActInfo.acrUpdCnt == 0) return;

    bool     acrUseMcod = gAcrUseMcod;
    uint16_t pool = (acrUseMcod)? GC_MSG_POOL_MCOD_DELETE : GC_MSG_POOL_MCOD_INSERT;

    do
    {
        GcL2pMsg_t* pGcMsg = NULL;
        uint32_t    cnt;

        cnt = gGcL2pMsgInfo.msgCnt[pool];

        if (cnt)
        {
            pGcMsg = gGcL2pMsgInfo.head[pool];

            if (pool == GC_MSG_POOL_WAIT_IPCC)
            {
                GC_L2pMsgPop(GC_MSG_POOL_WAIT_IPCC, pGcMsg);
            }

            BEGIN_GC_PERF_COUNTER();
            gCbfAcrUpd_Service[pGcMsg->step](pGcMsg);
            STAGE_GC_PERF_COUNTER(pGcMsg->step);
        }

        if ((acrUseMcod == FALSE) && (pool == GC_MSG_POOL_MCOD_INSERT))
        {
            #if (ACR_TAA_ACCESS_ROOT == TRUE)
            pool = GC_MSG_POOL_ROOT_ACCESS;
            #else
            pool = GC_MSG_POOL_L2P_UPDATE_ISSUE;
            #endif
        }
        else
        {
            pool++;
        }
    } while (pool < GC_MSG_POOL_COUNT);
}
#endif
