#pragma once
// ============================================================================
//
// **********************************************************
//
// (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
// Confidential.
//
// **********************************************************
//
//=============================================================================
//
//! Garbage Collection Header
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Fio.h"
#include "Acr.h"
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "Telemetry.h"
#endif
// ----------------------------------------------------------------------------
//  Constant definitions:
// ----------------------------------------------------------------------------
#define GC_DEBUG_MSG                    (FALSE)
#define GC_PERF_MONITOR                 (FALSE)
#define GC_TAA_UPDATE_ACR               (FALSE)
#define GC_LIMIT_SHUTDOWN_GC_TIME       (FALSE)
#define GC_OPEN_BLOCK_FILL_DUMMY        (TRUE)
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define GC_PERF_TUNE_ENABLE             (FALSE)
#define GC_LUT_PERF_MONITOR             (FALSE)
#else
#define GC_PERF_TUNE_ENABLE             (FALSE)
#endif
/*------------- GC Threshold Info -----------------------*/
#define GC_CAND_OP_MID                  (50)
#define GC_CAND_OP_LOW                  (25)
#define GC_FORCE_CNT                    (6)     //STREAM (4) + ERASE/PROG ERROR(2)
#define GC_PUSH_BACK_REFRESH_CNT        (5)
#define GC_WARNING_CNT                  (4)
#define GC_EMR_CNT                      (2)
#define GC_QOS_INC_RATIO                (5)
#define GC_QOS_WLTH                     (1)
#define GC_QOS_THRES_MAX_CNK_ROUND      (16)
#define GC_QOS_THRES_MAX_PLANE_CNT      (2)
#define GC_QOS_MAX_HOST_INC_CNT         (5)
#define GC_QOS_MIN_GAP_CNT              (2)
#define GC_SRC_RU_MIN_RATIO             (97)
#define GC_PRE_READ_CNT                 (1)
// #define GC_MAX_L2P_MSG_CNT              (gNfInfo.numDie * ACR_MAX_CNT_PER_PU)
#define GC_MAX_L2P_MSG_CNT              (gNfInfo.numDie)
#define GC_DEFAULT_STREAM               (0x1F)
#define GC_DEFAULT_PU                   (0x1FF)
#define GC_DEFAULT_RU                   (0xFFF)
#define GC_MAX_INF_RU_CNT               (2)
#define GC_DUMMY_MASK                   (0xFFFFFFFE)
#define GC_WL_CHK_RU_MIN_CNT            (10)
#define GC_SHUTDOWN_MAX_TIME            ((gNfInfo.numDie == SI_MAX_PU_PER_RU)? (500) : (1000))   // 16T 500ms, other cap 1000ms
#if (TEST_WEAR_LEVELING)
#define GC_WL_CHK_RU_CYCLE              (0)     // This value used by previous KIC dSSD
#else
#define GC_WL_CHK_RU_CYCLE              (3)     // This value used by previous KIC dSSD
#endif
#define GC_WL_CHK_RU_EC_RATIO           (10)    // NPD define, unit(%)
#if (TEST_WEAR_LEVELING)
#define GC_RU_MAX_PE_CYCLE              (0)
#else
#define GC_RU_MAX_PE_CYCLE              (10000) // NPD define
#endif
#define GC_PLP_DUMMY_MASK               (0xFFCC)
#define GC_MAX_ISSUE_CNT                (64)
#define GC_MAX_FETCH_CNT                (64)
#define GC_INTERNAL_RSVD_RAID_REQ       (2)     // 1 for RAID recovery, 1 for plp
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#if (SMALL_SIZE_TEST == ENABLE)
#define GC_QOS_RU_CNT_FORCE()           ((GC_CHK_ACT()? (gGcStateInfo.weight.gcForceCnt + 3) : (gGcStateInfo.weight.gcForceCnt)))
#else
#define GC_QOS_RU_CNT_FORCE()           ((((GC_CHK_ACT()) && (gGcStateInfo.shutdownGc == FALSE))? (GC_FORCE_CNT + 3) : GC_FORCE_CNT))
#endif
#define GC_SET_ACT()                    (gGcActInfo.trigger = TRUE)
#define GC_CLR_ACT()                    (gGcActInfo.trigger = FALSE)
#define GC_CHK_ACT()                    (gGcActInfo.trigger)
#define GC_GET_PU_FROM_BMP(B)           (GET_FIRST_ACT_BIT_FROM_BMP(B))
#define GC_L2P_MSG_FAST_PEEK()          (gGcActInfo.acrUpdCnt != GC_MAX_L2P_MSG_CNT)
#define GC_INF_BUF_FAST_PEEK()          (gGcInfMgr.cnt)
#define GC_GET_INF_PTR_FROM_IDX(I)      (&gGcInfInfo[I])
#define GC_GET_INF_IDX_FROM_PTR(P)      (P - gGcInfInfo)
#define GC_QOS_MODIFY_THRES_CNT(CNT,TH) (((CNT * CNT * CNT * GC_QOS_INC_RATIO * TH) / 100) + ((CNT * CNT * CNT * GC_QOS_INC_RATIO * TH) % 100 >= 50 ? 1 : 0))
#define GC_WL_CHK_EC(CNT1,CNT2)         ((CNT1 - CNT2) > (GC_RU_MAX_PE_CYCLE * GC_WL_CHK_RU_EC_RATIO / 100))
#define GC_CHK_SRU_AXI_VAC(SRU)         (SRU_VAC(SRU))
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define GC_GET_L2P_MSG(I)               (&gGcL2pMsg[(I)])
#define GC_GET_IDX_FROM_L2P_MSG(M)      (M - gGcL2pMsg)
#define GC_L2P_MSG_FAST_PEEK(POOL)      (gGcL2pMsgInfo.msgCnt[POOL])
#endif
#define GC_STAT_MASK_CNT_UPDATE(CNT)    (gGcStatistic.maskAduCnt += CNT)
// #define GET_FIRST_ACT_BIT_FROM_BMP(B)   (__clz(__rbit(B)))
#define GET_FIRST_ACT_BIT_FROM_BMP(B)   (FFS(B))

