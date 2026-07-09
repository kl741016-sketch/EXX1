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
#include "ErrorCodes.h"

#include "Ipc.h"
#include "DeviceTypes.h"
#include "Host.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
//#define cSsdAddrDwordMode (1)
#define SSD_ADDRESS_MODE            (cSsdAddrDwordMode)

// Ramdisk Config
#define CACHE_MAXIMUM_SIZE          (4 * KBYTE + HOST_META_SIZE_64B + BCRC_SIZE) // host + PI + BCRC
// #define CACHE_XOR_MAXIMUM_SIZE      (4 * KBYTE + HOST_META_SIZE_64B + BCRC_SIZE + META_SIZE_8B) // host + PI + BCRC + AUX
#define CACHE_DEFAULT_SIZE          (4 * KBYTE)
#define CACHE_LBAFMT_SIZE(fmt)      DeviceDataFormat_GetHlbuTotalSize(fmt)  // ramdrive_and_e2e
#define CACHE_LBAFMT_SHIFT(fmt)     (_deviceDataFormatList[fmt].cau_shift)
#define CACHE_STREAM_SIZE(FMT)      (gStreamSsdSize[FMT])

// #define CACHE_NULL_SIZE             CACHE_DEFAULT_SIZE
#if (LOADER != DISABLE)
#define NUM_OF_SSD                  3200        ///< number of SSD for both Host & flash media

#define CACHE_NULL_START            (0)
#define CACHE_NULL_COUNT            (1)
#define CACHE_NULL_END              (CACHE_NULL_START + CACHE_NULL_COUNT - 1)
#define CACHE_NULL_SIZE             (CAU_SIZE)

#define CACHE_RW_START              (CACHE_NULL_END+1)
#define CACHE_RW_COUNT              (3072) //(CACHE_RW_SIZE / CACHE_CAU_SIZE_MIN)
#define CACHE_RW_END                (CACHE_RW_START + CACHE_RW_COUNT - 1)
#define CACHE_RW_SIZE               (CAU_SIZE)

#define CACHE_RW_TOTAL_COUNT        (CACHE_NULL_COUNT + CACHE_RW_COUNT)

#define CACHE_ZERO_START            (CACHE_RW_END + 1)
#define CACHE_ZERO_COUNT            (33)
#define CACHE_ZERO_END              (CACHE_ZERO_START + CACHE_ZERO_COUNT - 1)
#define CACHE_ZERO_SIZE             (CAU_SIZE)

#define CACHE_DUMMY_START           (CACHE_ZERO_END + 1)
#define CACHE_DUMMY_COUNT           (1)
#define CACHE_DUMMY_END             (CACHE_DUMMY_START + CACHE_DUMMY_COUNT - 1)
#define CACHE_DUMMY_SIZE            (CAU_SIZE)

#define CACHE_IF_START              (CACHE_RW_END + 1)
#define CACHE_IF_COUNT              (1)
#define CACHE_IF_END                (CACHE_IF_START + CACHE_IF_COUNT - 1)
#define CACHE_IF_SIZE               HOST_MDTS //(2048 * KBYTE) //(256 * KBYTE)

#define CACHE_TOTAL_SIZE            ((CACHE_NULL_SIZE   *   CACHE_NULL_COUNT)  +  \
                                     (CACHE_RW_SIZE     *   CACHE_RW_COUNT)    +  \
                                     (CACHE_ZERO_SIZE   *   CACHE_ZERO_COUNT)  +  \
                                     (CACHE_DUMMY_SIZE  *   CACHE_DUMMY_COUNT) +  \
                                     (CACHE_IF_SIZE     *   CACHE_IF_COUNT))

// Define SSD Area Count
#define SSD_NULL_START              (CACHE_NULL_START)
#define SSD_NULL_COUNT              (CACHE_NULL_COUNT)
#define SSD_NULL_END                (SSD_NULL_START + SSD_NULL_COUNT - 1)

#define SSD_RW_START                (SSD_NULL_END + 1)
#define SSD_RW_COUNT                (CACHE_RW_COUNT)
#define SSD_RW_END                  (SSD_RW_START + SSD_RW_COUNT - 1)

