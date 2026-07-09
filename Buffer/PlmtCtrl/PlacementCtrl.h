#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief recliamUnit Manager API header
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NandPkg.h"
#include "BuildPkg.h"
#include "Debug.h"
#include "MemIo.h"
#include "BufMgr.h"
#include "BufferMsg.h"
#include "Fio.h"
#include "Gc.h"
#if (PLP_SERVICE_TEST)
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif
#endif
#include "WarmBootStatistics.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
#define MAX_NM_PLACEMENT_ID_CNT     (MAX_NPU_NUM * MAX_STREAM_NUM)
#define MAX_PU_GROUP                (gNfInfo.numDie >> 5)
#define ELS_VALID_ADU_PER_PL        (gNfInfo.numFrag)
#define TLC_VALID_ADU_PER_PL        (gNfInfo.numFrag * gNfInfo.numProgUnit)
#define MAX_PLACEMENT_ID_NM_START   (MAX_DIE_NUM * MAX_STREAM_NUM)
#define PU_NUM_PER_SPU              (gNfInfo.numDie)
#define NUM_FLUSH_EXTRA_WL          (gNfInfo.wlPerLayer)
#define NM_P2L_SHUTDOWN_MAX_PU_CNT  (2)
#define DEST_ERRFLUSH_EXTRA_WL      (1)
#define NAND_LAST_WL                (gNfInfo.numWl - 1)
#define MDTS_CNT_4K                 (32)
#define GC_CHK_STREAM_VAC_RU_CNT    (3)
#define MAX_CHK_ERASE_CNT           (gEraseMgr.oneShotCnt)
#define MAX_ERASE_JOB_CNT           ((gNfInfo.numDie == SI_MAX_PU_PER_RU)? 8 : (gNfInfo.numCh))
#define CHK_PU_VALID(PU,STRM)       ((gCurrHeaderBmp[(STRM * MAX_PU_GROUP + (PU >> 5))]) & BIT(PU&31))
#define PLMT_OPEN_STREAM_FMT_16K(S) (gStreamSsdSize[gBadDieInfo[S].destStream] * gNfInfo.numFrag)
#define PLMT_STREAM_FMT_16K(S)      (gStreamSsdSize[S] * gNfInfo.numFrag)
#define PLMT_STREAM_PU_VPINFO(ID,PU)(gPlmtMgr[ID].validPlInfo[PU].all8)
#define PLMT_STREAM_PU_VPCNT(ID,PU) (gPlmtMgr[ID].validPlInfo[PU].cnt)
#define PLMT_STREAM_PU_VPBMP(ID,PU) (gPlmtMgr[ID].validPlInfo[PU].bmp)
// -----------------------SPOR definition--------------------------------------
#if (PLP_SERVICE_TEST)
#define SLC_VALID_ADU_PER_PL         (gNfInfo.numFrag)
#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#define LBA_CNT_PER_TABLE            (48)
#else
#define LBA_CNT_PER_TABLE            (24)
#endif

#define E2E4KBAUX_CRC_SIZE           (8)
#endif
#define DEFAULT_SN                  (0x3FF)

// -----------------------TLC & ELS definition---------------------------------
#define PLMT_GET_2N_MOD(val, cnt)    (val & (cnt - 1))

