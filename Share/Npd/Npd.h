//=============================================================================
/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//=============================================================================

#pragma once

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Fio.h"
#include "ErrorCodes.h"

#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
#include "Media.h"
#include "FclFio.h"
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "reclainUnitManager.h"
#include "LutMsg.h"
#endif

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
/// @brief Patrol Read (PR) configuration
#define NPD_PR_DEFAULT_PR_CYCLE         (3) //(56)  // (3 * 24 * 60 * 60 * 1000) / (1392 * 3324) ms. 1392 => (448 wl + 16 wl) * 3 pages
#define NPD_PR_WL_GROUP_NUM             (8)
#define NPD_PR_SPECIFIC_LAYER_NUM       (8)
#define NPD_PR_STRING_NUM               (4)
#define NPD_PR_LAYER_NUM_PER_GROUP      (14)
#define NPD_PR_PASS_NUM                 (gNfInfo.numProgUnit)
#define NPD_PR_TOTAL_INDX               (NPD_PR_PASS_NUM * NPD_PR_LAYER_NUM_PER_GROUP * NPD_PR_WL_GROUP_NUM * NPD_PR_STRING_NUM * gNfInfo.numBlockLogical)
#define NPD_PR_TIMER_UNIT               (24 * 60 * 60 * 1000)  // ms
#define NPD_PR_CYCLE_PER_DAY            (NPD_PR_TIMER_UNIT / NPD_PR_TOTAL_INDX)
#define NPD_PR_POWER_ON_PR_CYCLE        (5)
#define NPD_PR_POWER_ON_TOTAL_INDX      (NPD_PR_WL_GROUP_NUM * gNfInfo.numBlockLogical)
#define NPD_PR_POWER_ON_TIMER_UNIT      (60 * 60 * 1000) //ms
#define NPD_PR_POWER_ON_CYCLE_PER_HOUR  (NPD_PR_POWER_ON_TIMER_UNIT / NPD_PR_POWER_ON_TOTAL_INDX)
#define NPD_PR_SECOND_PER_DAY           (24 * 60 * 60)
#define NPD_PR_SECOND_PER_HOUR          (60 * 60)
#define NPD_PR_SRS_CYCLE_TIME_UPB       (4294967) //SRS set patrol cycle time upper bound (second)
#define NPD_PR_SRS_CYCLE_TIME_LPB       (22338)   //SRS set patrol cycle time lower bound (second)

/// @brief Patrol Read (PR) Die table configuration
#define NPD_PR_NUM_PU_PER_BITMAP        (8)
#define NPD_PR_PU_MASK                  (0x7)
#define NPD_PR_NUM_BITMAP_PER_TABLE     (12)
#define NPD_PR_NUM_TABLE_PER_CPU        (1)
#define NPD_PR_TOTAL_BITMAP_PER_CPU     (NPD_PR_NUM_BITMAP_PER_TABLE * NPD_PR_NUM_TABLE_PER_CPU)
#define NPD_PR_PU_TABLE_SIZE            (NPD_PR_TOTAL_BITMAP_PER_CPU * BE_CPU_NUM * sizeof(uint8_t))
#define NPD_PR_PU_NUM_PER_GP            (24)  // (NPD_PR_NUM_PU_PER_BITMAP * BE_CPU_NUM)
#define NPD_PR_LAST_PU_PER_GP           (23)  // (NPD_PR_PU_NUM_PER_GP - 1)
#define NPD_PR_ONESHOT_USE_REQ_NUM      (BE_CPU_NUM)

#define NPD_PR_PU_OFST_PER_CPU(PU)      (PU / BE_CPU_NUM)
#define NPD_PR_PU_TABLE_IDX(PU,CPU)     ((PU / NPD_PR_NUM_PU_PER_BITMAP) + (CPU * NPD_PR_TOTAL_BITMAP_PER_CPU))
#define NPD_PR_PU_BITMAP(PU)            (BIT(PU & NPD_PR_PU_MASK))
#define NPD_PR_PU_TABLE_SET(PU,CPU)     (gLutNpdInfo.lutPrInfo.prDieInfo[NPD_PR_PU_TABLE_IDX(PU,CPU)] |= NPD_PR_PU_BITMAP(PU))
#define NPD_PR_PU_TABLE_CHK(PU,CPU)     (gLutNpdInfo.lutPrInfo.prDieInfo[NPD_PR_PU_TABLE_IDX(PU,CPU)])
#define NPD_PR_BITMAP_TO_PU(PUIDX,IDX)  (((PUIDX + (NPD_PR_PU_OFST_PER_CPU(IDX) & 0xF8)) * BE_CPU_NUM) + MEDA_NUMBER)

