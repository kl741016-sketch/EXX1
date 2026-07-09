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
#include "SharedVarsSoc.h"
#include "MemoryMapR8.h"
#include "Ftl.h"
#include "Taa.h"
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "FirmwareConfig.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "Multichunk.h"
#include "Fio.h"
#include "LutMain.h"
#include "LutProcessorIpc.h"
#include "Gc.h"
#include "Dram.h"
#if (!CHK_FW_TYPE(FW_AGING))
#include "Trim.h"
#endif

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    #include "Raid.h"
#endif
#include "LutMsg.h"
#include "LutMain.h"

#include "SsLog.h"
#if (PLP_SERVICE_TEST)
#include "RegUmctl2Mp.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#endif
#include "HalTimer.h"

#if (LUT_TRACELOG_ENABLE == TRUE)
#include "TraceLogRecord.h"
#endif

#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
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
//--------  One Time Init  --------
static void             FTL_GlobalVarAlloc(void);
static void             FTL_GlobalVarInit(InitBootMode_t initMode);
void                    FTL_InitHeader(void);
void                    FTL_InitLink(void);
void                    FTL_InitFreeTable(InitBootMode_t initMode);
uint32_t                FTL_RebuildTable(void);
uint32_t                FTL_RebuildStart(void);
uint32_t                FTL_RebuildLastLog(void);
void                    FTL_InitDramTable(void);
//---------------------------------
// Root Function.
//void                    FTL_LookupRoot(MsgUpdtL2P_t* pMsg);
void                    FTL_UpdateLink(uint32_t tableId, uint32_t fragId , uint32_t lba, uint32_t nsId);

// Host write done
void                    FTL_TaaWriteDone(MsgUpdtL2P_t* pMsg);
// UNC
void                    FTL_DecreaseUnc(uint32_t value);

// Test Function
MsgL2P_t                FTL_InsertMsgPBATest(uint32_t laa, uint32_t nsId,uint32_t blk,uint32_t die ,uint32_t page ,uint32_t ofst , uint32_t cnt ,uint32_t rid);

// Dump Function
void                    FTL_DumpLink(FtlFragLink_t* link , int idx);
void                    FTL_DumpLog(uint32_t idx , FtlLog_t* pLog);
void                    FTL_DumpFtlTable(uint16_t pool, uint32_t cnt, uint32_t nsId);
void                    FTL_DumpFragmentPba4BDetail(FtlFragPba4B_t fragPba4B , uint8_t msbCe , uint8_t uncRead);
void                    FTL_SetNsidRootStartIdx(InitBootMode_t initMode);
void                    FTL_TraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
// -------------------------- GlobalVarAlloc ------------------
uint64_t                gFtlFragStartAddr;

// -------------------------- Point ---------------------------
FtlFragPba4B_t*         gFtlWritePba;
FtlFragPba4B_t*         gFtlReadPba;
AUXFtl_t*               gFtlAuxBufAddr;
uint32_t*               gFtlSRUVac;
FtlFragLink_t*          gFtlLink;       // FINFO 3 9
FtlFrag_t*              gFragBuffer;
uint32_t*               gDbgVac;
SlcBadBlock_t*          gSlcBadBlk;
FtlTaaInfo_t*           gFtlTaaInfo;
FtlFragPba4B_t*         gUnmap;
FtlFragPba4B_t*         gUnc;
FtlNsidNode_t*          gFtlNsidNode;

// ----------------- Uint  -----------------------------
uint32_t*               gTrimESN;

// ----------------- Admin GetLogPage  -----------------
FtlAdminLogPageEntry_t* gAdminLogPageBuffer;

//-------------------Admin GetNandBlockMgr Info---------
#if (SRS_NANDVUC_BLKMGRINFO == TRUE)
NandBlockMgrInfo_t*     gAdminNandBlockMgrBuffer;
#endif

// ----------------- Share Buff  -----------------------
ruMgrPuRuNode_t*        gRuNode;
ruMgrSruNode_t*         gSRuNodeBuff;
parallelUintMgr_t*      gPuMgr;
PlacementMgr_t*         gPlmtMgr;
uint8_t*                gRuPlBM;

// ----------------- Uint  -----------------------------
uint32_t*               gFtlTableAll;
uint32_t*               gFtlTable;                                  //free,root and trim table queues save buffer
uint32_t*               gFtlMsbBmp;
uint16_t*               gFtlRelRu;

// ------------------------------------------------------------
TimerTick_t             gLastTickLut;
UncInfo_t               gUncInfo;
uint32_t                gTimerLut;
uint16_t                gTaaCnt;
uint8_t                 gLutProcShutdown;
uint8_t                 gStopBgTrim;
uint8_t                 gDebug;

Pba_t*                  gPbaBuffer;
Pba_t                   gPbaFastBuffer[NUMBER_OF_HW_IO_CMD];

FtlPorTblInfo_t         gFtlPorInfo;
FtlQueueInfo_t          gFtlQueueInfo[FTL_ROOT_TABLE_POOL];
FtlQueueInfo_t          gFtlNsidInfo;
FtlHeaderInfo_t         gFtlCurHdr[MINIRU_STATE_MAX];
TrimInfo_t              gTrimInfo;
uint32_t                gNuse[FTL_NS_COUNT];
uint32_t                gFormatCleanAll = 0;
uint32_t                gNsidStartIdx[FTL_NS_COUNT];
uint8_t                 gPorRaidRetryCnt;
uint32_t                gPorReadBadRu[FTL_POR_GRUOP];
uint8_t                 gPorReadBadDie[MINISRU_PER_DIE * FTL_POR_GRUOP] = {0};

#if (POR_FTL_RAID_RECOV_DEBUG_TEST)
uint8_t                 gPorFtlRaidTest[4];
Paa_t                   gMiniPaaLastLog;
Paa_t                   gMiniPaaFtlTable;
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-------- region Init---------
/**
    One Time Initialization for FTL Sub-System

    @param[in]  initMode   boot mode option

    @return     error code
**/
//-----------------------------------------------------------------------------
#define start (tick = HalTimer_ReadGlobalTimerTick())
#define end   (Debug_Printf("[FIO]%d- %dms\n", i++, (uint32_t)HalTimer_GetElapsedTimeMsec(tick)))
Error_t FTL_OneTimeInit(InitBootMode_t initMode)
{
    FTL_GlobalVarAlloc();
    FTL_GlobalVarInit(initMode);

    FTL_InitHeader();
    if(initMode != cInitBootFwUpdated)
    {
        FTL_InitLink();
        FTL_InitFreeTable(initMode);
    }
    return cEcNoError;
}

DRAM_CODE static void FTL_GlobalVarAlloc(void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    uint64_t ddrStartAddr, alocSize;
    uint32_t ddrTblAddr;
    uint32_t* ftlFrag;

    alocSize      = ((uint64_t)FTL_FRAG_COUNT * FTL_ENTRY_COUNT * sizeof(uint32_t)) + ((uint64_t)FTL_FLUSH_OVERLIMIT);
    ddrStartAddr  = ((uint64_t)pFwCfg->ddrInfo.size * MBYTE) - alocSize;
    ddrTblAddr    = (ddrStartAddr < (3 * GBYTE)) ? (uint32_t)ddrStartAddr : (3 * GBYTE);
    ddrTblAddr   -= (FTL_TABLE_ALLSIZE + FTL_FLUSH_OVERLIMIT);
    //-----------------------------------------------  DTCM  -----------------------------------------------
    gFtlTaaInfo            = (FtlTaaInfo_t*)           MEM_AllocItcm(                       sizeof(FtlTaaInfo_t)   * NUMBER_OF_HW_IO_CMD                        , 8);
    gFtlRelRu              = (uint16_t*)               MEM_AllocItcm(                       sizeof(uint16_t)       * FTL_REL_RU_IDX                             , 8);
    gUnmap                 = (FtlFragPba4B_t*)         MEM_AllocDtcm(                       sizeof(FtlFragPba4B_t)  * FTL_TAA_MAX_XFER_COUNT                    , 4);
    gUnc                   = (FtlFragPba4B_t*)         MEM_AllocDtcm(                       sizeof(FtlFragPba4B_t)  * FTL_TAA_MAX_XFER_COUNT                    , 4);
    gFtlNsidNode           = (FtlNsidNode_t*)          MEM_AllocDtcm(                       sizeof(FtlNsidNode_t)   * FTL_NS_COUNT                        , 4);
    //-----------------------------------------------  DRAM  -----------------------------------------------
    //----------------------  Table Start Address-- ----------------------
    gFtlFragStartAddr      = (ddrStartAddr + FTL_TAA_START_CONVERT);
    gFtlTableAll           = (uint32_t*)(ddrTblAddr + DIRECT_DRAM_ADDR);
    //----------------------  POR save data.  End   ----------------------
    gFtlAuxBufAddr         = (AUXFtl_t *)              MEM_AllocSids(                       sizeof(AUXFtl_t)       * FTL_DIE_PER_MAXAU                          , 8);
    gSlcBadBlk             = (SlcBadBlock_t*)          MEM_AllocSids(                       sizeof(SlcBadBlock_t)  * FTL_SLC_RU_CNT * SRU_PER_MINI_CNT          , 8);
    gTrimESN               = (uint32_t*)               DDR_AllocBuffer("gTrimESN"         , sizeof(uint32_t)       * FTL_HOST_FRAG_COUNT                        , 8);

    gFragBuffer            = (FtlFrag_t*)              DDR_AllocBuffer("gFragBuffer"      , sizeof(FtlFrag_t)                                                   , 8);
    gDbgVac                = (uint32_t*)               DDR_AllocBuffer("gDbgVac"          , sizeof(uint32_t)       * FTL_BLOCK_NUM                              , 8);
    //-----------------------------------------------   IDS  -----------------------------------------------
    gPbaBuffer             = (Pba_t*)                  MEM_AllocSids(                       sizeof(Pba_t)          * NUMBER_OF_HW_IO_CMD * FTL_MAX_PBA_PER_CMD  , 8);
    gFtlWritePba           = (FtlFragPba4B_t*)         MEM_AllocSids(                       FTL_TAA_BUFFER_SIZE                                                 , 8);
    gFtlReadPba            = (FtlFragPba4B_t*)         MEM_AllocSids(                       FTL_TAA_BUFFER_SIZE                                                 , 8);
    ftlFrag                = (uint32_t*)               MEM_AllocSids(                       FTL_TABLE_SIZE                                                      , 8);
    MEM_CLR(ftlFrag, FTL_TABLE_SIZE);

    //------------------------------------------------------------------------------------------------------

    gFtlTable              = &gFtlTableAll[0];
    gFtlMsbBmp             = (uint32_t*)((uint32_t)gFtlTable + FTL_TABLE_SIZE);//&gFtlTableAll[FTL_TABLE_IDX];
    gFtlLink               = (FtlFragLink_t*)((uint32_t)gFtlMsbBmp + FTL_MSB_SIZE);// &gFtlTableAll[(FTL_TABLE_IDX + FTL_MSB_IDX)];
    gFtlTable              = ftlFrag; //&gFtlTableAll[0];
    //---------- Share Table for Data / BufferMgr ---------
    smDramC0FtlFragTblAddr = (uint64_t) gFtlFragStartAddr;
    smDramC0FtlRootTblAddr = (uint64_t) gFtlTable;
    smDramC0FtlRootIdxAddr = (uint32_t) HalCpu_GetAxiAddr((uint32_t)&gNsidStartIdx[0]);
    smDramC0FtlMsbBmpAddr  = (uint32_t) gFtlMsbBmp;
    // smDramC0SlcBadBlkAddr  = HalCpu_GetAxiAddr((uint64_t)gSlcBadBlk);
    smDramC0SlcBadBlkAddr  = (uint64_t) gSlcBadBlk;

    //---------- Share Table form BufferMgr ---------------
    gPlmtMgr               = (PlacementMgr_t*)smPlmtMgr;

    gRuPlBM                = (uint8_t* )smRuPlBM;
    gRuNode                = (ruMgrPuRuNode_t*)smRuNode;
    gSRuNodeBuff           = (ruMgrSruNode_t*)smSRuNodeBuff;
    gPuMgr                 = (parallelUintMgr_t*)smPuMgr;

    //--------------Lut Admin LogPage Buffer-------------------
    gAdminLogPageBuffer    = (FtlAdminLogPageEntry_t*) smAdminLogPageStartAddr;
    #if(SRS_NANDVUC_BLKMGRINFO == TRUE)
    gAdminNandBlockMgrBuffer = (NandBlockMgrInfo_t*) smAdminLogPageStartAddr;
    #endif

    Debug_Log( cLogFtl,cLogInfo, ("[FTL ] F|0x%2X.%8X R|0x%8X MSB|0x%8X Link|0x%8X\n",
        U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
        smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr, gFtlLink));
}