#define TLC_PAGE_NUM                 (gNfInfo.numPage)
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
#define PLMTMGR(PID)                (gPlmtMgr[PID])
#define PMRU(PID)                   (PLMTMGR(PID).paaL.ru)
#define PMPG(PID)                   (PLMTMGR(PID).paaL.page)
#define PMPU(PID)                   (PLMTMGR(PID).puIdx)
#define PMOFT(PID)                  (PLMTMGR(PID).paaL.ofst)
#if (VPINFO_ENABLE == TRUE)
#define PMVINM(PID,PUID)            ((PLMTMGR(PID).validPlInfo) + PUID)
#define PMVIHDM(PID)                (PLMTMGR(PID).validPlInfo)
#endif
#define VC(VI)                      (VI->cnt)
#define VB(VI)                      (VI->bmp)
#define IS_CUR_PLMT_NEW(PID)        (PMRU(PID) == INVALID_RU)
#define MIN_ADU_PER_WL              (TLC_VALID_ADU_PER_PL * MIN_PL_PER_RU)
#define CALC_MAX_DVI(X,Y)           (X % Y == 0 ? (X / Y + 1) : (X / Y + 2))
#define MAX_NUM_OF_PBA_GROUP        (3) //(6)//temp use for SLC(CALC_MAX_DVI(MDTS_CNT_4K, MIN_ADU_PER_WL))
#define PBABUF_ADDR(I,O)            (&gPbaBufAddr[I * gMaxGroupPerCmd + O])

#define PBABUF(I,O)                 (&gPbaBuffer[((I) * MAX_NUM_OF_PBA_GROUP) + (O)])
#define AUXBUF_ADDR(I,O)            (&gAuxBufAddr[I * gMaxAduPerPu + O])
#define AUXBUF_OFST(S,O)            (((S) * MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL) + (O))
#define AUX_BUFF_VALUE(LAA, NSID)   ((LAA) | ((NSID) << 32))
#define BAD_BLOCK_SIZE              (8192)
#define BAD_BLOCK_CNT               (BAD_BLOCK_SIZE / sizeof(BadBlockMgr_t))
#define GET_STR_IDX_FROM_PTR(E)     ((StreamResource_t*)E - gStreamResourceEntry)

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#define GET_RAID_READ_BUFF(GROUP)         (uint32_t)((uint32_t)gPlpRaidReadBuf + (GROUP * gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage))
// #define GET_RAID_XOR_XFER_BUFF(GROUP,DIE) (uint32_t)((uint32_t)gRaidXorXferBuf + (GROUP * gNfInfo.sizeFullPage * gNfInfo.numDie) + DIE * gNfInfo.sizeFullPage)
#define GET_RAID_XOR_XFER_BUFF(GROUP) (uint32_t)((uint32_t)gRaidXorXferBuf + (GROUP * gNfInfo.sizeFullPage))
#endif

//! @brief: placectrl Mode
typedef enum
{
    cPlmtCtrlHDM = 0,
    cPlmtCtrlNM,
}cPlmtMode_t;
typedef enum
{
    cNoneError = 0,
    cEraseError,
    cProgramError,
    cReadError,
    cInternalReadError,
    cNpdError
}cBadBlock_t;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

enum
{
    PLMT_ST_AR  = 0,         // placement alloc ru/sRu
    PLMT_ST_IE,              // placement issue Erase
    PLMT_ST_CNT,
};

enum
{
    REPROG_ST_BUFCOPY = 0,
    REPROG_ST_WAITCOPY,
    REPROG_ST_PROG,
    REPROG_ST_CNT,
};

// ------ Host HDM ShutDown State
enum
{
    HOST_SHUTDOWN_CHECK = 0,
    // HOST_SHUTDOWN_DECIDE_DIECNT,
    HOST_SHUTDOWN_FLUSH,
    HOST_SHUTDOWN_P2L,
    HOST_SHUTDOWN_COMPLT
};

typedef struct
{
    union
    {
        uint16_t all16;

        struct
        {
            uint16_t step           : 4;
            uint16_t dieCnt         : 12;
        };
    };
} HostShutDown_t;
COMPILE_ASSERT((sizeof(HostShutDown_t) == 2), "2B only for Host ShutDown Info");

#if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
/// Placement Ctrl Backup Data for B0
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_PLACECTRL];
    struct{
        Aux_t               laaDtcmBuff[24*1];                      // (B5) Size =   8B *   24 =   192 ->   48 | (B6)  8B *  816 =  6528 -> 1632
        uint16_t            flushOrder[512];                        // (B5) Size =   2B *  512 =  1024 ->  256
    };


} WarmBootBackUpPlmCtrl_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpPlmCtrl_t) == WARM_BOOT_STS_SIZE_PLACECTRL, "Check PlmCtrl of structure!");
#endif

