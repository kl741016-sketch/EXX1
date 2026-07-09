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
//! Flash Translation Layer Manager API header
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#if (TCG_ENABLE)
#define FTL_TCG_NS_COUNT            (1)   //TCG NS count
#define FTL_TCG_ZERO_COUNT          (1)   // TCG zero count
#define FTL_NS_COUNT                (16)  //Host NS count 0~15
#define FTL_NS_TOTAL_COUNT          (FTL_NS_COUNT + FTL_TCG_NS_COUNT + FTL_TCG_ZERO_COUNT) //18
#define FTL_TCG_NSID                (FTL_NS_COUNT) //16
#define FTL_TCG_ZERO_NSID           (FTL_TCG_NSID + FTL_TCG_ZERO_COUNT) // 17 use nsid for tcg zero case
#else
#define FTL_NS_COUNT                (16)  //Host NS count 0~15
#define FTL_NS_TOTAL_COUNT          (FTL_NS_COUNT)
#endif
#define FTL_NS_ROOT_ALOC            (1)
// #define FTL_ENTRY_COUNT_BIT         (13)
#define FTL_ENTRY_COUNT_BIT         (17)
#define FTL_ENTRY_COUNT             (1 << FTL_ENTRY_COUNT_BIT)
#define FTL_ENTRY_COUNT_MASK        (FTL_ENTRY_COUNT - 1)
#define FTL_ALIGN_16K               (16384)
#define FTL_ALIGN_64K               (FTL_ALIGN_16K * 4)
#define FTL_TRIM_FREESHIFT          (1)
//----------------------- TCG definitions ------------------------
#if (TCG_ENABLE)
#define FTL_MBR_LEN                 (0x08000000)      // 128 MB
#define FTL_DATASTORE_LEN           (0x00A20000)      // 10.125 MB

#define FTL_MBR_LAA_CNT             (32768)
#define FTL_DS_LAA_CNT              (2592)
#define FTL_MBRDS_LAA_CNT           (FTL_MBR_LAA_CNT + FTL_DS_LAA_CNT)
#define FTL_TCG_FRAG_CNT            (2)

#define FTL_TCG_MBR_LAA             (0)
#define FTL_TCG_DS_LAA              (FTL_TCG_MBR_LAA + FTL_MBR_LAA_CNT)         //32768
#define FTL_TCG_TEMP_MBR_LAA        (FTL_TCG_DS_LAA + FTL_DS_LAA_CNT)           //32768 + 2592
#define FTL_TCG_TEMP_DS_LAA         (FTL_TCG_TEMP_MBR_LAA + FTL_MBR_LAA_CNT)    //32768 + 2592 + 32768
#endif


//--------------- Fragment definitions ---------------------------
// #define FTL_MIN_FRAG_COUNT          (131072)
#define FTL_MIN_FRAG_COUNT          (7172) // (8192)


#if (SMALL_SIZE_TEST == DISABLE)
#define FTL_HOST_FRAG_COUNT         ((FTL_MIN_FRAG_COUNT) * NVM_CAP_124)
#if (TCG_ENABLE)
#define FTL_FRAG_COUNT              (FTL_HOST_FRAG_COUNT + FTL_TCG_FRAG_CNT) // For One Bin: 4T:131072, 8T:262144, 16T:524288
#else
#define FTL_FRAG_COUNT              (FTL_HOST_FRAG_COUNT) // For One Bin: 4T:131072, 8T:262144, 16T:524288
#endif
#else
#define FTL_HOST_FRAG_COUNT         (510)
#define FTL_FRAG_COUNT              (512)
#endif
#if (TCG_ENABLE)
#define FTL_TCG_FRAG                (FTL_HOST_FRAG_COUNT)
#endif

//--------------- L2P Table definitions for 4B--------------------
#define FTL_TABLE_IDX               (FTL_FRAG_COUNT * (FTL_NS_ROOT_ALOC + FTL_ROOT_TABLE_POOL))
#define FTL_MSB_IDX                 (FTL_FRAG_COUNT * (FTL_ENTRY_COUNT >> 5))
#define FTL_LINK_IDX                (FTL_FRAG_COUNT)
#define FTL_ROOT_SIZE               (FTL_FRAG_COUNT * sizeof(uint32_t))
// #define FTL_ROOT_START_ENTRY(N)     (FTL_FRAG_COUNT * (FTL_NS_ROOT_ALOC + FTL_ROOT_TABLE_POOL))

//--------------- L2P Table definitions --------------------------
#define FTL_TABLE_SIZE              ALIGN_CEIL(sizeof(uint32_t)      * FTL_TABLE_IDX  , FTL_ALIGN_64K)
#define FTL_MSB_SIZE                ((gNfInfo.numDie > 128)? ALIGN_CEIL(sizeof(uint32_t)      * FTL_MSB_IDX    , FTL_ALIGN_16K) : (0))
#define FTL_LINK_SIZE               ALIGN_CEIL(sizeof(FtlFragLink_t) * FTL_HOST_FRAG_COUNT , FTL_ALIGN_16K)

#define FTL_MSBLINK_SIZE            ALIGN_CEIL(FTL_MSB_SIZE + FTL_LINK_SIZE           , FTL_ALIGN_64K)
#define FTL_TABLE_ALLSIZE           (FTL_TABLE_SIZE + FTL_MSB_SIZE + FTL_LINK_SIZE)
#define FTL_FLUSH_OVERLIMIT         (gNfInfo.numPlane * gNfInfo.numFrag * 4 * KBYTE)//(192 * KBYTE)
//#define FTL_SS_FLUSH_TIME           (6)