#if (GC_PERF_TUNE_ENABLE)
    enum{
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        cGc_ProcL2pIssue = 0,   // 0
        cGc_ProcL2pDone,        // 1
        cGc_Idle,               // 2
        cGc_SrcRu,              // 3
        cGc_ForceClose,         // 4
        cGc_Inf,                // 5
        cGc_DestRu,             // 6
        cGc_AccessFtl,          // 7
        cGc_CalWaf,             // 8
        cGc_WaitFtl,            // 9
        cGc_Read,               //10
        cGc_AssPba,             //11
        cGc_UpdAcr,             //12
        cGc_AduLoop,            //13
        cGc_RelBlk,             //14
        cGc_Loop,               //15
        cGc_ProcP2l,            //16
        cGc_serviceLoop,
        #else
        cGc_Idle,               // 0
        cGc_McodDelete,         // 1
        cGc_McodIssert,         // 2
        cGc_McodCheck,          // 3
        cGc_McodWait,           // 4
        #if (ACR_TAA_ACCESS_ROOT == TRUE)
        cGc_AccessRoot,
        #endif
        cGc_ProcL2pIssue,       // 5
        cGc_IpccWait,           // 6
        cGc_InsertCopyDone,     // 7
        cGc_InsertStart,        // 8
        cGc_InsertMcodS,        // 9
        cGc_InsertMcodE,        //10
        cGc_InsertLoopDone,     //11
        cGc_InsertLoopDone_1,   //12
        cGc_InsertLoopDone_2,   //13
        cGc_InsertAllDone,      //14
        cGc_ProcL2pIssue_1,     //15
        cGc_ProcL2pIssue_2,     //16
        cGc_ProcL2pIssue_3,     //17
        cGc_ProcL2pIssue_4,     //18
        cGc_ProcL2pIssue_5,     //19
        cGc_ProcL2pIssue_6,     //20
        #endif
        cGc_GcCounterMax,
    };
    extern uint32_t gGcCounterTemp;
    extern uint32_t gGcCounterServiceTemp;
    extern uint32_t gGcCounter[cGc_GcCounterMax];
    #define GC_PERF_GLOBAL_VARIABLE          \
        uint32_t gGcCounterTemp;                 \
        uint32_t gGcCounterServiceTemp;          \
        uint32_t gGcCounter[cGc_GcCounterMax];

    #define BEGIN_GC_PERF_COUNTER()          gGcCounterTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_GC_PERF_COUNTER(X)         gGcCounter[X]  = HalCpu_ReadPerformanceCounter() - gGcCounterTemp;
    #define BEGIN_GC_PERF_COUNTER_MAIN()     gGcCounterServiceTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_GC_PERF_COUNTER_MAIN()     gGcCounter[cGc_serviceLoop] = HalCpu_ReadPerformanceCounter() - gGcCounterServiceTemp;
    #define DUMP_GC_PERF_COUNTER()           \
    {                                          \
        uint32_t dumpCounterIdx;               \
        D_PRINTF("GC   Perf Counter[%d]\n", cGc_GcCounterMax); \
        for(dumpCounterIdx = 0; dumpCounterIdx < cGc_GcCounterMax; dumpCounterIdx++) \
        {                                      \
            D_PRINTF("[%2d] %dns\n", dumpCounterIdx, gGcCounter[dumpCounterIdx]); \
        } \
    }
    #define CLR_GC_PERF_COUNTER() MEM_CLR(&gGcCounter[0], (sizeof(uint32_t) * cGc_GcCounterMax))