#define SSD_ZERO_START              (SSD_RW_END + 1)
#define SSD_ZERO_COUNT              (CACHE_ZERO_COUNT)
#define SSD_ZERO_END                (SSD_ZERO_START + SSD_ZERO_COUNT - 1)

#define SSD_DUMMY_START             (SSD_ZERO_END + 1)
#define SSD_DUMMY_COUNT             (CACHE_DUMMY_COUNT)
#define SSD_DUMMY_END               (SSD_DUMMY_START + SSD_DUMMY_COUNT - 1)

#define SSD_IF_START                (SSD_RW_END + 1)
#define SSD_IF_COUNT                (CACHE_IF_COUNT)
#define SSD_IF_END                  (SSD_IF_START + SSD_IF_COUNT - 1)

#define SSD_WCACHE_TOTAL_COUNT      (SSD_NULL_COUNT + SSD_RW_COUNT + SSD_ZERO_COUNT + SSD_DUMMY_COUNT + SSD_IF_COUNT)

#define SSD_OTHER_START             (SSD_IF_END + 1)
#define SSD_OTHER_COUNT             (NUM_OF_SSD - SSD_WCACHE_TOTAL_COUNT)//NUM_OF_SSD
#define SSD_OTHER_END               (SSD_OTHER_START + SSD_OTHER_COUNT - 1)

#else

#define CACHE_IF_COUNT              (1)
#define CACHE_IF_SIZE               HOST_MDTS //(2048 * KBYTE) //(256 * KBYTE)

#define CACHE_ZERO_COUNT            (1)
#define CACHE_ZERO_SIZE             (CAU_SIZE)

#define CACHE_TRIM_COUNT            (1)
#define CACHE_TRIM_SIZE             (4 * KBYTE)

#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#define WBUFFER_AU_COUNT            (196608) // 49152 * 4 AU (in 1 Page) * AU_SIZE = 768 MByte
#else
#define W_BUF_RSVD_WL_CNT           (2)

#if (SUPPORT_FAST_WRITE_BUF == ENABLE)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define W_FAST_BUF_CNT              (10)
#else
#define W_FAST_BUF_CNT              (18)
#endif
#else
#define W_FAST_BUF_CNT              (0)
#endif
#define W_FAST_BUF_BMP              ((W_FAST_BUF_CNT == 32)? 0xFFFFFFFF : (1 << W_FAST_BUF_CNT) - 1)
#define W_FAST_BUF_AU_CNT           (gNfInfo.numPlane * gNfInfo.numProgUnit * gNfInfo.numFrag * W_FAST_BUF_CNT)

// #define W_NORMAL_BUF_AU_CNT         (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numProgUnit * gNfInfo.numFrag * W_BUF_RSVD_WL_CNT * NORMAL_STREAM_COUNT)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define W_NORMAL_BUF_AU_CNT         ( 78 * CACHE_FLUSH_ONE_DIE_CNT) // 16M - 1.5M (W_FAST_BUF) = 14.5M (W_DRAM_BUF), 14.5 * 1024 / 192 =  78
#else
#define W_NORMAL_BUF_AU_CNT         (155 * CACHE_FLUSH_ONE_DIE_CNT) // 16M - 1.5M (W_FAST_BUF) = 14.5M (W_DRAM_BUF), 14.5 * 1024 /  96 = 155
#endif

#define WBUFFER_AU_COUNT            (W_FAST_BUF_AU_CNT + W_NORMAL_BUF_AU_CNT)
#define W_FAST_BUF_START_IDX        (W_NORMAL_BUF_AU_CNT / CACHE_FLUSH_ONE_DIE_CNT)
#endif
#define RBUFFER_AU_COUNT            (1280)//(6144)  //  1536 * 4 AU (in 1 Page) * AU_SIZE =  24 MByte
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define GC_BUF_RSVD_WL_CNT          (2)
#else
#define GC_BUF_RSVD_WL_CNT          (2)
#endif
#define GCBUFFER_AU_COUNT           (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numProgUnit * gNfInfo.numFrag * GC_BUF_RSVD_WL_CNT)
#define WBUFFER_DRAM_ENTRY_SIZE     (W_NORMAL_BUF_AU_CNT / CACHE_FLUSH_ONE_DIE_CNT)
#define WBUFFER_DRAM_SIZE           (W_NORMAL_BUF_AU_CNT * CACHE_MAXIMUM_SIZE)
#define WBUFFER_TOTAL_SIZE          (WBUFFER_AU_COUNT * CACHE_MAXIMUM_SIZE) // 768 MByte
#define RBUFFER_TOTAL_SIZE          (RBUFFER_AU_COUNT                        * CACHE_MAXIMUM_SIZE) //  24 MByte
#define GCBUFFER_TOTAL_SIZE         (GCBUFFER_AU_COUNT                       * CACHE_MAXIMUM_SIZE)
#define GCAUXBUF_TOTAL_SIZE         (GCBUFFER_AU_COUNT                       * sizeof(Aux_t))

