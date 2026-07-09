/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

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
#include "MemorySection.h"
#include "BuildPkg.h"
#include "BufferMsg.h"
#include "Fio.h"
#include "BufferProcessorIpc.h"
#include "reclainUnitManager.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "SharedVarsSoc.h"
#include "BufMgr.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "NandPkg.h"
#include "SharedVarsSoc.h"
#include "BufferMain.h"
#include "CmdRel.h"
#include "BufMgr.h"
#include "P2L.h"
#include "RMWrite.h"
#include "Gc.h"
#include "Cache.h"
#include "DebugDump.h"
#if (BUF_TRACELOG_ENABLE == TRUE)
#include "TraceLogRecord.h"
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif
#if (PLP_SERVICE_TEST)
#include "BufferMsgProc.h"
#include "miniReclainUnitManager.h"
#include "FtlSpor.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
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
static void         PlmtCtrl_GlobalVarAlloc(void);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//__align(4)
PlacementMgr_t     *gPlmtMgr;
Pba_t               gPbaBuffer[(NUMBER_OF_HW_IO_CMD * MAX_NUM_OF_PBA_GROUP)];
Aux_t*              gAuxDtcmBuff;
Aux_t*              gAuxBufAddr;
#if (VPINFO_ENABLE == TRUE)
ValidPlaneInfo_t*   gVpInfoAddr;
ValidPlaneInfo_t*   gCurrEraseVpI;
#endif
#if (P2L_AUX_ERROR_FW_XOR)
uint32_t*           gAuxRaidErrorChkBuf;
#endif
BadBlockMgr_t*      gBadBlock;
uint32_t            gXorCnt = 0;
uint8_t             gMaxGroupPerCmd, gMaxAduPerPu;
uint8_t             gForceStopGc;
uint8_t             gCaFakePlp = FALSE;
uint8_t*            gDieProgCnt;
uint8_t*            gDieReadCnt;
uint8_t*            gDieEraseCnt;
uint32_t            gBadBlockCnt;
uint32_t            gEraseFailCnt = 0;
uint32_t            gWriteFailCnt = 0;
uint16_t            gCurrFreeSru = WORD_MASK;
uint16_t            gServeRelQPu = 0;
NMEraseMgr_t        gEraseMgr;
BufNPDMgr_t*        gBufNPDMgr;
uint32_t*           gCurrHeaderBmp;
uint32_t*           gCurrEraseBmp;
#if (TCG_ENABLE)
TcgUpdateInfo*      gTcgWriteBuff;
#endif
BadDieInfo*         gBadDieInfo;
uint8_t*            gSruValidPuCnt;
uint16_t            gErrorSruThres;
uint32_t            gCurMaxEc = 0;

#if (PLP_SERVICE_TEST)
//---------Plp variables--------------
uint32_t            gPlpRaidReadBMP;
uint32_t*           gPlpRaidReadBuf;
uint32_t*           gRaidXorXferBuf;
uint32_t*           gPlpRaidReadBufSlc;
uint32_t*           gPlpRaidAuxBuf;
#if (PLP_TEST_READ_FAIL)
uint32_t*           gPlpRaidTestBuf;
#endif
uint16_t   volatile gPlpBufferMediaReqCnt;
uint16_t   volatile gPlpBufferRaidReadCnt;
uint16_t            gPlpHostDataCnt;
uint16_t            gPlpHostDataTotalCnt;
#if (TCG_ENABLE)
CSTR                gRuType[2] = {"H","G"};
#endif
#endif

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------
extern NfInfo_t         gNfInfo;
#define WRITE_DEBUG     (FALSE)
#define FLUSH_DEBUG     (FALSE)
//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------
void PlmtCtrl_EraseFio(uint16_t pu, uint16_t ru);
#if (P2L_AUX_ERROR_FW_XOR == TRUE)
void PlmtCtrl_AuxFwRecovery(FioReq_t* pReq ,uint32_t paaCnt);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

DRAM_CODE void PlmtCtrl_OneTimeInit(InitBootMode_t initMode)
{
    PlmtCtrl_GlobalVarAlloc();
    PlmtCtrl_GlobalVarInit(initMode);
}
DRAM_CODE void PlmtCtrl_GlobalVarAlloc(void)
{
    //-----------------------------------------------  DTCM  -----------------------------------------------
    gPlmtMgr            =                       MEM_AllocDtcm(                    sizeof(PlacementMgr_t)    * MAX_PLACEMENT_ID_CNT                                              , 4);
#if (VPINFO_ENABLE == TRUE)
    gVpInfoAddr         = (ValidPlaneInfo_t*)   MEM_AllocDtcm(                    sizeof(ValidPlaneInfo_t)  * PU_NUM_PER_SPU            * MAX_PLACEMENT_ID_CNT                  , 4);
    gCurrEraseVpI       = (ValidPlaneInfo_t*)   MEM_AllocDtcm(                    sizeof(ValidPlaneInfo_t)  * PU_NUM_PER_SPU            * (MAX_ERASE_DONE_CNT + 1)              , 4);
#endif
    gAuxDtcmBuff        = (Aux_t *)             MEM_AllocDtcm(                    sizeof(Aux_t)             * MAX_AU_CNT_PER_WL         * MAX_STREAM_NUM                        , 4);
    gFlushOrder         =                       MEM_AllocDtcm(                    sizeof(uint16_t)          * MAX_DIE_NUM               * MAX_STREAM_NUM                        , 4);
    gDieProgCnt         = (uint8_t*)            MEM_AllocDtcm(                    sizeof(uint8_t)           * MAX_DIE_NUM               * MAX_FLUSH_STREAM_CNT                  , 4);
    gDieReadCnt         = (uint8_t*)            MEM_AllocDtcm(                    sizeof(uint8_t)           * MAX_DIE_NUM                                                       , 4);
    gDieEraseCnt        = (uint8_t*)            MEM_AllocDtcm(                    sizeof(uint8_t)           * MAX_DIE_NUM                                                       , 4);
    gCurrHeaderBmp      = (uint32_t*)           MEM_AllocDtcm(                    sizeof(uint32_t)          * MAX_PU_GROUP              * MAX_STREAM_NUM                        , 4);
    gCurrEraseBmp       = (uint32_t*)           MEM_AllocDtcm(                    sizeof(uint32_t)          * MAX_PU_GROUP              * (MAX_ERASE_DONE_CNT + 1)              , 4);

    gBadDieInfo         = (BadDieInfo*)         MEM_AllocDtcm(                    sizeof(BadDieInfo)                                    * MAX_STREAM_NUM                        , 4);
    gSruValidPuCnt      = (uint8_t*)            MEM_AllocDtcm(                    sizeof(uint8_t)                                       * gNfInfo.numBlockLogical               , 4);

    //-----------------------------------------------  IDS   -----------------------------------------------
    gAuxBufAddr         = (Aux_t *)             MEM_AllocSids(                    sizeof(Aux_t)             * MAX_AU_CNT_PER_WL         * WBUFFER_ENTRY_COUNT                   , 8);
    gBadBlock           = (BadBlockMgr_t *)     DDR_AllocBuffer("gBadBlock"     , sizeof(BadBlockMgr_t)     * BAD_BLOCK_CNT                                                     , 8);
    gBufNPDMgr          = (BufNPDMgr_t*)        DDR_AllocBuffer("BufNPDMgr_t"   , sizeof(BufNPDMgr_t)       * MAX_PLACEMENT_ID_CNT                                              , 8);
#if (TCG_ENABLE)
    gTcgWriteBuff       = (TcgUpdateInfo*)      DDR_AllocBuffer("gTcgWriteBuff" , sizeof(TcgUpdateInfo)                                                                         , 8);
#endif
#if (PLP_SERVICE_TEST)
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    gPlpRaidReadBuf     = (uint32_t*)           DDR_AllocBuffer("PlpRaidRBuf"    , RAID_REQ_NUM_TLC         * gNfInfo.numProgUnit       * gNfInfo.sizeFullPage * NAND_PLANES    , 8);
    gRaidXorXferBuf     = (uint32_t*)           DDR_AllocBuffer("gRaidXorXferBuf", RAID_REQ_NUM_ALL         * gNfInfo.sizeFullPage                                              , 8);
    gPlpRaidReadBufSlc  = (uint32_t*)           DDR_AllocBuffer("PlpRaidRBufSlc" , RAID_REQ_NUM_SLC         * gNfInfo.sizeFullPage      * NAND_PLANES                           , 8);
    gPlpRaidAuxBuf      = (uint32_t*)           DDR_AllocBuffer("PlpRaidAuxBug"  , RAID_REQ_NUM_TLC         * sizeof(Aux_t)             * MAX_AU_CNT_PER_WL                     , 8);
    #if (PLP_TEST_READ_FAIL)
    gPlpRaidTestBuf     = (uint32_t*)           DDR_AllocBuffer("PlpRaidTestBuf" , RAID_REQ_NUM_TLC         * gNfInfo.numProgUnit       * gNfInfo.sizeFullPage * NAND_PLANES    , 8);
    #endif
    #endif
#endif
    #if (P2L_AUX_ERROR_FW_XOR == TRUE)
    gAuxRaidErrorChkBuf = (uint32_t*)           DDR_AllocBuffer("gAuxRaidErrorChkBuf", sizeof(Aux_t)            * gNfInfo.numFrag                                                    , 8);
    #endif
    Debug_Log(cLogMediaBuffer, cLogDebug, ("[PLMT] PBA Buff alloc Gp[%d] size[0x%x]\n", MAX_NUM_OF_PBA_GROUP, sizeof(Pba_t) * NUMBER_OF_HW_IO_CMD * MAX_NUM_OF_PBA_GROUP));

    smPlmtMgr           = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gPlmtMgr[0]);
#if (VPINFO_ENABLE == TRUE)
    smVpInfoNMAddr      = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gVpInfoAddr[0]);
    smCurrEraseVpI      = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gCurrEraseVpI[0]);
#endif

    smNMEraseMgr        = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gEraseMgr);
    smCurrHeaderBmp     = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gCurrHeaderBmp[0]);
    smCurrEraseBmp      = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gCurrEraseBmp[0]);
    smBadDieInfo        = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gBadDieInfo[0]);
    smRaidSlcBuff       = (uint32_t)gPlpRaidReadBufSlc;
    smRaidXorXferBuff   = (uint32_t)gRaidXorXferBuf;
    smTlcBadBlk         = (uint32_t)gBadBlock;
    smBadBlkCnt         = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gBadBlockCnt);
    smCurMaxEc          = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gCurMaxEc);
#if (TCG_ENABLE)
    smTcgUpdate         = cRuTcgIdle;
#endif
}

DRAM_CODE void PlmtCtrl_GlobalVarInit(InitBootMode_t initMode)
{
    uint64_t addr, size;
    //-----------------------------------------------  DTCM  -----------------------------------------------
    if(initMode != cInitBootFwUpdated)
    {
        MEM_CLR(gPlmtMgr            , ALIGN_CEIL(sizeof(PlacementMgr_t)     * MAX_PLACEMENT_ID_CNT                                  , 8));
    #if (VPINFO_ENABLE == TRUE)
        MEM_CLR(gVpInfoAddr         , ALIGN_CEIL(sizeof(ValidPlaneInfo_t)   * PU_NUM_PER_SPU            * MAX_PLACEMENT_ID_CNT      , 8));
        MEM_CLR(gCurrEraseVpI       , ALIGN_CEIL(sizeof(ValidPlaneInfo_t)   * PU_NUM_PER_SPU            * (MAX_ERASE_DONE_CNT + 1)  , 8));
    #endif
        MEM_CLR(gAuxDtcmBuff        , ALIGN_CEIL(sizeof(Aux_t)              * MAX_AU_CNT_PER_WL         * MAX_STREAM_NUM            , 8));
        MEM_CLR(gFlushOrder         , ALIGN_CEIL(sizeof(uint16_t)           * MAX_DIE_NUM               * MAX_STREAM_NUM            , 8));
    }
    MEM_CLR(gDieProgCnt             , ALIGN_CEIL(sizeof(uint8_t)            * MAX_DIE_NUM               * MAX_FLUSH_STREAM_CNT      , 8));
    MEM_CLR(gDieReadCnt             , ALIGN_CEIL(sizeof(uint8_t)            * MAX_DIE_NUM                                           , 8));
    MEM_CLR(gDieEraseCnt            , ALIGN_CEIL(sizeof(uint8_t)            * MAX_DIE_NUM               * MAX_STREAM_NUM            , 8));
#if(RMW_ENABLE == TRUE)
    MEM_CLR(gRMWmgr                 , ALIGN_CEIL(sizeof(RMWmgr_t)           * BUFMSG_CNT                                            , 8));
#endif
    MEM_CLR(gCurrHeaderBmp          , ALIGN_CEIL(sizeof(uint32_t)           * MAX_PU_GROUP              * MAX_STREAM_NUM            , 8));
    MEM_SET(gCurrEraseBmp     , 0xFF, ALIGN_CEIL(sizeof(uint32_t)           * MAX_PU_GROUP              * (MAX_ERASE_DONE_CNT + 1)  , 8));
    MEM_CLR(gBadDieInfo             , ALIGN_CEIL(sizeof(BadDieInfo)         * MAX_STREAM_NUM                                        , 8));
    MEM_CLR(gSruValidPuCnt          , ALIGN_CEIL(sizeof(uint8_t)            * gNfInfo.numBlockLogical                               , 8));
    MEM_CLR(&gEraseMgr              , ALIGN_CEIL(sizeof(NMEraseMgr_t)                                                               , 8));
    //-----------------------------------------------  DRAM  -----------------------------------------------
    MEM_CLR(gBadBlock               , ALIGN_CEIL(sizeof(BadBlockMgr_t)      * BAD_BLOCK_CNT                                         , 8));
    MEM_CLR(gBufNPDMgr              , ALIGN_CEIL(sizeof(BufNPDMgr_t)        * MAX_PLACEMENT_ID_CNT                                  , 8));
    #if (P2L_AUX_ERROR_FW_XOR)
    MEM_CLR(gAuxRaidErrorChkBuf     , ALIGN_CEIL(sizeof(Aux_t)              * gNfInfo.numFrag                                       , 8));
    #endif
    #if (TCG_ENABLE)
    MEM_CLR(gTcgWriteBuff           , ALIGN_CEIL(sizeof(TcgUpdateInfo)                                                              , 8));
    #endif

    addr = (uint32_t)gAuxBufAddr;
    size =                                ALIGN_CEIL(sizeof(Aux_t)            * MAX_AU_CNT_PER_WL * WBUFFER_ENTRY_COUNT             , 8) +
                                          ALIGN_CEIL(sizeof(BadBlockMgr_t)    * BAD_BLOCK_CNT                                       , 8);
    Buffer_ProcMemSet(addr, size, 0);
#if (PLP_SERVICE_TEST)
    addr = (uint32_t)gPlpRaidAuxBuf;
    size =                                ALIGN_CEIL(sizeof(Aux_t)            * RAID_REQ_NUM_TLC  * MAX_AU_CNT_PER_WL               , 8);
    Buffer_ProcMemSet(addr, size, DWORD_MASK);

    if(initMode == cInitBootFwUpdated || initMode == cInitBootRecovery)
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        MEM_CLR(gPlpRaidReadBuf    , ALIGN_CEIL(RAID_REQ_NUM_TLC * gNfInfo.numProgUnit * gNfInfo.sizeFullPage * NAND_PLANES             , 8));
        MEM_CLR(gRaidXorXferBuf    , ALIGN_CEIL(RAID_REQ_NUM_ALL * gNfInfo.numDie      * gNfInfo.sizeFullPage, 8));
        MEM_CLR(gPlpRaidReadBufSlc , ALIGN_CEIL(RAID_REQ_NUM_SLC                       * gNfInfo.sizeFullPage * NAND_PLANES             , 8));
        #if (PLP_TEST_READ_FAIL)
        MEM_CLR(gPlpRaidTestBuf    , ALIGN_CEIL(RAID_REQ_NUM_TLC * gNfInfo.numProgUnit * gNfInfo.sizeFullPage * NAND_PLANES             , 8));
        #endif
        #endif
    }
    gPlpRaidReadBMP = 0;
#endif

    gBadBlockCnt    = 0;

    gMaxGroupPerCmd = MAX_NUM_OF_PBA_GROUP;
    gMaxAduPerPu    = MAX_AU_CNT_PER_WL;
    gForceStopGc    = FALSE;

    for(uint32_t plmtID = 0; plmtID < MAX_PLACEMENT_ID_CNT; plmtID++)
    {
        PMRU(plmtID) = INVALID_RU;

        #if (VPINFO_ENABLE == TRUE)
        gPlmtMgr[plmtID].validPlInfo = (ValidPlaneInfo_t*)(gVpInfoAddr + (plmtID * MAX_DIE_NUM));
        #endif
    }
    if (SYSINFO->d.Header.d.SubHeader[cSiAreaPlmtMgr].d.dwValidTag != SI_TAG_PLMTMGR)
    {
        MEM_COPY((&SYSINFO->d.PlmtMgr),             (gPlmtMgr),     (sizeof(PlacementMgr_t) * MAX_PLACEMENT_ID_CNT));
        SYSINFO->d.Header.d.SubHeader[cSiAreaPlmtMgr].d.dwValidTag    = SI_TAG_PLMTMGR;
    }
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr); // To do: improve POR rebuild performance

    for (uint8_t group = 0; group < MAX_PU_GROUP; group++)
    {
        gEraseMgr.issuebmp[group] = DWORD_MASK;
    }
    if (smAdminModeRecoveryRebuild)
    {
        // Recovery Bad block info
        D_PRINTF("Recovery Bad block info start\n");
        MEM_COPY(gBadBlock, &SYSINFO->d.TlcBadBlk , sizeof(BadBlockMgr_t)     * BAD_BLOCK_CNT); // 8KB
        gBadBlockCnt = SYSINFO->d.FtlData.d.gBadBlockCnt;

        for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
        {
            switch (gBadBlock[idx].errorType)
            {
                case cEraseError:
                    gEraseFailCnt++;
                    break;
                case cProgramError:
                    gWriteFailCnt++;
                    break;
                default:
                    break;
            }
        }
        D_PRINTF("Recovery Bad block info end\n");
    }
}

DRAM_CODE void PlmtCtrl_StoreToStatic(WarmBootBackUpPlmCtrl_t* ptr)
{
    // -------------------------- PLMT --------------------------
    MEM_COPY((void*)&ptr->laaDtcmBuff[0]    , gAuxDtcmBuff             , sizeof(Aux_t)             * MAX_AU_CNT_PER_WL  * MAX_STREAM_NUM);
    // -------------------------- ORDER -------------------------
    MEM_COPY((void*)&ptr->flushOrder[0]     , gFlushOrder              , sizeof(uint16_t)          * MAX_DIE_NUM        * MAX_STREAM_NUM);
    // ---------------------------------------------------------
}

DRAM_CODE void PlmtCtrl_LoadFromStatic(WarmBootBackUpPlmCtrl_t* ptr)
{
    #if 1
    // -------------------------- SYINFO ------------------------
    MEM_COPY(gPlmtMgr               , &SYSINFO->d.PlmtMgr                   , sizeof(PlacementMgr_t)    * MAX_PLACEMENT_ID_CNT);
    MEM_COPY(gAuxDtcmBuff           , (void*)&ptr->laaDtcmBuff[0]           , sizeof(Aux_t)             * MAX_AU_CNT_PER_WL * MAX_STREAM_NUM);
#if (VPINFO_ENABLE == TRUE)
    MEM_COPY(gVpInfoAddr            , &SYSINFO->d.VpInfoNM                  , sizeof(ValidPlaneInfo_t)  * MAX_DIE_NUM       * MAX_STREAM_NUM);
    MEM_COPY(gSRUFullPlaneCnt       , &SYSINFO->d.FtlData.d.vpInfo[0]       , (sizeof(uint16_t)         * MAX_RU_CNT_PER_PU ));
    MEM_COPY(gCurrEraseVpI          , &SYSINFO->d.FtlData.d.eraseVpI[0]     , sizeof(ValidPlaneInfo_t)  * PU_NUM_PER_SPU    * (MAX_ERASE_DONE_CNT + 1));
#endif
    // -------------------------- ORDER -------------------------
    MEM_COPY(gFlushOrder            , (void*)&ptr->flushOrder[0]            , sizeof(uint16_t)          * MAX_DIE_NUM       * MAX_STREAM_NUM);
    // -------------------------- ERASE --------------------------
    MEM_COPY(&gEraseMgr             , &SYSINFO->d.FtlData.d.nmEraseMgr[0]   , sizeof(NMEraseMgr_t));

    // -------------------------- ERASE --------------------------
    MEM_COPY(gCurrHeaderBmp         , &SYSINFO->d.FtlData.d.currHeaderBmp[0], sizeof(uint32_t)          * MAX_PU_GROUP      * MAX_STREAM_NUM);
    MEM_COPY(gCurrEraseBmp          , &SYSINFO->d.FtlData.d.currEraseBmp[0] , sizeof(uint32_t)          * MAX_PU_GROUP      * (MAX_ERASE_DONE_CNT + 1));
    MEM_COPY(gBadDieInfo            , &SYSINFO->d.FtlData.d.badDieInfo[0]   , sizeof(BadDieInfo)                            * MAX_STREAM_NUM);
    gErrorSruThres = smErrorSruThres = SYSINFO->d.FtlData.d.errorSruThres;

    PlacementMgr_t* plmtMgr;
    uint16_t plmtID, ru;

    #if (VPINFO_ENABLE == TRUE)
    for(uint32_t plmtID = 0; plmtID < MAX_PLACEMENT_ID_CNT; plmtID++)
    {
        gPlmtMgr[plmtID].validPlInfo = (ValidPlaneInfo_t*)(gVpInfoAddr + (plmtID * MAX_DIE_NUM));
    }
    #endif
    for(uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);

        if(IS_CUR_PLMT_NEW(plmtID))
        {
            continue;
        }

        plmtMgr = &PLMTMGR(plmtID);

        Debug_Log(cLogSysInfo, cLogInfo, ("[PLMT] SRU|0x%4X S|%2d P|%4d Pu|0x%3X O|%2d\n",
            plmtMgr->paaL.ru, stream, plmtMgr->paaL.page, plmtMgr->puIdx, plmtMgr->paaL.ofst));

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        PlmtCtrl_GetRaidGroup(plmtMgr, stream);
        #endif

        if (stream == GC_STREAM_ID)
        {
            BUFIDX_OF_PLID(plmtID)  = GC_BUF_UNALLOC_IDX;
        }
    }
    // ----------------------------------------------------------
    #endif
    Buffer_PorRelease(FALSE);
    // Debug_Log(cLogSysInfo, cLogInfo, ("[PLMT] Mgr Restore Pass\n"));
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
DRAM_CODE void PlmtCtrl_GetRaidGroup(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    RaidReq_t* pRaidReq;
    uint16_t   raidDie;

    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogGetRaid_t traceLogOrderGetRaid = {0};
	#endif

    pRaidReq = Raid_PopReqHead(RAID_REQ_POOL_FREE);

    raidDie = gBadDieInfo[stream].raidDie;

    pRaidReq->ru         = plmtMgr->paaL.ru;
    pRaidReq->wlIdx      = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
    pRaidReq->sRuIdx     = plmtMgr->paaL.ru;
    #if (VPINFO_ENABLE)
    pRaidReq->fullPlane  = FALSE;
    #endif

    uint16_t checkPu;
    pRaidReq->procDie    = raidDie;
    pRaidReq->reqDoneCnt = (plmtMgr->puIdx > raidDie) ? (plmtMgr->puIdx - 1) : plmtMgr->puIdx;

    for (checkPu = plmtMgr->puIdx; checkPu < MAX_DIE_NUM; checkPu++)
    {
        if (PU_RU_NODE_ST(checkPu, pRaidReq->sRuIdx) == RU_STATE_DEFECT)
        {
            pRaidReq->reqDoneCnt++;
        }
    }
    #if (VPINFO_ENABLE == FALSE)
    ASSERT(plmtMgr->puIdx != 0);
    #endif
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Buf RB] Raid       : stream|%2d idx|%2d sru|0x%4x wl|0x%3x reqDoneCnt|%2d fCnt|%3d\n",
        stream, pRaidReq->raidGroup, pRaidReq->sRuIdx, pRaidReq->wlIdx, pRaidReq->reqDoneCnt, gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]));

    //Tracelog
    #if (BUF_TRACELOG_ENABLE == TRUE)
    traceLogOrderGetRaid.stream     = stream;
    traceLogOrderGetRaid.raidGroup  = pRaidReq->raidGroup;
    traceLogOrderGetRaid.sRuIdx     = pRaidReq->sRuIdx;
    traceLogOrderGetRaid.wlIdx      = pRaidReq->wlIdx;
    traceLogOrderGetRaid.reqDoneCnt = pRaidReq->reqDoneCnt;
    traceLogOrderGetRaid.reqFree    = gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE];
    TRACELOG_RECORD_INFO(cTrGetRaid, &traceLogOrderGetRaid, sizeof(TraceLogGetRaid_t));
    #endif

    Raid_PushReq(stream, pRaidReq);
}
#endif

void PlmtCtrl_CheckEraseCnt(void)
{
    uint32_t eraseCnt, oneShotCnt;

    eraseCnt = gEraseMgr.eraseDoneCnt;

    if (eraseCnt < MAX_ERASE_DONE_CNT)
    {
        bool doErase = TRUE;

        switch (eraseCnt)
        {
            case 0:
            {
                oneShotCnt  = gNfInfo.numDie;
                break;
            }
            case 1:
            {
                oneShotCnt  = gNfInfo.numCh;
                break;
            }
            case 2:
            {
                oneShotCnt  = 1;
                if ((gEraseMgr.maxCnt >= MAX_ERASE_JOB_CNT) && GC_CHK_ACT() == FALSE) doErase = FALSE;
                break;
            }
            default:
            {
                break;
            }
        }

        if (doErase) PlmtCtrl_ProcPreErase(oneShotCnt);
    }
}

DRAM_CODE void PlmtCtrl_ProcErrorRu(uint16_t serPu, uint16_t serRu, uint16_t sRu)
{
    uint16_t checkPu, avaPuCnt = MAX_DIE_NUM, defectCnt, decRuCnt, invalidPlCnt = gNfInfo.numPlane;
    bool     updCapSize = FALSE, defect = TRUE;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t failPlBmp = PU_RU_NODE_FAIL_PLBMP(serPu, serRu), validPlBmp = PU_RU_NODE_V_PLBMP(serPu, serRu), failPlCnt, currPlCnt, validPlCnt;

    for (uint32_t chkIdx = 0; chkIdx < gNfInfo.numPlane; chkIdx++)
    {
        if (((validPlBmp) & (BIT(chkIdx))) == 0)
        {
            if (((failPlBmp) & (BIT(chkIdx))))
            {
                failPlBmp &= ~(BIT(chkIdx));
            }
        }
    }

    if (failPlBmp == 0)
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x OriPlBmp|%1x FailPlBmp|%1x bitmap already zero\n",
                serPu, serRu, validPlBmp, PU_RU_NODE_FAIL_PLBMP(serPu, serRu)));

        PU_RU_NODE_FAIL_PLBMP(serPu, serRu) = 0;
        PU_RU_NODE_BAD(serPu, serRu)        = FALSE;
        return;
    }

    failPlCnt   = CountNumberOfOnes(failPlBmp);
    currPlCnt   = CountNumberOfOnes(validPlBmp);
    validPlBmp ^= failPlBmp;
    validPlCnt  = CountNumberOfOnes(validPlBmp);

    if (validPlCnt < MIN_PL_CNT)
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x OriPlBmp|%1x validPlCnt|%1d CurrPlBmp|%1x push to defect\n",
                serPu, serRu, PU_RU_NODE_V_PLBMP(serPu, serRu), validPlCnt, validPlBmp));

        invalidPlCnt = decRuCnt = currPlCnt;
        PU_RU_NODE_ST(serPu, serRu) = RU_STATE_DEFECT;
    }
    else
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x OriPlBmp|%1x FailPlBmp|%1x CurrPlBmp|%1x\n",
                serPu, serRu, PU_RU_NODE_V_PLBMP(serPu, serRu), failPlBmp, validPlBmp));

        invalidPlCnt    = decRuCnt = failPlCnt;
        defect          = FALSE;
    }

    if (currPlCnt == gNfInfo.numPlane)
    {
        gSRUFullPlaneCnt[sRu]--;
    }

    PU_RU_NODE_V_PLBMP(serPu, serRu)    = validPlBmp;
    PU_RU_NODE_V_PLCNT(serPu, serRu)    = validPlCnt;
    PU_RU_NODE_FAIL_PLBMP(serPu, serRu) = 0;

    ASSERT(validPlCnt <= gNfInfo.numPlane);
    ASSERT(CountNumberOfOnes(validPlBmp) == validPlCnt);
    #else
    PU_RU_NODE_ST(serPu, serRu) = RU_STATE_DEFECT;
    decRuCnt                    = invalidPlCnt;
    #endif

    TraceLogGcCommonInfo_t traceLogInfo = {0};

    if (defect)
    {
        //Tracelog

        traceLogInfo.dw[0] = serPu;
        traceLogInfo.dw[1] = serRu;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrPushBlkToDefect, &traceLogInfo, (sizeof(uint32_t) * 2));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x PUSH TO DEFECT\n",
            traceLogInfo.dw[0],
            traceLogInfo.dw[1]));

        gCapacityMgr.pRuCnt[serPu]--;
        SRU_NODE_VALID_PU_CNT(sRu)--;
        gSruValidPuCnt[sRu]--;
    }
    else
    {
        PU_RU_NODE_BAD(serPu, serRu) = FALSE;
    }

    if (gCapacityMgr.pRuCnt[serPu] < gCapacityMgr.minCnt)
    {
        gCapacityMgr.minCnt = gCapacityMgr.pRuCnt[serPu];
    }

    if (SRU_NODE_ST(sRu) != RU_STATE_DEFECT)
    {
        uint32_t fullPlCnt = 0;

        for (checkPu = 0; checkPu < MAX_DIE_NUM; checkPu++)
        {
            if (PU_RU_NODE_ST(checkPu, serRu) == RU_STATE_DEFECT)
            {
                avaPuCnt--;
            }

            if (PU_RU_NODE_V_PLCNT(checkPu, serRu) == gNfInfo.numPlane)
            {
                fullPlCnt++;
            }
        }

        smNandCapSize -= (uint64_t)invalidPlCnt * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE);
        updCapSize     = TRUE;

        if ((avaPuCnt == (MIN_AVA_PU_CNT - 1)) || (fullPlCnt < MIN_FULL_PL_RU_CNT_PER_SRU))
        {
            updCapSize     = TRUE;

            #if (VPINFO_ENABLE == TRUE)
            uint32_t chkPuCnt    = 0, raidDie, plCnt;
            bool     raidDieGet  = FALSE;

            for (uint32_t chkPu = 0; chkPu < MAX_DIE_NUM; chkPu++)
            {
                if (PU_RU_NODE_ST(chkPu, serRu) != RU_STATE_DEFECT)
                {
                    plCnt          = PU_RU_NODE_V_PLCNT(chkPu, serRu);
                    chkPuCnt++;

                    if ((raidDieGet == FALSE) && (plCnt == gNfInfo.numPlane))
                    {
                        raidDie     = chkPu;
                        raidDieGet  = TRUE;

                        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x SRU|%4x Raid Die|%3x\n", serPu, serRu, sRu, raidDie));
                        continue;
                    }

                    decRuCnt      += plCnt;
                    smNandCapSize -= (uint64_t)plCnt * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE);
                }
            }

            if (avaPuCnt != chkPuCnt)
            {
                Debug_Log(cLogMediaBuffer, cLogError, ("[PLMT] PU|%3X  RU|0x%4x SRU|%4x PU CNT MISMATCH AvaCnt|%3d ChkCnt|%3d\n", serPu, serRu, sRu, avaPuCnt, chkPuCnt));
            }
            #else
            decRuCnt      += (avaPuCnt * invalidPlCnt); //Decrease other ru count
            smNandCapSize -= (uint64_t)avaPuCnt * gNfInfo.numPlane * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE);
            // smNandCapSize -= avaPuCnt * gNfInfo.numPlane * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE);
            #endif

            RU_PopPushList(RU_STATE_DEFECT, sRu, RU_SORT_TAIL);
            PlmtCtrl_CheckGcTrigger();

            traceLogInfo.dw[0] = sRu;
            traceLogInfo.dw[1] = PU_POOL_CNT(SRU_PU_ID,RU_STATE_FREE);

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrPushSBlkToDefect, &traceLogInfo, (sizeof(uint32_t) * 2));
            #endif

            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X Push to defect FREECNT|%d\n",
                traceLogInfo.dw[0],
                traceLogInfo.dw[1]));
        }

        if (updCapSize)
        {
            uint64_t overProvision = (((smNandCapSize - smHostCapSize) * 100) / smHostCapSize), floatNum;

            traceLogInfo.dw[0] = U64_TO_U32_H(smHostCapSize);
            traceLogInfo.dw[1] = U64_TO_U32_L(smHostCapSize);
            traceLogInfo.dw[2] = U64_TO_U32_H(smNandCapSize);
            traceLogInfo.dw[3] = U64_TO_U32_L(smNandCapSize);
            traceLogInfo.dw[4] = (uint32_t)overProvision;
            floatNum           = ((((smNandCapSize - smHostCapSize) * 1000) / smHostCapSize) % 10);

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrUpdateCapSize, &traceLogInfo, (sizeof(uint32_t) * 5));
            #endif

            Debug_Log(cLogCommon, cLogInfo, ("[PLMT] HOST CAP|%x%x NAND CAP|%x%x OP|%d.%d(%%)\n",
                    traceLogInfo.dw[0], traceLogInfo.dw[1],
                    traceLogInfo.dw[2], traceLogInfo.dw[3],
                    traceLogInfo.dw[4], (uint32_t)floatNum));

            if (smNandCapSize <=  ADMIN_MODE_THRESHOLD)
            {
                // Enter Admin MODE
                if (smSrsVucInfo.operationMode != ADMIN_MODE)
                {
                    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] No enough nand cap, enter admin mode\n"));
                    #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_OVERPROVISION_EXHAUSTED, 0, 0, __FILE__, __LINE__);
                    #endif
                }
            }
        }

        #if (SUPPORT_READ_ONLY_MODE)
        smCurrOpGoodRuCnt -= decRuCnt;

        //Enter RO MODE
        if (DEVICE_AVAILABLE_SPARE == 0)
        {
            Buffer_EnterReadOnlyMode(TRUE);
        }

        traceLogInfo.dw[0] = DEVICE_AVAILABLE_SPARE;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrAvailableSpare, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogCommon, cLogInfo, ("[PLMT] AVA SPARE|%d(%%)\n", traceLogInfo.dw[0]));
        #endif
    }

    traceLogInfo.dw[0] = serPu;
    traceLogInfo.dw[1] = serRu;
    traceLogInfo.dw[2] = sRu;
    traceLogInfo.dw[3] = PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE);

    #if (BUF_TRACELOG_ENABLE)
    TRACELOG_RECORD_ERROR(cTrBlkErrorInfo, &traceLogInfo, (sizeof(uint32_t) * 4));
    #endif

    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3X  RU|0x%4x SRU|0x%4X F|%d\n",
        traceLogInfo.dw[0],
        traceLogInfo.dw[1],
        traceLogInfo.dw[2],
        traceLogInfo.dw[3]));
}

