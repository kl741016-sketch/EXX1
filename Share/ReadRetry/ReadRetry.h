/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//=============================================================================
//
//! @brief Read Retry
//=============================================================================

//-----------------------------------------------------------------------------
//  include header files:
//-----------------------------------------------------------------------------
#pragma once

#include "Media.h"
#include "TSB_RRT.h"
#include "ErrorCodes.h"
#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif
#if (LOADER == DISABLE)
#include "SysInfo.h"
#endif

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define RR_MAX_JOB                  16

#if (RR_VTH_TRACK == TRUE)
    ///TLC
    #define MAX_VTH_TRACKING_COUNT      1
    ///SLC
    #if (RR_SLC_VTH_SB==TRUE)
    #define MAX_VTH_TRACKING_COUNT_SLC  1
    #else
    #define MAX_VTH_TRACKING_COUNT_SLC  0
    #endif
#else
    ///TLC
    #define MAX_VTH_TRACKING_COUNT      0
    ///SLC
    #define MAX_VTH_TRACKING_COUNT_SLC  0
#endif

#if (RR_SOFT_DECODE == TRUE)
    ///TLC
    #define HSB_2BRETRY_SOFT_COUNT      1
    #if (RR_TLC_FSB==TRUE)
    #define FSB_WODLA_SOFT_COUNT        1
    #define FSB_DLA_SOFT_COUNT          1
    #else
    #define FSB_WODLA_SOFT_COUNT        0
    #define FSB_DLA_SOFT_COUNT          0
    #endif

    #define FSB_2BRETRY_SOFT_COUNT      (FSB_WODLA_SOFT_COUNT + FSB_DLA_SOFT_COUNT)
    #define MAX_2BRETRY_SOFT_COUNT      (HSB_2BRETRY_SOFT_COUNT + FSB_2BRETRY_SOFT_COUNT)

    ///SLC
    #if (RR_SLC_VTH_SB==TRUE)
    #define HSB_2BRETRY_SOFT_COUNT_SLC  1
    #define FSB_2BRETRY_SOFT_COUNT_SLC  1
    #else
    #define HSB_2BRETRY_SOFT_COUNT_SLC  0
    #define FSB_2BRETRY_SOFT_COUNT_SLC  0
    #endif

    #define MAX_2BRETRY_SOFT_COUNT_SLC  (HSB_2BRETRY_SOFT_COUNT_SLC + FSB_2BRETRY_SOFT_COUNT_SLC)

#else
    ///TLC
    #define HSB_2BRETRY_SOFT_COUNT      0
    #define FSB_WODLA_SOFT_COUNT        0
    #define FSB_DLA_SOFT_COUNT          0
    #define FSB_2BRETRY_SOFT_COUNT      0
    #define MAX_2BRETRY_SOFT_COUNT      0
    ///SLC
    #define HSB_2BRETRY_SOFT_COUNT_SLC  0
    #define FSB_2BRETRY_SOFT_COUNT_SLC  0
    #define MAX_2BRETRY_SOFT_COUNT_SLC  0
#endif

#define MAX_PE_IDX                  3

#define MAX_1BRETRY_DRCYCLE_COUNT   4
#define MAX_1BRETRY_OPENBLK_COUNT   3
#define MAX_1BRETRY_COUNT           (MAX_1BRETRY_DRCYCLE_COUNT + MAX_1BRETRY_OPENBLK_COUNT)  //from MAX_1BRETRY_ROW/MAX_PE_IDX
#define MAX_1BRETRY_COUNT_SLC       7 //from MAX_1BRETRY_ROW //SLC not using PE
#define REFRESH_CRITERIA_SLC        7 //from MAX_1BRETRY_ROW //SLC not using PE

#define RR_MAX_RETRY_COUNT          (MAX_1BRETRY_COUNT     + MAX_VTH_TRACKING_COUNT     + MAX_2BRETRY_SOFT_COUNT    ) // 7+1+1
#define RR_MAX_RETRY_COUNT_SLC      (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + MAX_2BRETRY_SOFT_COUNT_SLC) // 7+0+0