#else
    #define GC_PERF_GLOBAL_VARIABLE
    #define BEGIN_GC_PERF_COUNTER()
    #define STAGE_GC_PERF_COUNTER(X)
    #define BEGIN_GC_PERF_COUNTER_MAIN()
    #define STAGE_GC_PERF_COUNTER_MAIN()
    #define DUMP_GC_PERF_COUNTER()
    #define CLR_GC_PERF_COUNTER()
#endif


/*------------- GC One TimeInit -------------------------*/
/*------------- GC Initial Level ------------------------*/
enum
{
    GC_INIT_ALL                         = 0,
    GC_INIT_BOOT                           ,
    GC_INIT_BASIC                          ,
    GC_INIT_OTF
};

/*------------- GC OTF Backup Item ----------------------*/
enum
{
    // DTCM Section
    GC_OTF_ITEM_MISC                    = 0,
    GC_OTF_ITEM_PP_BUF                     ,
    GC_OTF_ITEM_INFO                       ,

    // End
    GC_OTF_ITEM_MAX
};

/*------------- GC OTF Backup Direction --------------*/
enum
{
    GC_OTF_BACKUP                       = 0,
    GC_OTF_RESTORE
};

/*------------ GC Dump Level ------------ */
enum
{
    GC_DUMP_LEVEL_DEFAULT   = 0,
    GC_DUMP_LEVEL_PARTIAL   = 0x1,
    GC_DUMP_LEVEL_ALL       = 0xA,
};

/*------------- GC Dump Op ------------- */
enum
{
    GC_DUMP_DEFAULT                     = 0,
    GC_DUMP_HELP                        = GC_DUMP_DEFAULT,
    GC_DUMP_MSG                         = 0x1,
    GC_DUMP_ACR                         = 0x2,
    GC_DUMP_ACT_BMP                     = 0x3,
    GC_DUMP_PERF                        = 0x4,
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    GC_DUMP_BUF                         = (GC_DUMP_PERF + 1),
    GC_DUMP_P2L_STATUS,
    GC_DUMP_INF_RU,
    GC_DUMP_SHUTDOWN_STATUS,
    GC_DUMP_RW,
    GC_DUMP_STATISTIC,
    GC_FLUSH_TEST,
    GC_DUMP_WLL,
    GC_DUMP_END                         = (GC_DUMP_WLL + 1),
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    GC_DUMP_MCOD                        = (GC_DUMP_PERF + 1),
    GC_DUMP_END                         = (GC_DUMP_MCOD + 1),
#else
    GC_DUMP_END                         = GC_DUMP_PERF,
#endif
    GC_DUMP_NULL                        = GC_DUMP_END,
};

// -----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
// -----------------------------------------------------------------------------
// ------ BOOT GC State
enum
{
    BOOT_GC_START   = 0,                // 0
    BOOT_GC_END,                        // 1
};

// ------ GC Qos Type
typedef enum
{
    QOS_HOST_CHECK  = 0,                // 0
    QOS_GC_CHECK,                       // 1
    QOS_NULL_CHECK,                     // 2
    QOS_COUNT_RESET,                    // 3
    QOS_COUNT_CLR                       // 4
} tGC_QOS_TYPE;

// ------ GC Dummy flush Type
typedef enum
{
    GC_DUMMY_CHECK_WL   = 0,            // 0
    GC_DUMMY_FORCE_SINGLE_WL,           // 1
    GC_DUMMY_FORCE_MULTI_WL,            // 2
    GC_DUMMY_FORCE_RU                   // 3
} tGC_DUMMY_TYPE;

// ------ GC Read increase Type
typedef enum
{
    GC_R_INC_TAA_FRAG   = 0,            // 0
    GC_R_INC_P2L_READ,                  // 1
    GC_R_INC_AUX_READ                   // 2
} tGC_R_INC_TYPE;

// ------ GC Read decrease Type
typedef enum
{
    GC_R_DEC_TAA_FRAG   = 0,            // 0
    GC_R_DEC_TAA_COMPARE,               // 1
    GC_R_DEC_P2L,                       // 2
    GC_R_DEC_P2L_ERR,                   // 3
    GC_R_DEC_P2L_RST,                   // 4
    GC_R_DEC_DATA,                      // 5
    GC_R_DEC_DATA_ERR,                  // 6
    GC_R_DEC_SRC_RU,                    // 7
    GC_R_DEC_WAIT_P2L,                  // 8
    GC_R_DEC_AUX,                       // 9
    GC_R_DEC_AUX_ERR,                   //10
    GC_R_DEC_PLP                        //11
} tGC_R_DEC_TYPE;

