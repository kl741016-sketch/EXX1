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
//! @brief MBIST_Control_Registers Registers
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
        uint32_t MBIST_TAP_DATA              :30;     ///<BIT [29:0] MBIST_TAP_data
        uint32_t MBIST_TAP_INSTRUCTION       :2;      ///<BIT [31:30] MBIST_TAP_instruction
    } b;
} Cpu2tap_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TAP_RESET                   :1;      ///<BIT [0] tap_reset
        uint32_t RESERVED                    :31;     ///<BIT [31:1] Reserved
    } b;
} Tapcon_t;

typedef struct
{
    Cpu2tap_t cpu2tap;                                                      // 0x0 : CPU2TAP / CPU2TAP
    Tapcon_t tapcon;                                                        // 0x4 : TAPCON / TAPCON
} MbistControl_t;

COMPILE_ASSERT(offsetof(MbistControl_t,cpu2tap)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(MbistControl_t,tapcon)==0x4,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile MbistControl_t rMbistControl; ///< 0x1011A000
