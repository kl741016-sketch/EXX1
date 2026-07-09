//-----------------------------------------------------------------------------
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
//! @brief Clock_and_PLL_Registers Registers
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
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] TEST_ANA
        uint32_t SPEED_OSC                   :2;      ///<BIT [5:4] SPEED_OSC
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] XTAL_RESERVE_IN
        uint32_t PU_XTL                      :1;      ///<BIT [16] PU_XTL
        uint32_t PU_OSC                      :1;      ///<BIT [17] PU_OSC
        uint32_t PU                          :1;      ///<BIT [18] PU
        uint32_t IXTAL                       :2;      ///<BIT [20:19] IXTAL
        uint32_t GAINX2                      :1;      ///<BIT [21] GAINX2
        uint32_t SEL_CLKDIG_DIV3             :2;      ///<BIT [23:22] SEL_CLKDIG_DIV3
        uint32_t SEL_CLKDIG_DIV2             :2;      ///<BIT [25:24] SEL_CLKDIG_DIV2
        uint32_t SEL_CLKDIG_DIV1             :2;      ///<BIT [27:26] SEL_CLKDIG_DIV1
        uint32_t SEL_CLKDIG_DIV0             :2;      ///<BIT [29:28] SEL_CLKDIG_DIV0
        uint32_t XTAL_OSC_BYPASS             :1;      ///<BIT [30] XTAL_OSC_BYPASS
        uint32_t AVDD1815_SEL                :1;      ///<BIT [31] AVDD1815_SEL
    } b;
} AnalogControl1_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] ANA_RESERVE_OUT
        uint32_t RESERVED                    :14;     ///<BIT [19:6] Reserved
        uint32_t ICC_ADJ                     :2;      ///<BIT [21:20] ICC_ADJ
        uint32_t IPP_ADJ                     :2;      ///<BIT [23:22] IPP_ADJ
        uint32_t RSVD_24_26                  :3;      ///<BIT [26:24] reserved
        uint32_t VREG_1P4V_SEL               :2;      ///<BIT [28:27] VREG_1P4V_SEL
        uint32_t VREG_0P9V_SEL_XTL           :3;      ///<BIT [31:29] VREG_0P9V_SEL_XTL
    } b;
} AnalogControl2_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLA_LOCK                   :1;      ///<BIT [0] PLLA_LOCK
        uint32_t RSVD_1                      :1;      ///<BIT [1] reserved
        uint32_t PLLA_CTUNE                  :2;      ///<BIT [3:2] PLLA_CTUNE
        uint32_t PLLA_CLK_DET_EN             :1;      ///<BIT [4] PLLA_CLK_DET_EN
        uint32_t PLLA_CLKOUT_SRC_SEL         :1;      ///<BIT [5] PLLA_CLKOUT_SRC_SEL
        uint32_t PLLA_CLKOUT_SE_GATE_EN      :1;      ///<BIT [6] PLLA_CLKOUT_SE_GATE_EN
        uint32_t PLLA_BYPASS_EN              :1;      ///<BIT [7] PLLA_BYPASS_EN
        uint32_t PLLA_BW_SEL                 :1;      ///<BIT [8] PLLA_BW_SEL
        uint32_t PLLA_AVDD1815_SEL           :1;      ///<BIT [9] PLLA_AVDD1815_SEL
        uint32_t PLLA_FBDIV                  :9;      ///<BIT [18:10] PLLA_FBDIV
        uint32_t PLLA_KVCO                   :4;      ///<BIT [22:19] PLLA_KVCO
        uint32_t PLLA_CLKOUT_SE_DIV_SEL      :9;      ///<BIT [31:23] PLLA_CLKOUT_SE_DIV_SEL
    } b;
} PllaControl1_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t PLLA_INTPI                  :4;      ///<BIT [4:1] PLLA_INTPI
        uint32_t PLLA_ICP                    :4;      ///<BIT [8:5] PLLA_ICP
        uint32_t PLLA_FREQ_OFFSET_VALID      :1;      ///<BIT [9] PLLA_FREQ_OFFSET_VALID
        uint32_t PLLA_FREQ_OFFSET_MODE_SEL   :1;      ///<BIT [10] PLLA_FREQ_OFFSET_MODE_SEL
        uint32_t PLLA_FREQ_OFFSET_EN         :1;      ///<BIT [11] PLLA_FREQ_OFFSET_EN
        uint32_t PLLA_FREQ_OFFSET            :17;     ///<BIT [28:12] PLLA_FREQ_OFFSET
        uint32_t PLLA_FD                     :3;      ///<BIT [31:29] PLLA_FD
    } b;
} PllaControl2_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] reserved
        uint32_t PLLA_RST                    :1;      ///<BIT [7] PLLA_RST
        uint32_t PLLA_RST_PI                 :1;      ///<BIT [8] PLLA_RST_PI
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] reserved
        uint32_t PLLA_REFDIV                 :9;      ///<BIT [25:17] PLLA_REFDIV
        uint32_t RSVD_26                     :1;      ///<BIT [26] reserved
        uint32_t PLLA_PI_LOOP_MD             :1;      ///<BIT [27] PLLA_PI_LOOP_MD
        uint32_t PLLA_PI_EN                  :1;      ///<BIT [28] PLLA_PI_EN
        uint32_t PLLA_INTPR                  :3;      ///<BIT [31:29] PLLA_INTPR
    } b;
} PllaControl3_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLA_SSC_RNGE               :13;     ///<BIT [12:0] PLLA_SSC_RNGE
        uint32_t PLLA_SSC_MD                 :1;      ///<BIT [13] PLLA_SSC_MD
        uint32_t PLLA_SSC_FREQ_DIV           :16;     ///<BIT [29:14] PLLA_SSC_FREQ_DIV
        uint32_t PLLA_SSC_CLK_EN             :1;      ///<BIT [30] PLLA_SSC_CLK_EN
        uint32_t PLLA_RST_SSC                :1;      ///<BIT [31] PLLA_RST_SSC
    } b;
} PllaControl4_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] PLLA_RESERVE_IN
        uint32_t PLLA_CLKOUT_DIFF_EN         :1;      ///<BIT [13] PLLA_CLKOUT_DIFF_EN
        uint32_t PLLA_CLKOUT_DIFF_DIV_SEL    :9;      ///<BIT [22:14] PLLA_CLKOUT_DIFF_DIV_SEL
        uint32_t PLLA_VDDM                   :2;      ///<BIT [24:23] PLLA_VDDM
        uint32_t PLLA_VDDL                   :3;      ///<BIT [27:25] PLLA_VDDL
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] PLLA_TEST_ANA
    } b;
} PllaControl5_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLB_LOCK                   :1;      ///<BIT [0] PLLB_LOCK
        uint32_t RSVD_1                      :1;      ///<BIT [1] reserved
        uint32_t PLLB_CTUNE                  :2;      ///<BIT [3:2] PLLB_CTUNE
        uint32_t PLLB_CLK_DET_EN             :1;      ///<BIT [4] PLLB_CLK_DET_EN
        uint32_t PLLB_CLKOUT_SRC_SEL         :1;      ///<BIT [5] PLLB_CLKOUT_SRC_SEL
        uint32_t PLLB_CLKOUT_SE_GATE_EN      :1;      ///<BIT [6] PLLB_CLKOUT_SE_GATE_EN
        uint32_t PLLB_BYPASS_EN              :1;      ///<BIT [7] PLLB_BYPASS_EN
        uint32_t PLLB_BW_SEL                 :1;      ///<BIT [8] PLLB_BW_SEL
        uint32_t PLLB_AVDD1815_SEL           :1;      ///<BIT [9] PLLB_AVDD1815_SEL
        uint32_t PLLB_FBDIV                  :9;      ///<BIT [18:10] PLLB_FBDIV
        uint32_t PLLB_KVCO                   :4;      ///<BIT [22:19] PLLB_KVCO
        uint32_t PLLB_CLKOUT_SE_DIV_SEL      :9;      ///<BIT [31:23] PLLB_CLKOUT_SE_DIV_SEL
    } b;
} PllbControl1_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t PLLB_INTPI                  :4;      ///<BIT [4:1] PLLB_INTPI
        uint32_t PLLB_ICP                    :4;      ///<BIT [8:5] PLLB_ICP
        uint32_t PLLB_FREQ_OFFSET_VALID      :1;      ///<BIT [9] PLLB_FREQ_OFFSET_VALID
        uint32_t PLLB_FREQ_OFFSET_MODE_SEL   :1;      ///<BIT [10] PLLB_FREQ_OFFSET_MODE_SEL
        uint32_t PLLB_FREQ_OFFSET_EN         :1;      ///<BIT [11] PLLB_FREQ_OFFSET_EN
        uint32_t PLLB_FREQ_OFFSET            :17;     ///<BIT [28:12] PLLB_FREQ_OFFSET
        uint32_t PLLB_FD                     :3;      ///<BIT [31:29] PLLB_FD
    } b;
} PllbControl2_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] reserved
        uint32_t PLLB_RST                    :1;      ///<BIT [7] PLLB_RST
        uint32_t PLLB_RST_PI                 :1;      ///<BIT [8] PLLB_RST_PI
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] reserved
        uint32_t PLLB_REFDIV                 :9;      ///<BIT [25:17] PLLB_REFDIV
        uint32_t RSVD_26                     :1;      ///<BIT [26] reserved
        uint32_t PLLB_PI_LOOP_MD             :1;      ///<BIT [27] PLLB_PI_LOOP_MD
        uint32_t PLLB_PI_EN                  :1;      ///<BIT [28] PLLB_PI_EN
        uint32_t PLLB_INTPR                  :3;      ///<BIT [31:29] PLLB_INTPR
    } b;
} PllbControl3_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLB_SSC_RNGE               :13;     ///<BIT [12:0] PLLB_SSC_RNGE
        uint32_t PLLB_SSC_MD                 :1;      ///<BIT [13] PLLB_SSC_MD
        uint32_t PLLB_SSC_FREQ_DIV           :16;     ///<BIT [29:14] PLLB_SSC_FREQ_DIV
        uint32_t PLLB_SSC_CLK_EN             :1;      ///<BIT [30] PLLB_SSC_CLK_EN
        uint32_t PLLB_RST_SSC                :1;      ///<BIT [31] PLLB_RST_SSC
    } b;
} PllbControl4_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] PLLB_RESERVE_IN
        uint32_t PLLB_CLKOUT_DIFF_EN         :1;      ///<BIT [13] PLLB_CLKOUT_DIFF_EN
        uint32_t PLLB_CLKOUT_DIFF_DIV_SEL    :9;      ///<BIT [22:14] PLLB_CLKOUT_DIFF_DIV_SEL
        uint32_t PLLB_VDDM                   :2;      ///<BIT [24:23] PLLB_VDDM
        uint32_t PLLB_VDDL                   :3;      ///<BIT [27:25] PLLB_VDDL
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] PLLB_TEST_ANA
    } b;
} PllbControl5_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLC_LOCK                   :1;      ///<BIT [0] PLLC_LOCK
        uint32_t RSVD_1                      :1;      ///<BIT [1] reserved
        uint32_t PLLC_CTUNE                  :2;      ///<BIT [3:2] PLLC_CTUNE
        uint32_t PLLC_CLK_DET_EN             :1;      ///<BIT [4] PLLC_CLK_DET_EN
        uint32_t PLLC_CLKOUT_SRC_SEL         :1;      ///<BIT [5] PLLC_CLKOUT_SRC_SEL
        uint32_t PLLC_CLKOUT_SE_GATE_EN      :1;      ///<BIT [6] PLLC_CLKOUT_SE_GATE_EN
        uint32_t PLLC_BYPASS_EN              :1;      ///<BIT [7] PLLC_BYPASS_EN
        uint32_t PLLC_BW_SEL                 :1;      ///<BIT [8] PLLC_BW_SEL
        uint32_t PLLC_AVDD1815_SEL           :1;      ///<BIT [9] PLLC_AVDD1815_SEL
        uint32_t PLLC_FBDIV                  :9;      ///<BIT [18:10] PLLC_FBDIV
        uint32_t PLLC_KVCO                   :4;      ///<BIT [22:19] PLLC_KVCO
        uint32_t PLLC_CLKOUT_SE_DIV_SEL      :9;      ///<BIT [31:23] PLLC_CLKOUT_SE_DIV_SEL
    } b;
} PllcControl1_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t PLLC_INTPI                  :4;      ///<BIT [4:1] PLLC_INTPI
        uint32_t PLLC_ICP                    :4;      ///<BIT [8:5] PLLC_ICP
        uint32_t PLLC_FREQ_OFFSET_VALID      :1;      ///<BIT [9] PLLC_FREQ_OFFSET_VALID
        uint32_t PLLC_FREQ_OFFSET_MODE_SEL   :1;      ///<BIT [10] PLLC_FREQ_OFFSET_MODE_SEL
        uint32_t PLLC_FREQ_OFFSET_EN         :1;      ///<BIT [11] PLLC_FREQ_OFFSET_EN
        uint32_t PLLC_FREQ_OFFSET            :17;     ///<BIT [28:12] PLLC_FREQ_OFFSET
        uint32_t PLLC_FD                     :3;      ///<BIT [31:29] PLLC_FD
    } b;
} PllcControl2_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] reserved
        uint32_t PLLC_RST                    :1;      ///<BIT [7] PLLC_RST
        uint32_t PLLC_RST_PI                 :1;      ///<BIT [8] PLLC_RST_PI
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] reserved
        uint32_t PLLC_REFDIV                 :9;      ///<BIT [25:17] PLLC_REFDIV
        uint32_t RESERVED                    :1;      ///<BIT [26] reserved
        uint32_t PLLC_PI_LOOP_MD             :1;      ///<BIT [27] PLLC_PI_LOOP_MD
        uint32_t PLLC_PI_EN                  :1;      ///<BIT [28] PLLC_PI_EN
        uint32_t PLLC_INTPR                  :3;      ///<BIT [31:29] PLLC_INTPR
    } b;
} PllcControl3_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLC_SSC_RNGE               :13;     ///<BIT [12:0] PLLC_SSC_RNGE
        uint32_t PLLC_SSC_MD                 :1;      ///<BIT [13] PLLC_SSC_MD
        uint32_t PLLC_SSC_FREQ_DIV           :16;     ///<BIT [29:14] PLLC_SSC_FREQ_DIV
        uint32_t PLLC_SSC_CLK_EN             :1;      ///<BIT [30] PLLC_SSC_CLK_EN
        uint32_t PLLC_RST_SSC                :1;      ///<BIT [31] PLLC_RST_SSC
    } b;
} PllcControl4_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] PLLC_RESERVE_IN
        uint32_t PLLC_CLKOUT_DIFF_EN         :1;      ///<BIT [13] PLLC_CLKOUT_DIFF_EN
        uint32_t PLLC_CLKOUT_DIFF_DIV_SEL    :9;      ///<BIT [22:14] PLLC_CLKOUT_DIFF_DIV_SEL
        uint32_t PLLC_VDDM                   :2;      ///<BIT [24:23] PLLC_VDDM
        uint32_t PLLC_VDDL                   :3;      ///<BIT [27:25] PLLC_VDDL
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] PLLC_TEST_ANA
    } b;
} PllcControl5_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLD_LOCK                   :1;      ///<BIT [0] PLLD_LOCK
        uint32_t RSVD_1                      :1;      ///<BIT [1] reserved
        uint32_t PLLD_CTUNE                  :2;      ///<BIT [3:2] PLLD_CTUNE
        uint32_t PLLD_CLK_DET_EN             :1;      ///<BIT [4] PLLD_CLK_DET_EN
        uint32_t PLLD_CLKOUT_SRC_SEL         :1;      ///<BIT [5] PLLD_CLKOUT_SRC_SEL
        uint32_t PLLD_CLKOUT_SE_GATE_EN      :1;      ///<BIT [6] PLLD_CLKOUT_SE_GATE_EN
        uint32_t PLLD_BYPASS_EN              :1;      ///<BIT [7] PLLD_BYPASS_EN
        uint32_t PLLD_BW_SEL                 :1;      ///<BIT [8] PLLD_BW_SEL
        uint32_t PLLD_AVDD1815_SEL           :1;      ///<BIT [9] PLLD_AVDD1815_SEL
        uint32_t PLLD_FBDIV                  :9;      ///<BIT [18:10] PLLD_FBDIV
        uint32_t PLLD_KVCO                   :4;      ///<BIT [22:19] PLLD_KVCO
        uint32_t PLLD_CLKOUT_SE_DIV_SEL      :9;      ///<BIT [31:23] PLLD_CLKOUT_SE_DIV_SEL
    } b;
} PlldControl1_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t PLLD_INTPI                  :4;      ///<BIT [4:1] PLLD_INTPI
        uint32_t PLLD_ICP                    :4;      ///<BIT [8:5] PLLD_ICP
        uint32_t PLLD_FREQ_OFFSET_VALID      :1;      ///<BIT [9] PLLD_FREQ_OFFSET_VALID
        uint32_t PLLD_FREQ_OFFSET_MODE_SEL   :1;      ///<BIT [10] PLLD_FREQ_OFFSET_MODE_SEL
        uint32_t PLLD_FREQ_OFFSET_EN         :1;      ///<BIT [11] PLLD_FREQ_OFFSET_EN
        uint32_t PLLD_FREQ_OFFSET            :17;     ///<BIT [28:12] PLLD_FREQ_OFFSET
        uint32_t PLLD_FD                     :3;      ///<BIT [31:29] PLLD_FD
    } b;
} PlldControl2_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] reserved
        uint32_t PLLD_RST                    :1;      ///<BIT [7] PLLD_RST
        uint32_t PLLD_RST_PI                 :1;      ///<BIT [8] PLLD_RST_PI
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] reserved
        uint32_t PLLD_REFDIV                 :9;      ///<BIT [25:17] PLLD_REFDIV
        uint32_t RSVD_26                     :1;      ///<BIT [26] reserved
        uint32_t PLLD_PI_LOOP_MD             :1;      ///<BIT [27] PLLD_PI_LOOP_MD
        uint32_t PLLD_PI_EN                  :1;      ///<BIT [28] PLLD_PI_EN
        uint32_t PLLD_INTPR                  :3;      ///<BIT [31:29] PLLD_INTPR
    } b;
} PlldControl3_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLLD_SSC_RNGE               :13;     ///<BIT [12:0] PLLD_SSC_RNGE
        uint32_t PLLD_SSC_MD                 :1;      ///<BIT [13] PLLD_SSC_MD
        uint32_t PLLD_SSC_FREQ_DIV           :16;     ///<BIT [29:14] PLLD_SSC_FREQ_DIV
        uint32_t PLLD_SSC_CLK_EN             :1;      ///<BIT [30] PLLD_SSC_CLK_EN
        uint32_t PLLD_RST_SSC                :1;      ///<BIT [31] PLLD_RST_SSC
    } b;
} PlldControl4_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] PLLD_RESERVE_IN
        uint32_t PLLD_CLKOUT_DIFF_EN         :1;      ///<BIT [13] PLLD_CLKOUT_DIFF_EN
        uint32_t PLLD_CLKOUT_DIFF_DIV_SEL    :9;      ///<BIT [22:14] PLLD_CLKOUT_DIFF_DIV_SEL
        uint32_t PLLD_VDDM                   :2;      ///<BIT [24:23] PLLD_VDDM
        uint32_t PLLD_VDDL                   :3;      ///<BIT [27:25] PLLD_VDDL
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] PLLD_TEST_ANA
    } b;
} PlldControl5_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_CLK_DIS                 :1;      ///<BIT [0] fct_clk_dis
        uint32_t DDR_MCK_DIS                 :1;      ///<BIT [1] ddr_mck_dis
        uint32_t RSVD_2_5                    :4;      ///<BIT [5:2] RESERVED
        uint32_t COUNTER_CLK_DIS             :1;      ///<BIT [6] counter_clk_dis
        uint32_t UART_CLK_DIS                :1;      ///<BIT [7] uart_clk_dis
        uint32_t CPUCS_CLK_DIS               :1;      ///<BIT [8] cpucs_clk_dis
        uint32_t SYSAXI_CLK_DIS              :1;      ///<BIT [9] sysaxi_clk_dis
        uint32_t PCIAXI_CLK_DIS              :1;      ///<BIT [10] pciaxi_clk_dis
        uint32_t NVME_CLK_DIS                :1;      ///<BIT [11] nvme_clk_dis
        uint32_t LDPC_CLK_DIS                :1;      ///<BIT [12] ldpc_clk_dis
        uint32_t MCU_CLK_DIS                 :1;      ///<BIT [13] mcu_clk_dis
        uint32_t DSM_CLK_DIS                 :1;      ///<BIT [14] dsm_clk_dis
        uint32_t BCM_CLK_DIS                 :1;      ///<BIT [15] bcm_clk_dis
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] RESERVED
        uint32_t TRACE_CLK_DIS               :1;      ///<BIT [20] trace_clk_dis
        uint32_t ECC_CLK_DIS                 :1;      ///<BIT [21] ecc_clk_dis
        uint32_t CPUC1_CLK_DIS               :1;      ///<BIT [22] cpuc1_clk_dis
        uint32_t CPUC0_CLK_DIS               :1;      ///<BIT [23] cpuc0_clk_dis
        uint32_t RSVD_24_29                  :6;      ///<BIT [29:24] RESERVED
        uint32_t OSC_0P5M_CLK_DIS            :1;      ///<BIT [30] osc_0p5m_clk_dis
        uint32_t AVS_CLK_DIS                 :1;      ///<BIT [31] avs_clk_dis
    } b;
} ClockDisableControl0_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCLK_0_DIS                  :1;      ///<BIT [0] fclk_0_dis
        uint32_t FCLK_1_DIS                  :1;      ///<BIT [1] fclk_1_dis
        uint32_t FCLK_2_DIS                  :1;      ///<BIT [2] fclk_2_dis
        uint32_t FCLK_3_DIS                  :1;      ///<BIT [3] fclk_3_dis
        uint32_t FCLK_4_DIS                  :1;      ///<BIT [4] fclk_4_dis
        uint32_t FCLK_5_DIS                  :1;      ///<BIT [5] fclk_5_dis
        uint32_t FCLK_6_DIS                  :1;      ///<BIT [6] fclk_6_dis
        uint32_t FCLK_7_DIS                  :1;      ///<BIT [7] fclk_7_dis
        uint32_t FCLK_8_DIS                  :1;      ///<BIT [8] fclk_8_dis
        uint32_t FCLK_9_DIS                  :1;      ///<BIT [9] fclk_9_dis
        uint32_t FCLK_10_DIS                 :1;      ///<BIT [10] fclk_10_dis
        uint32_t FCLK_11_DIS                 :1;      ///<BIT [11] fclk_11_dis
        uint32_t FCLK_12_DIS                 :1;      ///<BIT [12] fclk_12_dis
        uint32_t FCLK_13_DIS                 :1;      ///<BIT [13] fclk_13_dis
        uint32_t FCLK_14_DIS                 :1;      ///<BIT [14] fclk_14_dis
        uint32_t FCLK_15_DIS                 :1;      ///<BIT [15] fclk_15_dis
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] RESERVED
        uint32_t CKGEN_MON_DIS               :1;      ///<BIT [31] ckgen_mon_dis
    } b;
} ClockDisableControl1_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_X4_BUTTON_RST          :1;      ///<BIT [0] PCIE_X4_BUTTON_RST
        uint32_t PCIE_X4_COLD_RST            :1;      ///<BIT [1] PCIE_X4_COLD_RST
        uint32_t RSVD_2                      :1;      ///<BIT [2] PCIE_X4_WARM_TO_COLD_RST_EN
        uint32_t PCIE_X2_BUTTON_RST          :1;      ///<BIT [3] PCIE_X2_BUTTON_RST
        uint32_t PCIE_X2_COLD_RST            :1;      ///<BIT [4] PCIE_X2_COLD_RST
        uint32_t RSVD_5                      :1;      ///<BIT [5] PCIE_X2_WARM_TO_COLD_RST_EN
        uint32_t PHY_100_PCORE_CLK_SEL       :1;      ///<BIT [6] PHY_100_PCORE_CLK_SEL
        uint32_t PCIE_AON_X4_X2_SEL          :1;      ///<BIT [7] PCIE_AON_X4_X2_SEL
        uint32_t PCIE_REFCLK_OUT_SEL         :1;      ///<BIT [8] PCIE_REFCLK_OUT_SEL
        uint32_t PCIE_WDT_MTX_RST            :1;      ///<BIT [9] PCIE_WDT_MTX_RST
        uint32_t RSVD_10                     :1;      ///<BIT [10] disable_l0s_fix
        uint32_t WDT_RST_SEL                 :1;      ///<BIT [11] WDT_RST_SEL
        uint32_t RSVD_12_23                  :12;     ///<BIT [23:12] RSVD
        uint32_t PHY_OFFSET_EN_ENABLE        :1;      ///<BIT [24] PHY_OFFSET_EN_ENABLE
        uint32_t CLKREQ_OFFSET_EN_ENABLE     :1;      ///<BIT [25] CLKREQ_OFFSET_EN_ENABLE
        uint32_t PCIE_P1_CLK_DIS             :1;      ///<BIT [26] PCIE_P1_CLK_DIS
        uint32_t RSVD_27_29                  :3;      ///<BIT [29:27] RSVD
        uint32_t BIFUR_SEL_LATCH             :1;      ///<BIT [30] BIFUR_SEL_LATCH
        uint32_t BIFUR_SEL_IN                :1;      ///<BIT [31] BIFUR_SEL_IN
    } b;
} PcieResetControl_t;

