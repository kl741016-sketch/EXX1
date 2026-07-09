#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.3.3.788f7e5
//
//! @file
//! @brief  Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//SETM_12G_2TX_PHY_12FFC_R1p0_RegMidas Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t G1_TX_EM_PRE_CTRL_LANE_3_0  :4;      ///<BIT [3:0] G1_TX_EM_PRE_CTRL_LANE_3_0
        uint32_t G2_TX_EM_PRE_CTRL_LANE_3_0  :4;      ///<BIT [7:4] G2_TX_EM_PRE_CTRL_LANE_3_0
        uint32_t G3_TX_EM_PRE_CTRL_LANE_3_0  :4;      ///<BIT [11:8] G3_TX_EM_PRE_CTRL_LANE_3_0
        uint32_t G4_TX_EM_PRE_CTRL_LANE_3_0  :4;      ///<BIT [15:12] G4_TX_EM_PRE_CTRL_LANE_3_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} GenTableRegister1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t IDLE_SYNC_EN_LANE           :1;      ///<BIT [1] IDLE_SYNC_EN_LANE
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} PmControl0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PT_USER_PATTERN_LANE_63_48  :16;     ///<BIT [15:0] PT_USER_PATTERN_LANE_63_48
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} UserDefinedPattern3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t G1_TX_SSC_EN                :1;      ///<BIT [7] G1_TX_SSC_EN
        uint32_t RSVD_8_14                   :7;      ///<BIT [14:8] rsvd_8_14
        uint32_t G2_TX_SSC_EN                :1;      ///<BIT [15] G2_TX_SSC_EN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} GenTableRegister4_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t G1_TX_SLEWRATE_EN_LANE_1_0  :2;      ///<BIT [1:0] G1_TX_SLEWRATE_EN_LANE_1_0
        uint32_t G1_TX_SLEWCTRL0_LANE_1_0    :2;      ///<BIT [3:2] G1_TX_SLEWCTRL0_LANE_1_0
        uint32_t G1_TX_SLEWCTRL1_LANE_1_0    :2;      ///<BIT [5:4] G1_TX_SLEWCTRL1_LANE_1_0
        uint32_t G1_BEACON_EN_DELAY_LANE_1_0 :2;      ///<BIT [7:6] G1_BEACON_EN_DELAY_LANE_1_0
        uint32_t G2_TX_SLEWRATE_EN_LANE_1_0  :2;      ///<BIT [9:8] G2_TX_SLEWRATE_EN_LANE_1_0
        uint32_t G2_TX_SLEWCTRL0_LANE_1_0    :2;      ///<BIT [11:10] G2_TX_SLEWCTRL0_LANE_1_0
        uint32_t G2_TX_SLEWCTRL1_LANE_1_0    :2;      ///<BIT [13:12] G2_TX_SLEWCTRL1_LANE_1_0
        uint32_t G2_BEACON_EN_DELAY_LANE_1_0 :2;      ///<BIT [15:14] G2_BEACON_EN_DELAY_LANE_1_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} GenTableRegister6_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CALEN_VDDA_TXPRE_FORCE      :1;      ///<BIT [0] CALEN_VDDA_TXPRE_FORCE
        uint32_t CALEN_VDDA_TXPRE            :1;      ///<BIT [1] CALEN_VDDA_TXPRE
        uint32_t CALEN_VDDA_TXDATA_FORCE     :1;      ///<BIT [2] CALEN_VDDA_TXDATA_FORCE
        uint32_t CALEN_VDDA_TXDATA           :1;      ///<BIT [3] CALEN_VDDA_TXDATA
        uint32_t CALEN_VDDA_TXCLK_FORCE      :1;      ///<BIT [4] CALEN_VDDA_TXCLK_FORCE
        uint32_t CALEN_VDDA_TXCLK            :1;      ///<BIT [5] CALEN_VDDA_TXCLK
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} VddCalibrationControl6_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELLV_TXCLK_EXT_4_0         :5;      ///<BIT [4:0] SELLV_TXCLK_EXT_4_0
        uint32_t SELLV_TXDATA_EXT_4_0        :5;      ///<BIT [9:5] SELLV_TXDATA_EXT_4_0
        uint32_t SELLV_PLLCLK_4_0            :5;      ///<BIT [14:10] SELLV_PLLCLK_4_0
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} VddCalibrationControl2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PT_USER_PATTERN_LANE_15_0   :16;     ///<BIT [15:0] PT_USER_PATTERN_LANE_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} Setm12g2txPhy12ffcR1p0RegmidasUserDefinedPattern0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CID1_3_0                    :4;      ///<BIT [3:0] CID1_3_0
        uint32_t CID1_7_4                    :4;      ///<BIT [7:4] CID1_7_4
        uint32_t CID0_3_0                    :4;      ///<BIT [11:8] CID0_3_0
        uint32_t CID0_7_4                    :4;      ///<BIT [15:12] CID0_7_4
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} ChipId0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t SEL_BITS                    :1;      ///<BIT [2] SEL_BITS
        uint32_t USE_MAX_PLL_RATE            :1;      ///<BIT [3] USE_MAX_PLL_RATE
        uint32_t PHY_GEN_MAX_1_0             :2;      ///<BIT [5:4] PHY_GEN_MAX_1_0
        uint32_t PHY_ISOLATE_MODE            :1;      ///<BIT [6] PHY_ISOLATE_MODE
        uint32_t BROADCAST                   :1;      ///<BIT [7] BROADCAST
        uint32_t LANE_SEL_2_0                :3;      ///<BIT [10:8] LANE_SEL_2_0
        uint32_t SFT_RST_ONLY_REG            :1;      ///<BIT [11] SFT_RST_ONLY_REG
        uint32_t SFT_RST_NO_REG              :1;      ///<BIT [12] SFT_RST_NO_REG
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} PhyCfgRegister0_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TXDCLK_INV_LANE             :1;      ///<BIT [0] TXDCLK_INV_LANE
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t TXD_INV_LANE                :1;      ///<BIT [4] TXD_INV_LANE
        uint32_t RSVD_5                      :1;      ///<BIT [5] rsvd_5
        uint32_t REFCLK_ON_DCLK_DIS_LANE     :1;      ///<BIT [6] REFCLK_ON_DCLK_DIS_LANE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} PhyCfgRegister1_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t TX_EN_LANE                  :1;      ///<BIT [7] TX_EN_LANE
        uint32_t RSVD_8                      :1;      ///<BIT [8] rsvd_8
        uint32_t TXDCLK_NT_EN_LANE           :1;      ///<BIT [9] TXDCLK_NT_EN_LANE
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t TXDCLK_NT_SEL_LANE_1_0      :2;      ///<BIT [13:12] TXDCLK_NT_SEL_LANE_1_0
        uint32_t CAL_RESET_DISABLE           :1;      ///<BIT [14] CAL_RESET_DISABLE
        uint32_t CLK500M_EN                  :1;      ///<BIT [15] CLK500M_EN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PhyCfgRegister2_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLL_LOCK                    :1;      ///<BIT [0] PLL_LOCK
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} PhyStatusRegister0_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TESTBUS_SEL_LO0_5_0         :6;      ///<BIT [5:0] TESTBUS_SEL_LO0_5_0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t TESTBUS_SEL_HI0_5_0         :6;      ///<BIT [13:8] TESTBUS_SEL_HI0_5_0
        uint32_t RSVD_14                     :1;      ///<BIT [14] rsvd_14
        uint32_t TESTBUS_HI8BSEL_8BMODE      :1;      ///<BIT [15] TESTBUS_HI8BSEL_8BMODE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TestRegister0_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t TESTBUS_LANE_SEL0_2_0       :3;      ///<BIT [10:8] TESTBUS_LANE_SEL0_2_0
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} TestRegister2_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIG_TEST_BUS_15_0           :16;     ///<BIT [15:0] DIG_TEST_BUS_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TestRegister4_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ANA_TEST_7_0                :8;      ///<BIT [7:0] ANA_TEST_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} TestRegister5_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ANA_VIRTUAL_CTRL_15_0       :16;     ///<BIT [15:0] ANA_VIRTUAL_CTRL_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} AnalogVirtualControlRegister_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REFCLK_DIS                  :1;      ///<BIT [0] REFCLK_DIS
        uint32_t RSVD_1                      :1;      ///<BIT [1] rsvd_1
        uint32_t PU_IVREF                    :1;      ///<BIT [2] PU_IVREF
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t IDDQ                        :1;      ///<BIT [4] IDDQ
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t BG_RDY                      :1;      ///<BIT [8] BG_RDY
        uint32_t BG_RDY_FM_REG               :1;      ///<BIT [9] BG_RDY_FM_REG
        uint32_t REFCLK_SEL                  :1;      ///<BIT [10] REFCLK_SEL
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} InterfaceRegister0_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_GEN_TX_LANE_3_0         :4;      ///<BIT [3:0] PHY_GEN_TX_LANE_3_0
        uint32_t PHY_GEN_TX_FM_REG_LANE      :1;      ///<BIT [4] PHY_GEN_TX_FM_REG_LANE
        uint32_t RSVD_5                      :1;      ///<BIT [5] rsvd_5
        uint32_t PU_PLL_LANE                 :1;      ///<BIT [6] PU_PLL_LANE
        uint32_t PU_PLL_FM_REG_LANE          :1;      ///<BIT [7] PU_PLL_FM_REG_LANE
        uint32_t RSVD_8_13                   :6;      ///<BIT [13:8] rsvd_8_13
        uint32_t PU_TX_LANE                  :1;      ///<BIT [14] PU_TX_LANE
        uint32_t PU_TX_FM_REG_LANE           :1;      ///<BIT [15] PU_TX_FM_REG_LANE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} InterfaceRegister1_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t TX_IDLE_LANE                :1;      ///<BIT [2] TX_IDLE_LANE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} InterfaceRegister2_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REF_FREF_SEL_4_0            :5;      ///<BIT [4:0] REF_FREF_SEL_4_0
        uint32_t RSVD_5_12                   :8;      ///<BIT [12:5] rsvd_5_12
        uint32_t SFT_RST_NO_REG_FM_REG       :1;      ///<BIT [13] SFT_RST_NO_REG_FM_REG
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} InterfaceRegister5_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] rsvd_0_8
        uint32_t PWRON_SIM_SPDUP_EN          :1;      ///<BIT [9] PWRON_SIM_SPDUP_EN
        uint32_t RSVD_10_13                  :4;      ///<BIT [13:10] rsvd_10_13
        uint32_t PLL_READY_TX_LANE           :1;      ///<BIT [14] PLL_READY_TX_LANE
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} PmControl2_t;

