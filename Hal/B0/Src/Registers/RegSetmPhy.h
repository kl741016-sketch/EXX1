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
//! @brief setm_phy_wrapper Registers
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
        uint32_t PU_PLL0_REG                 :1;      ///<BIT [0] PU_PLL0_REG
        uint32_t PU_PLL1_REG                 :1;      ///<BIT [1] PU_PLL1_REG
        uint32_t PU_TX_A_REG                 :1;      ///<BIT [2] PU_TX_A_REG
        uint32_t PU_TX_B_REG                 :1;      ///<BIT [3] PU_TX_B_REG
        uint32_t PU_IVREF_REG                :1;      ///<BIT [4] PU_IVREF_REG
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved
    } b;
} PhyWrapperPowerUpRegister_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_RATE_REG                 :4;      ///<BIT [3:0] TX_RATE_REG
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} PhyWrapperTxRateRegister_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LANE_SYNC_EN_REG            :1;      ///<BIT [0] LANE_SYNC_EN_REG
        uint32_t TX_IDLE0_REG                :1;      ///<BIT [1] TX_IDLE0_REG
        uint32_t TX_IDLE1_REG                :1;      ///<BIT [2] TX_IDLE1_REG
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} PhyWrapperLaneRegister_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REF_FREF_SEL_REG            :5;      ///<BIT [4:0] REF_FREF_SEL_REG
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved
    } b;
} PhyWrapperFrefSelRegister_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLL_READY_REG               :1;      ///<BIT [0] PLL_READY_REG
        uint32_t PSETMENSYS                  :1;      ///<BIT [1] PSETMENSYS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] Reserved
    } b;
} PhyWrapperPllReadyRegister_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_REG                :4;      ///<BIT [3:0] REVISION_REG
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} PhyWrapperRevisionRegister_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIG_TEST_EN_REG             :1;      ///<BIT [0] DIG_TEST_EN_REG
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} PhyWrapperDigTestRegister_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET_CORE_REG              :1;      ///<BIT [0] RESET_CORE_REG
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} PhyWrapperResetCoreRegister_t;

typedef struct
{
    PhyWrapperPowerUpRegister_t phyWrapperPowerUpRegister;                  // 0x0 : reg_0 / PHY wrapper power up register.
    PhyWrapperTxRateRegister_t phyWrapperTxRateRegister;                    // 0x4 : reg_1 / PHY wrapper TX RATE Register.
    PhyWrapperLaneRegister_t phyWrapperLaneRegister;                        // 0x8 : reg_2 / PHY wrapper lane register.
    PhyWrapperFrefSelRegister_t phyWrapperFrefSelRegister;                  // 0xC : reg_3 / PHY wrapper FREF_SEL Register.
    PhyWrapperPllReadyRegister_t phyWrapperPllReadyRegister;                // 0x10 : reg_4 / PHY wrapper PLL READY Register.
    PhyWrapperRevisionRegister_t phyWrapperRevisionRegister;                // 0x14 : reg_5 / PHY wrapper revision Register.
    PhyWrapperDigTestRegister_t phyWrapperDigTestRegister;                  // 0x18 : reg_6 / PHY wrapper DIG_TEST Register.
    PhyWrapperResetCoreRegister_t phyWrapperResetCoreRegister;              // 0x1C : reg_7 / PHY wrapper RESET_CORE Register.
} SetmPhyWrapper_t;

COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperPowerUpRegister)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperTxRateRegister)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperLaneRegister)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperFrefSelRegister)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperPllReadyRegister)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperRevisionRegister)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperDigTestRegister)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(SetmPhyWrapper_t,phyWrapperResetCoreRegister)==0x1C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile SetmPhyWrapper_t rSetmPhyWrapper; ///< 0x181C0D00