#define VPINFO_MAX_BIT_NUM          (8)
#define VPINFO_MAX_BIT_MASK         (BIT(VPINFO_MAX_BIT_NUM) - 1)
#define VPINFO_CNT_BIT_NUM          (4)
#define VPINFO_CNT_BIT_MASK         (BIT(VPINFO_CNT_BIT_NUM) - 1)
#define VPINFO_BMP_BIT_NUM          (VPINFO_MAX_BIT_NUM - VPINFO_CNT_BIT_NUM)
#define VPINFO_BMP_BIT_MASK         (BIT(VPINFO_BMP_BIT_NUM) - 1)
#define VPINFO_TO_PL_CNT(VPINFO)    (((uint32_t)VPINFO & VPINFO_CNT_BIT_MASK))
#define VPINFO_TO_PL_BMP(VPINFO)    (((uint32_t)VPINFO >> VPINFO_CNT_BIT_NUM) & VPINFO_BMP_BIT_MASK)
//----------------------------------------------------------------

//----------------------------------------------------------------
//! @brief: FTL Table Type
//----------------------------------------------------------------

enum
{
    FTL_FREE_TABLE_POOL = 0,
    FTL_TRIM_TABLE_POOL,
    FTL_ROOT_TABLE_POOL,
    FTL_MAX_TABLE_POOL
};

typedef union
{
    uint32_t all32;
    struct
    {
        //4B
        uint32_t  tableId    :  6;
        uint32_t  tableEntry : 24;   //save (lba / ENTRY_COUNT)
        //uint32_t  nsToFree   :  1;
        uint32_t  unc        :  1;
        uint32_t  trimPool   :  1;
    };
}FtlFragLink_t;
 COMPILE_ASSERT((sizeof(FtlFragLink_t) == 4), "FTL Link shall be 4 bytes size");

//----------------------------------------------------------------
//! @brief: BUFF Save Data for System Info
//----------------------------------------------------------------
#if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
typedef struct
{
    union
    {
        struct
        {
            uint8_t     cnt : VPINFO_CNT_BIT_NUM;
            uint8_t     bmp : VPINFO_BMP_BIT_NUM;
        };
        uint8_t all8;
        uint8_t vpInfo;
    };
    uint8_t rsvd;
} ValidPlaneInfo_t;
COMPILE_ASSERT(sizeof(ValidPlaneInfo_t) == 2, "shall be equal to a byte");
// COMPILE_ASSERT(sizeof(ValidPlaneInfo_t) == 1, "shall be equal to a byte");

typedef ValidPlaneInfo_t VPINFO_t;
#endif

#if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
typedef struct
{
    PaaL_t   paaL;
    uint32_t puIdx      : 10;
    uint32_t flushIsIdx :11; // Use ??????
    uint32_t flushDnIdx :11; // Use ??????
    ValidPlaneInfo_t* validPlInfo;
} PlacementMgr_t;
COMPILE_ASSERT(sizeof(PlacementMgr_t) == 12, "shall be equal to 3 DW");
#else
typedef struct ATTR_PACKED
{
    PaaL_t   paaL;
    uint16_t puIdx;
} PlacementMgr_t;
COMPILE_ASSERT(sizeof(PlacementMgr_t) == 6, "shall be equal to 5 B");
#endif

typedef struct
{
    uint32_t   pu           : 9;
    uint32_t   eraseDoneCnt : 4;
    uint32_t   maxCnt       : 9;
    uint32_t   errOccured   : 1;
    uint32_t   bmpHead      : 2;
    uint32_t   bmpTail      : 2;
    uint32_t   setEsn       : 1;
    uint32_t   noSru        : 1;
    uint32_t   changeSru    : 1;
    uint32_t   rsvd0        : 2;

    // Fio request Cnt
    uint32_t   issueGroup   : 9;
    uint32_t   doneCnt      : 9;
    uint32_t   rsvd1        :14;
    uint32_t   totalEc;
    uint32_t   issuebmp[8];
    uint32_t   donebmp[8];
} NMEraseMgr_t;
COMPILE_ASSERT(sizeof(NMEraseMgr_t) == 76, "NMEraseMgr_t shall be equal to 76 B");

typedef struct
{
    uint32_t raidDie     :16;
    uint32_t destStream  :16;
    uint32_t lastP2LDie  :16;
    uint32_t p2LInfoDie  :16;
    uint32_t maxDieCnt   :16;
    uint32_t firstDataDie:16;
} BadDieInfo;
COMPILE_ASSERT((sizeof(BadDieInfo) == 12), "12B only for BadDieMap");

typedef struct
{
    union
    {
        uint32_t all32;
        struct
        {
            uint8_t   errorType : 3;
            uint8_t   reverve0  : 5;
            uint8_t   lun       : 2;
            uint8_t   ce        : 2;
            uint8_t   ch        : 4;
            uint16_t  plane     : 2;
            uint16_t  block     :12;
            uint16_t  reverve1  : 2;
        };
    };
} BadBlockMgr_t;
COMPILE_ASSERT(sizeof(BadBlockMgr_t) == 4, "shall be equal to 1 DW");