/// @brief: Read Disturb Define
#define NPD_RD_LAYER_PER_GROUP                      (4)         // 4 WL-Group
#define NPD_RD_GROUP_NUM                            (28)        // ((uint32_t)(gNfInfo.numLayer / NPD_RD_LAYER_PER_GROUP)) // WL-Group number (112 / 4 = 28)
#define NPD_RD_GROUP_BITS                           (5)         // (LOG2(NPD_RD_GROUP_NUM) + 1)
#define NPD_RD_GROUP_MASK                           (0x1F)      // ((1 << NPD_RD_GROUP_BITS) - 1)
#define NPD_RD_WL_TO_GROUP(WL)                      (WL / gNfInfo.wlPerLayer / NPD_RD_LAYER_PER_GROUP)
#define NPD_RD_READCNT_THRESHOLD                    (65535)     // NPD Read Disturb Read Count Threshold 65k
#define NPD_RD_SCANREAD_LIMIT                       (15)
// #define NPD_RD_READCNT_TBL_BITS                     (gNfInfo.maskDie << (NAND_BLOCKS_PER_PLANE_BITS + NPD_RD_GROUP_BITS) | NAND_BLOCKS_PER_PLANE_MASK << NPD_RD_GROUP_BITS | NPD_RD_GROUP_MASK)
// #define NPD_RD_READCNT_TBL_GETIDX(die, blk, group)  ((die << (NAND_BLOCKS_PER_PLANE_BITS + NPD_RD_GROUP_BITS)) | (blk << NPD_RD_GROUP_BITS) | group)
#define NPD_RD_READCNT_TBL_GETIDX(die, blk, group)  (die * (NAND_BLOCKS_PER_PLANE * NPD_RD_GROUP_NUM) + blk * NPD_RD_GROUP_NUM + group)
#define NPD_RD_READCNT_TBL_GETIDX_PGA(PGA)          (NPD_PGA_TO_DIE(PGA) * (NAND_BLOCKS_PER_PLANE * NPD_RD_GROUP_NUM) + NPD_PGA_TO_BLOCK(PGA) * NPD_RD_GROUP_NUM + NPD_PGA_TO_GROUP(PGA))
#define NPD_RD_SCAN_BUF_SIZE                        (256)
#define NPD_RD_SCAN_WAIT_CNT                        (0x800)     // 0x400, 325 ~ 758 us

/// @brief: Touch Read Define
#define NPD_TOUCHREAD_TARGET_WL                     (444)       // WL-Layer 111: WL-> 444
#if (SMALL_SIZE_TEST == ENABLE)
#define NPD_TOUCHREAD_CYCLE_TIME                    (100*1000)  // short stroke 100 sec (1000000) ms
#else
#define NPD_TOUCHREAD_CYCLE_TIME                    (200*1000)  // 200 sec (2000000) ms
#endif

/// @brief: History Algorithm Define
#if (RR_HISTORY == TRUE)
    // #define RR_LAYER_PER_GROUP                  14
    // #define RR_GROUP_PER_BLOCK                  (gNfInfo.numWl / (NPD_PR_LAYER_NUM_PER_GROUP * gNfInfo.wlPerLayer))  //8
    #define RR_IDX_NUM_PER_GROUP                (gNfInfo.bitsPerCell)
    #define RR_IDX_NUM_PER_BLOCK                (NPD_PR_WL_GROUP_NUM * gNfInfo.bitsPerCell)
    #define RR_IDX_NUM_PER_DIE                  (RR_IDX_NUM_PER_BLOCK * gNfInfo.numBlockLogical)
    #define RR_GET_HISTORY_IDX(pJob)            ((pJob->reqHdr.die * RR_IDX_NUM_PER_DIE) + (M_PAA_TO_BLOCK(pJob->sq.paaAddr) * RR_IDX_NUM_PER_BLOCK) + ((M_PAA_TO_WL(pJob->sq.paaAddr) / (NPD_PR_LAYER_NUM_PER_GROUP * gNfInfo.wlPerLayer)) * RR_IDX_NUM_PER_GROUP) + (M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)))
#endif

