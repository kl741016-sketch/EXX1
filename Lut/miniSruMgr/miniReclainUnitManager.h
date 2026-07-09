#pragma once
// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
/*
    This computer program contains confidential and proprietary information,
    and may NOT be reproduced or transmitted, in whole or in part, in any form,
    or by any means electronic, mechanical, photo-optical, or otherwise, and
    may NOT be translated into another language without the express written
    permission from LITEON Corporation.
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================
//
//! @file
//! @brief recliamUnit Manager API header
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
//#include "reclainUnitManager.h"
#include "BuildPkg.h"
#include "Debug.h"
//#include "BufMgr.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
#define SEF_BAD_BLOCK_MODE          (SEF_BAD_BLOCK_MODE_PACKED)
#define MAX_DIE_NUM                 (gNfInfo.numDie)
#define MAX_PL_PER_RU               (gNfInfo.numPlane)
#define MIN_PL_PER_RU               (2)
#define MAX_RU_CNT_PER_PU           (gNfInfo.numBlockLogical)
#define FTL_RU_START                (SYSINFO_NAND_SBLK_COUNT)   // 4
#define FTL_RU_END                  (SI_SLC_RU_PER_PU)          //21
#define FTL_RU_TOTAL                (FTL_RU_END - FTL_RU_START) //17

#define MINISRU_GROUP               (4)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MINISRU_PER_DIE                                 (16)
#else
#define MINISRU_PER_DIE                                 (32)//(MAX_DIE_NUM / MINISRU_GROUP) // ==> (4T, 32/4=8), (8T, 64/4=16), (16T, 128/4=32)
#endif
#define MINISRU_ERASE_CNT           (2)
#define MINISRU_PRE_ERASE_CNT       (5)
#define MINISRU_MAX_ERASE_JOB       (8)


// #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED)
#define MINISRU_PER_PU             (MINISRU_PER_DIE - 1)
// #else
// #define MINISRU_PER_PU             (MINISRU_PER_DIE)
// #endif

// MiniSRU Raid Recovery
#define MINISRU_GET_FIRST_DIE(ErrDie)   ((ErrDie) & (~MINISRU_PER_PU))

#define SRU_PER_MINI_CNT            (MAX_DIE_NUM / MINISRU_PER_DIE) // 64 / 32 = 2
#define MINI_TOTAL_CNT              (SI_SLC_RU_PER_PU * SRU_PER_MINI_CNT)
#define MINIRU_TO_SRU(RU)           ((RU / SRU_PER_MINI_CNT) + FTL_RU_START)
#define MINIRU_TO_DIE(RU, DIE)      (((RU % SRU_PER_MINI_CNT) * MINISRU_PER_DIE) + DIE)
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
#define MINI_SRU_POOL_HEAD(POOL)    (gMiniSruMgr->ruListInfo[POOL].head)
#define MINI_SRU_POOL_TAIL(POOL)    (gMiniSruMgr->ruListInfo[POOL].tail)
#define MINI_SRU_POOL_CNT(POOL)     (gMiniSruMgr->ruListInfo[POOL].ruCnt)

#define MINI_SRU_NODE(RU)           (&gMiniSruMgr->pMiniSruNode[RU])
#define MINI_SRU_NODE_NEXT(RU)      (MINI_SRU_NODE(RU)->nextRu)
#define MINI_SRU_NODE_ST(RU)        (MINI_SRU_NODE(RU)->state)
#define MINI_SRU_NODE_EC(RU)        (MINI_SRU_NODE(RU)->eraseCnt)

//-------------LOG Rebuild Group------------
#define FTL_LOG_GROUP_CNT_BIT           (1)
#define FTL_LOG_GROUP_CNT               (1 << FTL_LOG_GROUP_CNT_BIT)
//-------------------------------------------

#define MINI_MASK                   (0x7FF)
//-------------------------------------------

//! @brief: RU Dump Info Type
enum
{
    cRuDumpRuList = 0,
    cRuDumpPuNode,
    cRuDumpByList,
    cSlcEraseCnt,
    cMiniDumpInfoMax
};

enum
{
    MINIRU_STATE_FREE = 0, // 0
    MINIRU_STATE_POR_RAID, // 1
    MINIRU_STATE_PLP,      // 2
    MINIRU_STATE_ERASE,    // 3
    MINIRU_STATE_POR,      // 4
    MINIRU_STATE_SS_LOG,   // 5
    MINIRU_STATE_SS_L2P      = MINIRU_STATE_SS_LOG + FTL_LOG_GROUP_CNT, //7
    MINIRU_STATE_LAST_LOG    = MINIRU_STATE_SS_L2P + FTL_LOG_GROUP_CNT, //9
    MINIRU_STATE_MAX,      // 10
};
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint32_t head   : 11;
    uint32_t tail   : 11;
    uint32_t ruCnt  : 10;
} miniSRUListInfo_t;
COMPILE_ASSERT(sizeof(miniSRUListInfo_t) == 4, "miniSRUListInfo_t must be 6 bytes");

typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t         eraseCnt  : 16;          // Non-volatile metadata that retains Super Block Erase Count
        uint32_t         nextRu    : 12;
        uint32_t         state     :  4;
    };
} miniSRUNode_t;
COMPILE_ASSERT(sizeof(miniSRUNode_t) == 4, "miniSRUNode_t must be 4 bytes");

//! @brief: PU Info
typedef struct
{
    miniSRUListInfo_t ruListInfo[MINIRU_STATE_MAX]; // 4 * 10 = 40
    miniSRUNode_t*    pMiniSruNode;                 // 4
    union
    {
        uint32_t eraseInfo;
        struct
        {
            uint32_t issueCnt         :  9;
            uint32_t doneCnt          :  9;
            uint32_t miniDie          :  9;
            uint32_t maxJob           :  5;
        };
    };
} miniSRUMgr_t;
COMPILE_ASSERT(sizeof(miniSRUMgr_t) == 48, "miniSRUNode_t must be 48 bytes");
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern miniSRUMgr_t       *gMiniSruMgr;
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void      MiniRU_OneTimeInit(InitBootMode_t initMode);
void      MiniRU_GlobalVarInit(InitBootMode_t initMode);
void      MiniRU_PreFormatVarInit(InitBootMode_t initMode);
uint16_t  MiniRU_PopHead(uint16_t pool);
void      MiniRU_PushTail(uint16_t pool, uint16_t ru);
void      MiniRU_DumpManager(uint32_t* param);
void      MiniRU_ReleaseMiniRu(uint16_t pool);
void      MiniRU_ProcPreErase(void);
void      MiniRU_DumpList(void);

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
//#endif // SUPPORT_SEF_CORE