uint16_t PlmtCtrl_AllocateRU(uint16_t plmtID, uint16_t stream)
{
    PlacementMgr_t*   plmtMgr = &PLMTMGR(plmtID);
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*        pRaidReq;
    #endif

    uint32_t sRuVac = 0, eraseCnt = 0, maxEsn = smMaxEsn, plCnt = gNfInfo.numPlane, maxDieNum = MAX_DIE_NUM;
    uint32_t vac; //unit plane;
    uint32_t sRuPuId = SRU_PU_ID, sRu, ru, ofstQS, destStream, allocPu = 0;
    uint32_t pool, destPool, mode;

    pool        = RU_STATE_ERASE_DONE;
    destStream  = (stream != GC_STREAM_ID) ? stream : gGcStateInfo.stream;
    destPool    = RU_STATE_OPEN + stream;
    vac         = gNfInfo.numFrag * TLC_PAGE_NUM; // vac per plane
    ofstQS      = stream * maxDieNum;

    gEraseMgr.eraseDoneCnt--;
    sRu = RU_PopHead(pool);
    RU_PushList(destPool, sRu, RU_SORT_TAIL, cRuSortCnt4);
    SRU_NODE_STRM(sRu)  = destStream;
    #if (TCG_ENABLE)
    SRU_NODE_TCG(sRu)   = cRuTcgUnused;
    #endif

    uint32_t maxPuNum;

    MEM_COPY(&gCurrHeaderBmp[stream * MAX_PU_GROUP],
        &gCurrEraseBmp[gEraseMgr.bmpHead * MAX_PU_GROUP], sizeof(uint32_t) * MAX_PU_GROUP);
    #if (VPINFO_ENABLE == TRUE)
    MEM_COPY(gPlmtMgr[plmtID].validPlInfo,
        &gCurrEraseVpI[gEraseMgr.bmpHead * MAX_DIE_NUM] , sizeof(ValidPlaneInfo_t) * MAX_DIE_NUM);
    #endif

    maxPuNum    = CountNumberOfOnesInArray(&gCurrHeaderBmp[stream * MAX_PU_GROUP], MAX_PU_GROUP);
    sRuVac      = maxPuNum * vac * plCnt;

    if ((1 + gEraseMgr.bmpHead) == (MAX_ERASE_DONE_CNT + 1)) gEraseMgr.bmpHead = 0;
    else gEraseMgr.bmpHead++;

    ASSERT((maxPuNum - 1) == gSruValidPuCnt[sRu]);

    gBadDieInfo[stream].maxDieCnt   = (maxPuNum - 1);
    gBadDieInfo[stream].raidDie     = RAID_DIE;
    gBadDieInfo[stream].destStream  = destStream;

    while ((CHK_PU_VALID(gBadDieInfo[stream].raidDie, stream) == FALSE) || ((PU_RU_NODE_V_PLCNT(gBadDieInfo[stream].raidDie, sRu)) != MAX_PL_PER_RU))
    {
        gBadDieInfo[stream].raidDie++;
    }

    plmtMgr->puIdx = gBadDieInfo[stream].raidDie + 1;

    while (CHK_PU_VALID(plmtMgr->puIdx, stream) == FALSE)
    {
        plmtMgr->puIdx++;
    }

    gBadDieInfo[stream].p2LInfoDie = maxDieNum - 1;

    while ((CHK_PU_VALID(gBadDieInfo[stream].p2LInfoDie, stream) == FALSE) || (gBadDieInfo[stream].p2LInfoDie == gBadDieInfo[stream].raidDie))
    {
        gBadDieInfo[stream].p2LInfoDie--;
    }

    gBadDieInfo[stream].lastP2LDie = gBadDieInfo[stream].p2LInfoDie - 1;

    while ((CHK_PU_VALID(gBadDieInfo[stream].lastP2LDie, stream) == FALSE) || (gBadDieInfo[stream].lastP2LDie == gBadDieInfo[stream].raidDie))
    {
        gBadDieInfo[stream].lastP2LDie--;
    }

    gBadDieInfo[stream].firstDataDie = plmtMgr->puIdx;

    #if (VPINFO_ENABLE == TRUE)
    if (gBadDieInfo[stream].raidDie != RAID_DIE)
    {
        Debug_Log(cLogMediaBuffer, cLogDebug, ("[PLMT] SRU|0x%4X Raid Die|%3x\n", sRu, gBadDieInfo[stream].raidDie));

        plmtMgr->puIdx = 0;

        while ((CHK_PU_VALID(plmtMgr->puIdx, stream) == FALSE) || (plmtMgr->puIdx == gBadDieInfo[stream].raidDie))
        {
            plmtMgr->puIdx++;
        }

        ASSERT(gBadDieInfo[stream].p2LInfoDie != plmtMgr->puIdx);
        ASSERT(gBadDieInfo[stream].lastP2LDie != plmtMgr->puIdx);

        Debug_Log(cLogMediaBuffer, cLogDebug, ("[PLMT] SRU|0x%4X Data Start Die|%3x\n", sRu, plmtMgr->puIdx));
    }
    #endif

    gBadDieInfo[stream].firstDataDie = plmtMgr->puIdx;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    uint32_t raidDie;

    raidDie = gBadDieInfo[stream].raidDie;

    sRuVac   -= (vac * gNfInfo.numPlane);
    pRaidReq  = Raid_PopReqHead(RAID_REQ_POOL_FREE);

    pRaidReq->wlIdx      = 0;
    pRaidReq->sRuIdx     = sRu;
    pRaidReq->ru         = sRu;
    pRaidReq->procDie    = raidDie;
    pRaidReq->reqDoneCnt = (PU_NUM_PER_SPU - gBadDieInfo[stream].maxDieCnt - 1);
    #if (VPINFO_ENABLE)
    pRaidReq->fullPlane  = FALSE;
    #endif

    Raid_PushReq(stream, pRaidReq);
    #endif

    plmtMgr->paaL.page = plmtMgr->paaL.ofst = 0;

    #if (FTL_UPDATE_VAC == TRUE)
    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt = sRuVac;
    gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());

    // Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x totalCnt|%x\n", sRu, sRuVac));
    #if (VPINFO_ENABLE == TRUE)
    uint32_t p3Cnt = (maxPuNum - gSRUFullPlaneCnt[sRu]);
    sRuVac -= (p3Cnt * vac);
    #endif
    SRU_VAC(sRu) = sRuVac;
    #endif

    if (gForceStopGc == TRUE)
    {
        gForceStopGc = gGcStateInfo.forceStopGc = FALSE;

        PlmtCtrl_CheckGcTrigger();
    }

    gBufNPDMgr[plmtID].block   = sRu;
    gBufNPDMgr[plmtID].endPage = 0;

    P2L_TlcInfoInit(stream);
    return sRu;
}
//-----------------------------------------------------------------------------
/**
    Push specific ru to free pool

    @param[in]  PU
    @param[in]  RU
    @param[in]  POOL
    @param[in]  SORT
**/
//-----------------------------------------------------------------------------
uint16_t PlmtCtrl_PushRu2Free(uint16_t sRu, uint16_t serPu, uint16_t serRu, uint16_t pool, uint16_t sort)
{
    uint16_t ruPool = pool;

    if (PU_RU_NODE_BAD(serPu,serRu) == TRUE)
    {
        #if (PUSH_RU_TO_DEFECT == TRUE)
        ruPool = RU_STATE_DEFECT;
        sort   = RU_SORT_TAIL;
        #else
        PU_RU_NODE_BAD(serPu,serRu)         = FALSE;
        PU_RU_NODE_PROG_ERROR(serPu,serRu)  = FALSE;
        #endif
    }

    if (ruPool != RU_STATE_DEFECT)
    {
        PU_RU_NODE_ST(serPu, serRu) = ruPool;
    }

    if (ruPool == RU_STATE_DEFECT)
    {
        PlmtCtrl_ProcErrorRu(serPu, serRu, sRu);
    }
    return ruPool;
}

