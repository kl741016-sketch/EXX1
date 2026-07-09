/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file BufferMain.h
*
* <Header files of BufferMain >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
#include "Xor.h"
#include "HalXor.h"
#endif
#include "Fio.h"

#if (ENABLE_GC == TRUE)
#include "Raid.h"
#endif
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

#define BUFF_SERVICE_IO_PER_LOOP                        (0x20)
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

#define BUFF2HOST_IPCC_DW0(OP, CID)                     (((OP) << 16) | (CID))
#define BUFF2LUT_IPCC_DW0(OP, C, R, M, S, NS, WCNT)     ((OP) | ((C) << 8) | ((R) << 17) | ((M) << 18) | ((S) << 19) | ((NS) << 24) | ((WCNT) << 29))
#define BUFF2LUT_IPCC_DW1(LAA)                          (LAA)

#define BUFF2LUT_TRIM_DW0(OP, C, R, WUNC, UA, NS, RSV1) ((OP) | ((C) << 8) | ((R) << 17) | ((WUNC) << 18) | ((UA) << 19) | ((NS) << 24) | ((RSV1) << 29))
#define BUFF2LUT_TRIM_DW1(BUFF)                         (BUFF)
#define BUFF2LUT_TRIM_DW2(ENTRY_CNT)                    (ENTRY_CNT)

#define BUFF_ACK_LUT()                                  {Debug_Log(cLogMediaBuffer, cLogInfo, ("Sync LUT\n"));  smBuffInitFlag = SYNC_LUT_W_BUFF_FLAG;}

#define MAKE_UPDATE_VAC_DW0(C, SRU)                     ((uint32_t)((C << RU_IPCBITS) | SRU))
#define MAKE_HDM_UPDATE_VAC_DW0(PU, RU, WC, C)          ((uint32_t)(((C << 24) | (WC << 20) | (PU << 11) | RU)))
#define MAKE_SEND_CQ_DW0(OP, ID)                        ((uint32_t)((((OP) << 18) | ((ID) << 8) | cLutOpSendCq)))
#define MAKE_REPROGRAM_DW0(BUFIDX, PMLTIDX, STAT)       ((uint32_t)((((STAT) << 27) | ((BUFIDX) << 13) | PMLTIDX)))
#if (PLP_SERVICE_TEST)
// for PLP;
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MINISRU_PER_DIE                                 (16)
#else
#define MINISRU_PER_DIE                                 (32)//(MAX_DIE_NUM / MINISRU_GROUP) // ==> (4T, 32/4=8), (8T, 64/4=16), (16T, 128/4=32)
#endif
#define SRU_PER_MINI_CNT                                (MAX_DIE_NUM / MINISRU_PER_DIE)
#define MINIRU_TO_DIE(RU, DIE)                          (((RU % SRU_PER_MINI_CNT) * MINISRU_PER_DIE) + DIE)
//-------------LOG Rebuild Group------------
#define FTL_LOG_GROUP_CNT_BIT                           (1)
#define FTL_LOG_GROUP_CNT                               (1 << FTL_LOG_GROUP_CNT_BIT)
//-------------------------------------------
#define FTL_RU_START                                    (SYSINFO_NAND_SBLK_COUNT)
#define MINIRU_TO_SRU(RU)                               ((RU / SRU_PER_MINI_CNT) + FTL_RU_START)
#define PU_BMP_WL_CNT                                   (RAID_REQ_NUM_BUFF)
#define PU_BMP_SIZE_1WL                                 ((256 / 32))
#define PU_BMP_SIZE_WL                                 ((PU_BMP_SIZE_1WL) * (PU_BMP_WL_CNT))
#define GET_EMPTY_BMP(WL, PU)                           (emptyBMP[(PU_BMP_SIZE_1WL * (WL)) + ((PU) / 32)])
#endif

#define DSPEC_PUID_SHIFT                                (0x8)
#define DSPEC_PUID_MASK                                 (0xFF00) //Temp use 0xFF for B5 (128, 256) PUs
#define DSPEC_RU_STREAM_ID_MASK                         (0x000F)

// Buffer Trim
#define NvmeCmd_GetTrimBufferPointer(x)                 (gTrimBuffer + ((x) * sizeof(FioTrimFmt_t) * TRIM_MAX_LBA_RANGE))