//-----------------------------------------------------------------------------
/**
    Global Variable Initialization

    @param[in]  initial value
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void FTL_GlobalVarInit(InitBootMode_t initMode)
{
    uint32_t cMini_Ru_Per_PU = MINISRU_PER_PU;
    //-----------------------------------------------  DTCM  -----------------------------------------------
    if(initMode != cInitBootFwUpdated)
    {
        MEM_CLR(&gFtlCurHdr[0]                             , sizeof(FtlHeaderInfo_t)   * MINIRU_STATE_MAX);
        MEM_CLR(&gFtlQueueInfo                             , sizeof(FtlQueueInfo_t)    * FTL_ROOT_TABLE_POOL);
    }
    else
    {
        MEM_CLR(gFtlAuxBufAddr                             , sizeof(AUXFtl_t)          * FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM * FTL_FRAG_NUM);
    }
    MEM_CLR(&gPbaFastBuffer[0]                             , sizeof(Pba_t)             * NUMBER_OF_HW_IO_CMD);
    MEM_CLR(gNuse                                          , sizeof(uint32_t)          * FTL_NS_COUNT);
    MEM_CLR(&gUncInfo                                      , sizeof(UncInfo_t));
    MEM_SET(gUnmap                                   ,0xFF , sizeof(FtlFragPba4B_t)    * FTL_TAA_MAX_XFER_COUNT);

    MEM_CLR(&gNsidStartIdx[0]                              , sizeof(uint32_t)          * FTL_NS_COUNT);
    MEM_CLR(&gFtlNsidNode[0]                               , sizeof(FtlNsidNode_t)     * FTL_NS_COUNT);

    //-----------------------------------------------  DRAM  -----------------------------------------------
    if(initMode != cInitBootFwUpdated)
    {
        // Lut_ProcMemSet((uint32_t)gFtlTableAll              , (FTL_TABLE_ALLSIZE + FTL_FLUSH_OVERLIMIT)                                  , 0);
        Lut_ProcMemSet((uint32_t)gFtlTable                 , FTL_TABLE_SIZE                                                             , DWORD_MASK);
    }
    // Lut_ProcMemSet((uint32_t)gFragBuffer        , ALIGN_CEIL(sizeof(FtlFrag_t)                                                     , 8) , 0);
    // Lut_ProcMemSet((uint32_t)gTrimESN           , ALIGN_CEIL(sizeof(uint32_t)          * FTL_FRAG_COUNT                            , 8) , 0);
    // Lut_ProcMemSet((uint32_t)gSlcBadBlk         , ALIGN_CEIL(sizeof(SlcBadBlock_t)     * FTL_SLC_RU_CNT * SRU_PER_MINI_CNT         , 8) , 0);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
    //-----------------------------------------------   IDS  -----------------------------------------------
    MEM_CLR(gSlcBadBlk                          , ALIGN_CEIL(sizeof(SlcBadBlock_t)     * FTL_SLC_RU_CNT * SRU_PER_MINI_CNT         , 8));

    MEM_CLR(gFtlRelRu                           , ALIGN_CEIL(sizeof(uint16_t)          * FTL_REL_RU_IDX                            , 8));
    MEM_CLR(gPbaBuffer                          , ALIGN_CEIL(sizeof(Pba_t)             * NUMBER_OF_HW_IO_CMD * FTL_MAX_PBA_PER_CMD , 8));
    // MEM_CLR(gFtlReadPba                                    , sizeof(FtlFragPba4B_t)    * FTL_PBA_BUFFER_CNT);
    MEM_SET(gFtlWritePba            , 0xFF                 , sizeof(FtlFragPba4B_t)    * FTL_PBA_BUFFER_CNT);

    //------------------------------------------------------------------------------------------------------
    HalCpu_InsertDataMemoryBarrier();

    for(uint32_t i = 0 ; i < FTL_TAA_MAX_XFER_COUNT ;i++)
    {
        gUnc[i].all32 = FTL_UNC;
    }

    for(uint32_t i = 0 ; i < (FTL_SLC_RU_CNT * SRU_PER_MINI_CNT); i++)
    {
        gSlcBadBlk[i].remainCnt = cMini_Ru_Per_PU;
        gSlcBadBlk[i].raidPu    = cMini_Ru_Per_PU;
    }

    for(uint32_t i = 0 ; i < FTL_POR_GRUOP; i++)
    {
        gPorReadBadRu[i] = DWORD_MASK;
    }

    FTL_InitPorInfo();
    gFtlPorInfo.retryCnt = 0;
    gPorRaidRetryCnt     = 0;

    gDebug                 = FTL_LOG_DEBUG;
    gLastTickLut           = 0;
    gTimerLut              = 0;
    gLutProcShutdown       = FALSE;
    smMaxEsn               = 0;
    smTrimTag              = FALSE;
    gStopBgTrim            = FALSE;
    FTL_SetNsidRootStartIdx(initMode);

    MEM_CLR(&gTrimInfo.trimEsn, sizeof(TrimInfo_t));
    Debug_Log( cLogFtl,cLogError, ("[FTL ] Size L2P|%2X.%8X Root|%8X Msb|%8X\n",
        U64_TO_U32_H(gFtlPorInfo.size), U64_TO_U32_L(gFtlPorInfo.size),
        FTL_TABLE_SIZE, (sizeof(uint32_t) * FTL_FRAG_COUNT * (FTL_ENTRY_COUNT >> 5))));
}

DRAM_CODE void FTL_InitVac(void)
{
    gFtlSRUVac = (uint32_t*)MEM_AllocDtcm(sizeof(uint32_t) * FTL_BLOCK_NUM , 4);
    MEM_CLR(gFtlSRUVac, sizeof(uint32_t) * FTL_BLOCK_NUM);
    smSruVac = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gFtlSRUVac);
}

DRAM_CODE void FTL_InitHeader(void)
{
    for(uint8_t i = MINIRU_STATE_FREE; i < MINIRU_STATE_MAX; i++) // MINIRU_STATE_POR
    {
        gFtlCurHdr[i].blk = MINI_MASK;
    }
}
DRAM_CODE void FTL_InitLink(void)
{
    uint32_t cFtl_Frag_Cnt = FTL_HOST_FRAG_COUNT;
    for (uint32_t index = 0; index < cFtl_Frag_Cnt; index++)
    {
        gFtlLink[index].tableId    = FTL_TABLE_ID_FREE;
        gFtlLink[index].tableEntry = 0;
    }
}
DRAM_CODE void FTL_InitFreeTable(InitBootMode_t initMode)
{
    uint64_t index;

    Debug_Log(cLogFtl, cLogDebug, ("[FTL] init free  FTL_TCG_FRAG|%x \n", FTL_HOST_FRAG_COUNT));

    for (index = 0; index < FTL_HOST_FRAG_COUNT; index++)
    {
        FTL_PushQueue(FTL_FREE_TABLE_POOL, index);

        if (index % (FTL_HOST_FRAG_COUNT / 10) == 0) Debug_Log(cLogFtl, cLogInfo, ("[FTL] init free pool idx|%d.%d \n", index));

    }

    // 3g after size move to media Init
    if (SYSINFO->d.FtlData.d.PorQbtTag != SI_TAG_QBT)
    {
        FTL_InitDramTable();
    }
}

DRAM_CODE void FTL_InitDramTable(void)
{
    uint64_t addr, size;
    addr = gFtlFragStartAddr;
    size = (uint64_t)sizeof(FtlFrag_t) * (uint64_t)FTL_FRAG_COUNT;

    Lut_ProcMemSet(addr, size, DWORD_MASK);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
}

DRAM_CODE void FTL_InitNsid(void)
{
    uint16_t nsid;

    FTL_NSID_HEAD = FTL_NSID_TAIL = WORD_MASK;
    FTL_NSID_CNT = 0;
    for(nsid = 0; nsid < FTL_NS_COUNT; nsid++)
    {
        FTL_NODE_PREV(nsid) = FTL_NODE_NEXT(nsid) = WORD_MASK;
    }
}

void FTL_NsidPop(uint16_t nsid)
{
    uint16_t prevNsid, nextNsid;
    if (FTL_NSID_CNT == 0) ASSERT(0);

    if (FTL_NSID_CNT > 1)
    {
        prevNsid = FTL_NODE_PREV(nsid);
        nextNsid = FTL_NODE_NEXT(nsid);
        if (nsid == FTL_NSID_HEAD)
        {
            FTL_NODE_PREV(nextNsid) = WORD_MASK;
            FTL_NSID_HEAD           = nextNsid;
        }
        else if(nsid == FTL_NSID_TAIL)
        {
            FTL_NODE_NEXT(prevNsid) = WORD_MASK;
            FTL_NSID_TAIL           = prevNsid;
        }
        else
        {
            FTL_NODE_NEXT(prevNsid) = nextNsid;
            FTL_NODE_PREV(nextNsid) = prevNsid;
        }
    }
    else if(FTL_NSID_CNT == 1)
    {
        FTL_NSID_HEAD = FTL_NSID_TAIL = WORD_MASK;
    }
    FTL_NODE_PREV(nsid) = FTL_NODE_NEXT(nsid) = WORD_MASK;
    FTL_NSID_CNT--;
}

void FTL_NsidPushTail(uint16_t nsid)
{
    uint16_t nsidHead, nsidTail;

    if (nsid >= FTL_NS_COUNT || nsid == FTL_NSID_TAIL || nsid == FTL_NSID_HEAD ||
        FTL_NODE_PREV(nsid)!= WORD_MASK || FTL_NODE_NEXT(nsid)!= WORD_MASK)
    {
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] NSID|%2d PUSH TAIL Err H.T.P.N|%d %d\n",  nsid
        , FTL_NSID_TAIL , FTL_NSID_HEAD , FTL_NODE_PREV(nsid)!= WORD_MASK , FTL_NODE_NEXT(nsid)!= WORD_MASK));
        ASSERT(FALSE);
    }

    if (FTL_NSID_CNT == 0)
    {
        FTL_NSID_HEAD = FTL_NSID_TAIL = nsid;
    }
    else
    {
        nsidTail = FTL_NSID_TAIL;

        FTL_NODE_PREV(nsid)     = nsidTail;
        FTL_NODE_NEXT(nsidTail) = nsid;
        FTL_NSID_TAIL           = nsid;
    }
    FTL_NSID_CNT++;
}

void FTL_NsidCreateRootAddr(uint16_t nsid, uint32_t size)
{
    uint32_t rootSize, rootAddr, nsidAddr, useSize = 0;
    uint16_t nsidHead, nsidCnt;

    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLogCreateRoot_t traceLogCreateRoot = {0};
    #endif

    // -------------------------------- //
    nsidCnt  = FTL_NSID_CNT;
    rootAddr = FTL_NSID_INIT_START;
    nsidHead = FTL_NSID_HEAD;
    // -------------------------------- //
    FTL_NODE_SIZE(nsid) = size;

    while (nsidCnt)
    {
        nsidAddr = FTL_NODE_START(nsidHead);
        rootSize = FTL_NODE_SIZE(nsidHead);
        if(nsid == nsidHead)
        {
            FTL_NODE_START(nsidHead) = rootAddr;
            MEM_SET(&gFtlTable[rootAddr], 0xFF, (sizeof(uint32_t) * rootSize));
            Debug_Log(cLogFtl, cLogInfo, ("[FTL] Add NSID|%2d Root|%8X Size|%X\n", nsid, rootAddr, rootSize)); //!!

            //Tracelog 2
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogCreateRoot.nsid         = nsid;
            traceLogCreateRoot.rootAddr     = rootAddr;
            traceLogCreateRoot.rootSize     = rootSize;
            TRACELOG_RECORD_INFO(cTrCreateRoot, &traceLogCreateRoot, sizeof(TraceLogCreateRoot_t));
            #endif
        }
        else if (rootAddr != nsidAddr)
        {
            MEM_COPY(&gFtlTable[rootAddr], &gFtlTable[nsidAddr], (sizeof(uint32_t) * rootSize));
            FTL_NODE_START(nsidHead) = rootAddr;
        }
        rootAddr += rootSize;
        useSize  += rootSize;
        nsidHead  = FTL_NODE_NEXT(nsidHead);
        nsidCnt--;
    }
    MEM_SET(&gFtlTable[rootAddr], 0xFF, (sizeof(uint32_t) * (FTL_HOST_FRAG_COUNT - useSize)));
    Debug_Log(cLogFtl, cLogInfo, ("[FTL] Clear Last Not Use Root|%8X Size|%X\n", rootAddr, (FTL_HOST_FRAG_COUNT - useSize)));
}

DRAM_CODE void FTL_SetNsidRootStartIdx(InitBootMode_t initMode)
{
    FTL_InitNsid();
    if ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) || (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG) || (initMode == cInitBootFwUpdated))
    {
        MEM_COPY(&gNsidStartIdx[0], &SYSINFO->d.FtlData.d.ftlRootStartIdx[0], sizeof(uint32_t)      * FTL_NS_COUNT);
        MEM_COPY(&gFtlNsidNode[0] , &SYSINFO->d.FtlData.d.ftlNsidNode[0]    , sizeof(FtlNsidNode_t) * FTL_NS_COUNT);
        MEM_COPY(&gFtlNsidInfo    , &SYSINFO->d.FtlData.d.ftlNsidInfo[0]    , sizeof(FtlQueueInfo_t));
        Debug_Log(cLogFtl, cLogDebug, ("[FTL] SYS  Load gNsidStartIdx\n"));
        if ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) || (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG))
        {
        //Delete NSID
        for(uint32_t nsId = 0 ; nsId < FTL_NS_COUNT ; nsId++)
        {
            //Debug_Log(cLogFtl, cLogInfo,("[FTL ][NS] nsId|%d Create|%d Cnt|%d\n",nsId, SYSINFO->d.FtlData.d.nvmeNsidCreate[nsId] , FTL_NSID_CNT));

            if(!SYSINFO->d.FtlData.d.nvmeNsidCreate[nsId] && FTL_NSID_CNT)
            {
                uint32_t loopLimitCnt = 0;
                for (uint32_t node = FTL_NSID_HEAD ; node != WORD_MASK ; node = FTL_NODE_NEXT(node))
                {
                    if(node == nsId)
                    {
                        Debug_Log(cLogFtl, cLogDebug,("[FTL ][NS] Pop nsId|%d Create|%d Cnt|%d\n",nsId, SYSINFO->d.FtlData.d.nvmeNsidCreate[nsId] , FTL_NSID_CNT));
                        FTL_NsidPop(nsId);
                        break;
                    }
                    if(++loopLimitCnt >= FTL_NS_COUNT * 2) ASSERT(0);
                }
            }
        }
        //Create NSID
        for(uint32_t nsId = 0 ; nsId < FTL_NS_COUNT ; nsId++)
        {
            if (SYSINFO->d.FtlData.d.nvmeNsidCreate[nsId])
            {
                uint32_t find = FALSE;

                if (FTL_NSID_CNT)
                {
                    for (uint32_t node = FTL_NSID_HEAD ; node != WORD_MASK ; node = FTL_NODE_NEXT(node))
                    {
                        uint32_t loopLimitCnt = 0;
                        if (node == nsId )
                        {
                            find = TRUE;
                            break;
                        }
                        if(++loopLimitCnt >= FTL_NS_COUNT * 2) ASSERT(0);
                    }
                }
                if (!find)
                {
                    uint64_t laaS, laaE;
                    uint32_t rootSize ,rootIdx;
                    laaS     = SYSINFO->d.NVMeData.d.Namespace.ns[nsId].laa_start;
                    laaE     = SYSINFO->d.NVMeData.d.Namespace.ns[nsId].laa_end;

                    D_PRINTF("[FTL ][NS] laaS:%2X. %8X\n", FTL_DUMP64(laaS));
                    D_PRINTF("[FTL ][NS] laaE:%2X. %8X\n", FTL_DUMP64(laaE));

                    rootSize = (uint32_t)(laaE - laaS + 1);
                    rootIdx  = rootSize >> FTL_ENTRY_COUNT_BIT;
                    if ((rootSize & (FTL_ENTRY_COUNT - 1)) || (rootSize == 0))
                    {
                        rootIdx += 1;
                    }

                    D_PRINTF("[FTL ][NS]nsId %d laa:%X.%8X~%X.%8X root idx:%x cnt:%x\n"
                    ,nsId,FTL_DUMP64(laaS),FTL_DUMP64(laaE) , rootIdx , rootSize);
                    if (rootIdx >= FTL_FRAG_COUNT) ASSERT(0);

                    smFtlNsid = TRUE;
                    FTL_NsidPushTail(nsId);
                    FTL_NsidCreateRootAddr(nsId, rootIdx);
                }
            }
        }
        }
    }
    else
    {
        uint32_t nsId = 0;

        //FTL_NODE_SIZE(FTL_TCG_NSID)  = FTL_TCG_FRAG_CNT;
        //FTL_NODE_START(FTL_TCG_NSID) = FTL_TCG_NSID_INIT_START;

        FTL_NODE_SIZE(nsId)  = FTL_HOST_FRAG_COUNT;
        FTL_NODE_START(nsId) = FTL_NSID_INIT_START;
        FTL_NsidPushTail(nsId);
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] INIT Load gNsidStartIdx\n"));
    }
}

DRAM_CODE void FTL_InitPorInfo(void)
{
    gFtlPorInfo.type            = MINIRU_STATE_POR;
    gFtlPorInfo.addr            = gFtlFragStartAddr;
    gFtlPorInfo.size            = (FTL_L2P_SIZE + FTL_TABLE_SIZE + FTL_MSBLINK_SIZE + FTL_LOG_SIZE * FTL_LOG_GROUP_CNT);
    gFtlPorInfo.flushL2P        = TRUE;
    gFtlPorInfo.flushLastLog    = TRUE;
}

DRAM_CODE void FTL_LoadSysFTLInfo(void)//Both POR & SPOR Load variables
{
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLogFtlTblRebuild_t traceLogFtlTblRebuild   = {0};
    TraceLogQueueInfo_t     traceLogQueueInfo       = {0};
    #endif

    MEM_COPY(&gFtlCurHdr[MINIRU_STATE_FREE]             , &SYSINFO->d.FtlData.d.Info[MINIRU_STATE_FREE] , (sizeof(FtlHeaderInfo_t) * MINIRU_STATE_MAX));
    MEM_COPY(gTrimESN                                   , &SYSINFO->d.TrimEsn                           , (sizeof(uint32_t)        * FTL_HOST_FRAG_COUNT));
    MEM_COPY(&gNuse[0]                                  , &SYSINFO->d.FtlData.d.Nuse                    , (sizeof(uint32_t)        * FTL_NS_COUNT));
    MEM_COPY(&smMaxEsn                                  , &SYSINFO->d.FtlData.d.SmMaxEsn                ,  sizeof(uint32_t));
    MEM_COPY(gSlcBadBlk                                 , &SYSINFO->d.FtlData.d.SlcBadBlk               ,  sizeof(SlcBadBlock_t)   * FTL_SLC_RU_CNT * SRU_PER_MINI_CNT);
    MEM_COPY(&gFtlQueueInfo[FTL_FREE_TABLE_POOL].head   , &SYSINFO->d.FtlData.d.FtlQueueInfo[0]         , (sizeof(FtlQueueInfo_t)  * FTL_ROOT_TABLE_POOL));
    MEM_COPY(&gUncInfo                                  , &SYSINFO->d.FtlData.d.uncWriteCnt             ,  sizeof(UncInfo_t));

    for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
    {
        Debug_Log(cLogFtl, cLogInfo, ("[Lut RB] CurHdr[%1d] B|%4X Wl|%3d D|%2d P|%1d\n",
            type, gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));

        //Tracelog
        #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogFtlTblRebuild.type  = type;
        traceLogFtlTblRebuild.blk   = gFtlCurHdr[type].blk;
        traceLogFtlTblRebuild.page  = gFtlCurHdr[type].page;
        traceLogFtlTblRebuild.die   = gFtlCurHdr[type].die;
        traceLogFtlTblRebuild.plane = gFtlCurHdr[type].plane;
        TRACELOG_RECORD_INFO(cTrFtlRebuild, &traceLogFtlTblRebuild, sizeof(TraceLogFtlTblRebuild_t));
        #endif

    }

    for(uint8_t pool = FTL_FREE_TABLE_POOL; pool < FTL_ROOT_TABLE_POOL; pool++)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut RB] FtlQ P|%1d Hdr|%6d Tail|%6d C|%3d\n",
            pool,
            gFtlQueueInfo[pool].head,
            gFtlQueueInfo[pool].tail,
            gFtlQueueInfo[pool].cnt ));

        //Tracelog
        #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogQueueInfo.pool      = pool;
        traceLogQueueInfo.queueHead = gFtlQueueInfo[pool].head;
        traceLogQueueInfo.queueTail = gFtlQueueInfo[pool].tail;
        traceLogQueueInfo.queueCnt  = gFtlQueueInfo[pool].cnt;
        TRACELOG_RECORD_INFO(cTrQueueInfo, &traceLogQueueInfo, sizeof(TraceLogQueueInfo_t));
        #endif
    }
}

uint32_t FTL_RebuildStart(void)
{
    uint32_t status = FALSE;
    uint32_t sRu, die;
    status = FTL_RebuildTable();

    Debug_Log(cLogFtl ,cLogInfo,("[FTL ] BadMiniSru: LastLog|%d FTL|%d\n", gPorReadBadRu[POR_LAST_LOG], gPorReadBadRu[POR_FTL_TABLE] ));

    for (uint8_t type = 0; type < FTL_POR_GRUOP; type++)
    {
        for (uint32_t pu = 0; pu < MINISRU_PER_DIE; pu++)
        {
            if (gPorReadBadDie[(pu + MINISRU_PER_DIE * type)] == TRUE)
            {
                sRu = MINIRU_TO_SRU(gPorReadBadRu[type]);
                die = MINIRU_TO_DIE(gPorReadBadRu[type], pu);
                FTL_SetBadBlock(sRu, die, cReqMediaReadSlc);
                smPorSetbadBlock = TRUE;

                Debug_Log(cLogFtl, cLogInfo, ("[FTL ] setBadMini: type|%d miniBadBlock|%d sRu|%d pu|%2d read|%d\n",
                    type, gPorReadBadRu[type], sRu, pu, gPorReadBadDie[(pu + MINISRU_PER_DIE * type)]));
            }
        }
    }

    MEM_CLR(&gPorReadBadDie[0], sizeof(uint8_t) * MINISRU_PER_DIE * FTL_POR_GRUOP);

    return status;
}

uint32_t FTL_RebuildLastLog(void)
{
    FtlRbInfo_t info;
    uint64_t addr, size;
    Debug_Log(cLogFtl ,cLogDebug,("[FTL ] LastLog Rebuild Start\n"));

    info.miniPaa.all    = SYSINFO->d.FtlData.d.LastLogAddr;
    info.status         = FALSE;

    for(uint32_t i = 0; i < FTL_LOG_GROUP_CNT; i++)
    {
        addr = (uint64_t)gLogQueueMgr.logJob[gFtlLogInfo[i].jobIdx].pLog;
        size = FTL_LOG_SIZE;
        info = FTL_FlashReadTable(addr, size, info.miniPaa, POR_LAST_LOG);
    }
    // gPorReadBadRu[POR_LAST_LOG] = info.miniPaa.b.block;
    Debug_Log(cLogFtl ,cLogInfo,("[FTL ] LastLog Rebuild End\n"));
    return info.status;
}

DRAM_CODE void FTL_StoreToStatic(WarmBootBackUpFtl_t* ptr)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    if(pFwCfg->bootMode == cInitBootFwUpdated)
    {
        // -------------------------- FTL ----------------------
        MEM_COPY((void*)&ptr->trimInfo          , &gTrimInfo                , sizeof(TrimInfo_t));
        MEM_COPY((void*)&ptr->plpInfo[0]        , &gPlpSPORInfo             , sizeof(PlpSPORInfo_t));
    }
    if(pFwCfg->bootMode == cInitBootRecovery)
    {
        #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        uint16_t miniCnt, pool, type;
        for(pool = MINIRU_STATE_POR; pool < MINIRU_STATE_MAX; pool++)
        {
            miniCnt = MINI_SRU_POOL_CNT(pool);
            if(miniCnt)
            {
                while(miniCnt--)
                {
                    MiniRU_ReleaseMiniRu(pool);
                }
            }
        }
        for(type = MINIRU_STATE_POR; type < MINIRU_STATE_MAX; type++)
        {
            if(gFtlCurHdr[type].blk != MINI_MASK)
            {
                MiniRU_PushTail(MINIRU_STATE_FREE, gFtlCurHdr[type].blk);
                gFtlCurHdr[type].blk = MINI_MASK;
            }
        }
        #endif
    }
    // -------------------------- SYINFO -----------------------
    MEM_COPY(&gFtlTableAll[0], gFtlTable, FTL_TABLE_SIZE);

    FTL_SaveShutdownInfo();
    // ---------------------------------------------------------
}

DRAM_CODE void FTL_LoadFromStatic(WarmBootBackUpFtl_t* ptr)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    if(pFwCfg->bootMode == cInitBootFwUpdated)
    {
        // -------------------------- FTL --------------------------
        MEM_COPY(&gTrimInfo                     , (void*)&ptr->trimInfo     , sizeof(TrimInfo_t));
        MEM_COPY(&gPlpSPORInfo                  , (void*)&ptr->plpInfo[0]   , sizeof(PlpSPORInfo_t));
        MEM_COPY(gFtlTable                      , &gFtlTableAll[0]          , FTL_TABLE_SIZE);
        // ---------------------------------------------------------
        FTL_InitPorInfo();
    }
}

//-----------------------------------------------------------------------------
/**
    FTL Look Up Root Table

    @param[in]  nsId         input nsId and lba to find it's fragment id
    @param[in]  lba
**/
//-----------------------------------------------------------------------------
DRAM_CODE FtlRootInfo_t FTL_LookUpRootTable(FTLLbaInfo_t lbaInfo)
{
    FtlRootInfo_t info;

    if(lbaInfo.nsId >= FTL_NS_COUNT)
    {
        Debug_Log( cLogFtl, cLogError, ("[FTL ] rid|%d nsId|%d or lba|%8X is out of range %2d!\n", lbaInfo.rid, lbaInfo.nsId, lbaInfo.lba, FTL_NS_COUNT));
        ASSERT(0);
    }
    info.entry  = FTL_ROOT_START_ENTRY(lbaInfo.nsId) + (lbaInfo.lba >> FTL_ENTRY_COUNT_BIT);
    info.fragId = gFtlTable[info.entry];

    // Debug_Log( cLogFtl, cLogInfo, ("[FTL ] R.N.Lba|%3d.%2d.%8X fragId|%8X Addr|%8X\n", lbaInfo.rid, lbaInfo.nsId, lbaInfo.lba, gFtlTable[info.entry], &gFtlTable[info.entry]));
    return info;
}

//-----------------------------------------------------------------------------
/**
    FTL Issue HalXor Job

    @param[in]  nsId         input nsId and lba to find it's fragment id
    @param[in]  lba
**/
//-----------------------------------------------------------------------------
void FTL_IssueHalXorJob(XorCmdType_t cmd, uint64_t srcAddr ,uint64_t dstAddr , uint32_t byteCount, uint32_t blockCnt,uint32_t pattern ,XorCallBackFunc_t callBackFunc)
{
    HalXor_ProcReq(cmd, srcAddr, 0, dstAddr, byteCount, blockCnt, pattern, 0, 0, 0, cXorLinearAddressMode, 0, callBackFunc);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
}

void FTL_DecreaseUnc(uint32_t value)
{

    switch(value)
    {
        case FTL_UNC:
        {
            gUncInfo.write--;
            break;
        }

        case FTL_UNC_READ:
        {
            gUncInfo.read--;
            break;
        }
        case FTL_UNC_PLP:
        {
            gUncInfo.plp--;
            break;
        }
    }
}

void FTL_DecreaseVac(uint16_t sRu, uint32_t count, FtlVacType_t type)
{
    FtlSruMoveType_t moveType;
    uint32_t         vac;
    bool             useIpcc = FALSE;

    if ((sRu >= FTL_BLOCK_NUM) || (sRu < SI_SLC_RU_PER_PU))
    {
        Debug_Log(cLogFtl, cLogError, ("FTL UpdateVac Err T|%2d SRU|0x%4X\n", type, sRu));
        FTL_TRACELOG3(FTL_VAC_ERROR_ID(4) ,type, sRu );
        ASSERT(0);
    }

    vac = gFtlSRUVac[sRu];
    if (vac == 0)
    {
        Debug_Log(cLogFtl ,cLogError,("[FTL ] SRU|0x%4x (Vac == 0 != Count|%d) St|%d T|%d\n", sRu, count, SRU_NODE_ST(sRu), type));
        FTL_TRACELOG5(FTL_VAC_ERROR_ID(0) ,sRu,count , SRU_NODE_ST(sRu) , type );
        //FTL_VacCheck();
        //SsLog_DumpAllLog(2 , sRu);
        ASSERT(0);
    }

    if (vac >= count)
    {
        vac -= count;
    }
    else
    {
        Debug_Log(cLogFtl ,cLogError,("[FTL ] SRU|0x%4x (Vac|%d != Count|%d) St|%d T|%d\n", sRu, vac, count, SRU_NODE_ST(sRu), type));
        FTL_TRACELOG5(FTL_VAC_ERROR_ID(5) ,sRu,count , SRU_NODE_ST(sRu) , type );
        //FTL_VacCheck();
        //SsLog_DumpAllLog(2 , sRu);
        ASSERT(0);
    }

    if (vac == 0)
    {
        moveType    = cSRU_Vac_Zero;
        useIpcc     = TRUE;
    }
    else if (vac <= GC_THRESHOLD_LOW() && (PUSH_TO_GC_CADI_LOW(vac, SRU_NODE_ST(sRu)) == TRUE))
    {
        moveType    = cSRU_Can_Low;
        useIpcc     = TRUE;
    }
    else if (vac <= GC_THRESHOLD_MID() && (PUSH_TO_GC_CADI_MID(vac, SRU_NODE_ST(sRu)) == TRUE))
    {
        moveType    = cSRU_Can_Mid;
        useIpcc     = TRUE;
    }

    if ((useIpcc) && (gLutProcShutdown == FALSE) && PLP_CHECK_STATUS(PLP_CHARGE))
    {
        FTL_IpccUpdateSruPool(sRu, moveType);
    }
    else if (vac == 0)
    {
        SRU_NODE_TAG(sRu) = TRUE;
        #if PLP_REL_DEBUG
        Debug_Log(cLogFtl, cLogInfo, ("[PLMT] WAIT REL SRU|0x%4X\n", sRu));
        #endif
        #if (WFF_DEBUG == TRUE)
        D_PRINTF("[WFF_DBG] SRU|0x%04x ST.SHUTDOWN.PLP|%d.%d.%d\n", sRu, PU_RU_NODE_ST(sRu, sRu), gLutProcShutdown, PLP_CHECK_STATUS(PLP_CHARGE));
        #endif
    }

    gFtlSRUVac[sRu] = vac;
}

