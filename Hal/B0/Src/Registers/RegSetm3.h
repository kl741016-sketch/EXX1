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
//! @brief SETM3_Registers Registers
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
        uint32_t PORT_SEL                    :1;      ///<BIT [0] PORT_SEL
        uint32_t DM                          :1;      ///<BIT [1] DM
        uint32_t TD                          :1;      ///<BIT [2] TD
        uint32_t NO_REALIGN                  :1;      ///<BIT [3] NO_REALIGN
        uint32_t SWAP_LANES                  :1;      ///<BIT [4] SWAP_LANES
        uint32_t ETM_0                       :1;      ///<BIT [5] ETM_0
        uint32_t ETM_1                       :1;      ///<BIT [6] ETM_1
        uint32_t DIG_RSTN                    :1;      ///<BIT [7] DIG_RSTN
        uint32_t PAS_EN                      :1;      ///<BIT [8] PAS_EN
        uint32_t PORTA_SIZE                  :4;      ///<BIT [12:9] PORTA_SIZE
        uint32_t PBS_EN                      :1;      ///<BIT [13] PBS_EN
        uint32_t PORTB_SIZE                  :4;      ///<BIT [17:14] PORTB_SIZE
        uint32_t EXT_PHY_MUX_SEL             :1;      ///<BIT [18] EXT_PHY_MUX_SEL
        uint32_t DISABLE_CLK_GATING          :1;      ///<BIT [19] DISABLE_CLK_GATING
        uint32_t SBZ_13_0                    :12;     ///<BIT [31:20] SBZ_13_0
    } b;
} Cfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SETM_FIFO_OF                :1;      ///<BIT [0] SETM_FIFO_OF
        uint32_t TEST_CH_READY               :1;      ///<BIT [1] TEST_CH_READY
        uint32_t TRACE_CH_READY              :1;      ///<BIT [2] TRACE_CH_READY
        uint32_t SBZ_28_0                    :29;     ///<BIT [31:3] SBZ_28_0
    } b;
} Status_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTRL                       :1;      ///<BIT [0] CNTRL
        uint32_t RESET                       :1;      ///<BIT [1] RESET
        uint32_t SBZ_29_0                    :30;     ///<BIT [31:2] SBZ_29_0
    } b;
} JtagStatus_t;

typedef struct
{
    Cfg_t cfg;                                                              // 0x0 : Configuration / Configuration
    Status_t status;                                                        // 0x4 : Status / Status
    uint8_t rsvd8[4];                                                       // 0x8 : rsvd_8 / rsvd_8
    JtagStatus_t jtagStatus;                                                // 0xC : JTAG_Status / JTAG Status
} Setm3_t;

COMPILE_ASSERT(offsetof(Setm3_t,cfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm3_t,status)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Setm3_t,jtagStatus)==0xC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Setm3_t rSetm3; ///< 0x181B0000
