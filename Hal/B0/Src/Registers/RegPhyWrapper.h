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
//! @brief PHY_WRAPPER_REG Registers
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

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIPE_STRAP_ENABLE0_P0       :1;      ///<BIT [0] PIPE_STRAP_ENABLE0_P0
        uint32_t PIPE_STRAP_ENABLE1_P0       :1;      ///<BIT [1] PIPE_STRAP_ENABLE1_P0
        uint32_t PIPE_LANE_MASTER0_P0        :1;      ///<BIT [2] PIPE_LANE_MASTER0_P0
        uint32_t PIPE_LANE_MASTER1_P0        :1;      ///<BIT [3] PIPE_LANE_MASTER1_P0
        uint32_t PIPE_LANE_START0_P0         :1;      ///<BIT [4] PIPE_LANE_START0_P0
        uint32_t PIPE_LANE_START1_P0         :1;      ///<BIT [5] PIPE_LANE_START1_P0
        uint32_t PIPE_LANE_BREAK0_P0         :1;      ///<BIT [6] PIPE_LANE_BREAK0_P0
        uint32_t PIPE_LANE_BREAK1_P0         :1;      ///<BIT [7] PIPE_LANE_BREAK1_P0
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] Reserved
        uint32_t PIPE_BIFURCATION_SEL0_P0    :2;      ///<BIT [17:16] PIPE_BIFURCATION_SEL0_P0
        uint32_t PIPE_BIFURCATION_SEL1_P0    :2;      ///<BIT [19:18] PIPE_BIFURCATION_SEL1_P0
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] Reserved
    } b;
} PhyStrapP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_INPUT_RX0_P0       :16;     ///<BIT [15:0] RESERVED_INPUT_RX0_P0
        uint32_t RESERVED_INPUT_RX1_P0       :16;     ///<BIT [31:16] RESERVED_INPUT_RX1_P0
    } b;
} ReservedInputRxP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_OUTPUT_P0          :16;     ///<BIT [15:0] RESERVED_OUTPUT_P0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} ReservedOutputP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_INPUT_TX0_P0       :16;     ///<BIT [15:0] RESERVED_INPUT_TX0_P0
        uint32_t RESERVED_INPUT_TX1_P0       :16;     ///<BIT [31:16] RESERVED_INPUT_TX1_P0
    } b;
} ReservedInputTxP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REF_FREF_SEL_P0             :5;      ///<BIT [4:0] REF_FREF_SEL_P0
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t PHY_MODE_P0                 :3;      ///<BIT [10:8] PHY_MODE_P0
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] Reserved
        uint32_t REFCLK_SEL_P0               :1;      ///<BIT [16] REFCLK_SEL_P0
        uint32_t SRIS_ENABLE0_P0             :1;      ///<BIT [17] SRIS_ENABLE0_P0
        uint32_t SRIS_ENABLE1_P0             :1;      ///<BIT [18] SRIS_ENABLE1_P0
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] Reserved
        uint32_t RESERVED                    :8;      ///<BIT [31:24] Reserved
    } b;
} Ctrl0P0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_OUTPUT_RX0_P0      :16;     ///<BIT [15:0] RESERVED_OUTPUT_RX0_P0
        uint32_t RESERVED_OUTPUT_RX1_P0      :16;     ///<BIT [31:16] RESERVED_OUTPUT_RX1_P0
    } b;
} ReservedOutputRxP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET_P0                    :1;      ///<BIT [0] RESET_P0
        uint32_t RESET_CORE0_P0              :1;      ///<BIT [1] RESET_CORE0_P0
        uint32_t RESET_CORE1_P0              :1;      ///<BIT [2] RESET_CORE1_P0
        uint32_t DIRECT_ACCESS_EN_P0         :1;      ///<BIT [3] DIRECT_ACCESS_EN_P0
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t RESERVED_INPUT_P0           :16;     ///<BIT [31:16] RESERVED_INPUT_P0
    } b;
} Ctrl1P0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GPI0_P0                     :8;      ///<BIT [7:0] GPI0_P0
        uint32_t GPI1_P0                     :8;      ///<BIT [15:8] GPI1_P0
        uint32_t GPI_CMN_P0                  :8;      ///<BIT [23:16] GPI_CMN_P0
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Ctrl2P0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GPO0_P0                     :8;      ///<BIT [7:0] GPO0_P0
        uint32_t GPO1_P0                     :8;      ///<BIT [15:8] GPO1_P0
        uint32_t GPO_CMN_P0                  :8;      ///<BIT [23:16] GPO_CMN_P0
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} GpoP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_OUTPUT_TX0_P0      :16;     ///<BIT [15:0] RESERVED_OUTPUT_TX0_P0
        uint32_t RESERVED_OUTPUT_TX1_P0      :16;     ///<BIT [31:16] RESERVED_OUTPUT_TX1_P0
    } b;
} ReservedOutputTxP0_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] Reserved
        uint32_t LDN_RST_SYNC_DIS            :1;      ///<BIT [16] ldn_rst_sync_dis
        uint32_t BURN_IN_TEST_P0             :1;      ///<BIT [17] BURN_IN_TEST_P0
        uint32_t X4_FORCE_PREADY_PERSTN_EN   :1;      ///<BIT [18] x4_force_pready_perstn_en
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] Reserved
        uint32_t X4_ISO_CTRL                 :4;      ///<BIT [27:24] x4_iso_ctrl
        uint32_t X2_ISO_CTRL                 :4;      ///<BIT [31:28] x2_iso_ctrl
    } b;
} MiscCtrl0_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] Reserved
        uint32_t PCIE_P1_CG_DIS              :1;      ///<BIT [3] pcie_p1_cg_dis
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t RESET_DIS_P0                :1;      ///<BIT [16] RESET_DIS_P0
        uint32_t RESET_CORE0_DIS_P0          :1;      ///<BIT [17] RESET_CORE0_DIS_P0
        uint32_t RESET_CORE1_DIS_P0          :1;      ///<BIT [18] RESET_CORE1_DIS_P0
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t RESET_DIS_P1                :1;      ///<BIT [20] RESET_DIS_P1
        uint32_t RESET_CORE0_DIS_P1          :1;      ///<BIT [21] RESET_CORE0_DIS_P1
        uint32_t RESET_CORE1_DIS_P1          :1;      ///<BIT [22] RESET_CORE1_DIS_P1
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] Reserved
    } b;
} ResetDis_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] Reserved
        uint32_t ELA_MUX_CG_EN               :1;      ///<BIT [16] ela_mux_cg_en
        uint32_t BURN_IN_TEST_P1             :1;      ///<BIT [17] BURN_IN_TEST_P1
        uint32_t X2_FORCE_PREADY_PERSTN_EN   :1;      ///<BIT [18] x2_force_pready_perstn_en
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] Reserved
        uint32_t PERST_N_DIS_P0              :1;      ///<BIT [24] perst_n_dis_p0
        uint32_t PERST_N_FW_P0               :1;      ///<BIT [25] perst_n_fw_p0
        uint32_t PERST_N_DIS_P1              :1;      ///<BIT [26] perst_n_dis_p1
        uint32_t PERST_N_FW_P1               :1;      ///<BIT [27] perst_n_fw_p1
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} MiscCtrl1_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] Reserved
        uint32_t TESTMUX_GPO                 :1;      ///<BIT [3] TESTMUX_GPO
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t ELA_MUX_SEL_MAC             :6;      ///<BIT [21:16] ELA_MUX_SEL_MAC
        uint32_t ELA_MUX_SEL                 :6;      ///<BIT [27:22] ELA_MUX_SEL
        uint32_t TESTMUX_SEL                 :4;      ///<BIT [31:28] TESTMUX_SEL
    } b;
} ElaCtrl_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_INT_RAW_P0_MASK         :1;      ///<BIT [0] PHY_INT_RAW_P0_MASK
        uint32_t PHY_INT_EDG_P0_MASK         :1;      ///<BIT [1] PHY_INT_EDG_P0_MASK
        uint32_t MCU_WDT0_P0_MASK            :1;      ///<BIT [2] MCU_WDT0_P0_MASK
        uint32_t MCU_WDT1_P0_MASK            :1;      ///<BIT [3] MCU_WDT1_P0_MASK
        uint32_t MCU_WDT_CMN_P0_MASK         :1;      ///<BIT [4] MCU_WDT_CMN_P0_MASK
        uint32_t MEM_ECC_ERR0_P0_MASK        :1;      ///<BIT [5] MEM_ECC_ERR0_P0_MASK
        uint32_t MEM_ECC_ERR1_P0_MASK        :1;      ///<BIT [6] MEM_ECC_ERR1_P0_MASK
        uint32_t MEM_ECC_ERR_CMN_P0_MASK     :1;      ///<BIT [7] MEM_ECC_ERR_CMN_P0_MASK
        uint32_t RSVD_8_23                   :16;     ///<BIT [23:8] Reserved
        uint32_t PHY_INT_RAW_P1_MASK         :1;      ///<BIT [24] PHY_INT_RAW_P1_MASK
        uint32_t PHY_INT_EDG_P1_MASK         :1;      ///<BIT [25] PHY_INT_EDG_P1_MASK
        uint32_t MCU_WDT0_P1_MASK            :1;      ///<BIT [26] MCU_WDT0_P1_MASK
        uint32_t MCU_WDT1_P1_MASK            :1;      ///<BIT [27] MCU_WDT1_P1_MASK
        uint32_t MCU_WDT_CMN_P1_MASK         :1;      ///<BIT [28] MCU_WDT_CMN_P1_MASK
        uint32_t MEM_ECC_ERR0_P1_MASK        :1;      ///<BIT [29] MEM_ECC_ERR0_P1_MASK
        uint32_t MEM_ECC_ERR1_P1_MASK        :1;      ///<BIT [30] MEM_ECC_ERR1_P1_MASK
        uint32_t MEM_ECC_ERR_CMN_P1_MASK     :1;      ///<BIT [31] MEM_ECC_ERR_CMN_P1_MASK
    } b;
} IntMask_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_INT_EDG_P0_STS          :1;      ///<BIT [0] PHY_INT_EDG_P0_STS
        uint32_t MCU_WDT0_P0_STS             :1;      ///<BIT [1] MCU_WDT0_P0_STS
        uint32_t MCU_WDT1_P0_STS             :1;      ///<BIT [2] MCU_WDT1_P0_STS
        uint32_t MCU_WDT_CMN_P0_STS          :1;      ///<BIT [3] MCU_WDT_CMN_P0_STS
        uint32_t MEM_ECC_ERR0_P0_STS         :1;      ///<BIT [4] MEM_ECC_ERR0_P0_STS
        uint32_t MEM_ECC_ERR1_P0_STS         :1;      ///<BIT [5] MEM_ECC_ERR1_P0_STS
        uint32_t MEM_ECC_ERR_CMN_P0_STS      :1;      ///<BIT [6] MEM_ECC_ERR_CMN_P0_STS
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t RSVD_8_22                   :15;     ///<BIT [22:8] Reserved
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t PHY_INT_EDG_P1_STS          :1;      ///<BIT [24] PHY_INT_EDG_P1_STS
        uint32_t MCU_WDT0_P1_STS             :1;      ///<BIT [25] MCU_WDT0_P1_STS
        uint32_t MCU_WDT1_P1_STS             :1;      ///<BIT [26] MCU_WDT1_P1_STS
        uint32_t MCU_WDT_CMN_P1_STS          :1;      ///<BIT [27] MCU_WDT_CMN_P1_STS
        uint32_t MEM_ECC_ERR0_P1_STS         :1;      ///<BIT [28] MEM_ECC_ERR0_P1_STS
        uint32_t MEM_ECC_ERR1_P1_STS         :1;      ///<BIT [29] MEM_ECC_ERR1_P1_STS
        uint32_t MEM_ECC_ERR_CMN_P1_STS      :1;      ///<BIT [30] MEM_ECC_ERR_CMN_P1_STS
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} IntSts_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCU_SEL                     :4;      ///<BIT [3:0] MCU_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} McuCtrl_t;