void FTL_HostVacNuse(FtlFragPba4B_t pba, uint16_t nsId)
{
    if (pba.b.block < FTL_BLOCK_NUM)
    {
        FTL_DecreaseVac(pba.b.block, 1, FTL_VAC_TYPE_DEC_HOST);
    }
    else
    {
        if (nsId < FTL_NS_COUNT)
        {
            gNuse[nsId]++;
            FTL_DecreaseUnc(pba.all32);
        }
    }
}
void FTL_TrimVacNuse(FtlFragPba4B_t pba, uint32_t trimEsn, uint16_t nsId, uint8_t checkEsn)
{
    if (pba.b.block < FTL_BLOCK_NUM)
    {
        uint16_t pu = (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
        uint16_t puId;
        uint16_t ru;

        puId = FTL_DIE_NUM;
        ru   = pba.b.block;
        if(ru >= FTL_BLOCK_NUM) return;

        if (checkEsn)
        {
           // BG trim check ESN
           if (trimEsn > SRU_NODE_ESN(ru)) FTL_DecreaseVac(pba.b.block, 1, FTL_VAC_TYPE_DEC_TRIM_CHK_ESN);
        }
        else
        {
            FTL_DecreaseVac(pba.b.block, 1, FTL_VAC_TYPE_DEC_TRIM);
        }

        if (nsId < FTL_NS_COUNT)
        {
            if (gNuse[nsId]) gNuse[nsId]--;
        }
    }
    else
    {
        if (nsId < FTL_NS_COUNT)
        {
            FTL_DecreaseUnc(pba.all32);
        }
    }
}
void FTL_UpdateTrimVac(FtlCMD_t cmd, uint32_t msb, uint32_t value, uint32_t cnt)
{
    FtlTaaInfo_t info;
    MsgTrim_t* pMsg;
    uint32_t taaIdx = cmd.taaIdx, nsId, rand4K = cmd.rand4K, sendCQ = FALSE;
    uint8_t checkEsn = FALSE;

    if (rand4K)
    {
        pMsg = (MsgTrim_t*) FTL_OFST2MSG(cmd.taaIdx);
        nsId = pMsg->xferEntry.data.nsId;
        sendCQ = TRUE;
    }
    else
    {
        info.dw1 = gFtlTaaInfo[taaIdx].dw1;
        pMsg = (MsgTrim_t*) FTL_OFST2MSG(info.msgIdx);
        nsId = info.nsId;

        if (cmd.opCode == cLut_UpdateBgTrimVac)
        {
            checkEsn = TRUE;
        }
        else
        {
            #if (!CHK_FW_TYPE(FW_AGING))
            Trim_MinusReqCnt(pMsg);
            #endif

            if ((!pMsg->xferEntry.reqCnt) && (!pMsg->xferEntry.entryCnt))
            {
                sendCQ = TRUE;
            }
        }
    }

    if (sendCQ)
    {
    #if (TRIM_UNALIGN_ENABLE == TRUE)
        if ((rand4K) || (cmd.unc) || (pMsg->xferEntry.data.uatrim == FALSE))
        {
            pMsg->xferEntry.data.opCode = (cmd.unc) ? cHcqWunc : cHcqTrimCpl;
            LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
            gLutMsgCount[cLcMsgCountTrim]--;
        }
        else
        {
            uint32_t* pEntry;
            uint32_t  val = MAKE_PROCESS_UATRIM_DW0(pMsg->xferEntry.data.hostCmdId);
            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
            {
                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d align done send to Buff...\n", pMsg->xferEntry.data.hostCmdId));
                *pEntry = val;
                HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
            }
            else
            {
                Lut_PushQueue(cLcqUaTrim, val);
            }
            LutMsg_PushTail(FMSG_POOL_WAIT_TRIM, (LutMsg_t *)pMsg);
        }
    #else
        pMsg->xferEntry.data.opCode = (cmd.unc) ? cHcqWunc : cHcqTrimCpl;
        LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
        gLutMsgCount[cLcMsgCountTrim]--;
    #endif
    }

    if (cmd.opCode == cLut_UpdateTrimVac4K)
    {
        FtlFragPba4B_t pba;
        pba.all32 = value;
        FTL_TrimVacNuse(pba, 0, nsId, checkEsn);
        cnt = 1;
    }
    else
    {
        FtlFragPba4B_t pba[FTL_TAA_MAX_XFER_COUNT] = {0};

        MEM_COPY((uint32_t*)(&pba[0]), (uint32_t*)(&gFtlReadPba[taaIdx * FTL_FLUSH_PAGE]), (sizeof(FtlFragPba4B_t) * cnt));

        info.trimEsn = (checkEsn) ? gFtlTaaInfo[taaIdx].trimEsn : 0;
        for(uint32_t i = 0; i < cnt; i++)
        {
            FTL_TrimVacNuse(pba[i], info.trimEsn, nsId, checkEsn);
        }
    }
    if (!rand4K) Lut_PushQueue(cLcqTaaIndex, taaIdx);

    if(msb)
    {
        uint8_t logType = (cmd.unc)? FTL_LOG_TYPE_UNC : FTL_LOG_TYPE_TRIM;

        info.dw2 = gFtlTaaInfo[taaIdx].dw2;
        FTL_UPDATE_TRIM_LOG(info.fragId ,logType, info.fragEntry , cnt);
        //FTL_UPDATE_16T_LOG(info.fragId, logType, info.fragEntry,cnt, 0, 0);
    }

    #if (!CHK_FW_TYPE(FW_AGING))
    if (cmd.opCode == cLut_UpdateBgTrimVac) Trim_BgTrimDone();
    #endif
}
void FTL_UpdateAcrMsbAnd16TLog(uint32_t bufIdx, uint32_t i)
{
    uint64_t l2pAddr;
    uint32_t fragId, fragEntry, newMsb = gAcrTaaUpdBuf[bufIdx].newMsb[i], oldMsb = gAcrTaaUpdBuf[bufIdx].oldMsb[i];

    l2pAddr  = (gAcrTaaUpdBuf[bufIdx].taaAdr[i] & (uint64_t)0x1FFFFFFFFF) - gFtlFragStartAddr;
    l2pAddr  = l2pAddr >> 2;
    fragId   = l2pAddr >> FTL_ENTRY_COUNT_BIT;
    fragEntry = l2pAddr & (FTL_ENTRY_COUNT - 1);
    //gc acr
    FTL_UPD_16T_ACRLOG(fragId , FTL_LOG_TYPE_UPDATE , fragEntry, gAcrTaaUpdBuf[bufIdx].newPba[i].all32, 1 , newMsb);

    if (newMsb != oldMsb)
    {
        FTL_UpdateMsb(fragId, fragEntry, newMsb);
    }
}

void FTL_UpdateMsbVac(MsgUpdtMSB_t *pMsg)
{
    FtlFragPba4B_t oldPba, newPba;
    uint32_t fragId    = pMsg->xferEntry.FragId;
    uint32_t msb       = pMsg->xferEntry.msbId;
    uint32_t fragEntry = FTL_GET_2N_MOD(pMsg->xferEntry.laa, FTL_ENTRY_COUNT);

    oldPba.all32  = pMsg->xferEntry.oldPba;
    newPba.all32  = pMsg->xferEntry.newPba;
    FTL_UpdateMsb(fragId, fragEntry, msb);
    Lut_SendCQ((MsgUpdtL2P_t *)pMsg);

    FTL_HostVacNuse(oldPba, pMsg->xferEntry.nsId);
    FTL_UPDATE_16T_LOG(fragId, FTL_LOG_TYPE_UPDATE, fragEntry, newPba.all32, 1, msb);
}

//-----------------------------------------------------------------------------
/**
    TAA Request Complete Done

    @param[in]  pTaaJob
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void FTL_TaaDone(TaaCqEntry_t* pTaaCq)
{
    FtlCMD_t cmd;
    bool     msbEnable = gFtlMsbEnable;
    cmd.all16 = pTaaCq->field.CMD_ID;

    switch(cmd.opCode)
    {
        #if 0
        case cLut_LookupRoot:
        {
            uint32_t fragId = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;

            #if (ACR_TAA_ACCESS_ROOT == TRUE)
            if (cmd.gc == TRUE)
            {
                GcL2pMsg_t* pGcMsg;
                uint16_t    rootBufIdx = cmd.rootBufIdx, gcMsgIdx = gAcrTaaRootBuf[rootBufIdx].gcMsgIdx;

                gAcrTaaRootBuf[rootBufIdx].fragId[cmd.index] = fragId;
                pGcMsg = GC_GET_L2P_MSG(gcMsgIdx);
                pGcMsg->updAuBmp |= BIT(cmd.index);

                if (++gAcrTaaRootBuf[rootBufIdx].doneCnt == gAcrTaaRootBuf[rootBufIdx].maxCnt)
                {
                    // pGcMsg->rootFinish = TRUE;
                    GC_L2pMsgPushTail(GC_MSG_POOL_L2P_UPDATE_ISSUE, pGcMsg);
                }
            }
            else
            #endif
            {
                MsgUpdtL2P_t* pMsg;
                FtlWriteEntry_t data;
                uint32_t laa;

                pMsg = (MsgUpdtL2P_t*)FTL_OFST2MSG(cmd.taaIdx);

                data.dw0 = pMsg->xferEntry.data.dw0;
                laa = pMsg->xferEntry.laa;

                SET_MSG_STEP(pMsg, FMSG_STEP_TAA_DONE);

                if(fragId > FTL_FRAG_COUNT)
                {
                    uint32_t rootEntry = FTL_ROOT_START_ENTRY(data.nsId) + (laa >> FTL_ENTRY_COUNT_BIT);

                    if (gFtlTable[rootEntry] == fragId)
                    {
                        fragId = FTL_PopQueue(FTL_FREE_TABLE_POOL);
                        gFtlTable[rootEntry] = fragId;
                        FTL_UpdateLink(data.nsId , fragId , laa, data.nsId);
                    }
                    else
                    {
                        fragId = gFtlTable[rootEntry];
                    }
                }

                if(fragId > FTL_FRAG_COUNT)
                {
                    Debug_Log( cLogFtl, cLogInfo, ("[FTL] LAA|%8X NSID|%2d FragID|%X\n", laa, data.nsId, fragId));
                    ASSERT(0);
                }

                gTaaCnt += (data.wdrCnt + 1);
                if (data.rand4k)
                {
                    FTL_UpdateRandomL2P(pMsg, laa, fragId, data.hostCmdId);
                }
                else
                {
                    uint32_t wdrCnt = 0, writeIdx = 0, maxWdrCnt = data.wdrCnt;
                    uint32_t hostCmdId = data.hostCmdId;
                    pMsg->taaCnt = 0;


                    gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt += 2;

                    while (wdrCnt < maxWdrCnt)
                    {
                        FTL_UpdateL2P(pMsg, wdrCnt, &fragId, &writeIdx, hostCmdId, maxWdrCnt);
                        wdrCnt++;
                    }
                    SET_MSG_STEP(pMsg, FMSG_STEP_TAA_ISSUE);
                }
            }

            break;
        }
        #endif
        case cLut_UpdateVac4K:
        {
            MsgUpdtL2P_t* pMsg;
            FtlFragPba4B_t pba = (FtlFragPba4B_t)pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            FtlWriteEntry_t data;

            if(msbEnable)
            {
                FtlTaaInfo_t info = {0};

                info.dw1 = gFtlTaaInfo[cmd.taaIdx].dw1;
                info.dw2 = gFtlTaaInfo[cmd.taaIdx].dw2;

                pMsg = (MsgUpdtL2P_t*)FTL_OFST2MSG(info.msgIdx);

                FTL_UpdateMsb(info.fragId, info.fragEntry, cmd.msb);
                FTL_UPDATE_16T_LOG(info.fragId , FTL_LOG_TYPE_UPDATE , info.fragEntry, gFtlTaaInfo[cmd.taaIdx].startPba, 1 , cmd.msb);
                Lut_PushQueue(cLcqTaaIndex, cmd.taaIdx);
                // Lut_SendCQ(pMsg);
            }
            else
            {
                pMsg = (MsgUpdtL2P_t*) FTL_OFST2MSG(cmd.taaIdx);
            }
            data.dw0 = pMsg->xferEntry.data.dw0;
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            if (data.trimupdate)
            {
                IPCCLut2Da_t* pEntry;
                uint32_t qid = cLutDa0_SqIoCmd + (pMsg->trimmsgidx & 1);//by buffer msgidx
                if((pEntry = (IPCCLut2Da_t*)HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[qid], sizeof(IPCCLut2Da_t))) != NULL)
                {
                    pEntry->dw[0] = MAKE_TRIM_MCOD_DELETE_DW0(pMsg->trimmsgidx, pMsg->xferEntry.data.hostCmdId);
                    pEntry->dw[1] = pMsg->xferEntry.laa;
                    HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[qid], sizeof(IPCCLut2Da_t));
                    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] CID|%3d M.T|%3d LAA|%X Send to Data[%d]...\n", pMsg->xferEntry.data.hostCmdId, pMsg->trimmsgidx, pMsg->xferEntry.laa, qid - cLutDa0_SqIoCmd));
                    if (pMsg->trimdone)//UA the last one
                    {
                        pMsg->xferEntry.data.opCode = cLutOpTrimUnalign;
                        LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t *)pMsg);
                    }
                    else
                    {
                        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
                    }
                }
                else
                {
                    LutMsg_PushTail(FMSG_POOL_WAIT_IPCC_DATA, (LutMsg_t *)pMsg);
                    // ASSERT(0);
                }
            }
            else
			#endif
                Lut_SendCQ(pMsg);

            FTL_HostVacNuse(pba, data.nsId);
            break;
        }
        case cLut_UpdateListVac:
        {
            MsgUpdtL2P_t* pMsg;
            FtlWriteEntry_t data;
            FtlTaaInfo_t info = {0};
            FtlFragPba4B_t pba[FTL_TAA_MAX_XFER_COUNT] = {0};
            uint32_t cnt = pTaaCq->field.LIST_CNT;

            info.dw1 = gFtlTaaInfo[cmd.taaIdx].dw1;
            pMsg = (MsgUpdtL2P_t*)FTL_OFST2MSG(info.msgIdx);
            data.dw0 = pMsg->xferEntry.data.dw0;

            if(msbEnable)
            {
                info.dw2 = gFtlTaaInfo[cmd.taaIdx].dw2;
                info.startPba = gFtlTaaInfo[cmd.taaIdx].startPba;
                FTL_UpdatePbaBmp(info.fragId, info.fragEntry, cnt, info.cnt);

                // if (--pMsg->taaCnt == 0) FTL_TaaWriteDone(pMsg);
                //128K W
                FTL_UPDATE_16T_LOG(info.fragId , FTL_LOG_TYPE_UPDATE , info.fragEntry, info.startPba, cnt , info.cnt);
            }
            if (--pMsg->taaCnt == 0) FTL_TaaWriteDone(pMsg);
            MEM_COPY((uint32_t*)(&pba[0]), (uint32_t*)(&gFtlReadPba[cmd.taaIdx * FTL_FLUSH_PAGE]), (sizeof(FtlFragPba4B_t) * cnt));

            for(uint32_t i = 0; i < cnt; i++)
            {
                if (pba[i].b.block == 0)
                {
                    Debug_Log( cLogFtl, cLogInfo, ("[FTL] laa|%d nsId|%X fragId|%x\n", pMsg->xferEntry.laa, data.nsId, gFtlTaaInfo[cmd.taaIdx].fragId));

                    ASSERT(0);
                }

                FTL_HostVacNuse(pba[i], data.nsId);
            }
            Lut_PushQueue(cLcqTaaIndex, cmd.taaIdx);
            break;
        }
        case cLut_AcrUpdate:
        {
            GcL2pMsg_t* pGcMsg = GC_GET_L2P_MSG(cmd.gcMsgIdx);
            uint64_t    l2pAddr;
            uint32_t    status = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            uint32_t    cnt = pTaaCq->field.LIST_CNT, bufIdx = cmd.taaBufIdx, srcCnt = 0, destCnt = 0;
            uint32_t    destPu, dummyCnt = 0, srcRu = WORD_MASK, destRu = WORD_MASK;
            bool        acrUseMcod = gAcrUseMcod;

            destPu = pGcMsg->updPu;

            for (uint32_t i = 0 ; i < cnt; i++)
            {
                if ((status & 1)) // Table Pba Match : Decrease vac for source pba.
                {
                    if (msbEnable) FTL_UpdateAcrMsbAnd16TLog(bufIdx, i);

                    srcCnt++;
                    srcRu = pGcMsg->srcRu;

                    if (gAcrTaaUpdBuf[bufIdx].newPba[i].all32 == FTL_UNC)
                    {
                        dummyCnt++;
                    }
                }
                else // Table Pba Not Match : Decrease vac for Dest pba.
                {
                    destCnt++;
                    destRu = pGcMsg->destRu;
                    if (!msbEnable) FTL_MaskUnmatchAcrLog(bufIdx , i , destRu);
                }
                status >>= 1;
                if (!msbEnable) FTL_AcrLogDone(bufIdx , i);
            }

            if (srcRu != WORD_MASK)
            {
                FTL_DecreaseVac(srcRu, srcCnt, FTL_VAC_TYPE_DEC_ACR_SRC);
            }

            if (destRu != WORD_MASK)
            {
                FTL_DecreaseVac(destRu, destCnt, FTL_VAC_TYPE_DEC_ACR_DEST);
            }

            if (dummyCnt)
            {
                destRu = pGcMsg->destRu;
                FTL_DecreaseVac(destRu, dummyCnt, FTL_VAC_TYPE_DEC_ACR_DUMMY);
            }

            ACR_TaaListBufRel(bufIdx);

            if (acrUseMcod)
            {
                pGcMsg->updDone = TRUE;
                GC_L2pMsgPushTail(GC_MSG_POOL_MCOD_DELETE, pGcMsg);
                #if (GC_LUT_PERF_MONITOR)
                pGcMsg->time[3] = (uint32_t)HalTimer_GetElapsedTimeUsec(pGcMsg->tick);
                pGcMsg->tick    = HalTimer_ReadGlobalTimerTick();
                #endif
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
                    ACR_WaitSendIpcc(pGcMsg);
                }
                else
                {
                    pGcMsg->currUpdCnt      = currUpdCnt;
                    pGcMsg->updDoneCnt     += ACR_MAX_TAA_OPERATE_CNT;
                    pGcMsg->nextUpdIdx     += ACR_MAX_TAA_OPERATE_CNT;
                    pGcMsg->mcodDummyCnt    = 0;
                    pGcMsg->updAuBmp        = 0;
                    GC_L2pMsgPushTail(GC_MSG_POOL_MCOD_INSERT, pGcMsg);
                }
                #else
                ACR_WaitSendIpcc(pGcMsg);
                #endif
            }

            break;
        }
        #if (TCG_ENABLE)
        case cLut_UpdateTcgVac:
        {
            MsgUpdtL2P_t* pMsg;
            FtlFragPba4B_t pba = (FtlFragPba4B_t)pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            FtlWriteEntry_t data;

            if(msbEnable)
            {
                FtlTaaInfo_t info = {0};

                info.dw1 = gFtlTaaInfo[cmd.taaIdx].dw1;
                info.dw2 = gFtlTaaInfo[cmd.taaIdx].dw2;

                pMsg = (MsgUpdtL2P_t*)FTL_OFST2MSG(info.msgIdx);

                FTL_UpdateMsb(info.fragId, info.fragEntry, cmd.msb);
                FTL_UPDATE_16T_LOG(info.fragId , FTL_LOG_TYPE_UPDATE , info.fragEntry, gFtlTaaInfo[cmd.taaIdx].startPba, 1 , cmd.msb);
                Lut_PushQueue(cLcqTaaIndex, cmd.taaIdx);
                // Lut_SendCQ(pMsg);
            }
            else
            {
                pMsg = (MsgUpdtL2P_t*) FTL_OFST2MSG(cmd.taaIdx);
            }
            data.dw0 = pMsg->xferEntry.data.dw0;
            FTL_HostVacNuse(pba, data.nsId);

            // Debug_Log( cLogFtl, cLogInfo, ("[FTL] taaCnt|%X\n", pMsg->taaCnt));

            if (--pMsg->taaCnt == 0)
            {
                smTcgUpdate = cRuTcgComplete;
                smTcgRdWrLaaDone = TRUE;
                Debug_Log( cLogFtl, cLogInfo, ("[FTL] Rel pMsg|%X\n", pMsg));
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
            }
            break;
        }
        #endif
#if (!CHK_FW_TYPE(FW_AGING))
        #if 0
        case cLut_TrimRoot:
        {
            FtlTaaInfo_t info;
            MsgTrim_t *pMsg;
            uint32_t fragId = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            uint32_t laa;
            uint32_t nsId, len;

            gTaaCnt ++;
            if (cmd.rand4K)
            {
                pMsg = (MsgTrim_t *)FTL_OFST2MSG(cmd.taaIdx);
                laa = pMsg->xferEntry.trimBufAddr;
                nsId = pMsg->xferEntry.data.nsId;
                len = 1;
            }
            else
            {
                laa = gFtlTaaInfo[cmd.taaIdx].laa;
                info.dw1 = gFtlTaaInfo[cmd.taaIdx].dw1;
                nsId = info.nsId;
                len = info.cnt;
                pMsg = (MsgTrim_t *)FTL_OFST2MSG(info.msgIdx);
                Lut_PushQueue(cLcqTaaIndex, cmd.taaIdx);
                Trim_MinusReqCnt(pMsg);
            }

            //Debug_Log(cLogFtl, cLogInfo, ("[Lut] TrimRoot CID|%d.LAA|%x.R4K|%d.UNC|%d.fragId|%x<%x\n", pMsg->xferEntry.data.hostCmdId, laa, cmd.rand4K, cmd.unc, fragId, FTL_FRAG_COUNT));

            if(fragId < FTL_FRAG_COUNT)
            {
                if(len == 1)
                {
                    Trim_ClearPba(pMsg, fragId, nsId, laa, cmd.unc, cmd.rand4K);
                }
                else
                {
                    Trim_ClearL2P(pMsg, fragId, nsId, laa, len, cmd.unc);
                }
            }
            else
            {
                if(((fragId == FTL_UNMAP) && (cmd.unc == 1)) || ((fragId == FTL_UNC) && (cmd.unc == 0)))
                {
                    fragId = Trim_SetFragment(fragId, nsId, laa);
                    Trim_ClearL2P(pMsg, fragId, nsId, laa, len, cmd.unc);
                }
                else
                {
                    if (cmd.rand4K ||((!pMsg->xferEntry.reqCnt) && (!pMsg->xferEntry.entryCnt)))
                    {
                    #if (TRIM_UNALIGN_ENABLE == TRUE)
                        if (pMsg->xferEntry.data.uatrim == FALSE)
                        {
                            pMsg->xferEntry.data.opCode = (cmd.unc) ? cHcqWunc : cHcqTrimCpl;
                            LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
                            gLutMsgCount[cLcMsgCountTrim]--;
                        }
                        else
                        {
                            uint32_t* pEntry;
                            uint32_t  val = MAKE_PROCESS_UATRIM_DW0(pMsg->xferEntry.data.hostCmdId);
                            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
                            {
                                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d align done send to Buff...\n", pMsg->xferEntry.data.hostCmdId));
                                *pEntry = val;
                                HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
                            }
                            else
                            {
                                Lut_PushQueue(cLcqUaTrim, val);
                            }
                            LutMsg_PushTail(FMSG_POOL_WAIT_TRIM, (LutMsg_t *)pMsg);
                        }
                    #else
                        pMsg->xferEntry.data.opCode = (cmd.unc) ? cHcqWunc : cHcqTrimCpl;
                        LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
                        gLutMsgCount[cLcMsgCountTrim]--;
                    #endif
                    }
                }
            }
            break;
        }
        #endif
        case cLut_UpdateTrimVac4K:
        case cLut_UpdateTrimListVac:
        case cLut_UpdateBgTrimVac:
        {
            FTL_UpdateTrimVac(cmd, msbEnable, pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA, pTaaCq->field.LIST_CNT);
            break;
        }
#endif
        default :
        {
            D_PRINTF("Err Cmd|%d\n", cmd.opCode);
            ASSERT(0);
        }
    }
}


void inline FTL_IssueTaaRandom(uint32_t funcId , TaaSqEntry_t*  pTaaSq ,uint16_t cmdId ,uint64_t taaAddr, uint32_t value)
{
    if (pTaaSq == NULL) ASSERT(0);
    taaAddr = TAA_ADDR_CONVERT(taaAddr);

    pTaaSq->field.FUNCTION           = funcId;
    pTaaSq->field.CMD_ID             = cmdId;
    pTaaSq->field.ADDR_0             = U64_TO_U32_L(taaAddr);
    pTaaSq->field.ADDR_0_HI          = U64_TO_U32_H(taaAddr);
    pTaaSq->field.WR_RD_DATA_OR_MASK = value;

    HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
}
void inline FTL_IssueTaaList(uint32_t funcId , uint16_t cmd ,uint32_t writeLen, uint64_t taaAddr, uint64_t readAddr, uint64_t writeAddr)
{
    TaaSqEntry_t* pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

    ASSERT(pTaaSq != NULL);

    taaAddr = TAA_ADDR_CONVERT(taaAddr);

    pTaaSq->field.FUNCTION  = funcId;
    pTaaSq->field.LIST_LEN  = writeLen;
    pTaaSq->field.CMD_ID    = cmd;
    pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
    pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);
    pTaaSq->field.ADDR_1    = U64_TO_U32_L(readAddr);
    pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(readAddr);
    pTaaSq->field.ADDR_2    = U64_TO_U32_L(writeAddr);
    pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(writeAddr);

    HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
}
inline void FTL_TaaWriteDone(MsgUpdtL2P_t* pMsg)
{
#if (MULTI_CHUNK_ENABLE == TRUE)
    FtlWriteEntry_t data;
    data.dw0 = pMsg->xferEntry.data.dw0;

    if (data.multiChunk)
    {
        uint32_t* pEntry;
        uint32_t val = MAKE_PROCESS_MC_DW0(data.hostCmdId);
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            *pEntry = val;
            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
        }
        else
        {
            Lut_PushQueue(cLcqMCNext, val);
        }
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    }
    else
    {
        Lut_SendCQ((MsgUpdtL2P_t*)pMsg);
    }
#else
    Lut_SendCQ((MsgUpdtL2P_t*)pMsg);
#endif
}

//-----------------------------------------------------------------------------
/**
    TAA Issue / Done Request Handler
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void FTL_ProcTaaReq(void)
{
    TaaCqEntry_t* pTaaCq;
    uint32_t cmdCnt, loopCount;
    HalFwAvailBufAddr_t taaAvailInfo = {0};

    BEGIN_LUT_PERF_COUNTER();

    cmdCnt = loopCount = HalTaa_PopCqEntries(gTaaQueueMgr.pNormalCq, &taaAvailInfo, sizeof(TaaCqEntry_t));
    if (loopCount == 0)
        return;

    pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr0;
    while (loopCount--)
    {
        FTL_TaaDone(pTaaCq);

        taaAvailInfo.bufLen0--;
        if (taaAvailInfo.bufLen0 == 0)
        {
            taaAvailInfo.bufLen0 = taaAvailInfo.bufLen1;
            pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr1;
        }
        else
        {
            pTaaCq++;
        }
    }
    gTaaCnt += cmdCnt;
    TAA_UPDT_CQ(gTaaQueueMgr.pNormalCq, cmdCnt);
    STAGE_LUT_PERF_COUNTER(cLc_ProcTaaReq);
}

DRAM_CODE void FTL_ReleaseTableBlock(uint8_t pool, uint8_t all)  // release POR pool block.
{
    if (all)  // SS/Log complete release old table block.
    {
        while (MINI_SRU_POOL_CNT(pool) )
        {
            uint16_t ru = MINI_SRU_POOL_HEAD(pool);
            MiniRU_PushTail(MINIRU_STATE_FREE, MiniRU_PopHead(pool));
        }
    }
    else     // POR complete release old table block.
    {
        while (MINI_SRU_POOL_CNT(pool) )
        {
            uint16_t ru = MINI_SRU_POOL_HEAD(pool);


            if (ru != MINI_MASK) //gPorPaaAddr.b.block)
            {
                // Debug_Log(cLogFtl ,cLogInfo,("[Lut SD] Release: pool|%2d cnt|%2d head.ru|0x%4x Por.blk|0x%4x\n",
                //     pool, MINI_SRU_POOL_CNT(pool), ru, gPorPaaAddr.b.block));

                MiniRU_PushTail(MINIRU_STATE_FREE, MiniRU_PopHead(pool));
            }
            else
            {
                // Debug_Log(cLogFtl ,cLogInfo,("[Lut SD] ru = blk: break!\n"));

                break;
            }
        }
    }
}
//-----------------------------------------------------------------------------
/**
    LUT Get Current Header Free Page
**/
//-----------------------------------------------------------------------------
Paa_t FTL_GetNextPage(Paa_t paa)
{
    uint16_t plane = paa.b.plane;
    uint32_t cMini_Ru_Per_PU = MINISRU_PER_PU;

    if (++plane == gNfInfo.numPlane)
    {
        uint16_t die = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
        uint16_t page;

        plane = 0;

        if (++die == gSlcBadBlk[paa.b.block].raidPu)
        {
            die = 0;
            page = paa.b.page;
            if(++page == gNfInfo.numWl)
            {
                uint16_t ru = MINI_SRU_POOL_HEAD(MINIRU_STATE_POR);
                uint8_t cnt = MINI_SRU_POOL_CNT(MINIRU_STATE_POR);

                page = 0;
                while(cnt)
                {
                    if(paa.b.block == ru)
                    {
                        ru = MINI_SRU_NODE_NEXT(ru);
                        break;
                    }
                    else
                    {
                        ru = MINI_SRU_NODE_NEXT(ru);
                    }
                    cnt--;
                }
                if(ru == MINI_MASK)
                {
                    ru = gFtlCurHdr[MINIRU_STATE_POR].blk;
                }
                paa.b.block = ru;
                // D_PRINTF("[FTL] Type|%1d Next MiniRu|%4X\n", gFtlPorInfo.type, ru);
            }
            paa.b.page = page;
        }
        paa.b.ch    = DIE_TO_CH(die);
        paa.b.ce    = DIE_TO_CE(die);
        paa.b.lun   = DIE_TO_LN(die);
    }
    paa.b.plane = plane;
    return paa;
}
//-----------------------------------------------------------------------------
/**
    LUT Get Current Header Free Page
**/
//-----------------------------------------------------------------------------
Paa_t FTL_GetFreePage(uint32_t flushType)
{
    Paa_t paa;
    FtlHeaderInfo_t curHdr;

    if(FTL_CURRENT_HEADER_SLC_NEW(flushType))
    {
        uint16_t puId=0, minPuId, MaxPuId;

        gFtlCurHdr[flushType].blk = MiniRU_PopHead(MINIRU_STATE_ERASE);

        minPuId = MINIRU_TO_DIE(gFtlCurHdr[flushType].blk, puId);
        MaxPuId = minPuId + MINISRU_PER_DIE;

        gFtlCurHdr[flushType].die   = 0;
        gFtlCurHdr[flushType].page  = 0;
        gFtlCurHdr[flushType].plane = 0;

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Raid_GetRaidGroup(flushType, gFtlCurHdr[flushType].blk, gFtlCurHdr[flushType].page, gFtlCurHdr[flushType].die);
#endif

        if ((flushType >= MINIRU_STATE_POR) && (flushType < MINIRU_STATE_MAX))
        {
            SYSINFO->d.FtlData.d.l2pAllocCnt++;
        }


        // Debug_Log(cLogFtl ,cLogInfo,("[Mini] T|%1d B|%4X ED|%1d Pu|%3d -> %3d\n",
        //    flushType, gFtlCurHdr[flushType].blk, MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE), minPuId, MaxPuId ));
        // Debug_Log(cLogFtl ,cLogInfo, ("[FTL] GetFreePage: ftlWritePageCnt|0x%8X . 0x%8X\n",
        //     U64_TO_U32_H(SYSINFO->d.FtlData.d.ftlWritePageCnt),
        //     U64_TO_U32_L(SYSINFO->d.FtlData.d.ftlWritePageCnt) ));
    }

    curHdr.blk   = gFtlCurHdr[flushType].blk;
    curHdr.die   = gFtlCurHdr[flushType].die;
    curHdr.page  = gFtlCurHdr[flushType].page;
    curHdr.plane = gFtlCurHdr[flushType].plane;

    paa.all      = 0;
    paa.b.lun    = DIE_TO_LN(curHdr.die);
    paa.b.ce     = DIE_TO_CE(curHdr.die);
    paa.b.ch     = DIE_TO_CH(curHdr.die);
    paa.b.plane  = curHdr.plane;
    paa.b.page   = curHdr.page;
    paa.b.block  = curHdr.blk;

    if (++curHdr.die == gSlcBadBlk[curHdr.blk].raidPu)
    {
        curHdr.die = 0;

        if(++curHdr.page >= gNfInfo.numWl)
        {
            MiniRU_PushTail(flushType, curHdr.blk);
            curHdr.blk = MINI_MASK;
            // D_PRINTF("SLC T|%1d Close Block\n", flushType);
        }
        else
        {
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            Raid_GetRaidGroup(flushType, curHdr.blk, curHdr.page, curHdr.die);
#endif
        }
    }

    gFtlCurHdr[flushType].blk   = curHdr.blk;
    gFtlCurHdr[flushType].die   = curHdr.die;
    gFtlCurHdr[flushType].page  = curHdr.page;
    gFtlCurHdr[flushType].plane = curHdr.plane;
    return paa;
}
//-----------------------------------------------------------------------------
/**
    FTL Proc SLC NAND Write/Read

    @param[in]  paa      : flush paa addr
    @param[in]  addr     : FTL dram addr
    @param[in]  numPlane : Flush number of planes (in log is 16K (1 plane))
    @param[in]  update   : Set if write
    @param[in]  ssType   : used to save flush pba addr for SPOR
    @param[in]  runtime  : check is runtime flush SS/Log or Shutdown
    @param[in]  ssIdx    : Snapshot idx in round
**/
//-----------------------------------------------------------------------------
uint8_t FTL_NandJob(Paa_t paa, uint64_t addr, uint8_t update, uint8_t css, uint8_t flushType)
{
    FioReq_t* pReq;
    uint32_t waitPool;
    uint8_t result = FMSG_CMD_COMPLETE;
    //uint8_t numPlane = (update) ? FTL_PLANE_NUM : 1;

    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);


    SsLog_FioJobFill(pReq, paa, addr, update, ((uint32_t)gFtlAuxBufAddr), css, flushType);

    SYSINFO->d.FtlData.d.ftlWritePageCnt += FTL_PLANE_NUM;

    //D_PRINTF("[FTL][NAND]pReq rid|%d addr|%8X die | %d\n",pReq->reqHdr.rid , (uint32_t)pReq,pReq->reqHdr.die);
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);
    return result;
}

