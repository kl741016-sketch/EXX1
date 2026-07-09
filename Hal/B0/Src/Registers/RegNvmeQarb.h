///-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
//=============================================================================
//!
//! @brief NVME_QARB Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DISBALE                     :1;      ///<BIT [0] Disbale
        uint32_t RSVD_1                      :1;      ///<BIT [1] DirectID
        uint32_t THRUPUT_ARB_EN              :1;      ///<BIT [2] THRUPUT_ARB_EN
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} QarbCfg_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD4
        uint32_t BUSY                        :1;      ///<BIT [1] Busy
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD3
        uint32_t EMPTY                       :1;      ///<BIT [4] Empty
        uint32_t IOQEMPTY                    :1;      ///<BIT [5] IoqEmpty
        uint32_t ADQEMPTY                    :1;      ///<BIT [6] AdqEmpty
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] RSVD2
        uint32_t DBSTATE                     :4;      ///<BIT [19:16] DbState
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] RSVD1
        uint32_t ARBSTATE                    :5;      ///<BIT [28:24] ArbState
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVD0
    } b;
} QarbEngStatus_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INITSTART                   :1;      ///<BIT [0] InitStart
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} NvmeQarbQsrmInit_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INITDONE                    :1;      ///<BIT [0] InitDone
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} NvmeQarbQsrmInitDone_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :3;      ///<BIT [2:0] Counter
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} QarbErrFifoCnt_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT0                     :7;      ///<BIT [6:0] Select0
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD0
        uint32_t SELECT1                     :7;      ///<BIT [14:8] Select1
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVD1
        uint32_t SELECT2                     :7;      ///<BIT [22:16] Select2
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVD2
        uint32_t SELECT3                     :7;      ///<BIT [30:24] Select3
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD3
    } b;
} QarbMonSel_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FUNCTIONID                  :6;      ///<BIT [5:0] FunctionID
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD
    } b;
} NvmeQarbArbInfoFid_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] Done
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} NvmeQarbArbInfoDone_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FID                         :6;      ///<BIT [5:0] FID
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD
    } b;
} NvmeQarbFunErrClr_t;

typedef struct
{
    QarbCfg_t qarbCfg;                                                      // 0x0 : QARB_CFG / QARB_CFG
    uint8_t rsvd4[8];                                                       // 0x4 : rsvd_4 / rsvd_4
    QarbEngStatus_t qarbEngStatus;                                          // 0xC : QARB_ENG_STATUS / QARB_ENG_STATUS
    NvmeQarbQsrmInit_t nvmeQarbQsrmInit;                                    // 0x10 : NVME_QARB_QSRM_INIT / NVME_QARB_QSRM_INIT
    NvmeQarbQsrmInitDone_t nvmeQarbQsrmInitDone;                            // 0x14 : NVME_QARB_QSRM_INIT_DONE / NVME_QARB_QSRM_INIT_DONE
    uint8_t rsvd18[8];                                                      // 0x18 : rsvd_18 / rsvd_18
    QarbErrFifoCnt_t qarbErrFifoCnt;                                        // 0x20 : QARB_ERR_FIFO_CNT / QARB_ERR_FIFO_CNT
    uint32_t qarbErrFifoDw[2];                                              // 0x24 : QARB_ERR_FIFO_DW0 / QARB_ERR_FIFO_DW0
    QarbMonSel_t qarbMonSel;                                                // 0x2C : QARB_MON_SEL / QARB_MON_SEL
    NvmeQarbArbInfoFid_t nvmeQarbArbInfoFid;                                // 0x30 : NVME_QARB_ARB_INFO_FID / NVME_QARB_ARB_INFO_FID
    uint32_t nvmeQarbArbInfo;                                               // 0x34 : NVME_QARB_ARB_INFO / NVME_QARB_ARB_INFO
    NvmeQarbArbInfoDone_t nvmeQarbArbInfoDone;                              // 0x38 : NVME_QARB_ARB_INFO_DONE / NVME_QARB_ARB_INFO_DONE
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    NvmeQarbFunErrClr_t nvmeQarbFunErrClr;                                  // 0x40 : NVME_QARB_FUN_ERR_CLR / NVME_QARB_FUN_ERR_CLR
} NvmeQarb_t;

COMPILE_ASSERT(offsetof(NvmeQarb_t,qarbCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,qarbEngStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbQsrmInit)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbQsrmInitDone)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,qarbErrFifoCnt)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,qarbErrFifoDw)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,qarbMonSel)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbArbInfoFid)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbArbInfo)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbArbInfoDone)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeQarb_t,nvmeQarbFunErrClr)==0x40,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeQarb_t rNvmeQarb; ///< 0x15014000
extern volatile NvmeQarb_t rNvmeQarbFpp; ///< 0xF5014000