/// @brief: Weak(Rb Pending) block BitMap Table Define
#define NPD_BLKBMP_TBLNUM               ((gNfInfo.numBlockLogical / BITS_PER_DWORD) + 1) // 52
#define NPD_GET_DIEIDX(die)             (die) // (die / BE_CPU_NUM)
#define NPD_GET_BLKBMP_TBLIDX(die)      (NPD_GET_DIEIDX(die) * NPD_BLKBMP_TBLNUM * gNfInfo.numPlane)
#define NPD_GET_BMPOFST(pl, blk)        (pl * NPD_BLKBMP_TBLNUM + blk / BITS_PER_DWORD)
#define NPD_GET_BMPIDX(die, pl, blk)    (NPD_GET_BLKBMP_TBLIDX(die) + NPD_GET_BMPOFST(pl, blk))
#define NPD_GET_BMPPOS(blk)             (blk % BITS_PER_DWORD)
#define NPD_READBACK_BUF_SIZE           (256)
#define NPD_READBACK_WAIT_CNT           (0x800) // 0x400, 325 ~ 758 us

#define NPD_PD_WAIT_CNT                 (0x10) // PD set a small wait count for NPD
#define NPD_PD_CHECK(WCNT)              ((smIdlePwrDn[CPU_FUNC_EXTRA_MAIN] ? NPD_PD_WAIT_CNT : WCNT)) // Chcek PD or not by EXTRA's idle power down status

/// @brief: NPD refresh maximum count in lut
#define NPD_MAX_RF_REQ_CNT              (3)

/// @brief: NPD Issue maximum count in Media
#define NPD_PR_MAX_JOB_CNT              (2)
#define NPD_RB_MAX_JOB_CNT              (1)
#define NPD_RD_MAX_JOB_CNT              (1)
#define NPD_TR_MAX_JOB_CNT              (2)

// NOTE Total count: 16, for each media job: 4, 1, 1, 8 && 2 for LUT msg(1 for patrol read, 1 for refresh)
#define NPD_TOTAL_MAX_JOB_CNT           (NPD_PR_MAX_JOB_CNT + NPD_RB_MAX_JOB_CNT + NPD_RD_MAX_JOB_CNT + NPD_TR_MAX_JOB_CNT + 1 + 1)

/// NPD Tracelog Periodic record time
#define NPD_TRACELOG_RECORD_PERIODIC_TIME (3600*1000) ///unit: ms 3600*1000

/// @brief Patorl Read WL
#define PR_CHECK_FORCE_ORDER(LAYER)     ((LAYER == 0) || (LAYER == 1) || (LAYER == 54) || (LAYER == 55) || (LAYER == 56) || (LAYER == 57) || (LAYER == 110) || (LAYER == 111))

#define NPD_PR_ORDER_RUN_TIME(BLK)                                                                                                               \
({                                                                                                                                               \
    if (BLK == (gNfInfo.numBlockLogical - 1))                                                                                                    \
    {                                                                                                                                            \
        if (++gLutNpdInfo.lutPrInfo.prOrder.currWlGroup >= NPD_PR_WL_GROUP_NUM)                                                                  \
        {                                                                                                                                        \
            gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;                                                                                       \
            if (++gLutNpdInfo.lutPrInfo.prOrder.currString >= NPD_PR_STRING_NUM)                                                                 \
            {                                                                                                                                    \
                gLutNpdInfo.lutPrInfo.prOrder.currString = 0;                                                                                    \
                if (++gLutNpdInfo.lutPrInfo.prOrder.currLayer >= NPD_PR_LAYER_NUM_PER_GROUP)                                                     \
                {                                                                                                                                \
                    gLutNpdInfo.lutPrInfo.prOrder.currLayer = 0;                                                                                 \
                    if (++gLutNpdInfo.lutPrInfo.prOrder.currPass >= NPD_PR_PASS_NUM)                                                             \
                    {                                                                                                                            \
                        gLutNpdInfo.lutPrInfo.prOrder.currPass = 0;                                                                              \
                    }                                                                                                                            \
                }                                                                                                                                \
            }                                                                                                                                    \
        }                                                                                                                                        \
        gLutNpdInfo.lutPrInfo.currWl = (gLutNpdInfo.lutPrInfo.prOrder.currString + (gLutNpdInfo.lutPrInfo.prOrder.currLayer * NPD_PR_STRING_NUM) \
                                       + (gLutNpdInfo.lutPrInfo.prOrder.currWlGroup * NPD_PR_STRING_NUM * NPD_PR_LAYER_NUM_PER_GROUP));          \
    }                                                                                                                                            \
})

