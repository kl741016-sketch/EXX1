/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file Fio.h
*
* <Header files of Flash Io >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildPkg.h"
#include "MemAlloc.h"
#include "HalTaa.h"
#include "HalIpcc.h"
#include "Ipc.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define FIO_MAX_LAA_PER_REQ           (256 * 1024 / CAU_SIZE) // 256 * 1024 = 2 * Multi-chunk size
#define FIO_MAX_PAA_PER_REQ           (FIO_MAX_LAA_PER_REQ / 4) // PAA : 4k -> 16K
#define FIO_MAX_AUX_PER_REQ           (FIO_MAX_LAA_PER_REQ)
#if ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)&&(CHK_FW_TYPE(FW_AGING)))
#define FIO_INTER_RSVD_CNT            (8)
#define FIO_MAX_REQ_NUM               (64)
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define FIO_INTER_RSVD_CNT            (8)
#define FIO_MAX_REQ_NUM               (64)
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#define FIO_INTER_RSVD_CNT            (16)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define FIO_MAX_REQ_NUM               (512)
#else
#define FIO_MAX_REQ_NUM               (768)
#endif

#elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN )
#define FIO_MAX_REQ_NUM               (384)
#elif (LOADER  == ENABLE)
#define FIO_MAX_REQ_NUM               (256)
#else
#define FIO_MAX_REQ_NUM               (1) // Set 1 to avoid wasting DTCM usage, gFioReqBuf is NOT used by Admin/Extra/BE0/BE1/BE3/Host
#endif

#define BE_CPU_NUM                    (_MEDI_CORES_)
#define BE_HANDLE_DIE_NUM_PER_CPU     (gNfInfo.numDie >> LOG2(BE_CPU_NUM))
#define BE_HANDLE_CH_NUM_PER_CPU      (gNfInfo.numCh  >> LOG2(BE_CPU_NUM))
#define BE_HANDLE_CH_NUM_PER_CPU_MASK (BE_HANDLE_CH_NUM_PER_CPU - 1)

/**
1. Please use (die % BE_CPU_NUM).
2. BE Cores would have unbalanced load, if use (DIE_TO_CH(PUID) % BE_CPU_NUM).

    32 die  |  64 die   |  128 die
    Die%3   |  Die%3    |  Die%3
    BE0:11  |  BE0:22   |  BE0:43
    BE1:11  |  BE1:21   |  BE1:43
    BE2:10  |  BE2:21   |  BE2:42
            |           |
    Ch%3    |  Ch%3     |  Ch%3
    BE0:12  |  BE0:24   |  BE0:48
    BE1:10  |  BE1:20   |  BE1:40
    BE2:10  |  BE2:20   |  BE2:40
**/

//#define BE_CORE_ID(PUID)              (DIE_TO_CH(PUID) % BE_CPU_NUM)
#define BE_CORE_ID(PUID)              ((PUID) % BE_CPU_NUM)
#define FIO_GET_BUF_IDX(ID)           (ID * FIO_MAX_PAA_PER_REQ)

typedef enum
{                                       // DATA / BUFF /   LUT
    FIO_REQ_POOL_FREE = 0,              //  0       0       0
#if ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
    FIO_REQ_POOL_WAIT_HANDLE,           //  1
#endif
    FIO_REQ_POOL_WAIT_DONE,             //  2       1       1
    FIO_REQ_POOL_WAIT_BE0_IPC,          //  3       2       2
    FIO_REQ_POOL_WAIT_BE1_IPC,          //  4       3       3
    FIO_REQ_POOL_WAIT_BE2_IPC,          //  5       4       4
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    FIO_REQ_POOL_ORDER_HOST_FLUSH,      //          5
    FIO_REQ_POOL_ORDER_GC_FLUSH,        //          6
#endif
    FIO_REQ_POOL_HALT,                  //  6       7       5
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD,    //          8
#endif
#if ((_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN))
    FIO_REQ_POOL_SPOR_HALT_BE,          //          9       6
#endif
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    FIO_REQ_POOL_SPOR_ORDER_HFLUSH,     //          10
    FIO_REQ_POOL_SPOR_ORDER_GFLUSH,     //          11
    FIO_REQ_POOL_SPOR_P2LD_FLUSH,       //          12
    FIO_REQ_POOL_SPOR_P2LI_FLUSH,       //          13
#endif
    FIO_REQ_POOL_WAIT_RAID_RECOVERY,    //  7       14      7
#if ((_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN))
    FIO_REQ_POOL_SLC_RAID_RECOVERY,     //          15      8
    FIO_REQ_POOL_SPOR_RAID_RECOVERY,    //          16      9
#endif
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    FIO_REQ_POOL_POR_RAID_HALT,         //                  10
    FIO_REQ_POOL_POR_RAID_RECOVERY,     //                  11
#if (NPD_FEATURE_ENABLE)
    FIO_REQ_POOL_WAIT_NPD_BE0_IPC,      //                  12
    FIO_REQ_POOL_WAIT_NPD_BE1_IPC,      //                  13
    FIO_REQ_POOL_WAIT_NPD_BE2_IPC,      //                  14
#endif
#endif
    FIO_REQ_POOL_COUNT,                 //  8       18      15
    FIO_REQ_POOL_NULL                   //  Illegal
} FioReqPool_t;

