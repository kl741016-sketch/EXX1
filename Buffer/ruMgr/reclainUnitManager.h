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
#include "BuildPkg.h"
#include "Debug.h"
#include "BufMgr.h"
#include "SysInfoTypes.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define MAX_DIE_NUM                     (gNfInfo.numDie)
#define SRU_PU_ID                       (gNfInfo.numDie)
#define MAX_PU_GROUP                    (gNfInfo.numDie >> 5)
#define MAX_NPU_NUM                     (1)
#define MAX_PLACEMENT_ID_CNT            (MAX_NPU_NUM * MAX_STREAM_NUM)
#define MAX_TOTAL_PU_NUM                (MAX_NPU_NUM + MAX_DIE_NUM)
#define MAX_PL_PER_RU                   (gNfInfo.numPlane)
#define MAX_AU_CNT_PER_RU               (MAX_PL_PER_RU * gNfInfo.numFrag * gNfInfo.numPage)
#if (VPINFO_ENABLE == TRUE)
#define MAX_AU_CNT_PER_WL               (MAX_PL_PER_RU * gNfInfo.numFrag * gNfInfo.numProgUnit)
#else
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MAX_AU_CNT_PER_WL               (48)
#else
#define MAX_AU_CNT_PER_WL               (24)
#endif
#endif

#if (VPINFO_ENABLE == TRUE)
#define MIN_PL_CNT                      (gNfInfo.numPlane - 1)
#define MIN_FULL_PL_RU_CNT_PER_SRU      (2)
#else
#define MIN_PL_CNT                      (gNfInfo.numPlane)
#define MIN_FULL_PL_RU_CNT_PER_SRU      (0)
#endif

#if (_RAW_SIZE_13_OP_ == ENABLE)
#define RAW_SIZE_OP_RATIO               (13)
#define MIN_AVA_PU_RATIO                (90)
#else
#define MIN_AVA_PU_RATIO                (90)
#endif
#define MIN_AVA_PU_CNT                  (gNfInfo.numDie * MIN_AVA_PU_RATIO / 100)
#define MAX_ESN                         (0xFFFFFF)
#define NODE_OFFSET                     ((MAX_DIE_NUM * gNfInfo.numBlockLogical) * sizeof(ruMgrPuRuNode_t))
#define MAX_RU_SLC_PER_PU               (SI_SLC_RU_PER_PU)
#define MAX_RU_CNT_PER_PU               (gNfInfo.numBlockLogical)
#define MAX_RU_ALOC_PER_PU              (gNfInfo.numBlockLogical - MAX_RU_SLC_PER_PU)
#define MAX_ERASE_DONE_CNT              (3)
#define HOST_BLK_CNT                    ((uint32_t)(smHostCapSize / (gNfInfo.numPage * gNfInfo.numFrag * 4 * KBYTE)))
#define READ_ONLY_MODE_THRESHOLD        (HOST_BLK_CNT * 104 / 100)
#define INIT_GOOD_RU_CNT                (smNmInitGoodRuCnt)
#define CURR_OP_GOOD_RU_CNT             (smCurrOpGoodRuCnt)
#define CURR_BAD_RU_CNT                 (INIT_GOOD_RU_CNT - CURR_OP_GOOD_RU_CNT)
#define DEVICE_AVAILABLE_SPARE          ((CURR_OP_GOOD_RU_CNT <= READ_ONLY_MODE_THRESHOLD)? 0 : (100 * (CURR_OP_GOOD_RU_CNT - READ_ONLY_MODE_THRESHOLD) / (INIT_GOOD_RU_CNT - READ_ONLY_MODE_THRESHOLD)))
#define ADMIN_MODE_THRESHOLD            (smHostCapSize * 103 / 100)
#define CURR_PLMT_PU_ID                 (0)

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
//-----------------------------------------------------------------------------
#define SEF_BAD_BLOCK_MODE              (SEF_BAD_BLOCK_MODE_PACKED)
#define MIN_PL_PER_RU                   (2)
#define PL_OF_RU_SIZE_BYTE              ((MAX_DIE_NUM * MAX_RU_CNT_PER_PU * MAX_PL_PER_RU / 8) + 1)
#define RU_POOL_MULTIPLE_NUM            (1)
#define INVALID_RU                      (gNfInfo.numBlockLogical)
#define DEFECT_RU_TAG                   (0xAADD)
#define PU_RU_2_BLKOFST(pu,ru,pl)       (ru * MAX_DIE_NUM * MAX_PL_PER_RU + pu * MAX_PL_PER_RU + pl)
#endif

// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define SRU_NODE(RU)                    (&gSRuNodeBuff[RU])
#define SRU_NODE_TCG(RU)                (SRU_NODE(RU)->tcgBlock)
#define SRU_NODE_STRM(RU)               (SRU_NODE(RU)->stream)
#define SRU_NODE_PREV(RU)               (SRU_NODE(RU)->prevRu)
#define SRU_NODE_NEXT(RU)               (SRU_NODE(RU)->nextRu)
#define SRU_NODE_ST(RU)                 (SRU_NODE(RU)->state)
#define SRU_NODE_EC(RU)                 (SRU_NODE(RU)->eraseCnt)
#define SRU_NODE_ESN(RU)                (SRU_NODE(RU)->eraseSN)
#define SRU_NODE_ERR_ST(RU)             (SRU_NODE(RU)->errState)
#define SRU_NODE_WEAR_LEVELING(RU)      (SRU_NODE(RU)->wearLeveling)
#define SRU_NODE_VALID_PU_CNT(RU)       (SRU_NODE(RU)->validPuCnt)
#define SRU_NODE_PROG_ERROR(RU)         (SRU_NODE(RU)->progError)
#define SRU_NODE_TAG(RU)                (SRU_NODE(RU)->relPlpSD)
#define SRU_NODE_BAD(RU)                (SRU_NODE(RU)->bad)
#define SRU_NODE_AUXFAIL(RU)            (SRU_NODE(RU)->auxReadFail)
#define SRU_NODE_DONE(RU)               (SRU_NODE(RU)->done)
#define SRU_NODE_AFTER_FORMAT(RU)       (SRU_NODE(RU)->afterFormat)
// ----------------------------------------------------------------------------
#define NODE_IDX(PU,RU)                 (((PU * MAX_RU_CNT_PER_PU) + RU))
#define PU_RU_NODE(PU,RU)               (&gRuNode[NODE_IDX(PU,RU)])
#define PU_RU_NODE_ST(PU,RU)            (PU_RU_NODE(PU,RU)->state)
#define PU_RU_NODE_V_PLINFO(PU,RU)      (PU_RU_NODE(PU,RU)->all8[1])
#define PU_RU_NODE_V_PLCNT(PU,RU)       (PU_RU_NODE(PU,RU)->validPlCnt)
#define PU_RU_NODE_V_PLBMP(PU,RU)       (PU_RU_NODE(PU,RU)->validPlBmp)
#define PU_RU_NODE_PROG_ERROR(PU,RU)    (PU_RU_NODE(PU,RU)->progError)
#define PU_RU_NODE_BAD(PU,RU)           (PU_RU_NODE(PU,RU)->bad)
#if (VPINFO_ENABLE == TRUE)
#define PU_RU_NODE_FAIL_PLBMP(PU,RU)    (PU_RU_NODE(PU,RU)->failPlBmp)
#else
#define PU_RU_NODE_FAIL_PLBMP(PU,RU)    (0)
#endif
// ----------------------------------------------------------------------------
#define SRU_VAC(SRU)                    (gSRUVac[SRU])
#define PU_AVAILABLE_RU_CNT()           ((PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE)) + (PU_POOL_CNT(SRU_PU_ID, RU_STATE_ERASE_DONE)) + (PU_POOL_CNT(SRU_PU_ID, RU_STATE_WFR)))
#define GC_THRESHOLD_MID()              (MAX_DIE_NUM * (gNfInfo.numFrag * gNfInfo.numPlane * gNfInfo.numPage) * GC_CAND_OP_MID / 100)
#define GC_THRESHOLD_LOW()              (MAX_DIE_NUM * (gNfInfo.numFrag * gNfInfo.numPlane * gNfInfo.numPage) * GC_CAND_OP_LOW / 100)
#define PUSH_TO_GC_CADI_MID(VAC,ST)     ((VAC <= GC_THRESHOLD_MID()) && (ST < (RU_STATE_GC_CANDIDATE_MID)) && (ST >= RU_STATE_CLOSE))
#define PUSH_TO_GC_CADI_LOW(VAC,ST)     ((VAC <= GC_THRESHOLD_LOW()) && (ST < (RU_STATE_GC_CANDIDATE_LOW)) && (ST >= RU_STATE_CLOSE))