/// @brief 0xCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t RESET_DTX_FORCE             :1;      ///<BIT [7] RESET_DTX_FORCE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} PmControl3_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t G1_TX_EM_PRE_EN_LANE        :1;      ///<BIT [0] G1_TX_EM_PRE_EN_LANE
        uint32_t G2_TX_EM_PRE_EN_LANE        :1;      ///<BIT [1] G2_TX_EM_PRE_EN_LANE
        uint32_t G3_TX_EM_PRE_EN_LANE        :1;      ///<BIT [2] G3_TX_EM_PRE_EN_LANE
        uint32_t G4_TX_EM_PRE_EN_LANE        :1;      ///<BIT [3] G4_TX_EM_PRE_EN_LANE
        uint32_t G1_TX_EM_POST_EN_LANE       :1;      ///<BIT [4] G1_TX_EM_POST_EN_LANE
        uint32_t G2_TX_EM_POST_EN_LANE       :1;      ///<BIT [5] G2_TX_EM_POST_EN_LANE
        uint32_t G3_TX_EM_POST_EN_LANE       :1;      ///<BIT [6] G3_TX_EM_POST_EN_LANE
        uint32_t G4_TX_EM_POST_EN_LANE       :1;      ///<BIT [7] G4_TX_EM_POST_EN_LANE
        uint32_t G1_TX_EM_PEAK_EN_LANE       :1;      ///<BIT [8] G1_TX_EM_PEAK_EN_LANE
        uint32_t G2_TX_EM_PEAK_EN_LANE       :1;      ///<BIT [9] G2_TX_EM_PEAK_EN_LANE
        uint32_t G3_TX_EM_PEAK_EN_LANE       :1;      ///<BIT [10] G3_TX_EM_PEAK_EN_LANE
        uint32_t G4_TX_EM_PEAK_EN_LANE       :1;      ///<BIT [11] G4_TX_EM_PEAK_EN_LANE
        uint32_t G1_PLL_FBCK_SEL             :1;      ///<BIT [12] G1_PLL_FBCK_SEL
        uint32_t G2_PLL_FBCK_SEL             :1;      ///<BIT [13] G2_PLL_FBCK_SEL
        uint32_t G3_PLL_FBCK_SEL             :1;      ///<BIT [14] G3_PLL_FBCK_SEL
        uint32_t G4_PLL_FBCK_SEL             :1;      ///<BIT [15] G4_PLL_FBCK_SEL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} GenTableRegister0_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t G1_TX_VREF_TXDRV_SEL_LANE_2_0 :3;      ///<BIT [2:0] G1_TX_VREF_TXDRV_SEL_LANE_2_0
        uint32_t G2_TX_VREF_TXDRV_SEL_LANE_2_0 :3;      ///<BIT [5:3] G2_TX_VREF_TXDRV_SEL_LANE_2_0
        uint32_t G3_TX_VREF_TXDRV_SEL_LANE_2_0 :3;      ///<BIT [8:6] G3_TX_VREF_TXDRV_SEL_LANE_2_0
        uint32_t G4_TX_VREF_TXDRV_SEL_LANE_2_0 :3;      ///<BIT [11:9] G4_TX_VREF_TXDRV_SEL_LANE_2_0
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} GenTableRegister8_t;