void PlmtCtrl_ProcReleaseSru(void)
{
    if (gBufferCount[cBuffReleaseSRU])
    {
        uint32_t sRu   = gBufferQueue[cBuffReleaseSRU][gBufferHead[cBuffReleaseSRU]];
        uint32_t serPu = gServeRelQPu;
        uint32_t serRu = sRu;
        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogRelSRUInfo_t TraceLogRelSRUInfo = {0};
        #endif
        ASSERT(sRu < gNfInfo.numBlockLogical);

        if (PU_RU_NODE_ST(serPu, serRu) != RU_STATE_DEFECT)
        {
            PlmtCtrl_PushRu2Free(sRu, serPu, serRu, RU_STATE_FREE, RU_SORT_EC);
        }

        if (++gServeRelQPu >= MAX_DIE_NUM)
        {
            gServeRelQPu = 0;
            Buffer_PopQueue(cBuffReleaseSRU);

            if (SRU_NODE_ST(sRu) != RU_STATE_DEFECT)
            {
                #if (BLKLIST_DEBUG == TRUE)
                if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC))
                {
                    uint16_t ruId  = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_GC);
                    uint16_t ruCnt = PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC);

                    Debug_Log(cLogFtl, cLogInfo, ("P|%2d H|0x%4x T|0x%4x C|%4d\n" , RU_STATE_GC, ruId, PU_POOL_TAIL(SRU_PU_ID, RU_STATE_GC) , ruCnt));
                    while (ruCnt--)
                    {
                        Debug_Log(cLogFtl, cLogInfo, ("0x%4x<--SRU|0x%4x-->0x%4x\n" , SRU_NODE_PREV(ruId), ruId, SRU_NODE_NEXT(ruId)));
                        ruId = SRU_NODE_NEXT(ruId);
                    }
                }

                if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_WFF))
                {
                    uint16_t ruId  = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_WFF);
                    uint16_t ruCnt = PU_POOL_CNT(SRU_PU_ID, RU_STATE_WFF);

                    Debug_Log(cLogFtl, cLogInfo, ("P|%2d H|0x%4x T|0x%4x C|%4d\n" , RU_STATE_WFF, ruId, PU_POOL_TAIL(SRU_PU_ID, RU_STATE_WFF) , ruCnt));
                    while (ruCnt--)
                    {
                        Debug_Log(cLogFtl, cLogInfo, ("0x%4x<--SRU|0x%4x-->0x%4x\n" , SRU_NODE_PREV(ruId), ruId, SRU_NODE_NEXT(ruId)));
                        ruId = SRU_NODE_NEXT(ruId);
                    }
                }
                #endif

                RU_PopPushList(RU_STATE_FREE, sRu, RU_SORT_EC);
            }

            Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4x REL A|%4d F|%4d Q\n", sRu,
                                         PU_AVAILABLE_RU_CNT(), PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE)));

            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogRelSRUInfo.sru          = sRu;
            TraceLogRelSRUInfo.RuCnt        = PU_AVAILABLE_RU_CNT();
            TraceLogRelSRUInfo.FreeRuCnt    = PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE);

            TRACELOG_RECORD_INFO(cTrReleaseSRu, &TraceLogRelSRUInfo, sizeof(TraceLogRelSRUInfo_t));
            #endif
        }
    }
}
//-----------------------------------------------------------------------------
/**
    Push specific ru to specific pool

    @param[in]  PU
    @param[in]  RU
    @param[in]  POOL
    @param[in]  SORT
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_PushRu(uint16_t ru, uint16_t pool, uint16_t sort)
{
    uint16_t serRu = ru, ruPool, sRu = ru, serPu;
    bool     waitRelease = FALSE;

    if ( (pool == RU_STATE_ERROR_HIGH) || (pool == RU_STATE_ERROR_MIDDLELOW) )
    {
        SRU_NODE_ERR_ST(serRu) = (pool == RU_STATE_ERROR_MIDDLELOW)? GC_ERROR_ML : GC_ERROR_H;
    }

    //shutdown push close after error handle push to error pool case
    if ( (pool >= RU_STATE_CLOSE) &&
         (pool < RU_STATE_GC_CANDIDATE_MID) &&
         ((SRU_NODE_ST(serRu) == RU_STATE_ERROR_HIGH) || (SRU_NODE_ST(serRu) == RU_STATE_ERROR_MIDDLELOW)) )
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("FROM ERROR TO CLOSE SRU|0x%4x\n", serRu));
        return (waitRelease);
    }

    if (pool == RU_STATE_FREE)
    {
        SRU_NODE_ERR_ST(serRu) = GC_ERROR_NON;

        if (gBufferCount[cBuffReleaseSRU] < QBUFFER_DEPTH)
        {
            Buffer_PushQueue(cBuffReleaseSRU, sRu);
            waitRelease = TRUE;
        }
        else
        {
            for (serPu = 0; serPu < MAX_DIE_NUM; serPu++)
            {
                ruPool = pool;
                if (ruPool == RU_STATE_FREE)
                {
                    serRu  = sRu;

                    if (PU_RU_NODE_ST(serPu, serRu) != RU_STATE_DEFECT)
                    {
                        ruPool = PlmtCtrl_PushRu2Free(sRu, serPu, serRu, pool, sort);
                    }
                }
            }

            if (SRU_NODE_ST(sRu) != RU_STATE_DEFECT)
            {
                RU_PopPushList(RU_STATE_FREE, sRu, sort);
            }
        }
    }
    else
    {
        RU_PopPushList(pool, sRu, sort);
    }

    return (waitRelease);
}

FioReq_t* PlmtCtrl_PopFioReq(uint32_t op, uint32_t css, uint32_t idx, uint32_t plmtID, uint32_t destStream)
{
    FioReq_t* pReq;
    uint32_t  auFmt = (destStream == BYTE_MASK)? cMediaAuFmtE2e4KBAux : gStreamAuFmt[destStream];
    #if (CHECK_VALID_STREAM)
    if (destStream!=BYTE_MASK) ASSERT(destStream < NORMAL_STREAM_COUNT);
    #endif

    pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    if(op == cReqMediaRead)
    {
        pReq->pMsgHost  = NULL;
    }
    else
    {
        pReq->plmtID    = plmtID;
    }
    pReq->reqHdr.op     = op;
    // pReq->reqHdr.cpuId  = _CPU_FUNC_;
    pReq->sq.css        = css;
    pReq->sq.flag       = 0;
    pReq->sq.paaCnt     = 0;
    #if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt  = auFmt;
    #else
    pReq->reqHdr.auFmt  = cMediaAuFmtE2e4KBAux;
    #endif
    pReq->sq.flushIdx   = idx;

    return pReq;
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
void PlmtCtrl_RaidFioFill(uint32_t raidGroup, uint16_t stream, uint32_t plmtID, FioReq_t* pReq)
{
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRaidInfo_t  TraceLogRaidInfo  = {0};
    #endif
    FioReq_t*  pParityReq;
    RaidReq_t* pHeadReq = NULL;
    uint32_t   destPage, waitPool, ru, raidDie, destStream;

    #if (VPINFO_ENABLE == TRUE)
    if (gRaidReqBuf[raidGroup].fullPlane == FALSE && pReq->sq.plCnt == gNfInfo.numPlane)
    {
        gRaidReqBuf[raidGroup].fullPlane = TRUE;
    }
    #endif
    gRaidReqBuf[raidGroup].reqDoneCnt++;
    pHeadReq = gRaidReqInfo->head[stream];

    while ((pHeadReq != NULL) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != 0))
    {
        destPage    = (pHeadReq->wlIdx * gNfInfo.numProgUnit);
        raidDie     = pHeadReq->procDie;

        if (pHeadReq->reqDoneCnt == (PU_NUM_PER_SPU - 1))
        {
            ru                        = pHeadReq->ru;
            destStream                = (stream == GC_STREAM_ID) ? SRU_NODE_STRM(ru) : stream;
            pParityReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_PARITYWRITE, 0, plmtID, destStream);
            pParityReq->reqHdr.die    = raidDie;
            #if (VPINFO_ENABLE == TRUE)
            pParityReq->sq.plCnt      = 4;
            pParityReq->sq.plBmp      = 0xF;
            #else
            pParityReq->sq.plCnt      = MAX_PL_PER_RU;
            #endif
            pParityReq->sq.paaL.all32 = ru | destPage << RU_BITS;
            pParityReq->sq.raidCmd    = RAID_CMD_PARITYOUT;
            pParityReq->sq.raidGroup  = pHeadReq->raidGroup;
            // pParityReq->sq.bufAddr    = ((uint32_t)smParityBuffer) >> 2; //smParityBuffer ???
            pParityReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr));

            //waitPool  = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pParityReq->reqHdr.die);
            //FIO_PushReq(waitPool, pParityReq);
            //FIO_PushReqHead(waitPool, pParityReq);
            Buffer_OrderFlushReq(pParityReq, stream);
            Raid_PopReqHead(stream);
            // #if (BUF_TRACELOG_ENABLE == TRUE)
            // TraceLogRaidInfo.raidCmd     =  pParityReq->sq.raidCmd;
            // TraceLogRaidInfo.raidGroup   =  pParityReq->sq.raidGroup;
            // TraceLogRaidInfo.raidDie     =  pParityReq->reqHdr.die;
            // TraceLogRaidInfo.ru          =  ru;
            // TRACELOG_RECORD_INFO(cTrRaid, &TraceLogRaidInfo, sizeof(TraceLogRaidInfo_t));
            // #endif
        }
        else
        {
            break;
        }
        pHeadReq = gRaidReqInfo->head[stream];
    }
}

void PlmtCtrl_SporRaidFullChk(void)
{
    FioReq_t*  pParityReq;
    RaidReq_t* pRaidReq = NULL;
    RaidReq_t* pHeadReq = NULL;
    uint32_t   destPage, waitPool, ru, raidDie, destStream, stream, plmtID;

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
        pHeadReq = gRaidReqInfo->head[stream];

        while ((pHeadReq != NULL))
        {
            destPage    = (pHeadReq->wlIdx * gNfInfo.numProgUnit);
            raidDie     = pHeadReq->procDie;

            if (pHeadReq->reqDoneCnt == (PU_NUM_PER_SPU - 1))
            {
                while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
                {
                    PlmtCtrl_ProcMediaDone();
                }
                ru                        = pHeadReq->ru;
                destStream                = (stream == GC_STREAM_ID) ? SRU_NODE_STRM(ru) : stream;
                pParityReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_PARITYWRITE, 0, plmtID, destStream);
                pParityReq->reqHdr.die    = raidDie;
                #if (VPINFO_ENABLE == TRUE)
                pParityReq->sq.plCnt      = 4;
                pParityReq->sq.plBmp      = 0xF;
                #else
                pParityReq->sq.plCnt      = MAX_PL_PER_RU;
                #endif
                pParityReq->sq.paaL.all32 = ru | destPage << RU_BITS;
                pParityReq->sq.raidCmd    = RAID_CMD_PARITYOUT;
                pParityReq->sq.raidGroup  = pHeadReq->raidGroup;
                pParityReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr));

                Buffer_OrderFlushReq(pParityReq, stream);
                Raid_PopReqHead(stream);
                Debug_Log(cLogSpor, cLogInfo, ("[RAID] Flush Parity|%d\n", pHeadReq->raidGroup));
            }
            else
            {
                break;
            }
            pHeadReq = gRaidReqInfo->head[stream];
        }

        // check all not full
        pRaidReq = gRaidReqInfo->head[stream];
        while (pRaidReq != NULL)
        {
            ASSERT(pRaidReq->reqDoneCnt != (PU_NUM_PER_SPU - 1));
            pRaidReq = pRaidReq->next;
        }
    }
}
#endif

DRAM_CODE void PlmtCtrl_ProcWriteError(FioReq_t* pReq)
{
    FtlFragPba4B_t* pbaBuf;
    BuffEntry_t     entry;
    uint32_t        buffIdx =  (uint16_t)BUFADD_TO_IDX(pReq->sq.bufAddr << 2);//((pReq->sq.bufAddr << 2) - (uint64_t)gWBufferStartAddr) / WBUFFER_ENTRY_SIZE;
    uint16_t        puId, ru, stream  = pReq->plmtID - (pReq->plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM;

    ru   = pReq->sq.paaL.ru;

    PU_RU_NODE_BAD(pReq->reqHdr.die, ru) = TRUE;
    SRU_NODE_ERR_ST(ru) = GC_ERROR_H;

    Debug_Log(cLogMediaFtlLut, cLogError, ("[PLMT] SRU|0x%4X DIE|%3x RU|0x%4x page|%3x write error\n",
        ru, pReq->reqHdr.die, ru, pReq->sq.paaL.page));

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if (pReq->sq.raidCmd == RAID_CMD_XOR)
    #endif
    {
        if (pReq->cmdIdx != U16_MAX)
        {
            MsgRW_t* pFlushMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(gCmdID2MsgID[pReq->cmdIdx]);
            ASSERT(pFlushMsg->xferEntry.opCode == cBufferOpFlush);
            pFlushMsg->fh.flushdone++;
            Debug_Log(cLogHostFlush, cLogInfo, ("[F] Buffer flush done cmdID|%d.\n", pFlushMsg->xferEntry.hostCmdId));
        }

        MEM_SET((void*)&gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT], 0xFF, sizeof(uint32_t) * CACHE_FLUSH_ONE_DIE_CNT);

        gBuffEntry[buffIdx].sts = BUF_STS_FLUSHDONE;
        entry                   = gBuffEntry[buffIdx];

        if (BUF_CHK_RCNT_X(entry, buffIdx))
        {
            Buffer_Delete(buffIdx);
            // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, stream, pReq->plmtID, pReq);
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    else
    {
        // #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        // PlmtCtrl_PushRaidReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pReq->sq.raidGroup]);
        // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        // #endif
        ASSERT(0);
    }
    #endif
}

void PlmtCtrl_ProcWriteCmplt(FioReq_t* pReq)
{
    PlacementMgr_t* plmtMgr  = &PLMTMGR(pReq->plmtID);
    uint32_t        stream   = pReq->plmtID - (pReq->plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM;
    uint32_t        servPu, buffIdx  = (uint16_t)BUFADD_TO_IDX(pReq->sq.bufAddr << 2);
    BuffEntry_t     entry;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (pReq->sq.raidCmd == RAID_CMD_XOR)
    #endif
    {
        if (pReq->cmdIdx != U16_MAX)
        {
            MsgRW_t* pFlushMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(gCmdID2MsgID[pReq->cmdIdx]);
            ASSERT(pFlushMsg->xferEntry.opCode == cBufferOpFlush);
            pFlushMsg->fh.flushdone++;
            Debug_Log(cLogHostFlush, cLogInfo, ("[F] Buffer flush done cmdID|%d.\n", pFlushMsg->xferEntry.hostCmdId));
        }
        // D_PRINTF("[W] FFFFlush Done BuffIdx|%d\n", buffIdx);
        MEM_SET((void*)&gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT], 0xFF, sizeof(uint32_t) * CACHE_FLUSH_ONE_DIE_CNT);

        gBuffEntry[buffIdx].sts = BUF_STS_FLUSHDONE;
        entry                   = gBuffEntry[buffIdx];

        if (BUF_CHK_RCNT_X(entry, buffIdx))
        {
            Buffer_Delete(buffIdx);
            // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, stream, pReq->plmtID, pReq);
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    else
    {
        // #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        // PlmtCtrl_PushRaidReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pReq->sq.raidGroup]);
        // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        // #endif
        ASSERT(0);
    }
    #endif
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
void PlmtCtrl_ProcParityCmplt(FioReq_t* pReq)
{
    uint32_t sRu = pReq->sq.paaL.ru;

    if (pReq->sq.raidCmd == RAID_CMD_PARITYOUT)
    {
        #if (TEST_GCW_FAIL == TRUE)
        static   bool test = FALSE;
        uint16_t servPu = (pReq->plmtID / MAX_STREAM_NUM);
        uint8_t  stream = (pReq->plmtID - servPu * MAX_STREAM_NUM);

        if (stream == GC_STREAM_ID)
        {
            uint32_t testPara       = RANDOM(gNfInfo.numWl * 15);
            bool     triggerError   = FALSE;

            if (testPara == 7)
            {
                triggerError = TRUE;
            }

            if ((triggerError) && (test == FALSE))
            {
                test = TRUE;
                PlmtCtrl_ProcParityError(pReq);

                PU_RU_NODE_PROG_ERROR(pReq->reqHdr.die, pReq->sq.paaL.ru) = TRUE;

                uint16_t sRu = pReq->sq.paaL.ru;

                SRU_NODE_PROG_ERROR(sRu) = TRUE; //For open sRu use
                return;
            }

            if (test) test = FALSE;
        }
        #endif

        if (pReq->sq.paaL.page == ((gNfInfo.numWl - 1) * gNfInfo.numProgUnit))
        {
            if (SRU_VAC(sRu))
            {
                uint32_t errorState = SRU_NODE_ERR_ST(sRu);

                if ((errorState == GC_ERROR_H) || (errorState == GC_ERROR_ML))
                {
                    uint32_t pool = SRU_NODE_ST(sRu);

                    if (((pool >= RU_STATE_OPEN) && (pool < RU_STATE_GC)) || (pool == RU_STATE_WFAIL))
                    {
                        PlmtCtrl_PushRu(sRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
                    }

                    PlmtCtrl_CheckGcTrigger();
                }
                else
                {
                    PlmtCtrl_PushRu(sRu, (RU_STATE_CLOSE + SRU_NODE_STRM(sRu)), RU_SORT_TAIL);
                }
            }
            else
            {
                uint16_t pu = (pReq->plmtID / MAX_STREAM_NUM);
                uint8_t  st = (pReq->plmtID - pu * MAX_STREAM_NUM);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[PLMT] SRU|0x%4X ST|%3x POOL|%03x ZERO VAC\n", sRu, st, SRU_NODE_ST(sRu)));
            }
        }

        Raid_PushReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pReq->sq.raidGroup]);
    }
    else
    {
        ASSERT(0);
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void PlmtCtrl_ProcParityError(FioReq_t* pReq)
{
    PU_RU_NODE_BAD(pReq->reqHdr.die, pReq->sq.paaL.ru)    = TRUE;
    SRU_NODE_ERR_ST(pReq->sq.paaL.ru) = GC_ERROR_H;

    Debug_Log(cLogMediaFtlLut, cLogError, ("[PLMT] SRU|0x%4X DIE|%3x RU|0x%4x page|%3x parity write error\n",
        pReq->sq.paaL.ru, pReq->reqHdr.die, pReq->sq.paaL.ru, pReq->sq.paaL.page));

    //Tracelog
    TraceLogGcCommonInfo_t traceLogInfo = {0};

    traceLogInfo.dw[0] = pReq->sq.paaL.ru;
    traceLogInfo.dw[1] = pReq->reqHdr.die;
    traceLogInfo.dw[2] = pReq->sq.paaL.ru;
    traceLogInfo.dw[3] = pReq->sq.paaL.page;

    #if (BUF_TRACELOG_ENABLE)
    TRACELOG_RECORD_ERROR(cTrParityProgError, &traceLogInfo, (sizeof(uint32_t) * 4));
    #endif

    if (pReq->sq.raidCmd == RAID_CMD_PARITYOUT)
    {
        uint16_t sRu    = pReq->sq.paaL.ru;
        uint16_t servPu = (pReq->plmtID / MAX_STREAM_NUM);
        uint8_t  stream = (pReq->plmtID - servPu * MAX_STREAM_NUM);

        if (pReq->sq.paaL.page == ((gNfInfo.numWl - 1) * gNfInfo.numProgUnit))
        {
            if (SRU_VAC(sRu))
            {
                uint16_t pool = SRU_NODE_ST(sRu);

                if (((pool >= RU_STATE_OPEN) && (pool < RU_STATE_GC)) || (pool == RU_STATE_WFAIL))
                {
                    PlmtCtrl_PushRu(sRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
                }

                PlmtCtrl_CheckGcTrigger();
            }
            else
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[PLMT] SRU|0x%4X ST|%3x POOL|%03x ZERO VAC\n", sRu, stream, SRU_NODE_ST(sRu)));
            }
        }

        if (stream == GC_STREAM_ID)
        {
            GC_ProcWriteError(pReq);
        }

        Raid_PushReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pReq->sq.raidGroup]);
    }
    else
    {
        ASSERT(0);
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void PlmtCtrl_ProcRaidRecovery(FioReq_t* pReq)
{
    pReq->sq.readRaidGroup = BYTE_MASK;

    #if (GC_DEBUG_MSG == TRUE)
    if (pReq->sq.css == BUFF2BE_GCREAD)
    {
        uint16_t        destPu, bufIdx = pReq->sq.gcBufIdx, acrIdx;
        uint8_t         ofst, count = pReq->sq.paaCnt, stream;

        ofst    = pReq->reqHdr.sqId;
        acrIdx  = gGcBufInfo[bufIdx].acrIdx;
        destPu  = gGcBufInfo[bufIdx].progPu;
        stream  = GC_STREAM_ID;

        AcrOldPba*      pOldPbaBuf  = NULL;
        pOldPbaBuf  = ACR_GET_OLD_PTR(acrIdx);

        while (count--)
        {
            Debug_Log(cLogGc, cLogInfo, ("[ACR ] PU|%3x ACR|%d Old PU|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d LAA|%x @@\n",
                            destPu,
                            acrIdx,
                            pReq->reqHdr.die,
                            pOldPbaBuf[ofst].oldPba.b.block,
                            pOldPbaBuf[ofst].oldPba.b.wl,
                            pOldPbaBuf[ofst].oldPba.b.pageType,
                            pOldPbaBuf[ofst].oldPba.b.plane,
                            pOldPbaBuf[ofst].oldPba.b.clst,
                            pOldPbaBuf[ofst].laa));

            ofst++;
        }
    }
    #endif

    FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pReq);
    return;
}

DRAM_CODE void PlmtCtrl_ProcIssueRaidRecovery(FioReq_t* pReq)
{
    RaidReq_t*      pRaidReq;
    FioReq_t*       pXorReq;
    FtlFragPba4B_t  pba;
    uint32_t        raidGroup, die, xorXferBuf;
    uint32_t        cmdId      = pReq->reqHdr.rid;
    uint32_t        dieErr     = pReq->reqHdr.die;
    uint32_t        pbaXor     = pReq->sq.paaAddr;
    uint32_t        sru        = ((FtlFragPba4B_t*)&pbaXor)->b.block, stream;
    uint16_t        ru;
    uint8_t         cnt        = pReq->sq.paaCnt;

    if (pReq->sq.readRaidGroup == BYTE_MASK)
    {
        if (!(gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]))
        {
            return;
        }

        if (pReq->sq.css == BUFF2BE_RMWREAD)
        {
            if (RMWrite_CheckOpenWL(pReq))
            {
                return;
            }
        }

        pRaidReq                = Raid_PopReqHead(RAID_REQ_POOL_FREE);
        pRaidReq->reqDoneCnt    = 0;
        pRaidReq->raidErr       = FALSE;
        pRaidReq->procDie       = 0;
        pRaidReq->xorReqCnt     = 0;
        #if (VPINFO_ENABLE)
        pRaidReq->fullPlane  = FALSE;
        #endif

        uint16_t chkPu, chkRu, validPuCnt = 0;

        for (chkPu = 0; chkPu < MAX_DIE_NUM; chkPu++)
        {
            chkRu = sru;
            if (PU_RU_NODE_ST(chkPu, chkRu) != RU_STATE_DEFECT)
            {
                validPuCnt++;
            }
        }
        pRaidReq->xorMaxCnt     = validPuCnt - 1;

        pReq->sq.readRaidGroup  = pRaidReq->raidGroup;
        MEM_CLR((void *)GET_RAID_XOR_XFER_BUFF(pRaidReq->raidGroup), gNfInfo.sizeFullPage);

        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = sru;
        traceLogInfo.dw[1] = pReq->sq.readRaidGroup;
        traceLogInfo.dw[2] = pReq->sq.css;
        traceLogInfo.dw[3] = pRaidReq->xorMaxCnt;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrRaidRecoveryStart, &traceLogInfo, (sizeof(uint32_t) * 4));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[BUFF] SRU|0x%4X WL|%X raid recovery start  Group|%3d Css|%2d reqCnt|%3d\n", sru, ((FtlFragPba4B_t*)&pbaXor)->b.wl, pReq->sq.readRaidGroup, pReq->sq.css, pRaidReq->xorMaxCnt));

        #if (P2L_AUX_ERROR_FW_XOR == TRUE)
        if(pReq->sq.css == BUFF2BE_GCAUXREAD)
        {
            MEM_CLR(gAuxRaidErrorChkBuf         , ALIGN_CEIL(sizeof(Aux_t)              * gNfInfo.numFrag                                       , 8));
        }
        #endif
    }

    raidGroup   = pReq->sq.readRaidGroup;
    pRaidReq    = (RaidReq_t*)&gRaidReqBuf[raidGroup];
    die         = pRaidReq->procDie;

    while (pRaidReq->xorReqCnt != pRaidReq->xorMaxCnt)
    {
        #if (VPINFO_ENABLE == TRUE)
        uint32_t        plane      = ((FtlFragPba4B_t*)&pbaXor)->b.plane;
        uint32_t        pageType   = ((FtlFragPba4B_t*)&pbaXor)->b.pageType;
        uint32_t        oriVpInfo  = PU_RU_NODE_V_PLINFO(dieErr, sru), oriVpCnt = VPINFO_TO_PL_CNT(oriVpInfo), oriVpBmp = VPINFO_TO_PL_BMP(oriVpInfo);
        uint32_t        failIdx;
        #endif

        if (die != dieErr)
        {
            pba.all32   = pbaXor;
            ru          = sru;
            pba.b.block = ru;
            pba.b.lun   = DIE_TO_LN(die);
            pba.b.ce    = DIE_TO_CE(die);
            pba.b.ch    = DIE_TO_CH(die);

            if (PU_RU_NODE_ST(die, ru) != RU_STATE_DEFECT)
            {
                xorXferBuf  = GET_RAID_XOR_XFER_BUFF(raidGroup);
                stream      = SRU_NODE_STRM(sru);

                #if (VPINFO_ENABLE == TRUE)
                uint32_t vpInfo = PU_RU_NODE_V_PLINFO(die, ru), vpCnt = VPINFO_TO_PL_CNT(vpInfo), vpBmp = VPINFO_TO_PL_BMP(vpInfo), maxPlane = gNfInfo.numPlane, maxIdx, badPlane = 0xFF;

                if (oriVpCnt != maxPlane) badPlane = GET_FIRST_ACT_BIT_FROM_BMP(((~oriVpBmp) & (BIT(maxPlane) - 1)));

                failIdx     = oriVpCnt * pageType + ((plane > badPlane) ? (plane - 1) : (plane));
                maxIdx      = gNfInfo.numProgUnit * vpCnt - 1;

                if (failIdx > maxIdx)
                {
                    pRaidReq->xorReqCnt++;
                    pRaidReq->reqDoneCnt++;
                    die++;
                    continue;
                }

                pageType        = failIdx / vpCnt;

                if (vpCnt == maxPlane)
                {
                    plane       = failIdx % vpCnt;
                }
                else
                {
                    badPlane    = GET_FIRST_ACT_BIT_FROM_BMP(((~vpBmp) & (BIT(maxPlane) - 1)));
                    failIdx    -= pageType * vpCnt;
                    plane       = (failIdx >= badPlane) ? (failIdx + 1) : (failIdx);
                }

                pba.b.plane     = plane;
                pba.b.pageType  = pageType;

                Debug_Log(cLogGc, cLogDebug, ("[BUFF] DIE|%3x PT|%d PL|%d BMP|%1x CNT|%1d\n" , die, pageType, plane, vpBmp, vpCnt));
                #endif

                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0 || (gXorCnt >= 1)) break;

                pXorReq     = (FioReq_t*)Raid_XOR_XFER((uint32_t*)pReq, BUFF2BE_RAIDXOR, pba.all32, die, raidGroup, cmdId, cnt, (uint32_t)xorXferBuf, FALSE, stream);
                pRaidReq->xorReqCnt++;
                FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die), pXorReq);
                gXorCnt++;

                if (gP2LErrorHandling == TRUE)
                {
                    gP2LRecovCurrDie = die;
                }
            }
        }

        die++;
    }

    pRaidReq->procDie = die;
}

DRAM_CODE void PlmtCtrl_ProcReqDoneXor(FioReq_t* pReq)
{
    #if (TEST_GCR_FAIL)
    // test xor error flow only by error injection from media !!!!!
    #endif

    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];
    FioReq_t*  pParityReq;
    uint32_t   die, raidBuf;
    FioReq_t   localReq;
    uint16_t   reqDoneCnt;
    bool       isSpor = FALSE;

    MEM_COPY(&localReq, pReq,sizeof(FioReq_t));
    FioReq_t* pErrReq = (FioReq_t*)(&localReq)->pMsgHost;
    uint32_t errorCss = pErrReq->sq.css;

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

    if (errorCss == BUFF2BE_SPOR_R)
    {
        if (gPlpStateInfo.plpLastRaidWl == ((Paa_t)pErrReq->sq.paaAddr).b.page)
        {
            uint32_t dieStart;
            uint16_t badBlkBmp = 0;
            uint16_t  lastDie   = 0;

            dieStart   = MINISRU_GET_FIRST_DIE(pErrReq->reqHdr.die); // MiniSru 32 die
            lastDie    = gRaidRecoverDieIssueMax[pReq->sq.raidGroup] - dieStart;
            badBlkBmp  = ~(gSlcBadBlk[gPlpStateInfo.miniSru].bmp);
            badBlkBmp &= (BIT(lastDie) - 1);
            reqDoneCnt = CountNumberOfOnes((uint32_t)badBlkBmp) - 1;
            D_PRINTF("[SPOR] BUFF reqDoneCnt|%d die|%d GP|%d.%d BMP|%x Cnt|%01x\n", pRaidReq->reqDoneCnt, pReq->reqHdr.die, pReq->sq.raidGroup, pRaidReq->raidGroup, badBlkBmp, reqDoneCnt);
        }
        else
        {
            reqDoneCnt = (gSlcBadBlk[gPlpStateInfo.miniSru].remainCnt);
        }
        isSpor = TRUE;
    }
    else if (errorCss == BUFF2BE_SLOG_R)
    {
        reqDoneCnt = (gSlcBadBlk[gPlpStateInfo.miniSru].remainCnt);
        isSpor = TRUE;
    }
    else
    {
        reqDoneCnt = pRaidReq->xorMaxCnt;
    }
    #if (P2L_AUX_ERROR_FW_XOR == TRUE)
    if(errorCss == BUFF2BE_GCAUXREAD)
    {
        PlmtCtrl_AuxFwRecovery(pReq , pErrReq->sq.paaCnt);
    }
    #endif
    if (++pRaidReq->reqDoneCnt == reqDoneCnt)
    {
        die         = pErrReq->reqHdr.die;
        raidBuf     = GET_RAID_READ_BUFF((&localReq)->sq.raidGroup);
        pParityReq  = (FioReq_t*)Raid_ParityOut(&localReq, (uint32_t)raidBuf, BUFF2BE_RAIDDATAOUT, die, 0, isSpor, TRUE);

        if ((errorCss == BUFF2BE_GCREAD) || (errorCss == BUFF2BE_P2LREAD) || (errorCss == BUFF2BE_GCAUXREAD))
        {
            gGcStatistic.rsCorrectionReqCnt += pErrReq->sq.paaCnt;
        }

        pParityReq->reqHdr.auFmt = (&localReq)->reqHdr.auFmt;

        if ((errorCss == BUFF2BE_SPOR_R) || (errorCss == BUFF2BE_SLOG_R))
        {
            pParityReq->stream = (&localReq)->stream;
            D_PRINTF("Push SPOR RAID Recovery PO Die|%x.%d ST|%d\n", die, (&localReq)->sq.raidGroup, pParityReq->stream);
            FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
        }
        else
        {
            FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die), pParityReq);
        }
    }
    else if ((errorCss != BUFF2BE_SPOR_R) && (errorCss != BUFF2BE_SLOG_R))
    {
        gXorCnt--;
    }

    if (errorCss == BUFF2BE_SPOR_R)
    {
        gPlpRaidIssue--;
    }
}

DRAM_CODE void PlmtCtrl_ProcReqDoneDataOut(FioReq_t* pReq)
{
    if (pReq->sq.readRaidGroup == (BYTE_MASK - 1))
    {
        pReq->sq.readRaidGroup = 0;
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FioReq_t*  pErrReq  = (FioReq_t*)pReq->pMsgHost;
        RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];
        uint64_t   readbuf, raidbuf, oldBufAdr, newBufAdr;
        uint32_t   pbaXor   = pErrReq->sq.paaAddr, sru;
        uint32_t   offset, copySize, cacheSize, errorCss = pErrReq->sq.css, stream;

        if ((errorCss != BUFF2BE_SPOR_R) && (errorCss != BUFF2BE_SLOG_R))
        {
            sru         = ((FtlFragPba4B_t*)&pbaXor)->b.block;
            stream      = SRU_NODE_STRM(sru);
            #if (CHECK_VALID_STREAM)
            ASSERT(stream < NORMAL_STREAM_COUNT);
            #endif
            cacheSize   = gStreamSsdSize[stream];
            gXorCnt--;
        }
        else
        {
            if (pReq->stream != BYTE_MASK)
            {
                if (pReq->stream == GC_STREAM_ID_CLOSE)
                {
                    #if (CHECK_VALID_STREAM)
                    ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                    #endif
                    cacheSize = gStreamSsdSize[gGcCloseRuStream];
                }
                else
                {
                    #if (CHECK_VALID_STREAM)
                    if (pReq->stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                    else {ASSERT(pReq->stream < NORMAL_STREAM_COUNT);}
                    #endif
                    cacheSize = (pReq->stream == GC_STREAM_ID) ? gStreamSsdSize[gGcOpenRuStream] : gStreamSsdSize[pReq->stream];
                }

            }
            else
            {
                cacheSize = ADU_SIZE;
            }
        }

        // reset readRaidGroup
        pErrReq->sq.readRaidGroup  = BYTE_MASK;

        raidbuf  = (pReq->sq.bufAddr << SSD_ADDR_SHIFT);
        readbuf  = (errorCss == BUFF2BE_GCAUXREAD)? (pErrReq->sq.auxAddr) : (pErrReq->sq.bufAddr << SSD_ADDR_SHIFT);
        offset   = (errorCss == BUFF2BE_GCAUXREAD)? (0)                   : (sizeof(Aux_t));
        copySize = (errorCss == BUFF2BE_GCAUXREAD)? (sizeof(Aux_t))       : (cacheSize);

        if ((errorCss != BUFF2BE_SPOR_R) && (errorCss != BUFF2BE_SLOG_R))
        {
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = sru;
            traceLogInfo.dw[1] = pReq->sq.raidGroup;
            traceLogInfo.dw[2] = pErrReq->sq.css;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrRaidRecoveryEnd, &traceLogInfo, (sizeof(uint32_t) * 3));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[BUFF] SRU|0x%4X WL|%X raid recovery finish Group|%3d Css|%2d\n", sru, ((FtlFragPba4B_t*)&pbaXor)->b.wl, pReq->sq.raidGroup, pErrReq->sq.css));
        }

        #if (PLP_TEST_READ_FAIL)
        uint32_t size    = pErrReq->sq.paaCnt * cacheSize;
        uint8_t  plane   = ((Paa_t)(pErrReq->sq.paaAddr)).b.plane;
        uint32_t bufAddr = ((uint32_t)gPlpRaidTestBuf) + (pReq->sq.raidGroup * gNfInfo.numProgUnit * gNfInfo.sizeFullPage * NAND_PLANES) + (plane * gNfInfo.numProgUnit * gNfInfo.sizeFullPage);

        FTL_CopyBuffer(bufAddr, (pErrReq->sq.bufAddr << SSD_ADDR_SHIFT), size);
        // MEM_COPY((void*)bufAddr, (void*)(pErrReq->sq.bufAddr << SSD_ADDR_SHIFT), size);
        Debug_Log(cLogData, cLogError, ("[SPOR] size|%4d Recover test\n", size));
        #endif

        for (uint8_t idx = 0; idx < pErrReq->sq.paaCnt; idx++)
        {
            oldBufAdr = (raidbuf + (idx * (cacheSize + sizeof(Aux_t))) + offset);
            newBufAdr = (readbuf + (idx * copySize));
            if (errorCss == BUFF2BE_GCAUXREAD)
            {
                uint32_t auxRaidBuf = (GET_RAID_READ_BUFF(pReq->sq.raidGroup)) + ((idx * (cacheSize + sizeof(Aux_t))) + offset);
                Aux_t* pAuxBuffer   = (Aux_t*)(readbuf + (idx * copySize));

                MEM_COPY((Aux_t*)pAuxBuffer , (Aux_t*)auxRaidBuf , copySize);

                Debug_Log(cLogData, cLogError, ("[RECV][AUX ]laa %8X nsId %4d %8X\n", pAuxBuffer[0].wr.laa , pAuxBuffer[0].wr.nsId ,auxRaidBuf));

                #if (P2L_AUX_ERROR_FW_XOR)
                if(((uint32_t*)pAuxBuffer)[0] != gAuxRaidErrorChkBuf[idx * P2L_AUX_SIZE_PER_4B])
                {
                    MEM_COPY((Aux_t*)pAuxBuffer , (Aux_t*)&gAuxRaidErrorChkBuf[idx * P2L_AUX_SIZE_PER_4B] , copySize);
                    Debug_Log(cLogData, cLogError, ("[RECV][AUX ][FW_FIX]!!laa %8X nsId %4d %8X\n", pAuxBuffer[0].wr.laa , pAuxBuffer[0].wr.nsId ,auxRaidBuf));
                }
                #endif
                if(pAuxBuffer[0].wr.nsId > 16 && pAuxBuffer[0].wr.laa < FTL_UNC_MIN) ASSERT(0);
            }
            else
            {
                FTL_CopyBuffer(newBufAdr, oldBufAdr, copySize);
            }
        }

        Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);

        #if (PLP_TEST_READ_FAIL)
        bool cmpFail = FALSE;
        for (uint8_t idx = 0; idx < pErrReq->sq.paaCnt; idx++)
        {
            oldBufAdr = raidbuf + (idx * (cacheSize + sizeof(Aux_t))) + offset;
            newBufAdr = bufAddr + (idx * copySize);
            if (MEM_CMP((void*)newBufAdr, (void*)oldBufAdr, (cacheSize))) cmpFail = TRUE;
        }

        if (cmpFail)
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[RAID] Data Out Fail size%d.%d GP|%d Addr|%x.%x\n",
            pErrReq->sq.paaCnt, cacheSize, pReq->sq.raidGroup, (uint32_t)readbuf, (uint32_t)bufAddr));
            for (uint32_t idx = 0; idx < 4096/16; idx++)
            {
                Debug_DumpMemU32(((uint32_t)readbuf + (16 * idx)), 16);
            }
            D_PRINTF("\n");
            for (uint32_t idx = 0; idx < 4096/16; idx++)
            {
                Debug_DumpMemU32(((uint32_t)bufAddr + (16 * idx)), 16);
            }
        }
        else
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[RAID] Data Out Sucess size%d.%d\n", pErrReq->sq.paaCnt, cacheSize));
        }
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

        if (gP2LErrorHandling == FALSE)
        {
            if(pErrReq->sq.css != BUFF2BE_SLOG_R)
            {
                if (pErrReq->sq.css != BUFF2BE_SPOR_R) FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
                else FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
                gBufferReqDoneFT[pErrReq->sq.css](pErrReq);
            }
        }
        if (pErrReq->sq.css == BUFF2BE_SPOR_R)
        {
            gPlpRaidIssue--;
        }
    }
}

DRAM_CODE void PlmtCtrl_ProcReqErrXor(FioReq_t* pReq)
{
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRaidErrInfo_t  TraceLogRaidErrInfo  = {0};
    #endif
    RaidReq_t* pRaidReq;
    uint32_t   pbaXor;
    uint16_t   ru, pu;
    pbaXor   = pReq->sq.paaAddr;
    pu       = pReq->reqHdr.die;
    ru       = (((FtlFragPba4B_t*)&pbaXor)->b.block);
    pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];
    // gXorCnt--;

    TraceLogGcCommonInfo_t traceLogInfo = {0};

    traceLogInfo.dw[0] = pReq->sq.cmdIdx;
    traceLogInfo.dw[1] = pReq->sq.raidGroup;
    traceLogInfo.dw[2] = pReq->reqHdr.die;
    traceLogInfo.dw[3] = (pRaidReq->reqDoneCnt + 1);

    #if (BUF_TRACELOG_ENABLE)
    TRACELOG_RECORD_ERROR(cTrRaidRecoveryErrorXor, &traceLogInfo, (sizeof(uint32_t) * 4));
    #endif

    Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID] XOR Err CID:%3d GetXOR -Group[%3d] Die[%3d] reqDone[%3d]\n",
         pReq->sq.cmdIdx, pReq->sq.raidGroup, pReq->reqHdr.die, (pRaidReq->reqDoneCnt + 1)));

    pRaidReq->raidErr      = TRUE;

    FioReq_t* pErrReq = (FioReq_t*)pReq->pMsgHost;
    pErrReq->sq.readRaidGroup  = BYTE_MASK;

    if ((PU_RU_NODE_BAD(pu, ru) == TRUE) || (!(pReq->reqHdr.status & FIO_S_BLANK_ERR))) // origin write error or current read unc
    {
        if ((pErrReq->sq.css == BUFF2BE_GCAUXREAD) && (pErrReq->reqHdr.status & FIO_S_BLANK_ERR)) // p2l aux read blank error
        {
            pErrReq->reqHdr.status = FIO_S_OVER_LMT;
        }
    }

    if (!(pReq->reqHdr.status & FIO_S_BLANK_ERR))
    {
        PU_RU_NODE_BAD(pu, ru) = TRUE;
    }

    if ((pErrReq->sq.css != BUFF2BE_SPOR_R) && (pErrReq->sq.css != BUFF2BE_SLOG_R)) gXorCnt--;

    if ((pErrReq->sq.css == BUFF2BE_GCREAD) || (pErrReq->sq.css == BUFF2BE_P2LREAD) || (pErrReq->sq.css == BUFF2BE_GCAUXREAD))
    {
        gGcStatistic.rsCorrectionFailCnt += pErrReq->sq.paaCnt;
    }

    Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);
    if (gP2LErrorHandling == FALSE)
    {
        if (pErrReq->sq.css == BUFF2BE_SPOR_R)
        {
            FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
        }
        else
        {
            FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
        }

        gBufferReqErrorFT[pErrReq->sq.css](pErrReq);
    }
    if (pErrReq->sq.css == BUFF2BE_SPOR_R)
    {
        gPlpRaidIssue--;
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRaidErrInfo.cmdIdx     = pReq->sq.cmdIdx;
    TraceLogRaidErrInfo.raidGroup  = pReq->sq.raidGroup;
    TraceLogRaidErrInfo.css        = pErrReq->sq.css;
    TraceLogRaidErrInfo.reqDoneCnt = pRaidReq->reqDoneCnt;
    TraceLogRaidErrInfo.pu         = pu;
    TraceLogRaidErrInfo.ru         = ru;
    TRACELOG_RECORD_ERROR(cTrRaidError, &TraceLogRaidErrInfo, sizeof(TraceLogRaidErrInfo_t));
    #endif

    #if (CO_SUPPORT_SMART_ADD)
    graidRecoveryGCFailCnt++;
    #endif
}

DRAM_CODE void PlmtCtrl_ProcReqErrDataOut(FioReq_t* pReq)
{
    if (pReq->sq.readRaidGroup == (BYTE_MASK - 1))
    {
        pReq->sq.readRaidGroup = 0;
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        RaidReq_t* pRaidReq;
        FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;
        uint32_t   pbaXor;
        uint16_t   ru, pu;
        pbaXor   = pReq->sq.paaAddr;
        pu       = pReq->reqHdr.die;
        ru       = (((FtlFragPba4B_t*)&pbaXor)->b.block);
        pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];

        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = pReq->sq.cmdIdx;
        traceLogInfo.dw[1] = pReq->sq.raidGroup;
        traceLogInfo.dw[2] = pReq->reqHdr.die;
        traceLogInfo.dw[3] = (pRaidReq->reqDoneCnt + 1);

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrRaidRecoveryErrorDataOut, &traceLogInfo, (sizeof(uint32_t) * 4));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID] Error DataOut CID:%3d GetXOR -Group[%3d] Die[%3d] reqDone[%3d]\n",
            pReq->sq.cmdIdx, pReq->sq.raidGroup, pReq->reqHdr.die, (pRaidReq->reqDoneCnt + 1)));

        if ((pErrReq->sq.css != BUFF2BE_SPOR_R) && (pErrReq->sq.css != BUFF2BE_SLOG_R)) gXorCnt--;

        PU_RU_NODE_BAD(pu, ru)  = TRUE;

        Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);

        if (pErrReq->sq.css == BUFF2BE_GCAUXREAD)
        {
            pErrReq->reqHdr.status = FIO_S_OVER_LMT;
        }

        if ((pErrReq->sq.css == BUFF2BE_GCREAD) || (pErrReq->sq.css == BUFF2BE_P2LREAD) || (pErrReq->sq.css == BUFF2BE_GCAUXREAD))
        {
            gGcStatistic.rsCorrectionFailCnt += pErrReq->sq.paaCnt;
        }

        if (pErrReq->sq.css != BUFF2BE_SPOR_R)
        {
            FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
        }
        else
        {
            FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
        }

        if (gP2LErrorHandling == FALSE)
        {
            gBufferReqErrorFT[pErrReq->sq.css](pErrReq);
        }

        if (pErrReq->sq.css == BUFF2BE_SPOR_R)
        {
            gPlpRaidIssue--;
        }
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
}
#endif
void PlmtCtrl_EraseDoneSru(uint16_t sRu)
{
    uint32_t avaPuCnt, sruEC = SRU_NODE_EC(sRu);
    uint8_t  pool = RU_STATE_ERASE_DONE;

    ASSERT(gEraseMgr.maxCnt == 0);

    RU_PopPushList(pool, sRu, RU_SORT_TAIL);

    avaPuCnt = CountNumberOfOnesInArray(&gCurrEraseBmp[gEraseMgr.bmpTail * MAX_PU_GROUP], MAX_PU_GROUP);

    if ((1 + gEraseMgr.bmpTail) == (MAX_ERASE_DONE_CNT + 1)) gEraseMgr.bmpTail = 0;
    else gEraseMgr.bmpTail++;
    MEM_SET(&gCurrEraseBmp[gEraseMgr.bmpTail * MAX_PU_GROUP], 0xFF, sizeof(uint32_t) * (gNfInfo.numDie >> 5));

    #if (VPINFO_ENABLE == TRUE)
    MEM_CLR(&gCurrEraseVpI[gEraseMgr.bmpTail * MAX_DIE_NUM], sizeof(ValidPlaneInfo_t) * MAX_DIE_NUM);
    #endif

    sruEC++;
    if (sruEC > gCurMaxEc) gCurMaxEc = sruEC;
    SRU_NODE_EC(sRu) = sruEC;

    gTotalEc++;

    MEM_SET(&gEraseMgr.issuebmp[0], 0xFF, sizeof(uint32_t) * MAX_PU_GROUP);
    MEM_CLR(&gEraseMgr.donebmp[0],  sizeof(uint32_t) * MAX_PU_GROUP);

    gCurrFreeSru            = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE);
    gEraseMgr.issueGroup    = gEraseMgr.doneCnt = 0;
    gEraseMgr.totalEc       = 0;
    gEraseMgr.setEsn        = FALSE;
    gEraseMgr.noSru         = FALSE;

    gEraseMgr.eraseDoneCnt++;

    if (gEraseMgr.errOccured == TRUE)
    {
        gEraseMgr.errOccured = FALSE;
    }
}

void PlmtCtrl_EraseReqDone(FioReq_t* pReq)
{
    uint32_t ru  = pReq->sq.paaL.ru, pu = pReq->reqHdr.die, sRu, eraseCnt;

    sRu      = gCurrFreeSru;

    if (sRu == WORD_MASK)
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] NO SRU???\n"));
        sRu = gCurrFreeSru = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE);
    }

    ASSERT(sRu != WORD_MASK);

    gEraseMgr.maxCnt--;
    gEraseMgr.donebmp[(pu>>5)] |= BIT((pu&31));
#if (VPINFO_ENABLE == TRUE)
    gCurrEraseVpI[(gEraseMgr.bmpTail * MAX_DIE_NUM) + pu].all8 = PU_RU_NODE_V_PLINFO(pu, sRu);
#endif

    if (++gEraseMgr.doneCnt == MAX_DIE_NUM)
    {
        PlmtCtrl_EraseDoneSru(sRu);
    }
    else if (gEraseMgr.errOccured)
    {
        gEraseMgr.issueGroup = 0;
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void PlmtCtrl_EraseReqError(FioReq_t* pReq)
{
    uint16_t ru = pReq->sq.paaL.ru, pu = pReq->reqHdr.die, sRu, errorPlaneBmp = gFailPlaneBmp, errorPlane;

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

    sRu = gCurrFreeSru;

    ASSERT(errorPlaneBmp != 0);

    while (errorPlaneBmp)
    {
        errorPlane  = GET_FIRST_ACT_BIT_FROM_BMP(errorPlaneBmp);

        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = pu;
        traceLogInfo.dw[1] = (ru | (errorPlane << 16));
        traceLogInfo.dw[2] = sRu;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrBlkEraseError, &traceLogInfo, (sizeof(uint32_t) * 3));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3x  RU|0x%4x Plane|%1d SRU|0x%4X erase error\n",
            traceLogInfo.dw[0],
            (traceLogInfo.dw[1] & 0xFFFF),
            (traceLogInfo.dw[1] >> 16),
            traceLogInfo.dw[2]));

        errorPlaneBmp &= ~(BIT(errorPlane));
    }

    #if (PUSH_RU_TO_DEFECT == TRUE)
    if (sRu != WORD_MASK)
    {
        PlmtCtrl_ProcErrorRu(pu, ru, sRu);
    }
    #endif

    //ASSERT(PU_POOL_CNT(pu, RU_STATE_FREE) != 0);
    gEraseMgr.maxCnt--;
    gEraseMgr.issueGroup           = 0;
    gEraseMgr.issuebmp[(pu >> 5)] |= BIT(pu & 31);
    gEraseMgr.errOccured           = TRUE;

    if (gCurrFreeSru != PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE))
    {
        gEraseMgr.changeSru = TRUE;
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Erase SRU|0x%4X -> SRU|0x%4X Wait other erase finish\n",
            gCurrFreeSru, PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE)));
    }

    gFailPlaneBmp = 0;
}

void PlmtCtrl_EraseFio(uint16_t pu, uint16_t ru)
{
    ASSERT(ru < gNfInfo.numBlockLogical);
    FioReq_t*   pReq;
    PaaL_t      paaL    = {0};

    paaL.ru = ru;

    // issue erase req
    pReq                = PlmtCtrl_PopFioReq(cReqMediaErase, BUFF2BE_ERASE, 0, 0, BYTE_MASK);
    pReq->reqHdr.die    = pu;
    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plInfo     = PU_RU_NODE_V_PLINFO(pu,ru);
    #else
    pReq->sq.plCnt      = gNfInfo.numPlane;
    #endif
    pReq->sq.paaL       = paaL;

    // gDieEraseCnt[pu]++;

    #if 0   // for no issue testing
    PlmtCtrl_EraseReqDone(pReq);
    #else
    // Issue Job to media
    FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pu), pReq);
    #endif
    // D_PRINTF("generate erase req pid|%d p|%d wb|%x\n", puId, FIO_REQ_POOL_WAIT_BE0_IPC + core, gFioReqInfo->reqWaitBmap);
}

//NM Pre Erase.
void PlmtCtrl_ProcPreErase(uint16_t thresholdCnt)
{
    uint32_t maxGroup = MAX_PU_GROUP;

    while (thresholdCnt)
    {
        if ((gEraseMgr.issueGroup < maxGroup) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT))
        {
            uint32_t sRu, pu, ru, group, actBit;

            group = gEraseMgr.issueGroup;

            if ((gEraseMgr.issuebmp[group]) != 0)
            {
                if (gEraseMgr.errOccured && gEraseMgr.changeSru)
                {
                    if (gEraseMgr.maxCnt)
                    {
                        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Erase SRU|0x%4X still wait other erase finish\n",
                            gCurrFreeSru));
                        return;
                    }

                    ru = gCurrFreeSru;

                    for (uint16_t chkPu = 0; chkPu < MAX_DIE_NUM; chkPu++)
                    {
                        if (PU_RU_NODE_ST(chkPu, ru) == RU_STATE_ERASE_DONE)
                        {
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] PU|%3x  RU|0x%4x push back to free\n",
                                chkPu, ru));
                        }
                    }

                    MEM_SET(&gCurrEraseBmp[gEraseMgr.bmpTail * MAX_PU_GROUP], 0xFF, sizeof(uint32_t) * (gNfInfo.numDie >> 5));
                    MEM_SET(&gEraseMgr.issuebmp[0], 0xFF, sizeof(uint32_t) * MAX_PU_GROUP);
                    MEM_CLR(&gEraseMgr.donebmp[0],  sizeof(uint32_t) * MAX_PU_GROUP);
                    gEraseMgr.errOccured  = FALSE;
                    gEraseMgr.changeSru   = FALSE;
                    gEraseMgr.issueGroup  = gEraseMgr.doneCnt = 0;
                    gEraseMgr.totalEc     = 0;
                    gEraseMgr.setEsn      = FALSE;
                    gEraseMgr.noSru       = FALSE;
                    gCurrFreeSru          = WORD_MASK;
                    smMaxEsn--;
                }

                sRu = gCurrFreeSru;

                if (sRu == WORD_MASK)
                {
                    if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE))
                    {
                        sRu = gCurrFreeSru = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE);
                    }
                    else
                    {
                        if (gEraseMgr.noSru == FALSE)
                        {
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] NO SRU for erase ...\n"));
                            gEraseMgr.noSru = TRUE;
                        }
                        return;
                    }
                }

                if (gEraseMgr.setEsn == FALSE)
                {
                    SRU_NODE_ESN(sRu) = smMaxEsn++;
                    gEraseMgr.setEsn = TRUE;
                }

                actBit  = GET_FIRST_ACT_BIT_FROM_BMP(gEraseMgr.issuebmp[group]);
                pu      = (group << 5) + actBit;
                ru      = sRu;

                gEraseMgr.issuebmp[group] &= ~BIT(actBit);

                if (PU_RU_NODE_ST(pu, ru) != RU_STATE_FREE)
                {
                    Debug_Log(cLogMediaBuffer, cLogDebug, ("[PLMT] PU|%3x  RU|0x%4x NO erase\n", pu, ru));

                    gCurrEraseBmp[((gEraseMgr.bmpTail * maxGroup) + group)] &= ~BIT(pu & 31);

                    gEraseMgr.donebmp[(pu>>5)] |= BIT((pu&31));

                    if (++gEraseMgr.doneCnt == gNfInfo.numDie)
                    {
                        PlmtCtrl_EraseDoneSru(sRu);
                        break;
                    }
                }
                else
                {
                    gEraseMgr.maxCnt++;

                    PlmtCtrl_EraseFio(pu, ru);

                    thresholdCnt--;
                }
            }
            else gEraseMgr.issueGroup++;
        }
        else break;
    }
}

void PlmtCtrl_UpdateVac(uint16_t sRu, uint16_t wlCnt, uint16_t count)
{
    IpcUpdtL2P_t* pEntry;
    uint32_t      value, pendValue;
    bool          sendIpc = FALSE, pushQueue = FALSE;

    pEntry = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
    pendValue = MAKE_UPDATE_VAC_DW0(count, sRu);

    if (pEntry != NULL)
    {
        sendIpc = TRUE;

        if (gBufferCount[cBuffUpdateVac])
        {
            value       = Buffer_PopQueue(cBuffUpdateVac);
            pushQueue   = TRUE;
        }
        else
        {
            value   = pendValue;
        }
    }
    else if (gBufferCount[cBuffUpdateVac] >= QBUFFER_DEPTH)
    {
        value = Buffer_PopQueue(cBuffUpdateVac);

        while (pEntry == NULL) //Temp wait here..
        {
            pEntry  = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
        }
        sendIpc     = TRUE;
        pushQueue   = TRUE;
    }
    else
    {
        pushQueue   = TRUE;
    }

    if (pushQueue) Buffer_PushQueue(cBuffUpdateVac, pendValue);

    if (sendIpc)
    {
        pEntry->dw[0] = cLutOpUpdateVac;
        pEntry->dw[1] = value;
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
    }
}

void PlmtCtrl_SendCQ(uint16_t opCode, uint16_t hostCmdId)
{
    if(gBufferCount[cBuffSendCQ] < QBUFFER_DEPTH)
    {
        uint32_t value = MAKE_SEND_CQ_DW0(opCode, hostCmdId);
        Buffer_PushQueue(cBuffSendCQ, value);
    }
    else
    {
        ASSERT(0);
    }
}

void PlmtCtrl_GetFreePage(PlacementMgr_t *plmtMgr, uint32_t plmtID, uint8_t stream, uint8_t getraid)
{
    uint32_t maxDieCnt;
    uint8_t  nextPu = TRUE;

    maxDieCnt = gBadDieInfo[stream].maxDieCnt;

    while (nextPu)
    {
        if ((++plmtMgr->puIdx) == PU_NUM_PER_SPU)
        {
            plmtMgr->puIdx      = 0;
            plmtMgr->paaL.page += gNfInfo.numProgUnit;

            if(plmtMgr->paaL.page >= TLC_PAGE_NUM)
            {
                #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /* OneBinOK */
                if (getraid)
                {
                    PlmtCtrl_PushRu(plmtMgr->paaL.ru, (RU_STATE_CLOSE + SRU_NODE_STRM(plmtMgr->paaL.ru)), RU_SORT_TAIL);
                }
                #endif

                plmtMgr->paaL.page = 0;
                plmtMgr->paaL.ru   = INVALID_RU;
                break;
            }
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            else
            {
                if (getraid)
                {
                    uint32_t raidDie;

                    raidDie = gBadDieInfo[stream].raidDie;
                    RaidReq_t* pRaidReq  = Raid_PopReqHead(RAID_REQ_POOL_FREE);
                    pRaidReq->wlIdx      = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
                    pRaidReq->sRuIdx     = plmtMgr->paaL.ru;
                    pRaidReq->ru         = pRaidReq->sRuIdx;
                    pRaidReq->reqDoneCnt = (PU_NUM_PER_SPU - maxDieCnt - 1);
                    pRaidReq->procDie    = raidDie;
                    #if (VPINFO_ENABLE)
                    pRaidReq->fullPlane  = FALSE;
                    #endif
                    Raid_PushReq(stream, pRaidReq);
                }
            }
            #endif
            if ((gForceStopGc == TRUE) && (gShutdownInfo.status == RUN_TIME))
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Buf RT] gForceStopGc|%d status|%d gTaaCnt|%d\n",
                    gForceStopGc, gShutdownInfo.status, gTaaCnt));

                gForceStopGc = gGcStateInfo.forceStopGc = FALSE;

                PlmtCtrl_CheckGcTrigger();
            }
        }

        // if (plmtMgr->paaL.ru != INVALID_RU) D_PRINTF("RU|0x%4x PU.PL|%d.%d\n", plmtMgr->paaL.ru, plmtMgr->puIdx, PU_RU_NODE_V_PLCNT(plmtMgr->puIdx, plmtMgr->paaL.ru));

        if (CHK_PU_VALID(plmtMgr->puIdx, stream) == FALSE)
        {
            continue;
        }
        nextPu = P2L_FlushReq(plmtMgr, plmtID, stream);
    }
}

tBMSG_CMD_STATUS PlmtCtrl_ProcHoldBuf(IpcReleaseBuff_t *pMsg)
{
    uint16_t buffIdx = pMsg->buffIdx;
    BuffEntry_t pEntry = gBuffEntry[buffIdx];

    if (BUF_CHK_RCNT(pEntry, buffIdx))
    {
        Buffer_Delete(buffIdx);
        //Debug_Log(cLogMediaBuffer, cLogError, ("[PLM] Release Buffer, idx|%d PID|%d\n", buffIdx, gBuffHoldPID[buffIdx]));
    }


    //BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
    return BMSG_CMD_COMPLETE;
}