#define WBUFFER_ENTRY_SIZE          (CACHE_FLUSH_ONE_DIE_CNT * CACHE_MAXIMUM_SIZE)
#define RBUFFER_ENTRY_SIZE_MAX      (CACHE_MAXIMUM_SIZE)
#define RBUFFER_ENTRY_SIZE(fmt)     CACHE_LBAFMT_SIZE(fmt)

#define WBUFFER_ENTRY_COUNT         ((WBUFFER_AU_COUNT) / (WBUFFER_ENTRY_SIZE     / CACHE_MAXIMUM_SIZE))
#define RBUFFER_ENTRY_COUNT         (RBUFFER_AU_COUNT                        / (RBUFFER_ENTRY_SIZE_MAX / CACHE_MAXIMUM_SIZE))

#define WBUFFER_SSD_COUNT           ((MAX_TRANSFER_SIZE_PER_CHUNK % WBUFFER_ENTRY_SIZE == 0) ? (MAX_TRANSFER_SIZE_PER_CHUNK / WBUFFER_ENTRY_SIZE + 1) : 6)

//#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
// #define RAIDXORBUF_AU_COUNT         (4 * gNfInfo.numDie * 2)  //  4AU * 128die * raidGroup
// #define RXORBUFFER_TOTAL_SIZE       (RAIDXORBUF_AU_COUNT  * CACHE_XOR_MAXIMUM_SIZE) //  24 MByte (include AUX(meta))
#define RXORBUFFER_TOTAL_SIZE       (gNfInfo.sizeFullPage)//(gNfInfo.numDie * gNfInfo.sizeFullPage) // raidGroup * die * fullPageSize
// #endif

        // (MAX_TRANSFER_SIZE_PER_CHUNK / WBUFFER_ENTRY_SIZE + 3)
// Define SSD Area Count

#define SSD_NULL_START              (0)
#define SSD_NULL_COUNT              (1)
#define SSD_NULL_END                (SSD_NULL_START + SSD_NULL_COUNT - 1)

#define SSD_RW_START                (SSD_NULL_END + 1)
#define SSD_R_CNT                   (1)
#define SSD_W_CNT                   (3)
#define SSD_R_START                 (SSD_RW_START)
#define SSD_W_START                 (SSD_RW_START + ((NUMBER_OF_HW_IO_CMD) * SSD_R_CNT))
#define SSD_A_START                 (SSD_W_START + ((NUMBER_OF_HW_IO_CMD) * SSD_W_CNT))
#define SSD_RW_COUNT                ((SSD_R_CNT + SSD_W_CNT) * NUMBER_OF_HW_IO_CMD + NUMBER_OF_HW_ADMIN_CMD) // (1(R) + 3(W)) * (512) + 8(A)= 2080
#define SSD_RW_END                  (SSD_RW_START + SSD_RW_COUNT - 1)

#define SSD_ZERO_START              (SSD_RW_END + 1)
#define SSD_ZERO_COUNT              (CACHE_ZERO_COUNT)
#define SSD_ZERO_END                (SSD_ZERO_START + SSD_ZERO_COUNT - 1)

#define SSD_IF_START                (SSD_ZERO_END + 1)
#define SSD_IF_COUNT                (CACHE_IF_COUNT)
#define SSD_IF_END                  (SSD_IF_START + SSD_IF_COUNT - 1)

#define SSD_OTHER_START             (SSD_IF_END + 1)
#define SSD_OTHER_COUNT             (100)
#define SSD_OTHER_END               (SSD_OTHER_START + SSD_OTHER_COUNT - 1)