#if (BUF_TRACELOG_ENABLE)
// Trace Log Info struct
typedef struct
{
    uint32_t    paaLru;
    uint32_t    RuType;     // 0~2:H | 3:G
    uint32_t    RuCnt;
    uint32_t    DieCnt;
    uint32_t    eraseCnt;
} TraceLogAllocRUInfo_t;

typedef struct
{
    uint32_t    sru;
    uint32_t    RuCnt;
    uint32_t    FreeRuCnt;
} TraceLogRelSRUInfo_t;

typedef struct
{
    uint32_t    ru;
    uint32_t    PoolType;   // 0:REL | 1:WFR
    uint32_t    RuCnt;
    uint32_t    RuListCnt;
} TraceLogRelBlkInfo_t;

typedef struct
{
    uint32_t    GCpaaLru;
    uint32_t    GCRuType;   // 0:H | 1:G
    uint32_t    GCRuCnt;
    uint32_t    GCDieCnt;
    uint32_t    GCEraseCnt;
} TraceLogAllocGCInfo_t;

typedef struct
{
    uint32_t stream;
    uint32_t raidGroup;
    uint32_t sRuIdx;
    uint32_t wlIdx;
    uint32_t reqDoneCnt;
    uint32_t reqFree;
} TraceLogGetRaid_t;
COMPILE_ASSERT((sizeof(TraceLogGetRaid_t) == 4 * 6), "24B only for tBMSG_LIST");

typedef struct
{
    uint32_t    msgIdx;
    PaaL_t      paaL;
    uint16_t    wdrCnt;
    uint16_t    srvdLaaCnt;
} TraceLogFillUpInfo_t;

typedef struct
{
    WrBuffInfo_t bufInfo;
    PaaL_t       paaL;
    uint32_t     bufXferCnt;
    uint32_t     plmtID;
    uint16_t     nsId;
    uint16_t     hostCmdId;
    uint16_t     stream;
    uint16_t     startPu;
}TraceLogFlushInfo_t;
COMPILE_ASSERT((sizeof(TraceLogFlushInfo_t) == 4 * 6), "24B only for tBMSG_LIST");

typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t        raidCmd     :  2;
            uint32_t        raidGroup   :  8;
            uint32_t        ru          : 14;
            uint32_t        rsvd0       :  8;        // reserved
        };
    };

    union
    {
        uint32_t dw1;
        struct
        {
            uint32_t        reqDoneCnt  :   9;
            uint32_t        rid         :  10;
            uint32_t        paaCnt      :   8;
            uint32_t        rsvd1       :   5;        // reserved
        };
    };

    uint32_t gPlpRaidReadBMP;
    uint32_t raidDie;
}TraceLogRaidInfo_t;

typedef struct ATTR_PACKED

{
    union
    {
        uint64_t errInfo;
        struct
        {
            uint64_t        cmdIdx      : 16;
            uint64_t        raidCmd     : 2;
            uint64_t        raidGroup   : 7;
            uint64_t        reqDoneCnt  : 9; // BiCS5: 256 Die (16TB)
            uint64_t        css         : 8;
            uint64_t        pu          : 8;
            uint64_t        ru          : 11;
            uint64_t        rsvd        : 3;
        };
    };

    uint32_t        gPlpRaidIssue;
}TraceLogRaidErrInfo_t;
COMPILE_ASSERT(sizeof(TraceLogRaidErrInfo_t) == 12, "shall be equal to 1 DW");

typedef struct
{
    uint32_t laa;
    uint32_t paa;
    uint16_t laaType;
    uint16_t status;
} TraceLogRMWErrInfo_t;
COMPILE_ASSERT(sizeof(TraceLogRMWErrInfo_t) == 12, "shall be equal to 3 DW");