/// @brief 0x190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t PLL_ICP_FORCE               :1;      ///<BIT [6] PLL_ICP_FORCE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} ForceRegister0_t;

/// @brief 0x1A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REF1M_GEN_DIV_7_0           :8;      ///<BIT [7:0] REF1M_GEN_DIV_7_0
        uint32_t REF1M_GEN_DIV_FORCE         :1;      ///<BIT [8] REF1M_GEN_DIV_FORCE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} ForceRegister5_t;

/// @brief 0x1C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t PT_TX_PATTERN_SEL_LANE_5_0  :6;      ///<BIT [11:6] PT_TX_PATTERN_SEL_LANE_5_0
        uint32_t PT_PHYREADY_FORCE_LANE      :1;      ///<BIT [12] PT_PHYREADY_FORCE_LANE
        uint32_t PT_EN_MODE_LANE_1_0         :2;      ///<BIT [14:13] PT_EN_MODE_LANE_1_0
        uint32_t PT_EN_LANE                  :1;      ///<BIT [15] PT_EN_LANE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} Setm12g2txPhy12ffcR1p0RegmidasMainControlRegister_t;

/// @brief 0x1C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PT_RST_LANE                 :1;      ///<BIT [0] PT_RST_LANE
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t TX_TRAIN_PAT_SEL_LANE_1_0   :2;      ///<BIT [9:8] TX_TRAIN_PAT_SEL_LANE_1_0
        uint32_t PT_START_RD_LANE            :1;      ///<BIT [10] PT_START_RD_LANE
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} DetailControlRegister0_t;

