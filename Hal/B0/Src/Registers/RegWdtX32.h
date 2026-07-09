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
//! @brief wdt_x32 Registers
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
        uint32_t W8_USER                     :3;      ///<BIT [2:0] W8_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t W9_USER                     :3;      ///<BIT [6:4] W9_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t W10_USER                    :3;      ///<BIT [10:8] W10_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t W11_USER                    :3;      ///<BIT [14:12] W11_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t W12_USER                    :3;      ///<BIT [18:16] W12_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t W13_USER                    :3;      ///<BIT [22:20] W13_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t W14_USER                    :3;      ///<BIT [26:24] W14_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t W15_USER                    :3;      ///<BIT [30:28] W15_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} IntrW15w8User_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R8_INTR_ID                  :8;      ///<BIT [7:0] R8_INTR_ID
        uint32_t R9_INTR_ID                  :8;      ///<BIT [15:8] R9_INTR_ID
        uint32_t R10_INTR_ID                 :8;      ///<BIT [23:16] R10_INTR_ID
        uint32_t R11_INTR_ID                 :8;      ///<BIT [31:24] R11_INTR_ID
    } b;
} IntrR11r8Id_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W8_INTR_ID                  :8;      ///<BIT [7:0] W8_INTR_ID
        uint32_t W9_INTR_ID                  :8;      ///<BIT [15:8] W9_INTR_ID
        uint32_t W10_INTR_ID                 :8;      ///<BIT [23:16] W10_INTR_ID
        uint32_t W11_INTR_ID                 :8;      ///<BIT [31:24] W11_INTR_ID
    } b;
} IntrW11w8Id_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R8_USER                     :3;      ///<BIT [2:0] R8_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t R9_USER                     :3;      ///<BIT [6:4] R9_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t R10_USER                    :3;      ///<BIT [10:8] R10_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t R11_USER                    :3;      ///<BIT [14:12] R11_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t R12_USER                    :3;      ///<BIT [18:16] R12_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t R13_USER                    :3;      ///<BIT [22:20] R13_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t R14_USER                    :3;      ///<BIT [26:24] R14_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t R15_USER                    :3;      ///<BIT [30:28] R15_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} IntrR15r8User_t;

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
        uint32_t R8_INTR                     :1;      ///<BIT [8] R8_INTR
        uint32_t R9_INTR                     :1;      ///<BIT [9] R9_INTR
        uint32_t R10_INTR                    :1;      ///<BIT [10] R10_INTR
        uint32_t R11_INTR                    :1;      ///<BIT [11] R11_INTR
        uint32_t R12_INTR                    :1;      ///<BIT [12] R12_INTR
        uint32_t R13_INTR                    :1;      ///<BIT [13] R13_INTR
        uint32_t R14_INTR                    :1;      ///<BIT [14] R14_INTR
        uint32_t R15_INTR                    :1;      ///<BIT [15] R15_INTR
        uint32_t R16_INTR                    :1;      ///<BIT [16] R16_INTR
        uint32_t R17_INTR                    :1;      ///<BIT [17] R17_INTR
        uint32_t R18_INTR                    :1;      ///<BIT [18] R18_INTR
        uint32_t R19_INTR                    :1;      ///<BIT [19] R19_INTR
        uint32_t R20_INTR                    :1;      ///<BIT [20] R20_INTR
        uint32_t R21_INTR                    :1;      ///<BIT [21] R21_INTR
        uint32_t R22_INTR                    :1;      ///<BIT [22] R22_INTR
        uint32_t R23_INTR                    :1;      ///<BIT [23] R23_INTR
        uint32_t R24_INTR                    :1;      ///<BIT [24] R24_INTR
        uint32_t R25_INTR                    :1;      ///<BIT [25] R25_INTR
        uint32_t R26_INTR                    :1;      ///<BIT [26] R26_INTR
        uint32_t R27_INTR                    :1;      ///<BIT [27] R27_INTR
        uint32_t R28_INTR                    :1;      ///<BIT [28] R28_INTR
        uint32_t R29_INTR                    :1;      ///<BIT [29] R29_INTR
        uint32_t R30_INTR                    :1;      ///<BIT [30] R30_INTR
        uint32_t R31_INTR                    :1;      ///<BIT [31] R31_INTR
    } b;
} WdtX32IntrStatusRd_t;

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
        uint32_t W8_INTR                     :1;      ///<BIT [8] W8_INTR
        uint32_t W9_INTR                     :1;      ///<BIT [9] W9_INTR
        uint32_t W10_INTR                    :1;      ///<BIT [10] W10_INTR
        uint32_t W11_INTR                    :1;      ///<BIT [11] W11_INTR
        uint32_t W12_INTR                    :1;      ///<BIT [12] W12_INTR
        uint32_t W13_INTR                    :1;      ///<BIT [13] W13_INTR
        uint32_t W14_INTR                    :1;      ///<BIT [14] W14_INTR
        uint32_t W15_INTR                    :1;      ///<BIT [15] W15_INTR
        uint32_t W16_INTR                    :1;      ///<BIT [16] W16_INTR
        uint32_t W17_INTR                    :1;      ///<BIT [17] W17_INTR
        uint32_t W18_INTR                    :1;      ///<BIT [18] W18_INTR
        uint32_t W19_INTR                    :1;      ///<BIT [19] W19_INTR
        uint32_t W20_INTR                    :1;      ///<BIT [20] W20_INTR
        uint32_t W21_INTR                    :1;      ///<BIT [21] W21_INTR
        uint32_t W22_INTR                    :1;      ///<BIT [22] W22_INTR
        uint32_t W23_INTR                    :1;      ///<BIT [23] W23_INTR
        uint32_t W24_INTR                    :1;      ///<BIT [24] W24_INTR
        uint32_t W25_INTR                    :1;      ///<BIT [25] W25_INTR
        uint32_t W26_INTR                    :1;      ///<BIT [26] W26_INTR
        uint32_t W27_INTR                    :1;      ///<BIT [27] W27_INTR
        uint32_t W28_INTR                    :1;      ///<BIT [28] W28_INTR
        uint32_t W29_INTR                    :1;      ///<BIT [29] W29_INTR
        uint32_t W30_INTR                    :1;      ///<BIT [30] W30_INTR
        uint32_t W31_INTR                    :1;      ///<BIT [31] W31_INTR
    } b;
} WdtX32IntrStatusWr_t;