#define RR_MAX_PMA_PER_JOB_1BitR   NAND_AUS_PER_PAGE
#define RR_MAX_PMA_PER_JOB_2BitR   1

#define RR_PAA_BMP_SHIFT           5
#define RR_PAA_BMP_BITS_CNT        (1 << RR_PAA_BMP_SHIFT)
#define RR_PAA_BMP_MASK            (RR_PAA_BMP_BITS_CNT - 1)
#define RR_PAA_BMP_ENTRY_CNT       ((FIO_MAX_PAA_PER_JOB + RR_PAA_BMP_MASK) / RR_PAA_BMP_BITS_CNT)

#define RR_PMA_CTL_SKIP            B_0
#define RR_PMA_CTL_LAST            B_1

#define RR_AUFMT_CNT               10

#define RR_SLC_JOB(pJob)          ((pJob->reqHdr.op==cReqMediaReadSlc)||(pJob->sq.flag&FIO_F_SLC)) ///SLC pRRJob->reqHdr.op=cReqMediaReadRetry///
#define RR_RAID_JOB(pJob)         ((pRRInfo->backup[pJob->fid].cmd==cReqMediaRaidXOR)||(pJob->reqHdr.op==cReqMediaRaidXOR))

#if (RR_VTH_TRACK == TRUE)
#define VT_SpecV1p1                (TRUE)
#define VT_DEBUG                   (FALSE) //(TRUE)(FALSE)//
#define VT_MAX_SSRMASK_CNT         2
#define VT_SHIFTREAD_ROW           7
#define VT_SHIFTREAD_COL           4
#define VT_CELL_NUM                3
#define VT_DELTA_NUM               (VT_CELL_NUM - 1)
#define VT_PLANE_NUM               1 ///reduce ddr:2->1
#define VT_DACSTEP_16              16
#define VT_DACSTEP_08              8

//#define VT_EXPECT_BITCOUNT(level)  (HAU_LONGMODE_SIZE * 8 / 16 * level)

#define BAD_BLK_TAG                0xAADD
#define HAU_LONGMODE_SIZE          gFcl.flcEcuAuFmtInfo[cMediaAuFmtLong].ecuFmtXferSize

#define VT_SSRShift_Inital         0xF6F6F6F6
#define VT_SSRShiftDR_B            0xF6F6F6F6
#define VT_SSRShiftDR_D            0xE6E6E6E6
#define VT_SSRShiftDR_F            0xD6D6D6D6
#endif

///@brief Deep Retry Entry Set
#if (LOADER == DISABLE)
#if   (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
#define ECU_DRT_EXT_MEM_ENTRY     (cEcuDrtExtMemEntry0)
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0)
#define ECU_DRT_EXT_MEM_ENTRY     (cEcuDrtExtMemEntry1)
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
#define ECU_DRT_EXT_MEM_ENTRY     (cEcuDrtExtMemEntry2)
#endif
#else
#define ECU_DRT_EXT_MEM_ENTRY     (cEcuDrtExtMemEntry0)
#endif

#define MAX_LLRTABLE_CNT          (3)

#if (LOADER  == DISABLE)
#define SMART_NAND_ECC_DETECT_CNT               (SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[MEDA_NUMBER].detectCnt)
#define SMART_NAND_ECC_CORRECT_CNT              (SYSINFO->d.LogInfo.d.LogSmartAdd.nandEcc[MEDA_NUMBER].correctionCnt)
#endif

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
enum
{
    RR_JOB_POS_HEAD = 0,
    RR_JOB_POS_TAIL
};