// ------ GC Error State
enum
{
    GC_ERROR_NON    = 0,                // 0
    GC_ERROR_H,                         // 1
    GC_ERROR_ML,                        // 2
};

// ------ GC ShutDown State
enum
{
    GC_SHUTDOWN_MOVE_EXTRA_DATA = 0,    // 0
    GC_SHUTDOWN_FORCE_FLUSH,            // 1
    GC_SHUTDOWN_RU_HANDLE,              // 2
    GC_SHUTDOWN_DECIDE_WL,              // 3
    GC_SHUTDOWN_CLOSE_WL,               // 4
    GC_SHUTDOWN_WAIT_FIO,               // 5
    GC_SHUTDOWN_WAIT_INF,               // 6
    GC_SHUTDOWN_WAIT_ACR,               // 7
    GC_SHUTDOWN_UPD_SYS,                // 8
    GC_SHUTDOWN_COMPLETE                // 9
};

// ------ GC Work State enum
enum
{
    GC_ST_IDLE          = 0,            // 0.  Deciding when to start garbage collection
    GC_ST_SEL_SRC_RU,                   // 1.  Source ru selection
    GC_ST_FORCE_CLOSE_DEST_RU,          // 2.  Force close destination ru
    GC_ST_ALOC_INF_BUF,                 // 3.  Allocate gc in-flight read buffer
    GC_ST_ALOC_DEST_RU,                 // 4.  Destination ru allocation
    GC_ST_P2L_L2P,                      // 5.  Issue P2L/L2P access request to ftl
    GC_ST_CAL_WEIGHT,                   // 6.  Calculating host write weight values
    GC_ST_WAIT_FTL,                     // 7.  Wait ftl read p2l & l2p done
    GC_ST_R,                            // 8.  Start gc read
    GC_ST_ADU_COPY_LOOP,                // 9.  ADU copy loop
    GC_ST_REL_BLK,                      //10.  Release block directly
    GC_ST_WAIT_ACR_FINISH,              //11.  Wait acr all finish
    GC_ST_LOOP,                         //12.  End loop
    GC_ST_CNT,                          //13
};

enum
{
    GC_EMERGENCY_WAIT_XFER = 0,         // 0
    GC_EMERGENCY_WAIT_IPCC,             // 1
    GC_EMERGENCY_SNED_DATA_IPCC,        // 2
    GC_EMERGENCY_SNED_LUT_IPCC,         // 3
    GC_EMERGENCY_WAIT_WRITE_STOP,       // 4
    GC_EMERGENCY_START,                 // 5
    GC_EMERGENCY_WAIT_GC_FINISH,        // 6
    GC_EMERGENCY_FINISH,                // 7
};
typedef enum    //Align with ACR_UPD_STEP
{
    GC_MSG_POOL_FREE    = 0,            // 0
    GC_MSG_POOL_MCOD_DELETE,            // 1
    GC_MSG_POOL_MCOD_INSERT,            // 2
    GC_MSG_POOL_MCOD_CHECK,             // 3
    GC_MSG_POOL_MCOD_WAIT,              // 4
    #if (ACR_TAA_ACCESS_ROOT == TRUE)
    GC_MSG_POOL_ROOT_ACCESS,            // 5
    #endif
    GC_MSG_POOL_L2P_UPDATE_ISSUE,       // 6
    GC_MSG_POOL_WAIT_IPCC,              // 7
    GC_MSG_POOL_COUNT,                  // 8
} tGC_MSG_POOL;
COMPILE_ASSERT((ACR_UPD_CNT == GC_MSG_POOL_COUNT), "ACR_UPD_CNT != GC_MSG_POOL_COUNT");

typedef enum
{
    GC_IPCC_SYNC_ACR    = 0,            // 0
    GC_IPCC_UPD_L2P,                    // 1
    GC_IPCC_REL_BLK,                    // 2
    GC_IPCC_ENABLE_EMERGENCY,           // 3
    GC_IPCC_DISABLE_EMERGENCY,          // 4
} cGC_IPCC_MSG;

// ------ GC Activate Information
typedef struct
{
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    uint32_t    acrUpdCnt   :16;
    uint32_t    activate    : 1;
    uint32_t    sdDoneCnt   : 9;
    uint32_t    trigger     : 1;
    uint32_t    rsvd        : 5;
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    uint32_t    acrUpdCnt   :16;
    uint32_t    emergency   :16;
    #else
    uint32_t    acrUpdCnt   :16;
    uint32_t    rsvd        :16;
    #endif
} GcActInfo_t;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
COMPILE_ASSERT((sizeof(GcActInfo_t) == 4), "Gc Activate Info size not match");
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
COMPILE_ASSERT((sizeof(GcActInfo_t) == 4), "Gc Activate Info size not match");
#endif