#if (LOADER == DISABLE)
#define MEDIA_CORE_NUM                                  (3)
#endif

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MAX_DIE_FLUSH_THRES                             (5)
#else
#define MAX_DIE_FLUSH_THRES                             ((gNfInfo.numDie == SI_MAX_PU_PER_RU) ? (4) : (6))
#endif

#define GET_FLUSH_STREAM(stream)                        ((stream == GC_STREAM_ID)? GC_FLUSH_STREAM_ID : HOST_FLUSH_STREAM_ID)

//! @brief: FTL Shutdown Process Stage
#define QBUFFER_DEPTH                                   (32)
#define BUFF_TAA_RSVD_CNT                               (10)
#define BUFF_DMAC_RSVD_CNT                              (2)
#define WRITE_PERFORMANCE_MONITOR                       (TRUE)
#define BUFF_PERF_TUNE_ENABLE                           (FALSE)
#if (BUFF_PERF_TUNE_ENABLE)
    enum{
        cBc_HandleFEIpcMsg = 0,         // 0
        cBc_ProcFEMsg,                  // 1
        cBc_ProcMediaReq,               // 2
        cBc_ProcMediaDone,              // 3
        cBc_P2LProcRead,                // 4
        cBc_P2LTaaCheck,                // 5
        cBc_XferDone,                   // 6
        cBc_ProcPendingIoMsg,           // 7
        cBc_XorComplete,                // 8
    #if (ENABLE_GC == TRUE)
        cBc_ProcGc,                     // 9
    #endif
        cBc_BufferServiceLoop,
        cBc_HostCounterMax,
    };
    extern uint32_t gCounterTemp;
    extern uint32_t gCounterServiceTemp;
    extern uint32_t gCounter[cBc_HostCounterMax];
    #define BUFF_PERF_GLOBAL_VARIABLE          \
        uint32_t gCounterTemp;                 \
        uint32_t gCounterServiceTemp;          \
        uint32_t gCounter[cBc_HostCounterMax];

    #define BEGIN_BUFF_PERF_COUNTER()          gCounterTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_BUFF_PERF_COUNTER(X)         gCounter[X]  = HalCpu_ReadPerformanceCounter() - gCounterTemp;
    #define BEGIN_BUFF_PERF_COUNTER_MAIN()     gCounterServiceTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_BUFF_PERF_COUNTER_MAIN()     gCounter[cBc_BufferServiceLoop] = HalCpu_ReadPerformanceCounter() - gCounterServiceTemp;
    #define DUMP_BUFF_PERF_COUNTER()           \
    {                                          \
        uint32_t dumpCounterIdx;               \
        D_PRINTF("Host Perf Counter[%d]\n", cBc_HostCounterMax); \
        for(dumpCounterIdx = 0; dumpCounterIdx < cBc_HostCounterMax; dumpCounterIdx++) \
        {                                      \
            D_PRINTF("[%d] %dns\n", dumpCounterIdx, gCounter[dumpCounterIdx]); \
        } \
    }
#else
    #define BUFF_PERF_GLOBAL_VARIABLE
    #define BEGIN_BUFF_PERF_COUNTER()
    #define STAGE_BUFF_PERF_COUNTER(X)
    #define BEGIN_BUFF_PERF_COUNTER_MAIN()
    #define STAGE_BUFF_PERF_COUNTER_MAIN()
    #define DUMP_BUFF_PERF_COUNTER()
#endif

#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define SANITIZE_RU_BITS                (11) // BiCS5 block 1662
#define SANITIZE_PAGE_BITS              (11) // BiCS5 page  1344
#else
#define SANITIZE_RU_BITS                (10) // BiCS6 block  915 BiCS4 block  990
#define SANITIZE_PAGE_BITS              (12) // BiCS6 page  2445 BiCS4 page  1152
#endif

#define SANITIZE_PU_BITS                 (9) // 16T: Die 256, 8T: Die 128, 4T: Die 64
#define SANITIZE_LAST_RU                 (MAX_RU_CNT_PER_PU)

#define DUMMY_CLOSE_PERIOD_NORMAL       (45) // 72 hr -> 4320 min, 4320 / 448 (WL) / 3 (Stream) = 3.2 min -> 180 sec -> 180 / 4 (Timer) = 45
#define DUMMY_CLOSE_PERIOD_ML            (2) //  3 hr ->  180 min,  180 / 448 (WL) / 3 (Stream) =              8 sec ->   8 / 4 (Timer) =  2