#if (NPD_FEATURE_RUNTIME_PR_ENABLE)
#define NPD_PR_ORDER_POWER_ON(BLK)                                                                                                   \
({                                                                                                                                   \
    if (BLK == (gNfInfo.numBlockLogical - 1))                                                                                        \
    {                                                                                                                                \
        if (++gLutNpdInfo.lutPrInfo.prOrder.currWlGroup >= NPD_PR_WL_GROUP_NUM)                                                      \
        {                                                                                                                            \
            gLutNpdInfo.lutPrInfo.targetBlk           = SI_SLC_RU_PER_PU;                                                            \
            gLutNpdInfo.lutPrInfo.currBlk             = SI_SLC_RU_PER_PU;                                                            \
            gLutNpdInfo.lutPrInfo.prOrder.currString  = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currLayer   = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currPass    = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.mode = cPrRunTime;                                                                                 \
            gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_DEFAULT_PR_CYCLE * NPD_PR_CYCLE_PER_DAY;                                         \
            gLutCurPrTimeTick              = 0;                                                                                      \
            D_PRINTF("[NPD_PR] Change to run time mode[%d]\n", gLutNpdInfo.lutPrInfo.mode);                                          \
        }                                                                                                                            \
        gLutNpdInfo.lutPrInfo.currWl = (gLutNpdInfo.lutPrInfo.prOrder.currWlGroup * NPD_PR_STRING_NUM * NPD_PR_LAYER_NUM_PER_GROUP); \
    }                                                                                                                                \
})
#else
#define NPD_PR_ORDER_POWER_ON(BLK)                                                                                                   \
({                                                                                                                                   \
    if (BLK == (gNfInfo.numBlockLogical - 1))                                                                                        \
    {                                                                                                                                \
        if (++gLutNpdInfo.lutPrInfo.prOrder.currWlGroup >= NPD_PR_WL_GROUP_NUM)                                                      \
        {                                                                                                                            \
            gLutNpdInfo.lutPrInfo.targetBlk           = SI_SLC_RU_PER_PU;                                                            \
            gLutNpdInfo.lutPrInfo.currBlk             = SI_SLC_RU_PER_PU;                                                            \
            gLutNpdInfo.lutPrInfo.prOrder.currString  = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currLayer   = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.prOrder.currPass    = 0;                                                                           \
            gLutNpdInfo.lutPrInfo.mode = cPrRunTime;                                                                                 \
            gLutNpdInfo.lutPrInfo.msgDone = 0;                                                                                       \
            gLutNpdInfo.lutPrInfo.timerThr = 0xFFFFFFFF;                                                                             \
            gLutNpdInfo.lutPrInfo.powerOnDone = 1;                                                                                \
            gLutCurPrTimeTick              = 0;                                                                                      \
            D_PRINTF("[NPD_PR] Change to run time mode[%d]\n", gLutNpdInfo.lutPrInfo.mode);                                          \
        }                                                                                                                            \
        gLutNpdInfo.lutPrInfo.currWl = (gLutNpdInfo.lutPrInfo.prOrder.currWlGroup * NPD_PR_STRING_NUM * NPD_PR_LAYER_NUM_PER_GROUP); \
    }                                                                                                                                \
})
#endif

// TODO Check refresh request
#define NPD_REFRESH_REQ_CHECK(JOB)                 \
({                                                 \
    uint32_t result = cEcNoError;                  \
    if (JOB->sq.flag & FIO_F_REFRESH)              \
    {                                              \
        result = Npd_CheckCompleteRefreshReq(JOB); \
    }                                              \
    result;                                        \
})

#define NPD_DIE_BIT                                     (8)
#define NPD_PLANE_BIT                                   (2)                                 // (NAND_PLANES_BITS)
#define NPD_BLK_BIT                                     (NAND_BLOCKS_PER_PLANE_BITS)        // 11
#define NPD_RF_TYPE_BIT                                 (3)
#define NPD_MK_TYPE_BIT                                 (1)
#define NPD_TYPE_BIT                                    (NPD_RF_TYPE_BIT + NPD_MK_TYPE_BIT) // NpdRefreshType_t: 4 bits