typedef struct
{
    uint32_t stream;
    uint16_t puIdx;
    uint16_t ru;
    uint16_t page;
    uint16_t endPage;
} TraceLogNPDDummyInfo_t;
COMPILE_ASSERT(sizeof(TraceLogNPDDummyInfo_t) == 12, "shall be equal to 3 DW");

typedef struct
{
    uint32_t    ru;
    uint32_t    status;
    uint32_t    pool;
    uint32_t    blkCnt;
} TraceLogPopListErrInfo_t;
COMPILE_ASSERT(sizeof(TraceLogPopListErrInfo_t) == 16, "shall be equal to 4 DW");
#endif

typedef struct
{
    uint32_t block        : 11;
    uint32_t endPage      : 11;
    uint32_t rsvd         : 10;
} BufNPDMgr_t;
COMPILE_ASSERT(sizeof(BufNPDMgr_t) == 4, "shall be equal to 1 DW");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern PlacementMgr_t*      gPlmtMgr;
#if (VPINFO_ENABLE == TRUE)
extern ValidPlaneInfo_t*    gVpInfoAddr;
extern ValidPlaneInfo_t*    gCurrEraseVpI;
#endif
extern BadBlockMgr_t*       gBadBlock;
extern uint32_t             gBadBlockCnt;
extern uint32_t             gEraseFailCnt;
extern uint32_t             gWriteFailCnt;
extern uint32_t             gCurMaxEc;

extern uint8_t           gMaxGroupPerCmd;
// extern Pba_t    *gPbaBufAddr;
extern Aux_t*            gAuxDtcmBuff;
extern Aux_t*            gAuxBufAddr;
extern uint8_t           gMaxGroupPerCmd, gMaxAduPerPu;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern Pba_t             gPbaBuffer[(NUMBER_OF_HW_IO_CMD * MAX_NUM_OF_PBA_GROUP)];
extern uint8_t*          gDieProgCnt;
extern uint8_t*          gDieReadCnt;
extern uint8_t*          gDieEraseCnt;
extern uint32_t*         gCurrHeaderBmp;
extern uint32_t*         gCurrEraseBmp;
#if (TCG_ENABLE)
extern TcgUpdateInfo*    gTcgWriteBuff;
#endif
extern BadDieInfo*       gBadDieInfo;
extern uint8_t*          gSruValidPuCnt;
extern uint16_t          gErrorSruThres;
#endif
extern uint8_t           gForceStopGc;
extern uint8_t           gCaFakePlp;
extern uint16_t          gCurrFreeSru;
extern uint16_t          gServeRelQPu;
extern uint32_t          gXorCnt;
#if (PLP_SERVICE_TEST)
extern uint16_t volatile gPlpBufferMediaReqCnt;
extern uint16_t volatile gPlpBufferRaidReadCnt;
extern uint16_t          gPlpHostDataCnt;
extern uint16_t          gPlpHostDataTotalCnt;
extern uint32_t          gPlpRaidReadBMP;
extern uint32_t*         gPlpRaidReadBuf;
extern uint32_t*         gRaidXorXferBuf;
extern uint32_t*         gPlpRaidReadBufSlc;
extern uint32_t*         gPlpRaidAuxBuf;
extern uint32_t*         gPlpRaidTestBuf;
#endif
extern NMEraseMgr_t      gEraseMgr;
#if (TCG_ENABLE)
extern CSTR              gRuType[2];
#endif
extern BufNPDMgr_t*      gBufNPDMgr;
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
                    void        PlmtCtrl_OneTimeInit(InitBootMode_t initMode);
                    void        PlmtCtrl_ProcWriteCmplt(FioReq_t* pReq);
                    void        PlmtCtrl_ProcWriteError(FioReq_t* pReq);
 //                   void        PlmtCtrl_ProcEraseCmplt(FioReq_t* pReq);
                    void        PlmtCtrl_ProcPreErase(uint16_t thresholdCnt);
                    void        PlmtCtrl_EraseReqDone(FioReq_t* pReq);
                    void        PlmtCtrl_EraseReqError(FioReq_t* pReq);
                    void        PlmtCtrl_DumpEraseInfo(void);

