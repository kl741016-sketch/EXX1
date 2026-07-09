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
//! @brief pad_controls Registers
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
        uint32_t HI_VILH_SDA_SCL_0           :1;      ///<BIT [0] HI_VILH_SDA_SCL_0
        uint32_t LEDB_SDA_SCL_0              :1;      ///<BIT [1] LEDB_SDA_SCL_0
        uint32_t HI_VILH_CLKREQ_RSTN0        :1;      ///<BIT [2] HI_VILH_CLKREQ_RSTN0
        uint32_t LEDB_CLKREQ_RSTN0           :1;      ///<BIT [3] LEDB_CLKREQ_RSTN0
        uint32_t HI_VILH_SDA_SCL_1_SMBALERT  :1;      ///<BIT [4] HI_VILH_SDA_SCL_1_SMBALERT
        uint32_t LEDB_SDA_SCL_1_SMBALERT     :1;      ///<BIT [5] LEDB_SDA_SCL_1_SMBALERT
        uint32_t HI_VILH_CLKREQ_RSTN1        :1;      ///<BIT [6] HI_VILH_CLKREQ_RSTN1
        uint32_t LEDB_CLKREQ_RSTN1           :1;      ///<BIT [7] LEDB_CLKREQ_RSTN1
        uint32_t HI_VILH_TX                  :1;      ///<BIT [8] HI_VILH_TX
        uint32_t LEDB_TX                     :1;      ///<BIT [9] LEDB_TX
        uint32_t HI_VILH_RX                  :1;      ///<BIT [10] HI_VILH_RX
        uint32_t LEDB_RX                     :1;      ///<BIT [11] LEDB_RX
        uint32_t HI_VILH_GPIO11              :1;      ///<BIT [12] HI_VILH_GPIO11
        uint32_t LEDB_GPIO11                 :1;      ///<BIT [13] LEDB_GPIO11
        uint32_t FLT_SEL                     :2;      ///<BIT [15:14] FLT_SEL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} PadControl_t;

typedef struct
{
    PadControl_t padControl;                                                // 0x0 : Pad_controls / Pad Control.
} PadControls_t;

COMPILE_ASSERT(offsetof(PadControls_t,padControl)==0x0,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PadControls_t rPadControls; ///< 0x14140900
extern volatile PadControls_t rPadControlsFpp; ///< 0xF4140900