inline void PlmtCtrl_CheckHoldBuf(uint32_t puid)
{
    uint32_t buffIdx = gBuffHashTable[puid].buffIdx;

    while (buffIdx)
    {
        BuffEntry_t entry = gBuffEntry[buffIdx];

        if (BUF_CHK_RCNT(entry, buffIdx))
        {
            Buffer_Delete(buffIdx);
        }
        buffIdx = entry.next;
    }
}

DRAM_CODE FioReq_t* PlmtCtrl_SetHostFio(uint16_t plmtID, PlacementMgr_t * plmtMgr, uint16_t ru, uint16_t bufIdx)
{
    FioReq_t* pReq;
    uint16_t  stream  = plmtID - ((plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM);

    // fill Request common info, laa & paa
    #if (VPINFO_ENABLE == TRUE)
    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_WRITE, plmtMgr->flushIsIdx++, plmtID, stream);
    pReq->sq.plInfo     = PLMT_STREAM_PU_VPINFO(plmtID, plmtMgr->puIdx);
    #else
    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_WRITE, plmtMgr->paaL.page, plmtID, stream);
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif
    pReq->reqHdr.die    = plmtMgr->puIdx;
    pReq->plmtID        = plmtID;
    pReq->sq.paaL.all32 = (ru | (plmtMgr->paaL.page << RU_BITS));
    pReq->sq.bufAddr    = ((uint64_t)WBUFF_ADDR(bufIdx, 0, stream)) >> 2; //((uint64_t)gWBufferStartAddr + bufIdx * WBUFFER_ENTRY_SIZE) >> 2;
    pReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr + bufIdx * gMaxAduPerPu));
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd    = RAID_CMD_XOR;
    pReq->sq.raidGroup  = gRaidReqInfo->tail[stream]->raidGroup;
    #endif

    return pReq;
}
#if(RMW_ENABLE == TRUE)
tBMSG_CMD_STATUS PlmtCtrl_TrasferOne(MsgRW_t* pWriteMsg)
{
    gXferID2MsgID[pWriteMsg->xferEntry.hostCmdId] = GET_MSG_IDX_FROM_PTR(pWriteMsg);
    // pWriteMsg->xferEntry.ioWt.wXferWait = TRUE;
    pWriteMsg->flowCtrl = cXferFwll;

    #if (MULTI_CHUNK_ENABLE == TRUE)
    if (pWriteMsg->xferEntry.totalNlb > ONE_CHUNK_WRITE_UNIT)
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, &pWriteMsg->chunkInfo);
    else
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #else
    TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #endif

    SET_MSG_STEP(pWriteMsg, BMSG_STEP_XFER_ISSUE);
    return BMSG_CMD_COMPLETE;
}
#endif

tBMSG_CMD_STATUS PlmtCtrl_ParseWrite(MsgRW_t* pWriteMsg)
{
    PlacementMgr_t* plmtMgr;
    PlmtBufMgr_t*   plmtBufMgr;
    Pba_t*          pPba;
    NvmeSsd_t       tempSsdTable;
    WrBuffInfo_t    buffInfo;
    uint64_t        wBufAddr, startAddr, endAddr;
    uint32_t        plmtID, laa, msgIdx, gcCheckPuAct;
    uint32_t        alocBufIdx, ru, ssdIdx, plmPU, hostCmdId, srvdLaaCnt, nb, nsId;
    uint32_t        stream, puSize, leftCnt, wdrCnt, flushBmp, raidCnt;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t        vpInfo, vpCnt;
    #endif

    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogAllocRUInfo_t TraceLogAllocRUInfo = {0};
    TraceLogFillUpInfo_t  TraceLogFillUpInfo  = {0};
    #endif

    gcCheckPuAct = GC_CHK_ACT();
    raidCnt      = (gcCheckPuAct) ? RAID_REQ_RSVD_CNT : 2;

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (FIO_INTER_RSVD_CNT * 2)) //for p2l
    {
        #if (WRITE_PERFORMANCE_MONITOR)
        gWP4cnt++;
        #endif

        if(smBufferResetWaitMcod)
        {
            D_PRINTF("[PLMT][RST] write halt in FIO  cnt|%d\n" 
            , gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] );
        }
        return BMSG_CMD_HALT;
    }

    #if(RMW_ENABLE == TRUE)
    uint32_t  sLaaofst = pWriteMsg->xferEntry.ioWt.sLaaofst;
    uint32_t  eLaaofst = pWriteMsg->xferEntry.ioWt.eLaaofst;
    bool     procFillup = (sLaaofst || eLaaofst)? TRUE : FALSE;

    if (procFillup)
    {
        if ((XOR_CQ_FREE_FASTPEEK() < BUFF_DMAC_RSVD_CNT) || (gTaaCnt < BUFF_TAA_RSVD_CNT))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP8cnt++;
            #endif
            if(smBufferResetWaitMcod)
            {
                Debug_Log(cLogRMW, cLogInfo, ("[RMW ] M|%3d laa|%x S F|%1d NB|%d 8\n", msgIdx, laa, procFillup, nb));
            }
            return BMSG_CMD_HALT;
        }
    }
    #endif

    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT)
    {
        if(smBufferResetWaitMcod)
        {
            D_PRINTF("[PLMT][RST] write halt in P2L  cnt|%d\n" 
            , gP2LFlushJobCnt );
        }
        return BMSG_CMD_HALT;
    }
    nb = pWriteMsg->xferEntry.nb;

    if ((nb == 1) && (procFillup == FALSE))
    {
        //pWriteMsgxferEntry.rand4k = 1;
        wdrCnt = 0;
        srvdLaaCnt = 0;
    }
    else
    {
        wdrCnt = pWriteMsg->wr.wdrCnt;
        srvdLaaCnt = pWriteMsg->wr.srvdLaaCnt;
    }

    flushBmp   = pWriteMsg->wr.flushBmp;
    nsId       = pWriteMsg->xferEntry.nsId;
    stream     = pWriteMsg->xferEntry.ioWt.stream;
    plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr    = &PLMTMGR(plmtID);
    plmtBufMgr = &PLMT_BUFFMGR(plmtID);
    laa        = pWriteMsg->xferEntry.laa + srvdLaaCnt;
    hostCmdId  = pWriteMsg->xferEntry.hostCmdId;
    pPba       = PBABUF(hostCmdId, wdrCnt);
    plmPU      = plmtMgr->puIdx;
    pWriteMsg->ssdIndex = GET_W_SSDIDX_FROM_CMDID(hostCmdId);
    ssdIdx     = pWriteMsg->ssdIndex + wdrCnt;
    SET_MSG_STEP(pWriteMsg, BMSG_STEP_WRITE);

    #if(RMW_ENABLE == TRUE)
    msgIdx = GET_MSG_IDX_FROM_PTR(pWriteMsg);

    if (procFillup && (srvdLaaCnt >= nb))
    {
        ASSERT(0);
    }
    #endif

    #if (VPINFO_ENABLE == FALSE)
    puSize = MAX_AU_CNT_PER_WL;
    #endif
    PaaL_t tPlmtPaa = plmtMgr->paaL;

    #if (CHECK_VALID_STREAM)
    ASSERT(stream < NORMAL_STREAM_COUNT);
    #endif
    uint32_t size  = gStreamSsdSize[stream];

    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M|%3d laa|%x S F|%1d NB|%d\n", msgIdx, laa, procFillup, nb));

    while (srvdLaaCnt < nb)
    {
        #if (ENABLE_GC == TRUE)
        /* __________________________________ *\
          |     ____       ____      _____   |
          |    / __ \     / __ \    /  ___|  |
          |   / /  \ \   / /  \ \   | (___   |
          |   | |  | |   | |  | |   \___  \  |
          |   \ \__/ \   \ \__/ /    ___) |  |
          |    \____\ \   \____/    |_____/  |
          |          \_\                     |
          |__________________________________|
        \*                                    */
        if (gcCheckPuAct)
        {
            if (GC_CheckQos(QOS_HOST_CHECK) == FALSE)
            {
                #if (GC_PERF_MONITOR)
                gGcPerfMon.qosHostByPassCnt++;
                #endif

                #if (WRITE_PERFORMANCE_MONITOR)
                gWP1cnt++;
                #endif

                if ((nb > 1) || (procFillup == TRUE))
                {
                    pWriteMsg->wr.wdrCnt     = wdrCnt;
                    pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
                }
                pWriteMsg->wr.flushBmp   = flushBmp;
                plmtMgr->paaL            = tPlmtPaa;
                return BMSG_CMD_HALT;
            }
        }
        #endif

        if (tPlmtPaa.ru == INVALID_RU)
        {
            if (!gEraseMgr.eraseDoneCnt)
            {
                #if (WRITE_PERFORMANCE_MONITOR)
                gWP2cnt++;
                #endif

                if ((nb > 1) || (procFillup == TRUE))
                {
                    pWriteMsg->wr.wdrCnt     = wdrCnt;
                    pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
                }
                pWriteMsg->wr.flushBmp   = flushBmp;
                plmtMgr->paaL            = tPlmtPaa;

                if(smBufferResetWaitMcod)
                {
                    D_PRINTF("[PLMT][RST] write halt in erase cnt |%d\n" 
                    , gEraseMgr.eraseDoneCnt );
                }
                return BMSG_CMD_HALT;
            }

            plmtMgr->paaL.ru = PlmtCtrl_AllocateRU(plmtID, stream);
            tPlmtPaa         = plmtMgr->paaL;
            plmPU            = plmtMgr->puIdx;

            #if (VPINFO_ENABLE == TRUE)
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d FPC|%3d EC|%d\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, (gSRUFullPlaneCnt[tPlmtPaa.ru] - 1), SRU_NODE_EC(plmtMgr->paaL.ru)));
            #else
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d EC|%d\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, SRU_NODE_EC(plmtMgr->paaL.ru)));
            #endif

            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogAllocRUInfo.paaLru   = tPlmtPaa.ru;
            TraceLogAllocRUInfo.DieCnt   = gBadDieInfo[stream].maxDieCnt;
            TraceLogAllocRUInfo.RuType   = stream;
            TraceLogAllocRUInfo.RuCnt    = PU_AVAILABLE_RU_CNT();
            TraceLogAllocRUInfo.eraseCnt = SRU_NODE_EC(plmtMgr->paaL.ru);

            TRACELOG_RECORD_INFO(cTrAllocRu, &TraceLogAllocRUInfo, sizeof(TraceLogAllocRUInfo_t));
            #endif

            #if (ENABLE_GC == TRUE)
            PlmtCtrl_CheckGcTrigger();
            #endif
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if ((gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= raidCnt))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP6cnt++;
            #endif

            if ((nb > 1) || (procFillup == TRUE))
            {
                pWriteMsg->wr.wdrCnt     = wdrCnt;
                pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
            }

            pWriteMsg->wr.flushBmp   = flushBmp;
            plmtMgr->paaL            = tPlmtPaa;

            if(smBufferResetWaitMcod)
            {
                D_PRINTF("[PLMT][RST] write halt in RAID %d\n" 
                , gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] );
            }
            return BMSG_CMD_HALT;
        }
        #endif

        alocBufIdx = plmtBufMgr->alocIdx;

        if ((alocBufIdx == BUF_NULL_START) && ((gFastWriteBufBmp == 0) || (gcCheckPuAct)) && (gWrBufCnt == 0))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP3cnt++;
            #endif

            PlmtCtrl_CheckHoldBuf(plmPU);
            if ((nb > 1) || (procFillup == TRUE))
            {
                pWriteMsg->wr.wdrCnt     = wdrCnt;
                pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
            }
            pWriteMsg->wr.flushBmp   = flushBmp;
            plmtMgr->paaL            = tPlmtPaa;
            
            if(smBufferResetWaitMcod)
            {
                D_PRINTF("[PLMT][RST] write halt in BUF %X %X %d %d cmdId|%d\n" 
                , alocBufIdx , gFastWriteBufBmp , gcCheckPuAct ,gWrBufCnt , hostCmdId);
            }
            return BMSG_CMD_HALT;
        }

        leftCnt = nb - srvdLaaCnt;
        ru      = tPlmtPaa.ru;

        #if (VPINFO_ENABLE == TRUE)
        vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmPU);
        vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
        puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
        #endif

        // fill Buf ofst

        if (alocBufIdx == BUF_NULL_START)
        {
            alocBufIdx = BUFFER_ALLOC(plmtBufMgr, ((tPlmtPaa.page << RU_BITS) | ru), plmPU, gcCheckPuAct);
            #if (VPINFO_ENABLE == TRUE)
            gBufVpInfo[alocBufIdx].vpInfo = vpInfo;
            #endif
        }

        buffInfo.bufIdx   = alocBufIdx;
        buffInfo.ofst     = tPlmtPaa.ofst;
        pWriteMsg->wr.bufIdx[wdrCnt] = buffInfo.bufIdx;

        if (srvdLaaCnt == 0)
        {
            pWriteMsg->wr.bufOfst = tPlmtPaa.ofst;
        }

        // cross pu or not
        pPba->paaL        = tPlmtPaa;
        pPba->paaL.ru     = ru;
        #if (VPINFO_ENABLE == TRUE)
        pPba->paaL.plCnt  = vpCnt;
        pPba->plBmp       = VPINFO_TO_PL_BMP(vpInfo);
        #endif
        pPba->puIdx       = plmPU;

        uint32_t laaTemp  = laa;
        uint32_t auxCount = ((leftCnt + tPlmtPaa.ofst) >= puSize) ? (puSize - tPlmtPaa.ofst) : leftCnt, laaCnt = 0;
        Aux_t *pAuxBuf    = &gAuxDtcmBuff[AUXBUF_OFST(stream, tPlmtPaa.ofst)];
        Aux_t  auxTemp    = {0};

        while (auxCount--)
        {
            pAuxBuf->wr.laa  = laaTemp++;
            pAuxBuf->wr.nsId = nsId;

            pAuxBuf++;
        }

        #if(RMW_ENABLE == TRUE)
        if (procFillup)
        {
            if (nb == 1 && (srvdLaaCnt == 0))
            {
                RMW_MGR_SET(msgIdx, startLaa);
                RMW_MGR_STRM(msgIdx, startLaa) = stream;
                RMWrite_Get4k(msgIdx, startLaa);
            }
            else
            {
                if ((sLaaofst) && (srvdLaaCnt == 0))
                {
                    RMW_MGR_SET(msgIdx, startLaa);
                    RMW_MGR_STRM(msgIdx, startLaa) = stream;
                    RMWrite_Get4k(msgIdx, startLaa);
                }

                if ((eLaaofst) && (leftCnt <= puSize - tPlmtPaa.ofst))
                {
                    RMW_MGR_SET(msgIdx, endLaa);
                    RMW_MGR_STRM(msgIdx, endLaa) = stream;
                    RMWrite_Get4k(msgIdx, endLaa);
                }
            }
        }
        #endif

        if ((leftCnt + tPlmtPaa.ofst) >= puSize)
        {
            P2L_UpdatePba(plmtID, plmtMgr, ru, stream);
            // fill PBA
            buffInfo.cnt = puSize - tPlmtPaa.ofst;

            // fill Request common info, laa & paa
            //fill pba & aux info into buff
            MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
            gBuffEntry[buffInfo.bufIdx].sts = BUF_STS_FLUSH;

            plmtBufMgr->alocIdx = BUF_NULL_START;
            plmtMgr->paaL.ofst  = 0;
            PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);
            tPlmtPaa = plmtMgr->paaL;
            plmPU = plmtMgr->puIdx;
            // D_PRINTF("CID|%3d buf|%d wdr|%d FFFFFF\n", hostCmdId, buffInfo.bufIdx, wdrCnt);
            BIT_SET(flushBmp, BIT(wdrCnt));
        }
        else
        {
            buffInfo.cnt   = leftCnt;
            tPlmtPaa.ofst += buffInfo.cnt;
        }

        BUFFER_INSERT_LAA((buffInfo.bufIdx * CACHE_FLUSH_ONE_DIE_CNT + buffInfo.ofst), laa, buffInfo.cnt);

        if ((nb > 1) || (procFillup == TRUE))  pPba->paaCnt = buffInfo.cnt;

        wBufAddr     = (uint64_t) WBUFF_ADDR(buffInfo.bufIdx, buffInfo.ofst, stream);
        startAddr    = (wBufAddr >> 2);
        endAddr      = ((wBufAddr + (buffInfo.cnt * size)) >> 2) - 1;

        tempSsdTable.startAddress         = U64_TO_U32_L(startAddr);
        tempSsdTable.endAddress           = U64_TO_U32_L(endAddr);
        tempSsdTable.w3.SUBSEG_STARTADDR1 = U64_TO_U32_H(startAddr);
        tempSsdTable.w3.SUBSEG_ENDADDR1   = U64_TO_U32_H(endAddr);

        MEM_COPY(&(gSsdTable[ssdIdx].word3_all16), &(tempSsdTable.word3_all16), (sizeof(NvmeSsd_t) - sizeof(uint16_t)));

        srvdLaaCnt += buffInfo.cnt;
        #if (MULTI_WRITE_CH_ENABLE == ENABLE)
        gWrBufInfo[buffInfo.bufIdx].infRCnt++;
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Buf|%3d I|%d\n", buffInfo.bufIdx, buffInfo.cnt));
        #endif
        wdrCnt++;
        ssdIdx++;
        pPba++;

        #if (ENABLE_GC == TRUE)
        if (gcCheckPuAct) GC_AddQosCnt(QOS_HOST_CHECK, buffInfo.cnt);
        #endif
    }

    plmtMgr->paaL            = tPlmtPaa;
    pWriteMsg->xferEntry.ioWt.wXferWait  = TRUE;

    if ((nb > 1) || (procFillup == TRUE))
    {
        pWriteMsg->wr.wdrCnt     = wdrCnt;
        pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
    }

    pWriteMsg->wr.flushBmp   = flushBmp;

    if((buffInfo.cnt == 1) && (wdrCnt == 1))
    {
        pWriteMsg->xferEntry.rand4k = 1;
    }

    #if(RMW_ENABLE == TRUE)
    if ((procFillup) && (CHK_RMW_MGR_BMP(msgIdx)))
    {
        #if (WRITE_PERFORMANCE_MONITOR)
        gWP12cnt++;
        #endif

        pWriteMsg->xferEntry.ioWt.noXfer = TRUE;
        return ((pWriteMsg->xferEntry.ioWt.waitDma)? BMSG_CMD_SPECIAL_CASE : BMSG_CMD_COMPLETE);
    }
    else
    {
        return PlmtCtrl_TrasferOne(pWriteMsg);
    }
    #else
    gXferID2MsgID[hostCmdId] = GET_MSG_IDX_FROM_PTR(pWriteMsg);
    pWriteMsg->flowCtrl = cXferFwll;

    #if (MULTI_CHUNK_ENABLE == TRUE)
    if (pWriteMsg->xferEntry.totalNlb > ONE_CHUNK_WRITE_UNIT)
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, &pWriteMsg->chunkInfo);
    else
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #else
    TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #endif
    // gXferCnt++;
    SET_MSG_STEP(pWriteMsg, BMSG_STEP_XFER_ISSUE);
    return BMSG_CMD_COMPLETE;
    #endif
}


ATTR_ALWAYS_INLINE tBMSG_CMD_STATUS PlmtCtrl_ParseWrite4k(MsgRW_t* pWriteMsg)
{
    PlacementMgr_t* plmtMgr;
    PlmtBufMgr_t*   plmtBufMgr;
    Pba_t*          pPba;
    NvmeSsd_t       tempSsdTable;
    WrBuffInfo_t    buffInfo;
    uint64_t        wBufAddr, startAddr, endAddr;
    uint32_t        plmtID, laa, gcCheckPuAct;
    uint32_t        alocBufIdx, ru, ssdIdx, plmPU, hostCmdId, srvdLaaCnt, nb, nsId;
    uint32_t        stream, puSize, leftCnt, wdrCnt, flushBmp, raidCnt;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogAllocRUInfo_t TraceLogAllocRUInfo = {0};
    #endif

    #if (VPINFO_ENABLE == TRUE)
    uint32_t        vpInfo, vpCnt;
    #endif

    gcCheckPuAct = GC_CHK_ACT();
    raidCnt      = (gcCheckPuAct) ? RAID_REQ_RSVD_CNT : 2;

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (FIO_INTER_RSVD_CNT * 2)) //for p2l
    {
        #if (WRITE_PERFORMANCE_MONITOR)
        gWP4cnt++;
        #endif

        return BMSG_CMD_HALT;
    }

    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) return BMSG_CMD_HALT;

    nb          = pWriteMsg->xferEntry.nb;
    wdrCnt      = 0;
    srvdLaaCnt  = 0;
    flushBmp    = pWriteMsg->wr.flushBmp;
    nsId        = pWriteMsg->xferEntry.nsId;
    stream      = pWriteMsg->xferEntry.ioWt.stream;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);
    plmtBufMgr  = &PLMT_BUFFMGR(plmtID);
    laa         = pWriteMsg->xferEntry.laa + srvdLaaCnt;
    hostCmdId   = pWriteMsg->xferEntry.hostCmdId;
    pPba        = PBABUF(hostCmdId, wdrCnt);
    plmPU       = plmtMgr->puIdx;
    ssdIdx      = pWriteMsg->ssdIndex = GET_W_SSDIDX_FROM_CMDID(hostCmdId);
    ssdIdx     += wdrCnt;
    SET_MSG_STEP(pWriteMsg, BMSG_STEP_WRITE);

    #if (VPINFO_ENABLE == FALSE)
    puSize = MAX_AU_CNT_PER_WL;
    #endif
    PaaL_t tPlmtPaa = plmtMgr->paaL;
    #if (CHECK_VALID_STREAM)
    ASSERT(stream < NORMAL_STREAM_COUNT);
    #endif
    uint32_t size  = gStreamSsdSize[stream];

    // while (srvdLaaCnt < nb)
    {
        #if (ENABLE_GC == TRUE)
        /* __________________________________ *\
          |     ____       ____      _____   |
          |    / __ \     / __ \    /  ___|  |
          |   / /  \ \   / /  \ \   | (___   |
          |   | |  | |   | |  | |   \___  \  |
          |   \ \__/ \   \ \__/ /    ___) |  |
          |    \____\ \   \____/    |_____/  |
          |          \_\                     |
          |__________________________________|
        \*                                    */
        if (gcCheckPuAct)
        {
            if (GC_CheckQos(QOS_HOST_CHECK) == FALSE)
            {
                #if (GC_PERF_MONITOR)
                gGcPerfMon.qosHostByPassCnt++;
                #endif

                #if (WRITE_PERFORMANCE_MONITOR)
                gWP1cnt++;
                #endif

                return BMSG_CMD_HALT;
            }
        }
        #endif

        if (tPlmtPaa.ru == INVALID_RU)
        {
            if (!gEraseMgr.eraseDoneCnt)
            {
                #if (WRITE_PERFORMANCE_MONITOR)
                gWP2cnt++;
                #endif

                return BMSG_CMD_HALT;
            }

            plmtMgr->paaL.ru = PlmtCtrl_AllocateRU(plmtID, stream);
            tPlmtPaa         = plmtMgr->paaL;
            plmPU            = plmtMgr->puIdx;

            #if (VPINFO_ENABLE == TRUE)
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d FPC|%3d EC|%d\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, (gSRUFullPlaneCnt[tPlmtPaa.ru] - 1), SRU_NODE_EC(plmtMgr->paaL.ru)));
            #else
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d EC|%d\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, SRU_NODE_EC(plmtMgr->paaL.ru)));
            #endif

            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogAllocRUInfo.paaLru   = tPlmtPaa.ru;
            TraceLogAllocRUInfo.DieCnt   = gBadDieInfo[stream].maxDieCnt;
            TraceLogAllocRUInfo.RuType   = stream;
            TraceLogAllocRUInfo.RuCnt    = PU_AVAILABLE_RU_CNT();
            TraceLogAllocRUInfo.eraseCnt = SRU_NODE_EC(plmtMgr->paaL.ru);

            TRACELOG_RECORD_INFO(cTrAllocRu, &TraceLogAllocRUInfo, sizeof(TraceLogAllocRUInfo_t));
            #endif

            #if (ENABLE_GC == TRUE)
            PlmtCtrl_CheckGcTrigger();
            #endif
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if ((gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= raidCnt))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP6cnt++;
            #endif

            return BMSG_CMD_HALT;
        }
        #endif

        alocBufIdx = plmtBufMgr->alocIdx;

        if ((alocBufIdx == BUF_NULL_START) && ((gFastWriteBufBmp == 0) || (gcCheckPuAct)) && (gWrBufCnt == 0))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP3cnt++;
            #endif

            PlmtCtrl_CheckHoldBuf(plmPU);
            return BMSG_CMD_HALT;
        }

        leftCnt = nb - srvdLaaCnt;
        ru      = tPlmtPaa.ru;

        #if (VPINFO_ENABLE == TRUE)
        vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmPU);
        vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
        puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
        #endif

        // fill Buf ofst

        if (alocBufIdx == BUF_NULL_START)
        {
            alocBufIdx = BUFFER_ALLOC(plmtBufMgr, ((tPlmtPaa.page << RU_BITS) | ru), plmPU, gcCheckPuAct);
            #if (VPINFO_ENABLE == TRUE)
            gBufVpInfo[alocBufIdx].vpInfo = vpInfo;
            #endif
        }

        buffInfo.bufIdx   = alocBufIdx;
        buffInfo.ofst     = tPlmtPaa.ofst;
        pWriteMsg->wr.bufIdx[wdrCnt] = buffInfo.bufIdx;

        // cross pu or not
        pPba->paaL        = tPlmtPaa;
        pPba->paaL.ru     = ru;
        #if (VPINFO_ENABLE == TRUE)
        pPba->paaL.plCnt  = vpCnt;
        pPba->plBmp       = VPINFO_TO_PL_BMP(vpInfo);
        #endif
        pPba->puIdx       = plmPU;

        uint32_t laaTemp  = laa;
        uint32_t auxCount = ((leftCnt + tPlmtPaa.ofst) >= puSize) ? (puSize - tPlmtPaa.ofst) : leftCnt, laaCnt = 0;
        Aux_t *pAuxBuf    = &gAuxDtcmBuff[AUXBUF_OFST(stream, tPlmtPaa.ofst)];

        while (auxCount--)
        {
            pAuxBuf->wr.laa  = laaTemp++;
            pAuxBuf->wr.nsId = nsId;
            pAuxBuf++;
        }

        if ((leftCnt + tPlmtPaa.ofst) >= puSize)
        {
            P2L_UpdatePba(plmtID, plmtMgr, ru, stream);
            // fill PBA
            buffInfo.cnt = puSize - tPlmtPaa.ofst;

            // fill Request common info, laa & paa
            //fill pba & aux info into buff
            MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
            gBuffEntry[buffInfo.bufIdx].sts = BUF_STS_FLUSH;

            plmtBufMgr->alocIdx = BUF_NULL_START;
            plmtMgr->paaL.ofst  = 0;
            PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);
            tPlmtPaa = plmtMgr->paaL;
            plmPU = plmtMgr->puIdx;
            // D_PRINTF("CID|%3d buf|%d wdr|%d FFFFFF\n", hostCmdId, buffInfo.bufIdx, wdrCnt);

            BIT_SET(flushBmp, BIT(wdrCnt));
        }
        else
        {
            buffInfo.cnt   = leftCnt;
            tPlmtPaa.ofst += buffInfo.cnt;
        }

        BUFFER_INSERT_LAA((buffInfo.bufIdx * CACHE_FLUSH_ONE_DIE_CNT + buffInfo.ofst), laa, buffInfo.cnt);

        wBufAddr     = (uint64_t) WBUFF_ADDR(buffInfo.bufIdx, buffInfo.ofst, stream);
        startAddr    = (wBufAddr >> 2);
        endAddr      = ((wBufAddr + (buffInfo.cnt * size)) >> 2) - 1;

        tempSsdTable.startAddress         = U64_TO_U32_L(startAddr);
        tempSsdTable.endAddress           = U64_TO_U32_L(endAddr);
        tempSsdTable.w3.SUBSEG_STARTADDR1 = U64_TO_U32_H(startAddr);
        tempSsdTable.w3.SUBSEG_ENDADDR1   = U64_TO_U32_H(endAddr);

        MEM_COPY(&(gSsdTable[ssdIdx].word3_all16), &(tempSsdTable.word3_all16), (sizeof(NvmeSsd_t) - sizeof(uint16_t)));

        srvdLaaCnt += buffInfo.cnt;
        #if (MULTI_WRITE_CH_ENABLE == ENABLE)
        gWrBufInfo[buffInfo.bufIdx].infRCnt++;
        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Buf|%3d I|%d\n", buffInfo.bufIdx, buffInfo.cnt));
        #endif
        wdrCnt++;
        ssdIdx++;
        pPba++;

        #if (ENABLE_GC == TRUE)
        if (gcCheckPuAct) GC_AddQosCnt(QOS_HOST_CHECK, 1);
        #endif
    }

    plmtMgr->paaL            = tPlmtPaa;
    pWriteMsg->xferEntry.ioWt.wXferWait  = TRUE;

    pWriteMsg->wr.wdrCnt     = wdrCnt;
    pWriteMsg->wr.srvdLaaCnt = srvdLaaCnt;
    pWriteMsg->wr.flushBmp   = flushBmp;
    // pWriteMsg->xferEntry.rand4k = 1;

    #if(RMW_ENABLE == TRUE)
    return PlmtCtrl_TrasferOne(pWriteMsg);
    #else
    gXferID2MsgID[hostCmdId] = GET_MSG_IDX_FROM_PTR(pWriteMsg);
    pWriteMsg->flowCtrl = cXferFwll;

    #if (MULTI_CHUNK_ENABLE == TRUE)
    if (pWriteMsg->xferEntry.totalNlb > ONE_CHUNK_WRITE_UNIT)
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, &pWriteMsg->chunkInfo);
    else
        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #else
    TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
    #endif
    // gXferCnt++;
    SET_MSG_STEP(pWriteMsg, BMSG_STEP_XFER_ISSUE);
    return BMSG_CMD_COMPLETE;
    #endif
}


IDS_CODE tBMSG_CMD_STATUS PlmtCtrl_Flush(MsgRW_t* pFlushMsg)
{
    #define F_MSG_PLMT  (pFlushMsg->xferEntry.ioFlush.plmtID)
    #define F_MSG_PCNT  (pFlushMsg->xferEntry.ioFlush.cnt)

    #if(HOST_FLUSH_ENABLE == TRUE)
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogFlushInfo_t  TraceLogFlushInfo  = {0};
    #endif
    PlacementMgr_t *plmtMgr;
    WrBuffInfo_t buffInfo;
    FioReq_t *pReq;
    CSTR     ruType[2] = {"RU", "SRU"};
    uint32_t plmtID;
    uint16_t ru, ssdIdx, hostCmdId = pFlushMsg->xferEntry.hostCmdId;
    uint8_t  stream, puSize;

    while(F_MSG_PCNT)
    {
        plmtID   = F_MSG_PLMT;
        stream   = plmtID % MAX_STREAM_NUM;

        plmtMgr         = &PLMTMGR(plmtID);
        buffInfo.bufIdx = BUFIDX_OF_PLID(plmtID);

        if (buffInfo.bufIdx == BUF_NULL_START || stream >= NORMAL_STREAM_COUNT)
        {
            Debug_Log(cLogHostFlush, cLogDebug, ("[F] NSID|%d cmdID|%d S|%2d No Buffer need to Flush.\n",
                            pFlushMsg->xferEntry.nsId, hostCmdId, stream));
            F_MSG_PLMT++;
            F_MSG_PCNT--;
            continue;
        }

        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= FIO_INTER_RSVD_CNT)
        {
            Debug_Log(cLogHostFlush, cLogDebug, ("[F] No Free Fio\n"));
            return BMSG_CMD_HALT;
        }

        if ((gBufferXferCnt) || (gWrBufInfo[buffInfo.bufIdx].infRCnt != 0))
        {
            Debug_Log(cLogHostFlush, cLogDebug, ("[F] Wait Xfer Done. gBufferXferCnt|%d\n", gBufferXferCnt));
            return BMSG_CMD_HALT;
        }

        if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) return BMSG_CMD_HALT;

        #if (VPINFO_ENABLE == TRUE)
        puSize               = plmtMgr->validPlInfo[plmtMgr->puIdx].cnt * TLC_VALID_ADU_PER_PL;
        #else
        puSize               = MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
        #endif
        buffInfo.ofst        = plmtMgr->paaL.ofst;
        buffInfo.cnt         = puSize - plmtMgr->paaL.ofst;

        if (GC_CHK_ACT())  GC_AddQosCnt(QOS_HOST_CHECK, buffInfo.cnt);

        Debug_Log(cLogMediaBuffer, cLogDebug, ("[PLMT] SRU|0x%4x Flush DC|%02d\n", plmtMgr->paaL.ru, buffInfo.cnt));
        PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, buffInfo.cnt);

        ru   = plmtMgr->paaL.ru;
        pReq = PlmtCtrl_SetHostFio(plmtID, plmtMgr, ru, buffInfo.bufIdx);
        pReq->cmdIdx = hostCmdId;

        MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(stream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * buffInfo.cnt);
        MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
        P2L_UpdatePba(plmtID, plmtMgr, ru, stream);

        #if(RAM_DRIVE == FALSE)
            Buffer_OrderFlushReq(pReq, stream);
        #else
            PlmtCtrl_ProcWriteCmplt(pReq);
        #endif

        BUFIDX_OF_PLID(plmtID) = BUF_NULL_START;
        plmtMgr->paaL.ofst     = 0;
        PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);
        pFlushMsg->fh.flushissue++;

        F_MSG_PLMT++;
        F_MSG_PCNT--;

        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogFlushInfo.bufXferCnt         = gBufferXferCnt;
        TraceLogFlushInfo.paaL.ru            = ru;
        TraceLogFlushInfo.stream             = stream;
        TraceLogFlushInfo.bufInfo            = buffInfo;
        TraceLogFlushInfo.hostCmdId          = hostCmdId;
        TRACELOG_RECORD_INFO(cTrFlushinfo, &TraceLogFlushInfo, sizeof(TraceLogFlushInfo_t));
        #endif
    }

    BufferMsg_PushTail(BMSG_POOL_HOSTFLUSH_ORDER_CQ, (BufferMsg_t* )pFlushMsg);
    return BMSG_CMD_COMPLETE;

    #else
    PlmtCtrl_SendCQ(cLutOpFlush, hostCmdId);
    BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t* )pFlushMsg);
    return BMSG_CMD_COMPLETE;
    #endif
}