typedef struct
{
    Ctrl0P0_t ctrl0P0;                                                      // 0x0 : CTRL0_P0 / CTRL0_P0.
    Ctrl1P0_t ctrl1P0;                                                      // 0x4 : CTRL1_P0 / CTRL1_P0.
    Ctrl2P0_t ctrl2P0;                                                      // 0x8 : CTRL2_P0 / CTRL2_P0.
    ReservedOutputP0_t reservedOutputP0;                                    // 0xC : RESERVED_OUTPUT_P0 / RESERVED_OUTPUT_P0.
    ReservedInputRxP0_t reservedInputRxP0;                                  // 0x10 : RESERVED_INPUT_RX_P0 / RESERVED_INPUT_RX_P0.
    ReservedInputTxP0_t reservedInputTxP0;                                  // 0x14 : RESERVED_INPUT_TX_P0 / RESERVED_INPUT_TX_P0.
    ReservedOutputRxP0_t reservedOutputRxP0;                                // 0x18 : RESERVED_OUTPUT_RX_P0 / RESERVED_OUTPUT_RX_P0.
    ReservedOutputTxP0_t reservedOutputTxP0;                                // 0x1C : RESERVED_OUTPUT_TX_P0 / RESERVED_OUTPUT_TX_P0.
    MiscCtrl0_t miscCtrl0;                                                  // 0x20 : MISC_CTRL0 / MISC_CTRL0.
    ResetDis_t resetDis;                                                    // 0x24 : RESET_DIS / RESET_DIS.
    PhyStrapP0_t phyStrapP0;                                                // 0x28 : PHY_STRAP_P0 / PHY_STRAP_P0.
    uint8_t rsvd2c[20];                                                     // 0x2C : rsvd_2c / rsvd_2c
    MiscCtrl1_t miscCtrl1;                                                  // 0x40 : MISC_CTRL1 / MISC_CTRL1.
    ElaCtrl_t elaCtrl;                                                      // 0x44 : ELA_CTRL / ELA_CTRL.
    PhyStrapP0_t phyStrapP1;                                                // 0x48 : PHY_STRAP_1 / PHY_STRAP_P1.
    uint8_t rsvd4c[20];                                                     // 0x4C : rsvd_4c / rsvd_4c
    Ctrl0P0_t ctrl0P1;                                                      // 0x60 : CTRL0_P1 / CTRL0_P1.
    Ctrl1P0_t ctrl1P1;                                                      // 0x64 : CTRL1_P1 / CTRL1_P1.
    Ctrl2P0_t ctrl2P1;                                                      // 0x68 : CTRL2_P1 / CTRL2_P1.
    ReservedOutputP0_t reservedOutputP1;                                    // 0x6C : RESERVED_OUTPUT_P1 / RESERVED_OUTPUT_P1.
    ReservedInputRxP0_t reservedInputRxP1;                                  // 0x70 : RESERVED_INPUT_RX_P1 / RESERVED_INPUT_RX_P1.
    ReservedInputTxP0_t reservedInputTxP3;                                  // 0x74 : RESERVED_INPUT_TX_P1 / RESERVED_INPUT_TX_P3.
    ReservedOutputRxP0_t reservedOutputRxP1;                                // 0x78 : RESERVED_OUTPUT_RX_P1 / RESERVED_OUTPUT_RX_P1.
    ReservedOutputTxP0_t reservedOutputTxP1;                                // 0x7C : RESERVED_OUTPUT_TX_P1 / RESERVED_OUTPUT_TX_P1.
    IntMask_t intMask;                                                      // 0x80 : INT_MASK / INT_MASK.
    IntSts_t intSts;                                                        // 0x84 : INT_STS / INT_STS.
    GpoP0_t gpoP0;                                                          // 0x88 : GPO_P0 / GPO_P0.
    uint8_t rsvd8c[8];                                                      // 0x8C : rsvd_8c / rsvd_8c
    GpoP0_t gpoP1;                                                          // 0x94 : GPO_P1 / GPO_P1.
    McuCtrl_t mcuCtrl;                                                      // 0x98 : MCU_CTRL / MCU_CTRL.
} PhyWrapper_t;

COMPILE_ASSERT(offsetof(PhyWrapper_t,miscCtrl0)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,resetDis)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,miscCtrl1)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,elaCtrl)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,intMask)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,intSts)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(PhyWrapper_t,mcuCtrl)==0x98,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PhyWrapper_t rPhyWrapper; ///< 0x10100000