enum
{
    RU_STATE_FREE             = 0,                                                  // 00
    RU_STATE_ERASE_DONE,                                                            // 01
    RU_STATE_OPEN,                                                                  // 02 - 05 (HOST 3 + GC 1)
    RU_STATE_CLOSE            = (RU_STATE_OPEN  + MAX_STREAM_NUM),                  // 06 - 08
    RU_STATE_GC_CANDIDATE_MID = (RU_STATE_CLOSE + NORMAL_STREAM_COUNT),             // 09 - 11
    RU_STATE_GC_CANDIDATE_LOW = (RU_STATE_GC_CANDIDATE_MID + NORMAL_STREAM_COUNT),  // 12 - 14
    RU_STATE_GC               = (RU_STATE_GC_CANDIDATE_LOW + NORMAL_STREAM_COUNT),  // 15
    RU_STATE_WFR,                                                                   // 16
    RU_STATE_WFF,                                                                   // 17
    RU_STATE_ERROR_HIGH,                                                            // 18
    RU_STATE_ERROR_MIDDLELOW,                                                       // 19
    RU_STATE_WFAIL,                                                                 // 20
    RU_STATE_LEAK,                                                                  // 21
    RU_STATE_DEFECT,                                                                // 22
    RU_STATE_TCGFMT,                                                                // 23
    RU_STATE_MAX,                                                                   // 24
};

//! @brief: Sort rule
enum
{
    RU_SORT_TAIL = 0,
    RU_SORT_HEAD,
    RU_SORT_EC,
    RU_SORT_MAX,
};

//! @brief: RU Dump Info Type
enum
{
    cRuDumpSruByPool = 0,   // 0
    cRuDumpRuByPool,
    cSRuBitMap,
    #if (VPINFO_ENABLE == TRUE)
    cSRuFullPlaneCnt,
    #endif
    cRuDumpInfoMax          // 4
};

//! @brief: RU Dump Level
enum
{
    cRuDumpLevelOne = 0,
    cRuDumpLevelPartial,
    cRuDumpLevelAll = 0xA,
    cRuDumpMax
};

//! @brief: RU Dump Level
enum
{
    cHostErase,
    cGcErase,
    cMaxErase
};

//! @brief: RUMI Sort Cnt
enum
{
    cRuSortCnt0 = 0,            // Use for NM MAX_PU
    cRuSortCnt1,
    cRuSortCnt2,
    cRuSortCnt3,
    cRuSortCnt4,
    cRuSortCnt
};

#if (TCG_ENABLE)
//! @brief: TCG Data on SRU
enum
{
    cRuTcgIdle = 0,
    cRuTcgProcessing,
    cRuTcgComplete,
    cRuTcgMsgMax
};