tFMSG_CMD_STATUS FTL_FlushAccessTable(void)
{
    Paa_t     paa={};
    uint64_t  size = FTL_TABLE_ALLSIZE;
    uint8_t   status = FMSG_CMD_POSTPONE;

    while(gFtlPorInfo.size)
    {
        if((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 2) && gFtlPorInfo.size)
        {
            if (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) && PLP_CHECK_STATUS(PLP_CHARGE))
            {
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE] <= RAID_REQ_RSVD_PLP) break;
#endif

                paa = FTL_GetFreePage(MINIRU_STATE_POR);

                if (!FTL_ChkBadBlock(paa))
                {
                    if(gFtlPorInfo.flushL2P == TRUE)
                    {
                        D_PRINTF("[LUT] flushL2P: retryCnt|%1d\n", gFtlPorInfo.retryCnt);

                        SYSINFO->d.FtlData.d.FtlTableAddr = paa.all;
                        gFtlPorInfo.flushL2P = FALSE;
                    }

                    if (gFtlPorInfo.size == FTL_TABLE_SIZE + FTL_MSBLINK_SIZE + FTL_LOG_SIZE * FTL_LOG_GROUP_CNT)
                    {
                        // gFtlPorInfo.addr = (uint64_t)&gFtlTableAll[0];
                        gFtlPorInfo.addr = (uint64_t)gFtlTable;
                        //SYSINFO->d.FtlData.d.FtlRootAddr = paa.all;
                    }
                    else if (gFtlPorInfo.size == FTL_MSBLINK_SIZE + FTL_LOG_SIZE * FTL_LOG_GROUP_CNT)
                    {
                        gFtlPorInfo.addr = (uint64_t)gFtlMsbBmp;
                        //SYSINFO->d.FtlData.d.FtlRootAddr = paa.all;
                    }
                    else if ((gFtlPorInfo.size <= FTL_LOG_SIZE * FTL_LOG_GROUP_CNT) && (gFtlPorInfo.size > FTL_LOG_SIZE))
                    {
                        if(gFtlPorInfo.flushLastLog == TRUE)
                        {
                            SYSINFO->d.FtlData.d.LastLogAddr = paa.all;
                            gFtlPorInfo.flushLastLog = FALSE;
                        }

                        gFtlPorInfo.addr = (uint64_t)gLogQueueMgr.logJob[gFtlLogInfo[0].jobIdx].pLog;
                        Debug_Log( cLogFtl,cLogInfo, ("[FTL ] LastLog|%d ddr|0x%8X\n", 0, gFtlPorInfo.addr));
                    }
                    else if (gFtlPorInfo.size <= FTL_LOG_SIZE)
                    {
                        gFtlPorInfo.addr = (uint64_t)gLogQueueMgr.logJob[gFtlLogInfo[1].jobIdx].pLog;
                        Debug_Log( cLogFtl,cLogInfo, ("[FTL ] LastLog|%d ddr|0x%8X\n", 1, gFtlPorInfo.addr));
                    }
                    // D_PRINTF("[LUT] W T|%1d Addr|%2X.%8X Size|%2X.%8X Paa|%8X B|%2d Page|%4d CH.CE.LUN|%2d.%1d.%1d Pl|%1d C|%3d\n",
                    //     MINIRU_STATE_POR,
                    //     U64_TO_U32_H(gFtlPorInfo.addr), U64_TO_U32_L(gFtlPorInfo.addr),
                    //     U64_TO_U32_H(gFtlPorInfo.size), U64_TO_U32_L(gFtlPorInfo.size), paa.all, paa.b.block, paa.b.page,
                    //     paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE], MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE));

                    FTL_NandJob(paa, gFtlPorInfo.addr, TRUE, BE_REQ_SHUTDOWN, MINIRU_STATE_POR);
                    gFtlPorInfo.size -= MIN(gFtlPorInfo.size, (FTL_PLANE_NUM * 16 * KBYTE));
                    gFtlPorInfo.addr += (FTL_PLANE_NUM * 16 * KBYTE);
                }
            }
            else
            {
                return FMSG_CMD_POSTPONE;
            }
        }
        else
        {
            break;
        }
    }
    if(gFtlPorInfo.size == 0)
    {
        status = FMSG_CMD_COMPLETE;
    }
    return status;
    // return 0;
}

// DRAM_CODE void FTL_SetBadBlock(uint16_t sru, uint16_t die, uint8_t opCode)
// {
//     uint16_t miniRu, miniDie, puId;
//     miniDie = (die % MINISRU_PER_DIE);
//     miniRu  = ((sru - FTL_RU_START) * SRU_PER_MINI_CNT + (die / MINISRU_PER_DIE));
//     puId    = (MINISRU_PER_DIE - 1);

//     // set bmp;
//     if (gSlcBadBlk[miniRu].bmp & BIT(miniDie))
//     {
//         D_PRINTF("[LUT] SetBadBlk: sru|%d die|%2d op|%2d miRu|%d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
//             sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
//             gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);
//         // ASSERT(0);
//         return;
//     }

//     gSlcBadBlk[miniRu].bmp |= BIT(miniDie);
//     gSlcBadBlk[miniRu].remainCnt--;
//     if (opCode == cReqMediaWriteSlc)
//     {
//         gSlcBadBlk[miniRu].writeFailCnt++;
//     }
//     else if (opCode == cReqMediaEraseSlc)
//     {
//         gSlcBadBlk[miniRu].eraseFailCnt++;
//     }
//     else if (opCode == cReqMediaReadSlc)
//     {
//         gSlcBadBlk[miniRu].readFailCnt++;
//     }

//     if ((gSlcBadBlk[miniRu].remainCnt < 2) || (gSlcBadBlk[miniRu].raidPu == 0)) ASSERT(0);
//     if ((gSlcBadBlk[miniRu].remainCnt + gSlcBadBlk[miniRu].writeFailCnt + gSlcBadBlk[miniRu].eraseFailCnt + gSlcBadBlk[miniRu].readFailCnt) != MINISRU_PER_PU)
//     {
//         D_PRINTF("[LUT] assert: sru|%d die|%2d op|%2d miRu|%d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
//             sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
//             gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);
//         ASSERT(0);
//     }

// #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
//     while(puId)
//     {
//         if (!(gSlcBadBlk[miniRu].bmp & BIT(puId)))
//         {
//             gSlcBadBlk[miniRu].raidPu = puId;
//             break;
//         }
//         puId--;
//     }
// #endif

//     D_PRINTF("[LUT] SetBadBlk: sru|%3d die|%2d op|%2d miRu|%3d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
//         sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
//         gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);
// }

// uint8_t FTL_ChkBadBlock(Paa_t paa) //(Paa_t paa)
// {
//     uint16_t miniRu, miniDie;
//     uint8_t chkBadPu; // chkRaidPu;

//     miniRu      = paa.b.block;
//     miniDie     = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
//     chkBadPu    = FALSE;
//     // chkRaidPu   = FALSE;

//     if ((miniRu > (FTL_SLC_RU_CNT * SRU_PER_MINI_CNT)) || (miniDie > (MINISRU_PER_DIE - 1)))
//     {
//         Debug_Log( cLogFtl,cLogInfo, ("[FTL ] miniRu|%d miniDie|%d\n", miniRu, miniDie));
//         ASSERT(0);
//     }

//     chkBadPu    = GET_BIT(gSlcBadBlk[miniRu].bmp, miniDie);

// // #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED)
// //     chkRaidPu   = (gSlcBadBlk[miniRu].raidPu == miniDie)? TRUE : FALSE;
// // #endif

//     // if (((chkBadPu) == TRUE) && (paa.b.page < 5) && (SYSINFO->d.FtlData.d.PorQbtTag == FALSE)) // print when write flush;
//     // {
//     //     D_PRINTF("[LUT] ChkBadBlock: miniRu|%3d miniDie|%2d chkBadPu|%1d\n",
//     //         miniRu, miniDie, chkBadPu);
//     // }

//     return chkBadPu;
// }
//-----------------------------------------------------------------------------
/**
    FTL Handle Table: opCode 0: read/ 1: write
**/
//-----------------------------------------------------------------------------
tFMSG_CMD_STATUS FTL_ShutDummy(LutAdminCmdMsg_t* pMsg)
{
    Paa_t     paa={};
    uint8_t   status = FMSG_CMD_POSTPONE;
    uint32_t  wlDummy = 0;
    uint32_t  count = 0;

    if (pMsg->sts.shutdown.count == 0)
    {
        if ((gFtlCurHdr[MINIRU_STATE_POR].page + gNfInfo.wlPerLayer) >= gNfInfo.numWl)
        {
            wlDummy = (gNfInfo.numWl - gFtlCurHdr[MINIRU_STATE_POR].page);
        }
        else
        {
            wlDummy = gNfInfo.wlPerLayer;
        }
        pMsg->sts.shutdown.count = ((wlDummy * (MINISRU_PER_DIE - 1)) - gFtlCurHdr[MINIRU_STATE_POR].die);
    }
    count = pMsg->sts.shutdown.count;

    while(count)
    {
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            if (!gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]) break;
#endif
            paa = FTL_GetFreePage(MINIRU_STATE_POR);

            if (!FTL_ChkBadBlock(paa))
            {
                if(count == 1)
                {
                    D_PRINTF("[LUT] dummy: B|%2d Page|%4d CH.CE.LUN|%2d.%1d.%1d cnt|%2d\n",
                        paa.b.block, paa.b.page, paa.b.ch, paa.b.ce, paa.b.lun, gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE] );
                }

                FTL_NandJob(paa, (uint64_t)gSporDummyBufAddr, TRUE, BE_REQ_SHUTDOWN, MINIRU_STATE_POR);
            }
        }
        else
        {
            break;
        }
        count--;
    }
    pMsg->sts.shutdown.count = count;

    if (count == 0)
    {
        status = FMSG_CMD_COMPLETE;
    }
    return status;
}

tFMSG_CMD_STATUS FTL_ShutHandleTable(void)
{
    tFMSG_CMD_STATUS status;
    status = FTL_FlushAccessTable();
    return status;
}

FtlRbReadInfo_t FTL_FlashReadFio(uint64_t addr, uint64_t size, Paa_t miniPaa)
{
    FioReq_t* pReq;
    FtlRbReadInfo_t readInfo;
    Paa_t paa;
    uint32_t miniDie, sRu;
    uint8_t beCoreOfst, planeCnt;
    planeCnt = 0;

    while (planeCnt < FTL_PLANE_NUM)
    {
        if (FTL_ChkBadBlock(miniPaa))
        {
            miniPaa = FTL_GetNextPage(miniPaa);
        }
        else
        {
            paa = miniPaa;
            pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            pReq->pMsgHost            = NULL;
            pReq->reqHdr.op           = cReqMediaReadSlc;
            pReq->sq.css              = BE_REQ_POR;
            pReq->sq.flag             = FIO_F_NO_MKERR;
            pReq->reqHdr.readFlowCtrl = cXferFwll;
            pReq->reqHdr.auFmt        = cMediaAuFmtE2e512BAux;

            miniDie                  = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
            pReq->reqHdr.die         = MINIRU_TO_DIE(paa.b.block, miniDie);
            pReq->sq.bufAddr         = (addr >> SSD_ADDR_SHIFT);
            pReq->reqHdr.cpuId       = _CPU_FUNC_;
            pReq->sq.auxAddr         = (uint32_t)gFtlAuxBufAddr;

            beCoreOfst  = BE_CORE_ID(pReq->reqHdr.die);
            sRu         = MINIRU_TO_SRU(paa.b.block);
            paa.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
            paa.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
            paa.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
            paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, paa.b.plane)];
            gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)] = paa;

            pReq->sq.paaAddr         = paa.all;
            pReq->sRu                = sRu;
            pReq->sq.paaCnt          = gNfInfo.numFrag;

            // Debug_Log(cLogFtl, cLogInfo, ("[FTL ] Ftl read: SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d Pg|%3d Pl|%1d -> B|%4X waitPool|%d rid|%d\n",
            //     sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, paa.b.plane, paa.b.block, beCoreOfst, pReq->reqHdr.rid));
            // Debug_Log(cLogFtl, cLogInfo, ("[FTL ] addr|%2x.%8x size|%2x.%8x\n",
            //     U64_TO_U32_H(addr), U64_TO_U32_L(addr),
            //     U64_TO_U32_H(size), U64_TO_U32_L(size) ));

            FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + beCoreOfst, pReq);
            addr        += (16 * KBYTE);
            size        -= MIN(size, (16 * KBYTE));
            miniPaa     = FTL_GetNextPage(miniPaa);

            planeCnt++;
        }
    }

    readInfo.addr = addr;
    readInfo.size = size;
    readInfo.miniPaa = miniPaa;

    return readInfo;
}

//-----------------------------------------------------------------------------
/**
    FTL Rebuild Table: opCode
**/
//-----------------------------------------------------------------------------
FtlRbInfo_t FTL_FlashReadTable(uint64_t addr, uint64_t size, Paa_t miniPaa, uint8_t tableType)
{
    FtlRbInfo_t info;
    FtlRbReadInfo_t readInfo;
    uint32_t prevMiniBlock = miniPaa.b.block;
    uint32_t sRu = DWORD_MASK, die;
    uint8_t waitSetBad = FALSE;
    readInfo.addr = addr;
    readInfo.size = size;
    readInfo.miniPaa = miniPaa;

    Debug_Log(cLogFtl ,cLogInfo,("[FTL ] FlashReadTable: addr|%2x.%8x size|%2x.%8x miniPaa|%8x\n",
        U64_TO_U32_H(addr), U64_TO_U32_L(addr),
        U64_TO_U32_H(size), U64_TO_U32_L(size),
        miniPaa.all));

    while ((readInfo.size) && (smPorReadFail == FALSE))
    {
        if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > (FTL_PLANE_NUM + FTL_POR_RAID_RSVD)) && (waitSetBad == FALSE)) // plane 2 + Lut_ProcMediaDone 1
        {
            readInfo = FTL_FlashReadFio(readInfo.addr, readInfo.size, readInfo.miniPaa);

            #if(RAM_DRIVE == FALSE)
            Lut_ProcMediaReq();
            Lut_ProcMediaDone(); // pReq -> FIO_REQ_POOL_SLC_RAID_RECOVERY
            #endif
        }
        else
        {
            #if(RAM_DRIVE == FALSE)
            Lut_ProcMediaDone();
            #endif
        }

        if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY]) || (gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_RECOVERY]))
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
            {
                Lut_SporRaidRecovery(RAID_POR); // pXorReq -> FIO_REQ_POOL_POR_RAID_RECOVERY, 32 pXorReq then pErrorReq -> pop FIO_REQ_POOL_SLC_RAID_RECOVERY
            }
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_RECOVERY] && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
            {
                FioReq_t* pRaidFioReq;
                pRaidFioReq = FIO_PopReqHead(FIO_REQ_POOL_POR_RAID_RECOVERY);

                Lut_PlpProcBeReq(pRaidFioReq); // pXorReq -> back end; pParityReq -> back end

                #if(RAM_DRIVE == FALSE)
                Lut_ProcMediaDone(); // back end -> pXorReq, Lut_ReqDone_ProcReqDoneXor, pXorReq -> free; pParityReq -> FIO_REQ_POOL_POR_RAID_RECOVERY
                #endif  // Lut_ReqDone_DataOut, pParityReq -> free, pErrorReq -> free, pRaidReq -> slc free
            }
        }

        if ((tableType == POR_FTL_TABLE) && (prevMiniBlock != readInfo.miniPaa.b.block))
        {
            waitSetBad = TRUE;
            if ((gFioReqInfo->reqWaitBmap == 0) && (Lut_CheckMediaDone() == TRUE))
            {
                for (uint32_t pu = 0; pu < MINISRU_PER_DIE; pu++)
                {
                    if (gPorReadBadDie[(pu + MINISRU_PER_DIE * tableType)] == TRUE)
                    {
                        sRu = MINIRU_TO_SRU(prevMiniBlock);
                        die = MINIRU_TO_DIE(prevMiniBlock, pu);
                        FTL_SetBadBlock(sRu, die, cReqMediaReadSlc);

                        Debug_Log(cLogFtl ,cLogInfo,("[FTL ] badMini: prevMiniBlock|%d sRu|%d pu|%d read|%d\n",
                            prevMiniBlock, sRu, pu, gPorReadBadDie[(pu + MINISRU_PER_DIE * tableType)]));
                    }
                }
                MEM_CLR(&gPorReadBadDie[MINISRU_PER_DIE], sizeof(uint8_t) * MINISRU_PER_DIE);
                prevMiniBlock = readInfo.miniPaa.b.block;
                waitSetBad = FALSE;
            }
        }
    }


    while((gFioReqInfo->reqWaitBmap != 0) || (Lut_CheckMediaDone() == FALSE) ||
        (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY]) ||
        (gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_RECOVERY]))
    {
        Debug_Log(cLogFtl, cLogDebug, ("[FTL ] FlashReadTable: reqWaitBmap|%d Lut_CheckMediaDone|%d SLC_RAID|%d POR_RAID|%d\n",
            gFioReqInfo->reqWaitBmap, Lut_CheckMediaDone(),
            gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY],
            gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_RECOVERY]));

        #if(RAM_DRIVE == FALSE)
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
        #endif

        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            Lut_SporRaidRecovery(RAID_POR);
        }
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_RECOVERY] && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            FioReq_t* pRaidFioReq;
            pRaidFioReq = FIO_PopReqHead(FIO_REQ_POOL_POR_RAID_RECOVERY);


            Lut_PlpProcBeReq(pRaidFioReq);
        }
    }

    info.miniPaa        = readInfo.miniPaa;
    info.status         = smPorReadFail;
    return info;
}

