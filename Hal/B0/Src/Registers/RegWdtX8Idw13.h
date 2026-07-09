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
//! @brief wdt_x8_idw13 Registers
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
        uint32_t R0_INTR_ID                  :13;     ///<BIT [12:0] R0_INTR_ID
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t R1_INTR_ID                  :13;     ///<BIT [28:16] R1_INTR_ID
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} IntrR1r0Id_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W0_INTR_ID                  :13;     ///<BIT [12:0] W0_INTR_ID
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t W1_INTR_ID                  :13;     ///<BIT [28:16] W1_INTR_ID
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} IntrW1w0Id_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WDT_INT_DIS                 :1;      ///<BIT [0] WDT_INT_DIS
        uint32_t FW_TMO_TEST                 :1;      ///<BIT [1] FW_TMO_TEST
        uint32_t FW_INT_RST                  :1;      ///<BIT [2] FW_INT_RST
        uint32_t WDT_SRST                    :1;      ///<BIT [3] WDT_SRST
        uint32_t INTR_STATUS_CLR             :1;      ///<BIT [4] INTR_STATUS_CLR
        uint32_t WDT_HOLD_DIS                :1;      ///<BIT [5] WDT_HOLD_DIS
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] Reserved
    } b;
} WdtX8Idw13WdtControl_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMEOUT_CNT                 :16;     ///<BIT [15:0] TIMEOUT_CNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} WdtX8Idw13WdtTimeoutCnt_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WDT_INT                     :1;      ///<BIT [0] WDT_INT
        uint32_t WDT_FINT                    :1;      ///<BIT [1] WDT_FINT
        uint32_t WDT_TMO_RST                 :1;      ///<BIT [2] WDT_TMO_RST
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} WdtX8Idw13Intrs_t;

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
} WdtX8Idw13IntrStatusRd_t;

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
} WdtX8Idw13IntrStatusWr_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W0_USER                     :3;      ///<BIT [2:0] W0_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t W1_USER                     :3;      ///<BIT [6:4] W1_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t W2_USER                     :3;      ///<BIT [10:8] W2_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t W3_USER                     :3;      ///<BIT [14:12] W3_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t W4_USER                     :3;      ///<BIT [18:16] W4_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t W5_USER                     :3;      ///<BIT [22:20] W5_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t W6_USER                     :3;      ///<BIT [26:24] W6_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t W7_USER                     :3;      ///<BIT [30:28] W7_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} WdtX8Idw13IntrW7w0User_t;

/// @brief 0xCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R0_USER                     :3;      ///<BIT [2:0] R0_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t R1_USER                     :3;      ///<BIT [6:4] R1_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t R2_USER                     :3;      ///<BIT [10:8] R2_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t R3_USER                     :3;      ///<BIT [14:12] R3_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t R4_USER                     :3;      ///<BIT [18:16] R4_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t R5_USER                     :3;      ///<BIT [22:20] R5_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t R6_USER                     :3;      ///<BIT [26:24] R6_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t R7_USER                     :3;      ///<BIT [30:28] R7_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} WdtX8Idw13IntrR7r0User_t;