#define NPD_DIE_MASK                                    (gNfInfo.maskDie)
#define NPD_PLANE_MASK                                  (0x3)
#define NPD_RF_TYPE_MASK                                (0x7)
#define NPD_MK_TYPE_MASK                                (0x1)
#define NPD_TYPE_MASK                                   (0xF)

#define NPD_PLANE_SHIFT                                 (NPD_DIE_BIT)
#define NPD_BLK_SHIFT                                   (NPD_DIE_BIT + NPD_PLANE_BIT)
#define NPD_TYPE_SHIFT                                  (NPD_DIE_BIT + NPD_PLANE_BIT + NPD_BLK_BIT)
#define NPD_PUSH_RU_TO_REFRESH_DW0(DIE, PL, BLK, T)     ((uint32_t)((T << NPD_TYPE_SHIFT) | (BLK << NPD_BLK_SHIFT) | (PL << NPD_PLANE_SHIFT) | DIE))
#define NPD_MK_TYPE_SHIFT                               (NPD_RF_TYPE_BIT)

#define NPD_REMAIN_WL                                   (5)

#define NPD_PGA_BLK_SHIFT                               (NPD_RD_GROUP_BITS)
#define NPD_PGA_DIE_SHIFT                               (NPD_RD_GROUP_BITS + NPD_BLK_BIT)
#define NPD_PGA_PLANE_SHIFT                             (NPD_RD_GROUP_BITS + NPD_BLK_BIT + NPD_DIE_BIT)
#define NPD_PGA_GET_ADDRESS(GP, BLK, DIE, PL)           ((uint32_t)((GP) | (BLK << NPD_PGA_BLK_SHIFT) | (DIE << NPD_PGA_DIE_SHIFT) | (PL << NPD_PGA_PLANE_SHIFT)))
#define NPD_PGA_TO_GROUP(PGA)                           (PGA & NPD_RD_GROUP_MASK)
#define NPD_PGA_TO_BLOCK(PGA)                           ((PGA >> NPD_PGA_BLK_SHIFT) & NAND_BLOCKS_PER_PLANE_MASK)
#define NPD_PGA_TO_DIE(PGA)                             ((PGA >> NPD_PGA_DIE_SHIFT) & NPD_DIE_MASK)
#define NPD_PGA_TO_PLANE(PGA)                           ((PGA >> NPD_PGA_PLANE_SHIFT) & NAND_PLANES_MASK)

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
//! @brief: NPD Msg Operation Code
typedef enum
{
    cNpdOp_PatrolRead,
    cNpdOp_ReadBack,
    cNpdOp_ScanRead,
    cNpdOp_TouchRead,
    cNpdOp_ProcRefresh,
    cNpdOp_ProcRbPendingBlockBmp,
    cNpdOp_Count
} NpdOpCode_t;

typedef enum
{
    cNpdRfType_hostRead,
    cNpdRfType_PatrolRead,
    cNpdRfType_ReadBack,
    cNpdRfType_ScanRead,
    cNpdRfType_ReadDisturbLimit,
    // ...
    cNpdRfType_Other,
    cNpdRfType_Count = 8,   // MAX type count
    cNpdRfType_MarkBad = cNpdRfType_Count,  // MSB bit for mark bad (BIT(3) = 8)
} NpdRefreshType_t;

// NOTE GC priority pool: 0: high, 1: low
typedef enum
{
    cNpdGcErrPool_High,
    cNpdGcErrPool_Low
} NpdtoGcErrPool_t;

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
/// @brief Lut Patorl Read Info
typedef struct
{
    volatile uint32_t timerThr;
    volatile uint16_t targetBlk;
             uint16_t currBlk;
             uint16_t gpTableBit;
             uint16_t currWl;
             uint16_t currDie;
             uint16_t rsvd0;
    struct
    {
        uint8_t  currString;   //  4, 0~3
        uint8_t  currWlGroup;  //  8, 0~7
        uint8_t  currLayer;    // 14, 0~13
        uint8_t  currPass;     //  3, 0~2
    } prOrder;
    uint8_t*     prDieInfo;
    uint8_t      forceOrder;
    uint8_t      mode;
    uint8_t      rsvd1;
    struct
    {
        uint8_t  medaIssue  : 3;
        uint8_t  msgDone    : 1;
        uint8_t  recDone    : 1;
        uint8_t  powerOnDone: 1;
        uint8_t  rsvd2      : 2;
    };
} LutNpdPrInfo_t;