/// @brief 0x1C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t PT_SATA_LONG_LANE           :1;      ///<BIT [6] PT_SATA_LONG_LANE
        uint32_t PT_PRBS_ENC_EN_LANE         :1;      ///<BIT [7] PT_PRBS_ENC_EN_LANE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} DetailControlRegister1_t;

/// @brief 0x1E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t PT_USER_K_CHAR_LANE_7_0     :8;      ///<BIT [15:8] PT_USER_K_CHAR_LANE_7_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} UserDefinedPattern5_t;

/// @brief 0x214
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t PLL_SEL_VTHVCOCONT          :1;      ///<BIT [4] PLL_SEL_VTHVCOCONT
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} AnalogCommonControlRegister1_t;

/// @brief 0x218
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_13                   :14;     ///<BIT [13:0] rsvd_0_13
        uint32_t VREF_SLLP_REG_SEL_1_0       :2;      ///<BIT [15:14] VREF_SLLP_REG_SEL_1_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} AnalogCommonControlRegister2_t;

/// @brief 0x224
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t PLL_VTHVCOCAL_2_0           :3;      ///<BIT [5:3] PLL_VTHVCOCAL_2_0
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} AnalogCommonControlRegister5_t;

/// @brief 0x228
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] rsvd_0_9
        uint32_t VCOCLK_DIVR_2ANA_5_0        :6;      ///<BIT [15:10] VCOCLK_DIVR_2ANA_5_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} AnalogCommonControlRegister6_t;

/// @brief 0x22C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ANA_RSVD_IN_15_0            :16;     ///<BIT [15:0] ANA_RSVD_IN_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CommonReservedRegister0_t;

/// @brief 0x240
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] rsvd_0_8
        uint32_t INIT_TXFOFFS_EN             :1;      ///<BIT [9] INIT_TXFOFFS_EN
        uint32_t PLL0_CK_LANE_SYNC_EN        :1;      ///<BIT [10] PLL0_CK_LANE_SYNC_EN
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t ANA_RX0_INTPI_2_0           :3;      ///<BIT [14:12] ANA_RX0_INTPI_2_0
        uint32_t ANA_RX0_DC_TERM_EN          :1;      ///<BIT [15] ANA_RX0_DC_TERM_EN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TxDtxRegister0_t;

