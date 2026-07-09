#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//
//=============================================================================
//
//! P2L
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#include "P2LBics6.h"
#else
#include "P2LBics5.h"
#endif
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
#define P2L_ONE_SHOT_CNT             (5)
#define P2L_RSVD_JOB_CNT             (2)
#define P2L_PU_SIZE_MAX_IDX          (32)
#define PU_PER_PL_CNT                (gNfInfo.numPlane * gNfInfo.numProgUnit)
#define P2L_FLUSH_JOB_IDX(A)         (((A - (uint32_t)gP2LBuffer) / (MAX_AU_CNT_PER_WL * CACHE_MAXIMUM_SIZE)))
#define P2L_FLUSH_JOB_ADDR(I)        (((uint32_t)gP2LBuffer + (I * MAX_AU_CNT_PER_WL * CACHE_MAXIMUM_SIZE)))

//-----------------------------------------------------------------------------
#define P2L_TLC_INFO_TOTAL_PU        (MAX_P2L_TABLE_NUM)
#define P2L_TLC_INFO_LAST_PU         (P2L_TLC_INFO_TOTAL_PU + 1)
#define P2L_TLC_INFO_TOTAL_IDX       (P2L_TLC_INFO_TOTAL_PU + 2)
#define P2L_READ_BUFF_CNT            (gNfInfo.numPlane * gNfInfo.numProgUnit)

#define VAC_UPDATE_SIZE              (BIT(13 - 1)) // half of total vac count (2^14)

// -----------------------P2L Stream Id definition-----------------------------
#define P2L_INFO_FLUSH_ID(ID)        (ID  * (MAX_TLC_SIZE_PER_DIE / sizeof(uint32_t)))
#define P2L_UPD_PBA(ID)              (ID << gNfInfo.bitsPlane)//(ID  * gNfInfo.numPlane)
#define P2L_INFO_ID(ID, I)           ((ID * MAX_P2L_TABLE_ALL_NUM) + I)

#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#define P2L_READ_TOT_BUF_SIZE_PER_PU ((MAX_TLC_SIZE_PER_DIE + (META_SIZE_64B + BCRC_SIZE) * P2L_4PLANE_AUCNT))
#else
//#define P2L_READ_TOT_BUF_SIZE_PER_PU ((MAX_TLC_SIZE_PER_DIE + (META_SIZE_64B + BCRC_SIZE) * P2L_PU_PER_AUCNT))
#define P2L_READ_TOT_BUF_SIZE_PER_PU ((MAX_TLC_READ_SIZE_PER_PL + (META_SIZE_64B + BCRC_SIZE) * gNfInfo.numFrag))
#endif
#define P2L_GET_READ_BUF_IDX(PU)     ((PU * P2L_READ_TOT_BUF_SIZE_PER_PU) >> 2)

// ----------------------------------------------------------------------------
#define P2L_ACR_UPDATE_COUNT         (24)
#if (P2L_TAA_READ_FRAG == FALSE)
#define P2L_CHK_TAA_BUFFER_CNT       (32)
// #define P2L_CHK_TAA_BMP_CNT          ((P2L_CHK_TAA_BUFFER_CNT >> 5) + 1)
// #define P2L_CHK_TAA_BMP_CNT          (P2L_CHK_TAA_BUFFER_CNT >> 5)
#define P2L_CHK_TAA_BMP_CNT          (P2L_CHK_TAA_BUFFER_CNT % 32 ? (P2L_CHK_TAA_BUFFER_CNT >> 5) + 1 : (P2L_CHK_TAA_BUFFER_CNT >> 5))
#else
#define P2L_CHK_TAA_BUFFER_CNT       (16)
#define P2L_CHK_TAA_BMP_CNT          (1)
#endif
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
#define P2L_CHK_TAA_JOB_FREE_CNT()   (gP2lTaaChkMgr.checkCnt)
// -----------------------SPOR definition--------------------------------------
#if (PLP_SERVICE_TEST)
#define MAX_SLC_SIZE_PER_DIE         (gNfInfo.numFrag * gNfInfo.numPlane * ADU_SIZE)               // 4*4*4k=64k
#define MAX_CNT_PER_DIE_PLP          ((MAX_SLC_SIZE_PER_DIE / PLANE_SIZE) * P2L_ALIGN_16K)         // (64k/16k) * 40 = 160 set;
#define P2L_INFO_FLUSH_ID_SLC(ID)    (ID  * (MAX_SLC_SIZE_PER_DIE / sizeof(uint32_t)))
#define MAX_SLC_AU_PER_DIE           (gNfInfo.numFrag * gNfInfo.numPlane)
#define MAX_SLC_SIZE_PER_DIE_AUFMT   (gNfInfo.numFrag * gNfInfo.numPlane * CACHE_MAXIMUM_SIZE)
#define MAX_TLC_SIZE_PER_DIE_AUFMT   (gNfInfo.numFrag * gNfInfo.numPlane * CACHE_MAXIMUM_SIZE * gNfInfo.numProgUnit)
#endif