typedef struct
{
    uint32_t numHostReadRefreshCnt;
    uint32_t numPatrolReadRefreshCnt;
    uint32_t numReadBackRefreshCnt;
    uint32_t numScanReadRefreshCnt;
    uint32_t numReadDisturbLimitRefreshCnt;
} LutNpdRfRecordInfo_t;

/// @brief LUT Refersh Info
typedef struct
{
    uint32_t rfCnt;
    uint32_t rfHeadIdx;
    uint32_t rfTailIdx;
    uint32_t *rfQueue;
    LutNpdRfRecordInfo_t rfRecord;
} LutNpdRfInfo_t;

/// @brief LUT Npd Info
typedef struct
{
    LutNpdPrInfo_t lutPrInfo;
    LutNpdRfInfo_t lutRfInfo;
} LutNpdInfo_t;

#pragma pack(1)
typedef struct
{
    uint16_t die;
    uint16_t plane;
    uint16_t block;
    uint16_t ruState;
    uint8_t  type;
    uint8_t  hLPool;
    uint8_t  markBad;
    uint8_t  rsvd;
} TraceLogRefresh_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogRefresh_t) == 12/*(TRACELOG_S0_SIZE_REFRESH_INFO)*/, "TraceLogRefresh_t size not match.");

//! @brief: NPD Patrol Read Info Type
enum
{
    cNpdPrDumpInfo        = 0,
    cNpdPrSetPatrolCycle,
    cNpdPrChange2RunTimeMode,
    cNpdPrDumpInfoMax
};

//! @brief: NPD Patrol Read Info Type
typedef enum
{
    cPrPowerOn        = 0,
    cPrRunTime
} PatrolReadMode_t;

#endif

//! @brief: NPD Physical Group address
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t group : NPD_RD_GROUP_BITS;
        uint32_t block : NAND_BLOCKS_PER_PLANE_BITS;
        uint32_t die   : NPD_DIE_BIT;
        uint32_t plane : NAND_PLANES_BITS;
        uint32_t rsvd  : (32 - NPD_RD_GROUP_BITS - NAND_BLOCKS_PER_PLANE_BITS - NPD_DIE_BIT - NAND_PLANES_BITS);
    };
} NpdPga_t;

typedef struct
{
    uint32_t paaAddr;
    uint32_t bufAddr;
    uint32_t auFmt;
    uint16_t flag;
    uint16_t die;
    uint16_t plNum;
    uint8_t css;
    uint8_t puInfo;
    uint8_t request;
    uint8_t rsvd[3];
} NpdPrInfo_t;

typedef struct
{
    uint32_t *buf;
    uint16_t head;
    uint16_t tail;
    uint16_t size;
    uint16_t bufCnt;
} NpdBufInfo_t;

typedef struct
{
    uint32_t issChkCnt;
    uint32_t currPaaAddr;
    uint32_t currIssCnt;
    uint32_t lastPgaAddr;
    NpdBufInfo_t *bufInfo;
    #if (NPD_READ_DISTURB_TEST_DEFINE)
    union
    {
        uint32_t scanStatus;
        struct
        {
            uint32_t trigger : 1;
            uint32_t notDone : 1;
            uint32_t rsvd    : 30;
        }bit;

    }scan;
    #endif

} NpdScInfo_t;

typedef struct
{
    uint32_t issChkCnt;
    uint32_t currPaaAddr;
    uint32_t currIssCnt;
    uint32_t lastPgaAddr;
    NpdBufInfo_t *bufInfo;
} NpdRbInfo_t;

typedef struct
{
    uint32_t pendingCnt;
    NpdPga_t currPgaAddr;
} NpdRbPendingInfo_t;

//! @brief: NPD Read Disturb read count table Info
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t readCnt     : 20; // threshold 65535: 16 bits, 4 bits for rsvd
        uint32_t scanCnt     : 4;  // Scan read max issue 15 times
        uint32_t rsvd        : 8;
    };
} NpdRcTblInfo_t;

typedef enum
{
    cPowerOnSet       = 0,
    cRunTimeSet,
    cUartSet,
    cRebuildWeakBlkBitMap
} NpdReadFeatureSet_t;

#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
typedef enum
{
    MMSG_NPD_COMPLETE = 0,
    MMSG_NPD_POSTPONE,
    MMSG_NPD_HALT,
    MMSG_NPD_WAIT,
} tMMSG_NPD_STATUS;