//-----------------------------------------------------------------------------
/**
    FTL Rebuild Table: opCode
**/
//-----------------------------------------------------------------------------

DRAM_CODE uint32_t FTL_RebuildTable(void)
{
    Paa_t miniPaa;
    FtlRbInfo_t info;
    uint64_t addr, size;
    Debug_Log(cLogFtl ,cLogInfo,("[FTL ] POR Rebuild Start\n"));

    // Read L2P
    miniPaa.all = SYSINFO->d.FtlData.d.FtlTableAddr;
    addr = gFtlFragStartAddr;
    size = FTL_L2P_SIZE;
    info = FTL_FlashReadTable(addr, size, miniPaa, POR_FTL_TABLE);

    if (!info.status)
    {
        // Read Root Table.
        //miniPaa.all = SYSINFO->d.FtlData.d.FtlRootAddr;
        addr = (uint64_t)gFtlTable;
        size = FTL_TABLE_SIZE;
        info = FTL_FlashReadTable(addr, size, info.miniPaa, POR_FTL_TABLE);

        addr = (uint64_t)gFtlMsbBmp;
        size = FTL_MSBLINK_SIZE;
        info = FTL_FlashReadTable(addr, size, info.miniPaa, POR_FTL_TABLE);
    }

    Debug_Log(cLogFtl ,cLogInfo,("[FTL ] POR Rebuild End\n"));
    return info.status;
}

//-----------------------------------------------------------------------------
/**
    FTL Update Root Table

    @param[in]  nsId
    @param[in]  lba
    @param[out] fragId
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t FTL_UpdateRootTable(FTLLbaInfo_t lbaInfo) //root table[nsid]-> val
{
    FtlRootInfo_t info;

    info = FTL_LookUpRootTable(lbaInfo); // Get frag Id from root table

    if(info.fragId == FTL_UNMAP || info.fragId == FTL_UNC)
    {
        info.fragId = FTL_PopQueue(FTL_FREE_TABLE_POOL);
        gFtlTable[info.entry] = info.fragId;
        FTL_UpdateLink(lbaInfo.nsId, info.fragId, lbaInfo.lba, lbaInfo.nsId);
    }
    return info.fragId;
}

#if 0
ATTR_ALWAYS_INLINE void FTL_LookupRoot(MsgUpdtL2P_t* pMsg)
{
    TaaSqEntry_t* pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    FtlCMD_t cmd = {0};
    uint64_t taaAddr;
    uint32_t rootEntry;
    FtlWriteEntry_t data;
    data.dw0 = pMsg->xferEntry.data.dw0;

    //Debug_Log(cLogFtl ,cLogInfo,("[FTL ] Root ID|%3d N|%2d Laa|%8X Cnt|%1d\n",
    //     pMsg->xferEntry.data.hostCmdId, pMsg->xferEntry.data.nsId, pMsg->xferEntry.laa, pMsg->xferEntry.data.wdrCnt));

    rootEntry  = FTL_ROOT_START_ENTRY(data.nsId) + (pMsg->xferEntry.laa >> FTL_ENTRY_COUNT_BIT);
    taaAddr    = (uint64_t)&gFtlTable[rootEntry];
    cmd.opCode = cLut_LookupRoot;
    cmd.taaIdx= FTL_MSG2OFST(pMsg);
    // Send TAA
    FTL_IssueTaaRandom(cTaaRandomRead, pTaaSq, cmd.all16, taaAddr, 0);

    gTaaCnt -= (data.wdrCnt + 2);

    if (!data.rand4k)
    {
        gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt -= 2;
    }
}
#endif
ATTR_ALWAYS_INLINE void FTL_UpdateRandomL2P(MsgUpdtL2P_t* pMsg, uint32_t laa, uint32_t fragId, Pba_t* pba, uint32_t opCode)
{
    TaaSqEntry_t* pTaaSq;
    FtlFragPba4B_t startPba;
    FtlCMD_t cmd= {0};
    uint64_t taaAddr;
    uint32_t fragEntry;
    uint32_t msbPba = 0, msbEnable = gFtlMsbEnable;
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    if (pMsg->xferEntry.data.trimupdate)
    {
        pba = FTL_PBABUF(pMsg->xferEntry.data.hostCmdId, pMsg->xferEntry.data.wdrCnt, 2);
        pMsg->xferEntry.data.wdrCnt = 1;
    }
    #endif
    #if (VPINFO_ENABLE == TRUE)
    uint8_t plIdx = 0;
    startPba   = FTL_MsgPbaToFragmentPba4B(pba, &msbPba, &plIdx);
    #else
    startPba   = FTL_MsgPbaToFragmentPba4B(pba, &msbPba);
    #endif
    fragEntry  = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
    taaAddr    = FTL_PBA_ADDR(fragId, fragEntry);
    cmd.opCode = opCode;

    if(msbEnable)
    {
        FtlTaaInfo_t info={0};
        cmd.taaIdx = Lut_PopQueue(cLcqTaaIndex);
        cmd.msb = msbPba;
        info.fragId = fragId;
        info.fragEntry = fragEntry;
        info.msgIdx = FTL_MSG2OFST(pMsg);

        gFtlTaaInfo[cmd.taaIdx].dw1 = info.dw1;
        gFtlTaaInfo[cmd.taaIdx].dw2 = info.dw2;
        gFtlTaaInfo[cmd.taaIdx].startPba = startPba.all32;
    }
    else
    {
        cmd.taaIdx= FTL_MSG2OFST(pMsg);
        FTL_UPDATE_4T8T_LOG(fragId, FTL_LOG_TYPE_UPDATE, fragEntry, startPba.all32, 1);
    }
    // Send TAA
    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);

    FTL_IssueTaaRandom(cTaaRandomExchange, pTaaSq, cmd.all16, taaAddr, startPba.all32);

    gTaaCnt--;
    //update log.
    //FTL_FRAGPBA2LOGPBA(logPba, startPba, msbPba, 0)
    //if(gDebug) FTL_DumpFragmentPba4BDetail(startPba , 0 ,0);
}
//-----------------------------------------------------------------------------
/**
    FTL Update L2P
**/
//-----------------------------------------------------------------------------
void FTL_UpdateL2P(MsgUpdtL2P_t* pMsg, uint32_t wdrCnt, uint32_t* fragId, uint32_t* writeIdx, uint32_t hostCmdId,  uint32_t maxWdrCnt)
{
    FtlFragPba4B_t startPba;
    FtlCMD_t cmd = {0};
    Pba_t* pba;
    uint32_t writeLen, laa = pMsg->xferEntry.laa;
    uint32_t len;
    uint32_t idx, fragEntry, rootEntry;
    uint32_t taaIndex, cnt = 0;
    uint32_t msbPba = 0, msbEnable = gFtlMsbEnable;

    pba = FTL_PBABUF(hostCmdId, wdrCnt, maxWdrCnt);
    len = pba->paaCnt;

    #if (VPINFO_ENABLE == TRUE)
    uint8_t plIdx = 0;
    startPba   = FTL_MsgPbaToFragmentPba4B(pba, &msbPba, &plIdx);
    #else
    startPba   = FTL_MsgPbaToFragmentPba4B(pba, &msbPba);
    #endif
    fragEntry  = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);

    cmd.opCode = cLut_UpdateListVac;

    while(len)
    {
        FtlTaaInfo_t info={0};
        FtlFragPba4B_t* pPba = NULL;
        uint64_t taaAddr,readAddr, writeAddr;
        uint32_t taaCnt = 0;

        writeLen   = MIN((FTL_ENTRY_COUNT - fragEntry), FTL_TAA_MAX_XFER_COUNT);
        writeLen   = MIN(writeLen, len);
        taaCnt     = writeLen;

        taaIndex   = Lut_PopQueue(cLcqTaaIndex);

        idx        = taaIndex * FTL_FLUSH_PAGE;
        taaAddr    = (uint64_t)TAA_ADDR_CONVERT(FTL_PBA_ADDR(*fragId, fragEntry));
        readAddr   = (uint64_t)&gFtlReadPba[idx];
        writeAddr  = (uint64_t)&gFtlWritePba[idx];
        cmd.taaIdx = taaIndex;

        //info.offset = idx;
        info.msgIdx = FTL_MSG2OFST(pMsg);
        pMsg->taaCnt++;

        pPba = (FtlFragPba4B_t*)writeAddr;
        //---------------------------------------------------
        if(msbEnable)
        {
            info.fragId = *fragId;
            info.fragEntry= fragEntry;
            info.cnt= msbPba;
            gFtlTaaInfo[taaIndex].startPba = startPba.all32;
        }
        else
        {
            FTL_UPDATE_4T8T_LOG(*fragId, FTL_LOG_TYPE_UPDATE, fragEntry, startPba.all32, writeLen);
        }

        while(taaCnt--)
        {
            *pPba++   = startPba;
            *writeIdx = *writeIdx + 1;
            fragEntry++;

            #if (VPINFO_ENABLE == TRUE)
            FTL_FragPba4BToGetNextPba(&plIdx, pba->paaL.plCnt, pba->plBmp, &startPba, taaCnt);
            #else
            FTL_FragPba4BToGetNextPba(&startPba, taaCnt);
            #endif
        }

        //---------------------------------------------------
        // send TAA.
        FTL_IssueTaaList(cTaaListExchange, cmd.all16, writeLen, taaAddr, readAddr, writeAddr);
        gTaaCnt--;
        //---------------------------------------------------
        len -= writeLen;
        laa += writeLen;

        gFtlTaaInfo[taaIndex].dw1 = info.dw1;
        if(msbEnable)
        {
            gFtlTaaInfo[taaIndex].dw2 = info.dw2;
        }

        if( (fragEntry == FTL_ENTRY_COUNT) && ((len) || ((wdrCnt + 1) < maxWdrCnt)) )
        {
            uint32_t nsId = pMsg->xferEntry.data.nsId;
            fragEntry = 0;
            rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
            *fragId   = gFtlTable[rootEntry];

            if (*fragId > FTL_HOST_FRAG_COUNT)
            {
                *fragId = FTL_PopQueue(FTL_FREE_TABLE_POOL);
                gFtlTable[rootEntry] = *fragId;
                FTL_UpdateLink(nsId, *fragId, laa, nsId);
            }
        }
    }
    pMsg->xferEntry.laa = laa;
}

void FTL_UpdateLink(uint32_t tableId, uint32_t fragId , uint32_t lba, uint32_t nsId)
{
    FtlFragLink_t fragLink;
    fragLink.all32 = 0;

    switch (tableId)
    {
        case FTL_TABLE_ID_TRIM://nsId to trim
        {
            fragLink.tableId       = nsId;
            fragLink.unc           = GET_BIT(fragId, 31); //to save unc in fragId for trim table
            BIT_CLR(fragId , FTL_UNC_BIT);
            fragLink.tableEntry    = 0;
            fragLink.trimPool      = TRUE;
            //fragLink.nsToFree      = FALSE;
            //if (gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ][LINK] unc|%d fragId|%d nsId|%d\n",fragLink.unc ,fragId, nsId));
            break;
        }
        case FTL_TABLE_ID_FREE:
        {
            fragLink.tableId       = FTL_TABLE_ID_FREE;
            fragLink.tableEntry    = 0;
            fragLink.trimPool      = FALSE;

            // if(gFtlLink[fragId].tableId < FTL_NS_COUNT && gFtlLink[fragId].trimPool == FALSE)//nsid to Free
            // {
            //     D_PRINTF("[FMT] fragId:0x%4X nsToFree!\n", fragId);
            //     fragLink.nsToFree = TRUE;
            // }
            //else  trim to Free
            break;
        }
        default://free to Root
        {
            fragLink.tableId        = nsId;
            fragLink.tableEntry     = (lba >> FTL_ENTRY_COUNT_BIT); //calculate root table belong
            fragLink.trimPool       = FALSE;
            //fragLink.nsToFree       = FALSE;
            //ASSERT(0);
            break;
        }
    }
    if(fragId >= FTL_HOST_FRAG_COUNT) ASSERT(0);

    gFtlLink[fragId].all32 = fragLink.all32;
    //FTL_IssueTaaLinkJob(TAA_ADDR_CONVERT(FTL_FRAG_ADDR(fragId)), fragLink.all32);
    FTL_UPDATE_LINK_LOG(fragId,FTL_LOG_TYPE_LINK, fragLink.all32);
}

void FTL_IpccUpdateSruPool(uint16_t sRu, FtlSruMoveType_t type)
{
    uint32_t* pEntry0 = NULL;
    uint32_t* pEntry1 = NULL;
    uint32_t  dw0;
    uint32_t  sRuPuId = SRU_PU_ID;

    if (type == cSRU_Vac_Zero)
    {
        SRU_NODE_TAG(sRu) = FALSE;
        Lut_PushRel(sRu);
    }
    else if((pEntry0 = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
    {
        dw0 = (type == cSRU_Can_Low)? MAKE_PUSH_RU_TO_CAN_DW0(sRu, sRuPuId, 1):MAKE_PUSH_RU_TO_CAN_DW0(sRu, sRuPuId, 0);
        *pEntry0 = dw0;
        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
    }
}

void FTL_CopyBuffer(uint32_t dstAddr, uint32_t srcAddr, uint32_t size)
{
    TimerTick_t xorTick;
    bool enableLog = TRUE, timeout = FALSE;
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] == 0)
    {
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
    HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, 0);
    xorTick = HalTimer_ReadGlobalTimerTick();
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)
    {
        if (HalTimer_GetElapsedTimeUsec(xorTick) > 2000 && enableLog)
        {
            // HalApb_SetGpioOutputValue(cPin6, 1);
            //D_PRINTF("[XORL] TimeOut!!!!\n");
            D_PRINTF("STAT|%x\n", rUmctl2Mp.pstat.all);
            enableLog = FALSE;
            timeout   = TRUE;
        }
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
    if (timeout) D_PRINTF("DONE STAT|%x\n", rUmctl2Mp.pstat.all);
}

void FTL_SaveShutdownInfo(void)
{
    //----------------------------- PlacementCtrl -----------------------------
    MEM_COPY(&SYSINFO->d.PlmtMgr                                        , gPlmtMgr                                  , (sizeof(PlacementMgr_t)      * MAX_PLACEMENT_ID_CNT)); // 4T:5525B 8T:10965B 16T: 21845B

    MEM_COPY(&SYSINFO->d.FtlData.d.nmEraseMgr[0]                        , (uint32_t*)smNMEraseMgr                   , (sizeof(NMEraseMgr_t)));

    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.TlcBadBlk)                    , (uint32_t)(smTlcBadBlk)                   , (sizeof(BadBlockMgr_t)       * TLC_BAD_BLOCK_CNT)); //16T: 8704B
    #if (!(CHK_FW_TYPE(FW_AGING)))
    Lut_SendPlpMarker(PlpMrkSaveSysinfoPlmtl);
    #endif
    MEM_COPY(&SYSINFO->d.FtlData.d.gBadBlockCnt                         , (uint32_t*)(smBadBlkCnt)                   , (sizeof(uint32_t)));
    MEM_COPY(&SYSINFO->d.FtlData.d.curMaxEc                             , (uint32_t*)(smCurMaxEc)                    , (sizeof(uint32_t)));

    //----------------------------- reclainUnitManager ------------------------
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.PuRuPlBmp)                    , (uint32_t)(smRuPlBM)                      , (sizeof(uint8_t)             * ((SI_MAX_PU_PER_RU   * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU) >> 3))); //207.75KB
    MEM_COPY(&SYSINFO->d.FtlData.d.nandCapSize                          , &smNandCapSize                            , (sizeof(uint64_t)));
    MEM_COPY(&SYSINFO->d.FtlData.d.uncWriteCnt                          , &gUncInfo                                 , (sizeof(UncInfo_t)));

    #if (SUPPORT_READ_ONLY_MODE)
    MEM_COPY(&SYSINFO->d.FtlData.d.readOnlyMode                         , &smReadOnly                               , (sizeof(uint32_t)));
    MEM_COPY(&SYSINFO->d.FtlData.d.initGoodRuCnt                        , &smNmInitGoodRuCnt                        , (sizeof(uint32_t)));
    MEM_COPY(&SYSINFO->d.FtlData.d.currOpGoodRuCnt                      , &smCurrOpGoodRuCnt                        , (sizeof(uint32_t)));
    SYSINFO->d.FtlData.d.ruFOB = TRUE;
    #endif

    #if (!(CHK_FW_TYPE(FW_AGING)))
    Lut_SendPlpMarker(PlpMrkSaveSysinfoRu1);
    #endif
    MEM_COPY(&SYSINFO->d.FtlData.d.currHeaderBmp[0]                     , (uint32_t*)smCurrHeaderBmp                , (sizeof(uint32_t)            * MAX_PU_GROUP * MAX_STREAM_NUM));
    MEM_COPY(&SYSINFO->d.FtlData.d.currEraseBmp[0]                      , (uint32_t*)smCurrEraseBmp                 , (sizeof(uint32_t)            * MAX_PU_GROUP * 4));
    MEM_COPY(&SYSINFO->d.FtlData.d.badDieInfo[0]                        , (uint32_t*)smBadDieInfo                   , (sizeof(BadDieInfo)          * MAX_STREAM_NUM));
    #if (VPINFO_ENABLE == TRUE)
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.VpInfoNM)                     , (uint32_t)(smVpInfoNMAddr)                , (sizeof(ValidPlaneInfo_t)    * FTL_DIE_NUM  * MAX_STREAM_NUM));
    MEM_COPY(&SYSINFO->d.FtlData.d.vpInfo[0]                            , (uint32_t*)smSRUFullPlaneCnt              , (sizeof(uint16_t)            * MAX_RU_CNT_PER_PU ));
    MEM_COPY(&SYSINFO->d.FtlData.d.eraseVpI[0]                          , (uint32_t*)smCurrEraseVpI                 , (sizeof(ValidPlaneInfo_t)    * FTL_DIE_NUM  * (MAX_ERASE_DONE_CNT + 1)));
    #endif
    SYSINFO->d.FtlData.d.errorSruThres = smErrorSruThres;
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.RuNodeList)                   , (uint32_t)(smRuNode)                      , (sizeof(ruMgrPuRuNode_t)     * MAX_DIE_NUM  * MAX_RU_CNT_PER_PU)); //4T:~1.65MB 8T:~3.27MB 16T : 7MB
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.RuNodeList.all[NODE_OFFSET])  , (uint32_t)gSRuNodeBuff                    , (sizeof(ruMgrSruNode_t)      * MAX_RU_CNT_PER_PU)); //~26KB
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.PuMgr)                        , (uint32_t)(gPuMgr)                        , (sizeof(parallelUintMgr_t)   * MAX_TOTAL_PU_NUM)); //4T:~22KB 8T:~43KB 16T : 87KB
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.RuMgrVac)                     , (uint32_t)(gFtlSRUVac)                    , (sizeof(uint32_t)            * MAX_RU_CNT_PER_PU));
    #if (!(CHK_FW_TYPE(FW_AGING)))
    Lut_SendPlpMarker(PlpMrkSaveSysinfoRu2);
    #endif
    //----------------------------- Ftl ---------------------------------------
    MEM_COPY(&SYSINFO->d.FtlData.d.Info[MINIRU_STATE_FREE]              , &gFtlCurHdr[MINIRU_STATE_FREE]            , (sizeof(FtlHeaderInfo_t)     * MINIRU_STATE_MAX));
    MEM_COPY(&SYSINFO->d.FtlData.d.FtlQueueInfo[0]                      , &gFtlQueueInfo[FTL_FREE_TABLE_POOL].head  , (sizeof(FtlQueueInfo_t)      * FTL_ROOT_TABLE_POOL));

    #if(MINISRU_ENABLE == TRUE)
    if(sizeof(miniSRUListInfo_t) * MINIRU_STATE_MAX > SI_MINI_POOL_CNT * sizeof(uint32_t)) ASSERT(0);
    if(sizeof(miniSRUNode_t)     * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT > SI_MINI_TOTAL_CNT * sizeof(uint32_t)) ASSERT(0);
    MEM_COPY(&SYSINFO->d.FtlData.d.Linfo[0]                             , &gMiniSruMgr->ruListInfo[0]               , sizeof(miniSRUListInfo_t)    * MINIRU_STATE_MAX);
    MEM_COPY(&SYSINFO->d.FtlData.d.MiniNode[0]                          , &gMiniSruMgr->pMiniSruNode[0]             , sizeof(miniSRUNode_t)        * SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT);
    MEM_COPY(&SYSINFO->d.FtlData.d.MiniEraseInfo                        , &gMiniSruMgr->eraseInfo                   , sizeof(uint32_t)             );
    #endif
    FTL_CopyBuffer((uint32_t)(&SYSINFO->d.TrimEsn)                      , (uint32_t)(gTrimESN)                      , (sizeof(uint32_t)            * FTL_HOST_FRAG_COUNT)); //512KB 16T : 2MB
    MEM_COPY((&SYSINFO->d.FtlData.d.Nuse[0])                            , (&gNuse[0])                               , (sizeof(uint32_t)            * FTL_NS_COUNT));
    // FTL_CopyBuffer((uint32_t)(&SYSINFO->d.FtlData.d.Nuse)               , (uint32_t)(&gNuse[0])                     , (sizeof(uint32_t)            * FTL_NS_COUNT)); //128B
    MEM_COPY(&SYSINFO->d.FtlData.d.SmMaxEsn                             , &smMaxEsn                                 , sizeof(uint32_t));
    MEM_COPY(&SYSINFO->d.FtlData.d.SlcBadBlk[0]                         , gSlcBadBlk                                , sizeof(SlcBadBlock_t)        * FTL_SLC_RU_CNT * SRU_PER_MINI_CNT);
	MEM_COPY(&SYSINFO->d.FtlData.d.ftlRootStartIdx[0]                   , &gNsidStartIdx[0]                         , sizeof(uint32_t)             * FTL_NS_COUNT);
	MEM_COPY(&SYSINFO->d.FtlData.d.ftlNsidNode[0]                       , &gFtlNsidNode[0]                          , sizeof(FtlNsidNode_t)        * FTL_NS_COUNT);
	MEM_COPY(&SYSINFO->d.FtlData.d.ftlNsidInfo[0]                       , &gFtlNsidInfo                             , sizeof(FtlQueueInfo_t));
    //----------------------------- GC ----------------------------------------

    //----------------------------- NPD ---------------------------------------
    #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_REFRESH_CRITERIA_ENABLE))
    MEM_COPY(&SYSINFO->d.LogInfo.d.LogSmartAdd.npd, &gLutNpdInfo.lutRfInfo.rfRecord, sizeof(LutNpdRfRecordInfo_t));
    #endif
    for(uint32_t nsId = 0 ; nsId < FTL_NS_COUNT ; nsId++)
    {
       SYSINFO->d.FtlData.d.nvmeNsidCreate[nsId] = SYSINFO->d.NVMeData.d.Namespace.ns[nsId].Create;
    }
}