typedef struct
{
    WdtX32WdtControl_t wdtX32WdtControl;                                    // 0x0 : WDT_CONTROL / WDT_CONTROL
    WdtX32WdtTimeoutCnt_t wdtX32WdtTimeoutCnt;                              // 0x4 : WDT_TIMEOUT_CNT / WDT_TIMEOUT_CNT
    WdtX32Intrs_t wdtX32Intrs;                                              // 0x8 : INTERRUPTS / INTERRUPTS
    WdtX32IntrStatusRd_t wdtX32IntrStatusRd;                                // 0xC : INTR_STATUS_RD / INTR_STATUS_RD
    WdtX32IntrStatusWr_t wdtX32IntrStatusWr;                                // 0x10 : INTR_STATUS_WR / INTR_STATUS_WR
    uint8_t rsvd14[12];                                                     // 0x14 : rsvd_14 / rsvd_14
    IntrW11w8Id_t intrW15w12Id[2];                                          // 0x20 : INTR_W15W12_ID / INTR_W15W12_ID
    WdtX32IntrW3w0Id_t wdtX32IntrW7w4Id[2];                                 // 0x28 : INTR_W7W4_ID / INTR_W7W4_ID
    IntrR11r8Id_t intrR15r12Id[2];                                          // 0x30 : INTR_R15R12_ID / INTR_R15R12_ID
    WdtX32IntrR3r0Id_t wdtX32IntrR7r4Id[2];                                 // 0x38 : INTR_R7R4_ID / INTR_R7R4_ID
    uint32_t intrW15AddrW15IntrAddr;                                        // 0x40 : INTR_W15_ADDR / INTR_W15_ADDR
    uint32_t intrW14AddrW14IntrAddr;                                        // 0x44 : INTR_W14_ADDR / INTR_W14_ADDR
    uint32_t intrW13AddrW13IntrAddr;                                        // 0x48 : INTR_W13_ADDR / INTR_W13_ADDR
    uint32_t intrW12AddrW12IntrAddr;                                        // 0x4C : INTR_W12_ADDR / INTR_W12_ADDR
    uint32_t intrW11AddrW11IntrAddr;                                        // 0x50 : INTR_W11_ADDR / INTR_W11_ADDR
    uint32_t intrW10AddrW10IntrAddr;                                        // 0x54 : INTR_W10_ADDR / INTR_W10_ADDR
    uint32_t intrW9AddrW9IntrAddr;                                          // 0x58 : INTR_W9_ADDR / INTR_W9_ADDR
    uint32_t intrW8AddrW8IntrAddr;                                          // 0x5C : INTR_W8_ADDR / INTR_W8_ADDR
    uint32_t wdtX32IntrW7AddrW7IntrAddr;                                    // 0x60 : INTR_W7_ADDR / INTR_W7_ADDR
    uint32_t wdtX32IntrW6AddrW6IntrAddr;                                    // 0x64 : INTR_W6_ADDR / INTR_W6_ADDR
    uint32_t wdtX32IntrW5AddrW5IntrAddr;                                    // 0x68 : INTR_W5_ADDR / INTR_W5_ADDR
    uint32_t wdtX32IntrW4AddrW4IntrAddr;                                    // 0x6C : INTR_W4_ADDR / INTR_W4_ADDR
    uint32_t wdtX32IntrW3AddrW3IntrAddr;                                    // 0x70 : INTR_W3_ADDR / INTR_W3_ADDR
    uint32_t wdtX32IntrW2AddrW2IntrAddr;                                    // 0x74 : INTR_W2_ADDR / INTR_W2_ADDR
    uint32_t wdtX32IntrW1AddrW1IntrAddr;                                    // 0x78 : INTR_W1_ADDR / INTR_W1_ADDR
    uint32_t wdtX32IntrW0AddrW0IntrAddr;                                    // 0x7C : INTR_W0_ADDR / INTR_W0_ADDR
    uint32_t intrR15AddrR15IntrAddr;                                        // 0x80 : INTR_R15_ADDR / INTR_R15_ADDR
    uint32_t intrR14AddrR14IntrAddr;                                        // 0x84 : INTR_R14_ADDR / INTR_R14_ADDR
    uint32_t intrR13AddrR13IntrAddr;                                        // 0x88 : INTR_R13_ADDR / INTR_R13_ADDR
    uint32_t intrR12AddrR12IntrAddr;                                        // 0x8C : INTR_R12_ADDR / INTR_R12_ADDR
    uint32_t intrR11AddrR11IntrAddr;                                        // 0x90 : INTR_R11_ADDR / INTR_R11_ADDR
    uint32_t intrR10AddrR10IntrAddr;                                        // 0x94 : INTR_R10_ADDR / INTR_R10_ADDR
    uint32_t intrR9AddrR9IntrAddr;                                          // 0x98 : INTR_R9_ADDR / INTR_R9_ADDR
    uint32_t intrR8AddrR8IntrAddr;                                          // 0x9C : INTR_R8_ADDR / INTR_R8_ADDR
    uint32_t wdtX32IntrR7AddrR7IntrAddr;                                    // 0xA0 : INTR_R7_ADDR / INTR_R7_ADDR
    uint32_t wdtX32IntrR6AddrR6IntrAddr;                                    // 0xA4 : INTR_R6_ADDR / INTR_R6_ADDR
    uint32_t wdtX32IntrR5AddrR5IntrAddr;                                    // 0xA8 : INTR_R5_ADDR / INTR_R5_ADDR
    uint32_t wdtX32IntrR4AddrR4IntrAddr;                                    // 0xAC : INTR_R4_ADDR / INTR_R4_ADDR
    uint32_t wdtX32IntrR3AddrR3IntrAddr;                                    // 0xB0 : INTR_R3_ADDR / INTR_R3_ADDR
    uint32_t wdtX32IntrR2AddrR2IntrAddr;                                    // 0xB4 : INTR_R2_ADDR / INTR_R2_ADDR
    uint32_t wdtX32IntrR1AddrR1IntrAddr;                                    // 0xB8 : INTR_R1_ADDR / INTR_R1_ADDR
    uint32_t wdtX32IntrR0AddrR0IntrAddr;                                    // 0xBC : INTR_R0_ADDR / INTR_R0_ADDR
    IntrW15w8User_t intrW15w8User;                                          // 0xC0 : INTR_W15W8_USER / INTR_W15W8_USER
    WdtX32IntrW7w0User_t wdtX32IntrW7w0User;                                // 0xC4 : INTR_W7W0_USER / INTR_W7W0_USER
    IntrR15r8User_t intrR15r8User;                                          // 0xC8 : INTR_R15R8_USER / INTR_R15R8_USER
    WdtX32IntrR7r0User_t wdtX32IntrR7r0User;                                // 0xCC : INTR_R7R0_USER / INTR_R7R0_USER
    uint8_t rsvdD0[16];                                                     // 0xD0 : rsvd_d0 / rsvd_d0
    IntrW11w8Id_t intrW31w28Id[4];                                          // 0xE0 : INTR_W31W28_ID / INTR_W31W28_ID
    IntrR11r8Id_t intrR31r28Id[4];                                          // 0xF0 : INTR_R31R28_ID / INTR_R31R28_ID
    uint32_t intrW31AddrW31IntrAddr;                                        // 0x100 : INTR_W31_ADDR / INTR_W31_ADDR
    uint32_t intrW30AddrW30IntrAddr;                                        // 0x104 : INTR_W30_ADDR / INTR_W30_ADDR
    uint32_t intrW29AddrW29IntrAddr;                                        // 0x108 : INTR_W29_ADDR / INTR_W29_ADDR
    uint32_t intrW28AddrW28IntrAddr;                                        // 0x10C : INTR_W28_ADDR / INTR_W28_ADDR
    uint32_t intrW27AddrW27IntrAddr;                                        // 0x110 : INTR_W27_ADDR / INTR_W27_ADDR
    uint32_t intrW26AddrW26IntrAddr;                                        // 0x114 : INTR_W26_ADDR / INTR_W26_ADDR
    uint32_t intrW25AddrW25IntrAddr;                                        // 0x118 : INTR_W25_ADDR / INTR_W25_ADDR
    uint32_t intrW24AddrW24IntrAddr;                                        // 0x11C : INTR_W24_ADDR / INTR_W24_ADDR
    uint32_t intrW23AddrW23IntrAddr;                                        // 0x120 : INTR_W23_ADDR / INTR_W23_ADDR
    uint32_t intrW22AddrW22IntrAddr;                                        // 0x124 : INTR_W22_ADDR / INTR_W22_ADDR
    uint32_t intrW21AddrW21IntrAddr;                                        // 0x128 : INTR_W21_ADDR / INTR_W21_ADDR
    uint32_t intrW20AddrW20IntrAddr;                                        // 0x12C : INTR_W20_ADDR / INTR_W20_ADDR
    uint32_t intrW19AddrW19IntrAddr;                                        // 0x130 : INTR_W19_ADDR / INTR_W19_ADDR
    uint32_t intrW18AddrW18IntrAddr;                                        // 0x134 : INTR_W18_ADDR / INTR_W18_ADDR
    uint32_t intrW17AddrW17IntrAddr;                                        // 0x138 : INTR_W17_ADDR / INTR_W17_ADDR
    uint32_t intrW16AddrW16IntrAddr;                                        // 0x13C : INTR_W16_ADDR / INTR_W16_ADDR
    uint32_t intrR31AddrR31IntrAddr;                                        // 0x140 : INTR_R31_ADDR / INTR_R31_ADDR
    uint32_t intrR30AddrR30IntrAddr;                                        // 0x144 : INTR_R30_ADDR / INTR_R30_ADDR
    uint32_t intrR29AddrR29IntrAddr;                                        // 0x148 : INTR_R29_ADDR / INTR_R29_ADDR
    uint32_t intrR28AddrR28IntrAddr;                                        // 0x14C : INTR_R28_ADDR / INTR_R28_ADDR
    uint32_t intrR27AddrR27IntrAddr;                                        // 0x150 : INTR_R27_ADDR / INTR_R27_ADDR
    uint32_t intrR26AddrR26IntrAddr;                                        // 0x154 : INTR_R26_ADDR / INTR_R26_ADDR
    uint32_t intrR25AddrR25IntrAddr;                                        // 0x158 : INTR_R25_ADDR / INTR_R25_ADDR
    uint32_t intrR24AddrR24IntrAddr;                                        // 0x15C : INTR_R24_ADDR / INTR_R24_ADDR
    uint32_t intrR23AddrR23IntrAddr;                                        // 0x160 : INTR_R23_ADDR / INTR_R23_ADDR
    uint32_t intrR22AddrR22IntrAddr;                                        // 0x164 : INTR_R22_ADDR / INTR_R22_ADDR
    uint32_t intrR21AddrR21IntrAddr;                                        // 0x168 : INTR_R21_ADDR / INTR_R21_ADDR
    uint32_t intrR20AddrR20IntrAddr;                                        // 0x16C : INTR_R20_ADDR / INTR_R20_ADDR
    uint32_t intrR19AddrR19IntrAddr;                                        // 0x170 : INTR_R19_ADDR / INTR_R19_ADDR
    uint32_t intrR18AddrR18IntrAddr;                                        // 0x174 : INTR_R18_ADDR / INTR_R18_ADDR
    uint32_t intrR17AddrR17IntrAddr;                                        // 0x178 : INTR_R17_ADDR / INTR_R17_ADDR
    uint32_t intrR16AddrR16IntrAddr;                                        // 0x17C : INTR_R16_ADDR / INTR_R16_ADDR
    IntrW15w8User_t intrW31w24User[2];                                      // 0x180 : INTR_W31W24_USER / INTR_W31W24_USER
    IntrR15r8User_t intrR31r24User[2];                                      // 0x188 : INTR_R31R24_USER / INTR_R31R24_USER
} WdtX32_t;

COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrStatusRd)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrStatusWr)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW15AddrW15IntrAddr)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW14AddrW14IntrAddr)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW13AddrW13IntrAddr)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW12AddrW12IntrAddr)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW11AddrW11IntrAddr)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW10AddrW10IntrAddr)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW9AddrW9IntrAddr)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW8AddrW8IntrAddr)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW7AddrW7IntrAddr)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW6AddrW6IntrAddr)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW5AddrW5IntrAddr)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW4AddrW4IntrAddr)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW3AddrW3IntrAddr)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW2AddrW2IntrAddr)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW1AddrW1IntrAddr)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrW0AddrW0IntrAddr)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR15AddrR15IntrAddr)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR14AddrR14IntrAddr)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR13AddrR13IntrAddr)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR12AddrR12IntrAddr)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR11AddrR11IntrAddr)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR10AddrR10IntrAddr)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR9AddrR9IntrAddr)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR8AddrR8IntrAddr)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR7AddrR7IntrAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR6AddrR6IntrAddr)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR5AddrR5IntrAddr)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR4AddrR4IntrAddr)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR3AddrR3IntrAddr)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR2AddrR2IntrAddr)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR1AddrR1IntrAddr)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,wdtX32IntrR0AddrR0IntrAddr)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW31AddrW31IntrAddr)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW30AddrW30IntrAddr)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW29AddrW29IntrAddr)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW28AddrW28IntrAddr)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW27AddrW27IntrAddr)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW26AddrW26IntrAddr)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW25AddrW25IntrAddr)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW24AddrW24IntrAddr)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW23AddrW23IntrAddr)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW22AddrW22IntrAddr)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW21AddrW21IntrAddr)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW20AddrW20IntrAddr)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW19AddrW19IntrAddr)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW18AddrW18IntrAddr)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW17AddrW17IntrAddr)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrW16AddrW16IntrAddr)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR31AddrR31IntrAddr)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR30AddrR30IntrAddr)==0x144,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR29AddrR29IntrAddr)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR28AddrR28IntrAddr)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR27AddrR27IntrAddr)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR26AddrR26IntrAddr)==0x154,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR25AddrR25IntrAddr)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR24AddrR24IntrAddr)==0x15C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR23AddrR23IntrAddr)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR22AddrR22IntrAddr)==0x164,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR21AddrR21IntrAddr)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR20AddrR20IntrAddr)==0x16C,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR19AddrR19IntrAddr)==0x170,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR18AddrR18IntrAddr)==0x174,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR17AddrR17IntrAddr)==0x178,"check register structure offset");
COMPILE_ASSERT(offsetof(WdtX32_t,intrR16AddrR16IntrAddr)==0x17C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile WdtX32_t rUAxiWdtC0M0; ///< 0x10117000
extern volatile WdtX32_t rUAxiWdtC1M0; ///< 0x10117800