/// @brief Media Function pointer
typedef tMMSG_NPD_STATUS (*MediaNpdJobHandler_t)(FioJob_t *);

typedef enum
{
    cNpdBlkBmpType_Weak,
    cNpdBlkBmpType_ReadBack
} NpdBlockBmpType_t;

/// @brief Media Npd Info
typedef struct
{
    uint32_t         weight[cNpdOp_Count];
    uint32_t         issCnt[cNpdOp_Count];
} MediaNpdInfo_t;

typedef struct
{
    uint32_t timerThreshold;
    uint32_t targetBlock;
    uint32_t currentBlock;
    uint16_t currentDie;
    uint8_t  currentPlane;
    uint8_t  mode;
} NpdTouchReadInfo_t;

typedef enum
{
    cTrPowerOn        = 0,
    cTrPeriodic
} TouchReadMode_t;

typedef enum
{
    cSruContainValidData     = 0,
    cSruNoVailidData
}TouchReadOdrUpdateType_t;

#if (NPD_FEATURE_ENABLE) && (MEDIA_TRACELOG == TRUE)
typedef struct
{
    union
    {
        uint8_t func;
        struct
        {
            uint8_t patrol          : 1;
            uint8_t scanRead        : 1;
            uint8_t touchRead       : 1;
            uint8_t refresh         : 1;
            uint8_t rsvd            : 4;
        } bit;
    }npdfunc;

    uint8_t timerStatus;
    union
    {
        uint8_t status;
        struct
        {
            uint8_t trigger        : 1;
            uint8_t notDone        : 1;
            uint8_t ipcBmp         : 2;
            uint8_t rsvd           : 4;
        } bit;

    }update;

    uint8_t rsvd[1];

} NpdFeatureInfo_t;

#pragma pack(1)
typedef struct
{
    NpdFeatureInfo_t npdinfo;
} TraceNpdFunction_t; // 8B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceNpdFunction_t) == (TRACELOG_S0_SIZE_NPD_FEATURE), "TraceNpdFunction_t size not match.");

#pragma pack(1)
typedef struct
{
    uint8_t     gp;
    uint16_t    block;
    uint8_t     die;
    uint16_t    readCnt;
    uint16_t    scanCnt;

} TraceNpdScanInfo_t; // 8B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceNpdScanInfo_t) == (TRACELOG_S0_SIZE_SCAN_READ_INFO), "TraceNpdScanInfo_t size not match.");

#pragma pack(1)
typedef struct
{
    uint32_t paaAddr;
    uint32_t bufAddr;
    uint32_t auFmt;
    uint16_t flag;
    uint16_t die;
    uint16_t plNum;
    uint8_t css;
    uint8_t puInfo;

} TraceLogPatrolReadInfo_t; // 20B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogPatrolReadInfo_t) == (TRACELOG_S0_SIZE_PATROL_READ_INFO), "TraceLogPatrolReadInfo_t size not match.");


#pragma pack(1)
typedef struct
{
    uint16_t  targetBlk;
    uint16_t  currentBlk;
    uint32_t  timerStatus;

} TraceNpdTouchInfo_t; // 4B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceNpdTouchInfo_t) == (TRACELOG_S0_SIZE_TOUCH_READ_INFO), "TraceNpdTouchInfo_t size not match.");

#pragma pack(1)
typedef struct
{
    uint8_t     gp;
    uint16_t    block;
    uint8_t     plane;
    uint8_t     die;
    uint32_t    pendingCnt;
    uint8_t     rsvd[3];

} TraceNpdReadBackInfo_t; // 12B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceNpdReadBackInfo_t) == (TRACELOG_S0_SIZE_READ_BACK_INFO), "TraceNpdScanTraceNpdReadBackInfo_tInfo_t size not match.");

#endif /// (NPD_FEATURE_ENABLE) && (MEDIA_TRACELOG == TRUE)

#endif /// ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))

//-----------------------------------------------------------------------------
//  Public variable define
//-----------------------------------------------------------------------------
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
extern NpdOpCode_t        gNpdOpIdx;
extern MediaNpdInfo_t     gMedaNpdInfo;
extern NpdTouchReadInfo_t gNpdTouchReadInfo;
extern NpdPrInfo_t        gNpdPrInfo;
extern NpdScInfo_t        gNpdScInfo;
extern NpdRbInfo_t        gNpdRbInfo;
#if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
extern NpdOpCode_t        gNpdStartIdx;
#endif