uint8_t FTL_ProcDma(uint32_t opCode ,uint32_t fragId ,  uint32_t offset , uint32_t count , FtlDmaAlloc_t dmaAlloc, uint8_t nsId)
{
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);

    if (nsId >= FTL_NS_TOTAL_COUNT)
    {
        Debug_Log( cLogFtl, cLogInfo, ("[FTL][DMA] fradId:%d. entryS:%d. count:%d nsId:%d error\n", fragId, offset, count, nsId));
        ASSERT(0);
    }

    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {
        FtlFragPba4B_t pbaBuffer[FTL_DMA_PBA_BUFFER];
        FtlFragPba4B_t pba;

        uint64_t targetAddr     = FTL_PBA_ADDR(fragId , offset);
        uint64_t nextTargetAddr = targetAddr;
        uint64_t srcAddr;

        uint32_t idx , issueCnt;
        uint32_t value       = (dmaAlloc.unc)? FTL_UNC : FTL_UNMAP;
        uint32_t issuePbaCnt = MAX(count , FTL_MIN_DMA_COUNT); //more than 64 Bytes
        uint8_t  bmpIdx      = (offset & 31);
        uint8_t  bmpSetIdx   = 0;
        uint32_t logPageIdx  = 0, trimESN, msbPba = 0;//use for logPage to save buffer idx
        uint32_t wl;

        idx = 0;

        trimESN = gTrimESN[fragId];
        for(uint32_t i = 0 ; i < count ; i++)
        {
            if( (i & (FTL_DMA_PBA_BUFFER - 1)) == 0)
            {
                idx = 0;
                issueCnt = MAX(MIN(FTL_DMA_PBA_BUFFER , (count - i)) , FTL_MIN_DMA_COUNT);
                FTL_IssueHalXorJob(cXorCopyCmd, nextTargetAddr, HalCpu_GetAxiAddr((uint64_t)&pbaBuffer[0]), sizeof(FtlFragPba4B_t) * issueCnt, 1, 0, Lut_ProcXorCb);  //PBA_Low
                nextTargetAddr  += sizeof(FtlFragPba4B_t) * issueCnt;
                //D_PRINTF("[DMA] addr 0x%8X.%8X\n",FTL_DUMP64(nextTargetAddr));
            }
            pba = pbaBuffer[idx++];

            if(opCode == FTL_DMA_OP_PAGE_LOG)
            {
                if (pba.b.block < FTL_BLOCK_NUM)
                {
                    if(gDebug)
                    {
                        if(gFtlMsbEnable)
                        {
                            uint32_t wl;
                            msbPba = (gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, offset)] & BIT(bmpIdx))? 1 : 0;
                            wl     = (msbPba << FTL_FRAG_16T_WL_BITS) | pba.msb.wl;
                            Debug_Log( cLogFtl, cLogInfo, ("[FTL ] 16T Idx|%2d Pba|%8X PU|0x%3X.(CH.CE.LUN|%1X.%1X.%1X) PL|%1d SRU|0x%4X W|0x%3X.(M|%1d.%3d) PT|%1d F|%1d\n"
                                , i, pba.all32, LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch)
                                , pba.msb.ch, pba.msb.ce, pba.msb.lun, pba.msb.plane, pba.msb.block
                                , wl, msbPba, pba.msb.wl, pba.msb.pageType, pba.msb.clst));
                            offset++;
                        }
                        else
                        {
                            Debug_Log( cLogFtl, cLogInfo, ("[FTL ] Idx|%2d Pba|%8X PU|0x%3X.(CH.CE.LUN|%1X.%1X.%1X) PL|%1d SRU|0x%4X W|0x%3X PT|%1d F|%1d\n"
                                , i, pba.all32, LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch)
                                , pba.b.ch, pba.b.ce, pba.b.lun, pba.b.plane, pba.b.block
                                , pba.b.wl, pba.b.pageType, pba.b.clst));
                        }
                    }
                    else
                    {
                        logPageIdx = i + dmaAlloc.logPageIdx;
                        gAdminLogPageBuffer[logPageIdx].ru     = pba.b.block;
                        gAdminLogPageBuffer[logPageIdx].pu     = (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun,pba.msb.ce,pba.msb.ch) : LEH_TO_DIE(pba.b.lun,pba.b.ce,pba.b.ch);
                        gAdminLogPageBuffer[logPageIdx].status = FTL_PAGE_LOG_VALID;
                    }
                }
                else
                {
                    if(gDebug)
                    {
                        Debug_Log( cLogFtl, cLogInfo, ("[FTL ] Idx|%2d Pba|%8X UNMAP/UNC\n", i, pba.all32));
                    }
                    else
                    {
                        logPageIdx = i + dmaAlloc.logPageIdx;
                        gAdminLogPageBuffer[logPageIdx].ru     = gAdminLogPageBuffer[i].pu = 0;
                        gAdminLogPageBuffer[logPageIdx].status = (pba.all32 == FTL_UNMAP)? FTL_PAGE_LOG_UNMAP : FTL_PAGE_LOG_UNC;
                    }
                }
            }
            #if(SRS_NANDVUC_BLKMGRINFO == TRUE)
            else
            {
                if (pba.b.block < FTL_BLOCK_NUM)
                {
                    uint16_t desPu,pu, sRu, ru, ch, ce, lun, slot, defCnt;
                    desPu = LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                    gAdminNandBlockMgrBuffer-> dataStorageLoc    = STOREGE_IN_MEDIA;
                    gAdminNandBlockMgrBuffer-> PBA               = pba.all32;
                    gAdminNandBlockMgrBuffer-> fixedRandomizeKey = PBA_RANDOMIZE_KEY((pba.b.pageType + 1), pba.b.clst, SRU_NODE_EC(pba.b.block) & (FTL_SCRAMBLER_PE_TOTAL_COUNT - 1));
                    gAdminNandBlockMgrBuffer->capacityMode       = NAND_TLC_MODE;
                    gAdminNandBlockMgrBuffer-> chNumber          = pba.b.ch;
                    gAdminNandBlockMgrBuffer-> ceNumber          = pba.b.ce;
                    gAdminNandBlockMgrBuffer-> lunNumber         = pba.b.lun;
                    gAdminNandBlockMgrBuffer-> planeNumber       = pba.b.plane;
                    gAdminNandBlockMgrBuffer-> slotNumber        = SLOT_NUMBEER(pba.b.ce, pba.b.lun, pba.b.plane);
                    gAdminNandBlockMgrBuffer-> clusterNum        = pba.b.clst;

                    if(gFtlMsbEnable)
                    {
                        msbPba = (gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, offset)] & BIT(bmpIdx))? 1 : 0;
                        wl     = (msbPba << FTL_FRAG_16T_WL_BITS) | pba.msb.wl;
                        gAdminNandBlockMgrBuffer-> WlNumber.b.layer  = wl / gNfInfo.wlPerLayer;
                        gAdminNandBlockMgrBuffer-> WlNumber.b.string = wl % gNfInfo.wlPerLayer;
                        offset++;
                    }
                    else
                    {
                        gAdminNandBlockMgrBuffer-> WlNumber.b.layer  = pba.b.wl / gNfInfo.wlPerLayer;
                        gAdminNandBlockMgrBuffer-> WlNumber.b.string = pba.b.wl % gNfInfo.wlPerLayer;
                    }

                    gAdminNandBlockMgrBuffer-> pageType = pba.b.pageType + 1 ;
                    if(gNfInfo.numDie == 64) gAdminNandBlockMgrBuffer->slotsNum = MODLE_4TB;
                    else if(gNfInfo.numDie == 128) gAdminNandBlockMgrBuffer->slotsNum = MODLE_8TB;
                    else if(gNfInfo.numDie == 256) gAdminNandBlockMgrBuffer->slotsNum = MODLE_16TB;

                    desPu = LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                    ru    = pba.b.block;
                    sRu   = ru;
                    defCnt = 0;

                    ///< Fill slot value
                    for (ch = 0; ch < gNfInfo.numCh;ch++)
                    {
                        for (ce = 0; ce < gNfInfo.numCe; ce++)
                        {
                            for (lun = 0; lun < gNfInfo.numLun; lun++)
                            {
                                ru = sRu;

                                for (int pl = 0; pl < gNfInfo.numPlane; pl++)
                                {
                                    pu = LEH_TO_DIE(lun, ce, ch);
                                    if(PU_RU_NODE_ST(pu,ru) == RU_STATE_DEFECT)
                                    {
                                        gAdminNandBlockMgrBuffer->NBASlot[ch].ceSerialNum[ce].lunSerialNum[lun].planeSerialNum[pl].logicalBlk = 0xFFFF;
                                        defCnt++;
                                    }
                                    else
                                    {
                                        gAdminNandBlockMgrBuffer->NBASlot[ch].ceSerialNum[ce].lunSerialNum[lun].planeSerialNum[pl].logicalBlk = ru;
                                    }

                                    slot = SLOT_NUMBEER(ce, lun, pl);

                                    if (gDebug) Debug_Log(cLogFtl, cLogInfo, ("pu|%x ch|%x ce|%x lun|%x pl|%x slot|%x ru|%03x sRu|%03x\n", LEH_TO_DIE(lun, ce, ch), ch, ce, lun, pl, slot, gAdminNandBlockMgrBuffer->NBASlot[ch].ceSerialNum[ce].lunSerialNum[lun].planeSerialNum[pl].logicalBlk, sRu));
                                }
                            }
                        }
                    }
                    gAdminNandBlockMgrBuffer-> defectCnt = defCnt >> 1;

                    if (gDebug)
                    {
                        if (gFtlMsbEnable)
                        {
                            Debug_Log(cLogFtl, cLogInfo, ("[FTL%1d] DMA Pba.Ru.Pu.S|%8X.%4X.%3d.%d W|%3d dwWL|%d M|%1d.%3d PT|%1d PL|%1d F|%1d\n", gFtlMsbEnable, gAdminNandBlockMgrBuffer->PBA,
                            pba.b.block, desPu, FTL_PAGE_LOG_VALID, wl, gAdminNandBlockMgrBuffer->WlNumber.WL, msbPba,
                            pba.msb.wl, gAdminNandBlockMgrBuffer->pageType, gAdminNandBlockMgrBuffer->planeNumber, gAdminNandBlockMgrBuffer->clusterNum));
                        }
                        else
                        {
                            Debug_Log(cLogFtl, cLogInfo, ("[FTL%1d] DMA Pba.Ru.Pu.S|%8X.%4X.%3d.%d W|%3d dwWL|%d PT|%1d PL|%1d F|%1d\n", gFtlMsbEnable, gAdminNandBlockMgrBuffer->PBA, pba.b.block, desPu
                            , FTL_PAGE_LOG_VALID, pba.b.wl, gAdminNandBlockMgrBuffer->WlNumber.WL, gAdminNandBlockMgrBuffer->pageType, gAdminNandBlockMgrBuffer->planeNumber
                            , gAdminNandBlockMgrBuffer->clusterNum));
                        }
                    }
                }
                else
                {
                    uint32_t status = (pba.all32 == FTL_UNMAP) ? UNMAPPED : TRANSLATION_ERROR;

                    gAdminNandBlockMgrBuffer-> dataStorageLoc = status;
                    gAdminNandBlockMgrBuffer-> PBA = pba.all32;
                    Debug_Log( cLogFtl, cLogInfo, ("Blk out of NUM [DMA] pba.ru.pu.st|%2d.%8X.%3d.%3d.%d\n"
                    ,0,pba.all32,0,0,status));
                }
            }
            #endif

            if(count < FTL_MIN_DMA_COUNT) pbaBuffer[i].all32 = value;

            if((++bmpIdx & 31) == 0)
            {
                bmpIdx = 0;
                bmpSetIdx++;
            }
        }
        return FMSG_CMD_COMPLETE;
    }
    else
    {
        return FMSG_CMD_POSTPONE;
    }
}

//--------------------

uint8_t FTL_UpdateAdminLogPageEntry(uint32_t nsid , uint32_t startLba , uint32_t cnt)
{
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);

    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {

        FTLLbaInfo_t lbaInfo;
        FtlRootInfo_t info;
        uint32_t offset = 0 ,readCnt = 0 ,idx = 0;

        lbaInfo.lba   = startLba;
        lbaInfo.nsId  = nsid;
        lbaInfo.rid   = 0;
        while(cnt)
        {
            offset        = FTL_GET_2N_MOD(lbaInfo.lba , FTL_ENTRY_COUNT);
            info          = FTL_LookUpRootTable(lbaInfo);
            readCnt       = MIN((FTL_ENTRY_COUNT - offset) , cnt);

            if(gDebug) Debug_Log( cLogFtl, cLogInfo, ("[FTL ] DMA N|%2d LBA|%8X Cnt|%2d Entry|0x%X FragId|0x%4X\n", nsid ,lbaInfo.lba, readCnt, offset, info.fragId));
            if((info.fragId != FTL_UNMAP) && (info.fragId != FTL_UNC))
            {
                FTL_ProcDma(FTL_DMA_OP_PAGE_LOG , info.fragId , offset , readCnt , (FtlDmaAlloc_t)idx, nsid);
            }
            else
            {
                uint32_t status = (info.fragId == FTL_UNMAP) ? FTL_PAGE_LOG_UNMAP : FTL_PAGE_LOG_UNC;
                for(uint32_t i = idx ; i < idx + readCnt ; i++)
                {
                    if(gDebug)
                    {
                        Debug_Log( cLogFtl, cLogInfo, ("[FTL ] Idx|%2d FRAG|%8X UNMAP/UNC\n", i, info.fragId));
                    }
                    else
                    {
                        gAdminLogPageBuffer[i].ru     = gAdminLogPageBuffer[i].pu = 0;
                        gAdminLogPageBuffer[i].status = status;
                    }

                }
            }
            cnt         -= readCnt;
            lbaInfo.lba += readCnt;
            idx         += readCnt;
        }
        return FMSG_CMD_COMPLETE;
    }
    else
    {
        return FMSG_CMD_POSTPONE;
    }
}

//----------------------------------------
#if(SRS_NANDVUC_BLKMGRINFO == TRUE)
DRAM_CODE uint8_t FTL_UpdateNandBlockMgrEntry(uint32_t nsid , uint32_t startLba , uint32_t cnt)
{
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);

    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {

        FTLLbaInfo_t lbaInfo;
        FtlRootInfo_t info;
        uint32_t offset = 0 ,readCnt = 0 ,idx = 0;

        lbaInfo.lba   = startLba;
        lbaInfo.nsId  = nsid;
        lbaInfo.rid   = 0;

        offset        = FTL_GET_2N_MOD(lbaInfo.lba , FTL_ENTRY_COUNT);
        info          = FTL_LookUpRootTable(lbaInfo);
        readCnt       = MIN((FTL_ENTRY_COUNT - offset) , cnt);

        Debug_Log( cLogFtl, cLogInfo, ("[FTL][DMA]ns|%2d,lba|%8X cnt.rCnt |%4d.%4d ofst|0x%4X,fragId |0x%8X\n",nsid ,lbaInfo.lba,cnt,readCnt , offset , info.fragId));
        if((info.fragId != FTL_UNMAP) && (info.fragId != FTL_UNC))
        {
            FTL_ProcDma(FTL_DMA_OP_NANDBLK_INFO , info.fragId , offset , readCnt , (FtlDmaAlloc_t)idx, nsid);
        }
        else
        {
            uint32_t status = (info.fragId == FTL_UNMAP) ? UNMAPPED : TRANSLATION_ERROR;
            gAdminNandBlockMgrBuffer-> dataStorageLoc = status;

            if(gDebug)
            {
                Debug_Log( cLogFtl, cLogInfo, ("[FTL][DMA] pba.ru.pu.st|%2d.%8X.%3d.%3d.%d\n"
                ,0,info.fragId,0,0,status));
            }
        }

        return FMSG_CMD_COMPLETE;
    }
    else
    {
        return FMSG_CMD_POSTPONE;
    }
}
#endif

void FTL_PushBlockToFree(void)
{
    uint32_t* pEntry = NULL;
    uint32_t  closeCount = 0;
    bool      sendIpcc;

    for (uint32_t pool = RU_STATE_OPEN; pool <= RU_STATE_GC; pool++)
    {
        if (PU_POOL_CNT(SRU_PU_ID, pool))
        {
            closeCount++;
            break;
        }
    }

    sendIpcc = closeCount? TRUE: FALSE;

    while (sendIpcc)
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            Debug_Log( cLogFtl, cLogInfo, ("[FTL ] push block to Free\n"));
            *pEntry     = cBufferOpBlkToFree;
            sendIpcc    = FALSE;
            smNvmeCreateCPU[cCoreBuffer] = cCoreStop;

            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
        }
    }
}

void FTL_PushBlockToCandidateAfterRootClear(void)
{
    uint32_t* pEntry = NULL;
    uint32_t  closeCount = 0;
    bool      sendIpcc;

    if (gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt >= (FTL_HOST_FRAG_COUNT >> 1))
    {
        for (uint32_t pool = RU_STATE_OPEN; pool <= RU_STATE_GC; pool++)
        {
            if (PU_POOL_CNT(SRU_PU_ID, pool))
            {
                closeCount++;
                break;
            }
        }
    }

    sendIpcc = closeCount? TRUE: FALSE;

    while (sendIpcc)
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            Debug_Log( cLogFtl, cLogInfo, ("[FTL ] Start send IPC to push block to candidate\n"));
            *pEntry     = cBufferOpBlkDirectPush;
            sendIpcc    = FALSE;
            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
        }
    }
}

#if (TCG_ENABLE)
void FTL_SanitizePushBlockToFree(void)
{
    uint32_t* pEntry = NULL;
    uint32_t  closeCount = 0;
    bool      sendIpcc;

    for (uint32_t pool = RU_STATE_OPEN; pool <= RU_STATE_GC; pool++)
    {
        if (PU_POOL_CNT(SRU_PU_ID, pool))
        {
            closeCount++;
            break;
        }
    }

    sendIpcc = closeCount? TRUE: FALSE;

    while (sendIpcc)
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            Debug_Log( cLogFtl, cLogInfo, ("[SANITIZE] push block to Free\n"));
            *pEntry     = cBufferOpSanitizeToFree;
            sendIpcc    = FALSE;
            smNvmeCreateCPU[cCoreBuffer] = cCoreStop;

            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
        }
    }
}
#endif

void FTL_FindUncLaa(uint32_t nsId , uint32_t laa , uint32_t cnt)
{
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);

    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {
        FtlFragPba4B_t pbaBuffer[FTL_DMA_PBA_BUFFER];
        FtlFragPba4B_t pba;

        uint64_t targetAddr;
        uint64_t nextTargetAddr;

        uint32_t rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
        uint32_t fragId = gFtlTable[rootEntry];
        uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
        uint32_t idx , issueCnt, count;
        uint32_t issuePbaCnt = MAX(count , FTL_MIN_DMA_COUNT); //more than 64 Bytes

        idx = 0;

        if(gDebug) Debug_Log( cLogFtl, cLogInfo, ("[FTL][DMA] fradId:%d. entryS:%d. count:%d nsId:%d\n", fragId, fragEntry, count, nsId));


        targetAddr = FTL_PBA_ADDR(fragId , fragEntry);
        nextTargetAddr = targetAddr;

        for(uint32_t i = 0 ; i < count ; i++)
        {
            if( (i & (FTL_DMA_PBA_BUFFER - 1)) == 0)
            {
                idx = 0;
                issueCnt = MAX(MIN(FTL_DMA_PBA_BUFFER , (count - i)) , FTL_MIN_DMA_COUNT);
                FTL_IssueHalXorJob(cXorCopyCmd, nextTargetAddr, HalCpu_GetAxiAddr((uint64_t)&pbaBuffer[0]), sizeof(FtlFragPba4B_t) * issueCnt, 1, 0, Lut_ProcXorCb);  //PBA_Low
                nextTargetAddr  += sizeof(FtlFragPba4B_t) * issueCnt;
                //D_PRINTF("[DMA] addr 0x%8X.%8X\n",FTL_DUMP64(nextTargetAddr));
            }
            pba = pbaBuffer[idx++];

            if ((pba.all32 >= FTL_UNC_PLP) && (pba.all32 <= FTL_UNC))
            {
                // unc laa update to LBA list.
            }

            //if(count < FTL_MIN_DMA_COUNT) pbaBuffer[i].all32 = value;
        }
    }
}
//----------------------------------------
DRAM_CODE MsgL2P_t FTL_InsertMsgPBATest(uint32_t laa, uint32_t nsId,uint32_t blk,uint32_t die ,uint32_t page ,uint32_t ofst , uint32_t cnt ,uint32_t rid)
{
    MsgL2P_t msgL2P={};
    msgL2P.pba.nsId   = nsId;
    msgL2P.laa        = laa;

    msgL2P.pba.block  = blk;
    msgL2P.pba.die    = die;
    msgL2P.pba.page   = page;

    msgL2P.pba.ofst   = ofst;
    msgL2P.pba.cnt    = cnt;
    msgL2P.pba.rid    = rid;

    return msgL2P;
}
DRAM_CODE void FTL_LookUpFragmentByFragId(uint32_t *param)//FINFO B {fragId} {offset} {cnt}
{
/*
    TaaLutAlloc_t taaAlloc={};
    taaAlloc.laa       = param[3];
    taaAlloc.fragId    = param[2];
    taaAlloc.cnt       = param[4];
    // taaAlloc.rid       = 0;
    // taaAlloc.size      = param[4];
    taaAlloc.taaAddr   = FTL_PBA_ADDR(taaAlloc.fragId , FTL_GET_2N_MOD(taaAlloc.laa, FTL_ENTRY_COUNT));//(gFtlFragStartAddr + (taaAlloc.fragId * sizeof(FtlFrag_t)) + sizeof(uint32_t) + ((FTL_GET_2N_MOD(taaAlloc.laa, FTL_ENTRY_COUNT)) * sizeof(FtlFragPba4B_t)));
    // taaAlloc.idx       = (TAA_CMDID_LUT_FRAG_START);
    taaAlloc.readAddr  = (uint64_t)&gFtlReadPba[0];

    taaAlloc.opCode    = cTaaOp_LutListRead;
    // taaAlloc.subOpCode = FTL_TAA_READ_TO_EXCHANGE;
    // taaAlloc.subOpCode = FTL_TAA_READ_TO_HOST;
    if(taaAlloc.cnt > 32)      ASSERT(0);
    // FTL_AllocateTaaJob(taaAlloc);
    */
}
/*
void FTL_DumpFragmentPba(FtlFragPba_t* pFragPba)
{
    Debug_Log( cLogFtl,cLogInfo, ("[FTL ] FragPbaAddr 0x%X\n ",pFragPba));
    for(uint8_t i = 0 ; i< 4 ;i++)
    {
        Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Pba[%1d]|%2X.%8X\n", i, pFragPba->msbPba[i], pFragPba->lsbPba[i]));
    }
    Debug_Log( cLogFtl,cLogInfo, ("---------------------------------------------\n"));
}*/
// void FTL_DumpFragmentPbaDetail(FtlLsbPba_t lsbPba , FtlMsbPba_t msbPba)
// {
//     Debug_Log( cLogFtl,cLogInfo, ("[FTL] Pba|%2X.%8x ", msbPba.all, lsbPba.all));
//     Debug_Log( cLogFtl,cLogInfo, ("B|%3X P|%3d ", lsbPba.b.block, lsbPba.b.page));
//     Debug_Log( cLogFtl,cLogInfo, ("CH.CE.LUN|%2d.%1d.%1d ", lsbPba.b.ch, lsbPba.b.ce,0));
//     Debug_Log( cLogFtl,cLogInfo, ("PT|%1d PL|%1d F|%1d Unc|%1d\n",msbPba.b.pageType, lsbPba.b.plane, msbPba.b.frag, lsbPba.b.uncRead));
// }