#define FIO_S_NO_ERR                    (0)
#define FIO_S_UNC_ERR                   (B_0)
#define FIO_S_OVER_LMT                  (B_1)
#define FIO_S_BLANK_ERR                 (B_2)
#define FIO_S_PROG_ERR                  (B_3)
#define FIO_S_ERASE_ERR                 (B_4)
#define FIO_S_UXP_ERR                   (B_5)
#define FIO_S_MCRC_ERR                  (B_6)
#define FIO_S_PLP_ERR                   (B_7)
#define FIO_S_ASSERT_ERR                (B_8)

#define FIO_S_ERR_MASK                  (B_0 | B_1 | B_2 | B_3 | B_4 | B_5 | B_6 | B_7 | B_8)

#define FIO_S_LAA_ERR                   (B_10)
#define FIO_S_MOVE                      (B_11)
#define FIO_S_RAID                      (B_12)
#define FIO_S_ISSUED                    (B_13)
#define FIO_S_TRKDONE                   (B_14)
#define FIO_S_COMPLETE                  (B_15)

#if 0//CHK_FW_TYPE(FW_AGING)
    #define FIO_ERR_HANDLE_MASK         (FIO_S_OVER_LMT | FIO_S_UNC_ERR | FIO_S_PROG_ERR | FIO_S_ERASE_ERR | FIO_S_BLANK_ERR)
#else
    #define FIO_ERR_HANDLE_MASK         (FIO_S_OVER_LMT | FIO_S_UNC_ERR | FIO_S_PROG_ERR | FIO_S_ERASE_ERR | FIO_S_BLANK_ERR | FIO_S_MCRC_ERR)
#endif

#define FIO_ERR_RETRY_MASK              (FIO_S_UNC_ERR | FIO_S_BLANK_ERR |FIO_S_OVER_LMT | FIO_S_MCRC_ERR)

// List of Flag options
#define FIO_F_AUX                       (B_0)
#define FIO_F_MUTE                      (B_1)
#define FIO_F_ECCSCAN                   (B_2)
#define FIO_F_NANDDBG                   (B_3)
#define FIO_F_SLC                       (B_4)
#define FIO_F_FORCE_ORDER               (B_5)
#define FIO_F_PATROL_READ               (B_6)
#define FIO_F_NO_TRACELOG               (B_7)
#define FIO_F_RF_CRITERIA               (B_8)
#define FIO_F_RF_READ_DISTURB           (B_9)
#define FIO_F_NO_RR                     (B_10)
#define FIO_F_NO_MKERR                  (B_11)
#define FIO_F_NO_VTH_TRACK              (B_12)
#define FIO_F_VTH_TRACK                 (B_13)
#define FIO_F_HLBA_RETRY                (B_14)  // No used
#define FIO_F_SUSPEND_ENABLE            (B_15)

#define FIO_F_AUXBUF_USAGE              (FIO_F_AUX | FIO_F_NANDDBG)
#define FIO_F_REFRESH                   (FIO_F_RF_CRITERIA | FIO_F_RF_READ_DISTURB)

typedef enum
{
    //=================================================================

    cReqMediaOpStart,
    cReqMediaRead = cReqMediaOpStart,   // 0
    cReqMediaReadSlc,
    cReqMediaRaidXOR,

    cReqMediaRetryNoBackupStart,        // 3
    cReqMediaReadRetryCmdShiftRd = cReqMediaRetryNoBackupStart, // 3
    cReqMediaReadRetrySSR,
    cReqMediaReadRetrySSR_F,
    cReqMediaReadRetrySSR_SVth,
    cReqMediaReadRetryVthShift,
    cReqMediaReadRetryVthTrack,
    cReqMediaReadRetry,
    cReqMediaHSBReadRetry,
    cReqMediaFSBReadRetry,
    cReqMediaRaidRetry,
    cReqMediaRaidRelease,
    cReqMediaRaidDataOut,
    cReqMediaRetryNoBackupEnd = cReqMediaRaidDataOut,   // 14

    cReqMediaReadLowPriority,           // 15
    cReqMediaReadGc = cReqMediaReadLowPriority, // 15
    cReqMediaReadP2l,

    cReqMediaScanDefect,
    cReqMediaScanDefectSlc,
    cReqMediaReadNandTemperature,

    cReqMediaNpdPatrolRead,             // 20
    cReqMediaNpdReadBack,
    cReqMediaNpdScanRead,
    cReqMediaNpdTouchRead,
    cReqMediaNpdRefreshCriteria,
    cReqMediaNpdTypeReadEnd = cReqMediaNpdRefreshCriteria,

    cReqMediaStripeEnd,                 // 25
    cReqMediaCmdTypeReadEnd = cReqMediaStripeEnd,

    //=================================================================

    cReqMediaWrite,                     // 26
    cReqMediaWriteSlc,
    cReqMediaRaidDataIn,
    cReqMediaRaidRestore,
    cReqMediaCmdTypeWriteEnd = cReqMediaRaidRestore,

    //=================================================================

    cReqMediaErase,                     // 30
    cReqMediaEraseSlc,
    cReqMediaCmdTypeEraseEnd = cReqMediaEraseSlc,

    //=================================================================

    cReqMediaDmacZeroBuf,               // 32
    cReqMediaDmacWriteBuf,
    cReqMediaDmacCmdTypeEnd = cReqMediaDmacWriteBuf,

    //=================================================================
    cReqMediaSyncPuMgr,                 // 34
    cReqMediaNpdSyncRefreshDone,
    cReqMediaNpdPrPowerOnDone,
    cReqMediaFwCommit,

    cReqMediaOpEnd = cReqMediaFwCommit,
    cReqEnd // Invalid OP
} ReqOpType_t;