DRAM_CODE tBMSG_CMD_STATUS PlmtCtrl_ShutDownFlush(LutAdminCmdMsg_t* pMsg, uint8_t type)
{
    PlmtBufMgr_t *plmtBufMgr;
    PlacementMgr_t *plmtMgr;
    WrBuffInfo_t buffInfo;
    FioReq_t *pReq;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogFlushInfo_t         TraceLogFlushInfo       = {0};
    TraceLogShutDownBuffHost_t traceLogShutDownBuffHost = {0};
    #endif
    uint32_t plmtID, cnt, gcCheckPuAct = GC_CHK_ACT();
    uint16_t ru, dieCnt, plmPU, wlCurr, wlExtra = 0, wlDummy;
    uint16_t puSize, stream, parityPuCnt;
    uint16_t maxPuCnt, startPu, endCnt;

    stream = pMsg->sts.shutdown.stream;

    while (stream < GC_STREAM_ID)
    {
        cnt     = 0;
        plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);

        if (IS_CUR_PLMT_NEW(plmtID))
        {
            stream++;
            continue;
            // return BMSG_CMD_COMPLETE;
        }
        plmtMgr     = &PLMTMGR(plmtID);
        plmtBufMgr  = &PLMT_BUFFMGR(plmtID);
        wlDummy     = (type)? NUM_FLUSH_EXTRA_WL : 2;

            // 1. total Die count used for P2L and Dummy;
        if (pMsg->sts.shutdown.count == 0)
        {
            wlCurr = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
            if ((wlCurr + wlDummy - 1) >= NAND_LAST_WL) // NAND_LAST_WL
            {
                wlExtra  = (gNfInfo.numWl - wlCurr);
                gShutdownInfo.status = SHUTDOWN_HOST_CLOSE;
            }
            else
            {
                wlExtra  = wlDummy;
                gShutdownInfo.status = SHUTDOWN_HOST_HALF;
            }

            maxPuCnt = gBadDieInfo[stream].maxDieCnt;
            startPu  = gBadDieInfo[stream].firstDataDie;
            endCnt   = 0;
            while(startPu != plmtMgr->puIdx)
            {
                if((CHK_PU_VALID(startPu, stream)) && (startPu != gBadDieInfo[stream].raidDie))
                {
                    endCnt++;
                }
                startPu++;
            }
            pMsg->sts.shutdown.count = (wlExtra * maxPuCnt - endCnt - P2L_RSV_PU_NUM);
            Debug_Log( cLogMediaFtlLut, cLogInfo, ("[SHUT] P2L S|%2d SRU|0x%4X PG|0x%3X PU|0x%3X O|%2d MC|%3d EC|%3d DC|%3d E|%d Sts|%2d\n",
                stream, plmtMgr->paaL.ru, plmtMgr->paaL.page, plmtMgr->puIdx, plmtMgr->paaL.ofst,
                maxPuCnt, endCnt, pMsg->sts.shutdown.count, wlExtra, gShutdownInfo.status)); // 2 for Half, 4 for close

            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            traceLogShutDownBuffHost.stream     = stream;
            traceLogShutDownBuffHost.sru        = plmtMgr->paaL.ru;
            traceLogShutDownBuffHost.page       = plmtMgr->paaL.page;
            traceLogShutDownBuffHost.puIdx      = plmtMgr->puIdx;
            traceLogShutDownBuffHost.ofst       = plmtMgr->paaL.ofst;
            traceLogShutDownBuffHost.maxPuCnt   = maxPuCnt;
            traceLogShutDownBuffHost.endCnt     = endCnt;
            traceLogShutDownBuffHost.sdCount    = pMsg->sts.shutdown.count;
            traceLogShutDownBuffHost.wlExtra    = wlExtra;
            traceLogShutDownBuffHost.status     = gShutdownInfo.status;
            TRACELOG_RECORD_INFO(cTrShutdownHost, &traceLogShutDownBuffHost, sizeof(TraceLogShutDownBuffHost_t));
            #endif

            if (gDummyVac[stream]) // P2L
            {
                PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, gDummyVac[stream]);
                gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gDummyVac[stream];
                gDummyVac[stream] = 0;
            }
        }
        dieCnt = pMsg->sts.shutdown.count;

        while (dieCnt)
        {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            uint32_t raidBool = (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= RAID_REQ_RSVD_PLP);
            if ( ((plmtBufMgr->alocIdx == BUF_NULL_START) && (gWrBufCnt == 0)) ||
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT) || (gBufferCount[cBuffUpdateVac] >= (QBUFFER_DEPTH - 1)) ||
                (raidBool) )
        #else
            if ( ((plmtBufMgr->alocIdx == BUF_NULL_START) && (gWrBufCnt == 0)) ||
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT) || (gBufferCount[cBuffUpdateVac] >= (QBUFFER_DEPTH - 1)))
        #endif
            {
                pMsg->sts.shutdown.stream = stream;
                pMsg->sts.shutdown.count  = dieCnt;

                if (cnt)
                {
                    PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, cnt);
                    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= cnt;
                    cnt = 0;
                }
                if (plmtBufMgr->alocIdx == BUF_NULL_START)
                {
                    PlmtCtrl_CheckHoldBuf(plmtMgr->puIdx);
                }
                return BMSG_CMD_HALT;
            }

            // 2. fill 5 WL dummy;
            #if (VPINFO_ENABLE == TRUE)
            uint32_t vpInfo, vpCnt;
            vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmtMgr->puIdx);
            vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
            puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
            #else
            puSize = MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
            #endif
            ru              = plmtMgr->paaL.ru;
            buffInfo.bufIdx = (plmtBufMgr->alocIdx == BUF_NULL_START) ?
                BUFFER_ALLOC(plmtBufMgr, ((plmtMgr->paaL.page << RU_BITS) | ru), plmtMgr->puIdx, gcCheckPuAct) : plmtBufMgr->alocIdx;
            buffInfo.ofst   = plmtMgr->paaL.ofst;
            buffInfo.cnt    = puSize - plmtMgr->paaL.ofst;

            cnt += buffInfo.cnt;
            if (cnt > VAC_UPDATE_SIZE)
            {
                PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, cnt);
                gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= cnt;
                cnt = 0;
            }
            pReq = PlmtCtrl_SetHostFio(plmtID, plmtMgr, ru, buffInfo.bufIdx);
            pReq->cmdIdx = U16_MAX;

            MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(stream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * buffInfo.cnt);
            MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), gAuxDtcmBuff, sizeof(Aux_t) * puSize);

            if (plmtMgr->paaL.ofst != 0)
            {
                P2L_UpdatePba(plmtID, plmtMgr, ru, stream); // copy pba, data;
                gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt += buffInfo.cnt;
            }
            #if (VPINFO_ENABLE == TRUE)
            else if (vpCnt == 3) gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= TLC_VALID_ADU_PER_PL;
            #endif

            Buffer_OrderFlushReq(pReq, stream);

            BUFIDX_OF_PLID(plmtID)  = BUF_NULL_START;
            plmtMgr->paaL.ofst      = 0;

            if ((dieCnt == 1) && (cnt > 0)) //pure Dummy
            {
                PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, cnt);
                gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= cnt;
                cnt = 0;
            }
            PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);

            dieCnt--;
        }

        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogFlushInfo.paaL       = plmtMgr->paaL;
        TraceLogFlushInfo.stream     = stream;
        TraceLogFlushInfo.bufInfo    = buffInfo;
        TraceLogFlushInfo.plmtID     = plmtID;
        TraceLogFlushInfo.startPu    = startPu;
        TRACELOG_RECORD_INFO(cTrFlushinfo, &TraceLogFlushInfo, sizeof(TraceLogFlushInfo_t));
        #endif

        // 3. fill P2L 2 Die;
        if (plmtMgr->paaL.page != 0)
        {
            P2L_ShutdownP2L(plmtMgr, plmtID, stream, TRUE);
        }
        pMsg->sts.shutdown.count = 0;
        stream++;
    }
    return BMSG_CMD_COMPLETE;
}

DRAM_CODE tBMSG_CMD_STATUS PlmtCtrl_CloseOpenWL(IpcCloseWL_t* pMsg)
{
    // Check WL in every die state -> flush / dummy flush

    PlacementMgr_t* plmtMgr;
    PlmtBufMgr_t*   plmtBufMgr;
    RaidReq_t*      pRaidReq = NULL;
    FioReq_t*       pReq;
    WrBuffInfo_t    buffInfo;
    uint32_t        plmtID, targetstream, puSize, ru, gcCheckPuAct = GC_CHK_ACT();
    bool            waitFlush = FALSE;

    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) return BMSG_CMD_HALT;
    for (uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        pRaidReq = gRaidReqInfo->head[stream];

        while (pRaidReq != NULL)
        {
            if ((pRaidReq->sRuIdx == pMsg->sru) && (pRaidReq->wlIdx == pMsg->wl))
            {
                targetstream = stream;
                waitFlush    = TRUE;
                D_PRINTF("[RAID] RaidReq sRu.wl.Group|%X.%X.%d Stream|%d core|%d reqD|%d\n", pMsg->sru, pMsg->wl, pRaidReq->raidGroup, targetstream, pMsg->core, gRaidReqBuf[pRaidReq->raidGroup].reqDoneCnt);
                break;
            }
            pRaidReq = pRaidReq->next;

            if (pRaidReq == NULL)
            {
                Debug_Log(cLogFtl ,cLogInfo, ("[RAID] no RaidReq with sRu.wl|%3d.%3d stream|%d core|%d\n", pMsg->sru, pMsg->wl,stream, pMsg->core));
            }
        }
    }

    if (waitFlush == TRUE)
    {
        plmtID     = CURR_PLMT_PU_ID * MAX_STREAM_NUM + targetstream;
        plmtMgr    = &PLMTMGR(plmtID);
        plmtBufMgr = &PLMT_BUFFMGR(plmtID);

        if (targetstream != GC_STREAM_ID)
        {
            if ((plmtMgr->paaL.ru == pMsg->sru) && ((plmtMgr->paaL.page / gNfInfo.numProgUnit) == pMsg->wl))
            {
                if (gWrBufCnt && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT) && (gBufferCount[cBuffUpdateVac] < (QBUFFER_DEPTH - 1)))
                {
                    #if (VPINFO_ENABLE == TRUE)
                    puSize = plmtMgr->validPlInfo[plmtMgr->puIdx].cnt * TLC_VALID_ADU_PER_PL;
                    #else
                    puSize = MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
                    #endif
                    ru = plmtMgr->paaL.ru;

                    if (plmtBufMgr->alocIdx == BUF_NULL_START)
                    {
                        buffInfo.bufIdx = BUFFER_ALLOC(plmtBufMgr, ((plmtMgr->paaL.page << RU_BITS) | ru), plmtMgr->puIdx, gcCheckPuAct);
                        D_PRINTF("CloseWL aloc buf|%d curpu|%d newwww\n", buffInfo.bufIdx, plmtMgr->puIdx);
                    }
                    else
                    {
                        buffInfo.bufIdx = plmtBufMgr->alocIdx;
                        D_PRINTF("CloseWL aloc buf|%d curpu|%d openn\n", buffInfo.bufIdx, plmtMgr->puIdx);
                        if (gWrBufInfo[buffInfo.bufIdx].infRCnt != 0)
                        {
                            D_PRINTF("CloseWL aloc buf|%d Hit wait infRCnt|%d\n", buffInfo.bufIdx, gWrBufInfo[buffInfo.bufIdx].infRCnt);
                            if (pMsg->core == 3)
                            {
                                FioReq_t* pRMWReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
                                D_PRINTF("CloseWL wait inf SRU|0x%4X wl|%d buff|%d infRCnt|%d cnt|%d pop push, proc next check \n", pMsg->sru, pMsg->wl, buffInfo.bufIdx, gWrBufInfo[buffInfo.bufIdx].infRCnt, gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY]);
                                FIO_PopReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                                FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                                return BMSG_CMD_HALT;
                            }
                            return BMSG_CMD_POSTPONE;
                        }
                    }
                    buffInfo.ofst   = plmtMgr->paaL.ofst;
                    buffInfo.cnt    = puSize - plmtMgr->paaL.ofst;

                    PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, buffInfo.cnt);

                    pReq = PlmtCtrl_SetHostFio(plmtID, plmtMgr, ru, buffInfo.bufIdx);
                    pReq->cmdIdx = U16_MAX;

                    MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(targetstream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * buffInfo.cnt);
                    MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), gAuxDtcmBuff, sizeof(Aux_t) * puSize);

                    if (plmtMgr->paaL.ofst != 0)
                    {
                        P2L_UpdatePba(plmtID, plmtMgr, ru, targetstream); // copy pba, data;
                    }
                    else
                    {
                        gP2LInfo[P2L_INFO_ID(targetstream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -=  MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
                    }

                    Buffer_OrderFlushReq(pReq, targetstream);

                    BUFIDX_OF_PLID(plmtID)  = BUF_NULL_START;
                    plmtMgr->paaL.ofst      = 0;
                    PlmtCtrl_GetFreePage(plmtMgr, plmtID, targetstream, TRUE);
                    D_PRINTF("w send flush SRU|0x%4X wl|%d Pu|%d buf|%d\n",plmtMgr->paaL.ru, pMsg->wl, pReq->reqHdr.die, buffInfo.bufIdx);
                }
            }
            else if (pMsg->core == 3)//RMW case
            {
                uint32_t paaL    = pMsg->sru | ((pMsg->wl * (gNfInfo.numProgUnit)) << RU_BITS);
                //check buffidx, wait inf
                for (uint16_t buffIdx = BUF_WR_START; buffIdx < WBUFFER_ENTRY_COUNT; buffIdx++)
                {
                    if ((gBuffEntry[buffIdx].sts == BUF_STS_FLUSH) && (gWrBufInfo[buffIdx].infRCnt != 0))
                    {
                        FioReq_t* pRMWReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
                        D_PRINTF("CloseWL wait inf SRU|%4X WL|%X buff|%d infRCnt|%d cnt|%d pop push, proc next check \n", pMsg->sru, pMsg->wl, buffIdx, gWrBufInfo[buffIdx].infRCnt, gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY]);
                        FIO_PopReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                        FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pRMWReq);
                        return BMSG_CMD_HALT;
                    }
                }
            }
        }
        else
        {
            if ((plmtMgr->paaL.ru == pMsg->sru) && ((plmtMgr->paaL.page / gNfInfo.numProgUnit) == pMsg->wl))
            {
                PlmtCtrl_CloseGcSingleWL();
            }
        }
        return BMSG_CMD_POSTPONE;
    }

    for (uint32_t idx = 0; idx < RAID_MAX_REQ_NUM; idx++)
    {
        if ((gRaidReqBuf[idx].sRuIdx == pMsg->sru) &&
            (gRaidReqBuf[idx].wlIdx == pMsg->wl) &&
            (gRaidReqInfo->tail[RAID_REQ_POOL_FREE] != &gRaidReqBuf[idx]) &&
            (gRaidReqBuf[idx].next == NULL))
        {
            Debug_Printf("[OPEN] wait flush SRU|0x%4X wl|%d\n",pMsg->sru,pMsg->wl);
            return BMSG_CMD_POSTPONE;
        }
    }
    smRaidFlushDoneBmp[pMsg->core] = FALSE;
    D_PRINTF("clr raid flush done bitmap core|%d SRU|0x%4X wl|%d\n",pMsg->core,pMsg->sru,pMsg->wl);
    uint32_t* ptr = (uint32_t*)&smRaidFlushDoneBmp;
    Debug_Printf("CLR smRaidFlushDoneBmp|%x\n",(uint32_t)*ptr);

    return BMSG_CMD_FREE;
}

//-----------------------------------------------------------------------------
/**
    Push ru to free pool

    @param[in]  Msg from LUT Core
**/
//-----------------------------------------------------------------------------
tBMSG_CMD_STATUS PlmtCtrl_ReleaseBlock(IpcReleaseBlock_t* pMsg)
{
    GcInfInfo_t* pInfBuf = NULL;
    CSTR pool[2]   = {"REL", "WFR"};
    uint32_t puId  = SRU_PU_ID, ru  = pMsg->sru, destPool = RU_STATE_FREE;
    uint8_t  idx, sort = RU_SORT_EC;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRelBlkInfo_t    TraceLogRelBlkInfo = {0};
    #endif

    if((ru < SI_SLC_RU_PER_PU) || (ru > gNfInfo.numBlockLogical))
    {
        Debug_Log(cLogFtl ,cLogInfo,("[BUFF] Relase sru|0x%x\n", ru));
        ASSERT(0);
    }
#if (FRC_ENABLE == TRUE)
    if (SRU_NODE_DONE(ru) == FALSE)
    {
        SRU_NODE_DONE(ru) = TRUE;
    }
    else
#endif
    {
        //Check this ru can be release
        if (GC_INF_BUF_FAST_PEEK() != GC_MAX_INF_RU_CNT)
        {
            for (idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
            {
                pInfBuf = GC_GET_INF_PTR_FROM_IDX(idx);
                if ((pInfBuf->srcRu == ru) && ((pInfBuf->readCnt != 0) || !pInfBuf->srcDone))
                {
                    if (GC_CHK_ACT() && (gGcStateInfo.srcRu == ru)) gP2LCheck.b.forceDone = TRUE;
                    destPool = RU_STATE_WFR;
                    sort     = RU_SORT_TAIL;
                }
            }
        }

        SRU_NODE_DONE(ru) = FALSE;
        if (PlmtCtrl_PushRu(ru, destPool, sort) == FALSE)
        {
            Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4x %3s A|%4d F|%4d\n",ru,
                                         ((destPool == RU_STATE_FREE)? pool[0] : pool[1]), PU_AVAILABLE_RU_CNT(), PU_POOL_CNT(puId, RU_STATE_FREE)));

            //Tracelog
            #if (BUF_TRACELOG_ENABLE)
            TraceLogRelBlkInfo.ru        = ru;
            if (strcmp(((destPool == RU_STATE_FREE)? pool[0] : pool[1]), "REL") == 0)    TraceLogRelBlkInfo.PoolType = 0;
            else                                                                         TraceLogRelBlkInfo.PoolType = 1;
            TraceLogRelBlkInfo.RuCnt     = PU_AVAILABLE_RU_CNT();
            TraceLogRelBlkInfo.RuListCnt = PU_POOL_CNT(puId, RU_STATE_FREE);

            TRACELOG_RECORD_INFO(cTrReleaseBlk, &TraceLogRelBlkInfo, sizeof(TraceLogRelBlkInfo_t));
            #endif
        }
    }

    return BMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    Push ru to gc candidate pool when vac < threshold

    @param[in]  Msg from LUT Core
    @param[out] Command complete
**/
//-----------------------------------------------------------------------------
tBMSG_CMD_STATUS PlmtCtrl_PushBlockToCand(IpcPushCandBlock_t* pMsg)
{
    uint32_t ru  = pMsg->sru, destPool, puId = SRU_PU_ID;
    uint32_t state = SRU_NODE_ST(ru), lm = pMsg->lm;

    if (state != RU_STATE_GC && state != RU_STATE_FREE)
    {
        uint8_t  stream = SRU_NODE_STRM(ru);

        destPool = ((lm == 1)? RU_STATE_GC_CANDIDATE_LOW : RU_STATE_GC_CANDIDATE_MID) + stream;

        if (state == destPool)
        {
            return BMSG_CMD_COMPLETE;
        }

        if ((ru < SI_SLC_RU_PER_PU) || (ru > gNfInfo.numBlockLogical))
        {
            Debug_Log(cLogFtl ,cLogInfo,("[BUFF] Error SRU|0x%4x\n", ru));
            ASSERT(0);
        }

        PlmtCtrl_PushRu(ru, destPool, RU_SORT_TAIL);
    }
    else
    {
        Debug_Log(cLogFtl ,cLogInfo,("[BUFF] SRU|0x%4x state|%3d can't push to GC candidate\n", ru, state));
    }

    return BMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    Push ru to gc candidate pool directly

    @param[in]  Msg from LUT Core
    @param[out] Command complete
**/
//-----------------------------------------------------------------------------
tBMSG_CMD_STATUS PlmtCtrl_PushBlockDirectly(IpcPushCandBlock_t* pMsg)
{
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    uint32_t    time = 0, pool, sru, poolCnt;

    for (pool = RU_STATE_OPEN; pool <= RU_STATE_GC; pool++)
    {
        uint32_t destPool, stream;

        if ((pool < RU_STATE_GC_CANDIDATE_MID) && (pool >= RU_STATE_CLOSE))
        {
            stream   = pool - RU_STATE_CLOSE;
            destPool = RU_STATE_GC_CANDIDATE_MID + stream;
        }

        sru     = PU_POOL_HEAD(SRU_PU_ID, pool);
        poolCnt = PU_POOL_CNT(SRU_PU_ID, pool);

        while (poolCnt--)
        {
            SRU_NODE_AFTER_FORMAT(sru)  = TRUE;

            if (pool < RU_STATE_CLOSE)
            {
                //Tracelog
                TraceLogGcCommonInfo_t traceLogInfo = {0};

                traceLogInfo.dw[0] = sru;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrFormatMultiAtOpen, &traceLogInfo, sizeof(uint32_t));
                #endif

                Debug_Log(cLogFtl ,cLogInfo,("[PLMT] SRU|0x%4x wait do GC\n", sru));
                SRU_NODE_ERR_ST(sru) = GC_ERROR_ML;
            }

            if ((pool < RU_STATE_GC_CANDIDATE_MID) && (pool >= RU_STATE_CLOSE))
            {
                PlmtCtrl_PushRu(sru, destPool, RU_SORT_TAIL);
                sru = PU_POOL_HEAD(SRU_PU_ID, pool);
            }
            else
            {
                sru = SRU_NODE_NEXT(sru);
            }
        }
    }

    pool = RU_STATE_WFF;

    while (PU_POOL_CNT(SRU_PU_ID, pool))
    {
        sru = PU_POOL_HEAD(SRU_PU_ID, pool);

        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = sru;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrFormatAtWff, &traceLogInfo, (sizeof(uint32_t)));
        #endif

        RU_PopPushList((RU_STATE_GC_CANDIDATE_LOW + SRU_NODE_STRM(sru)), sru, RU_SORT_TAIL);
        Debug_Log(cLogFtl ,cLogInfo,("[PLMT] SRU|0x%4x at WFF POOL\n", sru));
    }

    time = HalTimer_GetElapsedTimeUsec(tick);

    Debug_Log(cLogFtl ,cLogInfo,("[PLMT] Push all close block to gc candidate end, time|%d us\n", (uint32_t)time));

    return BMSG_CMD_COMPLETE;
}
//-----------------------------------------------------------------------------
/**
    Push ru to free pool directly

    @param[in]  Msg from LUT Core
    @param[out] Command complete
**/
//-----------------------------------------------------------------------------
tBMSG_CMD_STATUS PlmtCtrl_PushBlockFree(IpcPushCandBlock_t* pMsg)
{
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    uint32_t    time = 0, pool, sru, ruCnt;

    for (pool = RU_STATE_OPEN; pool <= RU_STATE_GC; pool++)
    {
        uint32_t destPool = RU_STATE_FREE;

        #if (TCG_ENABLE)
        if (pMsg->opCode != cBufferOpSanitizeToFree)
        #endif
        {
            if (pool < RU_STATE_CLOSE)
            {
                uint32_t stream = pool - RU_STATE_OPEN;
                ruCnt = PU_POOL_CNT(SRU_PU_ID, pool);

                sru = PU_POOL_HEAD(SRU_PU_ID, pool);

                while (ruCnt)
                {
                    SRU_NODE_ERR_ST(sru)        = GC_ERROR_ML;
                    SRU_NODE_AFTER_FORMAT(sru)  = TRUE;
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = stream;
                    traceLogInfo.dw[1] = sru;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrFormatAtOpen, &traceLogInfo, (sizeof(uint32_t) * 2));
                    #endif

                    Debug_Log(cLogFtl ,cLogInfo,("[PLMT] S|%d SRU|0x%4x wait do GC\n", stream, sru));

                    sru = SRU_NODE_NEXT(sru);
                    ruCnt--;
                }

                continue;
            }
            else if (pool == RU_STATE_GC)
            {
                ruCnt = PU_POOL_CNT(SRU_PU_ID, pool);
                sru   = PU_POOL_HEAD(SRU_PU_ID, pool);

                while (ruCnt)
                {
                    SRU_NODE_ERR_ST(sru)        = GC_ERROR_ML;
                    SRU_NODE_AFTER_FORMAT(sru)  = TRUE;

                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = sru;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrFormatAtGc, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogFtl ,cLogInfo,("[PLMT] SRU|0x%4x already in GC\n", sru));

                    sru = SRU_NODE_NEXT(sru);
                    ruCnt--;
                }

                continue;
            }
        }

        while (PU_POOL_CNT(SRU_PU_ID, pool))
        {
            sru = PU_POOL_HEAD(SRU_PU_ID, pool);
            #if (TCG_ENABLE)
            if (SRU_NODE_TCG(sru))
            {
                SRU_NODE_AFTER_FORMAT(sru) = TRUE;
                RU_PopPushList(RU_STATE_TCGFMT, sru, RU_SORT_TAIL);
                Debug_Log(cLogFtl ,cLogInfo,("[PLMT] FMT Push SRU|%x To TCG\n", sru));
            }
            else
            #endif
            {
                SRU_NODE_AFTER_FORMAT(sru) = FALSE;
                RU_PopPushList(RU_STATE_FREE, sru, RU_SORT_EC);
            }
        }
        Debug_Log(cLogFtl ,cLogInfo,("[PLMT] pool:%d block cnt|%d\n", pool, PU_POOL_CNT(SRU_PU_ID, pool)));
    }

    //Check wff & Leak pool
    pool = RU_STATE_WFF;

    while (pool != RU_STATE_MAX)
    {
        ruCnt = PU_POOL_CNT(SRU_PU_ID, pool);

        while (ruCnt--)
        {
            sru = PU_POOL_HEAD(SRU_PU_ID, pool);

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = sru;
            traceLogInfo.dw[1] = pool;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrFormatWffOrLeakToFree, &traceLogInfo, (sizeof(uint32_t) * 2));
            #endif

            Debug_Log(cLogFtl ,cLogInfo,("[PLMT] Push SRU|0x%04x To Free OriPool|%d\n", sru, pool));

            if (pool == RU_STATE_WFF)
            {
                RU_PopPushList((RU_STATE_GC_CANDIDATE_LOW + SRU_NODE_STRM(sru)), sru, RU_SORT_TAIL);
            }
            else
            {
                RU_PopPushList(RU_STATE_FREE, sru, RU_SORT_EC);
            }
        }

        pool = (pool == RU_STATE_WFF) ? RU_STATE_LEAK : RU_STATE_MAX;
    }
    // ----------------------- SRU PUSH TO GC -----------------------//
    #if (TCG_ENABLE)
    ruCnt = PU_POOL_CNT(SRU_PU_ID, RU_STATE_TCGFMT);
    while (ruCnt--)
    {
        sru = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_TCGFMT);
        #if (TCG_ENABLE)
        if (pMsg->opCode == cBufferOpSanitizeToFree)
        {
            PlmtCtrl_PushRu(sru, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
            Debug_Log(cLogFtl ,cLogInfo,("[SANITIZE] TCG Push SRU|%x To GC\n", sru));
        }
        else
        #endif
        {
            RU_PopPushList((RU_STATE_GC_CANDIDATE_LOW + SRU_NODE_STRM(sru)), sru, RU_SORT_TAIL);
            Debug_Log(cLogFtl ,cLogInfo,("[PLMT] TCG Push SRU|%x To GC\n", sru));
        }
    }
    #endif

    #if (TCG_ENABLE)
    if (pMsg->opCode == cBufferOpSanitizeToFree)
    {
        if (gForceStopGc == TRUE)
        {
            gForceStopGc = gGcStateInfo.forceStopGc = FALSE;
            PlmtCtrl_CheckGcTrigger();
        }
    }
    #endif

    smNvmeCreateCPU[cCoreBuffer] = cCoreService;
    time = HalTimer_GetElapsedTimeUsec(tick);
    Debug_Log(cLogFtl ,cLogInfo,("[PLMT] Push all close block to Free  end, time|%d us cnt:%d\n", (uint32_t)time, PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE)));
    return BMSG_CMD_COMPLETE;
}

void PlmtCtrl_SetZeroBuffer(uint32_t nsId, uint32_t dw10)
{
    uint64_t copySrc, copyDest;
    uint32_t Xorcnt = 0, XorSrc = SUP_NUM_OF_NAMESPACES, runCount = 0, lbaf, pi, pil;
    bool     bTimeout = FALSE;

    lbaf = (dw10 == DWORD_MASK) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].LBAF : (dw10 & 0x0000000F);
    pi   = (dw10 == DWORD_MASK) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].PI   : (dw10 & 0x000000E0);
    pil  = (dw10 == DWORD_MASK) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].PIL  : (dw10 & 0x00000100);

    while ((!XOR_CQ_FREE_FASTPEEK()) || (!HalXor_GetAvailableQueueEntry(pXorQueueMgr)))
    {
        Debug_Log(cLogCommon, cLogInfo,("XOR Queue Full\n"));
        continue;
        Mrvl_WaitUntil((runCount), 160000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError,("Zero Buffer Init TIMEOUT    nsId|%d\n", nsId));
            ASSERT(FALSE);
        }
    }

    // DLFEAT = 0x01 (deallocate as 0), current setting
    MEM_CLR(smZeroBufAddr[XorSrc], CACHE_MAXIMUM_SIZE);
    if (pi)
    {
        if (pil == 0) // cNvmeDpcLastEightBytes
        {
            MEM_SET(smZeroBufAddr[XorSrc] + DeviceDataFormat_GetHlbuTotalSize(lbaf) - 8, DWORD_MASK, 8);
        }
        else          // cNvmeDpcFirstEightBytes
        {
            MEM_SET(smZeroBufAddr[XorSrc] + DeviceDataFormat_GetLbaDataSize(lbaf), DWORD_MASK, 8);
        }
    }

    // DLFEAT = 0x02 (deallocate as F)
    // Deallocate has nothing to do with the value of PI & PIL, still all F.

    Xorcnt   = DeviceDataFormat_GetHlbuTotalSize(lbaf);
    copySrc  = HalCpu_GetAxiAddr((uint64_t)(smZeroBufAddr[XorSrc]));
    copyDest = HalCpu_GetAxiAddr((uint64_t)(smZeroBufAddr[nsId]));
    Error_t error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, Xorcnt, 1, 0, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, 0, 0, XOR_AES_ENCRYPT, (nsId + 1));

    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
}

//-----------------------------------------------------------------------------
/**
    Push ru to gc error pool according to error type

    @param[in]  Msg from LUT Core
    @param[out] Command complete
**/
//-----------------------------------------------------------------------------
DRAM_CODE tBMSG_CMD_STATUS PlmtCtrl_PushBlockToError(IpcPushErrorBlock_t *pMsg)
{
    uint16_t puId, sRu;
    uint8_t state;
    uint8_t hLPool;
    uint8_t destPool;

    puId = SRU_PU_ID;
    sRu = pMsg->ru;
    state = SRU_NODE_ST(sRu);
    hLPool = pMsg->hLPool;

    if ((state >= RU_STATE_CLOSE) && (state < RU_STATE_GC))
    {
        destPool = (hLPool) ? RU_STATE_ERROR_MIDDLELOW : RU_STATE_ERROR_HIGH;

        if (state == destPool)
        {
            return BMSG_CMD_COMPLETE;
        }

        if ((sRu < SI_SLC_RU_PER_PU) || (sRu > gNfInfo.numBlockLogical))
        {
            Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Error SRU|0x%4x\n", sRu));
            ASSERT(0);
        }

        PlmtCtrl_PushRu(sRu, destPool, RU_SORT_TAIL);
        Debug_Log(cLogFtl, cLogInfo, ("[BUFF] SRU|0x%4x state|%3d push to GC error pool[%d]\n", sRu, state, destPool));

        if (pMsg->mark)
        {
            PU_RU_NODE_BAD(pMsg->puId, pMsg->ru) = 1;
            PlmtCtrl_SetBadBlock(cNpdError, pMsg->puId, pMsg->plane, pMsg->ru);
            Debug_Log(cLogFtl, cLogInfo, ("[BUFF] PU|%3x RU|0x%4x PL|%1x Mark set Bad Block\n",pMsg->puId, pMsg->ru, pMsg->plane));
        }
        PlmtCtrl_CheckGcTrigger();
    }
    else
    {
        SRU_NODE_ERR_ST(sRu) = (hLPool) ? GC_ERROR_ML : GC_ERROR_H;
        Debug_Log(cLogFtl, cLogInfo, ("[BUFF] SRU|0x%4x state|%3d can't push to GC error pool\n", sRu, state));
    }

    return BMSG_CMD_COMPLETE;
}

DRAM_CODE uint8_t PlmtCtrl_ShutDownSkip(uint8_t stream)
{
    PlacementMgr_t *plmtMgr;
    PlacementMgr_t plmtMgrOld;
    uint32_t plmtID;
    uint8_t  skip = TRUE;
    uint8_t endStream = (stream == HOST_STREAM_ID_START) ? GC_STREAM_ID : (GC_STREAM_ID + 1);

    for (uint8_t streamId = stream; streamId < endStream; streamId++)
    {
        plmtID  = PLMTID(CURR_PLMT_PU_ID, streamId);
        plmtMgr = &PLMTMGR(plmtID);

        MEM_COPY(&plmtMgrOld, &SYSINFO->d.PlmtMgr.all[sizeof(PlacementMgr_t) * plmtID], sizeof(PlacementMgr_t));

        if ((plmtMgr->paaL.all32 != plmtMgrOld.paaL.all32) || (plmtMgr->puIdx != plmtMgrOld.puIdx))
        {
            skip = FALSE;
            return skip;
        }

        if (((!SYSINFO->d.FtlData.d.SmMaxEsn) && (smMaxEsn != MAX_ERASE_DONE_CNT)) ||
            (( SYSINFO->d.FtlData.d.SmMaxEsn) && (smMaxEsn != SYSINFO->d.FtlData.d.SmMaxEsn)))
        {
            skip = FALSE;
            return skip;
        }
    }

    return skip;
}

#if (PLP_SERVICE_TEST)
MODULE_SECTION_IDS

FioReq_t* PlmtCtrl_PopPlpFioReq(uint16_t op, uint16_t css, uint32_t cmdIdx, uint8_t raidCmd, uint16_t raidGroup)
{
    FioReq_t *pReq;
    pReq                  = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->pMsgHost        = NULL;
    pReq->reqHdr.op       = op;
    pReq->reqHdr.cpuId    = (_CLUSTER_ * 4 + _CORE_);
    // pReq->sq.ssdList      = NULL;
    pReq->sq.css          = css;
    pReq->sq.flag         = FIO_F_NO_MKERR;
    pReq->sq.cmdIdx       = cmdIdx;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd      = raidCmd;
    pReq->sq.raidGroup    = raidGroup;
    #endif
    pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];

    return pReq;
}