enum //Need SYNC gCbfReadRetryState//
{
    RR_STATE_BACKUP = 0,           // 0
    RR_STATE_CREATE,               // 1
    RR_STATE_RELEASE,              // 2
    RR_STATE_RESTORE,              // 3
#if (RR_VTH_TRACK == TRUE)
    VT_STATE_SSR_F,                // 4
    VT_STATE_SSR,                  // 5
    VT_STATE_SHIFT_READ,           // 6
    VT_STATE_BIT_OPERATION_FS,     // 7
    VT_STATE_BIT_OPERATION,        // 8
    VT_STATE_VALLEY_SEARCHING,     // 9
    VT_STATE_WAIT_SSR_F,           // 10
    VT_STATE_WAIT_SSR,             // 11
    VT_STATE_WAIT_SHIFT_READ,      // 12
#endif
#if (RR_SOFT_DECODE == TRUE)
    SB_STATE_HSB,                  // 13
    SB_STATE_FSB,                  // 14
    SB_STATE_FSB_BIN_IDX_GEN,      // 15
    SB_STATE_FSB_BIN_IDX_GEN_WAIT, // 16
    SB_STATE_FSB_DECODE,           // 17
    SB_STATE_FSB_DECODE_WAIT,      // 18
#endif
#if (RAID_FEATURE_ENABLE == TRUE)
    RAID_STATE_XORWRITE_REQ,       // 19
    RAID_STATE_XORWRITE_WAIT,      // 20
    RAID_STATE_RELEASE_REQ,        // 21
    RAID_STATE_RELEASE_WAIT,       // 22
#endif
    RR_STATE_COUNT
};

enum
{
    RR_IDX_PAA = 0,
    RR_IDX_VTH,
    RR_PAA_UNIT
};

typedef enum
{
    RR_JOB_POOL_FREE = 0,
    RR_JOB_POOL_BUSY,
    RR_JOB_POOL_COUNT
} RRPool_t;

typedef enum
{
    RR_RET_CONTINUE = 0,
    RR_RET_POSTPONE,
    RR_RET_HALT,
    RR_RET_ESCAPE
} RRStatus_t;

/* Tracking Type */
enum {
    VT_TYPE = 0,
    VT_TYPE_BVD,
    VT_TYPE_NUM
};

/* Page Identifier */
enum {
    VT_PAGE_LOWER = 0,
    VT_PAGE_MIDDLE,
    VT_PAGE_UPPER,
    VT_PAGE_SLC,
    VT_PAGE_NUM
} ;

/* Valley Identifier */
enum {
    VT_VALLEY_0 = 0,
    VT_VALLEY_1,
    VT_VALLEY_2,
    VT_VALLEY_NUM
} ;

/* Tracking Level */
enum {
    VT_LEVEL_A = 0,
    VT_LEVEL_B,//1
    VT_LEVEL_C,//2
    VT_LEVEL_D,//3
    VT_LEVEL_E,//4
    VT_LEVEL_F,//5
    VT_LEVEL_G,//6
    VT_LEVEL_S,//7 //slc
    VT_LEVEL_NUM//8
} ;

/* RR Parameter set */
enum {
    VT_D0 = 0,
    VT_D1,
    VT_D2,
    VT_D3,
    VT_D_NUM
} ;

/* Valley Parameter set */
enum {
    VT_MOVE_DOWN   = 0, //idx from gVthTrackShift_x
    VT_MOVE_INITAL = 2, //idx from gVthTrackShift_x
    VT_MOVE_UP     = 4  //idx from gVthTrackShift_x
} ;

typedef enum
{
    SB_DeepRetry_Low  = 0,
    SB_DeepRetry_Mid,
    SB_DeepRetry_Up
} DeepRetryBin_t;

typedef enum
{
    SB_DeepRetry_GEN_IDX = 0,
    SB_DeepRetry_DECODE
} DeepRetryMode_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

/*
#define RD_BMP_SET(I,D) (D[I >> ERR_BMP_SHIFT] |= BIT(I & ERR_BMP_MASK))
#define RD_BMP_CLR(I,D) (D[I >> ERR_BMP_SHIFT] &= ~BIT(I & ERR_BMP_MASK))
#define RD_BMP_CHK(I,D) (D[I >> ERR_BMP_SHIFT] &  BIT(I & ERR_BMP_MASK))
#define RD_BMP_RST(D)   MEM_CLR(D, sizeof(uint32_t) * RAID_MAX_BMP);
*/
#define MAX_PMA_PER_JOB             32
#define ERR_BMP_SHIFT               5
#define ERR_BMP_BITS_CNT            (1 << ERR_BMP_SHIFT)
#define ERR_BMP_MASK                (ERR_BMP_BITS_CNT - 1)
#define ERR_BMP_ENTRY_CNT           ((MAX_PMA_PER_JOB + ERR_BMP_MASK) / ERR_BMP_BITS_CNT)//(32+31)/32=1