#define PL2_PBA_DUMP(pba)            pba.all32,pba.block, pba.die ,pba.wl,pba.plane
#define P2L_AUX_TEST_DUMP            (FALSE)
#define P2L_AUX_READ_COMPARE         (FALSE)
#define P2L_AUX_ERROR_FW_XOR         (FALSE)
#define P2L_AUX_SIZE_PER_4B          (2)

#define P2L_AUX_TRACELOG(p1,p2,p3,p4,p5,p6)          (P2L_AuxTraceLog(p1,p2,p3,p4,p5,p6))
#define P2L_AUX_TRACELOG5(p1,p2,p3,p4,p5)          (P2L_AUX_TRACELOG(p1,p2,p3,p4,p5,0xFFFFFFFF))
#define P2L_AUX_TRACELOG4(p1,p2,p3,p4)            (P2L_AUX_TRACELOG5(p1,p2,p3,p4,0xFFFFFFFF))
#define P2L_AUX_TRACELOG3(p1,p2,p3)               (P2L_AUX_TRACELOG4(p1,p2,p3,0xFFFFFFFF))
#define P2L_AUX_TRACELOG2(p1,p2)                  (P2L_AUX_TRACELOG3(p1,p2,0xFFFFFFFF))
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
#define AUX_CHECK_RAID_PU(lastpba) \
({ \
    GcInfInfo_t*  pInfBuf  = GC_FastChkInfBuf(gGcStateInfo.srcRu); \
    uint32_t      parityPu = pInfBuf->parityPu; \
    uint16_t checkParityPu = lastpba->die; \
    if (checkParityPu == parityPu) \
    { \
        lastpba->die++; \
        while (PU_RU_NODE_ST(lastpba->die, sRu) == RU_STATE_DEFECT) \
        { \
            D_PRINTF("[P2L ][AUX] checkParityPu|%d parityPu|%d idx|%d\n",checkParityPu,parityPu,gP2LCheck.b.index); \
            lastpba->die++; \
        } \
        ASSERT(!(lastpba->die >= MAX_DIE_NUM)); \
    } \
})
#else
#define AUX_CHECK_RAID_PU(lastpba) ASSERT(1);
#endif
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
enum
{
    P2L_READ_INFO,          // 0
    P2L_READ_INFO_DONE,     // 1
    P2L_READ_PBA_FIRST,     // 2
    P2L_READ_PBA,           // 3
#if (AUXREAD_ENABLE == TRUE)
    P2L_READ_AUX,           // 4
    P2L_AUX_TAA_CHECK,      // 5
#endif
    P2L_TAA_CHECK,          // 6
    P2L_SRC_RU_DONE,        // 7
    P2L_WAIT_TAA_CPL,       // 8
    P2L_REQ_MAX
};

//! @brief: Dump Info Type
enum
{
    P2L_DUMP_SET_END = 0,
    P2L_DUMP_JOB_INFO,
    P2L_DUMP_NODE_VAC,
    P2L_DUMP_AUX,
    P2L_DUMP_P2LINFO,
    P2L_DUMP_SRUTBL,
    P2L_DUMP_RAID,
    P2L_DUMP_POR,
    P2L_DUMP_AUX_DEBUG,
    P2L_DUMP_UPDATEIDX,
    P2L_DUMP_FIRSTPBA,
    P2L_DUMP_MAX
};

typedef enum
{
    P2L_PROCESSING = 0,
    P2L_SUCCESS,
    P2L_INFO_FAIL,
    P2L_FAIL,
}P2lStatus_t;