// Gc L2P Msg Template
typedef struct GcIpccMsg_t
{
    uint32_t op;
    union
    {
        uint32_t ipccMsg[3];

        struct
        {
            AcrOldPba*  pOldPbaAcr;
        } sync;

        struct
        {
            //dw 0
            uint32_t    updPu       : 8;
            uint32_t    destRu      :12;
            uint32_t    srcRu       :12;
            //dw 1
            uint32_t    updIdx      :16;
            #if (VPINFO_ENABLE == TRUE)
            VPINFO_t    newVpInfo;
            #else
            uint32_t    rsvd0       :16;
            #endif
            //dw 2
            uint32_t    updCnt      : 6;
            uint32_t    updWl       :10;
            uint32_t    acrIdx      :16;
        } upd;
    };
} GcIpccMsg_t;
COMPILE_ASSERT(sizeof(GcIpccMsg_t) == 16, "16B only for GC IPCC Msg");

// Gc PU/NS table
typedef struct
{
    uint16_t    destPu  :10;
    uint16_t    stream  : 6;
} GcPuNsInfo_t;
COMPILE_ASSERT(sizeof(GcPuNsInfo_t) == 2, "2B only for GC PU & NS Info");

typedef struct
{
    TimerTick_t   depStartTime;
    uint64_t        gcWritePageCnt;         // unit : page
    uint64_t        gcMarkUncCnt;           // unit : adu
    uint64_t        compactionReadErrorCnt; // unit : adu
    uint64_t        maskAduCnt;             // unit : adu
    uint64_t        patrolReadErrorCnt;     // unit : adu
    //uint64_t        rwReadCnt;              // unit : adu
    //uint64_t        rwReadUncCnt;           // unit : adu
    //uint64_t        rwLookUpUnmapCnt;       // unit : adu
    //uint64_t        rwLookUpUncCnt;         // unit : adu
    uint32_t        rsCorrectionReqCnt;     // unit : adu
    uint32_t        rsCorrectionFailCnt;    // unit : adu
    uint32_t        programFailAduCnt;      // unit : adu
    uint32_t        refreshedSectors;       // unit : adu
    uint32_t      depNum;
    uint32_t      depMaxTime;
    uint32_t      depTest;
    uint32_t      rsvd;
} GcStatistic_t;
COMPILE_ASSERT((sizeof(GcStatistic_t) == 80), "80B only for GcStatisticInfo_t");

#if (GC_PERF_MONITOR)
typedef struct
{
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    uint32_t qosGcByPassCnt;
    uint32_t qosHostByPassCnt;
    uint32_t triggerCnt : 3;
    uint32_t noTaaCnt   : 29;
    // p2l sort
    uint32_t noTaaBuf;
    uint32_t noAcrJob;
    uint32_t noFio;
    // gc read
    uint32_t noGCBufCnt;
    uint32_t noAcrCnt;
    uint32_t noP2lJob;
    uint32_t orderFlush;
    uint32_t noRaidReq;
    uint32_t flushPendCnt;
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    uint32_t noFastBmp;
    uint32_t noMcodSqCnt;
    uint32_t noMcodIdxCnt;
    uint32_t noTaaListCnt;
    uint32_t noTaaCnt;
    uint32_t noLogCnt;
    #endif
} GcPerfMonitor_t;
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
// ------ Boot GC State Information
typedef struct
{
    union
    {
        uint32_t bootInfo[2];
        struct
        {
            uint32_t timeStamp;
            uint32_t initState  : 8;
            uint32_t rsvd       :24;
        };
    };
} GcBootInfo_t;
COMPILE_ASSERT((sizeof(GcBootInfo_t) == 8), "8B only for Boot Gc Info");

// ------ GC Qos Information
typedef struct
{
    uint32_t hostCnt;
    uint32_t gcCnt;
    uint32_t hostThresholdCnt;
    uint32_t gcThresholdCnt;
    uint32_t errorCase          :2;//0 : no error, 1 : error0, 2: error1
    uint32_t critical           :1;
    uint32_t waitSetQos         :1;
    uint32_t ruNotEnough        :1;
    uint32_t gcByPass           :1;
    uint32_t wearLeveling       :1;
    uint32_t forceCloseDest     :1;
#if (SMALL_SIZE_TEST == ENABLE)
    uint32_t gcForceCnt         :12;
    uint32_t rsvd               :12;
#else
    uint32_t currChkRatio       :24;
#endif
    uint32_t validVac;
} GcQosInfo_t;
COMPILE_ASSERT((sizeof(GcQosInfo_t) == 24), "24B only for Gc Qos Info");