/// @brief 0x9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_OSC_CLK_SEL             :1;      ///<BIT [0] fct_osc_clk_sel
        uint32_t DDR_PHY_OSC_CLK_SEL         :1;      ///<BIT [1] ddr_phy_osc_clk_sel
        uint32_t RSVD_2_5                    :4;      ///<BIT [5:2] RESERVED
        uint32_t COUNTER_OSC_CLK_SEL         :1;      ///<BIT [6] counter_osc_clk_sel
        uint32_t UART_OSC_CLK_SEL            :1;      ///<BIT [7] uart_osc_clk_sel
        uint32_t CPUCS_OSC_CLK_SEL           :1;      ///<BIT [8] cpucs_osc_clk_sel
        uint32_t SYSAXI_OSC_CLK_SEL          :1;      ///<BIT [9] sysaxi_osc_clk_sel
        uint32_t PCIAXI_OSC_CLK_SEL          :1;      ///<BIT [10] pciaxi_osc_clk_sel
        uint32_t NVME_OSC_CLK_SEL            :1;      ///<BIT [11] nvme_osc_clk_sel
        uint32_t LDPC_OSC_CLK_SEL            :1;      ///<BIT [12] ldpc_osc_clk_sel
        uint32_t MCU_OSC_CLK_SEL             :1;      ///<BIT [13] mcu_osc_clk_sel
        uint32_t DSM_OSC_CLK_SEL             :1;      ///<BIT [14] dsm_osc_clk_sel
        uint32_t BCM_OSC_CLK_SEL             :1;      ///<BIT [15] bcm_osc_clk_sel
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] RESERVED
        uint32_t TRACE_OSC_CLK_SEL           :1;      ///<BIT [20] trace_osc_clk_sel
        uint32_t ECC_OSC_CLK_SEL             :1;      ///<BIT [21] ecc_osc_clk_sel
        uint32_t CPUC1_OSC_CLK_SEL           :1;      ///<BIT [22] cpuc1_osc_clk_sel
        uint32_t CPUC0_OSC_CLK_SEL           :1;      ///<BIT [23] cpuc0_osc_clk_sel
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RESERVED
    } b;
} ClockSelectionControl_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIAXI_CLKDIV_SEL           :3;      ///<BIT [2:0] pciaxi_clkdiv_sel
        uint32_t NVME_CLKDIV_SEL             :3;      ///<BIT [5:3] nvme_clkdiv_sel
        uint32_t LDPC_CLKDIV_SEL             :3;      ///<BIT [8:6] ldpc_clkdiv_sel
        uint32_t MCU_CLKDIV_SEL              :3;      ///<BIT [11:9] mcu_clkdiv_sel
        uint32_t DSM_CLKDIV_SEL              :3;      ///<BIT [14:12] dsm_clkdiv_sel
        uint32_t BCM_CLKDIV_SEL              :3;      ///<BIT [17:15] bcm_clkdiv_sel
        uint32_t TRACE_CLKDIV_SEL            :3;      ///<BIT [20:18] trace_clkdiv_sel
        uint32_t ECC_CLKDIV_SEL              :3;      ///<BIT [23:21] ecc_clkdiv_sel
        uint32_t CPUC1_CLKDIV_SEL            :3;      ///<BIT [26:24] cpuc1_clkdiv_sel
        uint32_t CPUC0_CLKDIV_SEL            :3;      ///<BIT [29:27] cpuc0_clkdiv_sel
        uint32_t OSC_DIV_SEL                 :2;      ///<BIT [31:30] osc_div_sel
    } b;
} ClockDividerControl0_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_OSC_CLK_DIV_SEL        :2;      ///<BIT [1:0] pcie_osc_clk_div_sel
        uint32_t OSC_0P5M_CLKDIV_SEL2        :3;      ///<BIT [4:2] osc_0p5m_clkdiv_sel2
        uint32_t OSC_0P5M_CLKDIV_SEL1        :3;      ///<BIT [7:5] osc_0p5m_clkdiv_sel1
        uint32_t OSC_0P5M_CLKDIV_SEL0        :3;      ///<BIT [10:8] osc_0p5m_clkdiv_sel0
        uint32_t RSVD_11_19                  :9;      ///<BIT [19:11] RESERVED
        uint32_t COUNTER_CLKDIV_SEL          :3;      ///<BIT [22:20] counter_clkdiv_sel
        uint32_t UART_CLKDIV_SEL             :3;      ///<BIT [25:23] uart_clkdiv_sel
        uint32_t CPUCS_CLKDIV_SEL            :3;      ///<BIT [28:26] cpucs_clkdiv_sel
        uint32_t SYSAXI_CLKDIV_SEL           :3;      ///<BIT [31:29] sysaxi_clkdiv_sel
    } b;
} ClockDividerControl1_t;