#define FIO_SET_ERR_BMP(JOB, I)     {(JOB->errMap[I >> ERR_BMP_SHIFT] |=  BIT(I & ERR_BMP_MASK));}      // set error bit map
#define FIO_CLR_ERR_BMP(JOB, I)     {(JOB->errMap[I >> ERR_BMP_SHIFT] &= ~BIT(I & ERR_BMP_MASK));}      // clear error bit map
#define FIO_CHK_ERR_BMP(JOB, I)     ( JOB->errMap[I >> ERR_BMP_SHIFT] &   BIT(I & ERR_BMP_MASK))        // check error bit map
#define FIO_GET_ERR_BMP(JOB, I)     ( JOB->errMap[I >> ERR_BMP_SHIFT])                                  // get error bit map
#define FIO_RST_ERR_BMP(JOB)        { MEM_CLR(&JOB->errMap[0], sizeof(uint32_t) * ERR_BMP_ENTRY_CNT);}  // reset error bitmap

///@brief Patrol Read
#if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
#define PR_Record_Pass_IDX(Info, IDX)   ((Info) |= BIT(IDX))  // Record Pass Index
#endif

#if (RR_SOFT_DECODE == TRUE)
#define MAX_DEEPRETRY_READ_NUM      (4)
#define MAX_DEEPRETRY_SLC_READ_NUM  (3)
#define FSB_RAW_READ_CNT            (9)
#define FSB_RAW_READ_CNT_SLC        (7)
#else
#define MAX_DEEPRETRY_READ_NUM      (0)
#define MAX_DEEPRETRY_SLC_READ_NUM  (0)
#define FSB_RAW_READ_CNT            (0)
#define FSB_RAW_READ_CNT_SLC        (0)
#endif

// List of Read Retry Flag options
#define RR_F_XOR_RETRY              (B_0)
#define RR_F_XOR_WAIT               (B_1)
#define RR_F_XOR_WRITE              (B_2)
#define RR_F_XOR_RELEASE            (B_3)
// #define RR_F_PATROL_READ            (B_3)
// #define RR_F_SLC                    (B_4)
// ...
// NOTE Add new flags here, only for retry flow (Max bit 31)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct{
    uint64_t          bufAddr;
    uint16_t          hostCmdIndex;
    uint8_t           cmd;
    uint8_t           rrCnt;
    uint8_t           plane;
    uint8_t           auFmt;
    uint8_t           readFlowCtrl;
    uint8_t           historyIdx;
} RRBackup_t; ///16 Bytes///

typedef struct{
    FioJob_t*         head[RR_JOB_POOL_COUNT];                   // RR job linked list head/tail pointer
    FioJob_t*         tail[RR_JOB_POOL_COUNT];                   // RR job linked list head/tail pointer
    uint32_t          jobCnt[RR_JOB_POOL_COUNT];                 // RR job list count
    uint8_t           scanPaaSIdx[FIO_MAX_JOB_NUM + RR_MAX_JOB]; // RR job start scan retry paa index
    uint8_t           scanPaaEIdx[FIO_MAX_JOB_NUM + RR_MAX_JOB]; // RR job end scan retry paa index
    uint8_t           rrState[FIO_MAX_JOB_NUM + RR_MAX_JOB];     // RR job state
    uint8_t           rrCount[FIO_MAX_JOB_NUM + RR_MAX_JOB];     // RR job retry count
    uint32_t          rrFlag[FIO_MAX_JOB_NUM + RR_MAX_JOB];      // RR job flag
    RRBackup_t        backup[FIO_MAX_JOB_NUM + RR_MAX_JOB];      // RR job backup ori job data
} RRInfo_t; ///6664 Bytes///