void FTL_ProcPorRaidCloseWl(Paa_t miniPaa, uint8_t flushType)
{
    uint16_t     waitPool;
    FioReq_t*    pReq;

    if (gFtlCurHdr[flushType].die == (gSlcBadBlk[gFtlCurHdr[flushType].blk].raidPu))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[DUMY] D == RD\n"));
        ASSERT(0);
    }


    // while (gFtlCurHdr[flushType].die != 0)
    while (LEH_TO_DIE(miniPaa.b.lun, miniPaa.b.ce, miniPaa.b.ch) != 0)
    {

        if (!FTL_ChkBadBlock(miniPaa))
        {
            pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            SsLog_FioJobFill(pReq, miniPaa, (uint64_t)smWBufferStartAddr, TRUE, ((uint32_t)gFtlAuxBufAddr), BE_REQ_POR_RAID, MINIRU_STATE_POR_RAID);
            pReq->pMsgHost        = NULL;
            pReq->sq.flag         = FIO_F_NO_MKERR;

            waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
            miniPaa  = FTL_GetFreePage(flushType);
            FIO_PushReq(waitPool, pReq);
            Debug_Log(cLogSpor, cLogDebug, ("Send Dummy Flush Request, PaaCnt|%x bufAddr|%x ID|%x\n", pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid));
        }
        else
        {
            miniPaa = FTL_GetFreePage(flushType);
        }
    }
    if (LEH_TO_DIE(miniPaa.b.lun, miniPaa.b.ce, miniPaa.b.ch) != 0)
    {
        ASSERT(0);
    }
}

void FTL_PorRaidRecovery(uint8_t raidGroup, uint8_t flushType)
{
    uint64_t     bufferAddress;
    uint16_t     waitPool, auCnt;
    FioReq_t*    pReq;
    Paa_t        paa;

    bufferAddress = (uint64_t)((uint32_t)smRaidSlcBuff + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
    auCnt         = NAND_AUS_PER_PAGE * NAND_PLANES;
    // FTL_PorRaidSetLinkList((uint32_t)bufferAddress, (uint32_t)gFtlAuxBufAddr, auCnt, raidGroup);

    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->pMsgHost        = NULL;
    pReq->reqHdr.op       = cReqMediaWriteSlc;
    pReq->reqHdr.cpuId    = (_CLUSTER_ * 4 + _CORE_);
    // pReq->sq.ssdList      = NULL;
    pReq->sq.css          = BE_REQ_POR_RAID;
    pReq->miniState       = flushType;
    pReq->sq.flag         = FIO_F_NO_MKERR;
    pReq->reqHdr.auFmt    = cMediaAuFmtE2e4KBAux;
    pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    pReq->sq.paaCnt       = auCnt;
    // recover data raid parity
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd      = RAID_CMD_XORONLY; // XorXfer
    pReq->sq.raidGroup    = raidGroup;
    #endif
    MEM_CLR(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], (sizeof(Paa_t) * NAND_PLANES));

    pReq->sq.bufAddr      = (bufferAddress) >> SSD_ADDR_SHIFT;
    Debug_Log(cLogFtl, cLogDebug, ("[LUT ] RAID Group|%x Adr|%x.%x\n", raidGroup, U64_TO_U32_H(bufferAddress), U64_TO_U32_L(bufferAddress)));
    // Fill Dummy Aux
    pReq->sq.auxAddr      = (uint32_t)gFtlAuxBufAddr;
    pReq->reqHdr.die      = 0;
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);
}

void FTL_ReplaceRaidGroupData(uint32_t oldRG, uint32_t newRG)
{
    uint32_t     buffAddrOld = ((uint32_t)smRaidSlcBuff + ((oldRG - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
    uint32_t     buffAddrNew = ((uint32_t)smRaidSlcBuff + ((newRG - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
    FTL_CopyBuffer(buffAddrNew, buffAddrOld, (NAND_PLANES * gNfInfo.sizeFullPage));
}

void FTL_ChangePorRaidGroup(void)
{
    for (uint8_t state = MINIRU_STATE_POR; state < MINIRU_STATE_MAX; state++)
    {
        RaidReq_t* pRaidReq;

        if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]==0) break;
        ASSERT(gRaidReqInfo->reqCnt[state] <= 1);

        pRaidReq = gRaidReqInfo->head[state];
        if (pRaidReq)
        {
            if (pRaidReq->reqDoneCnt != 0)
            {
                RaidReq_t* pRaidReqNew;
                Raid_GetRaidGroup(state, pRaidReq->sRuIdx, pRaidReq->wlIdx, pRaidReq->reqDoneCnt);
                Raid_PushReq(RAID_REQ_POOL_SLC_FREE, Raid_PopReqHead(state));
                pRaidReqNew = gRaidReqInfo->head[state];
                ASSERT(pRaidReqNew!=NULL);
                FTL_ReplaceRaidGroupData(pRaidReq->raidGroup, pRaidReqNew->raidGroup);
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] T|%02x G|%02X.%02X Ru|%03x.%03x Wl|%d.%d Dn|%d.%d\n",
                    state, pRaidReq->raidGroup, pRaidReqNew->raidGroup, pRaidReq->sRuIdx, pRaidReqNew->sRuIdx,
                    pRaidReq->wlIdx, pRaidReqNew->wlIdx, pRaidReq->reqDoneCnt, pRaidReqNew->reqDoneCnt));
            }
        }
    }
}

void FTL_ProcPorRaidRecover(void)
{
    for (uint8_t state = MINIRU_STATE_POR; state < MINIRU_STATE_MAX; state++)
    {
        RaidReq_t* pRaidReq;
        uint8_t    reqCnt;
        ASSERT(gRaidReqInfo->reqCnt[state] <= 1);

        reqCnt = 0;
        pRaidReq = gRaidReqInfo->head[state];
        while (pRaidReq)
        {
            if (pRaidReq->reqDoneCnt != 0)
            {
                ASSERT(pRaidReq != NULL);
                ASSERT(reqCnt < 1);
                FTL_PorRaidRecovery(pRaidReq->raidGroup, state);
                Debug_Log(cLogFtl, cLogDebug, ("[LUT ] Recover Type|%02x RAID Group|%x\n", state, pRaidReq->raidGroup));
            }
            reqCnt++;
            pRaidReq = pRaidReq->next;
        }
    }
}

Paa_t FTL_PorRaidFlush(Paa_t miniPaa, uint8_t raidGroup, uint8_t flushType)
{
    uint64_t     bufferAddress;
    uint32_t     crc32;
    uint16_t     waitPool, invalidPuCnt = 0;
    uint8_t      pageIdx = 0, pageCnt = 1; // SLC
    FioReq_t*    pReq;
    Paa_t        paa;

    while (pageIdx < pageCnt)
    {
        if (!FTL_ChkBadBlock(miniPaa))
        {
            bufferAddress = (uint64_t)((uint32_t)smRaidSlcBuff + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage) + \
            (pageIdx * gNfInfo.sizeFrag * NAND_PLANES * NAND_AUS_PER_PAGE));

            pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            SsLog_FioJobFill(pReq, miniPaa, bufferAddress, TRUE, ((uint32_t)gFtlAuxBufAddr), BE_REQ_POR_RAID, MINIRU_STATE_POR_RAID);
            pReq->pMsgHost        = NULL;
            pReq->sq.flag         = FIO_F_NO_MKERR;

            if(SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[flushType - MINIRU_STATE_POR].startPaa.all == DWORD_MASK)
            {
                SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[flushType - MINIRU_STATE_POR].startPaa = miniPaa;
                Debug_Log(cLogSpor, cLogDebug, ("[RAID] Type|%02x PAA|%X\n", flushType, SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[flushType - MINIRU_STATE_POR].startPaa.all));
            }
            SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[flushType - MINIRU_STATE_POR].auCnt += pReq->sq.paaCnt;

            waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
            miniPaa  = FTL_GetFreePage(MINIRU_STATE_POR_RAID);
            FIO_PushReq(waitPool, pReq);
            Debug_Log(cLogSpor, cLogDebug, ("Send Raid Flush Request, PaaCnt|%x bufAddr|%x ID|%x flushType|%d sysAuCnt|%d\n",
                pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid, flushType,
                SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[flushType - MINIRU_STATE_POR].auCnt));
            pageIdx++;
        }
        else
        {
            miniPaa = FTL_GetFreePage(MINIRU_STATE_POR_RAID);
            // pageIdx--;
        }
    }
    return miniPaa;
}
void FTL_PorRaidRead(uint8_t raidGroup, uint8_t flushType)
{
    uint64_t     bufferAddress;
    uint32_t     waitPool, auSize, metaSize;
    Paa_t        paa = {0};
    RaidReq_t*   pHeadReq = NULL;
    FioReq_t*    pReq;

    auSize   = gNfInfo.sizeFrag;
    metaSize = sizeof(Aux_t);
    for (uint32_t plane = 0; plane < gNfInfo.numPlane; plane++)
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        bufferAddress = (uint64_t)((uint32_t)smRaidSlcBuff + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage)\
        + (plane * (auSize + metaSize) * NAND_AUS_PER_PAGE));

        MEM_CLR((void*)bufferAddress, (auSize + metaSize) * NAND_AUS_PER_PAGE);

        pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        paa.b.plane = plane;
        SsLog_FioJobFill(pReq, paa, bufferAddress, FALSE, ((uint32_t)gFtlAuxBufAddr), BE_REQ_POR_RAID, flushType);
        pReq->reqHdr.op           = cReqMediaRaidDataOut;
        pReq->pMsgHost            = NULL;
        pReq->sq.cmdIdx           = BE_REQ_POR_RAID;
        pReq->sq.flag             = FIO_F_NO_MKERR | FIO_F_SLC;
        pReq->sq.raidGroup        = raidGroup;
        pReq->sq.paaCnt           = NAND_AUS_PER_PAGE;
        // waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        waitPool = FIO_REQ_POOL_POR_RAID_HALT;
        FIO_PushReq(waitPool, pReq);
        Debug_Log(cLogSpor, cLogDebug, ("Send Raid Read Request, PaaCnt|%x bufAddr|%x ID|%x\n", pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid));
        #endif
    }
}

DRAM_CODE Paa_t FTL_ProcPorRaid(Paa_t paa, bool read)
{
    Paa_t miniPaa = paa;
    if (read)
    {
        ASSERT(MINI_SRU_POOL_CNT(MINIRU_STATE_POR_RAID) == 0);
        gFtlCurHdr[MINIRU_STATE_POR_RAID].blk = MINI_MASK;
        miniPaa = FTL_GetFreePage(MINIRU_STATE_POR_RAID);
        MiniRU_PushTail(MINIRU_STATE_POR_RAID, gFtlCurHdr[MINIRU_STATE_POR_RAID].blk);
        MEM_SET((void*)&SYSINFO->d.FtlData.d.porRaidInfo, 0xFF, sizeof(FtlPorRaid_t));

        for (uint8_t pool = MINIRU_STATE_POR; pool < MINIRU_STATE_MAX; pool++)
        {
            SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt = 0;
        }
        SYSINFO->d.FtlData.d.porRaidInfo.miniSru = gFtlCurHdr[MINIRU_STATE_POR_RAID].blk;
        Debug_Log(cLogFtl, cLogInfo, ("[LUT ] MiniSru|%d\n", gFtlCurHdr[MINIRU_STATE_POR_RAID].blk));
    }

    for (uint8_t state = MINIRU_STATE_POR; state < MINIRU_STATE_MAX; state++)
    {
        RaidReq_t* pRaidReq;
        uint8_t    reqCnt;
        ASSERT(gRaidReqInfo->reqCnt[state] <= 1);
        reqCnt = 0;
        pRaidReq = gRaidReqInfo->head[state];
        while (pRaidReq)
        {
            if (pRaidReq->reqDoneCnt != 0)
            {
                ASSERT(pRaidReq != NULL);
                ASSERT(reqCnt < 1);
                if (SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[state - MINIRU_STATE_POR].tag != PLP_TAG_FTLRAID)
                {
                    SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[state - MINIRU_STATE_POR].tag = PLP_TAG_FTLRAID;
                }

                if (read)
                {
                    FTL_PorRaidRead(pRaidReq->raidGroup, state);
                    Debug_Log(cLogFtl, cLogDebug, ("[LUT ] Read  Type|%02x RAID Group|%x\n", state, pRaidReq->raidGroup));
                }
                else
                {
                    miniPaa = FTL_PorRaidFlush(miniPaa, pRaidReq->raidGroup, state);
                    Debug_Log(cLogFtl, cLogDebug, ("[LUT ] Flush Type|%02x RAID Group|%x\n", state, pRaidReq->raidGroup));
                }
            }
            reqCnt++;
            pRaidReq = pRaidReq->next;
        }
    }

    return miniPaa;
}

DRAM_CODE uint32_t FTL_DbgProcDmaVac(uint32_t nsId , uint32_t checkMsb)
{
    FtlFragPba4B_t pba;
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);
    uint32_t passCnt = 0 ,failCnt = 0, rootCnt = 0;
    uint32_t msb0 = 0 ,msb1 = 0, cnt = 0;
    uint32_t* vac = &gDbgVac[0];//[FTL_BLOCK_NUM];    //DTCM overlimit.
    //Debug_Log(cLogFtl ,cLogError,("[FTL ] FTL_DbgProcDmaVac\n"));

    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {
        MEM_CLR(vac, ALIGN_CEIL(sizeof(uint32_t) * FTL_BLOCK_NUM , 8));

        for(uint32_t laaEntry = 0; laaEntry < FTL_HOST_FRAG_COUNT; laaEntry++) // Fragment = 4096; FTL_FRAG_COUNT
        {
            uint32_t entry  = FTL_ROOT_START_ENTRY(nsId) + laaEntry;
            uint32_t fragId = gFtlTable[entry];

            if(laaEntry % 200 == 0)
            {
                //D_PRINTF("LAA|%8X FRAG|%d\n", laaEntry , FTL_HOST_FRAG_COUNT - laaEntry);
            }
            if ((fragId == FTL_UNMAP) || (fragId == FTL_UNC))
            {
                continue;
            }

            if (rootCnt < 10)
            {
                D_PRINTF("fragId:%x, laaEntry:%x\n", fragId, laaEntry);
                rootCnt++;
            }

            uint64_t targetAddr     = FTL_FRAG_ADDR(fragId);

            FTL_IssueHalXorJob(cXorCopyCmd, targetAddr, (uint64_t)gFragBuffer, sizeof(FtlFrag_t), 1, 0, Lut_ProcXorCb);  //PBA_Low

            for(int i = 0 ; i < FTL_ENTRY_COUNT ;i++)
            {
                pba = gFragBuffer->pba[i];
                if(pba.all32 != FTL_UNMAP && pba.all32 != FTL_UNC)
                {
                    uint16_t pu  = (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                    uint16_t sru = pba.b.block;


                    if ((sru >= FTL_BLOCK_NUM) || (sru < SI_SLC_RU_PER_PU))
                    {
                        D_PRINTF("[VAC]SRU error fragId %4X offset %4x sru | 0x%4X pu | 0x%4X paa|%8X cnt|%d\n" , fragId , i , sru , pu , pba.all32);
                    }

                    vac[sru]++;
                    if(checkMsb)
                    {
                        uint8_t msbPba = (FTL_MSB_CHK_BMP(fragId, i))? 1 : 0;
                        if(msbPba == 0) msb0++;
                        else            msb1++;
                        if(sru == 0)
                        {
                            uint8_t msbPba = (FTL_MSB_CHK_BMP(fragId, i))? 1 : 0;
                            FTL_DumpFragmentPba4BDetail(pba , msbPba , 0);
                        }
                    }
                    if(gFtlSRUVac[sru] < 50)
                    {
                         D_PRINTF("[VAC]vac  fragId %4X offset %4x  sru | 0x%4X pu | 0x%4X paa|%8X cnt|%d\n" , fragId , i , sru , pu , pba.all32 , gFtlSRUVac[sru]);
                    }
                }
            }
        }

    }

    for(int i = 0 ; i < FTL_BLOCK_NUM ; i++)
    {
        if (vac[i] != gFtlSRUVac[i])
        {
            D_PRINTF("[FTL] SRU|0x%4X L2P validCnt|%8X  vac|%8X Error!\n", i, vac[i], gFtlSRUVac[i] );
            cnt++;

            FTL_TRACELOG4(FTL_VAC_ERROR_ID(1) ,i, vac[i], gFtlSRUVac[i] );
        }
        else
        {
            if (vac[i])
            {
                D_PRINTF("[FTL] SRU|0x%4X L2P validCnt|%8X  vac|%8X M!\n", i, vac[i], gFtlSRUVac[i] );
                FTL_TRACELOG4(FTL_VAC_ERROR_ID(2), i, vac[i], gFtlSRUVac[i] );
            }
        }
    }
    if (cnt > 2)
    {
        D_PRINTF("!!!!!!!!!!!!!!!!!!!VAC ERROR!!!!!!!!!!!!!!!!!!!!\n");
        // ASSERT(0);
    }
    Debug_Log( cLogFtl,cLogInfo, ("Check Done msbPbaCnt low | %4d  high | %4d\n" , msb0 ,msb1));
    return failCnt;
}


DRAM_CODE void FTL_DumpFragmentPba4BDetail(FtlFragPba4B_t fragPba4B , uint8_t msbCe , uint8_t uncRead)
{
    uint16_t pu  = (gFtlMsbEnable)? LEH_TO_DIE(fragPba4B.msb.lun, fragPba4B.msb.ce, fragPba4B.msb.ch) : LEH_TO_DIE(fragPba4B.b.lun, fragPba4B.b.ce, fragPba4B.b.ch);
    uint16_t sru = fragPba4B.b.block;

    if(gFtlMsbEnable)
    {
        Debug_Log( cLogFtl,cLogInfo, ("[FTL ][PBA]16T Pba|%8x Hsb|%d B|%3X W|%3d PU|%3d SRU|%3d CH.LCE.LUN|%2d.%2d.%2d PT|%1d PL|%1d F|%1d Unc|%1d\n",
        fragPba4B.all32, msbCe, fragPba4B.msb.block, fragPba4B.msb.wl,pu,sru, fragPba4B.msb.ch, fragPba4B.msb.ce, fragPba4B.msb.lun,
        fragPba4B.msb.pageType, fragPba4B.msb.plane, fragPba4B.msb.clst, uncRead));
    }
    else
    {
        Debug_Log( cLogFtl,cLogDebug, ("[FTL ][PBA]4/8T Pba|%8x Hsb|%d B|%3X W|%3d PU|%3d SRU|%3d CH.LCE.LUN|%2d.%2d.%2d PT|%1d PL|%1d F|%1d Unc|%1d\n",
        fragPba4B.all32, msbCe, fragPba4B.b.block, fragPba4B.b.wl,pu,sru, fragPba4B.b.ch, fragPba4B.b.ce, fragPba4B.b.lun,
        fragPba4B.b.pageType, fragPba4B.b.plane, fragPba4B.b.clst, uncRead));
    }
}


DRAM_CODE void FTL_DumpLink( FtlFragLink_t* link , int index)
{
    D_PRINTF("[FTL ][LINK][%d] all32 = %u ", index, link->all32);
    D_PRINTF("tableid|%d, tableEntry = %u, unc = %u, trimPool = %u\n",link->tableId, link->tableEntry, link->unc, link->trimPool);
}

// DRAM_CODE void FTL_DumpLink(FtlFragLink_t* link , int fragId)
// {
//     Debug_Log( cLogFtl,cLogInfo, ("[FTL][LINK] FragId|%4d ,table Entry.Id| %3d.%2d\n",fragId ,link->tableEntry ,link->tableId));
// }
//}