// ------ GC ShutDown Information
typedef struct
{
    union
    {
        uint32_t all32;

        struct
        {
            uint32_t step           : 4;
            uint32_t rsvd           :28;
        };

        struct
        {
            uint32_t doNotUse       : 4;
            uint32_t extraMoveAuCnt :24;
            uint32_t procDone       : 1;
            uint32_t calMoveAu      : 1;
            uint32_t rsvd           : 2;
        } shutdownGc;

        struct
        {
            uint32_t doNotUse       : 4;
            uint32_t goalWl         :12;
            uint32_t p2lWl          :12;
            uint32_t status         : 4;
        } padding;
    };
} GcShutDown_t;
COMPILE_ASSERT((sizeof(GcShutDown_t) == 4), "4B only for Gc ShutDown Info");

typedef struct
{
    uint8_t     msgFreeCnt  : 4;
    uint8_t     msgBmp      : 4;
} GcP2lMsgInfo_t;
COMPILE_ASSERT((sizeof(GcP2lMsgInfo_t) == 1), "1B only for GC P2L Msg Info");

// Gc force flush information
typedef struct
{
    uint8_t     nsId;
} GcForceFlush_t;
COMPILE_ASSERT((sizeof(GcForceFlush_t) == 1), "1B only for GC Force Flush Info");

// Gc In-fligt ru information
typedef struct
{
    uint8_t    bmp  :  4;
    uint8_t    cnt  :  4;
} GcInfMgr_t;
COMPILE_ASSERT(sizeof(GcInfMgr_t) == 1, "1B only for GC INF Mgr");

// Gc In-fligt ru read information
typedef struct
{
    uint32_t    readCnt;
    uint16_t    srcRu;
    uint16_t    srcDone  :1;
    uint16_t    parityPu :8;
    uint16_t    rsvd     :7;
} GcInfInfo_t;
COMPILE_ASSERT(sizeof(GcInfInfo_t) == 8, "8B only for GC INF Ru Info");

// Gc error information flow
typedef struct
{
    uint32_t    progFailDestRu  :12;
    uint32_t    waitParityFlush :1;
    uint32_t    progChkDone     :1;
    uint32_t    errorCmplt      :1;
    uint32_t    dumpWait        :1;
    uint32_t    byPass          :1;
    uint32_t    p2lRestore      :1;
    uint32_t    rsvd1           :14;
} GcErrorInfo_t;
COMPILE_ASSERT(sizeof(GcErrorInfo_t) == 4, "4B only for GC Error Info");

// ------ GC State Information
typedef struct
{
    union
    {
        #if (VPINFO_ENABLE == TRUE)
        uint32_t gcInfo[11];
        #else
        uint32_t gcInfo[9];
        #endif
        struct
        {
            //dw 0~5
            GcQosInfo_t     weight;

            //dw 6
            AcrP2lJob_t*    pP2lJob;

            //dw 7
            uint32_t        destRu          :12;
            uint32_t        srcRu           :12;
            uint32_t        stream          :5;
            uint32_t        forceStopGc     :1;
            uint32_t        patrolReadFail  :1;
            uint32_t        pickNewStream   :1;

            //dw 8
            uint32_t        servCnt         :11;
            uint32_t        destPu          :9;
            uint32_t        fsm             :4;
            uint32_t        srcAllInValid   :1;
            uint32_t        selDestPu       :1;
            uint32_t        progError       :1;
            uint32_t        srcDone         :1;
            uint32_t        waitTaa         :1;
            uint32_t        shutdownGc      :1;
            uint32_t        goOn            :1;

            // Don't change the order of the following members -------

            //dw 9~10
            #if (VPINFO_ENABLE == TRUE)
            VPINFO_t*       pSrcVpInfo;
            VPINFO_t*       pDestVpInfo;
            #endif
        };
    };
} GcStateInfo_t;
#if (VPINFO_ENABLE == TRUE)
COMPILE_ASSERT((sizeof(GcStateInfo_t) == 44), "44B only for GC State Info");
#else
COMPILE_ASSERT((sizeof(GcStateInfo_t) == 36), "36B only for GC State Info");
#endif

// Gc emergency flow
typedef struct
{
    uint32_t    sendIpcc[3];
    uint32_t    step    : 16;
    uint32_t    record  : 16;
    uint32_t    check;
} GcEmergency_t;
COMPILE_ASSERT(sizeof(GcEmergency_t) == 20, "20B only for GC Emergency Info");