#define BUF_CHECK_CSS(C) (BIT(C) & gCheckCssBmp)

enum
{
    cBuffRstStepInit = 0,
    cBuffRstStepChkMsg,
    cBuffRstStepChkRMW,
    cBuffRstStepChkXfer,
    // cBuffRstStepChkFio,
    cBuffRstStepCount,
};

enum
{
    cBuffUpdateVac = 0,
    cBuffSendCQ,
    cBuffReleaseSRU,
    cBuffTypeCount
};

enum
{
    cShutDownStage_Start = 0,
    cShutDownStage_Gc,
    cShutDownStage_Flush,
    cShutDownStage_FioWaitDone,
    cShutDownStage_End2Lut
};

enum
{
    cShutDownTypeFail = 0,
    cShutDownTypeBoth,
    cShutDownTypePor,
    cShutDownTypeSpor,
    cShutDownTypeNoClearSmart,
};

enum
{
    cCommitActiveBuffStart = 0,
    cCommitActiveBuffSkip,
    cCommitActiveBuffGc,
    cCommitActiveBuffCloseWl,
    cCommitActiveBuffWaitFio,
    cCommitActiveBuffAckPlp,
    cCommitActiveBuffSendLut,
    cCommitActiveBuffAckLut,
    cCommitActiveBuffStore,
    cCommitActiveBuffEnd,
};

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    // DW 0
    uint32_t sanact       :  2; // * Sanitize Action
    uint32_t inProcess    :  1; // TRUE or FALSE
    uint32_t eraseDone    :  1; // TRUE or FALSE
    uint32_t status       :  2; // * Sanitize Status
    uint32_t patternDone  :  2; // Sanitize_PatternFill_state_t
    uint32_t deallocDone  :  2; // Sanitize_Deallocate_state_t
    uint32_t processPage  :  SANITIZE_PAGE_BITS;
    uint32_t processRu    :  SANITIZE_RU_BITS;

    // DW 1
    uint32_t processPu    :  SANITIZE_PU_BITS;
    uint32_t processUnit  : 15; // 1662 * 16
    uint32_t closeDone    :  2; // Sanitize_CloseCurr_state_t
    uint32_t rsvd         :  6;

    // DW 2
    uint32_t owpass       :  5; // 16 owpass (0 based)
    uint32_t currentPass  :  5; // 16 owpass (0 based)
    uint32_t acitve       :  1;
    uint32_t forceStop    :  1;
    uint32_t rsvd2        : 20;

    // DW 3
    uint32_t gDataErase;
} BufSanitizeMgr_t;
COMPILE_ASSERT(sizeof(BufSanitizeMgr_t) == 16, "shall be equal to 4 DW");