void PlmtCtrl_PlpCreatSlcPaa(FioReq_t* pReq, Paa_t paa, uint8_t startPlane, uint8_t planeCount, uint16_t sRu)
{
    Paa_t   firstPaa;
    uint8_t paaIdx = 0;

    for (uint8_t pl = startPlane; pl < planeCount; pl++)
    {
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
        paa.b.plane = pl;
        gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx] = paa;
        paaIdx++;
        Debug_Log(cLogSpor, cLogDebug, ("F SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d PG|%3d Pl|%1d B|%4X \n",
            sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block));
    }
}

void PlmtCtrl_PlpSetChCeLun(Paa_t* paa, uint16_t die)
{
    paa->b.lun   = DIE_TO_LN(die);
    paa->b.ce    = DIE_TO_CE(die);
    paa->b.ch    = DIE_TO_CH(die);
}

Paa_t PlmtCtrl_PlpGetPaa(void)
{
    uint16_t   die;
    Paa_t paa;

    paa.all     = 0;
    PlmtCtrl_PlpSetChCeLun(&paa, gPlpSPORInfo.die);
    paa.b.plane = gPlpSPORInfo.plane;
    paa.b.page  = gPlpSPORInfo.page;
    paa.b.block = gPlpSPORInfo.blk;

    return paa;
}
//-----------------------------------------------------------------------------
/**
    Handle Write complete event when SPOR Rebuild

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PlmtCtrl_ProcSporCmplt(FioReq_t* pReq)
{
    FioReq_t*       pParityReq;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*      pHeadReq = NULL;
    #endif
    uint16_t        stream = pReq->plmtID - (pReq->plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM;
    uint16_t        destPage, waitPool, ru;
    if (pReq->reqHdr.status)
    {
        // To Do: raise Plp erro tag
        #if (PLP_SET_BAD_BLOCK)
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Spor Set Bad Block|%01x\n", (pReq->reqHdr.die & (MINISRU_PER_DIE - 1))));
        smSporBadBlkBmp |= BIT((pReq->reqHdr.die & (MINISRU_PER_DIE - 1)));
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }

    if(pReq->reqHdr.op >= cReqMediaRead && pReq->reqHdr.op <= cReqMediaCmdTypeReadEnd) return;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, stream, pReq->plmtID, pReq);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Handle Error event when SPOR Rebuild

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PlmtCtrl_ProcSporError(FioReq_t* pReq)
{
    FioReq_t*       pParityReq;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*      pHeadReq = NULL;
    #endif
    uint16_t        stream = pReq->plmtID - (pReq->plmtID / MAX_STREAM_NUM) * MAX_STREAM_NUM;
    uint16_t        destPage, waitPool, ru;
    if (pReq->reqHdr.status)
    {
        #if (PLP_SET_BAD_BLOCK)
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Spor Set Bad Block|%01x\n", (pReq->reqHdr.die & (MINISRU_PER_DIE - 1))));
        smSporBadBlkBmp |= BIT((pReq->reqHdr.die & (MINISRU_PER_DIE - 1)));
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        #if (PLP_FAIL_FACTOR)
        DebugDump_Trigger(MAIN_STOP_PLP_USERDATA, 0, 0, __FILE__, __LINE__);
        #endif
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }

    if(pReq->reqHdr.op >= cReqMediaRead && pReq->reqHdr.op <= cReqMediaCmdTypeReadEnd) return;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, stream, pReq->plmtID, pReq);
    #endif
}
//-----------------------------------------------------------------------------
/**
    Handle Write complete event when PLP

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void PlmtCtrl_ProcPlpWriteCmplt(FioReq_t* pReq)
{
    static uint32_t plpRaidReadCnt = 0;
    uint8_t stream = pReq->stream;
    if (pReq->reqHdr.status)
    {
        // To Do: raise Plp erro tag
        if (pReq->reqHdr.op == cReqMediaReadSlc)
        {
            Debug_Log(cLogSpor, cLogInfo, ("Plp Read Fail|%d\n", pReq->reqHdr.status));
            Buffer_SendPlpMarker(PlpMrkReadFail);
        }
        else
        {
            Debug_Log(cLogSpor, cLogInfo, ("Plp Flush Fail|%d\n", pReq->reqHdr.status));
            Buffer_SendPlpMarker(PlpMrkWriteFail);
        }

        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    gPlpBufferMediaReqCnt--;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t* pHeadReq;
    if(pReq->reqHdr.op == cReqMediaRaidDataOut)
    {
        uint32_t bfrAddrTmp;
        uint32_t bfrAddr = (pReq->sq.bufAddr << SSD_ADDR_SHIFT);
        uint32_t subPageCount = 0;
        uint32_t auCount = 0, auSize, idx, oldBufAdr, newBufAdr, srcAuxAdr, trgAuxAdr, page, plane;
        Paa_t    paa;

        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (stream == BYTE_MASK)
        {
            auSize = gNfInfo.sizeFrag;
        }
        else
        {
            if (stream == GC_STREAM_ID_CLOSE)
            {
                #if (CHECK_VALID_STREAM)
                ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                #endif
                auSize = gStreamSsdSize[gGcCloseRuStream];
            }
            else
            {
                #if (CHECK_VALID_STREAM)
                if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                #endif
                auSize = (stream != GC_STREAM_ID) ? gStreamSsdSize[stream] : gStreamSsdSize[gGcOpenRuStream];
            }
        }
        #else
        auSize = gNfInfo.sizeFrag;
        #endif

        auCount = pReq->sq.paaCnt;
        paa.all = pReq->sq.paaAddr;
        page    = paa.b.page;
        plane   = paa.b.plane;
        // reorganize buffer (delete CRC)
        for (idx = 0; idx < auCount; idx++)
        {
            oldBufAdr = bfrAddr + (idx * (auSize + E2E4KBAUX_CRC_SIZE)) + E2E4KBAUX_CRC_SIZE;
            newBufAdr = bfrAddr + (idx * auSize) - (E2E4KBAUX_CRC_SIZE * NAND_AUS_PER_PAGE * (page * NAND_PLANES + plane));

            // Save TLC Aux data
            if (pReq->sq.raidGroup < RAID_REQ_NUM_BUFF)
            {
                srcAuxAdr = bfrAddr + (idx * (auSize + E2E4KBAUX_CRC_SIZE));
                trgAuxAdr = ((uint32_t)gPlpRaidAuxBuf + (pReq->sq.raidGroup * MAX_AU_CNT_PER_WL * sizeof(Aux_t))); // Head of specific raidGroup
                trgAuxAdr += (((NAND_AUS_PER_PAGE * (page * NAND_PLANES + plane)) + idx) * (sizeof(Aux_t)));
                MEM_COPY((void*)trgAuxAdr, (void*)srcAuxAdr, sizeof(Aux_t));
            }

            // MEM_COPY((void*)newBufAdr, (void*)oldBufAdr, gNfInfo.sizeFrag);
            FTL_CopyBuffer(newBufAdr, oldBufAdr, auSize);
            // if (idx == 0) bfrAddrTmp = newBufAdr;
        }

        // CRC
        // uint32_t crc32 = CalcCrc32((void*)bfrAddrTmp, (pReq->sq.paaCnt) * auSize);
        // Debug_Log(cLogSpor, cLogInfo, ("[RAID] RG|%02x Addr|%x CRC32|%x\n", pReq->sq.raidGroup, bfrAddrTmp, crc32));

        if ((plpRaidReadCnt++ % PLP_MRK_ST_FREQ) == 0) Buffer_SendPlpMarker(PlpMrkRaidRead);
        gPlpBufferRaidReadCnt--;
        return;
    }
    // deal with plp raid flush
    if(pReq->sq.raidCmd == RAID_CMD_XOR)
    {
        gRaidReqBuf[pReq->sq.raidGroup].reqDoneCnt++; // plp write (normal plp data)
        Debug_Log(cLogSpor, cLogDebug, ("Cmplt Cmd==0 Group|%d reqDoneCnt|%d\n", pReq->sq.raidGroup, gRaidReqBuf[pReq->sq.raidGroup].reqDoneCnt));
        pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_PLP];
        while ((pHeadReq != NULL))
        {
            pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_PLP];
            if(pHeadReq->reqDoneCnt == (gSlcBadBlk[gPlpSPORInfo.blk].remainCnt))
            {
                Debug_Log(cLogSpor, cLogDebug, ("Flush Full group|%d Wl|%d sRu|%d\n", pHeadReq->raidGroup, pHeadReq->wlIdx, pHeadReq->sRuIdx));
                Raid_PopReqHead(RAID_REQ_POOL_PLP);
                PlmtCtrl_PlpRaidFlush(pHeadReq, FALSE, stream);
                if ((pHeadReq->wlIdx) % 2 == 0) Buffer_SendPlpMarker(PlpMrkRaidParityOut);
            }
            else {break;}
            pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_PLP];
        }
    }
    else if (pReq->sq.raidCmd == RAID_CMD_PARITYOUT)
    {
        if (pReq->sq.raidGroup < RAID_REQ_NUM_BUFF)
        {
            pHeadReq = &gRaidReqBuf[pReq->sq.raidGroup];
            Debug_Log(cLogSpor, cLogDebug, ("Free Full group|%d Wl|%d sRu|%d\n", pHeadReq->raidGroup, pHeadReq->wlIdx, pHeadReq->sRuIdx));
            Raid_PushReq(RAID_REQ_POOL_FREE, pHeadReq);
        }
        else
        {
            Buffer_SendPlpMarker(PlpMrkPlpRaidWrite);
        }
    }
    else if (pReq->sq.raidCmd == RAID_CMD_XORONLY)
    {
        Debug_Log(cLogSpor, cLogDebug, ("XOR ONLY\n"));
    }
    #endif
    pReq->sq.cmdIdx = 0; // clear cmdIdx
}

void PlmtCtrl_ProcMediaDone(void)
{
    MsgReqCq_t* pMsg;
    FioReq_t*   pReq;
    uint8_t     localQID;

    //if(gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_DONE])
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        while (gMediaReqCnt[idx])
        {
            localQID = cB0Buffer_CqReqDone + idx;

            if ((pMsg = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
            {
                // TODO: Copy pMsg Information to gFioReqBuf[] buffer (PAUL)
                pReq = &gFioReqBuf[pMsg->reqHdr.rid];
                pReq->reqHdr.status = pMsg->reqHdr.status;

                // Debug_Log(cLogMediaBuffer, cLogInfo, ("[Buff] CPL rid|%d\n", pMsg->reqHdr.rid));
                // NOTE: Handle Job Pool by Yourself
                if (BUF_CHECK_CSS(pReq->sq.css))
                {
                    Debug_Log(cLogSpor, cLogInfo, ("css|%d die %d stream %d\n", pReq->sq.css, pReq->reqHdr.die, pReq->plmtID));
                    uint16_t die = pReq->reqHdr.die, stream = pReq->plmtID, flushStream = GET_FLUSH_STREAM(stream);

                    gDieProgCnt[die + MAX_DIE_NUM * flushStream]--;

                    if ((gChkDie[flushStream] == die) && (gDieProgCnt[die + MAX_DIE_NUM * flushStream] < (gMaxDieFlushThres - 1)))
                    {
                        gPauseFlush[flushStream] = FALSE;
                        gChkDie[flushStream]     = WORD_MASK;
                    }
                }

                if (pMsg->reqHdr.status)
                {
                    #if (MEDIA_BYPASS_ASSERT == TRUE)
                    if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
                    {
                        // Record TraceLog
                        TraceLogRecord_MediaUnexpectedError(&pReq->reqHdr, (sizeof(FioReq_t) - 2 * sizeof(uint32_t)));

                        // Enter admin mode
                        DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
                    }
                    #endif

                    gBufferReqErrorFT[pReq->sq.css](pReq);
                }
                else
                {
                    gBufferReqDoneFT[pReq->sq.css](pReq);
                }
                HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                gMediaReqCnt[idx]--;
                // if (gPlpEvent)
                // {
                //     D_PRINTF("[PLMT] css|%02x op|%02x idx|%01x cnt|%04x.%04x\n", pReq->sq.css, pReq->reqHdr.op, idx, gMediaReqCnt[idx], gPlpBufferMediaReqCnt);
                // }
            }
            else break;
        }
    }
}

DRAM_CODE void PlmtCtrl_DieDummy(uint32_t targetstream)
{
    PlacementMgr_t* plmtMgr;
    PlmtBufMgr_t*   plmtBufMgr;
    FioReq_t*       pReq;
    WrBuffInfo_t    buffInfo;
    uint32_t        plmtID, puSize, ru, gcCheckPuAct = GC_CHK_ACT();

    plmtID     = PLMTID(CURR_PLMT_PU_ID, targetstream);
    plmtMgr    = &PLMTMGR(plmtID);
    plmtBufMgr = &PLMT_BUFFMGR(plmtID);

    #if (VPINFO_ENABLE == TRUE)
    puSize = plmtMgr->validPlInfo[plmtMgr->puIdx].cnt * TLC_VALID_ADU_PER_PL;
    #else
    puSize = MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
    #endif

    ru = plmtMgr->paaL.ru;
    buffInfo.bufIdx = (plmtBufMgr->alocIdx == BUF_NULL_START) ?
        BUFFER_ALLOC(plmtBufMgr, ((plmtMgr->paaL.page << RU_BITS) | ru), plmtMgr->puIdx, gcCheckPuAct) : plmtBufMgr->alocIdx;
    buffInfo.ofst   = plmtMgr->paaL.ofst;
    buffInfo.cnt    = puSize - plmtMgr->paaL.ofst;

    if (gcCheckPuAct == TRUE)  GC_AddQosCnt(QOS_HOST_CHECK, buffInfo.cnt);

    PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, buffInfo.cnt);
    // gP2LInfo[P2L_INFO_ID(targetstream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= buffInfo.cnt;

    pReq = PlmtCtrl_SetHostFio(plmtID, plmtMgr, ru, buffInfo.bufIdx);

    pReq->cmdIdx = U16_MAX;

    MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(targetstream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * buffInfo.cnt);
    MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), gAuxDtcmBuff, sizeof(Aux_t) * puSize);

    if (plmtMgr->paaL.ofst != 0)
    {
        P2L_UpdatePba(plmtID, plmtMgr, ru, targetstream); // copy pba, data;
        // gP2LInfo[P2L_INFO_ID(targetstream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt += buffInfo.cnt;
    }
    else
    {
        gP2LInfo[P2L_INFO_ID(targetstream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -=  MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
    }

    Buffer_OrderFlushReq(pReq, targetstream);

    BUFIDX_OF_PLID(plmtID)  = BUF_NULL_START;
    plmtMgr->paaL.ofst      = 0;

    PlmtCtrl_GetFreePage(plmtMgr, plmtID, targetstream, TRUE);
}

void PlmrCtrl_PlpProcBeReq(FioReq_t* pReq, bool procMediaDone)
{
    // Send FIO to BE Directly
    void*      pEntry;
    uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
    uint8_t    localQID;
    bool       success  = FALSE;
    localQID = cBufferB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);

    do
    {
        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
        {
            MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
            gMediaReqCnt[(localQID - cBufferB0_SqIoCmd)]++;
            success = TRUE;
            // D_PRINTF("[SEND] css|%02x op|%02x idx|%01x cnt|%04x.%04x\n", pReq->sq.css, pReq->reqHdr.op, BE_CORE_ID(pReq->reqHdr.die), gMediaReqCnt[(localQID - cBufferB0_SqIoCmd)], gPlpBufferMediaReqCnt);
        }
        else if (procMediaDone)
        {
            Debug_Log(cLogSpor, cLogDebug, ("[BUFFER] No Free IPCC to BE\n"));
            PlmtCtrl_ProcMediaDone();
        }
    }while(!success);
}

bool PlmtCtrl_PlpBlkWrite(uint64_t bAddr, uint32_t aAddr, uint32_t areaIdx, uint8_t stream)
{
    uint16_t paaIdx, startPlane, planeCount, sRu;
    FioReq_t *pReq;
    Paa_t    paa, firstPaa;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (gPlpSPORInfo.die != gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
    #endif
    {
        while (!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            // Need to check whether flow will stock in here
            Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
            PlmtCtrl_ProcMediaDone();
        }

        // Paa Info
        paa = PlmtCtrl_PlpGetPaa();

        if (!FTL_ChkBadBlock(paa))
        {

            if (areaIdx != DWORD_MASK && gPlpStateInfo.body[areaIdx].startPaa.all == DWORD_MASK)
            {
                gPlpStateInfo.body[areaIdx].startPaa = paa;
                if (areaIdx == PlpFtlRaidBuff + ((MINIRU_STATE_LAST_LOG - MINIRU_STATE_POR)))
                {
                    SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.startPaa = paa;
                }
            }
            pReq = PlmtCtrl_PopPlpFioReq(cReqMediaWriteSlc, BUFF2BE_PLP, WORD_MASK, RAID_CMD_XOR, gRaidReqInfo->tail[RAID_REQ_POOL_PLP]->raidGroup);
            #if (METADATA_FUNC_SUPPORT == TRUE)
            if (stream != BYTE_MASK)
            {
                if (stream == GC_STREAM_ID_CLOSE)
                {
                    #if (CHECK_VALID_STREAM)
                    ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                    #endif
                    pReq->reqHdr.auFmt = gStreamAuFmt[gGcCloseRuStream];
                }
                else
                {
                    #if (CHECK_VALID_STREAM)
                    if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                    else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                    #endif
                    pReq->reqHdr.auFmt = (stream == GC_STREAM_ID) ? gStreamAuFmt[gGcOpenRuStream] : gStreamAuFmt[stream];
                }
            }
            else
            {
                pReq->reqHdr.auFmt = cMediaAuFmtE2e512BAux;
            }

            pReq->sq.auxAddr      = aAddr;
            #else
            pReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux;
            pReq->sq.auxAddr      = aAddr;
            #endif
            pReq->reqHdr.die      = MINIRU_TO_DIE(gPlpSPORInfo.blk, gPlpSPORInfo.die);
            pReq->sq.bufAddr      = bAddr;
            pReq->stream          = stream;

            startPlane               = paa.b.plane;
            planeCount               = (gNfInfo.numPlane); // SLC 4 plane
            paaIdx                   = planeCount - startPlane;
            pReq->sq.paaCnt          = paaIdx * gNfInfo.numFrag;
            sRu                      = MINIRU_TO_SRU(paa.b.block);

            PlmtCtrl_PlpSetChCeLun(&paa, pReq->reqHdr.die);
            PlmtCtrl_PlpCreatSlcPaa(pReq, paa, startPlane, planeCount, sRu);
            if (areaIdx != DWORD_MASK)
            {
                gPlpStateInfo.body[areaIdx].auCnt += paaIdx * gNfInfo.numFrag;
                if (areaIdx == PlpFtlRaidBuff + ((MINIRU_STATE_LAST_LOG - MINIRU_STATE_POR)))
                {
                    SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.auCnt += paaIdx * gNfInfo.numFrag;
                }
            }

            PlmrCtrl_PlpProcBeReq(pReq, TRUE);
            gPlpBufferMediaReqCnt++;
            if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
            {
                gPlpSPORInfo.die = 0;
                gPlpSPORInfo.page++;
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                PlmtCtrl_PlpPopPushRaidReq();
                #endif
            }
            Debug_Log(cLogSpor, cLogDebug, ("Send Plp Flush Request, PaaCnt|%x buffOfset|%x bufAddr|%x ID|%x\n", pReqPlp->sq.paaCnt, buffOfset, (uint32_t)pReqPlp->sq.bufAddr, pReqPlp->reqHdr.rid));
            return TRUE;
        }
        else
        {
            if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
            {
                gPlpSPORInfo.die = 0;
                gPlpSPORInfo.page++;
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                PlmtCtrl_PlpPopPushRaidReq();
                #endif
            }
            return FALSE;
        }
    }
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    else
    {
        if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
        {
            gPlpSPORInfo.die = 0;
            gPlpSPORInfo.page++;
            PlmtCtrl_PlpPopPushRaidReq();
        }
        return FALSE;
    }
    #endif

}

static void PlmtCtrl_updatePbaInfo(uint16_t pu, uint16_t ru, uint16_t wl, bool isGC)
{
    PlacementMgr_t *plmtMgr;
    uint32_t ofst, plmtID, page;
    uint16_t puStream, bufIdx, sRu, sRuCur, sRuSys;
    uint8_t  stream;
    bool     NM;
    PaaL_t   paaL, paaLSys;

    sRu           = ru;
    stream        = (isGC == TRUE) ? GC_STREAM_ID : SRU_NODE_STRM(sRu);

    #if (PLP_PARTIAL_DEBUG)
    if (stream == GC_STREAM_ID)
    {
        D_PRINTF("PU|%03x RU|%04x WL|%04x isGC|%d\n", pu, ru, wl, isGC);
    }
    #endif

    page          = wl * gNfInfo.numProgUnit;
    paaL.page     = page;
    paaL.ru       = ru;
    plmtID        = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr       = &PLMTMGR(plmtID);
    ofst          = (stream * SI_MAX_PU_PER_RU) + pu;
    paaLSys.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
    ASSERT(ofst<MAX_PU_STREAM_CNT);
    sRuCur        = plmtMgr->paaL.ru;
    // save hostDataPbaInfo(full plp)
    if (stream < NORMAL_STREAM_COUNT)
    {
        // FtlFragPba4B_t pba = {0};
        Paa_t pba;
        pba.b.ch    = DIE_TO_CH(pu);
        pba.b.ce    = DIE_TO_CE(pu);
        pba.b.lun   = DIE_TO_LN(pu);
        pba.b.page  = (wl * gNfInfo.numProgUnit);
        pba.b.block = ru;
        ASSERT(gPlpHostDataCnt < MAX_PU_2WL_CNT);
        SYSINFO->d.MiscData.d.hostDataPba[gPlpHostDataTotalCnt] = pba.all;
        gPlpHostDataCnt++;
        gPlpHostDataTotalCnt++;
    }
    // D_PRINTF("pu|%02x ru|%03x sru|%03x stream|%02x\n", pu, ru, sRu, stream);

    if (paaLSys.all32 == DWORD_MASK) // new
    {
        SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
    }
    else if (sRu != sRuCur) // cross sRu
    {
        sRuSys = paaLSys.ru;
        if ((sRuSys == sRu) && (paaL.page > paaLSys.page)) return;
        SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
    }
    else if (paaL.page < paaLSys.page) // less page
    {
        sRuSys = paaLSys.ru;
        if ((sRuSys != sRu)) return;
        SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
    }
    else // no update
    {
        Debug_Log(cLogSpor, cLogDebug, ("NoUp pu|%02x page|%04x stream|%02x\n", pu, paaL.page, stream));
    }
}

void PlmtCtrl_PlpGcBufIdx(void)
{
    uint32_t actBmp, fastBufBmp = gFastWriteBufBmp;
    uint16_t gcBufIdx = WORD_MASK, hostBufIdx;
    uint8_t  actIdx, actBit;

    fastBufBmp = ~fastBufBmp;
    fastBufBmp &= W_FAST_BUF_BMP;

    while (fastBufBmp)
    {
        actBit      = GET_FIRST_ACT_BIT_FROM_BMP(fastBufBmp);
        gcBufIdx    = actBit + GC_BUF_MAX_IDX;
        hostBufIdx  = actBit + W_FAST_BUF_START_IDX;

        if (gBuffEntry[hostBufIdx].sts == BUF_STS_FREE)
        {
            PlmtCtrl_updatePbaInfo(gGcBufInfo[gcBufIdx].progPu, gGcBufInfo[gcBufIdx].destRu, gGcBufInfo[gcBufIdx].progWl, TRUE);
            Debug_Log(cLogGc, cLogDebug, ("[PLP ] %3d : FBG\n", gcBufIdx));
        }
        else
        {
            Debug_Log(cLogGc, cLogDebug, ("[PLP ] %3d : FBH\n", hostBufIdx));
        }

        fastBufBmp &= ~BIT(actBit);
    }

    Buffer_SendPlpMarker(PlpMrkProcGcBuf);

    for (uint16_t idx = 0; idx < GC_IDX_GROUP_NUM; idx++)
    {
        actBmp = ~(gGcBufMgr.freeBmp[idx]);
        #if (PLP_PARTIAL_DEBUG)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] IDX Group:%3d Act  Bmp|%x\n", idx, actBmp));
        #endif

        while (actBmp)
        {
            actIdx  = GET_FIRST_ACT_BIT_FROM_BMP(actBmp);
            gcBufIdx = actIdx + (idx * 32);
            #if (PLP_PARTIAL_DEBUG)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : Activate RD|%2d acr|%2d Prog-> PU|%3x RU|0x%4x WL|%3x DeRU|%4x STRM|%2d\n",
                                                        actIdx,
                                            gGcBufInfo[actIdx].readDoneCnt,
                                            gGcBufInfo[actIdx].acrIdx,
                                            gGcBufInfo[actIdx].progPu,
                                            gGcBufInfo[actIdx].destRu,
                                            gGcBufInfo[actIdx].progWl,
                                            gGcBufInfo[actIdx].destRu,
                                            gGcBufInfo[actIdx].stream));
            #endif
            PlmtCtrl_updatePbaInfo(gGcBufInfo[gcBufIdx].progPu, gGcBufInfo[gcBufIdx].destRu, gGcBufInfo[gcBufIdx].progWl, TRUE);
            actBmp &= ~(BIT(actIdx));
        }
    }
}
void PlmtCtrl_PlpFlushBufIdx(uint8_t streamChk)
{
    uint64_t bAddr;
    uint32_t plmtID, bufIdx, buffOfset, aAddr;
    uint16_t paaIdx, startPlane, planeCount, sRu, ru, pu, wl, auxFillCnt, puSizeTlc, puIdx, hashCode, bufCnt;
    uint8_t  stream, puSize, beCoreOfst, slcPuSize, numReq;
    PlacementMgr_t* plmtMgr;
    // FtlFragPba4B_t  pba;
    BuffEntry_t entry;
    FioReq_t *pReqPlp;
    PaaL_t   paaL;
    Paa_t    paa, firstPaa, pba;
    uint32_t    Format_size;
    bufCnt   = 0;

    // Check all buffer (include no xferdone & xferdone but not flush (enough 1 die or not) & flushed but hold)
    for (puIdx = 0; puIdx < gNfInfo.numDie; puIdx++)
    {
        hashCode = gBuffHashTable[puIdx].buffIdx;

        while (hashCode)
        {
            bufIdx = hashCode;
            entry  = gBuffEntry[bufIdx];
            hashCode = entry.next;

            pu = entry.puIdx;
            ru = entry.paaL & (BIT(RU_BITS) - 1);
            wl = ((entry.paaL >> RU_BITS) / gNfInfo.numProgUnit);

            sRu      = ru;
            stream   = SRU_NODE_STRM(sRu);
            plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
            plmtMgr  = &PLMTMGR(plmtID);

            // check stream
            if (streamChk != stream) continue;

            // pass curr header
            if (pu == plmtMgr->puIdx && sRu == plmtMgr->paaL.ru && wl == (plmtMgr->paaL.page / gNfInfo.numProgUnit))
            {
                Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Lpu|%03x SRu|%04x wl|%04x\n", pu ,sRu ,wl));
                continue;
            }

            // pass hold buffer
            if (entry.sts == BUF_STS_FLUSHDONE)  continue;


            if (pu >= gNfInfo.numDie || ru >= gNfInfo.numBlockLogical || wl >= gNfInfo.numWl)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] pu|%x ru|%x wl|%x\n", pu ,ru ,wl));
                ASSERT(0);
            }
            PlmtCtrl_updatePbaInfo(pu, ru, wl, FALSE);

            // Send PLP marker every 60 buffer
            if (++bufCnt % PLP_MRK_BUF_CNT == 0)
            {
                Buffer_SendPlpMarker(PlpMrkFlushBufIdx60);
            }

            // set gPlpStateInfo
            if(gPlpStateInfo.areaWriteBuffer[stream].tag != PLP_TAG_WRITE)
            {
                gPlpStateInfo.areaWriteBuffer[stream].tag = PLP_TAG_WRITE;
            }

            // #if (VPINFO_ENABLE == TRUE)
            // puSize          = TLC_VALID_ADU_PER_PL * PU_RU_NODE_V_PLCNT(pu, ru);
            // #else
            puSize          = TLC_VALID_ADU_PER_PL * MAX_PL_PER_RU;
            // #endif
            slcPuSize       = SLC_VALID_ADU_PER_PL * MAX_PL_PER_RU;
            ASSERT(slcPuSize != 0);
            numReq = (puSize / slcPuSize) + ((puSize % slcPuSize) ? 1 : 0);
            ASSERT(numReq != 0);
            for (uint8_t round = 0; round < numReq; round++)
            {
                #if (METADATA_FUNC_SUPPORT == TRUE)
                #if (CHECK_VALID_STREAM)
                ASSERT(stream < NORMAL_STREAM_COUNT);
                #endif
                Format_size = gStreamSsdSize[stream];
                buffOfset = slcPuSize * Format_size * round;
                ASSERT(buffOfset <= WBUFFER_ENTRY_SIZE - (slcPuSize * Format_size));
                aAddr     = (uint32_t)AUXBUF_ADDR(bufIdx, (buffOfset / Format_size));
                #else
                buffOfset = slcPuSize * (4 * KBYTE) * round;
                ASSERT(buffOfset <= WBUFFER_ENTRY_SIZE - (slcPuSize * (4 * KBYTE)));
                aAddr     = (uint32_t)AUXBUF_ADDR(bufIdx, (buffOfset / (4 * KBYTE)));
                #endif
                bAddr     = ((uint64_t)WBUFF_ADDR(bufIdx, 0, stream) + buffOfset) >> 2; // (((uint64_t)smWBufferStartAddr + bufIdx * WBUFFER_ENTRY_SIZE) + buffOfset)>> 2;
                if (!(PlmtCtrl_PlpBlkWrite(bAddr, aAddr, (PlpWriteBuff + stream), stream))) round--;

            }
        }
    }
    SYSINFO->d.MiscData.d.sporHostDataCnt[streamChk] = gPlpHostDataCnt;
}

void PlmtCtrl_PlpFlush(uint8_t stream)
{
    uint64_t bAddr;
    uint32_t plmtID, aAddr;
    uint16_t paaIdx, startPlane, planeCount, sRu, ru, auxFillCnt, puSizeTlc;
    uint8_t  puSize, beCoreOfst, lastCnt;
    // FtlFragPba4B_t pba;
    WrBuffInfo_t    buffInfo;
    PlacementMgr_t* plmtMgr;
    FioReq_t *pReq;
    PaaL_t   paaLPlp;
    Paa_t    paa, firstPaa, pba;

    paaLPlp.all32  = 0;
    buffInfo.all32 = 0;

    plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr  = &PLMTMGR(plmtID);
    if (BUFIDX_OF_PLID(plmtID) != BUF_NULL_START)
    {
        Debug_Log(cLogSpor, cLogDebug, ("%s Start Flushing stream|%x plmtId|%x\n", __FUNCTION__, stream, plmtID));
        // copy remaining Aux buffer first
        ru         = plmtMgr->paaL.ru;
        // #if (VPINFO_ENABLE)
        // puSizeTlc  = plmtMgr->validPlInfo[plmtMgr->puIdx].cnt * gNfInfo.numFrag * gNfInfo.numProgUnit;
        // #else
        puSizeTlc  = gNfInfo.numPlane * gNfInfo.numFrag * gNfInfo.numProgUnit;
        // #endif
        auxFillCnt = puSizeTlc - plmtMgr->paaL.ofst;
        MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(stream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * auxFillCnt);
        MEM_COPY(AUXBUF_ADDR(BUFIDX_OF_PLID(plmtID), 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSizeTlc);
        P2L_UpdatePba(plmtID, plmtMgr, ru, stream);
        Debug_Log(cLogSpor, cLogDebug, ("[SPOR] LUDI|%05x\n", gUpdateIdx[stream]));
        // gUpdateIdx[stream]--;
        // set gPlpStateInfo
        if(gPlpStateInfo.areaWriteBuffer[stream].tag != PLP_TAG_WRITE)
        {
            gPlpStateInfo.areaWriteBuffer[stream].tag = PLP_TAG_WRITE;
        }
        // save hostDataPbaInfo(full plp)
        if (stream < NORMAL_STREAM_COUNT)
        {
            pba.all     = 0;
            pba.b.ch    = DIE_TO_CH(plmtMgr->puIdx);
            pba.b.ce    = DIE_TO_CE(plmtMgr->puIdx);
            pba.b.lun   = DIE_TO_LN(plmtMgr->puIdx);
            pba.b.page  = plmtMgr->paaL.page;
            pba.b.block = plmtMgr->paaL.ru;
            ASSERT(gPlpHostDataCnt < MAX_PU_2WL_CNT);
            SYSINFO->d.MiscData.d.hostDataPba[gPlpHostDataTotalCnt] = pba.all;
            gPlpHostDataCnt++;
            gPlpHostDataTotalCnt++;
        }

        do {
            if (paaLPlp.all32 == 0){paaLPlp = PLMTMGR(plmtID).paaL;} // assign at first time
            puSize        = gNfInfo.numPlane * gNfInfo.numFrag; // SLC
            buffInfo.ofst += buffInfo.cnt;
            lastCnt       = buffInfo.cnt;
            buffInfo.cnt  = puSize <= paaLPlp.ofst ? (puSize):(paaLPlp.ofst);
            Debug_Log(cLogSpor, cLogDebug, ("paaLPlp.ofst|%x\n", paaLPlp.ofst));

            bAddr      = ((uint64_t)WBUFF_ADDR((BUFIDX_OF_PLID(plmtID)), (buffInfo.ofst), stream)) >> 2; // (((uint64_t)smWBufferStartAddr + BUFIDX_OF_PLID(plmtID) * WBUFFER_ENTRY_SIZE) + (buffInfo.ofst * (4 * KBYTE)))>> 2;
            aAddr      = (uint32_t)AUXBUF_ADDR(BUFIDX_OF_PLID(plmtID),buffInfo.ofst); //((uint32_t)(gAuxBufAddr + BUFIDX_OF_PLID(plmtID) * gMaxAduPerPu));
            if (PlmtCtrl_PlpBlkWrite(bAddr, aAddr, (PlpWriteBuff + stream), stream))
            {
                ASSERT(paaLPlp.ofst>=buffInfo.cnt);
                paaLPlp.ofst -= buffInfo.cnt;
            }
            else // reset
            {
                buffInfo.ofst -= lastCnt;
                buffInfo.cnt   = lastCnt;
            }
        } while(paaLPlp.ofst > 0);
        Debug_Log(cLogSpor, cLogDebug, ("[F] Buffer flush done. buffCnt|%d maxAlocCnt|%d\n", gWrBufMgr.buffCnt, gWrBufMgr.maxAlocCnt));
        // clear when finish
        buffInfo.all32 = 0;
        paaLPlp.all32  = 0;
    }
    SYSINFO->d.MiscData.d.sporHostDataCnt[stream] = gPlpHostDataCnt;
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
void PlmtCtrl_PlpFlushDummy(uint8_t stream)
{
    uint64_t     bAddr;
    uint32_t     aAddr;
    uint16_t     paaIdx, startPlane, planeCount, sRu;
    FioReq_t*    pReq;
    Paa_t        paa;

    if (gPlpSPORInfo.die == 0 && gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP])
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[DUMY] Cnt|%d\n", gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP]));
        #endif
    }
    else if (gPlpSPORInfo.die == (gSlcBadBlk[gPlpSPORInfo.blk].raidPu))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[DUMY] D== RD\n"));
        gPlpSPORInfo.die = 0;
        gPlpSPORInfo.page++;
    }

    while (gPlpSPORInfo.die != 0 && gPlpSPORInfo.die != (gSlcBadBlk[gPlpSPORInfo.blk].raidPu))
    {
        bAddr = ((uint64_t)smWBufferStartAddr)>> 2;
        aAddr = ((uint32_t)gP2LAuxBufAddr);
        PlmtCtrl_PlpBlkWrite(bAddr, aAddr, DWORD_MASK, stream);
    }
    if (gPlpSPORInfo.die != 0)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[DUMY] ERR|%d.%d\n", gPlpSPORInfo.die, (gSlcBadBlk[gPlpSPORInfo.blk].raidPu)));
        ASSERT(0);
    }
}
#endif
// void PlmtCtrl_PlpReqModify(FioReq_t* pReq, uint8_t state, bool fmtChg)
void PlmtCtrl_PlpReqModify(FioReq_t* pReq, uint8_t state, uint8_t stream)
{
    uint64_t bAddr;
    uint32_t plmtID, buffOfset, aAddr, areaIdx;
    uint16_t paaIdx, startPlane, planeCount, sRu, puId;
    uint8_t  streamOrigin, puSize, slcPuSize, beCoreOfst, numReq;
    PlacementMgr_t plmtMgr;
    FioReq_t *pReqPlp;
    Paa_t    paa, firstPaa;
    uint32_t    Format_size;
    plmtID   = pReq->plmtID;
    puId     = CURR_PLMT_PU_ID;
    streamOrigin = plmtID - (puId * MAX_STREAM_NUM);


    Debug_Log(cLogSpor, cLogDebug, ("%s Start ReqModify\n", __FUNCTION__));

    // calcuate amount of needed FIO req
    // #if (VPINFO_ENABLE == TRUE)
    // puSize = pReq->sq.plCnt * gNfInfo.numFrag * gNfInfo.numProgUnit;
    // #else
    puSize = gNfInfo.numPlane * gNfInfo.numFrag * gNfInfo.numProgUnit;
    // #endif

    slcPuSize = gNfInfo.numFrag * gNfInfo.numPlane;
    ASSERT(slcPuSize!=0);

    numReq = (puSize / slcPuSize) + ((puSize % slcPuSize) ? 1 : 0);
    ASSERT(numReq!=0);
    // if(numReq == 1)
    // #if (VPINFO_ENABLE == TRUE)
    // {Debug_Log(cLogSpor, cLogDebug, ("numPlane|%x, paaL|%x Page|%x\n", pReq->sq.plCnt, pReq->sq.paaL.all32, (pReq->sq.paaL.all32>>RU_BITS)& MASK(PAGE_BITS)));}
    // #endif
    // set gPlpStateInfo
    if((state == PlpP2LData) && gPlpStateInfo.areaP2LD[stream].tag != PLP_TAG_P2LData)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[P2L ] data stream|%02x\n", stream));
        gPlpStateInfo.areaP2LD[stream].tag = PLP_TAG_P2LData;
    }
    else if((state == PlpP2LInfo) && gPlpStateInfo.areaP2LI[stream].tag != PLP_TAG_P2LINFO)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[P2L ] Info stream|%02x\n", stream));
        gPlpStateInfo.areaP2LI[stream].tag = PLP_TAG_P2LINFO;
    }

    for(uint8_t round = 0; round < numReq; round++)
    {
        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (stream == GC_STREAM_ID_CLOSE)
        {
            #if (CHECK_VALID_STREAM)
            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
            #endif
            Format_size = gStreamSsdSize[gGcCloseRuStream];
        }
        else
        {
            #if (CHECK_VALID_STREAM)
            if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
            else {ASSERT(stream < NORMAL_STREAM_COUNT);}
            #endif
            Format_size = (stream == GC_STREAM_ID) ? gStreamSsdSize[gGcOpenRuStream] : gStreamSsdSize[stream];
        }
        buffOfset = slcPuSize * (Format_size) * round;
        ASSERT(buffOfset <= WBUFFER_ENTRY_SIZE - (slcPuSize * Format_size));
        aAddr     = pReq->sq.auxAddr + (sizeof(Aux_t) * (buffOfset/Format_size));
        #else
        buffOfset = slcPuSize * (4 * KBYTE) * round;
        ASSERT(buffOfset <= WBUFFER_ENTRY_SIZE - (slcPuSize * (4 * KBYTE)));
        aAddr     = pReq->sq.auxAddr + (sizeof(Aux_t) * (buffOfset/(4 * KBYTE)));
        #endif
        bAddr     = ((pReq->sq.bufAddr << 2) + buffOfset) >> 2;

        if (state == PlpP2LData)
        {
            areaIdx = PlpP2LData + stream;
        }
        else if (state == PlpP2LInfo)
        {
            areaIdx = PlpP2LInfo + stream;
        }

        if ((!PlmtCtrl_PlpBlkWrite(bAddr, aAddr, areaIdx, stream)))
        {
            round--;
        }
    }

    Debug_Log(cLogSpor, cLogDebug, ("[F] FIO Req modify done. numReq|%x\n", numReq));

}

void PlmtCtrl_PlpRebuildFlush(uint16_t pu, uint16_t ru, uint32_t page, uint16_t bufIdx, uint8_t stream)
{
    uint32_t plmtID, buffOfset;
    uint16_t sRu;
    uint8_t  auCnt, beCoreOfst;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*        pRaidReq = NULL;
    uint8_t           raidGroup;
    #endif
    #if (VPINFO_ENABLE)
    ValidPlaneInfo_t  vpInfo;
    #endif
    PlacementMgr_t*   plmtMgr;
    FioReq_t*         pReq;

    plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr  = &PLMTMGR(plmtID);
    sRu      = ru;

    #if (VPINFO_ENABLE == TRUE)
    vpInfo.all8 = PU_RU_NODE_V_PLINFO(pu, ru);
    auCnt       = TLC_VALID_ADU_PER_PL * vpInfo.cnt;
    #else
    auCnt       = TLC_VALID_ADU_PER_PL * gNfInfo.numPlane;
    #endif

    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Req\n"));
        PlmtCtrl_ProcMediaDone();
    }

    pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->reqHdr.op     = cReqMediaWrite;
    pReq->reqHdr.cpuId  = _CPU_FUNC_;
    pReq->sq.css        = BUFF2BE_SPOR_W;
    pReq->reqHdr.die    = pu;
    pReq->sq.flag       = 0;
    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plInfo     = vpInfo.all8;
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif
    pReq->sq.paaL.all32 = (ru | (page << RU_BITS));
    pReq->sq.bufAddr    = (uint64_t)WBUFF_ADDR(bufIdx, 0, stream) >> 2;
    pReq->plmtID        = plmtID;

    #if (METADATA_FUNC_SUPPORT == TRUE)
    #if (CHECK_VALID_STREAM)
    ASSERT(SRU_NODE_STRM(ru) < NORMAL_STREAM_COUNT);
    #endif
    pReq->reqHdr.auFmt  = gStreamAuFmt[SRU_NODE_STRM(ru)];
    #else
    pReq->reqHdr.auFmt  = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
    #endif

    pReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr + bufIdx * gMaxAduPerPu));
    pReq->sq.flushIdx   = 0; // no use
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd    = RAID_CMD_XOR;
    pReq->sq.raidGroup  = Raid_FindRaidGroup(stream, sRu, (page / gNfInfo.numProgUnit));
    #endif
    // debug log
    #if (VPINFO_ENABLE)
    Debug_Log(cLogSpor, cLogInfo, ("[RB F] pu|%02x ru|%03x sRu|%03x page|%04x vpCnt|%01x vpBmp|%02x\n", pu, ru, sRu, page, vpInfo.cnt, vpInfo.bmp));
    #else
    // Debug_Log(cLogSpor, cLogInfo, ("[RB F] pu|%02x ru|%03x sRu|%03x page|%04x\n", pu, ru, sRu, page));
    #endif
    // dummyVac
    if (stream == GC_STREAM_ID)
    {
        gDummyVac[stream] += auCnt;
        if (gDummyVac[stream])
        {
            Debug_Log(cLogSpor, cLogInfo, ("[RB GC] dummyVac: %d\n", gDummyVac[stream]));
            PlmtCtrl_UpdateVac(sRu, 0, gDummyVac[stream]);
            // gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gDummyVac[stream];
            gDummyVac[stream] = 0;
            Buffer_SendUpdateVac();
        }
    }

    // Buffer_OrderFlushReq(pReq, streamId);
    FIO_PushReq(FIO_REQ_POOL_SPOR_ORDER_HFLUSH, pReq);

}

void PlmtCtrl_PlpRebuildFlushLast(uint16_t pu, uint16_t ru, uint32_t page, uint16_t bufIdx, uint8_t stream)
{
    #if (VPINFO_ENABLE)
    ValidPlaneInfo_t  vpInfo;
    #endif
    PlacementMgr_t *  plmtMgr;
    WrBuffInfo_t      buffInfo;
    FioReq_t *pReq;
    uint32_t plmtID;
    uint16_t sRu;
    uint8_t  auCnt, puSize, subVacCnt;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*        pRaidReq = NULL;
    //uint8_t           raidGroup;
    #endif

    plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr  = &PLMTMGR(plmtID);
    sRu      = ru;

    #if (VPINFO_ENABLE == TRUE)
    vpInfo.all8 = PU_RU_NODE_V_PLINFO(pu, ru);
    #endif

    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Req\n"));
        PlmtCtrl_ProcMediaDone();
    }

    #if (VPINFO_ENABLE)
    puSize               = vpInfo.cnt * TLC_VALID_ADU_PER_PL;
    #else
    puSize               = gNfInfo.numPlane * TLC_VALID_ADU_PER_PL;
    #endif
    buffInfo.bufIdx      = bufIdx;
    buffInfo.ofst        = plmtMgr->paaL.ofst;
    buffInfo.cnt         = puSize - plmtMgr->paaL.ofst;
    subVacCnt            = (stream == GC_STREAM_ID) ? puSize : buffInfo.cnt;
    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S%2d DUMYCNT|%d Flush\n",
        plmtMgr->paaL.ru, stream, subVacCnt));

    PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, subVacCnt);
    Buffer_SendUpdateVac();

    pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->reqHdr.op     = cReqMediaWrite;
    pReq->reqHdr.cpuId  = _CPU_FUNC_;
    pReq->sq.css        = BUFF2BE_SPOR_W;
    pReq->reqHdr.die    = pu;
    pReq->sq.flag       = 0;
    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plCnt      = vpInfo.cnt;
    pReq->sq.plBmp      = vpInfo.bmp;
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif
    pReq->sq.paaL.all32 = (ru | (page << RU_BITS));
    pReq->sq.bufAddr    = (uint64_t) WBUFF_ADDR(bufIdx, 0, stream) >> 2;
    pReq->plmtID        = plmtID;

    #if (METADATA_FUNC_SUPPORT == TRUE)
    #if (CHECK_VALID_STREAM)
    ASSERT(SRU_NODE_STRM(ru) < NORMAL_STREAM_COUNT);
    #endif
    pReq->reqHdr.auFmt  = gStreamAuFmt[SRU_NODE_STRM(ru)];
    #else
    pReq->reqHdr.auFmt  = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
    #endif

    pReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr + bufIdx * gMaxAduPerPu));
    pReq->sq.flushIdx   = 0; // no use
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd    = RAID_CMD_XOR;
    pReq->sq.raidGroup  = Raid_FindRaidGroup(stream, sRu, (page / gNfInfo.numProgUnit));
    #endif
    // debug log
    #if (VPINFO_ENABLE)
    Debug_Log(cLogSpor, cLogInfo, ("[RBF ] pu|%02x ru|%03x sRu|%03x page|%04x vpCnt|%01x vpBmp|%02x\n", pu, ru, sRu, page, vpInfo.cnt, vpInfo.bmp));
    #else
    Debug_Log(cLogSpor, cLogInfo, ("[RBF ] pu|%02x ru|%03x sRu|%03x page|%04x\n", pu, ru, sRu, page));
    #endif
    // Aux and P2L
    // Already update at power down

    // MEM_SET(&gAuxDtcmBuff[AUXBUF_OFST(stream, plmtMgr->paaL.ofst)], BYTE_MASK, sizeof(Aux_t) * buffInfo.cnt);
    // MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
    // P2L_UpdatePba(plmtID, plmtMgr, ru, stream);

    // Buffer_OrderFlushReq(pReq, streamId);
    FIO_PushReq(FIO_REQ_POOL_SPOR_ORDER_HFLUSH, pReq);

    plmtMgr->paaL.ofst = 0;
    PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE); // Need to modify
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
MODULE_SECTION_CODE_DRAM
void PlmtCtrl_PlpPopPushRaidReq(void)
{
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    while(gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]==0)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free RAID Req\n"));

        PlmtCtrl_ProcMediaDone();
    }
    RaidReq_t* pRaidReq;
    pRaidReq = Raid_PopReqHead(RAID_REQ_POOL_FREE);
    pRaidReq->wlIdx      = gPlpSPORInfo.page;
    pRaidReq->sRuIdx     = MINIRU_TO_SRU(gPlpSPORInfo.blk); // no used in PLP raid
    pRaidReq->reqDoneCnt = 0;
    #if (VPINFO_ENABLE)
    pRaidReq->fullPlane  = FALSE;
    #endif
    Debug_Log(cLogSpor, cLogDebug, ("[RAID GROUP] POP RaidReqGroup.CntFree.CntPlp|%d.%d.%d\n", pRaidReq->raidGroup, gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE],gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP]));
    Raid_PushReq(RAID_REQ_POOL_PLP, pRaidReq);
    #endif
}

void PlmtCtrl_PlpStreamRaidFlush(uint8_t stream, uint8_t raidGroup, uint8_t flushType)
{
    uint64_t     bufferAddress;
    uint32_t     auxAddress, areaIdx, auSize;
    uint16_t     paaIdx, startPlane, planeCount, sRu, invalidPuCnt = 0;
    uint8_t      beCoreOfst, raidReqCnt, reqIdx, pageIdx, pageCnt, flushCnt = 0, streamOrigin;
    RaidReq_t    ftlRaid;
    RaidReq_t*   pHeadReq = NULL;
    FioReq_t*    pReq;
    Paa_t        paa, firstPaa;

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (raidGroup == BYTE_MASK)
    {
        raidReqCnt = gRaidReqInfo->reqCnt[streamOrigin];
        pageCnt    = gNfInfo.numProgUnit;
        #if (METADATA_FUNC_SUPPORT == TRUE)
        if (stream == GC_STREAM_ID_CLOSE)
        {
            #if (CHECK_VALID_STREAM)
            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
            #endif
            auSize = gStreamSsdSize[gGcCloseRuStream];
        }
        else
        {
            #if (CHECK_VALID_STREAM)
            if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
            else {ASSERT(stream < NORMAL_STREAM_COUNT);}
            #endif
            auSize = (stream != GC_STREAM_ID) ? gStreamSsdSize[stream] : gStreamSsdSize[gGcOpenRuStream];
        }

        #else
        auSize = gNfInfo.sizeFrag;
        #endif
    }
    else
    {
        raidReqCnt = 1;
        pageCnt    = 1; //SLC
        ftlRaid.reqDoneCnt = 1;
        ftlRaid.raidGroup = raidGroup;
        auSize = gNfInfo.sizeFrag;
    }

    // set gPlpStateInfo
    if (raidGroup == BYTE_MASK && gPlpStateInfo.areaRAID[stream].tag != PLP_TAG_RAID )
    {
        gPlpStateInfo.areaRAID[stream].tag = PLP_TAG_RAID;
    }
    for (reqIdx = 0; reqIdx < raidReqCnt; reqIdx++)
    {
        if (raidGroup == BYTE_MASK)
        {
            pHeadReq = Raid_PopReqHead(streamOrigin);
            ASSERT(pHeadReq != NULL);
            uint8_t curGcStream  = SRU_NODE_STRM(pHeadReq->sRuIdx);
            // Check GC across SRU
            if (stream == GC_STREAM_ID)
            {
                if (gGcOpenRuStream != curGcStream)
                {
                    ASSERT(gGcCloseRuStream == curGcStream);
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                if (gGcCloseRuStream != curGcStream)
                {
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }

            invalidPuCnt = 0;
            for (uint16_t pu = 0; pu < PU_NUM_PER_SPU; pu++)
            {
                if (PU_RU_NODE_ST(pu, pHeadReq->sRuIdx) == RU_STATE_DEFECT)
                {
                    invalidPuCnt++;
                }
            }
        }
        else
        {
            pHeadReq = &ftlRaid;
        }

        if (pHeadReq->reqDoneCnt != invalidPuCnt)
        {
            while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 3) // need 3 job because SLC write is 1/3 TLC write
            {
                Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
                PlmtCtrl_ProcMediaDone();
            }
            for (pageIdx = 0; pageIdx < pageCnt; pageIdx++)
            {

                if (raidGroup == BYTE_MASK)
                {
                    bufferAddress = ((uint64_t)gPlpRaidReadBuf + (pHeadReq->raidGroup * gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage) + \
                    (pageIdx * auSize * NAND_PLANES * NAND_AUS_PER_PAGE));
                    // Aux
                    auxAddress = ((uint32_t)gPlpRaidAuxBuf + (pHeadReq->raidGroup * sizeof(Aux_t) * MAX_AU_CNT_PER_WL) + \
                    (pageIdx * sizeof(Aux_t) * NAND_PLANES * NAND_AUS_PER_PAGE));
                }
                else
                {
                    bufferAddress = ((uint64_t)gPlpRaidReadBufSlc + ((pHeadReq->raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage) + \
                    (pageIdx * auSize * NAND_PLANES * NAND_AUS_PER_PAGE));
                    // Aux
                    auxAddress = (uint32_t)gP2LAuxBufAddr;
                }
                areaIdx = (raidGroup == BYTE_MASK) ? (PlpRaidBuff + stream) : (PlpFtlRaidBuff + flushType);
                bufferAddress >>= 2;
                if (!(PlmtCtrl_PlpBlkWrite(bufferAddress, auxAddress, areaIdx, stream)))
                {
                    pageIdx--;
                }
            }
        }
        else
        {
            Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] ReqDoneCnt == 0 No Need Read\n"));
        }
        if (raidGroup == BYTE_MASK)
        {
            Raid_PushReq(streamOrigin, pHeadReq);
        }
    }
    #endif
}

void PlmtCtrl_PlpStreamRaidRecover(uint8_t stream, uint8_t raidGroup)
{
    uint32_t     bufferAddress, auxAddress;
    uint16_t     invalidPuCnt = 0;
    uint8_t      auCnt, beCoreOfst, raidReqCnt, reqIdx, flushCnt = 0, streamOrigin, numProgUnit;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogRaidInfo_t TraceLogRaidInfo = {0};
    #endif
    RaidReq_t    ftlRaid;
    RaidReq_t*   pHeadReq = NULL;
    FioReq_t*    pReq;

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (raidGroup == BYTE_MASK)
    {
        raidReqCnt = gRaidReqInfo->reqCnt[streamOrigin];
    }
    else
    {
        raidReqCnt = 1;
        ftlRaid.reqDoneCnt = 1;
        ftlRaid.raidGroup = raidGroup;
    }

    for (reqIdx = 0; reqIdx < raidReqCnt; reqIdx++)
    {
        if (raidGroup == BYTE_MASK)
        {
            pHeadReq = Raid_PopReqHead(streamOrigin);
            ASSERT(pHeadReq != NULL);
            uint8_t curGcStream  = SRU_NODE_STRM(pHeadReq->sRuIdx);
            // Check GC across SRU
            if (stream == GC_STREAM_ID)
            {
                if (gGcOpenRuStream != curGcStream)
                {
                    ASSERT(gGcCloseRuStream == curGcStream);
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                if (gGcCloseRuStream != curGcStream)
                {
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }

            invalidPuCnt = 0;
            for (uint16_t pu = 0; pu < PU_NUM_PER_SPU; pu++)
            {
                if (PU_RU_NODE_ST(pu, pHeadReq->sRuIdx) == RU_STATE_DEFECT)
                {
                    invalidPuCnt++;
                }
            }
        }
        else
        {
            pHeadReq = &ftlRaid;
        }

        if (pHeadReq->reqDoneCnt != invalidPuCnt)
        {
            while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
            {
                Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
                PlmtCtrl_ProcMediaDone();
            }
            if (raidGroup == BYTE_MASK)
            {
                bufferAddress = ((uint32_t)gPlpRaidReadBuf + (pHeadReq->raidGroup * gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage));
                auxAddress    = ((uint32_t)gPlpRaidAuxBuf  + (pHeadReq->raidGroup * sizeof(Aux_t) * MAX_AU_CNT_PER_WL));
                auCnt         = NAND_AUS_PER_PAGE * NAND_PLANES * gNfInfo.numProgUnit;
                #if (VPINFO_ENABLE)
                if (pHeadReq->fullPlane == FALSE)
                {
                    auCnt = NAND_AUS_PER_PAGE * (NAND_PLANES - 1) * gNfInfo.numProgUnit;
                    Debug_Log(cLogSpor, cLogInfo, ("[RAID] 3 PLANE case\n"));
                }
                #endif
            }
            else
            {
                bufferAddress = ((uint32_t)gPlpRaidReadBufSlc + ((pHeadReq->raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
                auxAddress    = (uint32_t)gP2LAuxBufAddr;
                auCnt         = NAND_AUS_PER_PAGE * NAND_PLANES;
            }

            // recover host data raid parity

            pReq = PlmtCtrl_PopPlpFioReq(cReqMediaWriteSlc, BUFF2BE_PLP, BUFF2BE_WRITE, RAID_CMD_XORONLY, pHeadReq->raidGroup);
            pReq->sq.paaCnt       = auCnt;
            #if (METADATA_FUNC_SUPPORT == TRUE)
            if (stream != BYTE_MASK)
            {
                if (stream != GC_STREAM_ID_CLOSE)
                {
                    #if (CHECK_VALID_STREAM)
                    if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                    else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                    #endif
                    pReq->reqHdr.auFmt = (stream == GC_STREAM_ID) ? gStreamAuFmt[gGcOpenRuStream] : gStreamAuFmt[stream]; //cMediaAuFmtE2e4KB;
                }
                else
                {
                    #if (CHECK_VALID_STREAM)
                    ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                    #endif
                    pReq->reqHdr.auFmt =  gStreamAuFmt[gGcCloseRuStream];
                }
            }
            else
            {
                pReq->reqHdr.auFmt = cMediaAuFmtE2e512BAux;
            }

            #else
            pReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KB;
            #endif

            gFioPaaBuf[0].all     = 0;
            pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[0];
            pReq->sq.bufAddr      = (bufferAddress) >> SSD_ADDR_SHIFT;
            // Fill Dummy Aux
            pReq->sq.auxAddr      = auxAddress;
            pReq->stream          = stream;

            PlmrCtrl_PlpProcBeReq(pReq, TRUE);
            gPlpBufferMediaReqCnt++;
            Debug_Log(cLogSpor, cLogDebug, ("Send Raid Flush Request, PaaCnt|%x bufAddr|%x ID|%x\n", pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid));
            uint32_t crc32 = 0;
            uint32_t auSize;
            #if (METADATA_FUNC_SUPPORT == TRUE)
            if (stream != BYTE_MASK)
            {
                if (stream != GC_STREAM_ID_CLOSE)
                {
                    #if (CHECK_VALID_STREAM)
                    if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                    else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                    #endif
                    auSize = (stream == GC_STREAM_ID) ? gStreamSsdSize[gGcOpenRuStream] : gStreamSsdSize[stream];
                }
                else
                {
                    #if (CHECK_VALID_STREAM)
                    ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                    #endif
                    auSize =  gStreamSsdSize[gGcCloseRuStream];
                }
                numProgUnit = gNfInfo.numProgUnit;
            }
            else
            {
                auSize = gNfInfo.sizeFrag;
                numProgUnit = 1;
            }
            #endif

            // for (uint16_t pageIdx = 0; pageIdx < numProgUnit; pageIdx++)
            // {
            //     for (uint16_t planeIdx = 0; planeIdx < NAND_PLANES; planeIdx++)
            //     {
            //         uint32_t bfr = (bufferAddress + ((pageIdx * NAND_PLANES + planeIdx) * NAND_AUS_PER_PAGE * auSize));
            //         uint32_t crc32 = CalcCrc32((void*)bfr, (NAND_AUS_PER_PAGE) * auSize);
            //         Debug_Log(cLogSpor, cLogInfo, ("[RAID] RG|%02x Addr|%x CRC32|%x\n", pReq->sq.raidGroup, bfr, crc32));
            //     }
            // }
            // crc32 = CalcCrc32((void*)(pReq->sq.bufAddr << SSD_ADDR_SHIFT), (pReq->sq.paaCnt/2) * auSize);
            // Debug_Log(cLogSpor, cLogInfo, ("[RAID] RG|%02x CRC32|%x\n", pReq->sq.raidGroup, crc32));
            // crc32 = CalcCrc32((void*)((pReq->sq.bufAddr<< SSD_ADDR_SHIFT) + ((pReq->sq.paaCnt/2) * auSize)), (pReq->sq.paaCnt/2) * auSize);
            // Debug_Log(cLogSpor, cLogInfo, ("[RAID] RG|%02x CRC32|%x\n", pReq->sq.raidGroup, crc32));
        }
        else
        {
            Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] ReqDoneCnt == 0 No Need Flush\n"));
        }
        if (raidGroup == BYTE_MASK)
        {
            Raid_PushReq(streamOrigin, pHeadReq);
        }

        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogRaidInfo.gPlpRaidReadBMP = gPlpRaidReadBMP;
        TraceLogRaidInfo.raidGroup       = raidGroup;
        TraceLogRaidInfo.reqDoneCnt      = pHeadReq->reqDoneCnt;
        TraceLogRaidInfo.paaCnt          = pReq->sq.paaCnt;
        TraceLogRaidInfo.rid             = pReq->reqHdr.rid;
        TRACELOG_RECORD_INFO(cTrRaid, &TraceLogRaidInfo, sizeof(TraceLogRaidInfo_t));
        #endif
    }
    #endif
}

void PlmtCtrl_PlpStreamRaidRead(uint8_t stream, uint8_t raidGroup)
{
    uint32_t     bufferAddress, auFmt, auSize;
    uint16_t     invalidPuCnt = 0;
    uint8_t      beCoreOfst, raidReqCnt, reqIdx, streamOrigin, numProgUnit, planeReadCnt = NAND_PLANES, pageReadCnt;
    RaidReq_t    ftlRaid;
    RaidReq_t*   pHeadReq = NULL;
    FioReq_t*    pReq;
    Paa_t        paa      = {0};

    streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (raidGroup == BYTE_MASK)
    {
        raidReqCnt  = gRaidReqInfo->reqCnt[streamOrigin];
        numProgUnit = gNfInfo.numProgUnit;
    }
    else
    {
        raidReqCnt = 1;
        ftlRaid.reqDoneCnt = 1;
        ftlRaid.raidGroup = raidGroup;
        numProgUnit = 1;
    }

    for (reqIdx = 0; reqIdx < raidReqCnt; reqIdx++)
    {
        if (raidGroup == BYTE_MASK)
        {
            pHeadReq = Raid_PopReqHead(streamOrigin);
            ASSERT(pHeadReq != NULL);
            uint8_t curGcStream  = SRU_NODE_STRM(pHeadReq->sRuIdx);
            // Check GC across SRU
            if (stream == GC_STREAM_ID)
            {
                if (gGcOpenRuStream != curGcStream)
                {
                    if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = curGcStream;
                    ASSERT(gGcCloseRuStream == curGcStream);
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                if (gGcCloseRuStream != curGcStream)
                {
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }

            invalidPuCnt = 0;
            for (uint16_t pu = 0; pu < PU_NUM_PER_SPU; pu++)
            {
                if (PU_RU_NODE_ST(pu, pHeadReq->sRuIdx) == RU_STATE_DEFECT)
                {
                    invalidPuCnt++;
                }
            }
        }
        else
        {
            pHeadReq = &ftlRaid;
        }

        if (pHeadReq->reqDoneCnt != invalidPuCnt)
        {
            if (raidGroup == BYTE_MASK)
            {
                BIT_SET(gPlpRaidReadBMP, BIT(stream));

                // Check if need to read all plane
                #if (VPINFO_ENABLE)
                pageReadCnt = 0;
                if (pHeadReq->fullPlane == FALSE)
                {
                    planeReadCnt = NAND_PLANES - 1;
                    Debug_Log(cLogSpor, cLogInfo, ("[RAID] 3 PLANE case SRU|%03x\n", pHeadReq->sRuIdx));
                }
                else
                {
                    planeReadCnt = NAND_PLANES;
                }
                #endif
            }

            for (uint16_t pageIdx = 0; pageIdx < numProgUnit; pageIdx++)
            {
                for (uint16_t planeIdx = 0; planeIdx < NAND_PLANES; planeIdx++)
                {
                    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
                    {
                        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
                        PlmtCtrl_ProcMediaDone();
                    }
                    if (raidGroup == BYTE_MASK)
                    {
                        #if (VPINFO_ENABLE)
                        if (pageReadCnt++ >= planeReadCnt * numProgUnit) break;
                        #endif
                        #if (METADATA_FUNC_SUPPORT == TRUE)
                        if (stream != GC_STREAM_ID_CLOSE)
                        {
                            #if (CHECK_VALID_STREAM)
                            if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                            else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                            #endif
                            auFmt  = (stream == GC_STREAM_ID) ? gStreamAuFmt[gGcOpenRuStream] : gStreamAuFmt[stream]; // need check
                            auSize = (stream == GC_STREAM_ID) ? gStreamSsdSize[gGcOpenRuStream] : gStreamSsdSize[stream];
                        }
                        else
                        {
                            #if (CHECK_VALID_STREAM)
                            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                            #endif
                            auFmt  = gStreamAuFmt[gGcCloseRuStream];
                            auSize =  gStreamSsdSize[gGcCloseRuStream];
                        }
                        #else
                        auFmt = cMediaAuFmtE2e512BAux;
                        #endif

                        bufferAddress = GET_RAID_READ_BUFF(pHeadReq->raidGroup);
                        bufferAddress = (bufferAddress + (((pageIdx * NAND_PLANES) + (planeIdx)) * (auSize + E2E4KBAUX_CRC_SIZE) * NAND_AUS_PER_PAGE));
                        MEM_CLR((void*)bufferAddress, (auSize + E2E4KBAUX_CRC_SIZE) * NAND_AUS_PER_PAGE);
                    }
                    else
                    {
                        auSize        = gNfInfo.sizeFrag;
                        bufferAddress = ((uint32_t)gPlpRaidReadBufSlc + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
                        bufferAddress = (bufferAddress + (((pageIdx * NAND_PLANES) + (planeIdx)) * (auSize + E2E4KBAUX_CRC_SIZE) * NAND_AUS_PER_PAGE));
                        MEM_CLR((void*)bufferAddress, (auSize + E2E4KBAUX_CRC_SIZE) * NAND_AUS_PER_PAGE);
                        auFmt = cMediaAuFmtE2e512BAux;
                    }

                    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
                    pReq->pMsgHost            = NULL;
                    pReq->reqHdr.op           = cReqMediaRaidDataOut;
                    pReq->reqHdr.cpuId        = (_CLUSTER_ * 4 + _CORE_);
                    // pReq->sq.ssdList      = NULL;
                    pReq->sq.css              = BUFF2BE_PLP;
                    pReq->sq.flag             = FIO_F_NO_MKERR | FIO_F_SLC;
                    pReq->reqHdr.readFlowCtrl = cXferFwll;
                    pReq->reqHdr.auFmt        = auFmt; //cMediaAuFmtE2e4KB;
                    pReq->stream              = stream;
                    paa.b.page                = pageIdx;
                    paa.b.plane               = planeIdx;
                    pReq->sq.paaAddr          = paa.all;
                    pReq->sq.paaCnt           = NAND_AUS_PER_PAGE;

                    pReq->sq.raidGroup        = pHeadReq->raidGroup;
                    pReq->sq.bufAddr          = bufferAddress >> SSD_ADDR_SHIFT;
                    pReq->reqHdr.die          = MAX_DIE_NUM - 1; // use same die to make sure process order at BE
                    // Fill Dummy Aux
                    pReq->sq.auxAddr          = ((uint32_t)gP2LAuxBufAddr);

                    PlmrCtrl_PlpProcBeReq(pReq, TRUE);
                    gPlpBufferMediaReqCnt++;
                    gPlpBufferRaidReadCnt++;
                    Debug_Log(cLogSpor, cLogDebug, ("Send Raid Read Request, PaaCnt|%x bufAddr|%x ID|%x\n", pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid));
                }
                #if (VPINFO_ENABLE)
                if (raidGroup == BYTE_MASK && (pageReadCnt >= planeReadCnt * numProgUnit)) break;
                #endif
            }
            Buffer_SendPlpMarker(PlpMrkRaidReadClr);
        }
        else
        {
            Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] ReqDoneCnt == 0 No Need Flush\n"));
        }
        if (raidGroup == BYTE_MASK)
        {
            Raid_PushReq(streamOrigin, pHeadReq);
        }
    }
    #endif

}

void PlmtCtrl_PlpRaidFlush(RaidReq_t* pHeadReq, bool isPlpGroup, uint8_t stream)
{
    uint16_t     paaIdx, startPlane, planeCount, sRu, die;
    uint8_t      beCoreOfst;
    FioReq_t*    pReq;
    Paa_t        paa;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */

    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
        PlmtCtrl_ProcMediaDone();
    }

    paa.all     = 0;
    paa.b.lun   = DIE_TO_LN(gPlpSPORInfo.die);
    paa.b.ce    = DIE_TO_CE(gPlpSPORInfo.die);
    paa.b.ch    = DIE_TO_CH(gPlpSPORInfo.die);
    paa.b.plane = gPlpSPORInfo.plane;
    paa.b.page  = pHeadReq->wlIdx;
    paa.b.block = gPlpSPORInfo.blk;
    //Fill in pReq
    pReq = PlmtCtrl_PopPlpFioReq(cReqMediaWriteSlc, BUFF2BE_PLP, BUFF2BE_PLP, RAID_CMD_PARITYOUT, pHeadReq->raidGroup);
    pReq->stream = stream;

    if (isPlpGroup)
    {
        pReq->reqHdr.auFmt = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KB;
    }
    else
    {
        if (stream == GC_STREAM_ID_CLOSE)
        {
            #if (CHECK_VALID_STREAM)
            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
            #endif
            pReq->reqHdr.auFmt = gStreamAuFmt[gGcCloseRuStream];
        }
        else if (stream!=BYTE_MASK)
        {
            #if (CHECK_VALID_STREAM)
            if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
            else {ASSERT(stream < NORMAL_STREAM_COUNT);}
            #endif
            pReq->reqHdr.auFmt = (stream == GC_STREAM_ID) ? gStreamAuFmt[gGcOpenRuStream] : gStreamAuFmt[stream];
        }
        else
        {
            pReq->reqHdr.auFmt = cMediaAuFmtE2e512BAux;
        }
    }

    if (isPlpGroup)
    {
        while (FTL_ChkBadBlock(paa))
        {
            if (++gPlpSPORInfo.die == MINISRU_PER_DIE) ASSERT(0);
            paa.b.lun   = DIE_TO_LN(gPlpSPORInfo.die);
            paa.b.ce    = DIE_TO_CE(gPlpSPORInfo.die);
            paa.b.ch    = DIE_TO_CH(gPlpSPORInfo.die);
        }
        pReq->reqHdr.die  = MINIRU_TO_DIE(gPlpSPORInfo.blk, gPlpSPORInfo.die);
    }
    else
    {
        pReq->reqHdr.die  = MINIRU_TO_DIE(gPlpSPORInfo.blk, gSlcBadBlk[paa.b.block].raidPu);
    }

    // Fill Dummy Aux
    pReq->sq.auxAddr   = ((uint32_t)gP2LAuxBufAddr);

    paaIdx = 0;
    startPlane = paa.b.plane;
    planeCount = (gNfInfo.numPlane); // SLC 4 plane

    sRu       = MINIRU_TO_SRU(paa.b.block);
    paa.b.lun = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.ce  = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.ch  = DIE_TO_CH(pReq->reqHdr.die);

    if (isPlpGroup == TRUE)
    {
        gPlpStateInfo.plpLastRaidDie = pReq->reqHdr.die;
        gPlpStateInfo.plpLastRaidWl  = pHeadReq->wlIdx;
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] D.W|%02x.%04x\n", gPlpStateInfo.plpLastRaidDie, gPlpStateInfo.plpLastRaidWl));
        #endif
    }

    PlmtCtrl_PlpCreatSlcPaa(pReq, paa, startPlane, planeCount, sRu);

    paaIdx          = planeCount - startPlane;
    pReq->sq.paaCnt = paaIdx * gNfInfo.numFrag;

    PlmrCtrl_PlpProcBeReq(pReq, isPlpGroup);
    gPlpBufferMediaReqCnt++;
    Debug_Log(cLogSpor, cLogDebug, ("Send Raid Flush Request, PaaCnt|%x bufAddr|%x ID|%x\n", pReq->sq.paaCnt, (uint32_t)pReq->sq.bufAddr, pReq->reqHdr.rid));
    #endif
}
#endif // RAID
#endif // PLP_SERVICE