#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
// Gc L2P Msg Template
typedef struct _GcL2pMsg_t
{
    struct _GcL2pMsg_t* next;
    struct _GcL2pMsg_t* prev;

    union
    {
        uint32_t param[16];
        struct
        {
            //dw 0
            uint32_t    updPu       : 8;
            uint32_t    destRu      :12;
            uint32_t    srcRu       :12;
            //dw 1
            uint32_t    nextUpdIdx  :16;
            #if (VPINFO_ENABLE == TRUE)
            VPINFO_t    updVpInfo;
            #else
            uint16_t    rsvd;
            #endif
            //dw 2
            uint32_t    currUpdCnt  : 6;
            uint32_t    updWl       :10;
            uint32_t    acrIdx      :16;
            //dw 3
            uint32_t    updDoneCnt  : 6;
            uint32_t    updIssue    : 1;
            uint32_t    updDone     : 1;
            uint32_t    acrCopy     : 1;
            uint32_t    dummyDecVac : 1;
            uint32_t    rootFinish  : 1;
            uint32_t    rootBufIdx  : 8;
            uint32_t    fastOldAcr  : 8;
            uint32_t    rsvd0       : 5;
            //dw 4
            uint32_t    updAuBmp;
            //dw 5
            uint32_t    issueIdxBmp;
            //dw 6
            uint32_t    checkAuBmp;
            //dw 7
            uint32_t    mcodIssueCnt: 6;
            uint32_t    mcodDummyCnt: 6;
            uint32_t    mcodDoneCnt : 6;
            uint32_t    mcodDelCnt  : 6;
            uint32_t    step        : 8;

            //dw 8~15
            uint8_t     mcodIdx[FTL_TAA_MAX_XFER_COUNT];
            #if (GC_LUT_PERF_MONITOR)
            TimerTick_t startTick;
            TimerTick_t tick;
            uint32_t    time[8];
            #endif
        };
    };
} GcL2pMsg_t;
#if (GC_LUT_PERF_MONITOR)
COMPILE_ASSERT(sizeof(GcL2pMsg_t) == 120, "120B only for GC L2P Msg");
#else
COMPILE_ASSERT(sizeof(GcL2pMsg_t) == 72, "72B only for GC L2P Msg");
#endif

typedef struct
{
    GcL2pMsg_t* head[GC_MSG_POOL_COUNT];
    GcL2pMsg_t* tail[GC_MSG_POOL_COUNT];
    uint32_t    msgCnt[GC_MSG_POOL_COUNT];
} GcL2pMsgInfo_t;
#endif

typedef struct
{
    uint32_t wllCnt;
    uint32_t totEcCnt;
    uint32_t minEcCnt : 16;
    uint32_t maxEcCnt : 16;
    uint32_t avgEcCnt : 16;
    uint32_t rsvd     : 16;
} GcWearLevelingSmartInfo_t; // 16B

typedef struct
{
    uint32_t    srcRu;
    uint32_t    validPuCnt;
    uint32_t    hostThCnt;
    uint32_t    gcThCnt;
    uint32_t    overTh;
    uint32_t    ratioIncCnt;
    uint32_t    errorCase;      //0 : no error, 1 : error0, 2: error1
    uint32_t    gcRatio     : 16;
    uint32_t    stream      : 16;
} TraceLogGcInfo_t;

typedef struct
{
    uint32_t    srcRu;
    uint32_t    destPool;
    uint32_t    srcPool;
} TraceLogGcAduLoopInfo_t;

typedef struct
{
    uint32_t    srcRu;
    uint32_t    vac;
} TraceLogGcWffInfo_t;

typedef struct
{
    uint32_t dw[10];
} TraceLogGcCommonInfo_t;
// ----------------------------------------------------------------------------
//  Exported variable reference
// ----------------------------------------------------------------------------
extern GcActInfo_t      gGcActInfo;
#if (GC_PERF_MONITOR)
extern GcPerfMonitor_t  gGcPerfMon;
#endif
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern GcStateInfo_t    gGcStateInfo;
extern GcErrorInfo_t    gGcErrorInfo;
extern GcShutDown_t     gGcShutInfo;
extern GcInfInfo_t*     gGcInfInfo;
extern GcInfMgr_t       gGcInfMgr;
extern uint32_t         gGcProgFailDummy;
extern GcStatistic_t    gGcStatistic;
extern GcBootInfo_t     gGcBootInfo;
extern uint16_t         gGcNextPu;
extern uint16_t         gGcThres;
extern GcEmergency_t    gGcEmergencyInfo;
#if (TEST_GCW_FAIL_AT_SHUTDOWN)
extern uint16_t         gGcForceFailPu;
#endif
#if (PLP_SERVICE_TEST)
extern uint16_t         gGcSporRelBufIdx;
#endif
#if (VPINFO_ENABLE == TRUE)
extern VPINFO_t*        gGcSrcVpInfo;
#endif
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern GcStatistic_t*   gGcStatistic;
extern GcL2pMsgInfo_t   gGcL2pMsgInfo;
extern GcL2pMsg_t*      gGcL2pMsg;
extern uint8_t*         gGcMsgProcCnt;
extern uint16_t         gAcrMaxCnt;
#endif
extern GcWearLevelingSmartInfo_t gGcWllSmartInfo;
extern uint32_t gGcSmartCnt;