typedef struct
{
    uint32_t puIdx;
    uint32_t page;
    uint32_t flushOrder;
} TraceLogOrderFlush_t;
COMPILE_ASSERT((sizeof(TraceLogOrderFlush_t) == 4 * 3), "12B only for tBMSG_LIST");
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern uint32_t             gBufferForceFlush;
extern uint16_t             gXferID2MsgID[NUMBER_OF_HW_IO_CMD];
extern uint16_t             gCmdID2MsgID[NUMBER_OF_HW_IO_CMD];
extern NfInfo_t             gNfInfo;
extern uint8_t              gFtlMsbEnable;
extern HalFwQueueMgr_t*     gFwiaBufferFwllSqMgr;
extern HalFwQueueMgr_t*     gFwiaBufferFwllCqMgr;
extern NvmeSsd_t*           gSsdTable;
extern uint32_t             gBufferXferCnt;
extern uint32_t             gFailPlaneBmp;
#if (WRITE_PERFORMANCE_MONITOR)
extern uint32_t             gWP1cnt;
extern uint32_t             gWP2cnt;
extern uint32_t             gWP3cnt;
extern uint32_t             gWP4cnt;
extern uint32_t             gWP5cnt;
extern uint32_t             gWP6cnt;
extern uint32_t             gWP7cnt;
extern uint32_t             gWP8cnt;
extern uint32_t             gWP9cnt;
extern uint32_t             gWP10cnt;
extern uint32_t             gWP11cnt;
extern uint32_t             gWP12cnt;
#endif
extern uint8_t              pServiceCnt;
extern uint16_t             gTaaCnt;
extern uint32_t             gCheckCssBmp;
extern uint32_t             gCheck1sCnt;
extern bool                 gPauseFlush[MAX_FLUSH_STREAM_CNT];
extern uint16_t             gChkDie[MAX_FLUSH_STREAM_CNT];
extern uint32_t             gMaxDieFlushThres;
extern bool                 gShutDownDump;
extern bool                 gShutDownEvent;
extern bool                 gShutDownSkip;
extern bool                 gGcProgErrorPlpTest;
#if (TCG_ENABLE)
extern bool                 gTcgSendLutIpcc;
#endif
extern uint32_t             gGcNPDDummy[MAX_STREAM_NUM];
extern uint16_t*            gFlushOrder;
extern uint32_t             gBufferQueue[cBuffTypeCount][QBUFFER_DEPTH];
extern uint16_t             gBufferHead[cBuffTypeCount];
extern uint16_t             gBufferTail[cBuffTypeCount];
extern uint16_t             gBufferCount[cBuffTypeCount];
#if (PLP_SERVICE_TEST)
extern uint8_t              gShutDownType;
extern uint32_t             gPlpRaidIssue;
extern uint16_t             gPlpMediaReqCnt[BE_CPU_NUM];
extern bool                 gFakePlpEvent;
extern uint8_t              gGcOpenRuStream;
extern uint8_t              gGcCloseRuStream;
#endif

#if (CO_SUPPORT_SMART_ADD)
extern uint64_t             graidRecoveryGCFailCnt;
#endif

#if CO_SUPPORT_SANITIZE
extern BufSanitizeMgr_t     gBufSanitizeMgr;
#endif

extern uint64_t             gBufferNandBytesWritten;
extern uint32_t             gUATrimCnt;

#if (SUPPORT_READ_ONLY_MODE)
extern uint32_t*            pReadOnlyMode;
extern uint32_t             gReadOnlyMode;
#endif
extern uint8_t *gTrimBuffer;
extern uint8_t *gFastDataSetBuf;
extern const uint32_t       gStreamSsdSize[NORMAL_STREAM_COUNT];
extern uint32_t gWCmdCnt;
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
extern              void    Buffer_ProcMemSet( uint64_t addr, uint64_t size, uint32_t pattern);
extern              void    Buffer_ProcFillupXorCb(void* argv);
#if (TCG_ENABLE)
extern              void    Buffer_ProcTcgWriteXorCb(void* argv);
#endif
extern              void    Buffer_ProcXorCb(void* argv);
#endif
                    void    BufferMon_StartTask(void);
                    void    Buffer_StartTask(void);
                    void    Buffer_SendCQ(MsgRW_t *pWrMsg);
extern          uint32_t    Buffer_PopQueue(uint8_t qID);
extern              void    Buffer_PushQueue(uint8_t qID, uint32_t value);
                    void    Buffer_OrderFlushReq(FioReq_t* pReq, uint32_t stream);
                    void    Buffer_ProcForceFlush(PaaL_t paaL, uint32_t pu, uint32_t bufIdx, uint32_t stream);
#if (SUPPORT_READ_ONLY_MODE)
                    void    Buffer_EnterReadOnlyMode(bool notifyAdmin);
#endif
                    void    Buffer_PushQueue(uint8_t qID, uint32_t value);
                    void    Buffer_PorRelease(bool plpSDTag);
                    void    Buffer_TableCycleRebuild(void);

#if (PLP_SERVICE_TEST)
                    void    Buffer_DumpBmp(uint32_t *param);
                    void    Buffer_PlpTest(uint32_t *param);
                    void    Buffer_SendUpdateVac(void);
                    void    Buffer_SendPlpMarker(uint8_t markerID);
                    void    Buffer_SendTraceLogFlush(void);
#endif
#if (TRIM_UNALIGN_ENABLE == TRUE)
                    void    Buffer_TrimPushL2pUpdate(MsgRW_t *pMsg);
                    void    Buffer_TrimProcNextEntry(MsgRW_t *pMsg);
#endif

typedef struct
{
    uint32_t    stepBmp;
} TraceLogBuffInitInfo_t;