extern uint32_t           gNpdRefreshRu[FIO_MAX_JOB_NUM];
extern uint32_t           gNpdRefreshProc;
extern uint32_t           gNpdRefreshCnt;
extern uint32_t           gNpdRefreshHeadIdx;
extern uint32_t           gNpdRefreshTailIdx;

#if ((MEDIA_TRACELOG) && (NPD_FEATURE_ENABLE))
extern NpdFeatureInfo_t   gNpdFeatureState;
#endif

#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern          LutNpdInfo_t       gLutNpdInfo;
extern volatile uint32_t           gLutCurPrTimeTick;
extern          parallelUintMgr_t *gPuMgr;
extern          uint32_t           gLutNpdCmdCnt;
#endif

extern NfInfo_t gNfInfo;
extern uint32_t smNpdRcTblInfo;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
void Npd_OneTimeInit(void);

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
void Npd_LutProcNpdReq(void);
void Npd_LutReqDone(MsgReqCq_t *pMsg);

void Npd_LutPatrolRead_PowerOn(NpdMsg_t *pMsg, uint32_t die, uint8_t cpuId);
void Npd_LutPatrolRead_Run_Time(NpdMsg_t *pMsg, uint32_t die, uint8_t cpuId);
void Npd_LutPRRecordDieInfo(uint8_t PU, uint32_t blk);
void Npd_LutCreatePrMsg(void);
void Npd_LutPausePr(void);
void Npd_LutRestorePr(void);
void Npd_LutPatrolInfo(uint32_t* param);
void Npd_LutPatrolRead_SendPowerOnDone(void);

void Npd_LutReadDisturbInfo(uint32_t die, uint32_t block, uint32_t testFlag);

void Npd_LutCreateRfMsg(void);
void Npd_LutRefreshQueueInfo(void);
#if (LUT_TRACELOG_ENABLE) && (NPD_FEATURE_ENABLE)
void Npd_LutTraceLogRecordRefresh(NpdMsg_t* pMsg, uint8_t hLPool, uint8_t markBad);
#endif
#endif

#if(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
void Npd_TimerHandlerPeriodic(void);

#if (NPD_FEATURE_ENABLE)
#if (MEDIA_TRACELOG) || (LUT_TRACELOG_ENABLE)
void Npd_TraceLog_Update(NpdReadFeatureSet_t mode);
#endif
#endif

#endif

#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
void               Npd_PatrolReadGetReqest(MsgReqSq_t *pMsg);
void               Npd_PatrolReadReqestDone(void);
void               Npd_Invalid_ByPass2LUT(FioJob_t *pJob);

ATTR_ALWAYS_INLINE uint32_t Npd_ReadDisturbUpdateRdCntTable(uint32_t die, uint32_t block, uint32_t wl);
ATTR_ALWAYS_INLINE void Npd_ReadDisturbClearRdCntTable(uint32_t die, uint32_t block);

void               Npd_TouchRead_PowerOn(void);
void               Npd_TouchRead_PowerOn_ProcessJob(FclCmd_t* pFclCmd ,uint32_t currentDie,uint32_t currentPlane ,uint32_t currentBlock);

DRAM_CODE uint32_t Npd_PopRefresh(void);
DRAM_CODE void     Npd_PushRefresh(uint32_t value);

void               Npd_MarkBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr);
void               Npd_ClearBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr);
uint32_t           Npd_CheckBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr);
DRAM_CODE void     Npd_DumpBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr, NpdReadFeatureSet_t mode);

uint32_t           Npd_CheckCompleteRefreshReq(FioJob_t *pJob);
void               Npd_CheckCompleteLastWlReq(FioJob_t *pJob, uint32_t opCode);

DRAM_CODE void     Npd_PatrolRead_DumpBufInfo(void);
DRAM_CODE void     Npd_ScanRead_DumpBufInfo(NpdReadFeatureSet_t mode);
DRAM_CODE void     Npd_ReadBack_DumpBufInfo(void);
DRAM_CODE void     Npd_TouchRead_DumpInfo(uint32_t maxJobCnt);
DRAM_CODE void     Npd_Refresh_DumpInfo(void);

#endif

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
extern void (*gMediaNpdJobInit[cNpdOp_Count])(void);
extern void (*gMediaNpdJobDone[cNpdOp_Count])(FioJob_t *pJob);
#endif