typedef struct
{
    WdtX8Idw13WdtControl_t wdtX8Idw13WdtControl;                            // 0x0 : WDT_CONTROL / WDT_CONTROL
    WdtX8Idw13WdtTimeoutCnt_t wdtX8Idw13WdtTimeoutCnt;                      // 0x4 : WDT_TIMEOUT_CNT / WDT_TIMEOUT_CNT
    WdtX8Idw13Intrs_t wdtX8Idw13Intrs;                                      // 0x8 : INTERRUPTS / INTERRUPTS
    WdtX8Idw13IntrStatusRd_t wdtX8Idw13IntrStatusRd;                        // 0xC : INTR_STATUS_RD / INTR_STATUS_RD
    WdtX8Idw13IntrStatusWr_t wdtX8Idw13IntrStatusWr;                        // 0x10 : INTR_STATUS_WR / INTR_STATUS_WR
    uint8_t rsvd14[20];                                                     // 0x14 : rsvd_14 / rsvd_14
    IntrW1w0Id_t intrW7w6Id[4];                                             // 0x28 : INTR_W7W6_ID / INTR_W7W6_ID
    IntrR1r0Id_t intrR7r6Id[4];                                             // 0x38 : INTR_R7R6_ID / INTR_R7R6_ID
    uint8_t rsvd48[24];                                                     // 0x48 : rsvd_48 / rsvd_48
    uint32_t wdtX8Idw13IntrW7AddrW7IntrAddr;                                // 0x60 : INTR_W7_ADDR / INTR_W7_ADDR
    uint32_t wdtX8Idw13IntrW6AddrW6IntrAddr;                                // 0x64 : INTR_W6_ADDR / INTR_W6_ADDR
    uint32_t wdtX8Idw13IntrW5AddrW5IntrAddr;                                // 0x68 : INTR_W5_ADDR / INTR_W5_ADDR
    uint32_t wdtX8Idw13IntrW4AddrW4IntrAddr;                                // 0x6C : INTR_W4_ADDR / INTR_W4_ADDR
    uint32_t wdtX8Idw13IntrW3AddrW3IntrAddr;                                // 0x70 : INTR_W3_ADDR / INTR_W3_ADDR
    uint32_t wdtX8Idw13IntrW2AddrW2IntrAddr;                                // 0x74 : INTR_W2_ADDR / INTR_W2_ADDR
    uint32_t wdtX8Idw13IntrW1AddrW1IntrAddr;                                // 0x78 : INTR_W1_ADDR / INTR_W1_ADDR
    uint32_t wdtX8Idw13IntrW0AddrW0IntrAddr;                                // 0x7C : INTR_W0_ADDR / INTR_W0_ADDR
    uint8_t rsvd80[32];                                                     // 0x80 : rsvd_80 / rsvd_80
    uint32_t wdtX8Idw13IntrR7AddrR7IntrAddr;                                // 0xA0 : INTR_R7_ADDR / INTR_R7_ADDR
    uint32_t wdtX8Idw13IntrR6AddrR6IntrAddr;                                // 0xA4 : INTR_R6_ADDR / INTR_R6_ADDR
    uint32_t wdtX8Idw13IntrR5AddrR5IntrAddr;                                // 0xA8 : INTR_R5_ADDR / INTR_R5_ADDR
    uint32_t wdtX8Idw13IntrR4AddrR4IntrAddr;                                // 0xAC : INTR_R4_ADDR / INTR_R4_ADDR
    uint32_t wdtX8Idw13IntrR3AddrR3IntrAddr;                                // 0xB0 : INTR_R3_ADDR / INTR_R3_ADDR
    uint32_t wdtX8Idw13IntrR2AddrR2IntrAddr;                                // 0xB4 : INTR_R2_ADDR / INTR_R2_ADDR
    uint32_t wdtX8Idw13IntrR1AddrR1IntrAddr;                                // 0xB8 : INTR_R1_ADDR / INTR_R1_ADDR
    uint32_t wdtX8Idw13IntrR0AddrR0IntrAddr;                                // 0xBC : INTR_R0_ADDR / INTR_R0_ADDR
    uint8_t rsvdC0[4];                                                      // 0xC0 : rsvd_c0 / rsvd_c0
    WdtX8Idw13IntrW7w0User_t wdtX8Idw13IntrW7w0User;                        // 0xC4 : INTR_W7W0_USER / INTR_W7W0_USER
    uint8_t rsvdC8[4];                                                      // 0xC8 : rsvd_c8 / rsvd_c8
    WdtX8Idw13IntrR7r0User_t wdtX8Idw13IntrR7r0User;                        // 0xCC : INTR_R7R0_USER / INTR_R7R0_USER
} WdtX8Idw13_t;

COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13WdtControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13WdtTimeoutCnt)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13Intrs)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrStatusRd)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrStatusWr)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW7AddrW7IntrAddr)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW6AddrW6IntrAddr)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW5AddrW5IntrAddr)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW4AddrW4IntrAddr)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW3AddrW3IntrAddr)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW2AddrW2IntrAddr)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW1AddrW1IntrAddr)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW0AddrW0IntrAddr)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR7AddrR7IntrAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR6AddrR6IntrAddr)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR5AddrR5IntrAddr)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR4AddrR4IntrAddr)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR3AddrR3IntrAddr)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR2AddrR2IntrAddr)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR1AddrR1IntrAddr)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR0AddrR0IntrAddr)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrW7w0User)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX8Idw13_t,wdtX8Idw13IntrR7r0User)==0xCC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile WdtX8Idw13_t rUAxiWdtPcieApbBdg; ///< 0x10117300