/// @brief 0xA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] RESERVED
        uint32_t COUNTER_TBG_SEL             :1;      ///<BIT [6] counter_tbg_sel
        uint32_t UART_TBG_SEL                :1;      ///<BIT [7] uart_tbg_sel
        uint32_t CPUCS_TBG_SEL               :1;      ///<BIT [8] cpucs_tbg_sel
        uint32_t SYSAXI_TBG_SEL              :1;      ///<BIT [9] sysaxi_tbg_sel
        uint32_t PCIAXI_TBG_SEL              :1;      ///<BIT [10] pciaxi_tbg_sel
        uint32_t NVME_TBG_SEL                :1;      ///<BIT [11] nvme_tbg_sel
        uint32_t LDPC_TBG_SEL                :1;      ///<BIT [12] ldpc_tbg_sel
        uint32_t MCU_TBG_SEL                 :1;      ///<BIT [13] mcu_tbg_sel
        uint32_t DSM_TBG_SEL                 :1;      ///<BIT [14] dsm_tbg_sel
        uint32_t BCM_TBG_SEL                 :1;      ///<BIT [15] bcm_tbg_sel
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] RESERVED
        uint32_t TRACE_TBG_SEL               :1;      ///<BIT [20] trace_tbg_sel
        uint32_t ECC_TBG_SEL                 :1;      ///<BIT [21] ecc_tbg_sel
        uint32_t CPUC1_TBG_SEL               :1;      ///<BIT [22] cpuc1_tbg_sel
        uint32_t CPUC0_TBG_SEL               :1;      ///<BIT [23] cpuc0_tbg_sel
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RESERVED
    } b;
} TbgSelection_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TBG_D_DIV_RST               :1;      ///<BIT [0] tbg_d_div_rst
        uint32_t TBG_C_DIV_RST               :1;      ///<BIT [1] tbg_c_div_rst
        uint32_t TBG_B_DIV_RST               :1;      ///<BIT [2] tbg_b_div_rst
        uint32_t TBG_A_DIV_RST               :1;      ///<BIT [3] tbg_a_div_rst
        uint32_t TBG_D_DIS                   :1;      ///<BIT [4] tbg_d_dis
        uint32_t TBG_C_DIS                   :1;      ///<BIT [5] tbg_c_dis
        uint32_t TBG_B_DIS                   :1;      ///<BIT [6] tbg_b_dis
        uint32_t TBG_A_DIS                   :1;      ///<BIT [7] tbg_a_dis
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} TbgController_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_0_CK_RX_RDY_INT_R_MSK  :1;      ///<BIT [0] PCIE_0_CK_RX_RDY_INT_R_MSK
        uint32_t PCIE_0_CK_RX_RDY_R_INT      :1;      ///<BIT [1] PCIE_0_CK_RX_RDY_R_INT
        uint32_t PCIE_0_CK_RX_RDY_INT_F_MSK  :1;      ///<BIT [2] PCIE_0_CK_RX_RDY_INT_F_MSK
        uint32_t PCIE_0_CK_RX_RDY_F_INT      :1;      ///<BIT [3] PCIE_0_CK_RX_RDY_F_INT
        uint32_t PCIE_0_CK_RX_RDY_RAW        :1;      ///<BIT [4] PCIE_0_CK_RX_RDY_RAW
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] Reserved
        uint32_t PCIE_1_CK_RX_RDY_INT_R_MSK  :1;      ///<BIT [16] PCIE_1_CK_RX_RDY_INT_R_MSK
        uint32_t PCIE_1_CK_RX_RDY_R_INT      :1;      ///<BIT [17] PCIE_1_CK_RX_RDY_R_INT
        uint32_t PCIE_1_CK_RX_RDY_INT_F_MSK  :1;      ///<BIT [18] PCIE_1_CK_RX_RDY_INT_F_MSK
        uint32_t PCIE_1_CK_RX_RDY_F_INT      :1;      ///<BIT [19] PCIE_1_CK_RX_RDY_F_INT
        uint32_t PCIE_1_CK_RX_RDY_RAW        :1;      ///<BIT [20] PCIE_1_CK_RX_RDY_RAW
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} PcieRefclkControl_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] PCIE_0_ADDER_RX_SEL
        uint32_t PCIE_0_CLKOUT_DIG_DIV_SEL   :2;      ///<BIT [2:1] PCIE_0_CLKOUT_DIG_DIV_SEL
        uint32_t PCIE_0_DELAY_RX_SEL         :2;      ///<BIT [4:3] PCIE_0_DELAY_RX_SEL
        uint32_t PCIE_0_DET_RX_MODE          :1;      ///<BIT [5] PCIE_0_DET_RX_MODE
        uint32_t PCIE_0_DIV_RX               :6;      ///<BIT [11:6] PCIE_0_DIV_RX
        uint32_t PCIE_0_GLITCH_RX_SEL        :1;      ///<BIT [12] PCIE_0_GLITCH_RX_SEL
        uint32_t RSVD_13                     :1;      ///<BIT [13] Reserved
        uint32_t PCIE_0_PU_OSC               :1;      ///<BIT [14] PCIE_0_PU_OSC
        uint32_t PCIE_0_RANGE_RX_SEL         :1;      ///<BIT [15] PCIE_0_RANGE_RX_SEL
        uint32_t PCIE_0_RESERVE_IN           :8;      ///<BIT [23:16] PCIE_0_RESERVE_IN
        uint32_t PCIE_0_RX_CLKDET_MODE       :1;      ///<BIT [24] PCIE_0_RX_CLKDET_MODE
        uint32_t PCIE_0_RX_HYSTERSIS_EN      :1;      ///<BIT [25] PCIE_0_RX_HYSTERSIS_EN
        uint32_t PCIE_0_RX_LOWPOWER_MODE     :1;      ///<BIT [26] PCIE_0_RX_LOWPOWER_MODE
        uint32_t PCIE_0_SPEED_OSC            :2;      ///<BIT [28:27] PCIE_0_SPEED_OSC
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] Reserved
        uint32_t PCIE_0_GLITCH_RX_SEL_1      :1;      ///<BIT [31] PCIE_0_GLITCH_RX_SEL_1
    } b;
} Pcie0RefClockControl_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] PCIE_1_ADDER_RX_SEL
        uint32_t PCIE_1_CLKOUT_DIG_DIV_SEL   :2;      ///<BIT [2:1] PCIE_1_CLKOUT_DIG_DIV_SEL
        uint32_t PCIE_1_DELAY_RX_SEL         :2;      ///<BIT [4:3] PCIE_1_DELAY_RX_SEL
        uint32_t PCIE_1_DET_RX_MODE          :1;      ///<BIT [5] PCIE_1_DET_RX_MODE
        uint32_t PCIE_1_DIV_RX               :6;      ///<BIT [11:6] PCIE_1_DIV_RX
        uint32_t PCIE_1_GLITCH_RX_SEL        :1;      ///<BIT [12] PCIE_1_GLITCH_RX_SEL
        uint32_t RSVD_13                     :1;      ///<BIT [13] Reserved
        uint32_t PCIE_1_PU_OSC               :1;      ///<BIT [14] PCIE_1_PU_OSC
        uint32_t PCIE_1_RANGE_RX_SEL         :1;      ///<BIT [15] PCIE_1_RANGE_RX_SEL
        uint32_t PCIE_1_RESERVE_IN           :8;      ///<BIT [23:16] PCIE_1_RESERVE_IN
        uint32_t PCIE_1_RX_CLKDET_MODE       :1;      ///<BIT [24] PCIE_1_RX_CLKDET_MODE
        uint32_t PCIE_1_RX_HYSTERSIS_EN      :1;      ///<BIT [25] PCIE_1_RX_HYSTERSIS_EN
        uint32_t PCIE_1_RX_LOWPOWER_MODE     :1;      ///<BIT [26] PCIE_1_RX_LOWPOWER_MODE
        uint32_t PCIE_1_SPEED_OSC            :2;      ///<BIT [28:27] PCIE_1_SPEED_OSC
        uint32_t RESERVED                    :2;      ///<BIT [30:29] Reserved
        uint32_t PCIE_1_GLITCH_RX_SEL_1      :1;      ///<BIT [31] PCIE_1_GLITCH_RX_SEL_1
    } b;
} Pcie1RefClockControl_t;