/// @brief 0x26C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SYNC_CHAR_LANE_9_0          :10;     ///<BIT [9:0] SYNC_CHAR_LANE_9_0
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} SyncCharLaneRegister0_t;

/// @brief 0x270
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_14                   :15;     ///<BIT [14:0] rsvd_0_14
        uint32_t PIN_TXDCLK_NT_FORCE_LANE    :1;      ///<BIT [15] PIN_TXDCLK_NT_FORCE_LANE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TxDataPathRegister0_t;

/// @brief 0xA00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAL_BYPASS                  :1;      ///<BIT [0] CAL_BYPASS
        uint32_t CAL_CONT_MODE_EN            :1;      ///<BIT [1] CAL_CONT_MODE_EN
        uint32_t RSVD_2_13                   :12;     ///<BIT [13:2] rsvd_2_13
        uint32_t EXT_FORCE_CAL_DONE          :1;      ///<BIT [14] EXT_FORCE_CAL_DONE
        uint32_t CAL_START                   :1;      ///<BIT [15] CAL_START
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PhyCalibrationControl0_t;

/// @brief 0xA08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_14                   :15;     ///<BIT [14:0] rsvd_0_14
        uint32_t CAL_DONE                    :1;      ///<BIT [15] CAL_DONE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PhyCalibrationControl2_t;

/// @brief 0xA20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_14                   :15;     ///<BIT [14:0] rsvd_0_14
        uint32_t DRO_SEL                     :1;      ///<BIT [15] DRO_SEL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} ProcessCalibrationControlRegister0_t;

/// @brief 0xA40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t PLL_CAL_CHECK_PLL_LOCK_EN   :1;      ///<BIT [12] PLL_CAL_CHECK_PLL_LOCK_EN
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} PllCalibrationControl0_t;

/// @brief 0xAA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELLV_TXPRE_EXT_4_0         :5;      ///<BIT [4:0] SELLV_TXPRE_EXT_4_0
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} VddCalibrationControl1_t;

/// @brief 0xAC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t VDD_CAL_DN_LANE             :1;      ///<BIT [4] VDD_CAL_DN_LANE
        uint32_t VDD_CAL_DONE                :1;      ///<BIT [5] VDD_CAL_DONE
        uint32_t VDD_CAL_TXCLK_EXT_EN        :1;      ///<BIT [6] VDD_CAL_TXCLK_EXT_EN
        uint32_t VDD_CAL_TXDATA_EXT_EN       :1;      ///<BIT [7] VDD_CAL_TXDATA_EXT_EN
        uint32_t VDD_CAL_TXPRE_EXT_EN        :1;      ///<BIT [8] VDD_CAL_TXPRE_EXT_EN
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] rsvd_9_11
        uint32_t VDD_CAL_CLAMP_EN            :1;      ///<BIT [12] VDD_CAL_CLAMP_EN
        uint32_t VDD_CAL_SRC_SEL_2_0         :3;      ///<BIT [15:13] VDD_CAL_SRC_SEL_2_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} VddCalibrationControl8_t;

/// @brief 0xB30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t TXDCC_DONE_LANE             :1;      ///<BIT [12] TXDCC_DONE_LANE
        uint32_t RSVD_13_14                  :2;      ///<BIT [14:13] rsvd_13_14
        uint32_t TXDCC_DN_LANE               :1;      ///<BIT [15] TXDCC_DN_LANE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TrxdccCalibrationControl4_t;

/// @brief 0xB40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t TX_TXDCC_EN_FORCE_LANE      :1;      ///<BIT [12] TX_TXDCC_EN_FORCE_LANE
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} TrxdccCalibrationControl8_t;

/// @brief 0xB44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TXDCC_CODE_LANE_5_0         :6;      ///<BIT [5:0] TXDCC_CODE_LANE_5_0
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] rsvd_6_11
        uint32_t TX_TXDCC_EN_LANE            :1;      ///<BIT [12] TX_TXDCC_EN_LANE
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} TrxdccCalibrationControl9_t;

/// @brief 0xB48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t TXDCC_CAL_GEN00_LANE_5_0    :6;      ///<BIT [11:6] TXDCC_CAL_GEN00_LANE_5_0
        uint32_t CTLE_CAL_EN                 :1;      ///<BIT [12] CTLE_CAL_EN
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} TrxdccCalibrationControl10_t;