#define NUM_OF_SSD                  (SSD_NULL_COUNT + SSD_RW_COUNT + SSD_ZERO_COUNT + SSD_IF_COUNT + SSD_OTHER_COUNT)
//                                                1 +         2080 +              1 +            1 +             100 = 2183
#endif

#define WRITE_CACHE_POOL_SPLIT_CNT     (0)
#define WRITE_CACHE_POOL_MISALIGN_CNT  (1)

enum
{
    SSD_POOL_FREE = 0,
    SSD_POOL_R_UNXFER,
    SSD_POOL_FILLUP,
    SSD_POOL_WRITE,
    SSD_POOL_MISALIGN = SSD_POOL_WRITE    + WRITE_CACHE_POOL_SPLIT_CNT,
    SSD_POOL_GC       = SSD_POOL_MISALIGN + WRITE_CACHE_POOL_MISALIGN_CNT,
    SSD_POOL_OTHER,
    SSD_POOL_RR,
    SSD_POOL_COUNT,
    SSD_POOL_NULL
};

enum
{
    BUFFER_WRITE = 0,
    BUFFER_READ,
    BUFFER_GC,
    BUFFER_FILLUP,
    BUFFER_OTHER,
    BUFFER_COUNT
};

#if(_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
 #define CACHE_FLUSH_ONE_DIE_CNT         (    4 * 4 * 3) //((uint32_t)(                      CACHE_PER_PAGE * gNfInfo.numPlane * gNfInfo.numProgUnit))
#else
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
 #define CACHE_FLUSH_ONE_DIE_CNT         (    4 * 4 * 3)
#else
 #define CACHE_FLUSH_ONE_DIE_CNT         (    4 * 2 * 3)
#endif
#endif

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
// #if (SSD_ADDRESS_MODE == cSsdAddrDwordMode)
#define DATM_ADDRESS_FW2HW(addr)        ((addr) >> 2)
#define DATM_ADDRESS_HW2FW(addr)        ((addr) << 2)
// #else
// #define DATM_ADDRESS_FW2HW(addr)        (addr)
// #define DATM_ADDRESS_HW2FW(addr)        (addr)
// #endif

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// Cache Entry
typedef struct CacheEntry_t
{
    Error_t             error;
    uint16_t            SXABM;
    uint16_t            rsvd;
    IpcIoCmdEntry_t     pXferEntry;
    uint32_t            laa;
    uint8_t             status;
    uint8_t             pool;

    uint16_t            next;
    uint16_t            prev;

} CacheEntry_t;

typedef struct
{
    #if (LOADER != DISABLE)
    // Need no cache in Buffer mode
    CacheEntry_t*     cacheEntry;
    #endif

    NvmeSsd_t*        head[SSD_POOL_COUNT];
    NvmeSsd_t*        tail[SSD_POOL_COUNT];
    volatile uint32_t ssdCnt[SSD_POOL_COUNT];
    volatile uint32_t flushBmp;
    volatile uint32_t writeCacheCnt;
    uint32_t          flushCurrIdx;
    uint32_t          XferCurrIdx;
} CacheManager_t;

typedef struct
{
    uint32_t          freeCnt;
    uint32_t          lastIdx;
} BufManager_t;

typedef struct
{
    uint32_t          startIdx;
    uint32_t          leftCnt; // 4K Based.
} BufCurrHeader_t;

/// Cache request result enumeration
typedef enum CacheReqResult_t
{
    cCacheMediaRequest = 0,             ///< media request (no cache hit or partial)
    cCacheFullHit,                      ///< read full hit (no media request)
    cCacheWriteBack,                    ///< write back (no media request)
    cCacheRequestServiced,              ///< request serviced, no follow up required by caller
    cCacheOutOfResources,               ///< out of resource (buffer, message, object or any other resources)
    cCacheCollision                     ///< request LBA region has collision (overlapped LBA)
} CacheReqResult_t;

/// Cache features
typedef enum CacheFeature_t
{
    cCacheFeatureReadAhead,             ///< read ahead
    cCacheFeatureVolatileWriteCache,    ///< volatile write cache
    cNumberOfCacheFeatures              ///< number of cache features
} CacheFeature_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Debug functions:
//-----------------------------------------------------------------------------