//! @brief: TCG Data on SRU
enum
{
    cRuTcgUnused = 0,
    cRuTcgInuse,
    cRuTcgMax
};
#endif

    #define PU_POOL_HEAD(PU,POOL)           (gPuMgr[PU].ruListInfo[POOL].head)
    #define PU_POOL_TAIL(PU,POOL)           (gPuMgr[PU].ruListInfo[POOL].tail)
    #define PU_POOL_CNT(PU,POOL)            (gPuMgr[PU].ruListInfo[POOL].ruCnt)
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #define PU_RU_2_BYTEOFST(PU,RU)         ((PU * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU + RU * SI_MAX_PL_PER_RU) >> 3)
    #define PU_RU_2_BITOFST(RU,PL)          ((RU * SI_MAX_PL_PER_RU + PL) & 0x7)
    #define RuMgrPrintf(F,args...)          D_PRINTF("[RUMI]"F, ##args)
    #define CLR_PU_RU_PL_BMP(puId,ruId,pl)  (BIT_CLR(gRuPlBM[PU_RU_2_BYTEOFST(puId,ruId)], BIT(PU_RU_2_BITOFST(ruId,pl))))
    #define SET_PU_RU_PL_BMP(puId,ruId,pl)  (BIT_SET(gRuPlBM[PU_RU_2_BYTEOFST(puId,ruId)], BIT(PU_RU_2_BITOFST(ruId,pl))))

    #define GET_PU_RU_PL_VBMP(puId,ruId)    ((gRuPlBM[PU_RU_2_BYTEOFST(puId,ruId)] >> (PU_RU_2_BITOFST(ruId,0))) & (BIT(gNfInfo.numPlane)-1))
    #define CHK_RU_PL_VALID(puId,ruId,pl)   (gRuPlBM[PU_RU_2_BYTEOFST(puId,ruId)] & BIT(PU_RU_2_BITOFST(ruId,pl)))
#endif
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//! @brief: RU List Info
typedef struct
{
    uint16_t head;
    uint16_t tail;
    uint16_t ruCnt;
} reclaimUnitListInfo_t;
COMPILE_ASSERT(sizeof(reclaimUnitListInfo_t) == 6, "reclaimUnitListInfo_t must be 6 bytes");

// --------------------------------------------------------------------------------------
#if (VPINFO_ENABLE)
typedef union
{
    uint8_t all8[4];
    struct
    {
        uint32_t     state       : 5;
        uint32_t     bad         : 1;
        uint32_t     progError   : 1;
        uint32_t     rsvd        : 1;
        uint32_t     validPlCnt  : 4;
        uint32_t     validPlBmp  : 4;    // Vac 0 RU at PLP or SD (Not send to Data yet)
        uint32_t     failPlBmp   : 4;
        uint32_t     rsvd0       : 12;
    };
} ruMgrPuRuNode_t;
COMPILE_ASSERT(sizeof(ruMgrPuRuNode_t) == 4, "ruMgrPuRuNode_t must be 4 bytes");
#else
typedef union
{
    uint8_t all8[2];
    struct
    {
        uint16_t     state       : 5;
        uint16_t     bad         : 1;
        uint16_t     progError   : 1;
        uint16_t     rsvd        : 1;
        uint16_t     validPlCnt  : 4;
        uint16_t     validPlBmp  : 4;    // Vac 0 RU at PLP or SD (Not send to Data yet)
    };
} ruMgrPuRuNode_t;
COMPILE_ASSERT(sizeof(ruMgrPuRuNode_t) == 2, "ruMgrPuRuNode_t must be 2 bytes");
#endif

typedef union
{
    uint32_t all32[3];
    struct
    {
        // ------------ DW0 ------------ //
        uint32_t     eraseSN     :24;    // ESN of Virtual Device when Erase was performed
        uint32_t     done        : 1;    // Data
        uint32_t     auxReadFail : 1;
        uint32_t     bad         : 1;
        uint32_t     afterFormat : 1;
        uint32_t     errState    : 2;    // Error State, 0 : npd high, 1 : npd middle/low
        uint32_t     wearLeveling: 1;
        uint32_t     progError   : 1;
        // ------------ DW1 ------------ //
        uint32_t     eraseCnt    :14;    // Non-volatile metadata that retains Super Block Erase Count
        uint32_t     tcgBlock    : 1;    // TCG Data On SRU
        uint32_t     stream      : 2;    // Stream ID
        uint32_t     state       : 5;
        uint32_t     validPuCnt  : 9;
        uint32_t     relPlpSD    : 1;    // Vac 0 RU at PLP or SD (Not send to Data yet)
        // ------------ DW2 ------------ // Mode switch need to clear this DW when this ru was gc source ru
        uint32_t     prevRu      :16;
        uint32_t     nextRu      :16;
    };
} ruMgrSruNode_t;
COMPILE_ASSERT(sizeof(ruMgrSruNode_t) == 12, "ruMgrSruNode_t must be 12 bytes");
// --------------------------------------------------------------------------------------