#if (RR_VTH_TRACK == TRUE)
#define VT_ValleySearch_MaxCnt    1
#define VT_ValleySearch_Idx       (VT_ValleySearch_MaxCnt*2+1)

typedef struct{
    L2pFormat_t       errPaa;
    uint32_t          cellVal[VT_VALLEY_NUM][VT_CELL_NUM];
    int32_t           deltaVal[VT_VALLEY_NUM][VT_ValleySearch_Idx][VT_DELTA_NUM];
    uint8_t*          ssrMask[VT_PLANE_NUM];
    uint8_t*          shiftRead[VT_PLANE_NUM];
    uint8_t           shiftV[VT_D_NUM];
    uint8_t           trackingType;
    uint8_t           shiftReadCnt;
    uint8_t           ssrMaskCount;
    uint8_t           prePmaIdx;
    uint16_t          fid;
    uint8_t           SearchCnt;
    uint8_t           SearchDir[VT_VALLEY_NUM][VT_ValleySearch_MaxCnt+1];
    uint8_t           ExtDR;
    uint8_t           rsvd[1];
} VTInfo_t; ///144 Bytes///
#endif

typedef union
{
    uint32_t dw0;
    struct
    {
        uint32_t op:          1;
        uint32_t fid:        16;
        uint32_t cpuId:       2;
        uint32_t entry:       2;
        uint32_t llr:         2;
        uint32_t peInterval:  1;
        uint32_t llrtableCnt: 2;
        uint32_t rsvd:        6;
    };
} FsbInfo_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern RRInfo_t    *pRRInfo;
extern FioJob_t    *pRRJobBuf;
extern uint32_t     gRRJobCnt[RR_JOB_POOL_COUNT];//for Media_ServiceLoop faster//

#if (RR_VTH_TRACK == TRUE)
extern  VTInfo_t*   gVTInfo;
#define GET_VTH_VALLEY_VOLTAGE(F)       (uint32_t)((gVTInfo[F].shiftV[3] << 24) | \
                                                   (gVTInfo[F].shiftV[2] << 16) | \
                                                   (gVTInfo[F].shiftV[1] <<  8) | \
                                                   (gVTInfo[F].shiftV[0]      ) )

  #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
  extern  uint8_t                       gVthTrackShift_A[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_B[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_C[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_D[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_E[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_F[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_G[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_S[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_E[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_F[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_G[VT_SHIFTREAD_ROW];
  #else
  extern  uint8_t                       gVthTrackShift_A[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_B[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_C[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_D[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_E[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_F[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_G[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShift_S[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_E[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_F[VT_SHIFTREAD_ROW];
  extern  uint8_t                       gVthTrackShiftDR_G[VT_SHIFTREAD_ROW];
  #endif
#endif

#if (RR_SOFT_DECODE == TRUE)
extern uint8_t   gDeepRetryNum;
extern BOOL      gDecodeDone;
extern BOOL      gDecodeFail;
#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
extern FsbInfo_t gFsbLlrUsed[BE_CPU_NUM];
extern uint32_t  gFsbLlrCnt;
extern uint32_t  gFsbLlrHeadIdx;
extern uint32_t  gFsbLlrTailIdx;
extern BOOL      gFsbLlrProc;
#endif
#endif

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
Error_t   AplReadRetry_OneTimeInit(void);
void      AplReadRetry_Entrance(void);
FioJob_t* AplReadRetry_PopJob(RRPool_t pool);
void      AplReadRetry_RestoreJob(FioJob_t* pJob);
void      AplReadRetry_PushJob(RRPool_t pool, FioJob_t* pJob, uint32_t dir);
void      AplReadRetry_DumpInfo(uint32_t level, uint32_t rrCnt);

#if (RR_SOFT_DECODE == TRUE)

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
FsbInfo_t SB_FSB_PopLlr(void);
void      SB_FSB_PushLlr(FsbInfo_t value);
#endif

#if ((LOADER == ENABLE)) || ((LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
void      ReadRetry_DeepRetryLLRLUT(uint8_t subPage, uint8_t llrTableCnt, uint8_t X_Read);
#endif

#endif
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