DRAM_CODE void FTL_DumpFtlTable(uint16_t pool, uint32_t cnt, uint32_t nsId)
{
    uint32_t offset;
    cnt = (cnt == 0) ? 16 : cnt; //just set for debug to show 16 entry in default
    switch (pool)
    {
        case FTL_ROOT_TABLE_POOL:

            Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Root nsId: %d cnt|%x\n", nsId, cnt));
            offset = FTL_ROOT_START_ENTRY(nsId);

            for (uint32_t i = 0; i < cnt; i++)
            {
                Debug_Log( cLogFtl,cLogInfo, ("[FTL ]   idx|%3d ,lbaRange|%x~%x , fragId|%x \n", i, i * FTL_ENTRY_COUNT, ((i + 1) << FTL_ENTRY_COUNT_BIT) - 1, gFtlTable[(offset + i)]));
            }
            break;
        default:
            Debug_Log( cLogFtl,cLogInfo, ("[FTL ] pool|%d , cnt |%d head |%d tail |%d\n", pool, gFtlQueueInfo[pool].cnt, gFtlQueueInfo[pool].head, gFtlQueueInfo[pool].tail));

            offset = pool * FTL_HOST_FRAG_COUNT;

            for (uint32_t i = 0; i < cnt; i++)
            {
                Debug_Log( cLogFtl,cLogInfo, ("[FTL ]   idx|%3d fragId|%x\n", i, gFtlTable[(offset + i)]));
            }
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    Dump FTL Lut Info

    @param[in]  param case
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FTL_DumpFuncInfo(uint32_t *param)
{
    // ----- FTL Dump Info "FINFO 0 param[1] "
    // ----- 0 : QUEUE          // FINFO 0 0 {pool} {cnt} {nsId}
    // ----- 1 : DEBUG_MODE     // FINFO 0 1 {Open}
    // ----- 2 : JOB INFO       // FINFO 0 2
    // ----- 3 : LOG INFO       // FINFO 0 3 {pp} {groupIdx}

    switch (param[1])
    {
        case FTL_DUMP_INFO_QUEUE:       // FINFO 0 0 {pool} {cnt} {nsId}
        {
            FTL_DumpFtlTable(param[2], param[3], param[4]);
            break;
        }
        case FTL_DUMP_INFO_DEBUG_MODE:  // FINFO 0 1 {Open}
        {
            {
                gDebug = param[2];
                Debug_Log( cLogFtl,cLogDebug, ("Debug Mode: %d\n",gDebug));
            }
            break;
        }
        case FTL_DUMP_INFO_JOB:         // FINFO 0 2 {level}
        {
            if(param[2] == 1)
            {
                Debug_Log( cLogFtl,cLogDebug, ("----------------------  FIO INFO.  ----------------------\n"));
                Debug_Log( cLogFtl,cLogInfo, ("[FIO] Free H.T.C|%8X.%8X.%3d\n", gFioReqInfo->head[FIO_REQ_POOL_FREE],
                    gFioReqInfo->tail[FIO_REQ_POOL_FREE], gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]));

                Debug_Log( cLogFtl,cLogInfo, ("[FIO] Bmp|%8X Cnt|%1d.%1d.%1d D|%3d\n", gFioReqInfo->reqWaitBmap, gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE0_IPC],
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE1_IPC], gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE2_IPC],
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_DONE]));


                Debug_Log( cLogFtl,cLogDebug, ("------------------  LUT Queue Cnt\n"));
                Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Rel|%d Taa|%3d Cnt|%3d\n",
                    gLutRelCnt, gLutCount[cLcqTaaIndex], gTaaCnt));

                Debug_Log( cLogFtl,cLogDebug, ("------------------  LUT Trim\n"));
                Debug_Log( cLogFtl,cLogInfo, ("[TRIM] F|%6X H|%8X T|%8X Cnt|%8d\n",
                    gFtlTable[(FTL_TRIM_TABLE_POOL * FTL_FRAG_COUNT + gFtlQueueInfo[FTL_TRIM_TABLE_POOL].head)],
                    gFtlQueueInfo[FTL_TRIM_TABLE_POOL].head, gFtlQueueInfo[FTL_TRIM_TABLE_POOL].tail, gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt));

                Debug_Log( cLogFtl,cLogDebug, ("------------------  Share Memory IDS.  \n"));
                Debug_Log( cLogFtl,cLogInfo, ("[FTL ] IDS F|%2X.%8X R|%8X CB|%8X \n",
                    U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
                    smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr));

                for(int i = 0 ; i < BE_CPU_NUM;i++)
                {
                    D_PRINTF("[FTL ]gMediaReqCnt [%d] %d\n", i ,gMediaReqCnt[i]);
                }
            }

            #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            if (1)
            {
                RaidReq_t* pRaidReq;
                uint16_t   pool, count, idx;
                D_PRINTF("\n[RAID] == REQ INFO\n");
                for (pool = 0; pool < RAID_REQ_POOL_COUNT; pool++)
                {
                    count = 0;
                    pRaidReq  = gRaidReqInfo->head[pool];
                    D_PRINTF("Pool[%2d] Cnt[%d]\n", pool, gRaidReqInfo->reqCnt[pool]);
                    while (pRaidReq != NULL)
                    {
                        D_PRINTF("WL.SRU.GRP.CNT|%4d.%4d.%2d.%3d\n", pRaidReq->wlIdx, pRaidReq->sRuIdx, pRaidReq->raidGroup, pRaidReq->reqDoneCnt);
                        pRaidReq = pRaidReq->next;
                        count++;
                    }
                }
                D_PRINTF("\n");
                for (idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
                {
                    D_PRINTF("Idx[%2d] WL.SRU.GRP.CNT|%4d.%4d.%2d.%3d\n", idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx, gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt);
                }
            }
            #endif
            break;
        }
        case FTL_DUMP_INFO_LOG:         // FINFO 0 3 {groupIdx}
        {
            FTL_DumpLogCmd(param);
            break;
        }
        case FTL_DUMP_INFO_NSID:        // FINFO 0 4
        {
            uint16_t nsid, nsidHead, cnt = FTL_NSID_CNT;

            nsidHead = FTL_NSID_HEAD;
            Debug_Log(cLogFtl, cLogDebug, ("--------------------------  FTL NSID INFO  --------------------------\n"));
            Debug_Log(cLogFtl, cLogInfo, ("HEAD|%4X TAIL|%4X Cnt|%d\n\n", FTL_NSID_HEAD, FTL_NSID_TAIL, FTL_NSID_CNT));
            //Debug_Log(cLogFtl, cLogInfo, ("DATA0|%d Data1|%d Buff|%d\n\n", smNvmeCreateData0, smNvmeCreateData1, smNvmeCreateBuff));
            Debug_Log(cLogFtl, cLogInfo, ("DATA0|%d Data1|%d Buff|%d\n\n", smNvmeCreateCPU[cCoreData0], smNvmeCreateCPU[cCoreData1], smNvmeCreateCPU[cCoreBuffer]));

            while(cnt)
            {
                Debug_Log(cLogFtl, cLogInfo, ("PREV|%4X <-- NSID|%4X --> NEXT|%4X StartIdx|%X Size|%X\n",
                    FTL_NODE_PREV(nsidHead), nsidHead, FTL_NODE_NEXT(nsidHead), FTL_NODE_START(nsidHead), FTL_NODE_SIZE(nsidHead)));

                nsidHead = FTL_NODE_NEXT(nsidHead);
                cnt--;
            }
            if(param[2])
            {
                Debug_Log(cLogFtl,cLogDebug, ("---------------------------------------------------------------------\n"));
                for(nsid = 0; nsid < FTL_NS_COUNT; nsid++)
                {
                    Debug_Log(cLogFtl, cLogInfo, ("PREV|%4X <-- NSID|%4X --> NEXT|%4X StartIdx|%X Size|%X\n",
                        FTL_NODE_PREV(nsid), nsid, FTL_NODE_NEXT(nsid), FTL_NODE_START(nsid), FTL_NODE_SIZE(nsid)));
                }
            }

            break;
        }
        default:
            break;
    }
}
void FTL_VacCheck(void)
{
#if 1
    uint8_t cnt = 0;

    uint32_t offset = FTL_ROOT_START_ENTRY(0);
    FTL_DbgProcDmaVac(0 , 0);
    // #if (SPOR_LINK_DUMP == TRUE)
    // for(uint32_t i = 0 ; i < FTL_FRAG_COUNT; i++)
    // {
    //     FTL_DumpLink( &gFtlLink[i] , i);
    // }
    // #endif
    // for(uint32_t i = 0 ; i < FTL_FRAG_COUNT; i++)
    // {
    //     Debug_Log( cLogFtl,cLogInfo, ("[FTL ]   idx|%3d ,lbaRange|%x~%x , fragId|%x \n", i, i * FTL_ENTRY_COUNT, ((i + 1) << FTL_ENTRY_COUNT_BIT) - 1, gFtlTable[(offset + i)]));
    // }
#endif
}
DRAM_CODE void FTL_PreFormat(void)
{
    // Clear FTL Data
    FTL_GlobalVarInit(1);
    FTL_InitHeader();
    FTL_InitLink();
    FTL_InitFreeTable(1);
}
void FTL_TraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6)
{
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceSsLog_t traceSsLog;
    traceSsLog.logId       = logId;
    traceSsLog.rebuildRU   = p2;
    traceSsLog.rebuildPool = p3;
    traceSsLog.paaIdx      = p4;
    traceSsLog.startSsIdx  = p5;//gLogRbBuffer.rbStartSsIdx;
    traceSsLog.startPaa    = p6;
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    TRACELOG_RECORD_INFO(cTrLutSslog, &traceSsLog, sizeof(TraceSsLog_t));
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceSsLog_t));
    #endif
    #endif
}
//-----------------------------------------------------------------------------
/**
    Dump FTL Test Info

    @param[in]  param case
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FTL_DumpFuncTest(uint32_t *param)
{
    FTLLbaInfo_t lbaInfo;
    lbaInfo.lba  = param[2];
    lbaInfo.nsId = param[3];

    Debug_Log( cLogFtl,cLogInfo, ("-----FTL Test Info----\n"));
    switch (param[1])
    {
        case FTL_LOG_PAGE_TEST:             // FINFO 1 0 {nsid} {LaaStart} {Len}
        {
            // Nvme-cli :sudo nvme get-log /dev/nvme0n1 -n 0x1 -i 0xD0 -l 16 -o 0
            if(param[4] > 32)
            {
                Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Cnt Over 32 --> Please 0~31\n"));
                break;
            }
            LutMsg_t* pWrMsg  = (LutMsg_t*)LutMsg_PopHead(FMSG_POOL_FREE);
            MsgLUT_t* pMsgFlush;
            uint64_t lba = (uint64_t)param[3] * 4;
            Debug_Log( cLogFtl,cLogInfo, ("[FTL ]Log Page test :\n"));
            pMsgFlush = (MsgLUT_t*)pWrMsg;

            pMsgFlush->debug           = true;
            pMsgFlush->Offest_L        = U64_TO_U32_L(lba);
            pMsgFlush->Offest_U        = U64_TO_U32_H(lba);
            pMsgFlush->NSID            = param[2];
            pMsgFlush->XferSize        = param[4] * 4;
            pMsgFlush->hdr.b.opCode    = cLutOpLogPage;
            gDebug                     = TRUE;
            LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pWrMsg);
            break;
        }
        case FTL_UPDATE_ROOT_TABLE_TEST:    // FINFO 1 1 {lba} {nsId} {spCnt}
        {
            // if(param[4] > 0)
            // {
            //     Debug_Printf("[FTL ] Fill Up fragment test\n");
            //     for(uint64_t i = 0 ; i < param[4] ; i++)
            //     {
            //         if(!gTaaCnt)  break;

            //         FTL_UpdateRootTable(lbaInfo);
            //         lbaInfo.lba+= FTL_ENTRY_COUNT ;
            //     }
            //     Debug_Printf("[FTL ]end lba|0x%8X n",lbaInfo.lba);
            // }
            // else
            // {
            //     //Free -> Root table
            //     FTL_UpdateRootTable(lbaInfo);

            //     FtlRootInfo_t info = FTL_LookUpRootTable(lbaInfo);

            //     Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Get fragId|%x. entry|%x from nisd|%d lba|%x\n", info.fragId, info.entry, param[2], param[1]));
            //     FTL_DumpFtlTable(FTL_ROOT_TABLE_POOL, 16, param[3]);
            // }
            break;
        }
        case FTL_CLEAR_QUEUEINFO:           // FINFO 1 2 X X
        {
            // if(param[2] < 3)    //FINFO 1 2 X 0
            // {
            //     Debug_Log( cLogFtl,cLogInfo, ("[FTL ]Clear Queue Info :\n"));
            //     MEM_SET(gFtlTable, 0xFF, FTL_TABLE_SIZE);
            //     MEM_CLR(&gFtlQueueInfo,sizeof(FtlQueueInfo_t)*FTL_ROOT_TABLE_POOL);
            //     if(param[3] != 1) FTL_InitFreeTable(cInitBootCold);//FINFO 9 1  | if set 1 no need to Init Free to test SS

            //     Debug_Log( cLogFtl,cLogInfo, ("[FTL ]Clear Queue Done\n"));
            // }
            // else if(param[2] == 2) //FINFO 1 2 2 {FragId} clear frag
            // {
            //     uint64_t targetAddr;
            //     targetAddr = (gFtlFragStartAddr + (param[3] * sizeof(FtlFrag_t)) + sizeof(FtlFragLink_t));
            //     HalXor_ProcReq(cXorPatternFillCmd, 0, 0, targetAddr, (FTL_ENTRY_COUNT * sizeof(FtlFragPba4B_t)), 1, FTL_UNMAP, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
            // }
            // else if(param[2]==3) //FINFO 1 2 3 {FragId}
            // {
            //     uint64_t targetAddr;
            //     targetAddr = (gFtlFragStartAddr + (param[3] * sizeof(FtlFrag_t)) + sizeof(FtlFragLink_t));
            //     HalXor_ProcReq(cXorPatternFillCmd, 0, 0, targetAddr, (FTL_ENTRY_COUNT * sizeof(FtlFragPba4B_t)), 1, 0x12345678, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
            // }//0xFEFFFFFFF
            break;
        }
        case FTL_FORMAT_TEST:               // FINFO 1 3 {nsid} {lba}
        {
            // LutMsg_t* pLutMsg = LutMsg_PopHead(FMSG_POOL_FREE);
            // MsgFlush_t* pMsgFlush;
            // Debug_Log( cLogFtl,cLogInfo, ("[FTL ] Format test :\n"));
            // pMsgFlush = (MsgFlush_t*)pLutMsg;

            // //pMsgFlush->hdr.b.opCode = cMcFormat;
            // pMsgFlush->l2p.laa = param[3];
            // pMsgFlush->l2p.pba.rid = 23;
            // pMsgFlush->l2p.pba.nsId = param[2];
            // LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pLutMsg);
        }
        case FTL_VAC_CMP:                   // FINFO 1 4 {nsid} {msbCheck}
        {
            FTL_DbgProcDmaVac(param[2], param[3]);
            break;
        }
        case FTL_SLC_BADBLK: // FINFO 1 5
        {
            for (uint16_t miniRu = 0; miniRu < (FTL_SLC_RU_CNT * SRU_PER_MINI_CNT); miniRu++)
            {
                if (param[2])
                {
                    uint16_t die = MINIRU_TO_DIE(miniRu, param[3]);
                    FTL_SetBadBlock(MINIRU_TO_SRU(miniRu), die, cReqMediaWriteSlc);
                }
                Debug_Log(cLogFtl, cLogInfo, ("SlcBadBlk : miniRu|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
                    miniRu,
                    gSlcBadBlk[miniRu].bmp,
                    gSlcBadBlk[miniRu].remainCnt,
                    gSlcBadBlk[miniRu].raidPu,
                    gSlcBadBlk[miniRu].writeFailCnt,
                    gSlcBadBlk[miniRu].eraseFailCnt ));
            }
        }
        default:
            break;
    }
}
//-----------------------------------------------------------------------------
/**
    Dump FTL Info

    @param[in]  param case
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FTL_DumpInfo(uint32_t *param)
{
    FTLLbaInfo_t lbaInfo;
    lbaInfo.lba  = param[1];
    lbaInfo.nsId = param[2];

    Debug_Log( cLogFtl,cLogInfo, ("-----FTL Dump Info----\n"));
    // ----- FTL Dump Info
    // ----- param[0]       param[1]
    // ----- 0 : Info
    // ----- -----------    0 : QUEUE
    // ----- -----------    1 : DEBUG_MODE
    // ----- -----------    2 : JOB INFO
    // ----- -----------    3 : LOG INFO
    // ----- -------------------------------------------
    // ----- 1 : Taa
    // ----- -----------    0 : TimeCal
    // ----- -------------------------------------------
    // ----- 2 : Test
    // ----- -----------    0 : FTL_UPDATE_ROOT_TABLE_TEST
    // ----- -----------    1 : FTL_RU_VAC_INFO
    // ----- -----------    2 : FTL_CLR_RU_VAC
    // ----- -----------    3 : FTL_CLEAR_QUEUEINFO
    // ----- -----------    4 : FTL_FORMAT_TEST
    // ----- -----------    5 : FTL_LOG_PAGE_TEST
    // ----- -----------    6 : FTL_VAC_CMP
    // ----- -----------    7 : FTL_SRU_NODE
    // ----- -------------------------------------------
    // ----- 3 : Rebuild
    // ----- -----------    0 : LOG_CLEAR
    // ----- -----------    1 : LOG_INSERT
    // ----- -----------    2 : LOG_REBUILD_FRAGMENT
    // ----- -----------    3 : FRAGMENT_REBUILD_TABLE
    // ----- -----------    4 : LOG_PP_CHANGE
    // ----- -----------    5 : UPDATE_MANY_L2P
    // ----- -----------    6 : SLC_RW
    // ----- -----------    7 : POR_REBUILD
    // ----- -----------    8 : SHUTDOWN
    // ----- -------------------------------------------
    // ----- -------------------------------------------
    // ----- 4 : Trim
    // ----- -----------    0 : ADD_TRIM_TABLE
    // ----- -----------    1 : SN
    // ----- -------------------------------------------

    switch (param[0])
    {
        case FTL_DUMP_INFO:
        {
            FTL_DumpFuncInfo(param);
            break;
        }
        case FTL_DUMP_FUNC_TEST:
        {
            FTL_DumpFuncTest(param);
            break;
        }
        case FTL_DUMP_REBUILD:
        {
            FTL_DumpRebuild(param);
            break;
        }
        case FTL_DUMP_TRIM:
        {
            #if (!CHK_FW_TYPE(FW_AGING))
            Trim_DumpInfo(param);
            #endif
            break;
        }
        default:
            break;
    }
}
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "BufferMain.h"
#include "P2L.h"
#include "RMWrite.h"
#include "Gc.h"
#include "RegUmctl2Mp.h"
#include "FtlSpor.h"

void FTL_CopyBuffer(uint64_t dstAddr, uint64_t srcAddr, uint32_t size)
{
    TimerTick_t xorTick;
    bool enableLog = TRUE, timeout = FALSE;
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] == 0)
    {
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
    HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, 0);
    xorTick = HalTimer_ReadGlobalTimerTick();
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)
    {
        if (HalTimer_GetElapsedTimeUsec(xorTick) > 2000 && enableLog)
        {
            // HalApb_SetGpioOutputValue(cPin6, 1);
            //D_PRINTF("[XORB] TimeOut!!!!\n");
            D_PRINTF("STAT|%x\n", rUmctl2Mp.pstat.all);
            enableLog = FALSE;
            timeout   = TRUE;
        }
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
    if (timeout) D_PRINTF("DONE STAT|%x\n", rUmctl2Mp.pstat.all);
}
//-----------------------------------------------------------------------------
/**
    TAA Issue / Done Request Handler
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void FTL_BufferTaaDone(TaaCqEntry_t* pTaaCq)
{
    TAACMD_t cmd;

    cmd.all16   = pTaaCq->field.CMD_ID;

    switch (cmd.common.opCode)
    {
        #if (P2L_TAA_READ_FRAG == TRUE)
        case cTAA_ReadFrag :
        {
            P2L_TaaReadFragCmplt(pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA, cmd.p2l.buffIdx, cmd.p2l.servId, cmd.p2l.seqCnt);
            break;
        }
        #endif
        case cTAA_CheckList :
        {
            uint32_t    pendValue;
            uint8_t     bufIdx = cmd.p2l.buffIdx;

            gP2LCheck.b.taaCnt--;

            if  ((gP2LPendJobCount[cP2lWaitAcrJob]) || \
                 (P2L_TaaCheckCmplt(pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA, pTaaCq->field.LIST_CNT, bufIdx) == FALSE))
            {
                pendValue = ((pTaaCq->field.LIST_CNT << ACR_MAX_AU_CNT_PER_OLD_CMD) | ((pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA) & (BIT(ACR_MAX_AU_CNT_PER_OLD_CMD) - 1)));
                gP2LTaaCheck[bufIdx].all = pendValue;
                P2L_PushPendQueue(cmd.p2l.buffIdx);

                gP2LCheck.b.chkPendCnt++;
            }
            break;
        }
        case cTAA_Write:
        {
            break;
        }
        #if(RMW_ENABLE == TRUE)
        case cTAA_ReadL2p:
        {
            uint32_t msgIdx, entryIdx, laaType;
            laaType   = cmd.rmw.laatype;
            msgIdx    = cmd.rmw.msgIdx;
            Debug_Log(cLogRMW, cLogDebug, ("[RMW ] TAA Done. OP|%d\n", cmd.common.opCode));
            RMW_MGR_PBA(msgIdx, laaType)    = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            RMW_MGR_STS(msgIdx, laaType)    = RMW_CHECK_FTL_DONE;
            RMWrite_Get4k(msgIdx, laaType);

            break;
        }
        #endif
        default:
        {
            Debug_Log(cLogMediaFtlLut , cLogInfo, ("Taa Op|%X Failed\n", cmd.common.opCode));
            ASSERT(0);
        }
    }
}
ATTR_ALWAYS_INLINE void FTL_ProcBufferTaaReq(void)
{
    TaaCqEntry_t *pTaaCq;
    uint32_t cmdCnt, loopCount;
    HalFwAvailBufAddr_t taaAvailInfo = {0};

    BEGIN_BUFF_PERF_COUNTER();

    if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
    {
        cmdCnt = loopCount = HalTaa_PopCqEntries(gTaaQueueMgr.pNormalCq, &taaAvailInfo, sizeof(TaaCqEntry_t));
        if (loopCount == 0)
            return;

        pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr0;

        while (loopCount--)
        {
            FTL_BufferTaaDone(pTaaCq);
            taaAvailInfo.bufLen0--;
            if (taaAvailInfo.bufLen0 == 0)
            {
                taaAvailInfo.bufLen0 = taaAvailInfo.bufLen1;
                pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr1;
            }
            else
            {
                pTaaCq++;
            }
        }
        gTaaCnt += cmdCnt;
        TAA_UPDT_CQ(gTaaQueueMgr.pNormalCq, cmdCnt);
    }

    STAGE_BUFF_PERF_COUNTER(cBc_P2LTaaCheck);
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
DRAM_CODE void FTL_SetBadBlock(uint16_t sru, uint16_t die, uint8_t opCode)
{
    uint16_t miniRu, miniDie, puId;
    miniDie = (die % MINISRU_PER_DIE);
    miniRu  = ((sru - FTL_RU_START) * SRU_PER_MINI_CNT + (die / MINISRU_PER_DIE));
    puId    = (MINISRU_PER_DIE - 1);

    // set bmp;
    if (gSlcBadBlk[miniRu].bmp & BIT(miniDie))
    {
        D_PRINTF("[LUT] SetBadBlk: sru|%d die|%2d op|%2d miRu|%d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
            sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
            gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);
        // ASSERT(0);
        return;
    }

    gSlcBadBlk[miniRu].bmp |= BIT(miniDie);
    gSlcBadBlk[miniRu].remainCnt--;
    if (opCode == cReqMediaWriteSlc)
    {
        gSlcBadBlk[miniRu].writeFailCnt++;
    }
    else if (opCode == cReqMediaEraseSlc)
    {
        gSlcBadBlk[miniRu].eraseFailCnt++;
    }
    else if (opCode == cReqMediaReadSlc)
    {
        gSlcBadBlk[miniRu].readFailCnt++;
    }

    if ((gSlcBadBlk[miniRu].remainCnt < 2) || (gSlcBadBlk[miniRu].raidPu == 0)) ASSERT(0);
    if ((gSlcBadBlk[miniRu].remainCnt + gSlcBadBlk[miniRu].writeFailCnt + gSlcBadBlk[miniRu].eraseFailCnt + gSlcBadBlk[miniRu].readFailCnt) != MINISRU_PER_PU)
    {
        D_PRINTF("[LUT] assert: sru|%d die|%2d op|%2d miRu|%d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
            sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
            gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);

        //FTL_TRACELOG6(FTL_ERROR_TRACE_ID(10) , sru, die, opCode, miniRu , miniDie);
        ASSERT(0);
    }

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    while(puId)
    {
        if (!(gSlcBadBlk[miniRu].bmp & BIT(puId)))
        {
            gSlcBadBlk[miniRu].raidPu = puId;
            break;
        }
        puId--;
    }
#endif

    D_PRINTF("[LUT] SetBadBlk: sru|%3d die|%2d op|%2d miRu|%3d miDie|%2d bmp|0x%8x remainCnt|%2d raidPu|%2d wfCnt|%2d efCnt|%2d\n",
        sru, die, opCode, miniRu, miniDie, gSlcBadBlk[miniRu].bmp, gSlcBadBlk[miniRu].remainCnt, gSlcBadBlk[miniRu].raidPu,
        gSlcBadBlk[miniRu].writeFailCnt, gSlcBadBlk[miniRu].eraseFailCnt);
}

uint8_t FTL_ChkBadBlock(Paa_t paa) //(Paa_t paa)
{
    uint16_t miniRu, miniDie;
    uint8_t chkBadPu; // chkRaidPu;

    miniRu      = paa.b.block;
    miniDie     = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    chkBadPu    = FALSE;
    // chkRaidPu   = FALSE;

    if ((miniRu > (FTL_SLC_RU_CNT * SRU_PER_MINI_CNT)) || (miniDie > (MINISRU_PER_DIE - 1)))
    {
        Debug_Log( cLogFtl,cLogInfo, ("[FTL ] miniRu|%d miniDie|%d\n", miniRu, miniDie));
        ASSERT(0);
    }

    chkBadPu    = GET_BIT(gSlcBadBlk[miniRu].bmp, miniDie);

// #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED)
//     chkRaidPu   = (gSlcBadBlk[miniRu].raidPu == miniDie)? TRUE : FALSE;
// #endif

    // if (((chkBadPu) == TRUE) && (paa.b.page < 5) && (SYSINFO->d.FtlData.d.PorQbtTag == FALSE)) // print when write flush;
    // {
    //     D_PRINTF("[LUT] ChkBadBlock: miniRu|%3d miniDie|%2d chkBadPu|%1d\n",
    //         miniRu, miniDie, chkBadPu);
    // }

    return chkBadPu;
}
#endif