//! @brief: PU Info
typedef struct
{
    reclaimUnitListInfo_t  ruListInfo[RU_STATE_MAX];    // 24 * 6
} parallelUintMgr_t;
COMPILE_ASSERT(sizeof(parallelUintMgr_t) == 144, "parallelUintMgr_t must be 144 bytes");

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
    //! @brief: Erase Info
    typedef struct
    {
        uint8_t issueBmp[16];
        uint8_t doneBmp[16];
        uint8_t eraseAllDone    :1;
        uint8_t eraseEvent      :7;
        uint8_t eraseEventPu[16];
    } eraseInfo_t;
    COMPILE_ASSERT(sizeof(eraseInfo_t) == 49, "eraseInfo_t must be 49 bytes");
    #elif (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
    //! @brief: Erase Info
    typedef struct
    {
        uint8_t issueBmp[32];
        uint8_t doneBmp[32];
        uint8_t eraseAllDone    :1;
        uint8_t eraseEvent      :7;
        uint8_t eraseEventPu[32];
    } eraseInfo_t;
    COMPILE_ASSERT(sizeof(eraseInfo_t) == 97, "eraseInfo_t must be 97 bytes");
    #endif

    //! @brief: RU Allc sts
    typedef enum
    {
        cRuAllocNoErr = 0,
        cRuAllocNoFreeBlk,
    }ruMgrAlocSts_t;

    typedef union
    {
        uint8_t all[WARM_BOOT_STS_SIZE_RUMI];
    } WarmBootBackUpRuMi_t;
    COMPILE_ASSERT(sizeof(WarmBootBackUpRuMi_t) == WARM_BOOT_STS_SIZE_RUMI, "Check PlmCtrl of structure!");

    typedef struct
    {
        uint16_t* pRuCnt;       //Good Ru count per pu
        uint32_t  minCnt : 16;
        uint32_t  rsvd   : 16;
    } capacityMgr_t;
    COMPILE_ASSERT(sizeof(capacityMgr_t) == 8, "eraseInfo_t must be 8 bytes");

    extern capacityMgr_t       gCapacityMgr;
#endif
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

extern uint8_t*            gRuPlBM;
extern ruMgrSruNode_t*     gSRuNodeBuff;
extern ruMgrPuRuNode_t*    gRuNode;
extern parallelUintMgr_t*  gPuMgr;
extern uint32_t*           gSRUVac;
extern uint32_t            gTotalEc;

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#if (VPINFO_ENABLE == TRUE)
extern uint16_t*           gSRUFullPlaneCnt;
#endif
extern NfInfo_t            gNfInfo;
#endif

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    void            RuManager_OneTimeInit(InitBootMode_t initMode);
    void            RU_MarkDefect(void);
    void            RU_SetRuPlBM(uint16_t puId, uint16_t ruId, uint8_t pl, uint16_t err);
    void            RU_PushList(uint16_t pool, uint16_t ru, uint32_t sortRule, uint8_t sortCnt);
    void            RU_PopList(uint16_t pool, uint16_t ru);
    void            RU_PopPushList(uint16_t pool, uint16_t ru, uint32_t sortRule);
    void            RU_MarkDefect(void);
    void            RU_DumpManager(uint32_t* param);
    void            RUInfoInit(void);
    void            RUListInit(uint32_t activateMode);
    uint64_t        RUListInit_ResizeOpNormal(uint64_t capSize);
    uint16_t        RU_PopHead(uint16_t pool);
    void            RU_StoreToStatic(WarmBootBackUpRuMi_t* ptr);
    void            RU_LoadFromStatic(WarmBootBackUpRuMi_t* ptr);
    void            RuManager_GlobalVarInit(InitBootMode_t initMode);
#endif
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
//#endif // SUPPORT_SEF_CORE
