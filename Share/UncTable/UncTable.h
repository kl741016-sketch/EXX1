// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "MemorySection.h"
#include "MemIo.h"
#include "HwConfig.h"
#include "FwConfig.h"
#include "MemAlloc.h"
#include "Cache.h"
#include "SysInfoCommon.h"
#include "TraceLogId.h"
#include "TraceLogRecord.h"
//#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  include header files:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

#define SI_SIZE_UNCTBL          20 * 1024

#define FULL_UNC_TBL_SIZE       (SI_SIZE_UNCTBL)
#define PAYLOAD_SIZE_UNCT       ((SI_SIZE_UNCTBL - sizeof(uint32_t)) / SUP_NUM_OF_NAMESPACES)

#define UNC_TBL_ENTRY_NUM       ((PAYLOAD_SIZE_UNCT - sizeof(tUNCTblBrief)) / sizeof(tUNCTblNode)) //363

//#define UNCT_SYNC_NUM           (1) (PAYLOAD_SIZE_UNCT / (DATA_NETWORK_MAX_XFER))

#define UNCT_INDX_BIT_NUM       (8)
#define UNCT_TYPE_BIT_NUM       (16 - UNCT_INDX_BIT_NUM)
#define UNCT_INDX_MASK          (WORD_MASK >> UNCT_TYPE_BIT_NUM)

//-----------------------------------------------------------------------------
// Exclusive LBA: 0 ~ 0x1000 (LAA 0~0x200) for better compatibility
enum
{
    UNCT_PROTECT_LAA_START = 0,
    UNCT_PROTECT_LAA_END   = 0x200
};

// unctable insert delete steps
enum
{
    UNCT_INIT              = 0,
    UNCT_INSERT, 
    UNCT_DELETE,
    UNCT_SEARCH,
    UNCT_SYSINFO_SYNC,
    UNCT_TOTAL_CNT
};

/*
* Completion Status
* 0h The operation completed without errors.
* 1h UNCT_ERR_LBA_OVERFLOW.
* 2h UNCT_ERR_PROTECTED_LBA.
* 3h NO FREE ENTRY.
*/

enum
{
    UNCT_NO_ERROR = 0,
    UNCT_ERR_INVALID_FIELD,
    UNCT_ERR_NULL,
    UNCT_S_OUT_OF_RANGE,
    UNCT_E_OUT_OF_RANGE,
    UNCT_ERR_NO_USED_ENTRY,
    UNCT_ERR_NO_FREE_ENTRY,
    UNCT_ERR_NO_FREE_IDS
};

enum
{
    UNC_TBL_POOL_FREE = 0,
    UNC_TBL_POOL_USED = 1,
    UNC_TBL_POOL_NUM  = 2
};

enum
{
    UNCT_TOTAL_RESET  = 1,
    UNCT_SYNC_ENABLE
};

enum
{
    UNCT_NDTP_INIT = 0,
    UNCT_NDTP_WUNC,
    UNCT_NDTP_HOST,       // Media Read Unrecover error (Host Read)
    UNCT_NDTP_RMW,        // Media Read Unrecover error (RMW Read)
    UNCT_NDTP_GC,         // Media Read Unrecover error (GC Read)
    UNCT_NDTP_ABORT
};

typedef struct _tUNCTblBrief
{
    uint16_t head[UNC_TBL_POOL_NUM];
    uint16_t tail[UNC_TBL_POOL_NUM];
    uint16_t count[UNC_TBL_POOL_NUM];
    uint16_t Media_Cnt;
    uint8_t  SystemLbaRegistered;
    uint8_t  rsvd;
} tUNCTblBrief;
#pragma pack(1)
typedef struct _tUNCTblNode
{
    uint32_t         laa;
    uint16_t         next: UNCT_INDX_BIT_NUM;
    uint16_t         type: UNCT_TYPE_BIT_NUM;
    uint8_t          bmp;
} tUNCTblNode;
#pragma pack()
typedef struct _tUNCTBL_Info
{
    tUNCTblBrief    brief;
    tUNCTblNode     node[UNC_TBL_ENTRY_NUM];
} tUNCTblInfo;


typedef union
{
    uint32_t all;
    struct
    {
        uint32_t syncReq      :8;
        uint32_t syncDone     :8;
        uint32_t sync2Dram    :8;
        uint32_t check        :8;
    } b;
} tUncSync;   //Total 8DW

#pragma pack(1)
typedef struct
{
    uint32_t       lbaL;
    uint32_t       lbaH;
    uint32_t       laa_start;
    uint32_t       laa_end;
    tUNCTblNode    nodeInfo;
    uint8_t        bmp;
    uint8_t        action;
    uint8_t        rsvd[3];
} TraceLogWuncBmpInfo_t;
#pragma pack()
COMPILE_ASSERT((sizeof(TraceLogWuncBmpInfo_t) == 28), "TraceLogWuncBmpInfo_t size error");
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#if (UNC_TABLE_ENABLE)
    #define UNCT_CHECK_DO_SEARCH(lb, ln, laaS, sLaa, id, lf, tp)      UNCT_Search(lb, ln, laaS, sLaa, id, lf, tp)
    #define UNCT_CHECK_DO_INSERT(lb, la, ln, laaS, id, lf, tp)        UNCT_Insert(lb, la, ln, laaS, id, lf, tp)
    #define UNCT_CHECK_DO_DELETE(lb, ln, laaS, id, lf)                UNCT_Delete(lb, ln, laaS, id, lf)
    #define UNCT_CHECK_DO_RESET(tbl)                                  UNCT_Reset(tbl)
#else
    #define UNCT_CHECK_DO_SEARCH(lb, ln, id)         FALSE
    #define UNCT_CHECK_DO_INSERT(lb, ln, tp, id)     TRUE
    #define UNCT_CHECK_DO_DELETE(lb, ln, up, id)   {}
    #define UNCT_CHECK_DO_RESET(id)                {}
#endif
// next index use 14 bit, work mask compare only 14 bit
#define UNCT_WMASK_CHECK(I) ((I & UNCT_INDX_MASK) != (WORD_MASK & UNCT_INDX_MASK)) ? TRUE : FALSE
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
//extern tSI_PAYLOAD_UNCTBL*    gUncTblInfo;
extern uint32_t               smUncTblFlag[SUP_NUM_OF_NAMESPACES];
extern uint32_t               gUnctSyncFlag[SUP_NUM_OF_NAMESPACES];
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern  uint32_t UNCT_OneTimeInit(void);
void             UNCT_Reset(tUNCTblInfo* pUnctTable);
void             UNCT_Dump(uint32_t type);
void             UncTbl_Sysinfo_store();
void             UNCT_Backend_Init(uint32_t nsId);

uint32_t         UNCT_Delete(uint64_t lba, uint32_t len,  uint64_t nsLaaS, uint16_t nsId,   uint16_t lbaf);
uint32_t         UNCT_Search(uint64_t lba, uint32_t len,  uint64_t nsLaaS, uint32_t sLaa,   uint16_t nsId, uint16_t lbaf, uint8_t type);
uint32_t         UNCT_Insert(uint64_t lba, uint32_t laa,  uint32_t len,    uint64_t nsLaaS, uint16_t nsId, uint16_t lbaf, uint8_t type);