/// @brief 0xB5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TXDCC_CAL_GEN01_LANE_5_0    :6;      ///<BIT [5:0] TXDCC_CAL_GEN01_LANE_5_0
        uint32_t TXDCC_CAL_GEN10_LANE_5_0    :6;      ///<BIT [11:6] TXDCC_CAL_GEN10_LANE_5_0
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} TrxdccCalibrationControl15_t;

/// @brief 0xB60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TXDCC_CAL_GEN11_LANE_5_0    :6;      ///<BIT [5:0] TXDCC_CAL_GEN11_LANE_5_0
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} TrxdccCalibrationControl16_t;

/// @brief 0xC14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t VTH_TXIMPCAL_2_0            :3;      ///<BIT [3:1] VTH_TXIMPCAL_2_0
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} TxImpedanceCalibrationControl5_t;

typedef struct
{
    ChipId0_t chipId0;                                                      // 0x0 : cid_reg0 / Chip ID0
    uint8_t rsvd4[12];                                                      // 0x4 : rsvd_4 / rsvd_4
    PhyCfgRegister0_t phyCfgRegister0;                                      // 0x10 : phy_cfg_reg0 / PHY Configuration Register 0
    PhyCfgRegister1_t phyCfgRegister1;                                      // 0x14 : phy_cfg_reg1 / PHY Configuration Register 1
    PhyCfgRegister2_t phyCfgRegister2;                                      // 0x18 : phy_cfg_reg2 / PHY Configuration Register 2
    PhyStatusRegister0_t phyStatusRegister0;                                // 0x1C : phy_status_reg0 / PHY Status Register 0
    uint8_t rsvd20[16];                                                     // 0x20 : rsvd_20 / rsvd_20
    TestRegister0_t testRegister0;                                          // 0x30 : test_reg0 / Test Register 0
    uint8_t rsvd34[4];                                                      // 0x34 : rsvd_34 / rsvd_34
    TestRegister2_t testRegister2;                                          // 0x38 : test_reg2 / Test Register 2
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    TestRegister4_t testRegister4;                                          // 0x40 : test_reg4 / Test Register 4
    TestRegister5_t testRegister5;                                          // 0x44 : test_reg5 / Test Register 5
    AnalogVirtualControlRegister_t analogVirtualControlRegister;            // 0x48 : ana_virtual_ctrl_reg / Analog Virtual Control Register
    uint8_t rsvd4c[52];                                                     // 0x4C : rsvd_4c / rsvd_4c
    InterfaceRegister0_t interfaceRegister0;                                // 0x80 : interface_reg0 / Interface Register 0
    InterfaceRegister1_t interfaceRegister1;                                // 0x84 : interface_reg1 / Interface Register 1
    InterfaceRegister2_t interfaceRegister2;                                // 0x88 : interface_reg2 / Interface Register 2
    uint8_t rsvd8c[8];                                                      // 0x8C : rsvd_8c / rsvd_8c
    InterfaceRegister5_t interfaceRegister5;                                // 0x94 : interface_reg5 / Interface Register 5
    uint8_t rsvd98[40];                                                     // 0x98 : rsvd_98 / rsvd_98
    PmControl0_t pmControl0;                                                // 0xC0 : pm_ctrl_reg0 / PM Control 0
    uint8_t rsvdC4[4];                                                      // 0xC4 : rsvd_c4 / rsvd_c4
    PmControl2_t pmControl2;                                                // 0xC8 : pm_ctrl_reg2 / PM Control 2
    PmControl3_t pmControl3;                                                // 0xCC : pm_ctrl_reg3 / PM Control 3
    PmControl0_t pmControl4;                                                // 0xD0 : pm_ctrl_reg4 / PM Control 4
    uint8_t rsvdD4[44];                                                     // 0xD4 : rsvd_d4 / rsvd_d4
    GenTableRegister0_t genTableRegister0;                                  // 0x100 : gen_table_reg_0 / Gen Table Register 0
    GenTableRegister1_t genTableRegister1[3];                               // 0x104 : gen_table_reg_1 / Gen Table Register 1
    GenTableRegister4_t genTableRegister4[2];                               // 0x110 : gen_table_reg_4 / Gen Table Register 4
    GenTableRegister6_t genTableRegister6[2];                               // 0x118 : gen_table_reg_6 / Gen Table Register 6
    GenTableRegister8_t genTableRegister8;                                  // 0x120 : gen_table_reg_8 / Gen Table Register 8
    uint8_t rsvd124[80];                                                    // 0x124 : rsvd_124 / rsvd_124
    GenTableRegister1_t genTableRegister29;                                 // 0x174 : gen_table_reg_29 / Gen Table Register 29
    uint8_t rsvd178[24];                                                    // 0x178 : rsvd_178 / rsvd_178
    ForceRegister0_t forceRegister0;                                        // 0x190 : force_reg_0 / Force Register 0
    uint8_t rsvd194[16];                                                    // 0x194 : rsvd_194 / rsvd_194
    ForceRegister5_t forceRegister5;                                        // 0x1A4 : force_reg_5 / Force Register 5
    uint8_t rsvd1a8[24];                                                    // 0x1A8 : rsvd_1a8 / rsvd_1a8
    Setm12g2txPhy12ffcR1p0RegmidasMainControlRegister_t setm12g2txPhy12ffcR1p0RegmidasMainControlRegister;// 0x1C0 : pt_control0 / Main Control Register
    DetailControlRegister0_t detailControlRegister0;                        // 0x1C4 : pt_control1 / Detail Control Register0
    DetailControlRegister1_t detailControlRegister1;                        // 0x1C8 : pt_control2 / Detail Control Register1
    uint8_t rsvd1cc[4];                                                     // 0x1CC : rsvd_1cc / rsvd_1cc
    Setm12g2txPhy12ffcR1p0RegmidasUserDefinedPattern0_t setm12g2txPhy12ffcR1p0RegmidasUserDefinedPattern0[3];// 0x1D0 : pt_user_pattern0 / User Defined Pattern0
    UserDefinedPattern3_t userDefinedPattern3[2];                           // 0x1DC : pt_user_pattern3 / User Defined Pattern3
    UserDefinedPattern5_t userDefinedPattern5;                              // 0x1E4 : pt_user_pattern5 / User Defined Pattern5
    uint8_t rsvd1e8[44];                                                    // 0x1E8 : rsvd_1e8 / rsvd_1e8
    AnalogCommonControlRegister1_t analogCommonControlRegister1;            // 0x214 : ana_cmn_ctrl_reg1 / Analog Common Control Register 1
    AnalogCommonControlRegister2_t analogCommonControlRegister2;            // 0x218 : ana_cmn_ctrl_reg2 / Analog Common Control Register 2
    uint8_t rsvd21c[8];                                                     // 0x21C : rsvd_21c / rsvd_21c
    AnalogCommonControlRegister5_t analogCommonControlRegister5;            // 0x224 : ana_cmn_ctrl_reg5 / Analog Common Control Register 5
    AnalogCommonControlRegister6_t analogCommonControlRegister6;            // 0x228 : ana_cmn_ctrl_reg6 / Analog Common Control Register 6
    CommonReservedRegister0_t commonReservedRegister0;                      // 0x22C : ana_rsvd_reg0 / Common Reserved Register 0
    uint8_t rsvd230[16];                                                    // 0x230 : rsvd_230 / rsvd_230
    TxDtxRegister0_t txDtxRegister0;                                        // 0x240 : dtx_reg0 / Tx DTX Register 0
    uint8_t rsvd244[40];                                                    // 0x244 : rsvd_244 / rsvd_244
    SyncCharLaneRegister0_t syncCharLaneRegister0;                          // 0x26C : sync_char_reg / SYNC_CHAR_LANE Register 0
    TxDataPathRegister0_t txDataPathRegister0;                              // 0x270 : tx_data_path_reg0 / Tx Data Path Register 0
    uint8_t rsvd274[1932];                                                  // 0x274 : rsvd_274 / rsvd_274
    PhyCalibrationControl0_t phyCalibrationControl0;                        // 0xA00 : phy_cal_ctrl_reg0 / PHY Calibration Control 0
    uint8_t rsvdA04[4];                                                     // 0xA04 : rsvd_a04 / rsvd_a04
    PhyCalibrationControl2_t phyCalibrationControl2;                        // 0xA08 : phy_cal_ctrl_reg2 / PHY Calibration Control 2
    uint8_t rsvdA0c[20];                                                    // 0xA0C : rsvd_a0c / rsvd_a0c
    ProcessCalibrationControlRegister0_t processCalibrationControlRegister0;// 0xA20 : process_cal_reg0 / Process Calibration Control Register 0
    uint8_t rsvdA24[28];                                                    // 0xA24 : rsvd_a24 / rsvd_a24
    PllCalibrationControl0_t pllCalibrationControl0;                        // 0xA40 : pllcal_reg0 / PLL Calibration Control 0
    uint8_t rsvdA44[96];                                                    // 0xA44 : rsvd_a44 / rsvd_a44
    VddCalibrationControl1_t vddCalibrationControl1;                        // 0xAA4 : VDD_Cali_REG1 / VDD Calibration Control 1
    VddCalibrationControl2_t vddCalibrationControl2[2];                     // 0xAA8 : VDD_Cali_REG2 / VDD Calibration Control 2
    uint8_t rsvdAb0[8];                                                     // 0xAB0 : rsvd_ab0 / rsvd_ab0
    VddCalibrationControl6_t vddCalibrationControl6[2];                     // 0xAB8 : VDD_Cali_REG6 / VDD Calibration Control 6
    VddCalibrationControl8_t vddCalibrationControl8;                        // 0xAC0 : VDD_Cali_REG8 / VDD Calibration Control 8
    uint8_t rsvdAc4[108];                                                   // 0xAC4 : rsvd_ac4 / rsvd_ac4
    TrxdccCalibrationControl4_t trxdccCalibrationControl4;                  // 0xB30 : TRX_DCC_Cali_REG4 / TRXDCC Calibration Control 4
    uint8_t rsvdB34[12];                                                    // 0xB34 : rsvd_b34 / rsvd_b34
    TrxdccCalibrationControl8_t trxdccCalibrationControl8;                  // 0xB40 : TRX_DCC_Cali_REG8 / TRXDCC Calibration Control 8
    TrxdccCalibrationControl9_t trxdccCalibrationControl9;                  // 0xB44 : TRX_DCC_Cali_REG9 / TRXDCC Calibration Control 9
    TrxdccCalibrationControl10_t trxdccCalibrationControl10;                // 0xB48 : TRX_DCC_Cali_REG10 / TRXDCC Calibration Control 10
    uint8_t rsvdB4c[16];                                                    // 0xB4C : rsvd_b4c / rsvd_b4c
    TrxdccCalibrationControl15_t trxdccCalibrationControl15;                // 0xB5C : TRX_DCC_Cali_REG15 / TRXDCC Calibration Control 15
    TrxdccCalibrationControl16_t trxdccCalibrationControl16;                // 0xB60 : TRX_DCC_Cali_REG16 / TRXDCC Calibration Control 16
    uint8_t rsvdB64[176];                                                   // 0xB64 : rsvd_b64 / rsvd_b64
    TxImpedanceCalibrationControl5_t txImpedanceCalibrationControl5;        // 0xC14 : tximp_cal_reg5 / Tx Impedance Calibration Control 5
} Setm12g2txPhy12ffcR1p0Regmidas_t;

COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,chipId0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyCfgRegister0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyCfgRegister1)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyCfgRegister2)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyStatusRegister0)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,testRegister0)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,testRegister2)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,testRegister4)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,testRegister5)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,analogVirtualControlRegister)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,interfaceRegister0)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,interfaceRegister1)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,interfaceRegister2)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,interfaceRegister5)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,pmControl2)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,pmControl3)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,genTableRegister0)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,genTableRegister8)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,forceRegister0)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,forceRegister5)==0x1A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,setm12g2txPhy12ffcR1p0RegmidasMainControlRegister)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,detailControlRegister0)==0x1C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,detailControlRegister1)==0x1C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,userDefinedPattern5)==0x1E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,analogCommonControlRegister1)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,analogCommonControlRegister2)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,analogCommonControlRegister5)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,analogCommonControlRegister6)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,commonReservedRegister0)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,txDtxRegister0)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,syncCharLaneRegister0)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,txDataPathRegister0)==0x270,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyCalibrationControl0)==0xA00,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,phyCalibrationControl2)==0xA08,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,processCalibrationControlRegister0)==0xA20,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,pllCalibrationControl0)==0xA40,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,vddCalibrationControl1)==0xAA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,vddCalibrationControl8)==0xAC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl4)==0xB30,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl8)==0xB40,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl9)==0xB44,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl10)==0xB48,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl15)==0xB5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,trxdccCalibrationControl16)==0xB60,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm12g2txPhy12ffcR1p0Regmidas_t,txImpedanceCalibrationControl5)==0xC14,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Setm12g2txPhy12ffcR1p0Regmidas_t rSetmPhy; ///< 0x181C0000