// ----------------------------------------------------------------------------
//  Exported function reference
// ----------------------------------------------------------------------------
                    void            GC_OneTimeInit(InitBootMode_t initMode);
                    void            GC_GlobalVarAlloc(void);
                    void            GC_GlobalVarInit(uint16_t level);
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    void            GC_StateInfoInit(uint32_t initial);
                    void            GC_InfMgrInit(uint32_t initial);
                    void            GC_WlInit(void);
                    void            GC_BootInit(void);
                    uint64_t        GC_CheckStreamVac(const uint16_t stream, uint32_t* destSrcRu);
                    uint16_t        GC_GetSrcRu(uint8_t* stream);
ATTR_ALWAYS_INLINE  bool            GC_CheckQos(const tGC_QOS_TYPE type);
ATTR_ALWAYS_INLINE  void            GC_AddQosCnt(const tGC_QOS_TYPE type, const uint32_t count);
ATTR_ALWAYS_INLINE  GcInfInfo_t*    GC_FastChkInfBuf(const uint16_t srcRu);
ATTR_ALWAYS_INLINE  uint32_t        GC_ChkReadCount( const uint16_t srcRu);
ATTR_ALWAYS_INLINE  void            GC_IncReadCount(const uint16_t srcRu, const uint32_t count, tGC_R_INC_TYPE type);
ATTR_ALWAYS_INLINE  void            GC_DecReadCount(const uint16_t srcRu, const uint32_t count, tGC_R_DEC_TYPE type);
ATTR_ALWAYS_INLINE  bool            GC_CheckReadSeq(const FtlFragPba4B_t oldPba1, const FtlFragPba4B_t oldPba2, const uint8_t upWl1, const uint8_t upWl2, uint32_t* seqCnt);
                    uint16_t        GC_ChkGapCnt(const uint16_t forceCnt, const uint16_t avaCnt);
                    bool            GC_ProcReadReq(AcrP2lJob_t* pAcrJob);
                    void            GC_ProcWriteReq(FioReq_t* pReq);
ATTR_ALWAYS_INLINE  void            GC_ProcReadCmplt(FioReq_t* pReq);
                    void            GC_ProcWriteCmplt(FioReq_t* pReq);
                    void            GC_ProcReadError(FioReq_t* pReq);
                    void            GC_ProcWriteError(FioReq_t* pReq);
                    void            GC_ProcPuProgError(const uint16_t progRu, const uint16_t acrIdx, const bool destRuMatch);
                    void            GC_ProcL2pUpdIssue(void);
                    void            GC_ProcL2pUpdDone(void);
                    bool            GC_CheckWearLeveling(void);
                    bool            GC_ProcShutDownOrProgError(const bool isShutDown, const bool type);
ATTR_ALWAYS_INLINE  void            GC_Main(void);
                    void            GC_SrcRuDestCheck(const uint8_t stream , const uint16_t srcRu);
                    bool            GC_ProcEmergency(void);
                    void            GC_DivideSruInfo(const GcStateInfo_t* pGcStateInfo, bool destRu, const uint8_t stream);

#if (PLP_SERVICE_TEST)
                    void            GC_PlpCheckWFailPool(void);
                    void            GC_PlpFillInfo(void);
                    void            GC_PlpSetGcLastBufIdx(void);
                    void            GC_SporAbandonWaitAcrUpd(void);
                    void            GC_ProcSporShutDown(void);
                    void            GC_ClrP2lAcrJob(void);
#endif
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
ATTR_ALWAYS_INLINE  void            GC_ProcUpdReq(void);
ATTR_ALWAYS_INLINE  GcL2pMsg_t*     GC_L2pMsgPopHead(const tGC_MSG_POOL pool);
ATTR_ALWAYS_INLINE  void            GC_L2pMsgPop(const tGC_MSG_POOL pool, GcL2pMsg_t* pGcMsg);
ATTR_ALWAYS_INLINE  void            GC_L2pMsgPushTail(const tGC_MSG_POOL pool, GcL2pMsg_t* pMsg);
ATTR_ALWAYS_INLINE  void            GC_L2pMsgPopPush(const tGC_MSG_POOL srcPool, const tGC_MSG_POOL destPool, GcL2pMsg_t* pMsg);
                    void            ACR_WaitSendIpcc(GcL2pMsg_t* pGcMsg);
#endif
                    void            GC_SetPuNsTable(void);
ATTR_ALWAYS_INLINE  void*           GC_GetMsg(void);
                    void            GC_DumpInfo(uint32_t op, uint32_t pu, uint32_t checkIdx, uint32_t dumpLevel);