//                    void        PlmtCtrl_ProcEraseError(FioReq_t* pReq);
ATTR_ALWAYS_INLINE  void        PlmtCtrl_CheckEraseCnt(void);
                    uint16_t    PlmtCtrl_AllocateRU(uint16_t plmtID, uint16_t stream);
                    bool        PlmtCtrl_PushRu(uint16_t ru, uint16_t pool, uint16_t sort);
                    uint16_t    PlmtCtrl_PushRu2Free(uint16_t sRu, uint16_t serPu, uint16_t serRu, uint16_t pool, uint16_t sort);

                    void        PlmtCtrl_ProcReleaseSru(void);
                    void        PlmtCtrl_SendCQ(uint16_t opCode, uint16_t hostCmdId);
// void PlmtCtrl_ProcHoldBuf(void);
//                    void        PlmtCtrl_ProcErase(uint8_t mode, uint16_t plmtID);
                    void        PlmtCtrl_CheckHoldBuf(uint32_t puid);
                    void        PlmtCtrl_UpdateVac(uint16_t ru, uint16_t wlCnt, uint16_t count);
                    void        PlmtCtrl_DumpPlmtMgr(uint32_t plmtID, bool dumpAll);
                    FioReq_t*   PlmtCtrl_PopFioReq(uint32_t op, uint32_t css, uint32_t idx, uint32_t plmtID, uint32_t destStream);

tBMSG_CMD_STATUS                PlmtCtrl_ShutDownFlush(LutAdminCmdMsg_t* pMsg, uint8_t type);
                    uint8_t     PlmtCtrl_ShutDownSkip(uint8_t streamId);
                    void        PlmtCtrl_GetFreePage(PlacementMgr_t *plmtMgr, uint32_t plmtID, uint8_t stream, uint8_t getraid);
tBMSG_CMD_STATUS                PlmtCtrl_CloseOpenWL(IpcCloseWL_t* pMsg);
                    void        PlmtCtrl_DieDummy(uint32_t targetstream);

#if(RMW_ENABLE == TRUE)
tBMSG_CMD_STATUS                PlmtCtrl_TrasferOne(MsgRW_t* pWriteMsg);
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    void        PlmtCtrl_RaidFioFill(uint32_t raidGroup, uint16_t stream, uint32_t plmtID, FioReq_t* pReq);
                    void        PlmtCtrl_GetRaidGroup(PlacementMgr_t* plmtMgr, uint8_t stream);
                    void        PlmtCtrl_ProcParityCmplt(FioReq_t* pReq);
                    void        PlmtCtrl_ProcRaidRecovery(FioReq_t* pReq);
                    void        PlmtCtrl_ProcReqDoneXor(FioReq_t* pReq);
                    void        PlmtCtrl_ProcReqDoneDataOut(FioReq_t* pReq);
                    void        PlmtCtrl_ProcReqErrRecovery(FioReq_t* pReq);
                    void        PlmtCtrl_ProcReqErrXor(FioReq_t* pReq);
                    void        PlmtCtrl_ProcReqErrDataOut(FioReq_t* pReq);
                    void        PlmtCtrl_SporRaidFullChk(void);
                    void        PlmtCtrl_ProcParityError(FioReq_t* pReq);
