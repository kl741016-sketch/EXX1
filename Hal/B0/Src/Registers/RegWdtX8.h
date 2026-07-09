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
//! @brief wdt_x8 Registers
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

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R0_INTR                     :1;      ///<BIT [0] R0_INTR
        uint32_t R1_INTR                     :1;      ///<BIT [1] R1_INTR
        uint32_t R2_INTR                     :1;      ///<BIT [2] R2_INTR
        uint32_t R3_INTR                     :1;      ///<BIT [3] R3_INTR
        uint32_t R4_INTR                     :1;      ///<BIT [4] R4_INTR
        uint32_t R5_INTR                     :1;      ///<BIT [5] R5_INTR
        uint32_t R6_INTR                     :1;      ///<BIT [6] R6_INTR
        uint32_t R7_INTR                     :1;      ///<BIT [7] R7_INTR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} WdtX8IntrStatusRd_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W0_INTR                     :1;      ///<BIT [0] W0_INTR
        uint32_t W1_INTR                     :1;      ///<BIT [1] W1_INTR
        uint32_t W2_INTR                     :1;      ///<BIT [2] W2_INTR
        uint32_t W3_INTR                     :1;      ///<BIT [3] W3_INTR
        uint32_t W4_INTR                     :1;      ///<BIT [4] W4_INTR
        uint32_t W5_INTR                     :1;      ///<BIT [5] W5_INTR
        uint32_t W6_INTR                     :1;      ///<BIT [6] W6_INTR
        uint32_t W7_INTR                     :1;      ///<BIT [7] W7_INTR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} WdtX8IntrStatusWr_t;

typedef struct
{
    WdtX32WdtControl_t wdtX8WdtControl;                                     // 0x0 : WDT_CONTROL / WDT_CONTROL
    WdtX32WdtTimeoutCnt_t wdtX8WdtTimeoutCnt;                               // 0x4 : WDT_TIMEOUT_CNT / WDT_TIMEOUT_CNT
    WdtX32Intrs_t wdtX8Intrs;                                               // 0x8 : INTERRUPTS / INTERRUPTS
    WdtX8IntrStatusRd_t wdtX8IntrStatusRd;                                  // 0xC : INTR_STATUS_RD / INTR_STATUS_RD
    WdtX8IntrStatusWr_t wdtX8IntrStatusWr;                                  // 0x10 : INTR_STATUS_WR / INTR_STATUS_WR
    uint8_t rsvd14[20];                                                     // 0x14 : rsvd_14 / rsvd_14
    WdtX32IntrW3w0Id_t wdtX8IntrW7w4Id[2];                                  // 0x28 : INTR_W7W4_ID / INTR_W7W4_ID
    uint8_t rsvd30[8];                                                      // 0x30 : rsvd_30 / rsvd_30
    WdtX32IntrR3r0Id_t wdtX8IntrR7r4Id[2];                                  // 0x38 : INTR_R7R4_ID / INTR_R7R4_ID
    uint8_t rsvd40[32];                                                     // 0x40 : rsvd_40 / rsvd_40
    uint32_t wdtX8IntrW7AddrW7IntrAddr;                                     // 0x60 : INTR_W7_ADDR / INTR_W7_ADDR
    uint32_t wdtX8IntrW6AddrW6IntrAddr;                                     // 0x64 : INTR_W6_ADDR / INTR_W6_ADDR
    uint32_t wdtX8IntrW5AddrW5IntrAddr;                                     // 0x68 : INTR_W5_ADDR / INTR_W5_ADDR
    uint32_t wdtX8IntrW4AddrW4IntrAddr;                                     // 0x6C : INTR_W4_ADDR / INTR_W4_ADDR
    uint32_t wdtX8IntrW3AddrW3IntrAddr;                                     // 0x70 : INTR_W3_ADDR / INTR_W3_ADDR
    uint32_t wdtX8IntrW2AddrW2IntrAddr;                                     // 0x74 : INTR_W2_ADDR / INTR_W2_ADDR
    uint32_t wdtX8IntrW1AddrW1IntrAddr;                                     // 0x78 : INTR_W1_ADDR / INTR_W1_ADDR
    uint32_t wdtX8IntrW0AddrW0IntrAddr;                                     // 0x7C : INTR_W0_ADDR / INTR_W0_ADDR
    uint8_t rsvd80[32];                                                     // 0x80 : rsvd_80 / rsvd_80
    uint32_t wdtX8IntrR7AddrR7IntrAddr;                                     // 0xA0 : INTR_R7_ADDR / INTR_R7_ADDR
    uint32_t wdtX8IntrR6AddrR6IntrAddr;                                     // 0xA4 : INTR_R6_ADDR / INTR_R6_ADDR
    uint32_t wdtX8IntrR5AddrR5IntrAddr;                                     // 0xA8 : INTR_R5_ADDR / INTR_R5_ADDR
    uint32_t wdtX8IntrR4AddrR4IntrAddr;                                     // 0xAC : INTR_R4_ADDR / INTR_R4_ADDR
    uint32_t wdtX8IntrR3AddrR3IntrAddr;                                     // 0xB0 : INTR_R3_ADDR / INTR_R3_ADDR
    uint32_t wdtX8IntrR2AddrR2IntrAddr;                                     // 0xB4 : INTR_R2_ADDR / INTR_R2_ADDR
    uint32_t wdtX8IntrR1AddrR1IntrAddr;                                     // 0xB8 : INTR_R1_ADDR / INTR_R1_ADDR
    uint32_t wdtX8IntrR0AddrR0IntrAddr;                                     // 0xBC : INTR_R0_ADDR / INTR_R0_ADDR
    uint8_t rsvdC0[4];                                                      // 0xC0 : rsvd_c0 / rsvd_c0
    WdtX32IntrW7w0User_t wdtX8IntrW7w0User;                                 // 0xC4 : INTR_W7W0_USER / INTR_W7W0_USER
    uint8_t rsvdC8[4];                                                      // 0xC8 : rsvd_c8 / rsvd_c8
    WdtX32IntrR7r0User_t wdtX8IntrR7r0User;                                 // 0xCC : INTR_R7R0_USER / INTR_R7R0_USER
} WdtX8_t;

COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrStatusRd)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrStatusWr)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW7AddrW7IntrAddr)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW6AddrW6IntrAddr)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW5AddrW5IntrAddr)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW4AddrW4IntrAddr)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW3AddrW3IntrAddr)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW2AddrW2IntrAddr)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW1AddrW1IntrAddr)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrW0AddrW0IntrAddr)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR7AddrR7IntrAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR6AddrR6IntrAddr)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR5AddrR5IntrAddr)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR4AddrR4IntrAddr)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR3AddrR3IntrAddr)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR2AddrR2IntrAddr)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR1AddrR1IntrAddr)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8_t,wdtX8IntrR0AddrR0IntrAddr)==0xBC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile WdtX8_t rUAxiWdtC0Fpp0; ///< 0x10117400
extern volatile WdtX8_t rUAxiWdtC0Fpp1; ///< 0x10117500
extern volatile WdtX8_t rUAxiWdtC0Fpp2; ///< 0x10117600
extern volatile WdtX8_t rUAxiWdtC0Fpp3; ///< 0x10117700
extern volatile WdtX8_t rUAxiWdtC1Fpp0; ///< 0x10117C00
extern volatile WdtX8_t rUAxiWdtC1Fpp1; ///< 0x10117D00
extern volatile WdtX8_t rUAxiWdtC1Fpp2; ///< 0x10117E00
extern volatile WdtX8_t rUAxiWdtC1Fpp3; ///< 0x10117F00