MODULE_SECTION_ITCM

/*
---------------------------------GC Relate--------------------------------------
-------------------------------------v------------------------------------------
*/

//-----------------------------------------------------------------------------
/**
    Check trigger gc or not

    @param[in]  Pu index
**/
//-----------------------------------------------------------------------------
void PlmtCtrl_CheckGcTrigger(void)
{
    uint32_t puActivate, avaCnt;
    bool     gcEnable = FALSE, error = FALSE;

    if (gGcStateInfo.forceStopGc == TRUE) return;

    puActivate = GC_CHK_ACT();

    // 1. Check error pool
    if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_ERROR_HIGH) || PU_POOL_CNT(SRU_PU_ID, RU_STATE_ERROR_MIDDLELOW))
    {
        gcEnable = error = TRUE;
    }

    // 2. Check wear leveling
    if ( (error == FALSE) &&            \
         ((puActivate == FALSE) ||      \
         ((puActivate) && (gGcStateInfo.weight.errorCase == GC_ERROR_NON))) )
    {
        gcEnable = GC_CheckWearLeveling();
    }

    // 3. check gc write error
    if (gGcStateInfo.progError == TRUE) gcEnable = TRUE;

    // 4. Check free ru count
    avaCnt = PU_AVAILABLE_RU_CNT();

    // 4-1.Emergency gc check
    if (avaCnt <= GC_WARNING_CNT)
    {
        gGcStateInfo.weight.gcByPass  = TRUE;

        if ((avaCnt <= GC_EMR_CNT) && (gGcStateInfo.weight.critical == FALSE))
        {
            gGcEmergencyInfo.check        = TRUE;

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = 1;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcEnterEmergency, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] \033[7;31mEmergency gc start\033[m\n"));
            gGcStateInfo.weight.critical  = TRUE;
            gGcStatistic.depStartTime     = HalTimer_ReadGlobalTimerTick();
            gGcStatistic.depNum++;
        }
    }

    // 4-2.Normal gc check
    if ((gcEnable == FALSE) && (avaCnt <= GC_QOS_RU_CNT_FORCE()))
    {
        gcEnable = TRUE;
    }
    else
    {
        if (gGcStateInfo.fsm != GC_ST_IDLE)
        {
            gcEnable = TRUE;
        }
        else
        {
            GC_CLR_ACT();
        }
    }

    // 5 Force close dest block
    if ((!gcEnable) && (gGcStateInfo.weight.forceCloseDest))
    {
        gcEnable = TRUE;
    }

    if (gcEnable)
    {
        GC_SET_ACT();
        if (gGcActInfo.activate == FALSE)   gGcActInfo.activate = TRUE;
        if (puActivate == FALSE)
        {
            PlacementMgr_t* plmtMgr;
            uint32_t        plmtID, sru;

            plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
            plmtMgr = &PLMTMGR(plmtID);
            sru     = plmtMgr->paaL.ru;

            if (sru != INVALID_RU)
            {
                gGcStateInfo.stream = SRU_NODE_STRM(sru);

                if (gGcStateInfo.destRu == GC_DEFAULT_RU)
                {
                    gGcStateInfo.destRu = sru;
                    GC_DivideSruInfo(&gGcStateInfo, TRUE, SRU_NODE_STRM(plmtMgr->paaL.ru));
                }
                else if (gGcStateInfo.destRu != sru)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Warning SRU|0x%4x not match 0x%4x\n", gGcStateInfo.destRu, sru));
                    ASSERT(0);
                    // gGcStateInfo.destRu = sru;
                }
            }

            GC_CheckQos(QOS_COUNT_CLR);
        }
    }
    else if ((gGcActInfo.activate) && (GC_CHK_ACT() == FALSE))
    {
        // Check all acr job finish
        if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Acr job not finished yet\n"));
        }
        else
        {
            gGcActInfo.activate = FALSE;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Get gc destination ru

    @param[out] Ru
**/
//-----------------------------------------------------------------------------
uint16_t PlmtCtrl_GetGcDestRu(void)
{
    PlacementMgr_t *plmtMgr;
    uint32_t        plmtID;
    uint8_t         gcStop = FALSE;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogAllocGCInfo_t  TraceLogAllocGCInfo = {0};
    #endif
    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr = &PLMTMGR(plmtID);

    if (IS_CUR_PLMT_NEW(plmtID))
    {
        gcStop                  = gForceStopGc;
        plmtMgr->paaL.ru        = PlmtCtrl_AllocateRU(plmtID, GC_STREAM_ID);
        gForceStopGc            = gGcStateInfo.forceStopGc = gcStop;
        BUFIDX_OF_PLID(plmtID)  = GC_BUF_UNALLOC_IDX;

        #if (VPINFO_ENABLE == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d FPC|%3d EC|%d\n",
            plmtMgr->paaL.ru, GC_STREAM_ID, PU_AVAILABLE_RU_CNT(), gBadDieInfo[GC_STREAM_ID].maxDieCnt, (gSRUFullPlaneCnt[plmtMgr->paaL.ru] - 1), SRU_NODE_EC(plmtMgr->paaL.ru)));
        #else
        Debug_Log(cLogGc, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d EC|%d\n",
            plmtMgr->paaL.ru, GC_STREAM_ID, PU_AVAILABLE_RU_CNT(), gBadDieInfo[GC_STREAM_ID].maxDieCnt, SRU_NODE_EC(plmtMgr->paaL.ru)));
        #endif

        //Tracelog
        #if (BUF_TRACELOG_ENABLE)
        TraceLogAllocGCInfo.GCpaaLru        = plmtMgr->paaL.ru;
        TraceLogAllocGCInfo.GCRuType        = GC_STREAM_ID; //G
        TraceLogAllocGCInfo.GCRuCnt         = PU_AVAILABLE_RU_CNT();
        TraceLogAllocGCInfo.GCDieCnt        = gBadDieInfo[GC_STREAM_ID].maxDieCnt;
        TraceLogAllocGCInfo.GCEraseCnt      = SRU_NODE_EC(plmtMgr->paaL.ru);

        TRACELOG_RECORD_INFO(cTrAllocGc, &TraceLogAllocGCInfo, sizeof(TraceLogAllocGCInfo_t));
        #endif
    }

    return plmtMgr->paaL.ru;
}