#endif
                    void        PlmtCtrl_SetBadBlock(uint8_t type, uint16_t pu, uint8_t plane, uint16_t ru);
                    void        PlmtCtrl_CheckGcTrigger(void);
                    uint16_t    PlmtCtrl_GetGcDestRu(void);
                    void        PlmtCtrl_AssignGcPba(const uint32_t plmtID, const uint32_t laa, const uint32_t nsId);
                    bool        PlmtCtrl_ProcGcDummyFlush(const tGC_DUMMY_TYPE dummyType);
                    bool        PlmtCtrl_CheckGcForceFlush(void);
                    bool        PlmtCtrl_CloseGcSingleWL(void);
                    bool        PlmtCtrl_CloseGcDestWl(const bool isShutDown);
                    bool        PlmtCtrl_CloseGcDestRu(void);
                    void        PlmtCtrl_SetZeroBuffer(uint32_t nsId, uint32_t dw10);

#if (PLP_SERVICE_TEST)
                    FioReq_t*   PlmtCtrl_PopPlpFioReq(uint16_t op, uint16_t css, uint32_t cmdIdx, uint8_t raidCmd, uint16_t raidGroup);
                    void        PlmtCtrl_PlpCreatSlcPaa(FioReq_t* pReq, Paa_t paa, uint8_t startPlane, uint8_t planeCount, uint16_t sRu);
                    void        PlmtCtrl_PlpSetChCeLun(Paa_t* paa, uint16_t die);
                    Paa_t       PlmtCtrl_PlpGetPaa(void);
                    void        PlmtCtrl_ProcPlpWriteCmplt(FioReq_t* pReq);
                    void        PlmtCtrl_ProcSporCmplt(FioReq_t* pReq);
                    void        PlmtCtrl_ProcSporError(FioReq_t* pReq);
                    bool        PlmtCtrl_PlpBlkWrite(uint64_t bAddr, uint32_t aAddr, uint32_t areaIdx, uint8_t stream);
                    // void        PlmtCtrl_PlpReqModify(FioReq_t* pReq, uint8_t state, bool fmtChg);
                    void        PlmtCtrl_PlpReqModify(FioReq_t* pReq, uint8_t state, uint8_t stream);//TEST
                    void        PlmtCtrl_PlpGcBufIdx();
                    void        PlmtCtrl_PlpFlushBufIdx(uint8_t streamChk);
                    void        PlmtCtrl_PlpFlush(uint8_t stream);
                    void        PlmtCtrl_PlpFlushDummy(uint8_t stream);
                    void        PlmrCtrl_PlpProcBeReq(FioReq_t* pReq, bool procMediaDone);
                    void        PlmtCtrl_ProcMediaDone(void);
                    void        PlmtCtrl_PlpRebuildFlush(uint16_t pu, uint16_t ru, uint32_t page, uint16_t bufIdx, uint8_t stream);
                    void        PlmtCtrl_PlpRebuildFlushLast(uint16_t pu, uint16_t ru, uint32_t page, uint16_t bufIdx, uint8_t stream);
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    void        PlmtCtrl_PlpStreamRaidFlush(uint8_t stream, uint8_t raidGroup, uint8_t flushType);
                    void        PlmtCtrl_PlpStreamRaidRead(uint8_t stream, uint8_t raidGroup);
                    void        PlmtCtrl_PlpStreamRaidRecover(uint8_t stream, uint8_t raidGroup);
                    void        PlmtCtrl_ProcIssueRaidRecovery(FioReq_t* pReq);
                    void        PlmtCtrl_PlpRaidFlush(RaidReq_t* pHeadReq, bool isPlpGroup, uint8_t stream);
                    void        PlmtCtrl_PlpPopPushRaidReq(void);
#endif
                    void        PlmtCtrl_DumpBadBlock(void);

#endif

                    void        PlmtCtrl_StoreToStatic(WarmBootBackUpPlmCtrl_t* ptr);
                    void        PlmtCtrl_LoadFromStatic(WarmBootBackUpPlmCtrl_t* ptr);
                    void        PlmtCtrl_GlobalVarInit(InitBootMode_t initMode);
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