enum
{
    RUN_TIME = 0,               // 0
    SHUTDOWN_HOST,              // 1
    SHUTDOWN_HOST_HALF,         // 2
    SHUTDOWN_HOST_HALF_CROSS,   // 3
    SHUTDOWN_HOST_CLOSE,        // 4
    SHUTDOWN_GC,                // 5
    SHUTDOWN_GC_HALF,           // 6
    SHUTDOWN_GC_HALF_CROSS,     // 7
    SHUTDOWN_GC_CLOSE,          // 8
    SHUTDOWN_MAX                // 9
};

enum
{
    cP2lWaitAcrJob = 0,
    cP2lWaitCnt
};

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct P2LInfo // for P2L Read to use;
{
    union
    {
        uint32_t   all32;
        struct
        {
            P2LPba4B_t pba;
        };
        struct
        {
            uint32_t issueCnt;
        };
        struct
        {
            uint32_t infoIdx  :  8;
            uint32_t totalCnt : 24;
        };
    };
}P2LInfo_t;
COMPILE_ASSERT((sizeof(P2LInfo_t) == 4), "shall be 4 bytes size");

typedef struct ShutdownInfo
{
    union
    {
        uint32_t   all32[3];
        struct
        {
            uint32_t timer;

            uint32_t resv1      : 16;
            uint32_t oldPu      : 16; //10

            uint32_t status     :  4;
            uint32_t gcDummyVac : 24;
            uint32_t skipSD     :  1;
            uint32_t sdRelBlk   :  1;
            uint32_t shutDownTag:  1;
            uint32_t resv       :  1;

        };
    };
} ShutdownInfo_t;
COMPILE_ASSERT((sizeof(ShutdownInfo_t) == 12), "shall be 12 bytes size");
//--------------------------------------------------------------------------
typedef struct
{
    uint32_t checkBmp[P2L_CHK_TAA_BMP_CNT];
    uint32_t checkCnt;
}P2lTaaBuf_t;
COMPILE_ASSERT((sizeof(P2lTaaBuf_t) == P2L_CHK_TAA_BMP_CNT * sizeof(uint32_t) + sizeof(uint32_t)), "shall be ?? bytes size");

typedef struct
{
    uint32_t issueCnt   :16;
    uint32_t doneCnt    :16;
}P2lChkFrag_t;
COMPILE_ASSERT((sizeof(P2lChkFrag_t) == 4), "shall be 4 bytes size");

typedef struct
{
    uint32_t totalCnt;
    uint32_t valCnt;
    uint32_t invCnt;
    uint32_t sru      : 16;
    uint32_t pu       : 10;
    uint32_t checkReq :  1;
    uint32_t log      :  1;
    uint32_t rsvd     :  4;
}P2lVacCheck_t;
COMPILE_ASSERT((sizeof(P2lVacCheck_t) == 16), "shall be 16 bytes size");

//-----------------------------------------------------------------------------
//  Acr Info
//-----------------------------------------------------------------------------
typedef struct P2lCheck_t
{
    uint32_t        totalCnt;               // P2L TotalCnt
    FtlFragPba4B_t  pba;                    // P2l InfoPba
    P2LPba4B_t      lastDataPba;
    P2LPba4B_t      lastPlLastPba;
    uint32_t        errorBmp;
    union
    {
        uint32_t all[4];
        struct
        {
            uint32_t   taaCnt       :16;
            uint32_t   chkPendCnt   : 8;
            uint32_t   nextChkBufIdx: 4;
            uint32_t   nextIssBufIdx: 4;
            uint32_t   count        :28;    // P2L Per Die Cnt
            uint32_t   check        : 1;
            uint32_t   msbPba       : 1;
            uint32_t   rsvd1        : 2;

            uint32_t   tblCnt       : 9;    // P2l Info Cnt
            uint32_t   plIdx        : 2;
            uint32_t   index        :10;
            uint32_t   srcDone      : 1;
            uint32_t   forceDone    : 1;
            uint32_t   step         : 4;
            uint32_t   currBufIdx   : 4;
            uint32_t   seqP2lFail   : 1;

            // for Aux read
            uint32_t   auxDoneCnt   : 6;
            uint32_t   auxIssueIdx  : 6;
            uint32_t   auxplIdx     : 3;
            uint32_t   mediaIssueCnt: 4;
            // uint32_t   mediaDoneBmp : 8;
            uint32_t   auxReadEmpty : 1;
            uint32_t   p2lstatus    : 3;
            #if (VPINFO_ENABLE == TRUE)
            uint32_t   lastTblIdx   : 9;
            #else
            uint32_t   rsvd2        : 9;
            #endif
            uint32_t   mediaDoneBmp;
        }b;
    };
} P2lCheck_t;
COMPILE_ASSERT((sizeof(P2lCheck_t) == 40), "shall be 40 bytes size");

