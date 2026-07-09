/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
#pragma once

//=============================================================================
//
//! @file
//! @brief Header file for Cache API
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include "DeviceTypes.h"
#include "ErrorCodes.h"

#include "DeviceDataFormat.h"
#include "MessageTypes.h"

#include "CacheInc.h"
#include "Fio.h"
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "Host.h"
#endif
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#if MBU_SIZE == (4 * KBYTE)
    #define CACHE_BMP_ALL_VALID 0xFF
#elif MBU_SIZE == (8 * KBYTE)
    #define CACHE_BMP_ALL_VALID 0xFFFF
#endif

enum
{
                         //Data0 / Data1
    CACHE_R_NO_HIT = 0,        // 0
    CACHE_R_NO_HIT_4K,         // 1
    CACHE_R_PARTIAL_HIT,       // 2
    CACHE_R_FULL_HIT,          // 3
    CACHE_R_ZC,                // 4
    CACHE_R_HWLL,              // 5
    CACHE_R_HWLL_4K,           // 6
    CACHE_R_HWLL_ZL,           // 7
#if (TCG_ENABLE)
    CACHE_R_TCG,               // 8
#endif
#if(CO_SUPPORT_VERIFY)
    CACHE_V_PARTIAL_HIT,       // 9
#endif
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    CACHE_R_RAID_XOR,          //10
    CACHE_R_RAID_DATAOUT,      //11
#endif
#if ((_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN))
    CACHE_W_NO_HIT,
    CACHE_W_PARTIAL_HIT,
    CACHE_W_FULL_HIT,

    CACHE_W_FUA,
    CACHE_FLUSH,
    CACHE_FLUSHDUMMY,
    CACHE_FILLUP,
    CACHE_GCREADAUX,

    CACHE_GCREAD,
    CACHE_GCLASTPAGE,
    CACHE_READZERO,
    CACHE_METAPAGE_READ,
    CACHE_METAPAGE_WRITE,

    CACHE_SCANPAGE,
    CACHE_SYSINFO,
    CACHE_NORMERASE,
    CACHE_WRDUMMY,

    CACHE_AUTO,
    CACHE_ABORT,
    CACHE_PLPSYSINFO,
    CACHE_PLPSIRECOVERY,
    CACHE_PLPRAIDDATAOUT,
#endif
    CACHE_STATUS_COUNT         //12
};


/// ===== Cache Status Start ==============================================
// Cache Backend Status
#define CACHE_S_SEQ_IDLE        (0)
#define CACHE_S_SEQ_READ        (B_0)
#define CACHE_S_SEQ_WRITE       (B_1)
#define CACHE_S_SEQ_FILLUP      (B_2)
#define CACHE_S_SEQ_FUA         (B_3)

#define CACHE_S_SEQ_MASK        (CACHE_S_SEQ_READ | CACHE_S_SEQ_WRITE | CACHE_S_SEQ_FILLUP | CACHE_S_SEQ_FUA)

// Cache Frontend Status
#define CACHE_S_XFER_READ       (B_4)
#define CACHE_S_XFER_WRITE      (B_5)

#define CACHE_S_XFER_MASK       (CACHE_S_XFER_READ | CACHE_S_XFER_WRITE)

// Cache Abort MASK
#define CACHE_S_ERROR           (B_7)
#define CACHE_S_ABORT_MASK      (CACHE_S_XFER_MASK | CACHE_S_SEQ_MASK)
/// ===== Cache Status End ==============================================


#define FFF (cSsdFetcher_4DwMode)
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define GET_SSD_PTR_FROM_INDEX(I)               (&smSSDTable.pHostSsd[I])
#define GET_SSD_INDEX_FROM_PTR(P)               (P - (NvmeSsd_t*)&smSSDTable.pHostSsd[0])
#define GET_SSD_NEXT_INDEX_FROM_INDEX(I)        ((NvmeSsd_t*)&smSSDTable.pHostSsd[I])->nextIndex

#define GET_R_SSDIDX_FROM_CMDID(I)              (SSD_R_START + I * (SSD_R_CNT))
#define GET_W_SSDIDX_FROM_CMDID(I)              (SSD_W_START + I * (SSD_W_CNT))
#define GET_A_SSDIDX_FROM_CMDID(I)              (SSD_A_START + I)

#if   (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    extern uint8_t*            gR0XORBuffer;
    extern uint8_t*            gR0Buffer;
    #define SM_R_XOR_BUFFER    ((uint32_t)gR0XORBuffer)
    #define SM_R_BUFFER        ((uint32_t)gR0Buffer)
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    extern uint8_t*            gR1XORBuffer;
    extern uint8_t*            gR1Buffer;
    #define SM_R_XOR_BUFFER    ((uint32_t)gR1XORBuffer)
    #define SM_R_BUFFER        ((uint32_t)gR1Buffer)
#endif


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
extern CacheManager_t*     gCacheMgr;
extern BufManager_t*       gBufMgr;
extern uint32_t*           readBufBMP;  // 1:Alloc 0:Free
extern uint16_t            gCurrentDieNum;
extern NvmeSsd_t*          gSsdTable;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern void (*gCbfCacheAlloc[CACHE_STATUS_COUNT])(MsgData_t* pHcmdQ);
extern void (*gCbfCacheReqDone[CACHE_STATUS_COUNT])(FioReq_t* pReq);

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Debug functions:
//-----------------------------------------------------------------------------
#if (LOADER  != DISABLE)
void      Cache_PopSSD_Other(uint16_t pool, NvmeSsd_t* pHead, NvmeSsd_t* pTail, uint16_t Count);
#endif
void      Cache_OneTimeInit(void);
#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) && (LOADER == DISABLE)
void      Cache_DumpInfo(uint16_t level);
#endif
ATTR_ALWAYS_INLINE Error_t Cache_Alloc_BufferBmp(MsgRW_t* pRWMsg);
ATTR_ALWAYS_INLINE void    Cache_Alloc_ReadHWLL(MsgData_t* pHcmdMsg);
ATTR_ALWAYS_INLINE void    Cache_Alloc_ReadHWLL_4K(MsgData_t* pHcmdMsg);
#if TCG_ENABLE
ATTR_ALWAYS_INLINE void    Cache_Alloc_ReadTCG(MsgData_t* pHcmdMsg);
#endif
void      Cache_XferDone_ReadFWLL_4K(MsgRW_t* pXferMsg);
void      Cache_XferDone_ReadFWLL(MsgRW_t* pXferMsg);
void      Cache_ReqError_ReadFWLL(FioReq_t* pReq);
void      Cache_ReqError_ReadHWLL(FioReq_t* pReq);
void      Cache_ReqError_Verify(FioReq_t* pReq);
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
bool      Cache_Raid_Recovery(FioReq_t* pReq, MsgRW_t* pRWMsg);
void      Cache_ReqDone_RaidXOR(FioReq_t* pReq);
void      Cache_ReqError_RaidXOR(FioReq_t* pReq);
#endif