// #define REQ_TO_TAA_OP(OP)     (OP - cReqTaaOpStart)
//#define REQ_TO_CACHE_CSS(OP)  (OP - cReqMediaOpStart)

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    uint64_t            tarAddr;
    uint64_t            srcAddr;
    uint64_t            excAddr;

    TaaSqEntry_t*       sq;
    TaaCqEntry_t*       cq;

    uint16_t            issueCnt;
    uint16_t            doneCnt;
    uint16_t            currIdx;
    uint16_t            entryCnt;
} FioReqTaa_t;
COMPILE_ASSERT(sizeof(FioReqTaa_t) == 40, "40 bytes only");

/// @brief Core & Media fio reqs
typedef struct _FioReq_t
{
//---------- Variable --------------------------- Default Value ------------ Description ------------------- Attributes
    struct _FioReq_t*   next;                     //                        | next pointer                     (auto)
    struct _FioReq_t*   prev;                     //                        | prev pointer                     (auto)

    FioReqHeader_t      reqHdr; //  8B
    FioReqSq_t          sq;     // 24B (RAID_DISABLE) or 32B (RAID_ENABLE)

    void*               pMsgHost;                 // NULL                   | host msg pointer
    union
    {
        uint16_t        sRu;
        uint16_t        cmdIdx;       // BUFF2BE_WRITE
        struct
        {
            uint8_t     mode;
            // uint8_t     rsvd;
            uint8_t     readofst;
        };
    };
    union
    {
        uint16_t        plmtID;
        uint16_t        miniState;
        uint16_t        stream;
    };
} FioReq_t;
COMPILE_ASSERT(sizeof(FioReq_t) == 48, "48 bytes only");

typedef struct
{
    // volatile uint32_t   reqIssueCnt;
    // volatile uint32_t   reqDoneCnt;

    // volatile uint32_t   fillupreqCnt;                       // for PLP check fillup req Complete
    // volatile uint32_t   reqFreezeCnt;

    uint32_t            reqWaitBmap;

    FioReq_t*           head[FIO_REQ_POOL_COUNT];           // FIO Req linked list head/tail pointer
    FioReq_t*           tail[FIO_REQ_POOL_COUNT];           // FIO Req linked list head/tail pointer
    uint32_t            reqCnt[FIO_REQ_POOL_COUNT];         // FIO Req list count

} FioReqInfo_t;

typedef struct
{
    uint64_t    tick;
    uint32_t    time;
} FioTimeInfo_t;

#if (LOADER  == DISABLE)
        extern FioReqInfo_t* gFioReqInfo;
        extern FioReq_t      gFioReqBuf[FIO_MAX_REQ_NUM];
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        extern uint32_t*     gFioLaaAddrBuf;
        extern Paa_t*        gFioPaaBuf;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        extern Aux_t*        gFioAuxBuf;   //Aux_t*
    #endif
#else
        extern Paa_t*        gFioPaaBuf;
#endif

typedef struct //Need to Check Laa declaration
{
    uint64_t laaStart;
    uint64_t laaEnd;
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    uint64_t lbaStart;
    uint64_t lbaLen;
    #endif
} FioTrimFmt_t;

typedef struct //Need to Check Laa declaration
{
    uint32_t laaStart;
    uint32_t laaEnd;
    uint32_t rsvd[2];
} FioReWriteFmt_t;

// Renaming & Move it to SIDS Section File
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

Error_t   FIO_OneTimeInit(void);

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#if (BUFF_PERF_MEDIA_CHK)
extern FioTimeInfo_t* gFioTimeMonitor;
#endif
#endif

#if (LOADER  == DISABLE)
FioReq_t* FIO_PopReqHead(FioReqPool_t pool);
void      FIO_PushReqHead(FioReqPool_t pool, FioReq_t* pReq);
FioReq_t* FIO_PopReq(FioReqPool_t pool, FioReq_t* pReq);
void      FIO_PushReq(FioReqPool_t pool, FioReq_t* pReq);

void      FIO_DumpReqInfo(uint32_t level);
#endif