typedef struct P2LBuffer_t
{
    FtlFragPba4B_t oldPba[P2L_ACR_UPDATE_COUNT];  // 4
    AcrLbaInfo_t     data[P2L_ACR_UPDATE_COUNT];  // 5
    //uint8_t        oldMsb[P2L_ACR_UPDATE_COUNT];  // 1
    uint32_t         oldMsb;
}P2LBuffer_t;
COMPILE_ASSERT((sizeof(P2LBuffer_t) == (9 * P2L_ACR_UPDATE_COUNT + 4)), "shall be 296 bytes size");

typedef struct ATTR_PACKED P2lTaaCheck_t
{
    uint64_t        target[P2L_ACR_UPDATE_COUNT];   // 8
    FtlFragPba4B_t  oldPba[P2L_ACR_UPDATE_COUNT];   // 4
    //uint8_t         oldMsb[P2L_ACR_UPDATE_COUNT];   // 1
    AcrLbaInfo_t      data[P2L_ACR_UPDATE_COUNT];   // 5

    uint32_t servRu     :16;
    uint32_t oldMsb      :1;
    uint32_t rsvd0      :15;

    union
    {
        uint32_t all;

        struct
        {
            uint32_t    rsvd            :16;
            uint32_t    fragRIssueCnt   : 8;
            uint32_t    fragRDoneCnt    : 8;
        } readFrag;

        struct
        {
            uint32_t    status          :24;    // 2 planes
            uint32_t    p2lCnt          : 8;
        } checkL2p;
    };
}P2lTaaCheck_t;
COMPILE_ASSERT(sizeof(P2lTaaCheck_t) == (17 * P2L_ACR_UPDATE_COUNT + 4 * 2), "shall be 488 bytes size");

typedef union
{
    uint8_t all[16656];    // CACHE_MAXIMUM_SIZE * gNfInfo.numFrag
} P2LTableMax_t;

#if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_P2L];
    struct{
        P2LInfo_t           p2lInfo[MAX_STREAM_NUM * 240];  // Size = Stream * 16T(235)
        P2LTableMax_t       buffer[MAX_STREAM_NUM * 12];    // Size = Stream * 4PL(12) * Max16K
    };
} WarmBootBackUpP2L_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpP2L_t) == WARM_BOOT_STS_SIZE_P2L, "Check PlmCtrl of structure!");
#endif

#if (BUF_TRACELOG_ENABLE == TRUE)
typedef struct
{
    uint32_t stream;
    uint32_t plmtID;
    uint32_t sysPage;
    uint32_t sysPl;
    uint32_t sysBlk;
    uint32_t sysDie;
} TraceLogP2lRebuild_t;
COMPILE_ASSERT((sizeof(TraceLogP2lRebuild_t) == 4 * 6), "24B only for tBMSG_LIST");
#endif
#if (LUT_TRACELOG_ENABLE)
// Trace Log Info struct
typedef struct TraceP2LAuxRead
{
    uint32_t logId;
    uint32_t sru;
    uint32_t param1;
    uint32_t param2;
    uint32_t param3;
    uint32_t param4;
} TraceP2LAuxRead_t;
COMPILE_ASSERT((sizeof(TraceP2LAuxRead_t) == 24), "shall be 24 bytes size");
#endif
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
//-------------  DTCM  -------------
extern P2LInfo_t*           gP2LInfo;
extern P2LInfo_t*           gP2LInfoRead;
extern uint32_t             gUpdateIdx[MAX_STREAM_NUM];
extern uint16_t             gDummyVac[MAX_STREAM_NUM];
extern uint32_t             gP2LFlushAddr[MAX_STREAM_NUM];
extern uint32_t             gP2LResetAddr[MAX_STREAM_NUM];
extern uint32_t*            gP2LFlushJob;
extern uint32_t             gP2LFlushJobCnt;