typedef struct
{
    AnalogControl1_t analogControl1;                                        // 0x0 : Analog_Control_1 / Analog Control 1
    AnalogControl2_t analogControl2;                                        // 0x4 : Analog_Control_2 / Analog Control 2
    uint8_t rsvd8[8];                                                       // 0x8 : rsvd_8 / rsvd_8
    PllaControl1_t pllaControl1;                                            // 0x10 : PLLA_Control_1 / PLLA Control 1
    PllaControl2_t pllaControl2;                                            // 0x14 : PLLA_Control_2 / PLLA Control 2
    PllaControl3_t pllaControl3;                                            // 0x18 : PLLA_Control_3 / PLLA Control 3
    PllaControl4_t pllaControl4;                                            // 0x1C : PLLA_Control_4 / PLLA Control 4
    PllaControl5_t pllaControl5;                                            // 0x20 : PLLA_Control_5 / PLLA Control 5
    uint8_t rsvd24[12];                                                     // 0x24 : rsvd_24 / rsvd_24
    PllbControl1_t pllbControl1;                                            // 0x30 : PLLB_Control_1 / PLLB Control 1
    PllbControl2_t pllbControl2;                                            // 0x34 : PLLB_Control_2 / PLLB Control 2
    PllbControl3_t pllbControl3;                                            // 0x38 : PLLB_Control_3 / PLLB Control 3
    PllbControl4_t pllbControl4;                                            // 0x3C : PLLB_Control_4 / PLLB Control 4
    PllbControl5_t pllbControl5;                                            // 0x40 : PLLB_Control_5 / PLLB Control 5
    uint8_t rsvd44[12];                                                     // 0x44 : rsvd_44 / rsvd_44
    PllcControl1_t pllcControl1;                                            // 0x50 : PLLC_Control_1 / PLLC Control 1
    PllcControl2_t pllcControl2;                                            // 0x54 : PLLC_Control_2 / PLLC Control 2
    PllcControl3_t pllcControl3;                                            // 0x58 : PLLC_Control_3 / PLLC Control 3
    PllcControl4_t pllcControl4;                                            // 0x5C : PLLC_Control_4 / PLLC Control 4
    PllcControl5_t pllcControl5;                                            // 0x60 : PLLC_Control_5 / PLLC Control 5
    uint8_t rsvd64[12];                                                     // 0x64 : rsvd_64 / rsvd_64
    PlldControl1_t plldControl1;                                            // 0x70 : PLLD_Control_1 / PLLD Control 1
    PlldControl2_t plldControl2;                                            // 0x74 : PLLD_Control_2 / PLLD_Control_2
    PlldControl3_t plldControl3;                                            // 0x78 : PLLD_Control_3 / PLLD_Control_3
    PlldControl4_t plldControl4;                                            // 0x7C : PLLD_Control_4 / PLLD Control 4
    PlldControl5_t plldControl5;                                            // 0x80 : PLLD_Control_5 / PLLD Control 5
    uint8_t rsvd84[12];                                                     // 0x84 : rsvd_84 / rsvd_84
    ClockDisableControl0_t clockDisableControl0;                            // 0x90 : Clock_Disable_Control_0 / Clock Disable Control 0
    ClockDisableControl1_t clockDisableControl1;                            // 0x94 : Clock_Disable_Control_1 / Clock Disable Control 1
    PcieResetControl_t pcieResetControl;                                    // 0x98 : PCIe_Reset_Control / PCIe Reset Control
    ClockSelectionControl_t clockSelectionControl;                          // 0x9C : Clock_Selection_Control / Clock Selection Control
    ClockDividerControl0_t clockDividerControl0;                            // 0xA0 : Clock_Divider_Control_0 / Clock Divider Control 0
    ClockDividerControl1_t clockDividerControl1;                            // 0xA4 : Clock_Divider_Control_1 / Clock Divider Control 1
    TbgSelection_t tbgSelection;                                            // 0xA8 : TBG_Selection / TBG Selection
    TbgController_t tbgController;                                          // 0xAC : TBG_Controller / TBG Controller
    uint8_t rsvdB0[80];                                                     // 0xB0 : rsvd_b0 / rsvd_b0
    uint32_t clockPllReserved;                                              // 0x100 : RESERVED / RESERVED
    PcieRefclkControl_t pcieRefclkControl;                                  // 0x104 : PCIE_REFCLK_Control / PCIe REFCLK_Control
    Pcie0RefClockControl_t pcie0RefClockControl[2];                         // 0x108 : PCIE_0_Ref_Clock_Control / PCIE_0_Ref_Clock_Control
} ClockAndPll_t;

COMPILE_ASSERT(offsetof(ClockAndPll_t,analogControl1)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,analogControl2)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllaControl1)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllaControl2)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllaControl3)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllaControl4)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllaControl5)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllbControl1)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllbControl2)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllbControl3)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllbControl4)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllbControl5)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllcControl1)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllcControl2)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllcControl3)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllcControl4)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pllcControl5)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,plldControl1)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,plldControl2)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,plldControl3)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,plldControl4)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,plldControl5)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockDisableControl0)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockDisableControl1)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pcieResetControl)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockSelectionControl)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockDividerControl0)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockDividerControl1)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,tbgSelection)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,tbgController)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,clockPllReserved)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(ClockAndPll_t,pcieRefclkControl)==0x104,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile ClockAndPll_t rClockAndPll; ///< 0x10112000
