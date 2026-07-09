#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//
//=============================================================================
//
//! P2L
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Fio.h"
#include "Ftl.h"
#include "Acr.h"
#include "PlacementCtrl.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
#define P2L_TAA_RSVD_CNT             (24)
#define P2L_TAA_CHK_MAX_CNT          (1)

//-----------------------------------------------------------------------------
#define ADU_SIZE                     (1 << 12) // 4K
#define PLANE_SIZE                   (1 << 14) //16K
#define P2L_INFO_RSV                 (3)
#define P2L_RSV_PU_NUM               (2)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
//-----------------------------------------------------------------------------
#define P2L_BCRC_SIZE                (sizeof(uint32_t) * 4)
#define P2L_8PI_SIZE                 (sizeof(uint32_t) * 8)
#define P2L_16PI_SIZE                (sizeof(uint32_t) * 16)
#define P2L_64PI_SIZE                (sizeof(uint32_t) * 64)

#define P2L_DATA_SIZE                (sizeof(P2LPba4B_t) + (sizeof(Aux_t) * P2L_AUCNT_PER_PU))  // 2P: 196 | 4P:388
#define P2L_TABLE_SIZE               (ALIGN_CEIL(P2L_DATA_SIZE * P2L_ALIGN_16K, PLANE_SIZE))
#define P2L_ALLOC_SIZE               (P2L_TABLE_SIZE + P2L_BCRC_SIZE + P2L_64PI_SIZE)

// ----------------------- P2L Normal      Mode Definition --------------------
#define P2L_ALIGN_16K                (67)
#define P2L_16K_RSVD                 (9)
// #define P2L_ALIGN_16K                (PLANE_SIZE / P2L_DATA_SIZE)                               // 2P:  83 | 4P: 42
#else
// ----------------------- P2L Normal      Mode Definition --------------------
#define P2L_ALIGN_16K                (132)
#define P2L_16K_RSVD                 (4)
#endif

#define P2L_DIE_PER_SRU              ((PU_NUM_PER_SPU - 1) * gNfInfo.numWl)                     // 255 * 448
#define P2L_16K_PER_CNT              ((P2L_DIE_PER_SRU / P2L_ALIGN_16K) + 1)                    // 2P [4T:341, 8T: 686, 16T:1377], 4P [4T:673, 8T:1355, 16T:2721]

// ----------------------- P2L Host Direct Mode Definition --------------------
#define P2L_LAST_WL                  (gNfInfo.numWl - 1)
#define P2L_LAST_PAGE                (TLC_PAGE_NUM - gNfInfo.numProgUnit)
#define P2L_WL_CNT(W)                (W)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define P2L_PLANE_CNT                (4)
#else
#define P2L_PLANE_CNT                (2)
#endif
#define P2L_AU_PER_PL_CNT            (12)

#define P2L_AUCNT_PER_PLANE          (gNfInfo.numFrag * gNfInfo.numProgUnit)
#define P2L_AUCNT_PER_PU             (gNfInfo.numPlane * P2L_AUCNT_PER_PLANE)
#define P2L_PU_PER_AUCNT             (P2L_PLANE_CNT * P2L_AU_PER_PL_CNT)

// -----------------------P2L TLC definition-----------------------------------
#define MAX_TLC_READ_SIZE_PER_PL     (gNfInfo.numFrag * ADU_SIZE)
#define MAX_TLC_SIZE_PER_PL          (TLC_VALID_ADU_PER_PL * ADU_SIZE)
#define MAX_TLC_SIZE_PER_DIE         (MAX_TLC_SIZE_PER_PL * gNfInfo.numPlane)                   // 2P: 96K | 4P:192K
#define P2L_TOTAL_SIZE_PER_SRU       (PLANE_SIZE * P2L_16K_PER_CNT)
#if (VPINFO_ENABLE == TRUE)
#define MAX_P2L_TABLE_NUM            ((P2L_TOTAL_SIZE_PER_SRU / (MAX_TLC_SIZE_PER_PL * (gNfInfo.numPlane - 1))) + 2)
#else
#define MAX_P2L_TABLE_NUM            ((P2L_TOTAL_SIZE_PER_SRU / MAX_TLC_SIZE_PER_DIE) + 2)      // 2P [4T:58, 8T: 116, 16T:231], 4P [4T:58, 8T:114, 16T:228]
#endif
#define MAX_P2L_TABLE_ALL_NUM        (MAX_P2L_TABLE_NUM + P2L_INFO_RSV)                         // 2P [4T:61, 8T: 119, 16T:234], 4P [4T:61, 8T:117, 16T:231]
#define MAX_CNT_PER_DIE              ((MAX_TLC_SIZE_PER_DIE / PLANE_SIZE) * P2L_ALIGN_16K)      // 2P: 498 | 4P:504
#define MAX_CNT_PER_PL               (MAX_CNT_PER_DIE >> gNfInfo.bitsPlane)                     // 2P: 249 | 4P:126

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
typedef struct P2lPba4B  //P2lFragPba4B
{
    union
    {
        uint32_t all32;
        struct
        {
            uint32_t pageType :  2; //    3 :  2
            uint32_t plane    :  2; //    4 :  2
            uint32_t block    : 10; //  831 : 11
            uint32_t wl       :  9; //  448 :  9
            uint32_t die      :  9; //  256 :  8
        };
    };
}P2LPba4B_t;
COMPILE_ASSERT((sizeof(P2LPba4B_t) == 4), "shall be 4 bytes size");
#else
typedef struct P2lPba4B  //P2lFragPba4B
{
    union
    {
        uint32_t all32;
        struct
        {
            uint32_t pageType :  2; //    3 :  2
            uint32_t plane    :  1; //    2 :  1
            uint32_t block    : 11; // 1662 : 11
            uint32_t wl       :  9; //  448 :  9
            uint32_t die      :  9; //  256 :  8
        };
    };
}P2LPba4B_t;
COMPILE_ASSERT((sizeof(P2LPba4B_t) == 4), "shall be 4 bytes size");
#endif

typedef struct P2LDie
{
    P2LPba4B_t      pba;
    AcrLbaInfo_t    data[ACR_MAX_AU_CNT_PER_WL];
}P2LDie_t;
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
COMPILE_ASSERT((sizeof(P2LDie_t) == 244), "shall be 244 bytes size");
#else
COMPILE_ASSERT((sizeof(P2LDie_t) == 124), "shall be 124 bytes size");
#endif

typedef struct P2LTable
{
    P2LDie_t  idx[P2L_ALIGN_16K];
    uint32_t  rsvd[P2L_16K_RSVD];
}P2LTable_t;
COMPILE_ASSERT((sizeof(P2LTable_t) == 16384), "shall be 16384 bytes size");