//-------------  DRAM  -------------
extern uint8_t*             gP2LPpIdx;
extern P2lTaaCheck_t*       gP2LTaaCheck;
extern uint32_t*            gP2LBuffer;
extern P2lCheck_t           gP2LCheck;
extern uint32_t*            gP2LReadBuff;
extern P2lTaaBuf_t          gP2lTaaChkMgr;
extern TimerTick_t          gLastTickBuf;
extern TimerTick_t          gLastTickBufAll;
extern uint32_t             gTimerBuf;
extern uint8_t              gP2LFlushCnt[MAX_STREAM_NUM];
extern uint8_t              gP2LNmlShutdown;
extern uint8_t              gP2LProcShutdown;
extern uint8_t              gDelayCnt;
extern ShutdownInfo_t       gShutdownInfo;
extern uint8_t              gP2LPendQueue[cP2lWaitCnt][(P2L_CHK_TAA_BUFFER_CNT + 1)];
extern uint8_t              gP2LPendJobHead[cP2lWaitCnt], gP2LPendJobTail[cP2lWaitCnt], gP2LPendJobCount[cP2lWaitCnt];
extern P2LInfo_t*           gP2LTlcInfo;
#if (PLP_SERVICE_TEST)
extern Aux_t*               gP2LAuxBufAddr;
extern uint8_t              gPlpP2LDCnt[MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM];
extern uint8_t              gPlpP2LICnt[MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM];
#endif


//---------AUX------------------------
#if (AUXREAD_ENABLE == TRUE)
extern uint8_t*             gP2LAuxRead;
extern uint8_t*             gP2LAuxReadBuff;
#endif

//---------RAID------------------------
extern uint8_t              gP2LErrorHandling;
extern uint16_t             gP2LRecovCurrDie;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void                        P2L_OneTimeInit(InitBootMode_t initMode);
void                        P2L_ReqDone_Write(FioReq_t* pReq);
void                        P2L_ReqDone_Read(FioReq_t* pReq);
void                        P2L_ReqError_Write(FioReq_t* pReq);
void                        P2L_ReqError_Read(FioReq_t* pReq);
void                        P2l_GlobalVarInit(InitBootMode_t initMode);
void                        P2L_FlushJobInit(void);
#if(AUXREAD_ENABLE == TRUE)
void                        P2L_AUXRead(P2LPba4B_t Pba, uint16_t pu, uint32_t laaBufIdx);
void                        P2L_ReqDone_AUXRead(FioReq_t* pReq);
void                        P2L_ReqError_AUXRead(FioReq_t* pReq);
#endif
void                        P2L_SporRebuildFlush(Paa_t* dataPba, uint8_t stream, uint32_t plmtID);
void                        P2L_ProcFlush(PlacementMgr_t* plmtMgr, uint8_t stream, uint32_t plmtID, uint8_t lastDie);
void                        P2L_UpdatePba(uint32_t plmtID, PlacementMgr_t *plmtMgr, uint16_t ru, uint8_t stream);
void                        P2L_ProcGcReq(void);
ATTR_ALWAYS_INLINE  void    P2L_TaaReadFragCmplt(uint32_t fragId, uint8_t bufIdx, uint8_t servId, uint8_t seqCnt);
bool                        P2L_TaaCheckCmplt(uint32_t status, uint8_t p2lCnt, uint8_t bufIdx);
uint8_t                     P2L_FlushReq(PlacementMgr_t* plmtMgr, uint32_t plmtID, uint8_t stream);
void                        P2L_ShutdownP2L(PlacementMgr_t* plmtMgr, uint32_t plmtID, uint8_t stream, uint8_t isShutDown);

void                        P2L_RebuildStart(void);
void                        P2L_RebuildInfoDebug(uint8_t stream, uint32_t plmtID, uint16_t puId, uint16_t sRu, uint8_t needCycle);

uint32_t                    P2L_FastPeekQueue();
void                        P2L_PopPendQueue();
void                        P2L_PushPendQueue(uint8_t value);
void                        P2L_StoreToStatic(WarmBootBackUpP2L_t* ptr);
void                        P2L_LoadFromStatic(WarmBootBackUpP2L_t* ptr);
uint32_t                    P2L_PopJob(void);
void                        P2L_PushJob(uint32_t idx);

void                        P2L_DumpInfo(uint32_t* param);
uint16_t                    P2L_GetP2lInfoDie(uint32_t SRu);
void                        P2L_TlcInfoInit(uint8_t stream);
#if (PLP_SERVICE_TEST)
void                        P2L_PlpProcP2L(uint8_t stream);
FioReq_t*                   P2L_PlpCopyReq(FioReq_t* pReq, bool fmtChg);
#endif
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
