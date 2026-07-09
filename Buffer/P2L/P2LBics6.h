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
#define P2L_TAA_RSVD_CNT             (48)
#define P2L_TAA_CHK_MAX_CNT          (2)
#define P2L_ALIGN_16K                (40)  // 16K / 400=sizeof(P2LTable_t) = 40.96
#define P2L_ALIGN_48K                (P2L_ALIGN_16K * gNfInfo.numProgUnit)
#define P2L_ALIGN_192K               (P2L_ALIGN_48K * gNfInfo.numPlane)

// ----------------------- P2L Normal      Mode Definition --------------------
#define P2L_NM_DIE_PER_SRU           (PU_NUM_PER_SPU * TLC_PAGE_NUM / gNfInfo.numProgUnit)              // 128 * 810
#define P2L_NM_16K_PER_CNT           (P2L_DIE_PER_SRU / P2L_ALIGN_16K)                                  // 4T:648, 8T:1296, 16T:2592

// ----------------------- P2L Host Direct Mode Definition --------------------
#define P2L_LAST_PAGE                (TLC_PAGE_NUM - gNfInfo.numProgUnit)
#define P2L_HALF_PAGE                ((TLC_PAGE_NUM >> 1) - gNfInfo.numProgUnit)
#define P2L_LAST_WL                  (P2L_LAST_PAGE / gNfInfo.numProgUnit)
#define P2L_HALF_WL                  (P2L_HALF_PAGE / gNfInfo.numProgUnit)
#define P2L_DIE_PER_HALF             ((P2L_HALF_WL / P2L_ALIGN_16K) + 1)                                // 11
#define MAX_CNT_PER_HALF             (P2L_DIE_PER_HALF * P2L_ALIGN_16K)                                 // 11 * 40 = 440
#define P2L_WL_CNT(W)                ((W > P2L_HALF_WL)? (W - (P2L_HALF_WL + 1)) : W)
//-----------------------------------------------------------------------------
#define P2L_DIE_PER_SRU              (P2L_NM_DIE_PER_SRU)
#define P2L_16K_PER_CNT              (P2L_NM_16K_PER_CNT)
//-----------------------------------------------------------------------------
#define ADU_SIZE                     (1 << 12) // 4K
#define P2L_INFO_RSV                 (3)
#define P2L_RSV_PU_NUM               (2)

#define P2L_AU_PER_PL_CNT            (12)
#define P2L_4PLANE                   (4)
#define P2L_3PLANE                   (3)
#define P2L_PLANE_CNT                (2)
#define P2L_4PLANE_AUCNT             (P2L_4PLANE * P2L_AU_PER_PL_CNT)
#define P2L_3PLANE_AUCNT             (P2L_3PLANE * P2L_AU_PER_PL_CNT)
// -----------------------P2L TLC definition-----------------------------------
#define MAX_TLC_SIZE_PER_PL          (TLC_VALID_ADU_PER_PL * ADU_SIZE)
#define MAX_TLC_SIZE_PER_DIE         (TLC_VALID_ADU_PER_PL * gNfInfo.numPlane       * ADU_SIZE)
#define MIN_TLC_SIZE_PER_DIE         (TLC_VALID_ADU_PER_PL * (gNfInfo.numPlane - 1) * ADU_SIZE)

#define P2L_TOTAL_SIZE_PER_SRU       ((1 << 14) * P2L_16K_PER_CNT)                                  // 16K * 2592
#define MAX_P2L_TABLE_NUM            ((P2L_TOTAL_SIZE_PER_SRU / MIN_TLC_SIZE_PER_DIE))              // 4T:54, 8T:108, 16T:216
#define MAX_P2L_TABLE_ALL_NUM        (MAX_P2L_TABLE_NUM + P2L_INFO_RSV)                             // 4T:58, 8T:112, 16T:220

#define MAX_CNT_PER_DIE              ((MAX_TLC_SIZE_PER_DIE / (1 << 14)) * P2L_ALIGN_16K)           // 12  * 40 = 480
#define MAX_CNT_PER_PL               (MAX_CNT_PER_DIE >> gNfInfo.bitsPlane)                         // 480 /  4 = 120

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct P2lPba4B  //P2lFragPba4B
{
    union
    {
        uint32_t all32;
        struct
        {
            uint32_t pageType :  2; //   3 :  2
            uint32_t plane    :  2; //   4 :  2
            uint32_t block    : 10; // 915 : 10
            uint32_t wl       : 10; // 810 : 10
            uint32_t die      :  8; // 128 :  8
        };
    };
}P2LPba4B_t;
COMPILE_ASSERT((sizeof(P2LPba4B_t) == 4), "shall be 4 bytes size");

typedef struct P2LDie
{
    P2LPba4B_t pba[P2L_4PLANE];
    Aux_t      data[P2L_4PLANE_AUCNT];
}P2LDie_t;
COMPILE_ASSERT((sizeof(P2LDie_t) == 400), "shall be 400 bytes size");

typedef struct P2LTable
{
    P2LDie_t  idx[P2L_ALIGN_16K];
    uint32_t  rsvd[P2L_4PLANE_AUCNT];
}P2LTable_t;
COMPILE_ASSERT((sizeof(P2LTable_t) == 16384), "shall be 16384 bytes size");