//-----------------------------------------------------------------------------
/**
    Assign Gc Dest Pba

    @param[in]  Placement index
    @param[in]  Host lba
    @param[in]  Namespace index
**/
//-----------------------------------------------------------------------------
void PlmtCtrl_AssignGcPba(const uint32_t plmtID, const uint32_t laa, const uint32_t nsId)
{
    PlacementMgr_t* plmtMgr = &PLMTMGR(plmtID);
    Aux_t*          pAuxBuf;
    uint32_t        pageInc, sizePerPu, oneWlAuCnt = 0, numFrag, numProgUnit, progPu, bufIdx;
    uint8_t         stream;

    numFrag     = gNfInfo.numFrag;
    numProgUnit = gNfInfo.numProgUnit;
    oneWlAuCnt  = numFrag * numProgUnit;
    pageInc     = numProgUnit;
    progPu      = plmtMgr->puIdx;
    stream      = GC_STREAM_ID;
    pAuxBuf     = &gAuxDtcmBuff[AUXBUF_OFST(stream, plmtMgr->paaL.ofst)];

    #if (VPINFO_ENABLE == TRUE)
    uint32_t vpInfo = gGcStateInfo.pDestVpInfo[progPu].vpInfo;

    sizePerPu   = VPINFO_TO_PL_CNT(vpInfo) * oneWlAuCnt;
    #else
    sizePerPu   = gNfInfo.numPlane * oneWlAuCnt;
    #endif

    bufIdx      = BUFIDX_OF_PLID(plmtID);

    if (bufIdx == GC_BUF_UNALLOC_IDX)
    {
        BUFIDX_OF_PLID(plmtID)      = bufIdx = BuffMgr_AlocGcBuf(sizePerPu);
        gGcBufInfo[bufIdx].acrIdx   = ACR_Allocate();
        gGcBufInfo[bufIdx].destRu   = gGcStateInfo.destRu;
        gGcBufInfo[bufIdx].progWl   = plmtMgr->paaL.page / numProgUnit;
        gGcBufInfo[bufIdx].progPu   = progPu;
        #if (VPINFO_ENABLE == TRUE)
        gGcBufInfo[bufIdx].vpInfo.all8 = vpInfo;
        #endif
    }

    pAuxBuf->wr.laa     = laa;
    pAuxBuf->wr.nsId    = nsId;

    if ((1 + plmtMgr->paaL.ofst++) == sizePerPu)
    {
        Aux_t*  pFlushAux = NULL;
        uint8_t nextPu = TRUE;

        plmtMgr->paaL.ofst      = 0;
        BUFIDX_OF_PLID(plmtID)  = GC_BUF_UNALLOC_IDX;

        pFlushAux = (Aux_t*)((uint32_t)gGCAuxBuffer + ((uint32_t)((bufIdx * CACHE_FLUSH_ONE_DIE_CNT)) * sizeof(Aux_t)));
        MEM_COPY(pFlushAux, &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], (sizePerPu * sizeof(Aux_t)));

        if (gGcShutInfo.step != GC_SHUTDOWN_CLOSE_WL)
        {
            P2L_UpdatePba(plmtID, plmtMgr, gGcStateInfo.destRu, stream);
        }

        while (nextPu)
        {
            if ((1 + plmtMgr->puIdx++) == PU_NUM_PER_SPU)
            {
                plmtMgr->puIdx      = 0;
                plmtMgr->paaL.page += pageInc;

                if (plmtMgr->paaL.page == TLC_PAGE_NUM)
                {
                    #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /* OneBinOK */
                    PlmtCtrl_PushRu(plmtMgr->paaL.ru, (RU_STATE_CLOSE + SRU_NODE_STRM(plmtMgr->paaL.ru)), RU_SORT_TAIL);
                    #endif
                    plmtMgr->paaL.page = 0;
                    plmtMgr->paaL.ru   = INVALID_RU;
                    break;
                }
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                else
                {
                    RaidReq_t* pRaidReq  = Raid_PopReqHead(RAID_REQ_POOL_FREE);
                    uint32_t   raidDie;

                    raidDie = gBadDieInfo[GC_STREAM_ID].raidDie;

                    pRaidReq->wlIdx      = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
                    pRaidReq->sRuIdx     = plmtMgr->paaL.ru;
                    pRaidReq->ru         = pRaidReq->sRuIdx;
                    pRaidReq->procDie    = raidDie;
                    pRaidReq->reqDoneCnt = (PU_NUM_PER_SPU - gBadDieInfo[GC_STREAM_ID].maxDieCnt - 1);
                    #if (VPINFO_ENABLE)
                    pRaidReq->fullPlane  = FALSE;
                    #endif

                    Raid_PushReq(stream, pRaidReq);
                }
                #endif
            }

            if (CHK_PU_VALID(plmtMgr->puIdx, GC_STREAM_ID) == FALSE)
            {
                continue;
            }

            if (gGcShutInfo.step != GC_SHUTDOWN_CLOSE_WL)
            {
                nextPu = P2L_FlushReq(plmtMgr, plmtID, stream);
            }
            else
            {
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */

                uint32_t raidDie = gBadDieInfo[GC_STREAM_ID].raidDie;

                if (plmtMgr->puIdx == raidDie)
                {
                    nextPu = TRUE;
                }
                else
                #endif
                {
                    nextPu = FALSE;
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Process gc dummy flush case

    @param[in]  Dummy type
    @param[out] Dummy flush finish or not
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_ProcGcDummyFlush(const tGC_DUMMY_TYPE dummyType)
{
#if (ENABLE_GC == TRUE)
    PlacementMgr_t* plmtMgr;
    AcrOldPba*      pOldAcr;
    FioReq_t*       pReq;
    FtlFragPba4B_t  oldPba;
    uint32_t        plmtID;
    uint32_t        bufIdx, destRu, updPu, fioFreeCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE], dummyAuCnt = 0, acrIdx, dummyValue = GC_DUMMY_MASK;
    uint32_t        updIdx, raidGroup, maxCnt;
    bool            end = FALSE;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr = &PLMTMGR(plmtID);
    bufIdx  = BUFIDX_OF_PLID(plmtID);
    destRu  = plmtMgr->paaL.ru;

    if ((destRu < INVALID_RU) && (destRu >= SI_SLC_RU_PER_PU))
    {
        if (gGcStateInfo.destRu >= GC_DEFAULT_RU)
        {
            gGcStateInfo.destRu = destRu;
            GC_DivideSruInfo(&gGcStateInfo, TRUE, SRU_NODE_STRM(plmtMgr->paaL.ru));

            #if (VPINFO_ENABLE)
            Debug_Log(cLogGc, cLogInfo, ("[PLMT] Dummy Fill Dest SRU|0x%4x vpInfo!\n", destRu));
            #endif
        }
    }

    if ( ((bufIdx == GC_BUF_UNALLOC_IDX) && (dummyType == GC_DUMMY_CHECK_WL)) || \
         (destRu == INVALID_RU) )
    {
        return (TRUE);
    }

    if (dummyType == GC_DUMMY_FORCE_MULTI_WL)
    {
        dummyValue = DWORD_MASK;
    }

    do
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= GC_INTERNAL_RSVD_RAID_REQ)  return (FALSE);
        #endif

        updIdx  = plmtMgr->paaL.ofst;
        updPu   = plmtMgr->puIdx;

        if ( ((bufIdx == GC_BUF_UNALLOC_IDX) && ((GC_BUF_CNT_QUICK_CHECK == 0) && (gFastWriteBufBmp == 0))) || \
             (ACR_FAST_PEEK_FREE_CNT() == 0)                                                                || \
             (fioFreeCnt < FIO_INTER_RSVD_CNT)                                                              || \
             (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT))
        {
            // Update dummy count to statistic data
            GC_STAT_MASK_CNT_UPDATE(dummyAuCnt);
            return (FALSE);
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        raidGroup   = gRaidReqInfo->tail[GC_STREAM_ID]->raidGroup;
        #endif

        //-------Assign New Pba
        PlmtCtrl_AssignGcPba(plmtID, dummyValue, BYTE_MASK);
        dummyAuCnt++;

        if (bufIdx == GC_BUF_UNALLOC_IDX)
        {
            bufIdx = BUFIDX_OF_PLID(plmtID);
            ASSERT(bufIdx != GC_BUF_UNALLOC_IDX);
        }

        //-------Write dummy old pba, laa & nsid to acr ddr
        acrIdx          = gGcBufInfo[bufIdx].acrIdx;
        pOldAcr         = ACR_GET_OLD_PTR(acrIdx);
        oldPba.all32    = DWORD_MASK;

        #if (VPINFO_ENABLE == TRUE)
        uint32_t destPlaneCnt = gGcStateInfo.pDestVpInfo[updPu].cnt;

        maxCnt  = (destPlaneCnt * gNfInfo.numFrag * gNfInfo.numProgUnit);
        #else
        maxCnt  = (MAX_AU_CNT_PER_WL);
        #endif

        ACR_UpdateOldInfo(pOldAcr, updIdx, DWORD_MASK, BYTE_MASK, 0, oldPba, maxCnt);

        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[PLMT] PU|%3x dest RU|0x%4x dummy\n",
                    destPu, gGcStateInfo.destRu));
        #endif

        if (++gGcBufInfo[bufIdx].readDoneCnt == gGcBufInfo[bufIdx].minWriteCnt)
        {
            pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            pReq->sq.gcBufIdx   = bufIdx;
            pReq->plmtID        = plmtID;
            pReq->sRu           = gGcStateInfo.srcRu;
            #if (CHECK_VALID_STREAM)
            ASSERT(SRU_NODE_STRM(destRu) < NORMAL_STREAM_COUNT);
            #endif
            pReq->reqHdr.auFmt  = gStreamAuFmt[SRU_NODE_STRM(destRu)];
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            pReq->sq.raidCmd    = RAID_CMD_XOR;
            pReq->sq.raidGroup  = raidGroup;
            #endif
            GC_ProcWriteReq(pReq);
            fioFreeCnt--;
        }

        bufIdx  = BUFIDX_OF_PLID(plmtID);

        if (plmtMgr->paaL.ru == INVALID_RU) break;

        switch (dummyType)
        {
            case GC_DUMMY_CHECK_WL:
            case GC_DUMMY_FORCE_SINGLE_WL:
            case GC_DUMMY_FORCE_MULTI_WL:
            {
                if (bufIdx == GC_BUF_UNALLOC_IDX)
                {
                    end = TRUE;
                    break;
                }
            }
            case GC_DUMMY_FORCE_RU:
            {
                break;
            }
            default:
            {
                ASSERT(0);
                break;
            }
        }

        if (end) break;
    } while (TRUE);

    if (plmtMgr->paaL.ru == INVALID_RU)
    {
        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[PLMT] PU|%3x Dummy close dest RU|0x%4x!\n", destPu, gGcStateInfo.destRu));
        #endif
        gGcStateInfo.destRu = gGcStateInfo.destRu = GC_DEFAULT_RU;
    }

    GC_STAT_MASK_CNT_UPDATE(dummyAuCnt);
#endif
    return (TRUE);
}

//-----------------------------------------------------------------------------
/**
    Gc Check force flush

    @param[out] Flush issue or not
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_CheckGcForceFlush(void)
{
#if (ENABLE_GC == TRUE)
    return (PlmtCtrl_ProcGcDummyFlush(GC_DUMMY_CHECK_WL));
#else
    return (TRUE);
#endif
}

//-----------------------------------------------------------------------------
/**
    Gc force close one wl

    @param[out] Flush issue or not
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_CloseGcSingleWL(void)
{
#if (ENABLE_GC == TRUE)
    return PlmtCtrl_ProcGcDummyFlush(GC_DUMMY_FORCE_SINGLE_WL);
#else
    return (TRUE);
#endif
}

//-----------------------------------------------------------------------------
/**
    Gc force close n wl

    @param[in]  Process shutdown
    @param[out] Flush issue
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_CloseGcDestWl(const bool isShutDown)
{
#if (ENABLE_GC == TRUE)
    PlacementMgr_t* plmtMgr;
    uint32_t        plmtID;
    uint16_t        currWl, goalWl, p2lWl, currPu, destPu, P2LPu, raidDie;
    uint8_t         stream;

    stream  = GC_STREAM_ID;
    plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr = &PLMTMGR(plmtID);
    currWl  = plmtMgr->paaL.page / gNfInfo.numProgUnit;
    currPu  = plmtMgr->puIdx;
    goalWl  = gGcShutInfo.padding.goalWl;
    p2lWl   = gGcShutInfo.padding.p2lWl;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    P2LPu  = gBadDieInfo[GC_STREAM_ID].lastP2LDie, raidDie = gBadDieInfo[GC_STREAM_ID].raidDie;
    #endif

    while (currWl != goalWl)
    {
        if (plmtMgr->paaL.ru == INVALID_RU) break;

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if ((currWl == p2lWl) && (currPu == P2LPu))
        #else
        if ((currWl == p2lWl) && (currPu == (MAX_DIE_NUM - 2)))
        #endif
        {
            gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gShutdownInfo.gcDummyVac; //dummyVac (Gc SD);

            if (currWl == NAND_LAST_WL) // Gc close
            {
                plmtMgr->puIdx--;
                PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, isShutDown);
                currWl = 0;
            }
            else // Gc half
            {
                P2L_ShutdownP2L(plmtMgr, plmtID, stream, isShutDown);
                currWl = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
                if (isShutDown == FALSE)
                {
                    uint16_t maxDieCnt;

                    #if (P2L_DEBUG_SHUTDOWN == TRUE)
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[GC  ] before totalCnt|0x%8X Dummy|%X\n",
                        gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt, gShutdownInfo.gcDummyVac));
                    #endif

                    maxDieCnt = gBadDieInfo[GC_STREAM_ID].maxDieCnt;

                    #if (VPINFO_ENABLE == TRUE)
                    uint32_t p3Cnt, fullPlaneCnt = gSRUFullPlaneCnt[plmtMgr->paaL.ru];

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    fullPlaneCnt -= 1;
                    #endif

                    p3Cnt = maxDieCnt - fullPlaneCnt;

                    gGcProgFailDummy = ((NAND_LAST_WL - (currWl-1)) * ((fullPlaneCnt * MAX_AU_CNT_PER_WL) + (p3Cnt * (gNfInfo.numPlane - 1) * gNfInfo.numFrag * gNfInfo.numProgUnit)));
                    #else
                    gGcProgFailDummy = (((NAND_LAST_WL - (currWl-1)) * (maxDieCnt)) * MAX_AU_CNT_PER_WL);
                    #endif
                    gShutdownInfo.gcDummyVac = (((NAND_LAST_WL - (currWl-1)) * (maxDieCnt)) * MAX_AU_CNT_PER_WL);
                }
            }

            #if (P2L_DEBUG_SHUTDOWN == TRUE)
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[GC  ] totalCnt|%d\n",
                gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt));
            #endif

            break;
        }
        else
        {
            if (gShutdownInfo.oldPu != plmtMgr->puIdx)
            {
                gShutdownInfo.oldPu       = plmtMgr->puIdx;
                gShutdownInfo.gcDummyVac += (P2L_AU_PER_PL_CNT * MAX_PL_PER_RU);
            }

            if (PlmtCtrl_ProcGcDummyFlush(GC_DUMMY_FORCE_MULTI_WL) == FALSE) return (FALSE);

            if (plmtMgr->paaL.ru == INVALID_RU)
            {
                break;
            }

            currWl  = plmtMgr->paaL.page / gNfInfo.numProgUnit;
            currPu  = plmtMgr->puIdx;
        }
    }
#endif
    return (TRUE);
}

//-----------------------------------------------------------------------------
/**
    Gc force close ru

    @param[out] Destination ru close done
**/
//-----------------------------------------------------------------------------
bool PlmtCtrl_CloseGcDestRu(void)
{
#if (ENABLE_GC == TRUE)
    PlacementMgr_t* plmtMgr;
    uint32_t        plmtID;
    uint16_t        destRu;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr = &PLMTMGR(plmtID);
    destRu  = plmtMgr->paaL.ru;

    if (destRu == INVALID_RU)
    {
        Debug_Log(cLogGc, cLogDebug, ("[PLMT] GC FORCE NULL\n"));
        return (TRUE);
    }

    if (PlmtCtrl_ProcGcDummyFlush(GC_DUMMY_FORCE_RU) == FALSE)
    {
        return (FALSE);
    }

    Debug_Log(cLogGc, cLogInfo, ("[GC  ] G SRU|0x%4x Force close finish\n", destRu));
#endif
    return (TRUE);
}

/*
-------------------------------------^------------------------------------------
---------------------------------GC Relate--------------------------------------
*/

DRAM_CODE void PlmtCtrl_DumpPlmtMgr(uint32_t plmtID, bool dumpAll)
{
    if (dumpAll == TRUE)
    {
        for(plmtID = 0;plmtID < MAX_PLACEMENT_ID_CNT;plmtID++)
        {
            #if (VPINFO_ENABLE == TRUE)
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("    Plmt |%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d vpCnt|%d vpBmp|%1x\n"
            ,plmtID
            ,gPlmtMgr[plmtID].puIdx
            ,gPlmtMgr[plmtID].paaL.ru
            ,gPlmtMgr[plmtID].paaL.page
            ,gPlmtMgr[plmtID].paaL.ofst
            ,gPlmtMgr[plmtID].validPlInfo->cnt
            ,gPlmtMgr[plmtID].validPlInfo->bmp));
            #else
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("    Plmt |%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
            ,plmtID
            ,gPlmtMgr[plmtID].puIdx
            ,gPlmtMgr[plmtID].paaL.ru
            ,gPlmtMgr[plmtID].paaL.page
            ,gPlmtMgr[plmtID].paaL.ofst));
            #endif
        }
    }
    else
    {
        #if (VPINFO_ENABLE == TRUE)
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("    Plmt |%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d vpCnt|%d vpBmp|%1x\n"
        ,plmtID
        ,gPlmtMgr[plmtID].puIdx
        ,gPlmtMgr[plmtID].paaL.ru
        ,gPlmtMgr[plmtID].paaL.page
        ,gPlmtMgr[plmtID].paaL.ofst
        ,gPlmtMgr[plmtID].validPlInfo[gPlmtMgr[plmtID].puIdx].cnt
        ,gPlmtMgr[plmtID].validPlInfo[gPlmtMgr[plmtID].puIdx].bmp));
        #else
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("    Plmt |%4d: Pu|%3x Ru|0x%4x pg|%3x ofst|%d\n"
        ,plmtID
        ,gPlmtMgr[plmtID].puIdx
        ,gPlmtMgr[plmtID].paaL.ru
        ,gPlmtMgr[plmtID].paaL.page
        ,gPlmtMgr[plmtID].paaL.ofst));
        #endif
    }
}

DRAM_CODE void PlmtCtrl_SetBadBlock(uint8_t type, uint16_t pu, uint8_t plane, uint16_t block)
{
    if (gBadBlockCnt < BAD_BLOCK_CNT)
    {
        BadBlockMgr_t badBlock, chkblock;
        uint32_t badCnt = 0, setBad = TRUE, chkPu;

        while(badCnt < gBadBlockCnt)
        {
            chkblock = gBadBlock[badCnt];
            chkPu    = LEH_TO_DIE(chkblock.lun, chkblock.ce, chkblock.ch);
            if((chkblock.block == block) && (chkPu == pu) && (chkblock.plane == plane))
            {
                setBad = FALSE;
                break;
            }
            badCnt++;
        }

        #if (PUSH_RU_TO_DEFECT == TRUE)
        if(setBad == TRUE)
        {
            badBlock.errorType = type;
            badBlock.lun       = DIE_TO_LN(pu);
            badBlock.ce        = DIE_TO_CE(pu);
            badBlock.ch        = DIE_TO_CH(pu);
            badBlock.plane     = plane;
            badBlock.block     = block;

            gBadBlock[gBadBlockCnt].all32 = badBlock.all32;

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[PLMT] BAD T|%x Idx|%3X SRU|0x%4X CH.CE.LUN|%1X.%1X.%1X Pl|%1d\n",
                gBadBlock[gBadBlockCnt].errorType, gBadBlockCnt,
                gBadBlock[gBadBlockCnt].block,
                gBadBlock[gBadBlockCnt].ch,
                gBadBlock[gBadBlockCnt].ce,
                gBadBlock[gBadBlockCnt].lun,
                gBadBlock[gBadBlockCnt].plane));
            gBadBlockCnt++;
            smSrsVucInfo.badBlockQuanity = gBadBlockCnt;

            if (badBlock.errorType == cEraseError)   gEraseFailCnt++;
            if (badBlock.errorType == cProgramError) gWriteFailCnt++;
        }
        #endif
    }
    else
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Bad block cnt full\n"));
    }

    #if (VPINFO_ENABLE == TRUE)
    PU_RU_NODE_FAIL_PLBMP(pu, block) |= BIT(plane);
    #endif
}
#if (P2L_AUX_ERROR_FW_XOR == TRUE)
DRAM_CODE void PlmtCtrl_AuxFwRecovery(FioReq_t* pReq ,uint32_t paaCnt)
{
    uint32_t auFmt     = pReq->reqHdr.auFmt;
    uint32_t cacheSize = gStreamSsdSize[auFmt - cMediaAuFmtE2e4KBAux];

    for (uint8_t idx = 0; idx < paaCnt; idx++)
    {
        uint32_t* auxRaidBuf = (uint32_t*)((GET_RAID_XOR_XFER_BUFF(pReq->sq.raidGroup))  + ((idx * (cacheSize + sizeof(Aux_t)))));
        for(uint8_t auxIdx = 0 ; auxIdx < P2L_AUX_SIZE_PER_4B ; auxIdx++)
        {
            gAuxRaidErrorChkBuf[P2L_AUX_SIZE_PER_4B * idx + auxIdx] ^= auxRaidBuf[auxIdx];

        }
        //Debug_Log(cLogData, cLogError, ("[RECV][XOR][AUX ]idx%d pu:%2d DW %8X %8X %8X %8X addr|%8X\n",idx,pReq->reqHdr.die, gAuxRaidErrorChkBuf[idx * 2] , gAuxRaidErrorChkBuf[idx * 2 + 1] , auxRaidBuf[0] , auxRaidBuf[1] , auxRaidBuf));
    }
}
#endif
DRAM_CODE void PlmtCtrl_DumpBadBlock(void)
{
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("Bad block cnt :%x\n", gBadBlockCnt));

    for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Bad block idx:%d type :%x. lun:%2d. ce:%2d. ch:%2d. plane:%2d. block:%4x\n",
            idx,
            gBadBlock[idx].errorType,
            gBadBlock[idx].lun,
            gBadBlock[idx].ce,
            gBadBlock[idx].ch,
            gBadBlock[idx].plane,
            gBadBlock[idx].block));
    }
}
DRAM_CODE void PlmtCtrl_DumpEraseInfo(void)
{
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("gEraseMgr: PU|%3d eDc|%2d mC|%2d err|%2d bH|%x bT|%x sEs|%2d nS|%d cS|%2d IG|%3d DC|%3d tEc|%2d\n",
        gEraseMgr.pu,
        gEraseMgr.eraseDoneCnt,
        gEraseMgr.maxCnt,
        gEraseMgr.errOccured,
        gEraseMgr.bmpHead,
        gEraseMgr.bmpTail,
        gEraseMgr.setEsn,
        gEraseMgr.noSru,
        gEraseMgr.changeSru,

        gEraseMgr.issueGroup,
        gEraseMgr.doneCnt,
        gEraseMgr.totalEc ));

    for (uint8_t group = 0; group < MAX_PU_GROUP; group++)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("G:%2d I/D:BMP|%x/%x\n",
        group, gEraseMgr.issuebmp[group], gEraseMgr.donebmp[group]));
    }

    for(uint16_t stream = 0; stream < MAX_STREAM_NUM; (stream+=16))
    {
        for(uint16_t gp = 0; gp < MAX_PU_GROUP; gp++)
        {
            D_PRINTF("[P2L] CurrH: stream|%2d group|%1d CurrH|%x\n", stream, gp, gCurrHeaderBmp[stream * MAX_PU_GROUP + gp] );
        }
        D_PRINTF("[P2L] BBInfo: raidDie|%2d lastP2LDie|%2d p2LInfoDie|%2d maxDieCnt|%2d\n",
            gBadDieInfo[stream].raidDie,
            gBadDieInfo[stream].lastP2LDie,
            gBadDieInfo[stream].p2LInfoDie,
            gBadDieInfo[stream].maxDieCnt  );
    }

    for(uint16_t ec = 0; ec < (MAX_ERASE_DONE_CNT + 1); ec++)
    {
        for(uint16_t gp = 0; gp < MAX_PU_GROUP; gp++)
        {
            D_PRINTF("[P2L] CurE: ec|%2d group|%1d CurrE|%x\n", ec, gp, gCurrEraseBmp[ec * MAX_PU_GROUP + gp] );
        }
    }
}
