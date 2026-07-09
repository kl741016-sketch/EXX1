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
//! @file
//! @brief ARM R8 Local Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  ARM R8 Local Registers structure definitions
//-----------------------------------------------------------------------------
///  @brief 0x18000000 : ROMENTRY0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY0 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY0           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000000_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY0    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_t;

///  @brief 0x18000004 : ROMENTRY1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY1 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY1           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000004_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY1    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8826_t;

///  @brief 0x18000008 : ROMENTRY2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY2 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY2           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000008_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY2    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8827_t;

///  @brief 0x1800000C : ROMENTRY3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY3 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY3           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R1800000C_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY3    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8828_t;

///  @brief 0x18000010 : ROMENTRY4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY4 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY4           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000010_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY4    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8829_t;

///  @brief 0x18000014 : ROMENTRY5 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY5 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY5           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000014_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY5    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8830_t;

///  @brief 0x18000018 : ROMENTRY6 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY6 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY6           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000018_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY6    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8831_t;

///  @brief 0x1800001C : ROMENTRY7 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY7 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY7           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R1800001C_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY7    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8832_t;

///  @brief 0x18000020 : ROMENTRY8 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY8 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY8           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000020_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY8    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8833_t;

///  @brief 0x18000024 : ROMENTRY9 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY9 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY9           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000024_11_2_RSVD         :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY9    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8834_t;

///  @brief 0x18000028 : ROMENTRY10 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY10 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY10           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000028_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY10    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8835_t;

///  @brief 0x1800002C : ROMENTRY11 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY11 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY11           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R1800002C_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY11    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8836_t;

///  @brief 0x18000030 : ROMENTRY12 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY12 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY12           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000030_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY12    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8837_t;

///  @brief 0x18000034 : ROMENTRY13 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY13 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY13           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000034_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY13    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8838_t;

///  @brief 0x18000038 : ROMENTRY14 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY14 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY14           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R18000038_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY14    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8839_t;

///  @brief 0x1800003C : ROMENTRY15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMPONENTPRESENT_ROM_ENTRY15 : 1;         ///<BIT [0] Indicates whether the component is present : 1 when component is present, 0 otherwise
        uint32_t FORMAT_ROM_ENTRY15           : 1;         ///<BIT [1] Format of the ROM table entry : 1 for 32-bit format, 0 for 8-bit format, in this rom this is set to 1
        uint32_t R1800003C_11_2_RSVD          :10;         ///<BIT [11:2] Reserved.
        uint32_t ADDRESSOFFSET_ROM_ENTRY15    :20;         ///<BIT [31:12] Address offset for the debug component.
    } b;
} RomentryCl0Cr0_8840_t;

///  @brief 0x18000FD0 : ROMPIDR4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2               : 4;         ///<BIT [3:0] ARM Limited.
        uint32_t SIZE                : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18000FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Rompidr4Cl0Cr0_t;

///  @brief 0x18000FE0 : ROMPIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0              : 8;         ///<BIT [7:0] Least significant byte of the ROM table part number.
        uint32_t R18000FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Rompidr0Cl0Cr0_t;

///  @brief 0x18000FE4 : ROMPIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1              : 4;         ///<BIT [3:0] Most significant nibble of the ROM table part number.
        uint32_t DES_0               : 4;         ///<BIT [7:4] ARM Limited.
        uint32_t R18000FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Rompidr1Cl0Cr0_t;

///  @brief 0x18000FE8 : ROMPIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1               : 3;         ///<BIT [2:0] ARM Limited.
        uint32_t JEDEC               : 1;         ///<BIT [3] Indicates a JEP106 identity code is used.
        uint32_t REVISION            : 4;         ///<BIT [7:4] r0p0.
        uint32_t R18000FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Rompidr2Cl0Cr0_t;

///  @brief 0x18000FEC : ROMPIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD                : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND              : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18000FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Rompidr3Cl0Cr0_t;

///  @brief 0x18000FF0 : ROMCIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0             : 8;         ///<BIT [7:0] Preamble byte 0.
        uint32_t R18000FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Romcidr0Cl0Cr0_t;

///  @brief 0x18000FF4 : ROMCIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1             : 4;         ///<BIT [3:0] Preamble byte 1.
        uint32_t CLASS               : 4;         ///<BIT [7:4] Component Class.
        uint32_t R18000FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Romcidr1Cl0Cr0_t;

///  @brief 0x18000FF8 : ROMCIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2             : 8;         ///<BIT [7:0] Preamble byte 2.
        uint32_t R18000FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Romcidr2Cl0Cr0_t;

///  @brief 0x18000FFC : ROMCIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3             : 8;         ///<BIT [7:0] Preamble byte 3.
        uint32_t R18000FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Romcidr3Cl0Cr0_t;

///  @brief 0x18010088 : External Debug Status and Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS_CL0_CR0    : 6;         ///<BIT [5:0] Debug status flags.
        uint32_t ERR_CL0_CR0       : 1;         ///<BIT [6] Cumulative error flag.
        uint32_t A_CL0_CR0         : 1;         ///<BIT [7] System Error interrupt pending.
        uint32_t EL_CL0_CR0        : 2;         ///<BIT [9:8] Exception level.
        uint32_t RW_CL0_CR0        : 4;         ///<BIT [13:10] Exception level Execution state status.
        uint32_t HDE_CL0_CR0       : 1;         ///<BIT [14] Halting debug enable.
        uint32_t R18010088_15_RSVD : 1;         ///<BIT [15] Reserved.
        uint32_t SDD_CL0_CR0       : 1;         ///<BIT [16] Secure debug disabled.
        uint32_t R18010088_17_RSVD : 1;         ///<BIT [17] Reserved.
        uint32_t NS_CL0_CR0        : 1;         ///<BIT [18] Non-secure status.
        uint32_t R18010088_19_RSVD : 1;         ///<BIT [19] Reserved.
        uint32_t MA_CL0_CR0        : 1;         ///<BIT [20] Memory access mode.
        uint32_t TDA_CL0_CR0       : 1;         ///<BIT [21] Traps accesses to the following Debug System registers:
        uint32_t INTDIS_CL0_CR0    : 2;         ///<BIT [23:22] Interrupt disable.
        uint32_t ITE_CL0_CR0       : 1;         ///<BIT [24] ITR empty.
        uint32_t PIPEADV_CL0_CR0   : 1;         ///<BIT [25] Pipeline advance.
        uint32_t TXU_CL0_CR0       : 1;         ///<BIT [26] DTRTX underrun.
        uint32_t RXO_CL0_CR0       : 1;         ///<BIT [27] DTRRX overrun.
        uint32_t ITO_CL0_CR0       : 1;         ///<BIT [28] EDITR overrun.
        uint32_t TXFULL_CL0_CR0    : 1;         ///<BIT [29] DTRTX full.
        uint32_t RXFULL_CL0_CR0    : 1;         ///<BIT [30] DTRRX full.
        uint32_t R18010088_31_RSVD : 1;         ///<BIT [31] Reserved.
    } b;
} ExtDbgStatAndCtrlRegisterCl0Cr0_t;

///  @brief 0x18010090 : External Debug Reserve Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18010090_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t CSE_CL0_CR0         : 1;         ///<BIT [2] Clear Sticky Error.
        uint32_t CSPA_CL0_CR0        : 1;         ///<BIT [3] Clear Sticky Pipeline Advance.
        uint32_t CBRRQ_CL0_CR0       : 1;         ///<BIT [4] Allow imprecise entry to Debug state.
        uint32_t R18010090_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} ExtDbgReserveCtrlRegisterCl0Cr0_t;

///  @brief 0x18010100 : Debug Breakpoint Value Registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18010100_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR0         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison
    } b;
} DbgBreakpoiValRegisterCl0Cr0_t;

///  @brief 0x18010140 : Debug Breakpoint Control Registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR0            : 1;         ///<BIT [0] Enable breakpoint DBGBVR<n>_EL1.
        uint32_t PMC_CL0_CR0          : 2;         ///<BIT [2:1] Privilege mode control.
        uint32_t R18010140_4_3_RSVD   : 2;         ///<BIT [4:3] Reserved.
        uint32_t BAS_CL0_CR0          : 4;         ///<BIT [8:5] Byte address select.
        uint32_t R18010140_12_9_RSVD  : 4;         ///<BIT [12:9] Reserved.
        uint32_t HMC_CL0_CR0          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR0          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR0          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t BT_CL0_CR0           : 4;         ///<BIT [23:20] Breakpoint Type.
        uint32_t R18010140_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DbgBreakpoiCtrlRegisterCl0Cr0_t;

///  @brief 0x18010180 : Debug Watchpoint Value Registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18010180_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR0         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison.
    } b;
} DbgWatchpoiValRegisterCl0Cr0_t;

///  @brief 0x180101C0 : Debug Watchpoint Control Registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR0            : 1;         ///<BIT [0] Enable watchpoint n.
        uint32_t PAC_CL0_CR0          : 2;         ///<BIT [2:1] Privilege of access control.
        uint32_t LSC_CL0_CR0          : 2;         ///<BIT [4:3] Load/store control.
        uint32_t BAS_CL0_CR0          : 8;         ///<BIT [12:5] Byte address select.
        uint32_t HMC_CL0_CR0          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR0          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR0          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t WT_CL0_CR0           : 1;         ///<BIT [20] Watchpoint type.
        uint32_t R180101C0_23_21_RSVD : 3;         ///<BIT [23:21] Reserved.
        uint32_t MASK_CL0_CR0         : 5;         ///<BIT [28:24] Address mask.
        uint32_t R180101C0_31_29_RSVD : 3;         ///<BIT [31:29] Reserved.
    } b;
} DbgWatchpoiCtrlRegisterCl0Cr0_t;

///  @brief 0x18010310 : External Debug Power/Reset Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORENPDRQ_CL0_CR0   : 1;         ///<BIT [0] Core no powerdown request.
        uint32_t CWRR_CL0_CR0        : 1;         ///<BIT [1] Warm reset request.
        uint32_t R18010310_2_RSVD    : 1;         ///<BIT [2] Reserved.
        uint32_t COREPURQ_CL0_CR0    : 1;         ///<BIT [3] Core powerup request.
        uint32_t R18010310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgPowerRstCtrlRegisterCl0Cr0_t;

///  @brief 0x18010314 : External Debug Processor Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PU_CL0_CR0           : 1;         ///<BIT [0] Core powerup status bit.
        uint32_t SPD_CL0_CR0          : 1;         ///<BIT [1] Sticky core powerdown status bit.
        uint32_t R_CL0_CR0            : 1;         ///<BIT [2] Core reset status bit.
        uint32_t SR_CL0_CR0           : 1;         ///<BIT [3] Sticky core reset status bit.
        uint32_t HALTED_CL0_CR0       : 1;         ///<BIT [4] Halted status bit.
        uint32_t OSLK_CL0_CR0         : 1;         ///<BIT [5] OS lock status bit.
        uint32_t DLK_CL0_CR0          : 1;         ///<BIT [6] OS Double Lock status bit.
        uint32_t EDAD_CL0_CR0         : 1;         ///<BIT [7] External debug access disable status.
        uint32_t SDAD_CL0_CR0         : 1;         ///<BIT [8] Sticky EDAD error.
        uint32_t EPMAD_CL0_CR0        : 1;         ///<BIT [9] External Performance Monitors access disable status.
        uint32_t SPMAD_CL0_CR0        : 1;         ///<BIT [10] Sticky EPMAD error.
        uint32_t SDR_CL0_CR0          : 1;         ///<BIT [11] Sticky debug restart.
        uint32_t R18010314_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} ExtDbgProcessoStatRegisterCl0Cr0_t;

///  @brief 0x18010FA0 : Debug Claim Tag Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR0   : 8;         ///<BIT [7:0] Set CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR0 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagSetRegisterCl0Cr0_t;

///  @brief 0x18010FA4 : Debug Claim Tag Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR0   : 8;         ///<BIT [7:0] Read or clear CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR0 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagClrRegisterCl0Cr0_t;

///  @brief 0x18010FB4 : External Debug Lock Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR0         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR0         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR0         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18010FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} ExtDbgLockStatRegisterCl0Cr0_t;

///  @brief 0x18010FB8 : Debug Authentication Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR0         : 2;         ///<BIT [1:0] Non-secure invasive debug.
        uint32_t NSNID_CL0_CR0        : 2;         ///<BIT [3:2] Non-secure non-invasive debug.
        uint32_t R18010FB8_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t HID_CL0_CR0          : 2;         ///<BIT [9:8] Hyp invasive debug.
        uint32_t HNID_CL0_CR0         : 2;         ///<BIT [11:10] Hyp non-invasive debug.
        uint32_t R18010FB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} DbgAuthentiStatRegisterCl0Cr0_t;

///  @brief 0x18010FC4 : External Debug Device ID register 1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSROFFSET_CL0_CR0  : 4;         ///<BIT [3:0] This field indicates the offset applied to PC samples returned by reads of EDPCSR.
        uint32_t R18010FC4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgDeviceIdRegister1Cl0Cr0_t;

///  @brief 0x18010FC8 : External Debug Device ID register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSAMPLE_CL0_CR0     : 4;         ///<BIT [3:0] Indicates the level of Sample-based profiling support using external debug registers 40 through 43.
        uint32_t R18010FC8_23_4_RSVD  :20;         ///<BIT [23:4] Reserved.
        uint32_t AUXREGS_CL0_CR0      : 4;         ///<BIT [27:24] Indicates support for Auxiliary registers.
        uint32_t R18010FC8_31_28_RSVD : 4;         ///<BIT [31:28] Reserved.
    } b;
} ExtDbgDeviceIdRegister0Cl0Cr0_t;

///  @brief 0x18010FCC : External Debug Device Type register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR0       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR0         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18010FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ExtDbgDeviceTypeRegisterCl0Cr0_t;

///  @brief 0x18010FD0 : DBGPIDR4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR0       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR0        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18010FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr4Cl0Cr0_t;

///  @brief 0x18010FE0 : DBGPIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR0      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18010FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr0Cl0Cr0_t;

///  @brief 0x18010FE4 : DBGPIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR0      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR0       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18010FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr1Cl0Cr0_t;

///  @brief 0x18010FE8 : DBGPIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR0       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR0       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR0    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18010FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr2Cl0Cr0_t;

///  @brief 0x18010FEC : DBGPIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR0        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR0      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18010FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr3Cl0Cr0_t;

///  @brief 0x18010FF0 : DBGCIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18010FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr0Cl0Cr0_t;

///  @brief 0x18010FF4 : DBGCIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR0     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR0       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18010FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr1Cl0Cr0_t;

///  @brief 0x18010FF8 : DBGCIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18010FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr2Cl0Cr0_t;

///  @brief 0x18010FFC : DBGCIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18010FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr3Cl0Cr0_t;

///  @brief 0x18011400 : Performance Monitors Event Type Registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVTCOUNT_CL0_CR0     :10;         ///<BIT [9:0] Event to count.
        uint32_t R18011400_24_10_RSVD :15;         ///<BIT [24:10] Reserved.
        uint32_t MT_CL0_CR0           : 1;         ///<BIT [25] Multi-threading.
        uint32_t M_CL0_CR0            : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR0          : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR0          : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR0          : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR0            : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR0            : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsEvtTypeRegisterCl0Cr0_t;

///  @brief 0x1801147C : Performance Monitors Cycle Counter Filter Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801147C_25_0_RSVD :26;         ///<BIT [25:0] Reserved.
        uint32_t M_CL0_CR0           : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR0         : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR0         : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR0         : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR0           : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR0           : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsCycleCntrFilterRegisterCl0Cr0_t;

///  @brief 0x18011C00 : Performance Monitors Count Enable Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter enable bit for PMEVCNTR<x>.
        uint32_t R18011C00_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR enable bit.
    } b;
} PerformaMonitorsCntEnSetRegisterCl0Cr0_t;

///  @brief 0x18011C20 : Performance Monitors Count Enable Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter disable bit for PMEVCNTR<x>.
        uint32_t R18011C20_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR disable bit.
    } b;
} PerformaMonitorsCntEnClrRegisterCl0Cr0_t;

///  @brief 0x18011C40 : Performance Monitors Interrupt Enable Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t R18011C40_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request enable bit.
    } b;
} PerformaMonitorsIntrEnSetRegisterCl0Cr0_t;

///  @brief 0x18011C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t R18011C60_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request disable bit.
    } b;
} PerformaMonitorsIntrEnClrRegisterCl0Cr0_t;

///  @brief 0x18011C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t R18011C80_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatClrRegisterCl0_t;

///  @brief 0x18011CA0 : Performance Monitors Software Increment register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t R18011CA0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t R18011CA0_31_RSVD   : 1;         ///<BIT [31] Reserved.
    } b;
} PerformaMonitorsSwIncremenRegisterCl0Cr0_t;

///  @brief 0x18011CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR0          : 1;         ///<BIT [0] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR0          : 1;         ///<BIT [1] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR0          : 1;         ///<BIT [2] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR0          : 1;         ///<BIT [3] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t R18011CC0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatSetRegisterCl0_t;

///  @brief 0x18011E00 : Performance Monitors Configuration Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t N_CL0_CR0            : 8;         ///<BIT [7:0] Number of counters implemented in addition to the cycle counter, PMCCNTR.
        uint32_t SIZE_CL0_CR0         : 6;         ///<BIT [13:8] Size of counters.
        uint32_t CC_CL0_CR0           : 1;         ///<BIT [14] Dedicated cycle counter (counter 31) supported.
        uint32_t CCD_CL0_CR0          : 1;         ///<BIT [15] Cycle counter has prescale.
        uint32_t EX_CL0_CR0           : 1;         ///<BIT [16] Export supported.
        uint32_t NA_CL0_CR0           : 1;         ///<BIT [17] This feature is not supported, so this bit is RES0.
        uint32_t WT_CL0_CR0           : 1;         ///<BIT [18] This feature is not supported, so this bit is RES0.
        uint32_t UEN_CL0_CR0          : 1;         ///<BIT [19] User-mode Enable Register supported.
        uint32_t R18011E00_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} PerformaMonitorsCfgRegisterCl0Cr0_t;

///  @brief 0x18011E04 : Performance Monitors Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR0           : 1;         ///<BIT [0] Enable.
        uint32_t P_CL0_CR0           : 1;         ///<BIT [1] Event counter reset.
        uint32_t C_CL0_CR0           : 1;         ///<BIT [2] Cycle counter reset.
        uint32_t D_CL0_CR0           : 1;         ///<BIT [3] Clock divider.
        uint32_t X_CL0_CR0           : 1;         ///<BIT [4] Enable export of events in an IMPLEMENTATION DEFINED event stream.
        uint32_t DP_CL0_CR0          : 1;         ///<BIT [5] Disable cycle counter when event counting is prohibited.
        uint32_t LC_CL0_CR0          : 1;         ///<BIT [6] Long cycle counter enable.
        uint32_t R18011E04_10_7_RSVD : 4;         ///<BIT [10:7] Reserved.
        uint32_t N_CL0_CR0           : 5;         ///<BIT [15:11] Number of event counters.
        uint32_t IDCODE_CL0_CR0      : 8;         ///<BIT [23:16] Identification code:
        uint32_t IMP_CL0_CR0         : 8;         ///<BIT [31:24] Implementer code:
    } b;
} PerformaMonitorsCtrlRegisterCl0Cr0_t;

///  @brief 0x18011E08 : User Enable Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR0          : 1;         ///<BIT [0] User mode access enable bit.
        uint32_t R18011E08_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} UserEnRegisterCl0Cr0_t;

///  @brief 0x18011E20 : Performance Monitors Common Event Identification register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_INCR_CL0_CR0                : 1;         ///<BIT [0] Instruction architecturally executed, condition check pass - software increment:
        uint32_t L1I_CACHE_REFILL_CL0_CR0       : 1;         ///<BIT [1] L1 Instruction cache refill:
        uint32_t L1I_TLB_REFILL_CL0_CR0         : 1;         ///<BIT [2] L1 Instruction TLB refill:
        uint32_t L1D_CACHE_REFILL_CL0_CR0       : 1;         ///<BIT [3] L1 Data cache refill:
        uint32_t L1D_CACHE_CL0_CR0              : 1;         ///<BIT [4] L1 Data cache access:
        uint32_t L1D_TLB_REFILL_CL0_CR0         : 1;         ///<BIT [5] L1 Data TLB refill:
        uint32_t LD_RETIRED_CL0_CR0             : 1;         ///<BIT [6] Instruction architecturally executed, condition check pass - load:
        uint32_t ST_RETIRED_CL0_CR0             : 1;         ///<BIT [7] Instruction architecturally executed, condition check pass - store:
        uint32_t INST_RETIRED_CL0_CR0           : 1;         ///<BIT [8] Instruction architecturally executed:
        uint32_t EXC_TAKEN_CL0_CR0              : 1;         ///<BIT [9] Exception taken:
        uint32_t EXC_RETURN_CL0_CR0             : 1;         ///<BIT [10] Instruction architecturally executed, condition check pass - exception return:
        uint32_t CID_WRITE_RETIRED_CL0_CR0      : 1;         ///<BIT [11] Instruction architecturally executed, condition check pass - write to CONTEXTIDR:
        uint32_t PC_WRITE_RETIRED_CL0_CR0       : 1;         ///<BIT [12] Instruction architecturally executed, condition check pass - software change of the PC:
        uint32_t BR_IMMED_RETIRED_CL0_CR0       : 1;         ///<BIT [13] Instruction architecturally executed - immediate branch:
        uint32_t BR_RETURN_RETIRED_CL0_CR0      : 1;         ///<BIT [14] Instruction architecturally executed, condition check pass - procedure return:
        uint32_t UNALIGNED_LDST_RETIRED_CL0_CR0 : 1;         ///<BIT [15] Instruction architecturally executed, condition check pass - unaligned load or store:
        uint32_t BR_MIS_PRED_CL0_CR0            : 1;         ///<BIT [16] Mispredicted or not predicted branch speculatively executed:
        uint32_t CPU_CYCLES_CL0_CR0             : 1;         ///<BIT [17] Cycle:
        uint32_t BR_PRED_CL0_CR0                : 1;         ///<BIT [18] Predictable branch speculatively executed:
        uint32_t MEM_ACCESS_CL0_CR0             : 1;         ///<BIT [19] Data memory access:
        uint32_t L1I_CACHE_CL0_CR0              : 1;         ///<BIT [20] L1 Instruction cache access:
        uint32_t L1D_CACHE_WB_CL0_CR0           : 1;         ///<BIT [21] L1 Data cache Write-Back:
        uint32_t L2D_CACHE_CL0_CR0              : 1;         ///<BIT [22] L2 Data cache access:
        uint32_t L2D_CACHE_REFILL_CL0_CR0       : 1;         ///<BIT [23] L2 Data cache refill:
        uint32_t L2D_CACHE_WB_CL0_CR0           : 1;         ///<BIT [24] L2 Data cache Write-Back:
        uint32_t BUS_ACCESS_CL0_CR0             : 1;         ///<BIT [25] Bus access:
        uint32_t MEMORY_ERROR_CL0_CR0           : 1;         ///<BIT [26] Local memory error:
        uint32_t INST_SPEC_CL0_CR0              : 1;         ///<BIT [27] Instruction speculatively executed:
        uint32_t TTBR_WRITE_RETIRED_CL0_CR0     : 1;         ///<BIT [28] TTBR write, architecturally executed, condition check pass - write to
        uint32_t BUS_CYCLES_CL0_CR0             : 1;         ///<BIT [29] Bus cycle:
        uint32_t CHAIN_CL0_CR0                  : 1;         ///<BIT [30] Chain.
        uint32_t L1D_CACHE_ALLOCATE_CL0_CR0     : 1;         ///<BIT [31] L1 Data cache allocate:
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister0Cl0_t;

///  @brief 0x18011E24 : Performance Monitors Common Event Identification register 1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L2D_CACHE_ALLOCATE_CL0_CR0 : 1;         ///<BIT [0] 0 This event is not implemented.
        uint32_t R18011E24_31_1_RSVD        :31;         ///<BIT [31:1] Reserved.
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister1Cl0_t;

///  @brief 0x18011FB4 : Performance Monitors Lock Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR0         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR0         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR0         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18011FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} PerformaMonitorsLockStatRegisterCl0Cr0_t;

///  @brief 0x18011FB8 : Performance Monitors Authentication Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18011FB8_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t NSNID_CL0_CR0       : 2;         ///<BIT [3:2] Holds the same value as DBGAUTHSTATUS_EL1.NSNID.
        uint32_t R18011FB8_5_4_RSVD  : 2;         ///<BIT [5:4] Reserved.
        uint32_t SNID_CL0_CR0        : 2;         ///<BIT [7:6] Holds the same value as DBGAUTHSTATUS_EL1.SNID.
        uint32_t R18011FB8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsAuthentiStatRegisterCl0Cr0_t;

///  @brief 0x18011FBC : Performance Monitors Device Architecture register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR0    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR0  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR0   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR0 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} PerformaMonitorsDeviceArchitecRegisterCl0Cr0_t;

///  @brief 0x18011FCC : Performance Monitors Device Type register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR0       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR0         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18011FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsDeviceTypeRegisterCl0Cr0_t;

///  @brief 0x18011FD0 : PMPIDR4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR0       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR0        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18011FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr4Cl0Cr0_t;

///  @brief 0x18011FE0 : PMPIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR0      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18011FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr0Cl0Cr0_t;

///  @brief 0x18011FE4 : PMPIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR0      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR0       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18011FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr1Cl0Cr0_t;

///  @brief 0x18011FE8 : PMPIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR0       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR0       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR0    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18011FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr2Cl0Cr0_t;

///  @brief 0x18011FEC : PMPIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR0        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR0      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18011FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr3Cl0Cr0_t;

///  @brief 0x18011FF0 : PMCIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18011FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr0Cl0Cr0_t;

///  @brief 0x18011FF4 : PMCIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR0     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR0       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18011FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr1Cl0Cr0_t;

///  @brief 0x18011FF8 : PMCIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18011FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr2Cl0Cr0_t;

///  @brief 0x18011FFC : PMCIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR0     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18011FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr3Cl0Cr0_t;

///  @brief 0x18012088 : External Debug Status and Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS_CL0_CR1    : 6;         ///<BIT [5:0] Debug status flags.
        uint32_t ERR_CL0_CR1       : 1;         ///<BIT [6] Cumulative error flag.
        uint32_t A_CL0_CR1         : 1;         ///<BIT [7] System Error interrupt pending.
        uint32_t EL_CL0_CR1        : 2;         ///<BIT [9:8] Exception level.
        uint32_t RW_CL0_CR1        : 4;         ///<BIT [13:10] Exception level Execution state status.
        uint32_t HDE_CL0_CR1       : 1;         ///<BIT [14] Halting debug enable.
        uint32_t R18012088_15_RSVD : 1;         ///<BIT [15] Reserved.
        uint32_t SDD_CL0_CR1       : 1;         ///<BIT [16] Secure debug disabled.
        uint32_t R18012088_17_RSVD : 1;         ///<BIT [17] Reserved.
        uint32_t NS_CL0_CR1        : 1;         ///<BIT [18] Non-secure status.
        uint32_t R18012088_19_RSVD : 1;         ///<BIT [19] Reserved.
        uint32_t MA_CL0_CR1        : 1;         ///<BIT [20] Memory access mode.
        uint32_t TDA_CL0_CR1       : 1;         ///<BIT [21] Traps accesses to the following Debug System registers:
        uint32_t INTDIS_CL0_CR1    : 2;         ///<BIT [23:22] Interrupt disable.
        uint32_t ITE_CL0_CR1       : 1;         ///<BIT [24] ITR empty.
        uint32_t PIPEADV_CL0_CR1   : 1;         ///<BIT [25] Pipeline advance.
        uint32_t TXU_CL0_CR1       : 1;         ///<BIT [26] DTRTX underrun.
        uint32_t RXO_CL0_CR1       : 1;         ///<BIT [27] DTRRX overrun.
        uint32_t ITO_CL0_CR1       : 1;         ///<BIT [28] EDITR overrun.
        uint32_t TXFULL_CL0_CR1    : 1;         ///<BIT [29] DTRTX full.
        uint32_t RXFULL_CL0_CR1    : 1;         ///<BIT [30] DTRRX full.
        uint32_t R18012088_31_RSVD : 1;         ///<BIT [31] Reserved.
    } b;
} ExtDbgStatAndCtrlRegisterCl0Cr1_t;

///  @brief 0x18012090 : External Debug Reserve Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18012090_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t CSE_CL0_CR1         : 1;         ///<BIT [2] Clear Sticky Error.
        uint32_t CSPA_CL0_CR1        : 1;         ///<BIT [3] Clear Sticky Pipeline Advance.
        uint32_t CBRRQ_CL0_CR1       : 1;         ///<BIT [4] Allow imprecise entry to Debug state.
        uint32_t R18012090_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} ExtDbgReserveCtrlRegisterCl0Cr1_t;

///  @brief 0x18012100 : Debug Breakpoint Value Registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18012100_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR1         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison
    } b;
} DbgBreakpoiValRegisterCl0Cr1_t;

///  @brief 0x18012140 : Debug Breakpoint Control Registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR1            : 1;         ///<BIT [0] Enable breakpoint DBGBVR<n>_EL1.
        uint32_t PMC_CL0_CR1          : 2;         ///<BIT [2:1] Privilege mode control.
        uint32_t R18012140_4_3_RSVD   : 2;         ///<BIT [4:3] Reserved.
        uint32_t BAS_CL0_CR1          : 4;         ///<BIT [8:5] Byte address select.
        uint32_t R18012140_12_9_RSVD  : 4;         ///<BIT [12:9] Reserved.
        uint32_t HMC_CL0_CR1          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR1          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR1          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t BT_CL0_CR1           : 4;         ///<BIT [23:20] Breakpoint Type.
        uint32_t R18012140_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DbgBreakpoiCtrlRegisterCl0Cr1_t;

///  @brief 0x18012180 : Debug Watchpoint Value Registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18012180_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR1         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison.
    } b;
} DbgWatchpoiValRegisterCl0Cr1_t;

///  @brief 0x180121C0 : Debug Watchpoint Control Registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR1            : 1;         ///<BIT [0] Enable watchpoint n.
        uint32_t PAC_CL0_CR1          : 2;         ///<BIT [2:1] Privilege of access control.
        uint32_t LSC_CL0_CR1          : 2;         ///<BIT [4:3] Load/store control.
        uint32_t BAS_CL0_CR1          : 8;         ///<BIT [12:5] Byte address select.
        uint32_t HMC_CL0_CR1          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR1          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR1          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t WT_CL0_CR1           : 1;         ///<BIT [20] Watchpoint type.
        uint32_t R180121C0_23_21_RSVD : 3;         ///<BIT [23:21] Reserved.
        uint32_t MASK_CL0_CR1         : 5;         ///<BIT [28:24] Address mask.
        uint32_t R180121C0_31_29_RSVD : 3;         ///<BIT [31:29] Reserved.
    } b;
} DbgWatchpoiCtrlRegisterCl0Cr1_t;

///  @brief 0x18012310 : External Debug Power/Reset Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORENPDRQ_CL0_CR1   : 1;         ///<BIT [0] Core no powerdown request.
        uint32_t CWRR_CL0_CR1        : 1;         ///<BIT [1] Warm reset request.
        uint32_t R18012310_2_RSVD    : 1;         ///<BIT [2] Reserved.
        uint32_t COREPURQ_CL0_CR1    : 1;         ///<BIT [3] Core powerup request.
        uint32_t R18012310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgPowerRstCtrlRegisterCl0Cr1_t;

///  @brief 0x18012314 : External Debug Processor Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PU_CL0_CR1           : 1;         ///<BIT [0] Core powerup status bit.
        uint32_t SPD_CL0_CR1          : 1;         ///<BIT [1] Sticky core powerdown status bit.
        uint32_t R_CL0_CR1            : 1;         ///<BIT [2] Core reset status bit.
        uint32_t SR_CL0_CR1           : 1;         ///<BIT [3] Sticky core reset status bit.
        uint32_t HALTED_CL0_CR1       : 1;         ///<BIT [4] Halted status bit.
        uint32_t OSLK_CL0_CR1         : 1;         ///<BIT [5] OS lock status bit.
        uint32_t DLK_CL0_CR1          : 1;         ///<BIT [6] OS Double Lock status bit.
        uint32_t EDAD_CL0_CR1         : 1;         ///<BIT [7] External debug access disable status.
        uint32_t SDAD_CL0_CR1         : 1;         ///<BIT [8] Sticky EDAD error.
        uint32_t EPMAD_CL0_CR1        : 1;         ///<BIT [9] External Performance Monitors access disable status.
        uint32_t SPMAD_CL0_CR1        : 1;         ///<BIT [10] Sticky EPMAD error.
        uint32_t SDR_CL0_CR1          : 1;         ///<BIT [11] Sticky debug restart.
        uint32_t R18012314_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} ExtDbgProcessoStatRegisterCl0Cr1_t;

///  @brief 0x18012FA0 : Debug Claim Tag Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR1   : 8;         ///<BIT [7:0] Set CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR1 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagSetRegisterCl0Cr1_t;

///  @brief 0x18012FA4 : Debug Claim Tag Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR1   : 8;         ///<BIT [7:0] Read or clear CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR1 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagClrRegisterCl0Cr1_t;

///  @brief 0x18012FB4 : External Debug Lock Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR1         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR1         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR1         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18012FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} ExtDbgLockStatRegisterCl0Cr1_t;

///  @brief 0x18012FB8 : Debug Authentication Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR1         : 2;         ///<BIT [1:0] Non-secure invasive debug.
        uint32_t NSNID_CL0_CR1        : 2;         ///<BIT [3:2] Non-secure non-invasive debug.
        uint32_t R18012FB8_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t HID_CL0_CR1          : 2;         ///<BIT [9:8] Hyp invasive debug.
        uint32_t HNID_CL0_CR1         : 2;         ///<BIT [11:10] Hyp non-invasive debug.
        uint32_t R18012FB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} DbgAuthentiStatRegisterCl0Cr1_t;

///  @brief 0x18012FC4 : External Debug Device ID register 1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSROFFSET_CL0_CR1  : 4;         ///<BIT [3:0] This field indicates the offset applied to PC samples returned by reads of EDPCSR.
        uint32_t R18012FC4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgDeviceIdRegister1Cl0Cr1_t;

///  @brief 0x18012FC8 : External Debug Device ID register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSAMPLE_CL0_CR1     : 4;         ///<BIT [3:0] Indicates the level of Sample-based profiling support using external debug registers 40 through 43.
        uint32_t R18012FC8_23_4_RSVD  :20;         ///<BIT [23:4] Reserved.
        uint32_t AUXREGS_CL0_CR1      : 4;         ///<BIT [27:24] Indicates support for Auxiliary registers.
        uint32_t R18012FC8_31_28_RSVD : 4;         ///<BIT [31:28] Reserved.
    } b;
} ExtDbgDeviceIdRegister0Cl0Cr1_t;

///  @brief 0x18012FCC : External Debug Device Type register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR1       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR1         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18012FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ExtDbgDeviceTypeRegisterCl0Cr1_t;

///  @brief 0x18012FD0 : DBGPIDR4 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR1       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR1        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18012FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr4Cl0Cr1_t;

///  @brief 0x18012FE0 : DBGPIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR1      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18012FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr0Cl0Cr1_t;

///  @brief 0x18012FE4 : DBGPIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR1      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR1       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18012FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr1Cl0Cr1_t;

///  @brief 0x18012FE8 : DBGPIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR1       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR1       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR1    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18012FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr2Cl0Cr1_t;

///  @brief 0x18012FEC : DBGPIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR1        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR1      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18012FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr3Cl0Cr1_t;

///  @brief 0x18012FF0 : DBGCIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18012FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr0Cl0Cr1_t;

///  @brief 0x18012FF4 : DBGCIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR1     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR1       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18012FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr1Cl0Cr1_t;

///  @brief 0x18012FF8 : DBGCIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18012FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr2Cl0Cr1_t;

///  @brief 0x18012FFC : DBGCIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18012FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr3Cl0Cr1_t;

///  @brief 0x18013400 : Performance Monitors Event Type Registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVTCOUNT_CL0_CR1     :10;         ///<BIT [9:0] Event to count.
        uint32_t R18013400_24_10_RSVD :15;         ///<BIT [24:10] Reserved.
        uint32_t MT_CL0_CR1           : 1;         ///<BIT [25] Multi-threading.
        uint32_t M_CL0_CR1            : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR1          : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR1          : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR1          : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR1            : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR1            : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsEvtTypeRegisterCl0Cr1_t;

///  @brief 0x1801347C : Performance Monitors Cycle Counter Filter Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801347C_25_0_RSVD :26;         ///<BIT [25:0] Reserved.
        uint32_t M_CL0_CR1           : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR1         : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR1         : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR1         : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR1           : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR1           : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsCycleCntrFilterRegisterCl0Cr1_t;

///  @brief 0x18013C00 : Performance Monitors Count Enable Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter enable bit for PMEVCNTR<x>.
        uint32_t R18013C00_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR enable bit.
    } b;
} PerformaMonitorsCntEnSetRegisterCl0Cr1_t;

///  @brief 0x18013C20 : Performance Monitors Count Enable Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter disable bit for PMEVCNTR<x>.
        uint32_t R18013C20_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR disable bit.
    } b;
} PerformaMonitorsCntEnClrRegisterCl0Cr1_t;

///  @brief 0x18013C40 : Performance Monitors Interrupt Enable Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t R18013C40_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request enable bit.
    } b;
} PerformaMonitorsIntrEnSetRegisterCl0Cr1_t;

///  @brief 0x18013C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t R18013C60_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request disable bit.
    } b;
} PerformaMonitorsIntrEnClrRegisterCl0Cr1_t;

///  @brief 0x18013C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t R18013C80_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatClrRegisterCl0_8995_t;

///  @brief 0x18013CA0 : Performance Monitors Software Increment register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t R18013CA0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t R18013CA0_31_RSVD   : 1;         ///<BIT [31] Reserved.
    } b;
} PerformaMonitorsSwIncremenRegisterCl0Cr1_t;

///  @brief 0x18013CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR1          : 1;         ///<BIT [0] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR1          : 1;         ///<BIT [1] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR1          : 1;         ///<BIT [2] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR1          : 1;         ///<BIT [3] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t R18013CC0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatSetRegisterCl0_8997_t;

///  @brief 0x18013E00 : Performance Monitors Configuration Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t N_CL0_CR1            : 8;         ///<BIT [7:0] Number of counters implemented in addition to the cycle counter, PMCCNTR.
        uint32_t SIZE_CL0_CR1         : 6;         ///<BIT [13:8] Size of counters.
        uint32_t CC_CL0_CR1           : 1;         ///<BIT [14] Dedicated cycle counter (counter 31) supported.
        uint32_t CCD_CL0_CR1          : 1;         ///<BIT [15] Cycle counter has prescale.
        uint32_t EX_CL0_CR1           : 1;         ///<BIT [16] Export supported.
        uint32_t NA_CL0_CR1           : 1;         ///<BIT [17] This feature is not supported, so this bit is RES0.
        uint32_t WT_CL0_CR1           : 1;         ///<BIT [18] This feature is not supported, so this bit is RES0.
        uint32_t UEN_CL0_CR1          : 1;         ///<BIT [19] User-mode Enable Register supported.
        uint32_t R18013E00_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} PerformaMonitorsCfgRegisterCl0Cr1_t;

///  @brief 0x18013E04 : Performance Monitors Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR1           : 1;         ///<BIT [0] Enable.
        uint32_t P_CL0_CR1           : 1;         ///<BIT [1] Event counter reset.
        uint32_t C_CL0_CR1           : 1;         ///<BIT [2] Cycle counter reset.
        uint32_t D_CL0_CR1           : 1;         ///<BIT [3] Clock divider.
        uint32_t X_CL0_CR1           : 1;         ///<BIT [4] Enable export of events in an IMPLEMENTATION DEFINED event stream.
        uint32_t DP_CL0_CR1          : 1;         ///<BIT [5] Disable cycle counter when event counting is prohibited.
        uint32_t LC_CL0_CR1          : 1;         ///<BIT [6] Long cycle counter enable.
        uint32_t R18013E04_10_7_RSVD : 4;         ///<BIT [10:7] Reserved.
        uint32_t N_CL0_CR1           : 5;         ///<BIT [15:11] Number of event counters.
        uint32_t IDCODE_CL0_CR1      : 8;         ///<BIT [23:16] Identification code:
        uint32_t IMP_CL0_CR1         : 8;         ///<BIT [31:24] Implementer code:
    } b;
} PerformaMonitorsCtrlRegisterCl0Cr1_t;

///  @brief 0x18013E08 : User Enable Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR1          : 1;         ///<BIT [0] User mode access enable bit.
        uint32_t R18013E08_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} UserEnRegisterCl0Cr1_t;

///  @brief 0x18013E20 : Performance Monitors Common Event Identification register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_INCR_CL0_CR1                : 1;         ///<BIT [0] Instruction architecturally executed, condition check pass - software increment:
        uint32_t L1I_CACHE_REFILL_CL0_CR1       : 1;         ///<BIT [1] L1 Instruction cache refill:
        uint32_t L1I_TLB_REFILL_CL0_CR1         : 1;         ///<BIT [2] L1 Instruction TLB refill:
        uint32_t L1D_CACHE_REFILL_CL0_CR1       : 1;         ///<BIT [3] L1 Data cache refill:
        uint32_t L1D_CACHE_CL0_CR1              : 1;         ///<BIT [4] L1 Data cache access:
        uint32_t L1D_TLB_REFILL_CL0_CR1         : 1;         ///<BIT [5] L1 Data TLB refill:
        uint32_t LD_RETIRED_CL0_CR1             : 1;         ///<BIT [6] Instruction architecturally executed, condition check pass - load:
        uint32_t ST_RETIRED_CL0_CR1             : 1;         ///<BIT [7] Instruction architecturally executed, condition check pass - store:
        uint32_t INST_RETIRED_CL0_CR1           : 1;         ///<BIT [8] Instruction architecturally executed:
        uint32_t EXC_TAKEN_CL0_CR1              : 1;         ///<BIT [9] Exception taken:
        uint32_t EXC_RETURN_CL0_CR1             : 1;         ///<BIT [10] Instruction architecturally executed, condition check pass - exception return:
        uint32_t CID_WRITE_RETIRED_CL0_CR1      : 1;         ///<BIT [11] Instruction architecturally executed, condition check pass - write to CONTEXTIDR:
        uint32_t PC_WRITE_RETIRED_CL0_CR1       : 1;         ///<BIT [12] Instruction architecturally executed, condition check pass - software change of the PC:
        uint32_t BR_IMMED_RETIRED_CL0_CR1       : 1;         ///<BIT [13] Instruction architecturally executed - immediate branch:
        uint32_t BR_RETURN_RETIRED_CL0_CR1      : 1;         ///<BIT [14] Instruction architecturally executed, condition check pass - procedure return:
        uint32_t UNALIGNED_LDST_RETIRED_CL0_CR1 : 1;         ///<BIT [15] Instruction architecturally executed, condition check pass - unaligned load or store:
        uint32_t BR_MIS_PRED_CL0_CR1            : 1;         ///<BIT [16] Mispredicted or not predicted branch speculatively executed:
        uint32_t CPU_CYCLES_CL0_CR1             : 1;         ///<BIT [17] Cycle:
        uint32_t BR_PRED_CL0_CR1                : 1;         ///<BIT [18] Predictable branch speculatively executed:
        uint32_t MEM_ACCESS_CL0_CR1             : 1;         ///<BIT [19] Data memory access:
        uint32_t L1I_CACHE_CL0_CR1              : 1;         ///<BIT [20] L1 Instruction cache access:
        uint32_t L1D_CACHE_WB_CL0_CR1           : 1;         ///<BIT [21] L1 Data cache Write-Back:
        uint32_t L2D_CACHE_CL0_CR1              : 1;         ///<BIT [22] L2 Data cache access:
        uint32_t L2D_CACHE_REFILL_CL0_CR1       : 1;         ///<BIT [23] L2 Data cache refill:
        uint32_t L2D_CACHE_WB_CL0_CR1           : 1;         ///<BIT [24] L2 Data cache Write-Back:
        uint32_t BUS_ACCESS_CL0_CR1             : 1;         ///<BIT [25] Bus access:
        uint32_t MEMORY_ERROR_CL0_CR1           : 1;         ///<BIT [26] Local memory error:
        uint32_t INST_SPEC_CL0_CR1              : 1;         ///<BIT [27] Instruction speculatively executed:
        uint32_t TTBR_WRITE_RETIRED_CL0_CR1     : 1;         ///<BIT [28] TTBR write, architecturally executed, condition check pass - write to
        uint32_t BUS_CYCLES_CL0_CR1             : 1;         ///<BIT [29] Bus cycle:
        uint32_t CHAIN_CL0_CR1                  : 1;         ///<BIT [30] Chain.
        uint32_t L1D_CACHE_ALLOCATE_CL0_CR1     : 1;         ///<BIT [31] L1 Data cache allocate:
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9001_t;

///  @brief 0x18013E24 : Performance Monitors Common Event Identification register 1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L2D_CACHE_ALLOCATE_CL0_CR1 : 1;         ///<BIT [0] 0 This event is not implemented.
        uint32_t R18013E24_31_1_RSVD        :31;         ///<BIT [31:1] Reserved.
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9002_t;

///  @brief 0x18013FB4 : Performance Monitors Lock Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR1         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR1         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR1         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18013FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} PerformaMonitorsLockStatRegisterCl0Cr1_t;

///  @brief 0x18013FB8 : Performance Monitors Authentication Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18013FB8_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t NSNID_CL0_CR1       : 2;         ///<BIT [3:2] Holds the same value as DBGAUTHSTATUS_EL1.NSNID.
        uint32_t R18013FB8_5_4_RSVD  : 2;         ///<BIT [5:4] Reserved.
        uint32_t SNID_CL0_CR1        : 2;         ///<BIT [7:6] Holds the same value as DBGAUTHSTATUS_EL1.SNID.
        uint32_t R18013FB8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsAuthentiStatRegisterCl0Cr1_t;

///  @brief 0x18013FBC : Performance Monitors Device Architecture register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR1    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR1  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR1   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR1 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} PerformaMonitorsDeviceArchitecRegisterCl0Cr1_t;

///  @brief 0x18013FCC : Performance Monitors Device Type register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR1       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR1         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18013FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsDeviceTypeRegisterCl0Cr1_t;

///  @brief 0x18013FD0 : PMPIDR4 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR1       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR1        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18013FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr4Cl0Cr1_t;

///  @brief 0x18013FE0 : PMPIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR1      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18013FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr0Cl0Cr1_t;

///  @brief 0x18013FE4 : PMPIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR1      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR1       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18013FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr1Cl0Cr1_t;

///  @brief 0x18013FE8 : PMPIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR1       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR1       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR1    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18013FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr2Cl0Cr1_t;

///  @brief 0x18013FEC : PMPIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR1        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR1      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18013FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr3Cl0Cr1_t;

///  @brief 0x18013FF0 : PMCIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18013FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr0Cl0Cr1_t;

///  @brief 0x18013FF4 : PMCIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR1     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR1       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18013FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr1Cl0Cr1_t;

///  @brief 0x18013FF8 : PMCIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18013FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr2Cl0Cr1_t;

///  @brief 0x18013FFC : PMCIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR1     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18013FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr3Cl0Cr1_t;

///  @brief 0x18014088 : External Debug Status and Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS_CL0_CR2    : 6;         ///<BIT [5:0] Debug status flags.
        uint32_t ERR_CL0_CR2       : 1;         ///<BIT [6] Cumulative error flag.
        uint32_t A_CL0_CR2         : 1;         ///<BIT [7] System Error interrupt pending.
        uint32_t EL_CL0_CR2        : 2;         ///<BIT [9:8] Exception level.
        uint32_t RW_CL0_CR2        : 4;         ///<BIT [13:10] Exception level Execution state status.
        uint32_t HDE_CL0_CR2       : 1;         ///<BIT [14] Halting debug enable.
        uint32_t R18014088_15_RSVD : 1;         ///<BIT [15] Reserved.
        uint32_t SDD_CL0_CR2       : 1;         ///<BIT [16] Secure debug disabled.
        uint32_t R18014088_17_RSVD : 1;         ///<BIT [17] Reserved.
        uint32_t NS_CL0_CR2        : 1;         ///<BIT [18] Non-secure status.
        uint32_t R18014088_19_RSVD : 1;         ///<BIT [19] Reserved.
        uint32_t MA_CL0_CR2        : 1;         ///<BIT [20] Memory access mode.
        uint32_t TDA_CL0_CR2       : 1;         ///<BIT [21] Traps accesses to the following Debug System registers:
        uint32_t INTDIS_CL0_CR2    : 2;         ///<BIT [23:22] Interrupt disable.
        uint32_t ITE_CL0_CR2       : 1;         ///<BIT [24] ITR empty.
        uint32_t PIPEADV_CL0_CR2   : 1;         ///<BIT [25] Pipeline advance.
        uint32_t TXU_CL0_CR2       : 1;         ///<BIT [26] DTRTX underrun.
        uint32_t RXO_CL0_CR2       : 1;         ///<BIT [27] DTRRX overrun.
        uint32_t ITO_CL0_CR2       : 1;         ///<BIT [28] EDITR overrun.
        uint32_t TXFULL_CL0_CR2    : 1;         ///<BIT [29] DTRTX full.
        uint32_t RXFULL_CL0_CR2    : 1;         ///<BIT [30] DTRRX full.
        uint32_t R18014088_31_RSVD : 1;         ///<BIT [31] Reserved.
    } b;
} ExtDbgStatAndCtrlRegisterCl0Cr2_t;

///  @brief 0x18014090 : External Debug Reserve Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18014090_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t CSE_CL0_CR2         : 1;         ///<BIT [2] Clear Sticky Error.
        uint32_t CSPA_CL0_CR2        : 1;         ///<BIT [3] Clear Sticky Pipeline Advance.
        uint32_t CBRRQ_CL0_CR2       : 1;         ///<BIT [4] Allow imprecise entry to Debug state.
        uint32_t R18014090_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} ExtDbgReserveCtrlRegisterCl0Cr2_t;

///  @brief 0x18014100 : Debug Breakpoint Value Registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18014100_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR2         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison
    } b;
} DbgBreakpoiValRegisterCl0Cr2_t;

///  @brief 0x18014140 : Debug Breakpoint Control Registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR2            : 1;         ///<BIT [0] Enable breakpoint DBGBVR<n>_EL1.
        uint32_t PMC_CL0_CR2          : 2;         ///<BIT [2:1] Privilege mode control.
        uint32_t R18014140_4_3_RSVD   : 2;         ///<BIT [4:3] Reserved.
        uint32_t BAS_CL0_CR2          : 4;         ///<BIT [8:5] Byte address select.
        uint32_t R18014140_12_9_RSVD  : 4;         ///<BIT [12:9] Reserved.
        uint32_t HMC_CL0_CR2          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR2          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR2          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t BT_CL0_CR2           : 4;         ///<BIT [23:20] Breakpoint Type.
        uint32_t R18014140_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DbgBreakpoiCtrlRegisterCl0Cr2_t;

///  @brief 0x18014180 : Debug Watchpoint Value Registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18014180_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR2         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison.
    } b;
} DbgWatchpoiValRegisterCl0Cr2_t;

///  @brief 0x180141C0 : Debug Watchpoint Control Registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR2            : 1;         ///<BIT [0] Enable watchpoint n.
        uint32_t PAC_CL0_CR2          : 2;         ///<BIT [2:1] Privilege of access control.
        uint32_t LSC_CL0_CR2          : 2;         ///<BIT [4:3] Load/store control.
        uint32_t BAS_CL0_CR2          : 8;         ///<BIT [12:5] Byte address select.
        uint32_t HMC_CL0_CR2          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR2          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR2          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t WT_CL0_CR2           : 1;         ///<BIT [20] Watchpoint type.
        uint32_t R180141C0_23_21_RSVD : 3;         ///<BIT [23:21] Reserved.
        uint32_t MASK_CL0_CR2         : 5;         ///<BIT [28:24] Address mask.
        uint32_t R180141C0_31_29_RSVD : 3;         ///<BIT [31:29] Reserved.
    } b;
} DbgWatchpoiCtrlRegisterCl0Cr2_t;

///  @brief 0x18014310 : External Debug Power/Reset Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORENPDRQ_CL0_CR2   : 1;         ///<BIT [0] Core no powerdown request.
        uint32_t CWRR_CL0_CR2        : 1;         ///<BIT [1] Warm reset request.
        uint32_t R18014310_2_RSVD    : 1;         ///<BIT [2] Reserved.
        uint32_t COREPURQ_CL0_CR2    : 1;         ///<BIT [3] Core powerup request.
        uint32_t R18014310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgPowerRstCtrlRegisterCl0Cr2_t;

///  @brief 0x18014314 : External Debug Processor Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PU_CL0_CR2           : 1;         ///<BIT [0] Core powerup status bit.
        uint32_t SPD_CL0_CR2          : 1;         ///<BIT [1] Sticky core powerdown status bit.
        uint32_t R_CL0_CR2            : 1;         ///<BIT [2] Core reset status bit.
        uint32_t SR_CL0_CR2           : 1;         ///<BIT [3] Sticky core reset status bit.
        uint32_t HALTED_CL0_CR2       : 1;         ///<BIT [4] Halted status bit.
        uint32_t OSLK_CL0_CR2         : 1;         ///<BIT [5] OS lock status bit.
        uint32_t DLK_CL0_CR2          : 1;         ///<BIT [6] OS Double Lock status bit.
        uint32_t EDAD_CL0_CR2         : 1;         ///<BIT [7] External debug access disable status.
        uint32_t SDAD_CL0_CR2         : 1;         ///<BIT [8] Sticky EDAD error.
        uint32_t EPMAD_CL0_CR2        : 1;         ///<BIT [9] External Performance Monitors access disable status.
        uint32_t SPMAD_CL0_CR2        : 1;         ///<BIT [10] Sticky EPMAD error.
        uint32_t SDR_CL0_CR2          : 1;         ///<BIT [11] Sticky debug restart.
        uint32_t R18014314_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} ExtDbgProcessoStatRegisterCl0Cr2_t;

///  @brief 0x18014FA0 : Debug Claim Tag Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR2   : 8;         ///<BIT [7:0] Set CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR2 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagSetRegisterCl0Cr2_t;

///  @brief 0x18014FA4 : Debug Claim Tag Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR2   : 8;         ///<BIT [7:0] Read or clear CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR2 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagClrRegisterCl0Cr2_t;

///  @brief 0x18014FB4 : External Debug Lock Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR2         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR2         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR2         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18014FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} ExtDbgLockStatRegisterCl0Cr2_t;

///  @brief 0x18014FB8 : Debug Authentication Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR2         : 2;         ///<BIT [1:0] Non-secure invasive debug.
        uint32_t NSNID_CL0_CR2        : 2;         ///<BIT [3:2] Non-secure non-invasive debug.
        uint32_t R18014FB8_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t HID_CL0_CR2          : 2;         ///<BIT [9:8] Hyp invasive debug.
        uint32_t HNID_CL0_CR2         : 2;         ///<BIT [11:10] Hyp non-invasive debug.
        uint32_t R18014FB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} DbgAuthentiStatRegisterCl0Cr2_t;

///  @brief 0x18014FC4 : External Debug Device ID register 1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSROFFSET_CL0_CR2  : 4;         ///<BIT [3:0] This field indicates the offset applied to PC samples returned by reads of EDPCSR.
        uint32_t R18014FC4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgDeviceIdRegister1Cl0Cr2_t;

///  @brief 0x18014FC8 : External Debug Device ID register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSAMPLE_CL0_CR2     : 4;         ///<BIT [3:0] Indicates the level of Sample-based profiling support using external debug registers 40 through 43.
        uint32_t R18014FC8_23_4_RSVD  :20;         ///<BIT [23:4] Reserved.
        uint32_t AUXREGS_CL0_CR2      : 4;         ///<BIT [27:24] Indicates support for Auxiliary registers.
        uint32_t R18014FC8_31_28_RSVD : 4;         ///<BIT [31:28] Reserved.
    } b;
} ExtDbgDeviceIdRegister0Cl0Cr2_t;

///  @brief 0x18014FCC : External Debug Device Type register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR2       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR2         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18014FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ExtDbgDeviceTypeRegisterCl0Cr2_t;

///  @brief 0x18014FD0 : DBGPIDR4 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR2       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR2        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18014FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr4Cl0Cr2_t;

///  @brief 0x18014FE0 : DBGPIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR2      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18014FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr0Cl0Cr2_t;

///  @brief 0x18014FE4 : DBGPIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR2      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR2       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18014FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr1Cl0Cr2_t;

///  @brief 0x18014FE8 : DBGPIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR2       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR2       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR2    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18014FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr2Cl0Cr2_t;

///  @brief 0x18014FEC : DBGPIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR2        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR2      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18014FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr3Cl0Cr2_t;

///  @brief 0x18014FF0 : DBGCIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18014FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr0Cl0Cr2_t;

///  @brief 0x18014FF4 : DBGCIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR2     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR2       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18014FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr1Cl0Cr2_t;

///  @brief 0x18014FF8 : DBGCIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18014FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr2Cl0Cr2_t;

///  @brief 0x18014FFC : DBGCIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18014FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr3Cl0Cr2_t;

///  @brief 0x18015400 : Performance Monitors Event Type Registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVTCOUNT_CL0_CR2     :10;         ///<BIT [9:0] Event to count.
        uint32_t R18015400_24_10_RSVD :15;         ///<BIT [24:10] Reserved.
        uint32_t MT_CL0_CR2           : 1;         ///<BIT [25] Multi-threading.
        uint32_t M_CL0_CR2            : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR2          : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR2          : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR2          : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR2            : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR2            : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsEvtTypeRegisterCl0Cr2_t;

///  @brief 0x1801547C : Performance Monitors Cycle Counter Filter Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801547C_25_0_RSVD :26;         ///<BIT [25:0] Reserved.
        uint32_t M_CL0_CR2           : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR2         : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR2         : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR2         : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR2           : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR2           : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsCycleCntrFilterRegisterCl0Cr2_t;

///  @brief 0x18015C00 : Performance Monitors Count Enable Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter enable bit for PMEVCNTR<x>.
        uint32_t R18015C00_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR enable bit.
    } b;
} PerformaMonitorsCntEnSetRegisterCl0Cr2_t;

///  @brief 0x18015C20 : Performance Monitors Count Enable Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter disable bit for PMEVCNTR<x>.
        uint32_t R18015C20_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR disable bit.
    } b;
} PerformaMonitorsCntEnClrRegisterCl0Cr2_t;

///  @brief 0x18015C40 : Performance Monitors Interrupt Enable Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t R18015C40_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request enable bit.
    } b;
} PerformaMonitorsIntrEnSetRegisterCl0Cr2_t;

///  @brief 0x18015C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t R18015C60_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request disable bit.
    } b;
} PerformaMonitorsIntrEnClrRegisterCl0Cr2_t;

///  @brief 0x18015C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t R18015C80_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatClrRegisterCl0_9078_t;

///  @brief 0x18015CA0 : Performance Monitors Software Increment register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t R18015CA0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t R18015CA0_31_RSVD   : 1;         ///<BIT [31] Reserved.
    } b;
} PerformaMonitorsSwIncremenRegisterCl0Cr2_t;

///  @brief 0x18015CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR2          : 1;         ///<BIT [0] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR2          : 1;         ///<BIT [1] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR2          : 1;         ///<BIT [2] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR2          : 1;         ///<BIT [3] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t R18015CC0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatSetRegisterCl0_9080_t;

///  @brief 0x18015E00 : Performance Monitors Configuration Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t N_CL0_CR2            : 8;         ///<BIT [7:0] Number of counters implemented in addition to the cycle counter, PMCCNTR.
        uint32_t SIZE_CL0_CR2         : 6;         ///<BIT [13:8] Size of counters.
        uint32_t CC_CL0_CR2           : 1;         ///<BIT [14] Dedicated cycle counter (counter 31) supported.
        uint32_t CCD_CL0_CR2          : 1;         ///<BIT [15] Cycle counter has prescale.
        uint32_t EX_CL0_CR2           : 1;         ///<BIT [16] Export supported.
        uint32_t NA_CL0_CR2           : 1;         ///<BIT [17] This feature is not supported, so this bit is RES0.
        uint32_t WT_CL0_CR2           : 1;         ///<BIT [18] This feature is not supported, so this bit is RES0.
        uint32_t UEN_CL0_CR2          : 1;         ///<BIT [19] User-mode Enable Register supported.
        uint32_t R18015E00_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} PerformaMonitorsCfgRegisterCl0Cr2_t;

///  @brief 0x18015E04 : Performance Monitors Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR2           : 1;         ///<BIT [0] Enable.
        uint32_t P_CL0_CR2           : 1;         ///<BIT [1] Event counter reset.
        uint32_t C_CL0_CR2           : 1;         ///<BIT [2] Cycle counter reset.
        uint32_t D_CL0_CR2           : 1;         ///<BIT [3] Clock divider.
        uint32_t X_CL0_CR2           : 1;         ///<BIT [4] Enable export of events in an IMPLEMENTATION DEFINED event stream.
        uint32_t DP_CL0_CR2          : 1;         ///<BIT [5] Disable cycle counter when event counting is prohibited.
        uint32_t LC_CL0_CR2          : 1;         ///<BIT [6] Long cycle counter enable.
        uint32_t R18015E04_10_7_RSVD : 4;         ///<BIT [10:7] Reserved.
        uint32_t N_CL0_CR2           : 5;         ///<BIT [15:11] Number of event counters.
        uint32_t IDCODE_CL0_CR2      : 8;         ///<BIT [23:16] Identification code:
        uint32_t IMP_CL0_CR2         : 8;         ///<BIT [31:24] Implementer code:
    } b;
} PerformaMonitorsCtrlRegisterCl0Cr2_t;

///  @brief 0x18015E08 : User Enable Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR2          : 1;         ///<BIT [0] User mode access enable bit.
        uint32_t R18015E08_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} UserEnRegisterCl0Cr2_t;

///  @brief 0x18015E20 : Performance Monitors Common Event Identification register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_INCR_CL0_CR2                : 1;         ///<BIT [0] Instruction architecturally executed, condition check pass - software increment:
        uint32_t L1I_CACHE_REFILL_CL0_CR2       : 1;         ///<BIT [1] L1 Instruction cache refill:
        uint32_t L1I_TLB_REFILL_CL0_CR2         : 1;         ///<BIT [2] L1 Instruction TLB refill:
        uint32_t L1D_CACHE_REFILL_CL0_CR2       : 1;         ///<BIT [3] L1 Data cache refill:
        uint32_t L1D_CACHE_CL0_CR2              : 1;         ///<BIT [4] L1 Data cache access:
        uint32_t L1D_TLB_REFILL_CL0_CR2         : 1;         ///<BIT [5] L1 Data TLB refill:
        uint32_t LD_RETIRED_CL0_CR2             : 1;         ///<BIT [6] Instruction architecturally executed, condition check pass - load:
        uint32_t ST_RETIRED_CL0_CR2             : 1;         ///<BIT [7] Instruction architecturally executed, condition check pass - store:
        uint32_t INST_RETIRED_CL0_CR2           : 1;         ///<BIT [8] Instruction architecturally executed:
        uint32_t EXC_TAKEN_CL0_CR2              : 1;         ///<BIT [9] Exception taken:
        uint32_t EXC_RETURN_CL0_CR2             : 1;         ///<BIT [10] Instruction architecturally executed, condition check pass - exception return:
        uint32_t CID_WRITE_RETIRED_CL0_CR2      : 1;         ///<BIT [11] Instruction architecturally executed, condition check pass - write to CONTEXTIDR:
        uint32_t PC_WRITE_RETIRED_CL0_CR2       : 1;         ///<BIT [12] Instruction architecturally executed, condition check pass - software change of the PC:
        uint32_t BR_IMMED_RETIRED_CL0_CR2       : 1;         ///<BIT [13] Instruction architecturally executed - immediate branch:
        uint32_t BR_RETURN_RETIRED_CL0_CR2      : 1;         ///<BIT [14] Instruction architecturally executed, condition check pass - procedure return:
        uint32_t UNALIGNED_LDST_RETIRED_CL0_CR2 : 1;         ///<BIT [15] Instruction architecturally executed, condition check pass - unaligned load or store:
        uint32_t BR_MIS_PRED_CL0_CR2            : 1;         ///<BIT [16] Mispredicted or not predicted branch speculatively executed:
        uint32_t CPU_CYCLES_CL0_CR2             : 1;         ///<BIT [17] Cycle:
        uint32_t BR_PRED_CL0_CR2                : 1;         ///<BIT [18] Predictable branch speculatively executed:
        uint32_t MEM_ACCESS_CL0_CR2             : 1;         ///<BIT [19] Data memory access:
        uint32_t L1I_CACHE_CL0_CR2              : 1;         ///<BIT [20] L1 Instruction cache access:
        uint32_t L1D_CACHE_WB_CL0_CR2           : 1;         ///<BIT [21] L1 Data cache Write-Back:
        uint32_t L2D_CACHE_CL0_CR2              : 1;         ///<BIT [22] L2 Data cache access:
        uint32_t L2D_CACHE_REFILL_CL0_CR2       : 1;         ///<BIT [23] L2 Data cache refill:
        uint32_t L2D_CACHE_WB_CL0_CR2           : 1;         ///<BIT [24] L2 Data cache Write-Back:
        uint32_t BUS_ACCESS_CL0_CR2             : 1;         ///<BIT [25] Bus access:
        uint32_t MEMORY_ERROR_CL0_CR2           : 1;         ///<BIT [26] Local memory error:
        uint32_t INST_SPEC_CL0_CR2              : 1;         ///<BIT [27] Instruction speculatively executed:
        uint32_t TTBR_WRITE_RETIRED_CL0_CR2     : 1;         ///<BIT [28] TTBR write, architecturally executed, condition check pass - write to
        uint32_t BUS_CYCLES_CL0_CR2             : 1;         ///<BIT [29] Bus cycle:
        uint32_t CHAIN_CL0_CR2                  : 1;         ///<BIT [30] Chain.
        uint32_t L1D_CACHE_ALLOCATE_CL0_CR2     : 1;         ///<BIT [31] L1 Data cache allocate:
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9084_t;

///  @brief 0x18015E24 : Performance Monitors Common Event Identification register 1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L2D_CACHE_ALLOCATE_CL0_CR2 : 1;         ///<BIT [0] 0 This event is not implemented.
        uint32_t R18015E24_31_1_RSVD        :31;         ///<BIT [31:1] Reserved.
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9085_t;

///  @brief 0x18015FB4 : Performance Monitors Lock Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR2         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR2         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR2         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18015FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} PerformaMonitorsLockStatRegisterCl0Cr2_t;

///  @brief 0x18015FB8 : Performance Monitors Authentication Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18015FB8_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t NSNID_CL0_CR2       : 2;         ///<BIT [3:2] Holds the same value as DBGAUTHSTATUS_EL1.NSNID.
        uint32_t R18015FB8_5_4_RSVD  : 2;         ///<BIT [5:4] Reserved.
        uint32_t SNID_CL0_CR2        : 2;         ///<BIT [7:6] Holds the same value as DBGAUTHSTATUS_EL1.SNID.
        uint32_t R18015FB8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsAuthentiStatRegisterCl0Cr2_t;

///  @brief 0x18015FBC : Performance Monitors Device Architecture register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR2    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR2  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR2   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR2 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} PerformaMonitorsDeviceArchitecRegisterCl0Cr2_t;

///  @brief 0x18015FCC : Performance Monitors Device Type register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR2       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR2         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18015FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsDeviceTypeRegisterCl0Cr2_t;

///  @brief 0x18015FD0 : PMPIDR4 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR2       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR2        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18015FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr4Cl0Cr2_t;

///  @brief 0x18015FE0 : PMPIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR2      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18015FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr0Cl0Cr2_t;

///  @brief 0x18015FE4 : PMPIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR2      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR2       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18015FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr1Cl0Cr2_t;

///  @brief 0x18015FE8 : PMPIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR2       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR2       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR2    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18015FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr2Cl0Cr2_t;

///  @brief 0x18015FEC : PMPIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR2        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR2      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18015FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr3Cl0Cr2_t;

///  @brief 0x18015FF0 : PMCIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18015FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr0Cl0Cr2_t;

///  @brief 0x18015FF4 : PMCIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR2     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR2       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18015FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr1Cl0Cr2_t;

///  @brief 0x18015FF8 : PMCIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18015FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr2Cl0Cr2_t;

///  @brief 0x18015FFC : PMCIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR2     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18015FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr3Cl0Cr2_t;

///  @brief 0x18016088 : External Debug Status and Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS_CL0_CR3    : 6;         ///<BIT [5:0] Debug status flags.
        uint32_t ERR_CL0_CR3       : 1;         ///<BIT [6] Cumulative error flag.
        uint32_t A_CL0_CR3         : 1;         ///<BIT [7] System Error interrupt pending.
        uint32_t EL_CL0_CR3        : 2;         ///<BIT [9:8] Exception level.
        uint32_t RW_CL0_CR3        : 4;         ///<BIT [13:10] Exception level Execution state status.
        uint32_t HDE_CL0_CR3       : 1;         ///<BIT [14] Halting debug enable.
        uint32_t R18016088_15_RSVD : 1;         ///<BIT [15] Reserved.
        uint32_t SDD_CL0_CR3       : 1;         ///<BIT [16] Secure debug disabled.
        uint32_t R18016088_17_RSVD : 1;         ///<BIT [17] Reserved.
        uint32_t NS_CL0_CR3        : 1;         ///<BIT [18] Non-secure status.
        uint32_t R18016088_19_RSVD : 1;         ///<BIT [19] Reserved.
        uint32_t MA_CL0_CR3        : 1;         ///<BIT [20] Memory access mode.
        uint32_t TDA_CL0_CR3       : 1;         ///<BIT [21] Traps accesses to the following Debug System registers:
        uint32_t INTDIS_CL0_CR3    : 2;         ///<BIT [23:22] Interrupt disable.
        uint32_t ITE_CL0_CR3       : 1;         ///<BIT [24] ITR empty.
        uint32_t PIPEADV_CL0_CR3   : 1;         ///<BIT [25] Pipeline advance.
        uint32_t TXU_CL0_CR3       : 1;         ///<BIT [26] DTRTX underrun.
        uint32_t RXO_CL0_CR3       : 1;         ///<BIT [27] DTRRX overrun.
        uint32_t ITO_CL0_CR3       : 1;         ///<BIT [28] EDITR overrun.
        uint32_t TXFULL_CL0_CR3    : 1;         ///<BIT [29] DTRTX full.
        uint32_t RXFULL_CL0_CR3    : 1;         ///<BIT [30] DTRRX full.
        uint32_t R18016088_31_RSVD : 1;         ///<BIT [31] Reserved.
    } b;
} ExtDbgStatAndCtrlRegisterCl0Cr3_t;

///  @brief 0x18016090 : External Debug Reserve Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18016090_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t CSE_CL0_CR3         : 1;         ///<BIT [2] Clear Sticky Error.
        uint32_t CSPA_CL0_CR3        : 1;         ///<BIT [3] Clear Sticky Pipeline Advance.
        uint32_t CBRRQ_CL0_CR3       : 1;         ///<BIT [4] Allow imprecise entry to Debug state.
        uint32_t R18016090_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} ExtDbgReserveCtrlRegisterCl0Cr3_t;

///  @brief 0x18016100 : Debug Breakpoint Value Registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18016100_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR3         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison
    } b;
} DbgBreakpoiValRegisterCl0Cr3_t;

///  @brief 0x18016140 : Debug Breakpoint Control Registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR3            : 1;         ///<BIT [0] Enable breakpoint DBGBVR<n>_EL1.
        uint32_t PMC_CL0_CR3          : 2;         ///<BIT [2:1] Privilege mode control.
        uint32_t R18016140_4_3_RSVD   : 2;         ///<BIT [4:3] Reserved.
        uint32_t BAS_CL0_CR3          : 4;         ///<BIT [8:5] Byte address select.
        uint32_t R18016140_12_9_RSVD  : 4;         ///<BIT [12:9] Reserved.
        uint32_t HMC_CL0_CR3          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR3          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR3          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t BT_CL0_CR3           : 4;         ///<BIT [23:20] Breakpoint Type.
        uint32_t R18016140_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DbgBreakpoiCtrlRegisterCl0Cr3_t;

///  @brief 0x18016180 : Debug Watchpoint Value Registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18016180_1_0_RSVD : 2;         ///<BIT [1:0] Reserved.
        uint32_t VA_CL0_CR3         :30;         ///<BIT [31:2] Bits[31:2] of the address value for comparison.
    } b;
} DbgWatchpoiValRegisterCl0Cr3_t;

///  @brief 0x180161C0 : Debug Watchpoint Control Registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR3            : 1;         ///<BIT [0] Enable watchpoint n.
        uint32_t PAC_CL0_CR3          : 2;         ///<BIT [2:1] Privilege of access control.
        uint32_t LSC_CL0_CR3          : 2;         ///<BIT [4:3] Load/store control.
        uint32_t BAS_CL0_CR3          : 8;         ///<BIT [12:5] Byte address select.
        uint32_t HMC_CL0_CR3          : 1;         ///<BIT [13] Higher mode control.
        uint32_t SSC_CL0_CR3          : 2;         ///<BIT [15:14] Security state control.
        uint32_t LBN_CL0_CR3          : 4;         ///<BIT [19:16] Linked breakpoint number.
        uint32_t WT_CL0_CR3           : 1;         ///<BIT [20] Watchpoint type.
        uint32_t R180161C0_23_21_RSVD : 3;         ///<BIT [23:21] Reserved.
        uint32_t MASK_CL0_CR3         : 5;         ///<BIT [28:24] Address mask.
        uint32_t R180161C0_31_29_RSVD : 3;         ///<BIT [31:29] Reserved.
    } b;
} DbgWatchpoiCtrlRegisterCl0Cr3_t;

///  @brief 0x18016310 : External Debug Power/Reset Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORENPDRQ_CL0_CR3   : 1;         ///<BIT [0] Core no powerdown request.
        uint32_t CWRR_CL0_CR3        : 1;         ///<BIT [1] Warm reset request.
        uint32_t R18016310_2_RSVD    : 1;         ///<BIT [2] Reserved.
        uint32_t COREPURQ_CL0_CR3    : 1;         ///<BIT [3] Core powerup request.
        uint32_t R18016310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgPowerRstCtrlRegisterCl0Cr3_t;

///  @brief 0x18016314 : External Debug Processor Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PU_CL0_CR3           : 1;         ///<BIT [0] Core powerup status bit.
        uint32_t SPD_CL0_CR3          : 1;         ///<BIT [1] Sticky core powerdown status bit.
        uint32_t R_CL0_CR3            : 1;         ///<BIT [2] Core reset status bit.
        uint32_t SR_CL0_CR3           : 1;         ///<BIT [3] Sticky core reset status bit.
        uint32_t HALTED_CL0_CR3       : 1;         ///<BIT [4] Halted status bit.
        uint32_t OSLK_CL0_CR3         : 1;         ///<BIT [5] OS lock status bit.
        uint32_t DLK_CL0_CR3          : 1;         ///<BIT [6] OS Double Lock status bit.
        uint32_t EDAD_CL0_CR3         : 1;         ///<BIT [7] External debug access disable status.
        uint32_t SDAD_CL0_CR3         : 1;         ///<BIT [8] Sticky EDAD error.
        uint32_t EPMAD_CL0_CR3        : 1;         ///<BIT [9] External Performance Monitors access disable status.
        uint32_t SPMAD_CL0_CR3        : 1;         ///<BIT [10] Sticky EPMAD error.
        uint32_t SDR_CL0_CR3          : 1;         ///<BIT [11] Sticky debug restart.
        uint32_t R18016314_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} ExtDbgProcessoStatRegisterCl0Cr3_t;

///  @brief 0x18016FA0 : Debug Claim Tag Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR3   : 8;         ///<BIT [7:0] Set CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR3 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagSetRegisterCl0Cr3_t;

///  @brief 0x18016FA4 : Debug Claim Tag Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM_CL0_CR3   : 8;         ///<BIT [7:0] Read or clear CLAIM tag bits.
        uint32_t RAZ_SBZ_CL0_CR3 :24;         ///<BIT [31:8] Reserved, RAZ/SBZ.
    } b;
} DbgClaimTagClrRegisterCl0Cr3_t;

///  @brief 0x18016FB4 : External Debug Lock Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR3         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR3         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR3         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18016FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} ExtDbgLockStatRegisterCl0Cr3_t;

///  @brief 0x18016FB8 : Debug Authentication Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR3         : 2;         ///<BIT [1:0] Non-secure invasive debug.
        uint32_t NSNID_CL0_CR3        : 2;         ///<BIT [3:2] Non-secure non-invasive debug.
        uint32_t R18016FB8_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t HID_CL0_CR3          : 2;         ///<BIT [9:8] Hyp invasive debug.
        uint32_t HNID_CL0_CR3         : 2;         ///<BIT [11:10] Hyp non-invasive debug.
        uint32_t R18016FB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} DbgAuthentiStatRegisterCl0Cr3_t;

///  @brief 0x18016FC4 : External Debug Device ID register 1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSROFFSET_CL0_CR3  : 4;         ///<BIT [3:0] This field indicates the offset applied to PC samples returned by reads of EDPCSR.
        uint32_t R18016FC4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} ExtDbgDeviceIdRegister1Cl0Cr3_t;

///  @brief 0x18016FC8 : External Debug Device ID register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCSAMPLE_CL0_CR3     : 4;         ///<BIT [3:0] Indicates the level of Sample-based profiling support using external debug registers 40 through 43.
        uint32_t R18016FC8_23_4_RSVD  :20;         ///<BIT [23:4] Reserved.
        uint32_t AUXREGS_CL0_CR3      : 4;         ///<BIT [27:24] Indicates support for Auxiliary registers.
        uint32_t R18016FC8_31_28_RSVD : 4;         ///<BIT [31:28] Reserved.
    } b;
} ExtDbgDeviceIdRegister0Cl0Cr3_t;

///  @brief 0x18016FCC : External Debug Device Type register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR3       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR3         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18016FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ExtDbgDeviceTypeRegisterCl0Cr3_t;

///  @brief 0x18016FD0 : DBGPIDR4 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR3       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR3        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18016FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr4Cl0Cr3_t;

///  @brief 0x18016FE0 : DBGPIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR3      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18016FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr0Cl0Cr3_t;

///  @brief 0x18016FE4 : DBGPIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR3      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR3       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18016FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr1Cl0Cr3_t;

///  @brief 0x18016FE8 : DBGPIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR3       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR3       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR3    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18016FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr2Cl0Cr3_t;

///  @brief 0x18016FEC : DBGPIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR3        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR3      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18016FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgpidr3Cl0Cr3_t;

///  @brief 0x18016FF0 : DBGCIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18016FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr0Cl0Cr3_t;

///  @brief 0x18016FF4 : DBGCIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR3     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR3       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18016FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr1Cl0Cr3_t;

///  @brief 0x18016FF8 : DBGCIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18016FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr2Cl0Cr3_t;

///  @brief 0x18016FFC : DBGCIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18016FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Dbgcidr3Cl0Cr3_t;

///  @brief 0x18017400 : Performance Monitors Event Type Registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVTCOUNT_CL0_CR3     :10;         ///<BIT [9:0] Event to count.
        uint32_t R18017400_24_10_RSVD :15;         ///<BIT [24:10] Reserved.
        uint32_t MT_CL0_CR3           : 1;         ///<BIT [25] Multi-threading.
        uint32_t M_CL0_CR3            : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR3          : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR3          : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR3          : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR3            : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR3            : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsEvtTypeRegisterCl0Cr3_t;

///  @brief 0x1801747C : Performance Monitors Cycle Counter Filter Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801747C_25_0_RSVD :26;         ///<BIT [25:0] Reserved.
        uint32_t M_CL0_CR3           : 1;         ///<BIT [26] Secure EL3 filtering bit.
        uint32_t NSH_CL0_CR3         : 1;         ///<BIT [27] Non-secure Hyp modes filtering bit.
        uint32_t NSU_CL0_CR3         : 1;         ///<BIT [28] Non-secure User mode filtering bit.
        uint32_t NSK_CL0_CR3         : 1;         ///<BIT [29] Non-secure EL1 (kernel) modes filtering bit.
        uint32_t U_CL0_CR3           : 1;         ///<BIT [30] EL0 filtering bit.
        uint32_t P_CL0_CR3           : 1;         ///<BIT [31] EL1 modes filtering bit.
    } b;
} PerformaMonitorsCycleCntrFilterRegisterCl0Cr3_t;

///  @brief 0x18017C00 : Performance Monitors Count Enable Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter enable bit for PMEVCNTR<x>.
        uint32_t R18017C00_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR enable bit.
    } b;
} PerformaMonitorsCntEnSetRegisterCl0Cr3_t;

///  @brief 0x18017C20 : Performance Monitors Count Enable Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter disable bit for PMEVCNTR<x>.
        uint32_t R18017C20_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR disable bit.
    } b;
} PerformaMonitorsCntEnClrRegisterCl0Cr3_t;

///  @brief 0x18017C40 : Performance Monitors Interrupt Enable Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter overflow interrupt request enable bit for PMEVCNTR<x>.
        uint32_t R18017C40_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request enable bit.
    } b;
} PerformaMonitorsIntrEnSetRegisterCl0Cr3_t;

///  @brief 0x18017C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter overflow interrupt request disable bit for PMEVCNTR<x>.
        uint32_t R18017C60_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR overflow interrupt request disable bit.
    } b;
} PerformaMonitorsIntrEnClrRegisterCl0Cr3_t;

///  @brief 0x18017C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter overflow clear bit for PMEVCNTR<x>.
        uint32_t R18017C80_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatClrRegisterCl0_9161_t;

///  @brief 0x18017CA0 : Performance Monitors Software Increment register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter software increment bit for PMEVCNTR<x>.
        uint32_t R18017CA0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t R18017CA0_31_RSVD   : 1;         ///<BIT [31] Reserved.
    } b;
} PerformaMonitorsSwIncremenRegisterCl0Cr3_t;

///  @brief 0x18017CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_CL0_CR3          : 1;         ///<BIT [0] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P1_CL0_CR3          : 1;         ///<BIT [1] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P2_CL0_CR3          : 1;         ///<BIT [2] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t P3_CL0_CR3          : 1;         ///<BIT [3] Event counter overflow set bit for PMEVCNTR<x>.
        uint32_t R18017CC0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [31] PMCCNTR overflow bit.
    } b;
} PerformaMonitorsOflowFlagStatSetRegisterCl0_9163_t;

///  @brief 0x18017E00 : Performance Monitors Configuration Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t N_CL0_CR3            : 8;         ///<BIT [7:0] Number of counters implemented in addition to the cycle counter, PMCCNTR.
        uint32_t SIZE_CL0_CR3         : 6;         ///<BIT [13:8] Size of counters.
        uint32_t CC_CL0_CR3           : 1;         ///<BIT [14] Dedicated cycle counter (counter 31) supported.
        uint32_t CCD_CL0_CR3          : 1;         ///<BIT [15] Cycle counter has prescale.
        uint32_t EX_CL0_CR3           : 1;         ///<BIT [16] Export supported.
        uint32_t NA_CL0_CR3           : 1;         ///<BIT [17] This feature is not supported, so this bit is RES0.
        uint32_t WT_CL0_CR3           : 1;         ///<BIT [18] This feature is not supported, so this bit is RES0.
        uint32_t UEN_CL0_CR3          : 1;         ///<BIT [19] User-mode Enable Register supported.
        uint32_t R18017E00_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} PerformaMonitorsCfgRegisterCl0Cr3_t;

///  @brief 0x18017E04 : Performance Monitors Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E_CL0_CR3           : 1;         ///<BIT [0] Enable.
        uint32_t P_CL0_CR3           : 1;         ///<BIT [1] Event counter reset.
        uint32_t C_CL0_CR3           : 1;         ///<BIT [2] Cycle counter reset.
        uint32_t D_CL0_CR3           : 1;         ///<BIT [3] Clock divider.
        uint32_t X_CL0_CR3           : 1;         ///<BIT [4] Enable export of events in an IMPLEMENTATION DEFINED event stream.
        uint32_t DP_CL0_CR3          : 1;         ///<BIT [5] Disable cycle counter when event counting is prohibited.
        uint32_t LC_CL0_CR3          : 1;         ///<BIT [6] Long cycle counter enable.
        uint32_t R18017E04_10_7_RSVD : 4;         ///<BIT [10:7] Reserved.
        uint32_t N_CL0_CR3           : 5;         ///<BIT [15:11] Number of event counters.
        uint32_t IDCODE_CL0_CR3      : 8;         ///<BIT [23:16] Identification code:
        uint32_t IMP_CL0_CR3         : 8;         ///<BIT [31:24] Implementer code:
    } b;
} PerformaMonitorsCtrlRegisterCl0Cr3_t;

///  @brief 0x18017E08 : User Enable Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR3          : 1;         ///<BIT [0] User mode access enable bit.
        uint32_t R18017E08_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} UserEnRegisterCl0Cr3_t;

///  @brief 0x18017E20 : Performance Monitors Common Event Identification register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_INCR_CL0_CR3                : 1;         ///<BIT [0] Instruction architecturally executed, condition check pass - software increment:
        uint32_t L1I_CACHE_REFILL_CL0_CR3       : 1;         ///<BIT [1] L1 Instruction cache refill:
        uint32_t L1I_TLB_REFILL_CL0_CR3         : 1;         ///<BIT [2] L1 Instruction TLB refill:
        uint32_t L1D_CACHE_REFILL_CL0_CR3       : 1;         ///<BIT [3] L1 Data cache refill:
        uint32_t L1D_CACHE_CL0_CR3              : 1;         ///<BIT [4] L1 Data cache access:
        uint32_t L1D_TLB_REFILL_CL0_CR3         : 1;         ///<BIT [5] L1 Data TLB refill:
        uint32_t LD_RETIRED_CL0_CR3             : 1;         ///<BIT [6] Instruction architecturally executed, condition check pass - load:
        uint32_t ST_RETIRED_CL0_CR3             : 1;         ///<BIT [7] Instruction architecturally executed, condition check pass - store:
        uint32_t INST_RETIRED_CL0_CR3           : 1;         ///<BIT [8] Instruction architecturally executed:
        uint32_t EXC_TAKEN_CL0_CR3              : 1;         ///<BIT [9] Exception taken:
        uint32_t EXC_RETURN_CL0_CR3             : 1;         ///<BIT [10] Instruction architecturally executed, condition check pass - exception return:
        uint32_t CID_WRITE_RETIRED_CL0_CR3      : 1;         ///<BIT [11] Instruction architecturally executed, condition check pass - write to CONTEXTIDR:
        uint32_t PC_WRITE_RETIRED_CL0_CR3       : 1;         ///<BIT [12] Instruction architecturally executed, condition check pass - software change of the PC:
        uint32_t BR_IMMED_RETIRED_CL0_CR3       : 1;         ///<BIT [13] Instruction architecturally executed - immediate branch:
        uint32_t BR_RETURN_RETIRED_CL0_CR3      : 1;         ///<BIT [14] Instruction architecturally executed, condition check pass - procedure return:
        uint32_t UNALIGNED_LDST_RETIRED_CL0_CR3 : 1;         ///<BIT [15] Instruction architecturally executed, condition check pass - unaligned load or store:
        uint32_t BR_MIS_PRED_CL0_CR3            : 1;         ///<BIT [16] Mispredicted or not predicted branch speculatively executed:
        uint32_t CPU_CYCLES_CL0_CR3             : 1;         ///<BIT [17] Cycle:
        uint32_t BR_PRED_CL0_CR3                : 1;         ///<BIT [18] Predictable branch speculatively executed:
        uint32_t MEM_ACCESS_CL0_CR3             : 1;         ///<BIT [19] Data memory access:
        uint32_t L1I_CACHE_CL0_CR3              : 1;         ///<BIT [20] L1 Instruction cache access:
        uint32_t L1D_CACHE_WB_CL0_CR3           : 1;         ///<BIT [21] L1 Data cache Write-Back:
        uint32_t L2D_CACHE_CL0_CR3              : 1;         ///<BIT [22] L2 Data cache access:
        uint32_t L2D_CACHE_REFILL_CL0_CR3       : 1;         ///<BIT [23] L2 Data cache refill:
        uint32_t L2D_CACHE_WB_CL0_CR3           : 1;         ///<BIT [24] L2 Data cache Write-Back:
        uint32_t BUS_ACCESS_CL0_CR3             : 1;         ///<BIT [25] Bus access:
        uint32_t MEMORY_ERROR_CL0_CR3           : 1;         ///<BIT [26] Local memory error:
        uint32_t INST_SPEC_CL0_CR3              : 1;         ///<BIT [27] Instruction speculatively executed:
        uint32_t TTBR_WRITE_RETIRED_CL0_CR3     : 1;         ///<BIT [28] TTBR write, architecturally executed, condition check pass - write to
        uint32_t BUS_CYCLES_CL0_CR3             : 1;         ///<BIT [29] Bus cycle:
        uint32_t CHAIN_CL0_CR3                  : 1;         ///<BIT [30] Chain.
        uint32_t L1D_CACHE_ALLOCATE_CL0_CR3     : 1;         ///<BIT [31] L1 Data cache allocate:
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9167_t;

///  @brief 0x18017E24 : Performance Monitors Common Event Identification register 1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L2D_CACHE_ALLOCATE_CL0_CR3 : 1;         ///<BIT [0] 0 This event is not implemented.
        uint32_t R18017E24_31_1_RSVD        :31;         ///<BIT [31:1] Reserved.
    } b;
} PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9168_t;

///  @brief 0x18017FB4 : Performance Monitors Lock Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR3         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR3         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR3         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18017FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} PerformaMonitorsLockStatRegisterCl0Cr3_t;

///  @brief 0x18017FB8 : Performance Monitors Authentication Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R18017FB8_1_0_RSVD  : 2;         ///<BIT [1:0] Reserved.
        uint32_t NSNID_CL0_CR3       : 2;         ///<BIT [3:2] Holds the same value as DBGAUTHSTATUS_EL1.NSNID.
        uint32_t R18017FB8_5_4_RSVD  : 2;         ///<BIT [5:4] Reserved.
        uint32_t SNID_CL0_CR3        : 2;         ///<BIT [7:6] Holds the same value as DBGAUTHSTATUS_EL1.SNID.
        uint32_t R18017FB8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsAuthentiStatRegisterCl0Cr3_t;

///  @brief 0x18017FBC : Performance Monitors Device Architecture register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR3    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR3  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR3   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR3 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} PerformaMonitorsDeviceArchitecRegisterCl0Cr3_t;

///  @brief 0x18017FCC : Performance Monitors Device Type register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR3       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR3         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18017FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PerformaMonitorsDeviceTypeRegisterCl0Cr3_t;

///  @brief 0x18017FD0 : PMPIDR4 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR3       : 4;         ///<BIT [3:0] Designer, JEP106 continuation code, least significant nibble.
        uint32_t SIZE_CL0_CR3        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18017FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr4Cl0Cr3_t;

///  @brief 0x18017FE0 : PMPIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR3      : 8;         ///<BIT [7:0] Part number, least significant byte.
        uint32_t R18017FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr0Cl0Cr3_t;

///  @brief 0x18017FE4 : PMPIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR3      : 4;         ///<BIT [3:0] Part number, most significant nibble.
        uint32_t DES_0_CL0_CR3       : 4;         ///<BIT [7:4] Designer, least significant nibble of JEP106 ID code.
        uint32_t R18017FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr1Cl0Cr3_t;

///  @brief 0x18017FE8 : PMPIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR3       : 3;         ///<BIT [2:0] Designer, most significant bits of JEP106 ID code.
        uint32_t JEDEC_CL0_CR3       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR3    : 4;         ///<BIT [7:4] Part major revision.
        uint32_t R18017FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr2Cl0Cr3_t;

///  @brief 0x18017FEC : PMPIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR3        : 4;         ///<BIT [3:0] Customer modified.
        uint32_t REVAND_CL0_CR3      : 4;         ///<BIT [7:4] Part minor revision.
        uint32_t R18017FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmpidr3Cl0Cr3_t;

///  @brief 0x18017FF0 : PMCIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18017FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr0Cl0Cr3_t;

///  @brief 0x18017FF4 : PMCIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR3     : 4;         ///<BIT [3:0] Preamble.
        uint32_t CLASS_CL0_CR3       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18017FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr1Cl0Cr3_t;

///  @brief 0x18017FF8 : PMCIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18017FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr2Cl0Cr3_t;

///  @brief 0x18017FFC : PMCIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR3     : 8;         ///<BIT [7:0] Preamble.
        uint32_t R18017FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Pmcidr3Cl0Cr3_t;

///  @brief 0x18018000 : CTI Control register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GLBEN_CL0_CR0       : 1;         ///<BIT [0] Enables or disables the CTI mapping functions.
        uint32_t R18018000_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiCtrlRegisterCl0Cr0_t;

///  @brief 0x18018010 : CTI Output Trigger Acknowledge register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK0_CL0_CR0        : 1;         ///<BIT [0] Acknowledge for output trigger <n>.
        uint32_t ACK1_CL0_CR0        : 1;         ///<BIT [1] Acknowledge for output trigger <n>.
        uint32_t ACK2_CL0_CR0        : 1;         ///<BIT [2] Acknowledge for output trigger <n>.
        uint32_t ACK3_CL0_CR0        : 1;         ///<BIT [3] Acknowledge for output trigger <n>.
        uint32_t ACK4_CL0_CR0        : 1;         ///<BIT [4] Acknowledge for output trigger <n>.
        uint32_t ACK5_CL0_CR0        : 1;         ///<BIT [5] Acknowledge for output trigger <n>.
        uint32_t ACK6_CL0_CR0        : 1;         ///<BIT [6] Acknowledge for output trigger <n>.
        uint32_t ACK7_CL0_CR0        : 1;         ///<BIT [7] Acknowledge for output trigger <n>.
        uint32_t R18018010_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiOutputTrigAcknowleRegisterCl0Cr0_t;

///  @brief 0x18018014 : CTI Application Trigger Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPSET0_CL0_CR0     : 1;         ///<BIT [0] Application trigger <x> enable.
        uint32_t APPSET1_CL0_CR0     : 1;         ///<BIT [1] Application trigger <x> enable.
        uint32_t APPSET2_CL0_CR0     : 1;         ///<BIT [2] Application trigger <x> enable.
        uint32_t APPSET3_CL0_CR0     : 1;         ///<BIT [3] Application trigger <x> enable.
        uint32_t R18018014_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigSetRegisterCl0Cr0_t;

///  @brief 0x18018018 : CTI Application Trigger Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPCLEAR0_CL0_CR0   : 1;         ///<BIT [0] Application trigger <x> disable.
        uint32_t APPCLEAR1_CL0_CR0   : 1;         ///<BIT [1] Application trigger <x> disable.
        uint32_t APPCLEAR2_CL0_CR0   : 1;         ///<BIT [2] Application trigger <x> disable.
        uint32_t APPCLEAR3_CL0_CR0   : 1;         ///<BIT [3] Application trigger <x> disable.
        uint32_t R18018018_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigClrRegisterCl0Cr0_t;

///  @brief 0x1801801C : CTI Application Pulse register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPPULSE0_CL0_CR0   : 1;         ///<BIT [0] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE1_CL0_CR0   : 1;         ///<BIT [1] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE2_CL0_CR0   : 1;         ///<BIT [2] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE3_CL0_CR0   : 1;         ///<BIT [3] Generate event pulse on ECT channel <x>.
        uint32_t R1801801C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppPlsRegisterCl0Cr0_t;

///  @brief 0x18018020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018020_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_t;

///  @brief 0x18018024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018024_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9188_t;

///  @brief 0x18018028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018028_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9189_t;

///  @brief 0x1801802C : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801802C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9190_t;

///  @brief 0x18018030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018030_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9191_t;

///  @brief 0x18018034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018034_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9192_t;

///  @brief 0x18018038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18018038_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9193_t;

///  @brief 0x1801803C : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR0       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR0       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR0       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR0       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801803C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9194_t;

///  @brief 0x180180A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180A0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_t;

///  @brief 0x180180A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180A4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9196_t;

///  @brief 0x180180A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180A8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9197_t;

///  @brief 0x180180AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180AC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9198_t;

///  @brief 0x180180B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180B0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9199_t;

///  @brief 0x180180B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180B4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9200_t;

///  @brief 0x180180B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180B8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9201_t;

///  @brief 0x180180BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR0      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR0      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR0      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR0      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180180BC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9202_t;

///  @brief 0x18018130 : CTI Trigger In Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRIN0_CL0_CR0       : 1;         ///<BIT [0] Trigger input <n> status.
        uint32_t TRIN1_CL0_CR0       : 1;         ///<BIT [1] Trigger input <n> status.
        uint32_t TRIN2_CL0_CR0       : 1;         ///<BIT [2] Trigger input <n> status.
        uint32_t TRIN3_CL0_CR0       : 1;         ///<BIT [3] Trigger input <n> status.
        uint32_t TRIN4_CL0_CR0       : 1;         ///<BIT [4] Trigger input <n> status.
        uint32_t TRIN5_CL0_CR0       : 1;         ///<BIT [5] Trigger input <n> status.
        uint32_t TRIN6_CL0_CR0       : 1;         ///<BIT [6] Trigger input <n> status.
        uint32_t TRIN7_CL0_CR0       : 1;         ///<BIT [7] Trigger input <n> status.
        uint32_t R18018130_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigInStatRegisterCl0Cr0_t;

///  @brief 0x18018134 : CTI Trigger Out Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TROUT0_CL0_CR0      : 1;         ///<BIT [0] Trigger output <n> status.
        uint32_t TROUT1_CL0_CR0      : 1;         ///<BIT [1] Trigger output <n> status.
        uint32_t TROUT2_CL0_CR0      : 1;         ///<BIT [2] Trigger output <n> status.
        uint32_t TROUT3_CL0_CR0      : 1;         ///<BIT [3] Trigger output <n> status.
        uint32_t TROUT4_CL0_CR0      : 1;         ///<BIT [4] Trigger output <n> status.
        uint32_t TROUT5_CL0_CR0      : 1;         ///<BIT [5] Trigger output <n> status.
        uint32_t TROUT6_CL0_CR0      : 1;         ///<BIT [6] Trigger output <n> status.
        uint32_t TROUT7_CL0_CR0      : 1;         ///<BIT [7] Trigger output <n> status.
        uint32_t R18018134_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigOutStatRegisterCl0Cr0_t;

///  @brief 0x18018138 : CTI Channel In Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHIN0_CL0_CR0       : 1;         ///<BIT [0] Input channel <n> status.
        uint32_t CHIN1_CL0_CR0       : 1;         ///<BIT [1] Input channel <n> status.
        uint32_t CHIN2_CL0_CR0       : 1;         ///<BIT [2] Input channel <n> status.
        uint32_t CHIN3_CL0_CR0       : 1;         ///<BIT [3] Input channel <n> status.
        uint32_t R18018138_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanInStatRegisterCl0Cr0_t;

///  @brief 0x1801813C : CTI Channel Out Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHOUT0_CL0_CR0      : 1;         ///<BIT [0] Output channel <n> status.
        uint32_t CHOUT1_CL0_CR0      : 1;         ///<BIT [1] Output channel <n> status.
        uint32_t CHOUT2_CL0_CR0      : 1;         ///<BIT [2] Output channel <n> status.
        uint32_t CHOUT3_CL0_CR0      : 1;         ///<BIT [3] Output channel <n> status.
        uint32_t R1801813C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanOutStatRegisterCl0Cr0_t;

///  @brief 0x18018140 : CTI Channel Gate Enable register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GATE0_CL0_CR0       : 1;         ///<BIT [0] Channel <x> gate enable.
        uint32_t GATE1_CL0_CR0       : 1;         ///<BIT [1] Channel <x> gate enable.
        uint32_t GATE2_CL0_CR0       : 1;         ///<BIT [2] Channel <x> gate enable.
        uint32_t GATE3_CL0_CR0       : 1;         ///<BIT [3] Channel <x> gate enable.
        uint32_t R18018140_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanGateEnRegisterCl0Cr0_t;

///  @brief 0x18018144 : CTI External Multiplexer Control register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASICCTL_CL0_CR0     : 8;         ///<BIT [7:0] IMPLEMENTATION DEFINED ASIC control.
        uint32_t R18018144_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiExtMultipleCtrlRegisterCl0Cr0_t;

///  @brief 0x18018F00 : CTI Integration mode Control register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR0         : 1;         ///<BIT [0] Integration mode enable.
        uint32_t R18018F00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiIntegratModeCtrlRegisterCl0Cr0_t;

///  @brief 0x18018FA0 : CTI Claim Tag Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR0      : 1;         ///<BIT [0] CLAIM tag set bit.
        uint32_t CLAIM1_CL0_CR0      : 1;         ///<BIT [1] CLAIM tag set bit.
        uint32_t CLAIM2_CL0_CR0      : 1;         ///<BIT [2] CLAIM tag set bit.
        uint32_t CLAIM3_CL0_CR0      : 1;         ///<BIT [3] CLAIM tag set bit.
        uint32_t R18018FA0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagSetRegisterCl0Cr0_t;

///  @brief 0x18018FA4 : CTI Claim Tag Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR0      : 1;         ///<BIT [0] Clear CLAIM tag.
        uint32_t CLAIM1_CL0_CR0      : 1;         ///<BIT [1] Clear CLAIM tag.
        uint32_t CLAIM2_CL0_CR0      : 1;         ///<BIT [2] Clear CLAIM tag.
        uint32_t CLAIM3_CL0_CR0      : 1;         ///<BIT [3] Clear CLAIM tag.
        uint32_t R18018FA4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagClrRegisterCl0Cr0_t;

///  @brief 0x18018FA8 : CTI Device Affinity register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR0         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR0         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR0         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t MT_CL0_CR0           : 1;         ///<BIT [24] Indicates whether the lowest level of affinity consists of logical cores that are implemented using a
        uint32_t R18018FA8_29_25_RSVD : 5;         ///<BIT [29:25] Reserved.
        uint32_t U_CL0_CR0            : 1;         ///<BIT [30] Indicates a single core system, as distinct from core 0 in a cluster.
        uint32_t R18018FA8_31_RSVD    : 1;         ///<BIT [31] Reserved.
    } b;
} CtiDeviceAffinityRegister0Cl0Cr0_t;

///  @brief 0x18018FAC : CTI Device Affinity register 1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR0        : 8;         ///<BIT [7:0] Affinity level 3.
        uint32_t R18018FAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceAffinityRegister1Cl0Cr0_t;

///  @brief 0x18018FB4 : CTI Lock Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR0         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR0         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR0         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18018FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} CtiLockStatRegisterCl0Cr0_t;

///  @brief 0x18018FB8 : CTI Authentication Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR0        : 2;         ///<BIT [1:0] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SID.
        uint32_t NSNID_CL0_CR0       : 2;         ///<BIT [3:2] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SNID.
        uint32_t R18018FB8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAuthentiStatRegisterCl0Cr0_t;

///  @brief 0x18018FBC : CTI Device Architecture register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR0    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR0  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR0   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR0 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} CtiDeviceArchitecRegisterCl0Cr0_t;

///  @brief 0x18018FC8 : CTI Device ID register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTMUXNUM_CL0_CR0    : 5;         ///<BIT [4:0] Maximum number of external triggers implemented.
        uint32_t R18018FC8_7_5_RSVD   : 3;         ///<BIT [7:5] Reserved.
        uint32_t NUMTRIG_CL0_CR0      : 6;         ///<BIT [13:8] Number of triggers implemented.
        uint32_t R18018FC8_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t NUMCHAN_CL0_CR0      : 6;         ///<BIT [21:16] Number of channels implemented.
        uint32_t R18018FC8_23_22_RSVD : 2;         ///<BIT [23:22] Reserved.
        uint32_t INOUT_CL0_CR0        : 2;         ///<BIT [25:24] Input/output options.
        uint32_t R18018FC8_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} CtiDeviceIdRegister0Cl0Cr0_t;

///  @brief 0x18018FCC : CTI Device Type register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR0       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR0         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18018FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceTypeRegisterCl0Cr0_t;

///  @brief 0x18018FD0 : CTIPIDR4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR0       : 4;         ///<BIT [3:0] ARM Limited.
        uint32_t SIZE_CL0_CR0        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18018FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr4Cl0Cr0_t;

///  @brief 0x18018FE0 : CTIPIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR0      : 8;         ///<BIT [7:0] 0xA8 Least significant byte of the cross trigger part number.
        uint32_t R18018FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr0Cl0Cr0_t;

///  @brief 0x18018FE4 : CTIPIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR0      : 4;         ///<BIT [3:0] Most significant nibble of the CTI part number.
        uint32_t DES_0_CL0_CR0       : 4;         ///<BIT [7:4] ARM Limited.
        uint32_t R18018FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr1Cl0Cr0_t;

///  @brief 0x18018FE8 : CTIPIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR0       : 3;         ///<BIT [2:0] ARM Limited.
        uint32_t JEDEC_CL0_CR0       : 1;         ///<BIT [3] RES1.
        uint32_t REVISION_CL0_CR0    : 4;         ///<BIT [7:4] r0p4.
        uint32_t R18018FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr2Cl0Cr0_t;

///  @brief 0x18018FEC : CTIPIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR0        : 4;         ///<BIT [3:0] Customer modified : 0x0
        uint32_t REVAND_CL0_CR0      : 4;         ///<BIT [7:4] Part minor revision : 0x0
        uint32_t R18018FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr3Cl0Cr0_t;

///  @brief 0x18018FF0 : CTICIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR0     : 8;         ///<BIT [7:0] Preamble byte 0.
        uint32_t R18018FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr0Cl0Cr0_t;

///  @brief 0x18018FF4 : CTICIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR0     : 4;         ///<BIT [3:0] Preamble byte 1.
        uint32_t CLASS_CL0_CR0       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18018FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr1Cl0Cr0_t;

///  @brief 0x18018FF8 : CTICIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR0     : 8;         ///<BIT [7:0] Preamble byte 2.
        uint32_t R18018FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr2Cl0Cr0_t;

///  @brief 0x18018FFC : CTICIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR0     : 8;         ///<BIT [7:0] Preamble byte 3.
        uint32_t R18018FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr3Cl0Cr0_t;

///  @brief 0x18019000 : CTI Control register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GLBEN_CL0_CR1       : 1;         ///<BIT [0] Enables or disables the CTI mapping functions.
        uint32_t R18019000_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiCtrlRegisterCl0Cr1_t;

///  @brief 0x18019010 : CTI Output Trigger Acknowledge register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK0_CL0_CR1        : 1;         ///<BIT [0] Acknowledge for output trigger <n>.
        uint32_t ACK1_CL0_CR1        : 1;         ///<BIT [1] Acknowledge for output trigger <n>.
        uint32_t ACK2_CL0_CR1        : 1;         ///<BIT [2] Acknowledge for output trigger <n>.
        uint32_t ACK3_CL0_CR1        : 1;         ///<BIT [3] Acknowledge for output trigger <n>.
        uint32_t ACK4_CL0_CR1        : 1;         ///<BIT [4] Acknowledge for output trigger <n>.
        uint32_t ACK5_CL0_CR1        : 1;         ///<BIT [5] Acknowledge for output trigger <n>.
        uint32_t ACK6_CL0_CR1        : 1;         ///<BIT [6] Acknowledge for output trigger <n>.
        uint32_t ACK7_CL0_CR1        : 1;         ///<BIT [7] Acknowledge for output trigger <n>.
        uint32_t R18019010_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiOutputTrigAcknowleRegisterCl0Cr1_t;

///  @brief 0x18019014 : CTI Application Trigger Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPSET0_CL0_CR1     : 1;         ///<BIT [0] Application trigger <x> enable.
        uint32_t APPSET1_CL0_CR1     : 1;         ///<BIT [1] Application trigger <x> enable.
        uint32_t APPSET2_CL0_CR1     : 1;         ///<BIT [2] Application trigger <x> enable.
        uint32_t APPSET3_CL0_CR1     : 1;         ///<BIT [3] Application trigger <x> enable.
        uint32_t R18019014_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigSetRegisterCl0Cr1_t;

///  @brief 0x18019018 : CTI Application Trigger Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPCLEAR0_CL0_CR1   : 1;         ///<BIT [0] Application trigger <x> disable.
        uint32_t APPCLEAR1_CL0_CR1   : 1;         ///<BIT [1] Application trigger <x> disable.
        uint32_t APPCLEAR2_CL0_CR1   : 1;         ///<BIT [2] Application trigger <x> disable.
        uint32_t APPCLEAR3_CL0_CR1   : 1;         ///<BIT [3] Application trigger <x> disable.
        uint32_t R18019018_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigClrRegisterCl0Cr1_t;

///  @brief 0x1801901C : CTI Application Pulse register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPPULSE0_CL0_CR1   : 1;         ///<BIT [0] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE1_CL0_CR1   : 1;         ///<BIT [1] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE2_CL0_CR1   : 1;         ///<BIT [2] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE3_CL0_CR1   : 1;         ///<BIT [3] Generate event pulse on ECT channel <x>.
        uint32_t R1801901C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppPlsRegisterCl0Cr1_t;

///  @brief 0x18019020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019020_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9233_t;

///  @brief 0x18019024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019024_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9234_t;

///  @brief 0x18019028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019028_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9235_t;

///  @brief 0x1801902C : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801902C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9236_t;

///  @brief 0x18019030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019030_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9237_t;

///  @brief 0x18019034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019034_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9238_t;

///  @brief 0x18019038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R18019038_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9239_t;

///  @brief 0x1801903C : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR1       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR1       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR1       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR1       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801903C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9240_t;

///  @brief 0x180190A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190A0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9241_t;

///  @brief 0x180190A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190A4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9242_t;

///  @brief 0x180190A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190A8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9243_t;

///  @brief 0x180190AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190AC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9244_t;

///  @brief 0x180190B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190B0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9245_t;

///  @brief 0x180190B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190B4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9246_t;

///  @brief 0x180190B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190B8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9247_t;

///  @brief 0x180190BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR1      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR1      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR1      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR1      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R180190BC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9248_t;

///  @brief 0x18019130 : CTI Trigger In Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRIN0_CL0_CR1       : 1;         ///<BIT [0] Trigger input <n> status.
        uint32_t TRIN1_CL0_CR1       : 1;         ///<BIT [1] Trigger input <n> status.
        uint32_t TRIN2_CL0_CR1       : 1;         ///<BIT [2] Trigger input <n> status.
        uint32_t TRIN3_CL0_CR1       : 1;         ///<BIT [3] Trigger input <n> status.
        uint32_t TRIN4_CL0_CR1       : 1;         ///<BIT [4] Trigger input <n> status.
        uint32_t TRIN5_CL0_CR1       : 1;         ///<BIT [5] Trigger input <n> status.
        uint32_t TRIN6_CL0_CR1       : 1;         ///<BIT [6] Trigger input <n> status.
        uint32_t TRIN7_CL0_CR1       : 1;         ///<BIT [7] Trigger input <n> status.
        uint32_t R18019130_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigInStatRegisterCl0Cr1_t;

///  @brief 0x18019134 : CTI Trigger Out Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TROUT0_CL0_CR1      : 1;         ///<BIT [0] Trigger output <n> status.
        uint32_t TROUT1_CL0_CR1      : 1;         ///<BIT [1] Trigger output <n> status.
        uint32_t TROUT2_CL0_CR1      : 1;         ///<BIT [2] Trigger output <n> status.
        uint32_t TROUT3_CL0_CR1      : 1;         ///<BIT [3] Trigger output <n> status.
        uint32_t TROUT4_CL0_CR1      : 1;         ///<BIT [4] Trigger output <n> status.
        uint32_t TROUT5_CL0_CR1      : 1;         ///<BIT [5] Trigger output <n> status.
        uint32_t TROUT6_CL0_CR1      : 1;         ///<BIT [6] Trigger output <n> status.
        uint32_t TROUT7_CL0_CR1      : 1;         ///<BIT [7] Trigger output <n> status.
        uint32_t R18019134_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigOutStatRegisterCl0Cr1_t;

///  @brief 0x18019138 : CTI Channel In Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHIN0_CL0_CR1       : 1;         ///<BIT [0] Input channel <n> status.
        uint32_t CHIN1_CL0_CR1       : 1;         ///<BIT [1] Input channel <n> status.
        uint32_t CHIN2_CL0_CR1       : 1;         ///<BIT [2] Input channel <n> status.
        uint32_t CHIN3_CL0_CR1       : 1;         ///<BIT [3] Input channel <n> status.
        uint32_t R18019138_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanInStatRegisterCl0Cr1_t;

///  @brief 0x1801913C : CTI Channel Out Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHOUT0_CL0_CR1      : 1;         ///<BIT [0] Output channel <n> status.
        uint32_t CHOUT1_CL0_CR1      : 1;         ///<BIT [1] Output channel <n> status.
        uint32_t CHOUT2_CL0_CR1      : 1;         ///<BIT [2] Output channel <n> status.
        uint32_t CHOUT3_CL0_CR1      : 1;         ///<BIT [3] Output channel <n> status.
        uint32_t R1801913C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanOutStatRegisterCl0Cr1_t;

///  @brief 0x18019140 : CTI Channel Gate Enable register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GATE0_CL0_CR1       : 1;         ///<BIT [0] Channel <x> gate enable.
        uint32_t GATE1_CL0_CR1       : 1;         ///<BIT [1] Channel <x> gate enable.
        uint32_t GATE2_CL0_CR1       : 1;         ///<BIT [2] Channel <x> gate enable.
        uint32_t GATE3_CL0_CR1       : 1;         ///<BIT [3] Channel <x> gate enable.
        uint32_t R18019140_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanGateEnRegisterCl0Cr1_t;

///  @brief 0x18019144 : CTI External Multiplexer Control register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASICCTL_CL0_CR1     : 8;         ///<BIT [7:0] IMPLEMENTATION DEFINED ASIC control.
        uint32_t R18019144_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiExtMultipleCtrlRegisterCl0Cr1_t;

///  @brief 0x18019F00 : CTI Integration mode Control register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR1         : 1;         ///<BIT [0] Integration mode enable.
        uint32_t R18019F00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiIntegratModeCtrlRegisterCl0Cr1_t;

///  @brief 0x18019FA0 : CTI Claim Tag Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR1      : 1;         ///<BIT [0] CLAIM tag set bit.
        uint32_t CLAIM1_CL0_CR1      : 1;         ///<BIT [1] CLAIM tag set bit.
        uint32_t CLAIM2_CL0_CR1      : 1;         ///<BIT [2] CLAIM tag set bit.
        uint32_t CLAIM3_CL0_CR1      : 1;         ///<BIT [3] CLAIM tag set bit.
        uint32_t R18019FA0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagSetRegisterCl0Cr1_t;

///  @brief 0x18019FA4 : CTI Claim Tag Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR1      : 1;         ///<BIT [0] Clear CLAIM tag.
        uint32_t CLAIM1_CL0_CR1      : 1;         ///<BIT [1] Clear CLAIM tag.
        uint32_t CLAIM2_CL0_CR1      : 1;         ///<BIT [2] Clear CLAIM tag.
        uint32_t CLAIM3_CL0_CR1      : 1;         ///<BIT [3] Clear CLAIM tag.
        uint32_t R18019FA4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagClrRegisterCl0Cr1_t;

///  @brief 0x18019FA8 : CTI Device Affinity register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR1         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR1         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR1         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t MT_CL0_CR1           : 1;         ///<BIT [24] Indicates whether the lowest level of affinity consists of logical cores that are implemented using a
        uint32_t R18019FA8_29_25_RSVD : 5;         ///<BIT [29:25] Reserved.
        uint32_t U_CL0_CR1            : 1;         ///<BIT [30] Indicates a single core system, as distinct from core 0 in a cluster.
        uint32_t R18019FA8_31_RSVD    : 1;         ///<BIT [31] Reserved.
    } b;
} CtiDeviceAffinityRegister0Cl0Cr1_t;

///  @brief 0x18019FAC : CTI Device Affinity register 1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR1        : 8;         ///<BIT [7:0] Affinity level 3.
        uint32_t R18019FAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceAffinityRegister1Cl0Cr1_t;

///  @brief 0x18019FB4 : CTI Lock Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR1         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR1         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR1         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R18019FB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} CtiLockStatRegisterCl0Cr1_t;

///  @brief 0x18019FB8 : CTI Authentication Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR1        : 2;         ///<BIT [1:0] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SID.
        uint32_t NSNID_CL0_CR1       : 2;         ///<BIT [3:2] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SNID.
        uint32_t R18019FB8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAuthentiStatRegisterCl0Cr1_t;

///  @brief 0x18019FBC : CTI Device Architecture register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR1    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR1  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR1   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR1 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} CtiDeviceArchitecRegisterCl0Cr1_t;

///  @brief 0x18019FC8 : CTI Device ID register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTMUXNUM_CL0_CR1    : 5;         ///<BIT [4:0] Maximum number of external triggers implemented.
        uint32_t R18019FC8_7_5_RSVD   : 3;         ///<BIT [7:5] Reserved.
        uint32_t NUMTRIG_CL0_CR1      : 6;         ///<BIT [13:8] Number of triggers implemented.
        uint32_t R18019FC8_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t NUMCHAN_CL0_CR1      : 6;         ///<BIT [21:16] Number of channels implemented.
        uint32_t R18019FC8_23_22_RSVD : 2;         ///<BIT [23:22] Reserved.
        uint32_t INOUT_CL0_CR1        : 2;         ///<BIT [25:24] Input/output options.
        uint32_t R18019FC8_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} CtiDeviceIdRegister0Cl0Cr1_t;

///  @brief 0x18019FCC : CTI Device Type register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR1       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR1         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R18019FCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceTypeRegisterCl0Cr1_t;

///  @brief 0x18019FD0 : CTIPIDR4 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR1       : 4;         ///<BIT [3:0] ARM Limited.
        uint32_t SIZE_CL0_CR1        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R18019FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr4Cl0Cr1_t;

///  @brief 0x18019FE0 : CTIPIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR1      : 8;         ///<BIT [7:0] 0xA8 Least significant byte of the cross trigger part number.
        uint32_t R18019FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr0Cl0Cr1_t;

///  @brief 0x18019FE4 : CTIPIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR1      : 4;         ///<BIT [3:0] Most significant nibble of the CTI part number.
        uint32_t DES_0_CL0_CR1       : 4;         ///<BIT [7:4] ARM Limited.
        uint32_t R18019FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr1Cl0Cr1_t;

///  @brief 0x18019FE8 : CTIPIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR1       : 3;         ///<BIT [2:0] ARM Limited.
        uint32_t JEDEC_CL0_CR1       : 1;         ///<BIT [3] RES1.
        uint32_t REVISION_CL0_CR1    : 4;         ///<BIT [7:4] r0p4.
        uint32_t R18019FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr2Cl0Cr1_t;

///  @brief 0x18019FEC : CTIPIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR1        : 4;         ///<BIT [3:0] Customer modified : 0x0
        uint32_t REVAND_CL0_CR1      : 4;         ///<BIT [7:4] Part minor revision : 0x0
        uint32_t R18019FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr3Cl0Cr1_t;

///  @brief 0x18019FF0 : CTICIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR1     : 8;         ///<BIT [7:0] Preamble byte 0.
        uint32_t R18019FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr0Cl0Cr1_t;

///  @brief 0x18019FF4 : CTICIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR1     : 4;         ///<BIT [3:0] Preamble byte 1.
        uint32_t CLASS_CL0_CR1       : 4;         ///<BIT [7:4] Component class.
        uint32_t R18019FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr1Cl0Cr1_t;

///  @brief 0x18019FF8 : CTICIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR1     : 8;         ///<BIT [7:0] Preamble byte 2.
        uint32_t R18019FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr2Cl0Cr1_t;

///  @brief 0x18019FFC : CTICIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR1     : 8;         ///<BIT [7:0] Preamble byte 3.
        uint32_t R18019FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr3Cl0Cr1_t;

///  @brief 0x1801A000 : CTI Control register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GLBEN_CL0_CR2       : 1;         ///<BIT [0] Enables or disables the CTI mapping functions.
        uint32_t R1801A000_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiCtrlRegisterCl0Cr2_t;

///  @brief 0x1801A010 : CTI Output Trigger Acknowledge register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK0_CL0_CR2        : 1;         ///<BIT [0] Acknowledge for output trigger <n>.
        uint32_t ACK1_CL0_CR2        : 1;         ///<BIT [1] Acknowledge for output trigger <n>.
        uint32_t ACK2_CL0_CR2        : 1;         ///<BIT [2] Acknowledge for output trigger <n>.
        uint32_t ACK3_CL0_CR2        : 1;         ///<BIT [3] Acknowledge for output trigger <n>.
        uint32_t ACK4_CL0_CR2        : 1;         ///<BIT [4] Acknowledge for output trigger <n>.
        uint32_t ACK5_CL0_CR2        : 1;         ///<BIT [5] Acknowledge for output trigger <n>.
        uint32_t ACK6_CL0_CR2        : 1;         ///<BIT [6] Acknowledge for output trigger <n>.
        uint32_t ACK7_CL0_CR2        : 1;         ///<BIT [7] Acknowledge for output trigger <n>.
        uint32_t R1801A010_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiOutputTrigAcknowleRegisterCl0Cr2_t;

///  @brief 0x1801A014 : CTI Application Trigger Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPSET0_CL0_CR2     : 1;         ///<BIT [0] Application trigger <x> enable.
        uint32_t APPSET1_CL0_CR2     : 1;         ///<BIT [1] Application trigger <x> enable.
        uint32_t APPSET2_CL0_CR2     : 1;         ///<BIT [2] Application trigger <x> enable.
        uint32_t APPSET3_CL0_CR2     : 1;         ///<BIT [3] Application trigger <x> enable.
        uint32_t R1801A014_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigSetRegisterCl0Cr2_t;

///  @brief 0x1801A018 : CTI Application Trigger Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPCLEAR0_CL0_CR2   : 1;         ///<BIT [0] Application trigger <x> disable.
        uint32_t APPCLEAR1_CL0_CR2   : 1;         ///<BIT [1] Application trigger <x> disable.
        uint32_t APPCLEAR2_CL0_CR2   : 1;         ///<BIT [2] Application trigger <x> disable.
        uint32_t APPCLEAR3_CL0_CR2   : 1;         ///<BIT [3] Application trigger <x> disable.
        uint32_t R1801A018_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigClrRegisterCl0Cr2_t;

///  @brief 0x1801A01C : CTI Application Pulse register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPPULSE0_CL0_CR2   : 1;         ///<BIT [0] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE1_CL0_CR2   : 1;         ///<BIT [1] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE2_CL0_CR2   : 1;         ///<BIT [2] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE3_CL0_CR2   : 1;         ///<BIT [3] Generate event pulse on ECT channel <x>.
        uint32_t R1801A01C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppPlsRegisterCl0Cr2_t;

///  @brief 0x1801A020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A020_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9279_t;

///  @brief 0x1801A024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A024_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9280_t;

///  @brief 0x1801A028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A028_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9281_t;

///  @brief 0x1801A02C : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A02C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9282_t;

///  @brief 0x1801A030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A030_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9283_t;

///  @brief 0x1801A034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A034_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9284_t;

///  @brief 0x1801A038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A038_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9285_t;

///  @brief 0x1801A03C : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR2       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR2       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR2       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR2       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801A03C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9286_t;

///  @brief 0x1801A0A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0A0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9287_t;

///  @brief 0x1801A0A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0A4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9288_t;

///  @brief 0x1801A0A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0A8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9289_t;

///  @brief 0x1801A0AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0AC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9290_t;

///  @brief 0x1801A0B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0B0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9291_t;

///  @brief 0x1801A0B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0B4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9292_t;

///  @brief 0x1801A0B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0B8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9293_t;

///  @brief 0x1801A0BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR2      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR2      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR2      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR2      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801A0BC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9294_t;

///  @brief 0x1801A130 : CTI Trigger In Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRIN0_CL0_CR2       : 1;         ///<BIT [0] Trigger input <n> status.
        uint32_t TRIN1_CL0_CR2       : 1;         ///<BIT [1] Trigger input <n> status.
        uint32_t TRIN2_CL0_CR2       : 1;         ///<BIT [2] Trigger input <n> status.
        uint32_t TRIN3_CL0_CR2       : 1;         ///<BIT [3] Trigger input <n> status.
        uint32_t TRIN4_CL0_CR2       : 1;         ///<BIT [4] Trigger input <n> status.
        uint32_t TRIN5_CL0_CR2       : 1;         ///<BIT [5] Trigger input <n> status.
        uint32_t TRIN6_CL0_CR2       : 1;         ///<BIT [6] Trigger input <n> status.
        uint32_t TRIN7_CL0_CR2       : 1;         ///<BIT [7] Trigger input <n> status.
        uint32_t R1801A130_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigInStatRegisterCl0Cr2_t;

///  @brief 0x1801A134 : CTI Trigger Out Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TROUT0_CL0_CR2      : 1;         ///<BIT [0] Trigger output <n> status.
        uint32_t TROUT1_CL0_CR2      : 1;         ///<BIT [1] Trigger output <n> status.
        uint32_t TROUT2_CL0_CR2      : 1;         ///<BIT [2] Trigger output <n> status.
        uint32_t TROUT3_CL0_CR2      : 1;         ///<BIT [3] Trigger output <n> status.
        uint32_t TROUT4_CL0_CR2      : 1;         ///<BIT [4] Trigger output <n> status.
        uint32_t TROUT5_CL0_CR2      : 1;         ///<BIT [5] Trigger output <n> status.
        uint32_t TROUT6_CL0_CR2      : 1;         ///<BIT [6] Trigger output <n> status.
        uint32_t TROUT7_CL0_CR2      : 1;         ///<BIT [7] Trigger output <n> status.
        uint32_t R1801A134_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigOutStatRegisterCl0Cr2_t;

///  @brief 0x1801A138 : CTI Channel In Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHIN0_CL0_CR2       : 1;         ///<BIT [0] Input channel <n> status.
        uint32_t CHIN1_CL0_CR2       : 1;         ///<BIT [1] Input channel <n> status.
        uint32_t CHIN2_CL0_CR2       : 1;         ///<BIT [2] Input channel <n> status.
        uint32_t CHIN3_CL0_CR2       : 1;         ///<BIT [3] Input channel <n> status.
        uint32_t R1801A138_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanInStatRegisterCl0Cr2_t;

///  @brief 0x1801A13C : CTI Channel Out Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHOUT0_CL0_CR2      : 1;         ///<BIT [0] Output channel <n> status.
        uint32_t CHOUT1_CL0_CR2      : 1;         ///<BIT [1] Output channel <n> status.
        uint32_t CHOUT2_CL0_CR2      : 1;         ///<BIT [2] Output channel <n> status.
        uint32_t CHOUT3_CL0_CR2      : 1;         ///<BIT [3] Output channel <n> status.
        uint32_t R1801A13C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanOutStatRegisterCl0Cr2_t;

///  @brief 0x1801A140 : CTI Channel Gate Enable register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GATE0_CL0_CR2       : 1;         ///<BIT [0] Channel <x> gate enable.
        uint32_t GATE1_CL0_CR2       : 1;         ///<BIT [1] Channel <x> gate enable.
        uint32_t GATE2_CL0_CR2       : 1;         ///<BIT [2] Channel <x> gate enable.
        uint32_t GATE3_CL0_CR2       : 1;         ///<BIT [3] Channel <x> gate enable.
        uint32_t R1801A140_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanGateEnRegisterCl0Cr2_t;

///  @brief 0x1801A144 : CTI External Multiplexer Control register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASICCTL_CL0_CR2     : 8;         ///<BIT [7:0] IMPLEMENTATION DEFINED ASIC control.
        uint32_t R1801A144_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiExtMultipleCtrlRegisterCl0Cr2_t;

///  @brief 0x1801AF00 : CTI Integration mode Control register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR2         : 1;         ///<BIT [0] Integration mode enable.
        uint32_t R1801AF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiIntegratModeCtrlRegisterCl0Cr2_t;

///  @brief 0x1801AFA0 : CTI Claim Tag Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR2      : 1;         ///<BIT [0] CLAIM tag set bit.
        uint32_t CLAIM1_CL0_CR2      : 1;         ///<BIT [1] CLAIM tag set bit.
        uint32_t CLAIM2_CL0_CR2      : 1;         ///<BIT [2] CLAIM tag set bit.
        uint32_t CLAIM3_CL0_CR2      : 1;         ///<BIT [3] CLAIM tag set bit.
        uint32_t R1801AFA0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagSetRegisterCl0Cr2_t;

///  @brief 0x1801AFA4 : CTI Claim Tag Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR2      : 1;         ///<BIT [0] Clear CLAIM tag.
        uint32_t CLAIM1_CL0_CR2      : 1;         ///<BIT [1] Clear CLAIM tag.
        uint32_t CLAIM2_CL0_CR2      : 1;         ///<BIT [2] Clear CLAIM tag.
        uint32_t CLAIM3_CL0_CR2      : 1;         ///<BIT [3] Clear CLAIM tag.
        uint32_t R1801AFA4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagClrRegisterCl0Cr2_t;

///  @brief 0x1801AFA8 : CTI Device Affinity register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR2         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR2         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR2         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t MT_CL0_CR2           : 1;         ///<BIT [24] Indicates whether the lowest level of affinity consists of logical cores that are implemented using a
        uint32_t R1801AFA8_29_25_RSVD : 5;         ///<BIT [29:25] Reserved.
        uint32_t U_CL0_CR2            : 1;         ///<BIT [30] Indicates a single core system, as distinct from core 0 in a cluster.
        uint32_t R1801AFA8_31_RSVD    : 1;         ///<BIT [31] Reserved.
    } b;
} CtiDeviceAffinityRegister0Cl0Cr2_t;

///  @brief 0x1801AFAC : CTI Device Affinity register 1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR2        : 8;         ///<BIT [7:0] Affinity level 3.
        uint32_t R1801AFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceAffinityRegister1Cl0Cr2_t;

///  @brief 0x1801AFB4 : CTI Lock Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR2         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR2         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR2         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R1801AFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} CtiLockStatRegisterCl0Cr2_t;

///  @brief 0x1801AFB8 : CTI Authentication Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR2        : 2;         ///<BIT [1:0] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SID.
        uint32_t NSNID_CL0_CR2       : 2;         ///<BIT [3:2] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SNID.
        uint32_t R1801AFB8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAuthentiStatRegisterCl0Cr2_t;

///  @brief 0x1801AFBC : CTI Device Architecture register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR2    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR2  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR2   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR2 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} CtiDeviceArchitecRegisterCl0Cr2_t;

///  @brief 0x1801AFC8 : CTI Device ID register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTMUXNUM_CL0_CR2    : 5;         ///<BIT [4:0] Maximum number of external triggers implemented.
        uint32_t R1801AFC8_7_5_RSVD   : 3;         ///<BIT [7:5] Reserved.
        uint32_t NUMTRIG_CL0_CR2      : 6;         ///<BIT [13:8] Number of triggers implemented.
        uint32_t R1801AFC8_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t NUMCHAN_CL0_CR2      : 6;         ///<BIT [21:16] Number of channels implemented.
        uint32_t R1801AFC8_23_22_RSVD : 2;         ///<BIT [23:22] Reserved.
        uint32_t INOUT_CL0_CR2        : 2;         ///<BIT [25:24] Input/output options.
        uint32_t R1801AFC8_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} CtiDeviceIdRegister0Cl0Cr2_t;

///  @brief 0x1801AFCC : CTI Device Type register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR2       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR2         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R1801AFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceTypeRegisterCl0Cr2_t;

///  @brief 0x1801AFD0 : CTIPIDR4 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR2       : 4;         ///<BIT [3:0] ARM Limited.
        uint32_t SIZE_CL0_CR2        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R1801AFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr4Cl0Cr2_t;

///  @brief 0x1801AFE0 : CTIPIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR2      : 8;         ///<BIT [7:0] 0xA8 Least significant byte of the cross trigger part number.
        uint32_t R1801AFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr0Cl0Cr2_t;

///  @brief 0x1801AFE4 : CTIPIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR2      : 4;         ///<BIT [3:0] Most significant nibble of the CTI part number.
        uint32_t DES_0_CL0_CR2       : 4;         ///<BIT [7:4] ARM Limited.
        uint32_t R1801AFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr1Cl0Cr2_t;

///  @brief 0x1801AFE8 : CTIPIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR2       : 3;         ///<BIT [2:0] ARM Limited.
        uint32_t JEDEC_CL0_CR2       : 1;         ///<BIT [3] RES1.
        uint32_t REVISION_CL0_CR2    : 4;         ///<BIT [7:4] r0p4.
        uint32_t R1801AFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr2Cl0Cr2_t;

///  @brief 0x1801AFEC : CTIPIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR2        : 4;         ///<BIT [3:0] Customer modified : 0x0
        uint32_t REVAND_CL0_CR2      : 4;         ///<BIT [7:4] Part minor revision : 0x0
        uint32_t R1801AFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr3Cl0Cr2_t;

///  @brief 0x1801AFF0 : CTICIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR2     : 8;         ///<BIT [7:0] Preamble byte 0.
        uint32_t R1801AFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr0Cl0Cr2_t;

///  @brief 0x1801AFF4 : CTICIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR2     : 4;         ///<BIT [3:0] Preamble byte 1.
        uint32_t CLASS_CL0_CR2       : 4;         ///<BIT [7:4] Component class.
        uint32_t R1801AFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr1Cl0Cr2_t;

///  @brief 0x1801AFF8 : CTICIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR2     : 8;         ///<BIT [7:0] Preamble byte 2.
        uint32_t R1801AFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr2Cl0Cr2_t;

///  @brief 0x1801AFFC : CTICIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR2     : 8;         ///<BIT [7:0] Preamble byte 3.
        uint32_t R1801AFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr3Cl0Cr2_t;

///  @brief 0x1801B000 : CTI Control register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GLBEN_CL0_CR3       : 1;         ///<BIT [0] Enables or disables the CTI mapping functions.
        uint32_t R1801B000_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiCtrlRegisterCl0Cr3_t;

///  @brief 0x1801B010 : CTI Output Trigger Acknowledge register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK0_CL0_CR3        : 1;         ///<BIT [0] Acknowledge for output trigger <n>.
        uint32_t ACK1_CL0_CR3        : 1;         ///<BIT [1] Acknowledge for output trigger <n>.
        uint32_t ACK2_CL0_CR3        : 1;         ///<BIT [2] Acknowledge for output trigger <n>.
        uint32_t ACK3_CL0_CR3        : 1;         ///<BIT [3] Acknowledge for output trigger <n>.
        uint32_t ACK4_CL0_CR3        : 1;         ///<BIT [4] Acknowledge for output trigger <n>.
        uint32_t ACK5_CL0_CR3        : 1;         ///<BIT [5] Acknowledge for output trigger <n>.
        uint32_t ACK6_CL0_CR3        : 1;         ///<BIT [6] Acknowledge for output trigger <n>.
        uint32_t ACK7_CL0_CR3        : 1;         ///<BIT [7] Acknowledge for output trigger <n>.
        uint32_t R1801B010_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiOutputTrigAcknowleRegisterCl0Cr3_t;

///  @brief 0x1801B014 : CTI Application Trigger Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPSET0_CL0_CR3     : 1;         ///<BIT [0] Application trigger <x> enable.
        uint32_t APPSET1_CL0_CR3     : 1;         ///<BIT [1] Application trigger <x> enable.
        uint32_t APPSET2_CL0_CR3     : 1;         ///<BIT [2] Application trigger <x> enable.
        uint32_t APPSET3_CL0_CR3     : 1;         ///<BIT [3] Application trigger <x> enable.
        uint32_t R1801B014_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigSetRegisterCl0Cr3_t;

///  @brief 0x1801B018 : CTI Application Trigger Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPCLEAR0_CL0_CR3   : 1;         ///<BIT [0] Application trigger <x> disable.
        uint32_t APPCLEAR1_CL0_CR3   : 1;         ///<BIT [1] Application trigger <x> disable.
        uint32_t APPCLEAR2_CL0_CR3   : 1;         ///<BIT [2] Application trigger <x> disable.
        uint32_t APPCLEAR3_CL0_CR3   : 1;         ///<BIT [3] Application trigger <x> disable.
        uint32_t R1801B018_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppTrigClrRegisterCl0Cr3_t;

///  @brief 0x1801B01C : CTI Application Pulse register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPPULSE0_CL0_CR3   : 1;         ///<BIT [0] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE1_CL0_CR3   : 1;         ///<BIT [1] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE2_CL0_CR3   : 1;         ///<BIT [2] Generate event pulse on ECT channel <x>.
        uint32_t APPPULSE3_CL0_CR3   : 1;         ///<BIT [3] Generate event pulse on ECT channel <x>.
        uint32_t R1801B01C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAppPlsRegisterCl0Cr3_t;

///  @brief 0x1801B020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B020_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9325_t;

///  @brief 0x1801B024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B024_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9326_t;

///  @brief 0x1801B028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B028_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9327_t;

///  @brief 0x1801B02C : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B02C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9328_t;

///  @brief 0x1801B030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B030_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9329_t;

///  @brief 0x1801B034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B034_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9330_t;

///  @brief 0x1801B038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B038_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9331_t;

///  @brief 0x1801B03C : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INEN0_CL0_CR3       : 1;         ///<BIT [0] Input trigger <n> to output channel <x> enable.
        uint32_t INEN1_CL0_CR3       : 1;         ///<BIT [1] Input trigger <n> to output channel <x> enable.
        uint32_t INEN2_CL0_CR3       : 1;         ///<BIT [2] Input trigger <n> to output channel <x> enable.
        uint32_t INEN3_CL0_CR3       : 1;         ///<BIT [3] Input trigger <n> to output channel <x> enable.
        uint32_t R1801B03C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInTrigToOutputChanEnRegister_9332_t;

///  @brief 0x1801B0A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0A0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9333_t;

///  @brief 0x1801B0A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0A4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9334_t;

///  @brief 0x1801B0A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0A8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9335_t;

///  @brief 0x1801B0AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0AC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9336_t;

///  @brief 0x1801B0B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0B0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9337_t;

///  @brief 0x1801B0B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0B4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9338_t;

///  @brief 0x1801B0B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0B8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9339_t;

///  @brief 0x1801B0BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OUTEN0_CL0_CR3      : 1;         ///<BIT [0] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN1_CL0_CR3      : 1;         ///<BIT [1] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN2_CL0_CR3      : 1;         ///<BIT [2] Input channel <x> to output trigger <n> enable.
        uint32_t OUTEN3_CL0_CR3      : 1;         ///<BIT [3] Input channel <x> to output trigger <n> enable.
        uint32_t R1801B0BC_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiInChanToOutputTrigEnRegister_9340_t;

///  @brief 0x1801B130 : CTI Trigger In Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRIN0_CL0_CR3       : 1;         ///<BIT [0] Trigger input <n> status.
        uint32_t TRIN1_CL0_CR3       : 1;         ///<BIT [1] Trigger input <n> status.
        uint32_t TRIN2_CL0_CR3       : 1;         ///<BIT [2] Trigger input <n> status.
        uint32_t TRIN3_CL0_CR3       : 1;         ///<BIT [3] Trigger input <n> status.
        uint32_t TRIN4_CL0_CR3       : 1;         ///<BIT [4] Trigger input <n> status.
        uint32_t TRIN5_CL0_CR3       : 1;         ///<BIT [5] Trigger input <n> status.
        uint32_t TRIN6_CL0_CR3       : 1;         ///<BIT [6] Trigger input <n> status.
        uint32_t TRIN7_CL0_CR3       : 1;         ///<BIT [7] Trigger input <n> status.
        uint32_t R1801B130_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigInStatRegisterCl0Cr3_t;

///  @brief 0x1801B134 : CTI Trigger Out Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TROUT0_CL0_CR3      : 1;         ///<BIT [0] Trigger output <n> status.
        uint32_t TROUT1_CL0_CR3      : 1;         ///<BIT [1] Trigger output <n> status.
        uint32_t TROUT2_CL0_CR3      : 1;         ///<BIT [2] Trigger output <n> status.
        uint32_t TROUT3_CL0_CR3      : 1;         ///<BIT [3] Trigger output <n> status.
        uint32_t TROUT4_CL0_CR3      : 1;         ///<BIT [4] Trigger output <n> status.
        uint32_t TROUT5_CL0_CR3      : 1;         ///<BIT [5] Trigger output <n> status.
        uint32_t TROUT6_CL0_CR3      : 1;         ///<BIT [6] Trigger output <n> status.
        uint32_t TROUT7_CL0_CR3      : 1;         ///<BIT [7] Trigger output <n> status.
        uint32_t R1801B134_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiTrigOutStatRegisterCl0Cr3_t;

///  @brief 0x1801B138 : CTI Channel In Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHIN0_CL0_CR3       : 1;         ///<BIT [0] Input channel <n> status.
        uint32_t CHIN1_CL0_CR3       : 1;         ///<BIT [1] Input channel <n> status.
        uint32_t CHIN2_CL0_CR3       : 1;         ///<BIT [2] Input channel <n> status.
        uint32_t CHIN3_CL0_CR3       : 1;         ///<BIT [3] Input channel <n> status.
        uint32_t R1801B138_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanInStatRegisterCl0Cr3_t;

///  @brief 0x1801B13C : CTI Channel Out Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHOUT0_CL0_CR3      : 1;         ///<BIT [0] Output channel <n> status.
        uint32_t CHOUT1_CL0_CR3      : 1;         ///<BIT [1] Output channel <n> status.
        uint32_t CHOUT2_CL0_CR3      : 1;         ///<BIT [2] Output channel <n> status.
        uint32_t CHOUT3_CL0_CR3      : 1;         ///<BIT [3] Output channel <n> status.
        uint32_t R1801B13C_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanOutStatRegisterCl0Cr3_t;

///  @brief 0x1801B140 : CTI Channel Gate Enable register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GATE0_CL0_CR3       : 1;         ///<BIT [0] Channel <x> gate enable.
        uint32_t GATE1_CL0_CR3       : 1;         ///<BIT [1] Channel <x> gate enable.
        uint32_t GATE2_CL0_CR3       : 1;         ///<BIT [2] Channel <x> gate enable.
        uint32_t GATE3_CL0_CR3       : 1;         ///<BIT [3] Channel <x> gate enable.
        uint32_t R1801B140_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiChanGateEnRegisterCl0Cr3_t;

///  @brief 0x1801B144 : CTI External Multiplexer Control register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASICCTL_CL0_CR3     : 8;         ///<BIT [7:0] IMPLEMENTATION DEFINED ASIC control.
        uint32_t R1801B144_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiExtMultipleCtrlRegisterCl0Cr3_t;

///  @brief 0x1801BF00 : CTI Integration mode Control register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR3         : 1;         ///<BIT [0] Integration mode enable.
        uint32_t R1801BF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CtiIntegratModeCtrlRegisterCl0Cr3_t;

///  @brief 0x1801BFA0 : CTI Claim Tag Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR3      : 1;         ///<BIT [0] CLAIM tag set bit.
        uint32_t CLAIM1_CL0_CR3      : 1;         ///<BIT [1] CLAIM tag set bit.
        uint32_t CLAIM2_CL0_CR3      : 1;         ///<BIT [2] CLAIM tag set bit.
        uint32_t CLAIM3_CL0_CR3      : 1;         ///<BIT [3] CLAIM tag set bit.
        uint32_t R1801BFA0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagSetRegisterCl0Cr3_t;

///  @brief 0x1801BFA4 : CTI Claim Tag Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLAIM0_CL0_CR3      : 1;         ///<BIT [0] Clear CLAIM tag.
        uint32_t CLAIM1_CL0_CR3      : 1;         ///<BIT [1] Clear CLAIM tag.
        uint32_t CLAIM2_CL0_CR3      : 1;         ///<BIT [2] Clear CLAIM tag.
        uint32_t CLAIM3_CL0_CR3      : 1;         ///<BIT [3] Clear CLAIM tag.
        uint32_t R1801BFA4_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiClaimTagClrRegisterCl0Cr3_t;

///  @brief 0x1801BFA8 : CTI Device Affinity register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR3         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR3         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR3         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t MT_CL0_CR3           : 1;         ///<BIT [24] Indicates whether the lowest level of affinity consists of logical cores that are implemented using a
        uint32_t R1801BFA8_29_25_RSVD : 5;         ///<BIT [29:25] Reserved.
        uint32_t U_CL0_CR3            : 1;         ///<BIT [30] Indicates a single core system, as distinct from core 0 in a cluster.
        uint32_t R1801BFA8_31_RSVD    : 1;         ///<BIT [31] Reserved.
    } b;
} CtiDeviceAffinityRegister0Cl0Cr3_t;

///  @brief 0x1801BFAC : CTI Device Affinity register 1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR3        : 8;         ///<BIT [7:0] Affinity level 3.
        uint32_t R1801BFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceAffinityRegister1Cl0Cr3_t;

///  @brief 0x1801BFB4 : CTI Lock Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR3         : 1;         ///<BIT [0] Software lock implemented.
        uint32_t SLK_CL0_CR3         : 1;         ///<BIT [1] Software lock status for this component.
        uint32_t NTT_CL0_CR3         : 1;         ///<BIT [2] Not thirty-two bit access required.
        uint32_t R1801BFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} CtiLockStatRegisterCl0Cr3_t;

///  @brief 0x1801BFB8 : CTI Authentication Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR3        : 2;         ///<BIT [1:0] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SID.
        uint32_t NSNID_CL0_CR3       : 2;         ///<BIT [3:2] If EL3 is not implemented and the implemented Security state is Secure state, holds the same value as DBGAUTHSTATUS.SNID.
        uint32_t R1801BFB8_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} CtiAuthentiStatRegisterCl0Cr3_t;

///  @brief 0x1801BFBC : CTI Device Architecture register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR3    :16;         ///<BIT [15:0] Defines this part to be an ARMv8 debug component.
        uint32_t REVISION_CL0_CR3  : 4;         ///<BIT [19:16] Defines the architecture revision.
        uint32_t PRESENT_CL0_CR3   : 1;         ///<BIT [20] When set to 1, indicates that the DEVARCH is present.
        uint32_t ARCHITECT_CL0_CR3 :11;         ///<BIT [31:21] Defines the architecture of the component.
    } b;
} CtiDeviceArchitecRegisterCl0Cr3_t;

///  @brief 0x1801BFC8 : CTI Device ID register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTMUXNUM_CL0_CR3    : 5;         ///<BIT [4:0] Maximum number of external triggers implemented.
        uint32_t R1801BFC8_7_5_RSVD   : 3;         ///<BIT [7:5] Reserved.
        uint32_t NUMTRIG_CL0_CR3      : 6;         ///<BIT [13:8] Number of triggers implemented.
        uint32_t R1801BFC8_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t NUMCHAN_CL0_CR3      : 6;         ///<BIT [21:16] Number of channels implemented.
        uint32_t R1801BFC8_23_22_RSVD : 2;         ///<BIT [23:22] Reserved.
        uint32_t INOUT_CL0_CR3        : 2;         ///<BIT [25:24] Input/output options.
        uint32_t R1801BFC8_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} CtiDeviceIdRegister0Cl0Cr3_t;

///  @brief 0x1801BFCC : CTI Device Type register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR3       : 4;         ///<BIT [3:0] Major type.
        uint32_t SUB_CL0_CR3         : 4;         ///<BIT [7:4] Subtype.
        uint32_t R1801BFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} CtiDeviceTypeRegisterCl0Cr3_t;

///  @brief 0x1801BFD0 : CTIPIDR4 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR3       : 4;         ///<BIT [3:0] ARM Limited.
        uint32_t SIZE_CL0_CR3        : 4;         ///<BIT [7:4] Size of the component.
        uint32_t R1801BFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr4Cl0Cr3_t;

///  @brief 0x1801BFE0 : CTIPIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR3      : 8;         ///<BIT [7:0] 0xA8 Least significant byte of the cross trigger part number.
        uint32_t R1801BFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr0Cl0Cr3_t;

///  @brief 0x1801BFE4 : CTIPIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR3      : 4;         ///<BIT [3:0] Most significant nibble of the CTI part number.
        uint32_t DES_0_CL0_CR3       : 4;         ///<BIT [7:4] ARM Limited.
        uint32_t R1801BFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr1Cl0Cr3_t;

///  @brief 0x1801BFE8 : CTIPIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR3       : 3;         ///<BIT [2:0] ARM Limited.
        uint32_t JEDEC_CL0_CR3       : 1;         ///<BIT [3] RES1.
        uint32_t REVISION_CL0_CR3    : 4;         ///<BIT [7:4] r0p4.
        uint32_t R1801BFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr2Cl0Cr3_t;

///  @brief 0x1801BFEC : CTIPIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR3        : 4;         ///<BIT [3:0] Customer modified : 0x0
        uint32_t REVAND_CL0_CR3      : 4;         ///<BIT [7:4] Part minor revision : 0x0
        uint32_t R1801BFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Ctipidr3Cl0Cr3_t;

///  @brief 0x1801BFF0 : CTICIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR3     : 8;         ///<BIT [7:0] Preamble byte 0.
        uint32_t R1801BFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr0Cl0Cr3_t;

///  @brief 0x1801BFF4 : CTICIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR3     : 4;         ///<BIT [3:0] Preamble byte 1.
        uint32_t CLASS_CL0_CR3       : 4;         ///<BIT [7:4] Component class.
        uint32_t R1801BFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr1Cl0Cr3_t;

///  @brief 0x1801BFF8 : CTICIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR3     : 8;         ///<BIT [7:0] Preamble byte 2.
        uint32_t R1801BFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr2Cl0Cr3_t;

///  @brief 0x1801BFFC : CTICIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR3     : 8;         ///<BIT [7:0] Preamble byte 3.
        uint32_t R1801BFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Cticidr3Cl0Cr3_t;

///  @brief 0x1801C004 : Programming Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR0          : 1;         ///<BIT [0] Trace unit enable bit:
        uint32_t R1801C004_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} ProgrammCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C00C : Trace Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IDLE_CL0_CR0        : 1;         ///<BIT [0] Idle status bit:
        uint32_t PMSTABLE_CL0_CR0    : 1;         ///<BIT [1] Programmers' model stable bit:
        uint32_t R1801C00C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} TraceStatRegisterCl0Cr0_t;

///  @brief 0x1801C010 : Trace Configuration Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801C010_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR0       : 2;         ///<BIT [2:1] Instruction P0 field.
        uint32_t BB_CL0_CR0           : 1;         ///<BIT [3] Branch broadcast mode bit:
        uint32_t CCI_CL0_CR0          : 1;         ///<BIT [4] Cycle counting instruction trace bit:
        uint32_t R1801C010_5_RSVD     : 1;         ///<BIT [5] Reserved.
        uint32_t CID_CL0_CR0          : 1;         ///<BIT [6] Context ID tracing bit:
        uint32_t VMID_CL0_CR0         : 1;         ///<BIT [7] Virtual context identifier tracing bit:
        uint32_t COND_CL0_CR0         : 3;         ///<BIT [10:8] Conditional instruction tracing bit.
        uint32_t TS_CL0_CR0           : 1;         ///<BIT [11] Global timestamp tracing bit:
        uint32_t RS_CL0_CR0           : 1;         ///<BIT [12] Return stack enable bit:
        uint32_t QE_CL0_CR0           : 2;         ///<BIT [14:13] Q element enable field:
        uint32_t VMIDOPT_CL0_CR0      : 1;         ///<BIT [15] Control bit to configure the Virtual context identifier value used by the trace unit, both for
        uint32_t DA_CL0_CR0           : 1;         ///<BIT [16] Data address tracing bit:
        uint32_t DV_CL0_CR0           : 1;         ///<BIT [17] Data value tracing bit:
        uint32_t R1801C010_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} TraceCfgRegisterCl0Cr0_t;

///  @brief 0x1801C020 : Event Control 0 Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT0_CL0_CR0 : 8;         ///<BIT [7:0] Always supported.
        uint32_t EVENT1_CL0_CR0 : 8;         ///<BIT [15:8] Only supported if TRCIDR0.NUMEVENT==0b11, 0b10, or 0b01.
        uint32_t EVENT2_CL0_CR0 : 8;         ///<BIT [23:16] Only supported if TRCIDR0.NUMEVENT==0b11 or 0b10.
        uint32_t EVENT3_CL0_CR0 : 8;         ///<BIT [31:24] Only supported if TRCIDR0.NUMEVENT==0b11.
    } b;
} EvtCtrl0RegisterCl0Cr0_t;

///  @brief 0x1801C024 : Event Control 1 Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INSTEN_CL0_CR0       : 4;         ///<BIT [3:0] Instruction event enable field.
        uint32_t DATAEN_CL0_CR0       : 1;         ///<BIT [4] Data event enable bit.
        uint32_t R1801C024_10_5_RSVD  : 6;         ///<BIT [10:5] Reserved.
        uint32_t ATB_CL0_CR0          : 1;         ///<BIT [11] AMBA Trace Bus (ATB) trigger enable bit:
        uint32_t LPOVERRIDE_CL0_CR0   : 1;         ///<BIT [12] Low-power state behavior override bit.
        uint32_t R1801C024_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} EvtCtrl1RegisterCl0Cr0_t;

///  @brief 0x1801C02C : Stall Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LEVEL_CL0_CR0        : 4;         ///<BIT [3:0] Threshold level field.
        uint32_t R1801C02C_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t ISTALL_CL0_CR0       : 1;         ///<BIT [8] Instruction stall bit.
        uint32_t DSTALL_CL0_CR0       : 1;         ///<BIT [9] Data stall bit.
        uint32_t INSTPRIORITY_CL0_CR0 : 1;         ///<BIT [10] Prioritize instruction trace bit.
        uint32_t DATADISCARD_CL0_CR0  : 2;         ///<BIT [12:11] Data discard field.
        uint32_t NOOVERFLOW_CL0_CR0   : 1;         ///<BIT [13] Trace overflow prevention bit:
        uint32_t R1801C02C_31_14_RSVD :18;         ///<BIT [31:14] Reserved.
    } b;
} StallCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C030 : Global Timestamp Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR0       : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801C030_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} GlobalTsCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C034 : Synchronization Period Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERIOD_CL0_CR0      : 5;         ///<BIT [4:0] Controls how many bytes of trace, the sum of instruction and data, that a trace unit can
        uint32_t R1801C034_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} SyncPeriodRegisterCl0Cr0_t;

///  @brief 0x1801C038 : Cycle Count Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD_CL0_CR0    :12;         ///<BIT [11:0] Sets the threshold value for instruction trace cycle counting.
        uint32_t R1801C038_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} CycleCntCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C03C : Branch Broadcast Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANGE_CL0_CR0       : 8;         ///<BIT [7:0] Address range field.
        uint32_t MODE_CL0_CR0        : 1;         ///<BIT [8] Mode bit:
        uint32_t R1801C03C_31_9_RSVD :23;         ///<BIT [31:9] Reserved.
    } b;
} BranchBroadcasCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C040 : Trace ID Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRACEID_CL0_CR0     : 7;         ///<BIT [6:0] Trace ID field.
        uint32_t R1801C040_31_7_RSVD :25;         ///<BIT [31:7] Reserved.
    } b;
} TraceIdRegisterCl0Cr0_t;

///  @brief 0x1801C080 : ViewInst Main Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR0        : 8;         ///<BIT [7:0] An event selector.
        uint32_t R1801C080_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t SSSTATUS_CL0_CR0     : 1;         ///<BIT [9] When TRCIDR4.NUMACPAIRS > 0 or TRCIDR4.NUMPC > 0, this bit returns the status
        uint32_t TRCRESET_CL0_CR0     : 1;         ///<BIT [10] Controls whether a trace unit must trace a Reset exception:
        uint32_t TRCERR_CL0_CR0       : 1;         ///<BIT [11] When TRCIDR3.TRCERR==1, this bit controls whether a trace unit must trace a system
        uint32_t R1801C080_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t EXLEVEL_EXS_CL0_CR0  : 4;         ///<BIT [19:16] In Secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [23:20] In Non-secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t R1801C080_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstMainCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C084 : ViewInst Include-Exclude Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCLUDE_CL0_CR0      : 4;         ///<BIT [3:0] Include range field.
        uint32_t R1801C084_15_4_RSVD  :12;         ///<BIT [15:4] Reserved.
        uint32_t EXCLUDE_CL0_CR0      : 4;         ///<BIT [19:16] Exclude range field.
        uint32_t R1801C084_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} ViewinstIncludeExcludeCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C088 : ViewInst Start-Stop Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START_CL0_CR0        : 8;         ///<BIT [7:0] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of starting trace.
        uint32_t R1801C088_15_8_RSVD  : 8;         ///<BIT [15:8] Reserved.
        uint32_t STOP_CL0_CR0         : 8;         ///<BIT [23:16] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of stopping trace.
        uint32_t R1801C088_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstStartStopCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR0            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR0            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801C100_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_t;

///  @brief 0x1801C104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR0            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR0            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801C104_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9381_t;

///  @brief 0x1801C108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR0            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR0            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801C108_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9382_t;

///  @brief 0x1801C118 : Sequencer Reset Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_CL0_CR0         : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801C118_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} SeqRstCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C11C : Sequencer State Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATE_CL0_CR0       : 2;         ///<BIT [1:0] Sets or returns the state of the sequencer:
        uint32_t R1801C11C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} SeqStateRegisterCl0Cr0_t;

///  @brief 0x1801C140 : Counter Reload Value Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR0        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801C140_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_t;

///  @brief 0x1801C144 : Counter Reload Value Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR0        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801C144_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9386_t;

///  @brief 0x1801C150 : Counter Control Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR0     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR0     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR0      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR0     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801C150_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr0_t;

///  @brief 0x1801C154 : Counter Control Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR0     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR0     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR0      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR0     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801C154_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr0_9388_t;

///  @brief 0x1801C160 : Counter Value Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR0        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801C160_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr0_t;

///  @brief 0x1801C164 : Counter Value Registers, n=0-3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR0        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801C164_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr0_9390_t;

///  @brief 0x1801C1C0 : ID Register 11 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUPPORT_CL0_CR0     : 4;         ///<BIT [3:0] Set to 0.
        uint32_t R1801C1C0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} IdRegister11Cl0Cr0_9397_t;

///  @brief 0x1801C1E0 : ID Register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801C1E0_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR0       : 2;         ///<BIT [2:1] P0 tracing support field.
        uint32_t TRCDATA_CL0_CR0      : 2;         ///<BIT [4:3] Conditional tracing field.
        uint32_t TRCBB_CL0_CR0        : 1;         ///<BIT [5] Branch broadcast tracing support bit.
        uint32_t TRCCOND_CL0_CR0      : 1;         ///<BIT [6] Conditional instruction tracing support bit.
        uint32_t TRCCCI_CL0_CR0       : 1;         ///<BIT [7] Cycle counting instruction bit.
        uint32_t R1801C1E0_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t RETSTACK_CL0_CR0     : 1;         ///<BIT [9] Return stack bit.
        uint32_t NUMEVENT_CL0_CR0     : 2;         ///<BIT [11:10] Number of events field.
        uint32_t CONDTYPE_CL0_CR0     : 2;         ///<BIT [13:12] Conditional tracing field.
        uint32_t QFILT_CL0_CR0        : 1;         ///<BIT [14] When QSUPP > 0b00 this is the Q element filtering support field.
        uint32_t QSUPP_CL0_CR0        : 2;         ///<BIT [16:15] Q element support field.
        uint32_t TRCEXDATA_CL0_CR0    : 1;         ///<BIT [17] Indicates support for the tracing of data transfers for exceptions and exception returns on
        uint32_t R1801C1E0_23_18_RSVD : 6;         ///<BIT [23:18] Reserved.
        uint32_t TSSIZE_CL0_CR0       : 5;         ///<BIT [28:24] Global timestamp size field.
        uint32_t COMMOPT_CL0_CR0      : 1;         ///<BIT [29] Commit mode field.
        uint32_t R1801C1E0_31_30_RSVD : 2;         ///<BIT [31:30] Reserved.
    } b;
} IdRegister0Cl0Cr0_t;

///  @brief 0x1801C1E4 : ID Register 1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_CL0_CR0     : 4;         ///<BIT [3:0] Returns an IMPLEMENTATION DEFINED value that identifies the revision of:
        uint32_t TRCARCHMIN_CL0_CR0   : 4;         ///<BIT [7:4] Identifies the minor version number of the trace unit architecture.
        uint32_t TRCARCHMAJ_CL0_CR0   : 4;         ///<BIT [11:8] Indicates the major version number of the trace unit architecture.
        uint32_t R1801C1E4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t R1801C1E4_23_16_RSVD : 8;         ///<BIT [23:16] Reserved.
        uint32_t DESIGNER_CL0_CR0     : 8;         ///<BIT [31:24] Indicates which company designed the trace unit.
    } b;
} IdRegister1Cl0Cr0_t;

///  @brief 0x1801C1E8 : ID Register 2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IASIZE_CL0_CR0   : 5;         ///<BIT [4:0] Indicates the instruction address size.
        uint32_t CIDSIZE_CL0_CR0  : 5;         ///<BIT [9:5] Indicates the Context ID size.
        uint32_t VMIDSIZE_CL0_CR0 : 5;         ///<BIT [14:10] Indicates the trace unit Virtual context identifier size.
        uint32_t DASIZE_CL0_CR0   : 5;         ///<BIT [19:15] Indicates the data address size in bytes.
        uint32_t DVSIZE_CL0_CR0   : 5;         ///<BIT [24:20] Indicates the data value size in bytes.
        uint32_t CCSIZE_CL0_CR0   : 4;         ///<BIT [28:25] Indicates the size of the cycle counter in bits minus 12.
        uint32_t VMIDOPT_CL0_CR0  : 3;         ///<BIT [31:29] Indicates the options for observing the Virtual context identifier in the PE:
    } b;
} IdRegister2Cl0Cr0_t;

///  @brief 0x1801C1EC : ID Register 3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCITMIN_CL0_CR0      :12;         ///<BIT [11:0] Indicates the minimum value that can be programmed in TRCCCCTLR.THRESHOLD.
        uint32_t NUMPROCLO_CL0_CR0    : 2;         ///<BIT [13:12] bits[13:12], and bits [30:28]
        uint32_t R1801C1EC_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t S_CL0_CR0            : 4;         ///<BIT [19:16] In Secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t NS_CL0_CR0           : 4;         ///<BIT [23:20] In Non-secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t TRCERR_CL0_CR0       : 1;         ///<BIT [24] Indicates if TRCVICTLR.TRCERR is supported:
        uint32_t SYNCPR_CL0_CR0       : 1;         ///<BIT [25] Indicates if an implementation has a fixed synchronization period:
        uint32_t STALLCTL_CL0_CR0     : 1;         ///<BIT [26] Indicates if TRCSTALLCTLR is supported:
        uint32_t SYSSTALL_CL0_CR0     : 1;         ///<BIT [27] Indicates if the implementation can support stall control:
        uint32_t NUMPROCHI_CL0_CR0    : 3;         ///<BIT [30:28] bits[30:28], and bits [13:12]
        uint32_t NOOVERFLOW_CL0_CR0   : 1;         ///<BIT [31] Indicates if TRCSTALLCTLR.NOOVERFLOW is supported:
    } b;
} IdRegister3Cl0Cr0_t;

///  @brief 0x1801C1F0 : ID Register 4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMACPAIRS_CL0_CR0  : 4;         ///<BIT [3:0] Indicates the number of address comparator pairs that are available for tracing.
        uint32_t NUMDVC_CL0_CR0      : 4;         ///<BIT [7:4] Indicates the number of data value comparators that are available for tracing.
        uint32_t SUPPDAC_CL0_CR0     : 1;         ///<BIT [8] Indicates if the implementation can support data address comparisons:
        uint32_t R1801C1F0_11_9_RSVD : 3;         ///<BIT [11:9] Reserved.
        uint32_t NUMPC_CL0_CR0       : 4;         ///<BIT [15:12] Indicates the number of PE comparator inputs that are available for tracing.
        uint32_t NUMRSPAIR_CL0_CR0   : 4;         ///<BIT [19:16] Indicates the number of resource selection pairs that are available for tracing.
        uint32_t NUMSSCC_CL0_CR0     : 4;         ///<BIT [23:20] Indicates the number of single-shot comparator controls that are available for tracing.
        uint32_t NUMCIDC_CL0_CR0     : 4;         ///<BIT [27:24] Indicates the number of Context ID comparators that are available for tracing.
        uint32_t NUMVMIDC_CL0_CR0    : 4;         ///<BIT [31:28] Indicates the number of Virtual context identifier comparators that are available for tracing.
    } b;
} IdRegister4Cl0Cr0_t;

///  @brief 0x1801C1F4 : ID Register 5 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMEXTIN_CL0_CR0     : 9;         ///<BIT [8:0] Indicates how many external inputs are implemented.
        uint32_t NUMEXTINSEL_CL0_CR0  : 3;         ///<BIT [11:9] Indicates how many external input select resources are implemented.
        uint32_t R1801C1F4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t TRACEIDSIZE_CL0_CR0  : 6;         ///<BIT [21:16] Indicates the trace ID width.
        uint32_t ATBTRIG_CL0_CR0      : 1;         ///<BIT [22] Indicates if the implementation can support ATB triggers:
        uint32_t LPOVERRIDE_CL0_CR0   : 1;         ///<BIT [23] Indicates if the implementation can support low-power state override:
        uint32_t R1801C1F4_24_RSVD    : 1;         ///<BIT [24] Reserved.
        uint32_t NUMSEQSTATE_CL0_CR0  : 3;         ///<BIT [27:25] Indicates the number of sequencer states that are implemented.
        uint32_t NUMCNTR_CL0_CR0      : 3;         ///<BIT [30:28] Indicates the number of counters that are available for tracing.
        uint32_t REDFUNCNTR_CL0_CR0   : 1;         ///<BIT [31] Indicates if the reduced function counter is implemented:
    } b;
} IdRegister5Cl0Cr0_t;

///  @brief 0x1801C208 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C208_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_t;

///  @brief 0x1801C20C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C20C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9405_t;

///  @brief 0x1801C210 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C210_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9406_t;

///  @brief 0x1801C214 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C214_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9407_t;

///  @brief 0x1801C218 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C218_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9408_t;

///  @brief 0x1801C21C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C21C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9409_t;

///  @brief 0x1801C220 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C220_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9410_t;

///  @brief 0x1801C224 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C224_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9411_t;

///  @brief 0x1801C228 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C228_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9412_t;

///  @brief 0x1801C22C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C22C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9413_t;

///  @brief 0x1801C230 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C230_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9414_t;

///  @brief 0x1801C234 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C234_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9415_t;

///  @brief 0x1801C238 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C238_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9416_t;

///  @brief 0x1801C23C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR0       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR0        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR0          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR0      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801C23C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9417_t;

///  @brief 0x1801C280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR0          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR0          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR0          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801C280_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_t;

///  @brief 0x1801C284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR0          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR0          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR0          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801C284_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9419_t;

///  @brief 0x1801C2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR0        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR0          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR0          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR0          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801C2A0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR0      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_t;

///  @brief 0x1801C2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR0        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR0          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR0          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR0          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801C2A4_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR0      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9421_t;

///  @brief 0x1801C300 : OS Lock Access Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLK_CL0_CR0        : 1;         ///<BIT [0] OS Lock control bit:
        uint32_t R1801C300_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} OsLockAccessRegisterCl0Cr0_t;

///  @brief 0x1801C304 : OS Lock Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLM0_CL0_CR0       : 1;         ///<BIT [0] OS Lock model field.
        uint32_t OSLK_CL0_CR0        : 1;         ///<BIT [1] OS Lock status bit:
        uint32_t TT_CL0_CR0          : 1;         ///<BIT [2] This bit is RAZ, which indicates that software must perform a 32-bit write to update the
        uint32_t OSLM3_CL0_CR0       : 1;         ///<BIT [3] OS Lock model field.
        uint32_t R1801C304_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} OsLockStatRegisterCl0Cr0_t;

///  @brief 0x1801C310 : PowerDown Control Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801C310_2_0_RSVD  : 3;         ///<BIT [2:0] Reserved.
        uint32_t PU_CL0_CR0          : 1;         ///<BIT [3] Powerup request bit:
        uint32_t R1801C310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} PdCtrlRegisterCl0Cr0_t;

///  @brief 0x1801C314 : PowerDown Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWER_CL0_CR0       : 1;         ///<BIT [0] Power status bit:
        uint32_t STICKYPD_CL0_CR0    : 1;         ///<BIT [1] Sticky powerdown status bit.
        uint32_t R1801C314_4_2_RSVD  : 3;         ///<BIT [4:2] Reserved.
        uint32_t OSLK_CL0_CR0        : 1;         ///<BIT [5] OS Lock status bit:
        uint32_t R1801C314_31_6_RSVD :26;         ///<BIT [31:6] Reserved.
    } b;
} PdStatRegisterCl0Cr0_t;

///  @brief 0x1801C480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C480_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C480_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_t;

///  @brief 0x1801C488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C488_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C488_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9428_t;

///  @brief 0x1801C490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C490_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C490_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9429_t;

///  @brief 0x1801C498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C498_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C498_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9430_t;

///  @brief 0x1801C4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C4A0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C4A0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9431_t;

///  @brief 0x1801C4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C4A8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C4A8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9432_t;

///  @brief 0x1801C4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C4B0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C4B0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9433_t;

///  @brief 0x1801C4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR0         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR0  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR0      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801C4B8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR0    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR0   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR0    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR0     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR0    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR0         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801C4B8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9434_t;

///  @brief 0x1801C680 : Context ID Comparator Control Register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMC0_CL0_CR0 : 8;         ///<BIT [7:0] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==0.
        uint32_t COMP1_CL0_CR0 : 8;         ///<BIT [15:8] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==1.
        uint32_t COMP2_CL0_CR0 : 8;         ///<BIT [23:16] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==2.
        uint32_t COMP3_CL0_CR0 : 8;         ///<BIT [31:24] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==3.
    } b;
} ContextIdComparatCtrlRegister0Cl0Cr0_t;

///  @brief 0x1801CF00 : Integration Mode Control register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR0         : 1;         ///<BIT [0] Integration mode enable bit:
        uint32_t R1801CF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} IntegratModeCtrlRegisterCl0Cr0_t;

///  @brief 0x1801CFA0 : Claim Tag Set register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_CL0_CR0 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR0 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagSetRegisterCl0Cr0_t;

///  @brief 0x1801CFA4 : Claim Tag Clear register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLR_CL0_CR0 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR0 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagClrRegisterCl0Cr0_t;

///  @brief 0x1801CFA8 : Device Affinity register 0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR0         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR0         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR0         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t R1801CFA8_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DeviceAffinityRegister0Cl0Cr0_t;

///  @brief 0x1801CFAC : Device Affinity register 1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR0        : 8;         ///<BIT [7:0] in a 64-bit architecture
        uint32_t R1801CFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceAffinityRegister1Cl0Cr0_t;

///  @brief 0x1801CFB4 : Software Lock Status Register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR0         : 1;         ///<BIT [0] For a read access from the memory-mapped interface, this bit indicates if the trace unit
        uint32_t SLK_CL0_CR0         : 1;         ///<BIT [1] When TRCLSR.SLI ==1, this bit returns the Software Lock status:
        uint32_t TT_CL0_CR0          : 1;         ///<BIT [2] Indicates that the TRCLAR is a 32-bit register:
        uint32_t R1801CFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} SwLockStatRegisterCl0Cr0_t;

///  @brief 0x1801CFB8 : Authentication Status register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR0         : 2;         ///<BIT [1:0] Indicates whether the trace unit supports Non-secure invasive debug:
        uint32_t NSNID_CL0_CR0        : 2;         ///<BIT [3:2] These bits indicate whether the system enables the trace unit to support Non-secure
        uint32_t SID_CL0_CR0          : 2;         ///<BIT [5:4] Indicates whether the trace unit supports Secure invasive debug:
        uint32_t SNID_CL0_CR0         : 2;         ///<BIT [7:6] Indicates whether the system enables the trace unit to support Secure non-invasive debug:
        uint32_t HID_CL0_CR0          : 2;         ///<BIT [9:8] These bits indicate whether an invasive debug enable for EL2 is implemented, and whether
        uint32_t HNID_CL0_CR0         : 2;         ///<BIT [11:10] These bits indicate whether a non-invasive debug enable for EL2 is implemented, and
        uint32_t R1801CFB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} AuthentiStatRegisterCl0Cr0_t;

///  @brief 0x1801CFBC : Device Architecture register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR0    :16;         ///<BIT [15:0] Architecture ID.
        uint32_t REVISION_CL0_CR0  : 4;         ///<BIT [19:16] Identifies the revision number of the trace unit architecture.
        uint32_t PRESENT_CL0_CR0   : 1;         ///<BIT [20] Indicates the presence of this register.
        uint32_t ARCHITECT_CL0_CR0 :11;         ///<BIT [31:21] Defines the architect of the component.
    } b;
} DeviceArchitecRegisterCl0Cr0_t;

///  @brief 0x1801CFCC : Device Type register (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR0       : 4;         ///<BIT [3:0] Returns 0x3, to indicate that the trace unit is a trace source.
        uint32_t SUB_CL0_CR0         : 4;         ///<BIT [7:4] Returns 0x1, to indicate that the trace unit generates PE trace.
        uint32_t R1801CFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceTypeRegisterCl0Cr0_t;

///  @brief 0x1801CFD0 : TRCPIDR4 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR0       : 4;         ///<BIT [3:0] The implementation defined JEP106 continuation code.
        uint32_t SIZE_CL0_CR0        : 4;         ///<BIT [7:4] res0.
        uint32_t R1801CFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr4Cl0Cr0_t;

///  @brief 0x1801CFE0 : TRCPIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR0      : 8;         ///<BIT [7:0] Bits[7:0] of the implementation defined part number.
        uint32_t R1801CFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr0Cl0Cr0_t;

///  @brief 0x1801CFE4 : TRCPIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR0      : 4;         ///<BIT [3:0] Bits[11:8] of the implementation defined part number.
        uint32_t DES_0_CL0_CR0       : 4;         ///<BIT [7:4] Bits[3:0] of the implementation defined JEP106 identification code.
        uint32_t R1801CFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr1Cl0Cr0_t;

///  @brief 0x1801CFE8 : TRCPIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR0       : 3;         ///<BIT [2:0] Bits[6:4] of the implementation defined JEP106 identification code.
        uint32_t JEDEC_CL0_CR0       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR0    : 4;         ///<BIT [7:4] The implementation defined revision number for the trace unit implementation.
        uint32_t R1801CFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr2Cl0Cr0_t;

///  @brief 0x1801CFEC : TRCPIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR0        : 4;         ///<BIT [3:0] An implementation defined value that indicates an endorsed modification to the implementation.
        uint32_t REVAND_CL0_CR0      : 4;         ///<BIT [7:4] The implementation defined manufacturing revision number for the implementation.
        uint32_t R1801CFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr3Cl0Cr0_t;

///  @brief 0x1801CFF0 : TRCCIDR0 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR0     : 8;         ///<BIT [7:0] Returns 0x0D.
        uint32_t R1801CFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr0Cl0Cr0_t;

///  @brief 0x1801CFF4 : TRCCIDR1 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR0     : 4;         ///<BIT [3:0] Returns 0x0.
        uint32_t CLASS_CL0_CR0       : 4;         ///<BIT [7:4] Returns 0x9, to indicate that the trace unit is a debug component, with CoreSight architecture compliant management registers.
        uint32_t R1801CFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr1Cl0Cr0_t;

///  @brief 0x1801CFF8 : TRCCIDR2 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR0     : 8;         ///<BIT [7:0] Returns 0x05.
        uint32_t R1801CFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr2Cl0Cr0_t;

///  @brief 0x1801CFFC : TRCCIDR3 (CL0 CR0)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR0     : 8;         ///<BIT [7:0] Returns 0xB1.
        uint32_t R1801CFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr3Cl0Cr0_t;

///  @brief 0x1801D004 : Programming Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR1          : 1;         ///<BIT [0] Trace unit enable bit:
        uint32_t R1801D004_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} ProgrammCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D00C : Trace Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IDLE_CL0_CR1        : 1;         ///<BIT [0] Idle status bit:
        uint32_t PMSTABLE_CL0_CR1    : 1;         ///<BIT [1] Programmers' model stable bit:
        uint32_t R1801D00C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} TraceStatRegisterCl0Cr1_t;

///  @brief 0x1801D010 : Trace Configuration Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801D010_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR1       : 2;         ///<BIT [2:1] Instruction P0 field.
        uint32_t BB_CL0_CR1           : 1;         ///<BIT [3] Branch broadcast mode bit:
        uint32_t CCI_CL0_CR1          : 1;         ///<BIT [4] Cycle counting instruction trace bit:
        uint32_t R1801D010_5_RSVD     : 1;         ///<BIT [5] Reserved.
        uint32_t CID_CL0_CR1          : 1;         ///<BIT [6] Context ID tracing bit:
        uint32_t VMID_CL0_CR1         : 1;         ///<BIT [7] Virtual context identifier tracing bit:
        uint32_t COND_CL0_CR1         : 3;         ///<BIT [10:8] Conditional instruction tracing bit.
        uint32_t TS_CL0_CR1           : 1;         ///<BIT [11] Global timestamp tracing bit:
        uint32_t RS_CL0_CR1           : 1;         ///<BIT [12] Return stack enable bit:
        uint32_t QE_CL0_CR1           : 2;         ///<BIT [14:13] Q element enable field:
        uint32_t VMIDOPT_CL0_CR1      : 1;         ///<BIT [15] Control bit to configure the Virtual context identifier value used by the trace unit, both for
        uint32_t DA_CL0_CR1           : 1;         ///<BIT [16] Data address tracing bit:
        uint32_t DV_CL0_CR1           : 1;         ///<BIT [17] Data value tracing bit:
        uint32_t R1801D010_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} TraceCfgRegisterCl0Cr1_t;

///  @brief 0x1801D020 : Event Control 0 Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT0_CL0_CR1 : 8;         ///<BIT [7:0] Always supported.
        uint32_t EVENT1_CL0_CR1 : 8;         ///<BIT [15:8] Only supported if TRCIDR0.NUMEVENT==0b11, 0b10, or 0b01.
        uint32_t EVENT2_CL0_CR1 : 8;         ///<BIT [23:16] Only supported if TRCIDR0.NUMEVENT==0b11 or 0b10.
        uint32_t EVENT3_CL0_CR1 : 8;         ///<BIT [31:24] Only supported if TRCIDR0.NUMEVENT==0b11.
    } b;
} EvtCtrl0RegisterCl0Cr1_t;

///  @brief 0x1801D024 : Event Control 1 Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INSTEN_CL0_CR1       : 4;         ///<BIT [3:0] Instruction event enable field.
        uint32_t DATAEN_CL0_CR1       : 1;         ///<BIT [4] Data event enable bit.
        uint32_t R1801D024_10_5_RSVD  : 6;         ///<BIT [10:5] Reserved.
        uint32_t ATB_CL0_CR1          : 1;         ///<BIT [11] AMBA Trace Bus (ATB) trigger enable bit:
        uint32_t LPOVERRIDE_CL0_CR1   : 1;         ///<BIT [12] Low-power state behavior override bit.
        uint32_t R1801D024_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} EvtCtrl1RegisterCl0Cr1_t;

///  @brief 0x1801D02C : Stall Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LEVEL_CL0_CR1        : 4;         ///<BIT [3:0] Threshold level field.
        uint32_t R1801D02C_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t ISTALL_CL0_CR1       : 1;         ///<BIT [8] Instruction stall bit.
        uint32_t DSTALL_CL0_CR1       : 1;         ///<BIT [9] Data stall bit.
        uint32_t INSTPRIORITY_CL0_CR1 : 1;         ///<BIT [10] Prioritize instruction trace bit.
        uint32_t DATADISCARD_CL0_CR1  : 2;         ///<BIT [12:11] Data discard field.
        uint32_t NOOVERFLOW_CL0_CR1   : 1;         ///<BIT [13] Trace overflow prevention bit:
        uint32_t R1801D02C_31_14_RSVD :18;         ///<BIT [31:14] Reserved.
    } b;
} StallCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D030 : Global Timestamp Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR1       : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801D030_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} GlobalTsCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D034 : Synchronization Period Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERIOD_CL0_CR1      : 5;         ///<BIT [4:0] Controls how many bytes of trace, the sum of instruction and data, that a trace unit can
        uint32_t R1801D034_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} SyncPeriodRegisterCl0Cr1_t;

///  @brief 0x1801D038 : Cycle Count Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD_CL0_CR1    :12;         ///<BIT [11:0] Sets the threshold value for instruction trace cycle counting.
        uint32_t R1801D038_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} CycleCntCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D03C : Branch Broadcast Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANGE_CL0_CR1       : 8;         ///<BIT [7:0] Address range field.
        uint32_t MODE_CL0_CR1        : 1;         ///<BIT [8] Mode bit:
        uint32_t R1801D03C_31_9_RSVD :23;         ///<BIT [31:9] Reserved.
    } b;
} BranchBroadcasCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D040 : Trace ID Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRACEID_CL0_CR1     : 7;         ///<BIT [6:0] Trace ID field.
        uint32_t R1801D040_31_7_RSVD :25;         ///<BIT [31:7] Reserved.
    } b;
} TraceIdRegisterCl0Cr1_t;

///  @brief 0x1801D080 : ViewInst Main Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR1        : 8;         ///<BIT [7:0] An event selector.
        uint32_t R1801D080_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t SSSTATUS_CL0_CR1     : 1;         ///<BIT [9] When TRCIDR4.NUMACPAIRS > 0 or TRCIDR4.NUMPC > 0, this bit returns the status
        uint32_t TRCRESET_CL0_CR1     : 1;         ///<BIT [10] Controls whether a trace unit must trace a Reset exception:
        uint32_t TRCERR_CL0_CR1       : 1;         ///<BIT [11] When TRCIDR3.TRCERR==1, this bit controls whether a trace unit must trace a system
        uint32_t R1801D080_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t EXLEVEL_EXS_CL0_CR1  : 4;         ///<BIT [19:16] In Secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [23:20] In Non-secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t R1801D080_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstMainCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D084 : ViewInst Include-Exclude Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCLUDE_CL0_CR1      : 4;         ///<BIT [3:0] Include range field.
        uint32_t R1801D084_15_4_RSVD  :12;         ///<BIT [15:4] Reserved.
        uint32_t EXCLUDE_CL0_CR1      : 4;         ///<BIT [19:16] Exclude range field.
        uint32_t R1801D084_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} ViewinstIncludeExcludeCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D088 : ViewInst Start-Stop Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START_CL0_CR1        : 8;         ///<BIT [7:0] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of starting trace.
        uint32_t R1801D088_15_8_RSVD  : 8;         ///<BIT [15:8] Reserved.
        uint32_t STOP_CL0_CR1         : 8;         ///<BIT [23:16] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of stopping trace.
        uint32_t R1801D088_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstStartStopCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR1            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR1            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801D100_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9470_t;

///  @brief 0x1801D104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR1            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR1            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801D104_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9471_t;

///  @brief 0x1801D108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR1            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR1            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801D108_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9472_t;

///  @brief 0x1801D118 : Sequencer Reset Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_CL0_CR1         : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801D118_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} SeqRstCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D11C : Sequencer State Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATE_CL0_CR1       : 2;         ///<BIT [1:0] Sets or returns the state of the sequencer:
        uint32_t R1801D11C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} SeqStateRegisterCl0Cr1_t;

///  @brief 0x1801D140 : Counter Reload Value Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR1        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801D140_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9475_t;

///  @brief 0x1801D144 : Counter Reload Value Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR1        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801D144_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9476_t;

///  @brief 0x1801D150 : Counter Control Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR1     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR1     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR1      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR1     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801D150_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr1_t;

///  @brief 0x1801D154 : Counter Control Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR1     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR1     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR1      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR1     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801D154_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr1_9478_t;

///  @brief 0x1801D160 : Counter Value Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR1        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801D160_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr1_t;

///  @brief 0x1801D164 : Counter Value Registers, n=0-3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR1        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801D164_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr1_9480_t;

///  @brief 0x1801D1C0 : ID Register 11 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUPPORT_CL0_CR1     : 4;         ///<BIT [3:0] Set to 0.
        uint32_t R1801D1C0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} IdRegister11Cl0Cr1_9487_t;

///  @brief 0x1801D1E0 : ID Register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801D1E0_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR1       : 2;         ///<BIT [2:1] P0 tracing support field.
        uint32_t TRCDATA_CL0_CR1      : 2;         ///<BIT [4:3] Conditional tracing field.
        uint32_t TRCBB_CL0_CR1        : 1;         ///<BIT [5] Branch broadcast tracing support bit.
        uint32_t TRCCOND_CL0_CR1      : 1;         ///<BIT [6] Conditional instruction tracing support bit.
        uint32_t TRCCCI_CL0_CR1       : 1;         ///<BIT [7] Cycle counting instruction bit.
        uint32_t R1801D1E0_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t RETSTACK_CL0_CR1     : 1;         ///<BIT [9] Return stack bit.
        uint32_t NUMEVENT_CL0_CR1     : 2;         ///<BIT [11:10] Number of events field.
        uint32_t CONDTYPE_CL0_CR1     : 2;         ///<BIT [13:12] Conditional tracing field.
        uint32_t QFILT_CL0_CR1        : 1;         ///<BIT [14] When QSUPP > 0b00 this is the Q element filtering support field.
        uint32_t QSUPP_CL0_CR1        : 2;         ///<BIT [16:15] Q element support field.
        uint32_t TRCEXDATA_CL0_CR1    : 1;         ///<BIT [17] Indicates support for the tracing of data transfers for exceptions and exception returns on
        uint32_t R1801D1E0_23_18_RSVD : 6;         ///<BIT [23:18] Reserved.
        uint32_t TSSIZE_CL0_CR1       : 5;         ///<BIT [28:24] Global timestamp size field.
        uint32_t COMMOPT_CL0_CR1      : 1;         ///<BIT [29] Commit mode field.
        uint32_t R1801D1E0_31_30_RSVD : 2;         ///<BIT [31:30] Reserved.
    } b;
} IdRegister0Cl0Cr1_t;

///  @brief 0x1801D1E4 : ID Register 1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_CL0_CR1     : 4;         ///<BIT [3:0] Returns an IMPLEMENTATION DEFINED value that identifies the revision of:
        uint32_t TRCARCHMIN_CL0_CR1   : 4;         ///<BIT [7:4] Identifies the minor version number of the trace unit architecture.
        uint32_t TRCARCHMAJ_CL0_CR1   : 4;         ///<BIT [11:8] Indicates the major version number of the trace unit architecture.
        uint32_t R1801D1E4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t R1801D1E4_23_16_RSVD : 8;         ///<BIT [23:16] Reserved.
        uint32_t DESIGNER_CL0_CR1     : 8;         ///<BIT [31:24] Indicates which company designed the trace unit.
    } b;
} IdRegister1Cl0Cr1_t;

///  @brief 0x1801D1E8 : ID Register 2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IASIZE_CL0_CR1   : 5;         ///<BIT [4:0] Indicates the instruction address size.
        uint32_t CIDSIZE_CL0_CR1  : 5;         ///<BIT [9:5] Indicates the Context ID size.
        uint32_t VMIDSIZE_CL0_CR1 : 5;         ///<BIT [14:10] Indicates the trace unit Virtual context identifier size.
        uint32_t DASIZE_CL0_CR1   : 5;         ///<BIT [19:15] Indicates the data address size in bytes.
        uint32_t DVSIZE_CL0_CR1   : 5;         ///<BIT [24:20] Indicates the data value size in bytes.
        uint32_t CCSIZE_CL0_CR1   : 4;         ///<BIT [28:25] Indicates the size of the cycle counter in bits minus 12.
        uint32_t VMIDOPT_CL0_CR1  : 3;         ///<BIT [31:29] Indicates the options for observing the Virtual context identifier in the PE:
    } b;
} IdRegister2Cl0Cr1_t;

///  @brief 0x1801D1EC : ID Register 3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCITMIN_CL0_CR1      :12;         ///<BIT [11:0] Indicates the minimum value that can be programmed in TRCCCCTLR.THRESHOLD.
        uint32_t NUMPROCLO_CL0_CR1    : 2;         ///<BIT [13:12] bits[13:12], and bits [30:28]
        uint32_t R1801D1EC_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t S_CL0_CR1            : 4;         ///<BIT [19:16] In Secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t NS_CL0_CR1           : 4;         ///<BIT [23:20] In Non-secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t TRCERR_CL0_CR1       : 1;         ///<BIT [24] Indicates if TRCVICTLR.TRCERR is supported:
        uint32_t SYNCPR_CL0_CR1       : 1;         ///<BIT [25] Indicates if an implementation has a fixed synchronization period:
        uint32_t STALLCTL_CL0_CR1     : 1;         ///<BIT [26] Indicates if TRCSTALLCTLR is supported:
        uint32_t SYSSTALL_CL0_CR1     : 1;         ///<BIT [27] Indicates if the implementation can support stall control:
        uint32_t NUMPROCHI_CL0_CR1    : 3;         ///<BIT [30:28] bits[30:28], and bits [13:12]
        uint32_t NOOVERFLOW_CL0_CR1   : 1;         ///<BIT [31] Indicates if TRCSTALLCTLR.NOOVERFLOW is supported:
    } b;
} IdRegister3Cl0Cr1_t;

///  @brief 0x1801D1F0 : ID Register 4 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMACPAIRS_CL0_CR1  : 4;         ///<BIT [3:0] Indicates the number of address comparator pairs that are available for tracing.
        uint32_t NUMDVC_CL0_CR1      : 4;         ///<BIT [7:4] Indicates the number of data value comparators that are available for tracing.
        uint32_t SUPPDAC_CL0_CR1     : 1;         ///<BIT [8] Indicates if the implementation can support data address comparisons:
        uint32_t R1801D1F0_11_9_RSVD : 3;         ///<BIT [11:9] Reserved.
        uint32_t NUMPC_CL0_CR1       : 4;         ///<BIT [15:12] Indicates the number of PE comparator inputs that are available for tracing.
        uint32_t NUMRSPAIR_CL0_CR1   : 4;         ///<BIT [19:16] Indicates the number of resource selection pairs that are available for tracing.
        uint32_t NUMSSCC_CL0_CR1     : 4;         ///<BIT [23:20] Indicates the number of single-shot comparator controls that are available for tracing.
        uint32_t NUMCIDC_CL0_CR1     : 4;         ///<BIT [27:24] Indicates the number of Context ID comparators that are available for tracing.
        uint32_t NUMVMIDC_CL0_CR1    : 4;         ///<BIT [31:28] Indicates the number of Virtual context identifier comparators that are available for tracing.
    } b;
} IdRegister4Cl0Cr1_t;

///  @brief 0x1801D1F4 : ID Register 5 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMEXTIN_CL0_CR1     : 9;         ///<BIT [8:0] Indicates how many external inputs are implemented.
        uint32_t NUMEXTINSEL_CL0_CR1  : 3;         ///<BIT [11:9] Indicates how many external input select resources are implemented.
        uint32_t R1801D1F4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t TRACEIDSIZE_CL0_CR1  : 6;         ///<BIT [21:16] Indicates the trace ID width.
        uint32_t ATBTRIG_CL0_CR1      : 1;         ///<BIT [22] Indicates if the implementation can support ATB triggers:
        uint32_t LPOVERRIDE_CL0_CR1   : 1;         ///<BIT [23] Indicates if the implementation can support low-power state override:
        uint32_t R1801D1F4_24_RSVD    : 1;         ///<BIT [24] Reserved.
        uint32_t NUMSEQSTATE_CL0_CR1  : 3;         ///<BIT [27:25] Indicates the number of sequencer states that are implemented.
        uint32_t NUMCNTR_CL0_CR1      : 3;         ///<BIT [30:28] Indicates the number of counters that are available for tracing.
        uint32_t REDFUNCNTR_CL0_CR1   : 1;         ///<BIT [31] Indicates if the reduced function counter is implemented:
    } b;
} IdRegister5Cl0Cr1_t;

///  @brief 0x1801D208 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D208_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9494_t;

///  @brief 0x1801D20C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D20C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9495_t;

///  @brief 0x1801D210 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D210_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9496_t;

///  @brief 0x1801D214 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D214_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9497_t;

///  @brief 0x1801D218 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D218_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9498_t;

///  @brief 0x1801D21C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D21C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9499_t;

///  @brief 0x1801D220 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D220_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9500_t;

///  @brief 0x1801D224 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D224_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9501_t;

///  @brief 0x1801D228 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D228_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9502_t;

///  @brief 0x1801D22C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D22C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9503_t;

///  @brief 0x1801D230 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D230_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9504_t;

///  @brief 0x1801D234 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D234_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9505_t;

///  @brief 0x1801D238 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D238_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9506_t;

///  @brief 0x1801D23C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR1       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR1        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR1          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR1      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801D23C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9507_t;

///  @brief 0x1801D280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR1          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR1          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR1          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801D280_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9508_t;

///  @brief 0x1801D284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR1          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR1          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR1          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801D284_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9509_t;

///  @brief 0x1801D2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR1        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR1          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR1          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR1          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801D2A0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR1      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9510_t;

///  @brief 0x1801D2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR1        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR1          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR1          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR1          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801D2A4_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR1      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9511_t;

///  @brief 0x1801D300 : OS Lock Access Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLK_CL0_CR1        : 1;         ///<BIT [0] OS Lock control bit:
        uint32_t R1801D300_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} OsLockAccessRegisterCl0Cr1_t;

///  @brief 0x1801D304 : OS Lock Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLM0_CL0_CR1       : 1;         ///<BIT [0] OS Lock model field.
        uint32_t OSLK_CL0_CR1        : 1;         ///<BIT [1] OS Lock status bit:
        uint32_t TT_CL0_CR1          : 1;         ///<BIT [2] This bit is RAZ, which indicates that software must perform a 32-bit write to update the
        uint32_t OSLM3_CL0_CR1       : 1;         ///<BIT [3] OS Lock model field.
        uint32_t R1801D304_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} OsLockStatRegisterCl0Cr1_t;

///  @brief 0x1801D310 : PowerDown Control Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801D310_2_0_RSVD  : 3;         ///<BIT [2:0] Reserved.
        uint32_t PU_CL0_CR1          : 1;         ///<BIT [3] Powerup request bit:
        uint32_t R1801D310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} PdCtrlRegisterCl0Cr1_t;

///  @brief 0x1801D314 : PowerDown Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWER_CL0_CR1       : 1;         ///<BIT [0] Power status bit:
        uint32_t STICKYPD_CL0_CR1    : 1;         ///<BIT [1] Sticky powerdown status bit.
        uint32_t R1801D314_4_2_RSVD  : 3;         ///<BIT [4:2] Reserved.
        uint32_t OSLK_CL0_CR1        : 1;         ///<BIT [5] OS Lock status bit:
        uint32_t R1801D314_31_6_RSVD :26;         ///<BIT [31:6] Reserved.
    } b;
} PdStatRegisterCl0Cr1_t;

///  @brief 0x1801D480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D480_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D480_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9517_t;

///  @brief 0x1801D488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D488_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D488_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9518_t;

///  @brief 0x1801D490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D490_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D490_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9519_t;

///  @brief 0x1801D498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D498_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D498_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9520_t;

///  @brief 0x1801D4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D4A0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D4A0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9521_t;

///  @brief 0x1801D4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D4A8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D4A8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9522_t;

///  @brief 0x1801D4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D4B0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D4B0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9523_t;

///  @brief 0x1801D4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR1         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR1  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR1      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801D4B8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR1    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR1   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR1    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR1     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR1    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR1         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801D4B8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9524_t;

///  @brief 0x1801D680 : Context ID Comparator Control Register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMC0_CL0_CR1 : 8;         ///<BIT [7:0] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==0.
        uint32_t COMP1_CL0_CR1 : 8;         ///<BIT [15:8] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==1.
        uint32_t COMP2_CL0_CR1 : 8;         ///<BIT [23:16] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==2.
        uint32_t COMP3_CL0_CR1 : 8;         ///<BIT [31:24] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==3.
    } b;
} ContextIdComparatCtrlRegister0Cl0Cr1_t;

///  @brief 0x1801DF00 : Integration Mode Control register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR1         : 1;         ///<BIT [0] Integration mode enable bit:
        uint32_t R1801DF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} IntegratModeCtrlRegisterCl0Cr1_t;

///  @brief 0x1801DFA0 : Claim Tag Set register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_CL0_CR1 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR1 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagSetRegisterCl0Cr1_t;

///  @brief 0x1801DFA4 : Claim Tag Clear register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLR_CL0_CR1 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR1 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagClrRegisterCl0Cr1_t;

///  @brief 0x1801DFA8 : Device Affinity register 0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR1         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR1         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR1         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t R1801DFA8_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DeviceAffinityRegister0Cl0Cr1_t;

///  @brief 0x1801DFAC : Device Affinity register 1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR1        : 8;         ///<BIT [7:0] in a 64-bit architecture
        uint32_t R1801DFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceAffinityRegister1Cl0Cr1_t;

///  @brief 0x1801DFB4 : Software Lock Status Register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR1         : 1;         ///<BIT [0] For a read access from the memory-mapped interface, this bit indicates if the trace unit
        uint32_t SLK_CL0_CR1         : 1;         ///<BIT [1] When TRCLSR.SLI ==1, this bit returns the Software Lock status:
        uint32_t TT_CL0_CR1          : 1;         ///<BIT [2] Indicates that the TRCLAR is a 32-bit register:
        uint32_t R1801DFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} SwLockStatRegisterCl0Cr1_t;

///  @brief 0x1801DFB8 : Authentication Status register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR1         : 2;         ///<BIT [1:0] Indicates whether the trace unit supports Non-secure invasive debug:
        uint32_t NSNID_CL0_CR1        : 2;         ///<BIT [3:2] These bits indicate whether the system enables the trace unit to support Non-secure
        uint32_t SID_CL0_CR1          : 2;         ///<BIT [5:4] Indicates whether the trace unit supports Secure invasive debug:
        uint32_t SNID_CL0_CR1         : 2;         ///<BIT [7:6] Indicates whether the system enables the trace unit to support Secure non-invasive debug:
        uint32_t HID_CL0_CR1          : 2;         ///<BIT [9:8] These bits indicate whether an invasive debug enable for EL2 is implemented, and whether
        uint32_t HNID_CL0_CR1         : 2;         ///<BIT [11:10] These bits indicate whether a non-invasive debug enable for EL2 is implemented, and
        uint32_t R1801DFB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} AuthentiStatRegisterCl0Cr1_t;

///  @brief 0x1801DFBC : Device Architecture register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR1    :16;         ///<BIT [15:0] Architecture ID.
        uint32_t REVISION_CL0_CR1  : 4;         ///<BIT [19:16] Identifies the revision number of the trace unit architecture.
        uint32_t PRESENT_CL0_CR1   : 1;         ///<BIT [20] Indicates the presence of this register.
        uint32_t ARCHITECT_CL0_CR1 :11;         ///<BIT [31:21] Defines the architect of the component.
    } b;
} DeviceArchitecRegisterCl0Cr1_t;

///  @brief 0x1801DFCC : Device Type register (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR1       : 4;         ///<BIT [3:0] Returns 0x3, to indicate that the trace unit is a trace source.
        uint32_t SUB_CL0_CR1         : 4;         ///<BIT [7:4] Returns 0x1, to indicate that the trace unit generates PE trace.
        uint32_t R1801DFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceTypeRegisterCl0Cr1_t;

///  @brief 0x1801DFD0 : TRCPIDR4 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR1       : 4;         ///<BIT [3:0] The implementation defined JEP106 continuation code.
        uint32_t SIZE_CL0_CR1        : 4;         ///<BIT [7:4] res0.
        uint32_t R1801DFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr4Cl0Cr1_t;

///  @brief 0x1801DFE0 : TRCPIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR1      : 8;         ///<BIT [7:0] Bits[7:0] of the implementation defined part number.
        uint32_t R1801DFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr0Cl0Cr1_t;

///  @brief 0x1801DFE4 : TRCPIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR1      : 4;         ///<BIT [3:0] Bits[11:8] of the implementation defined part number.
        uint32_t DES_0_CL0_CR1       : 4;         ///<BIT [7:4] Bits[3:0] of the implementation defined JEP106 identification code.
        uint32_t R1801DFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr1Cl0Cr1_t;

///  @brief 0x1801DFE8 : TRCPIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR1       : 3;         ///<BIT [2:0] Bits[6:4] of the implementation defined JEP106 identification code.
        uint32_t JEDEC_CL0_CR1       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR1    : 4;         ///<BIT [7:4] The implementation defined revision number for the trace unit implementation.
        uint32_t R1801DFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr2Cl0Cr1_t;

///  @brief 0x1801DFEC : TRCPIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR1        : 4;         ///<BIT [3:0] An implementation defined value that indicates an endorsed modification to the implementation.
        uint32_t REVAND_CL0_CR1      : 4;         ///<BIT [7:4] The implementation defined manufacturing revision number for the implementation.
        uint32_t R1801DFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr3Cl0Cr1_t;

///  @brief 0x1801DFF0 : TRCCIDR0 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR1     : 8;         ///<BIT [7:0] Returns 0x0D.
        uint32_t R1801DFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr0Cl0Cr1_t;

///  @brief 0x1801DFF4 : TRCCIDR1 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR1     : 4;         ///<BIT [3:0] Returns 0x0.
        uint32_t CLASS_CL0_CR1       : 4;         ///<BIT [7:4] Returns 0x9, to indicate that the trace unit is a debug component, with CoreSight architecture compliant management registers.
        uint32_t R1801DFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr1Cl0Cr1_t;

///  @brief 0x1801DFF8 : TRCCIDR2 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR1     : 8;         ///<BIT [7:0] Returns 0x05.
        uint32_t R1801DFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr2Cl0Cr1_t;

///  @brief 0x1801DFFC : TRCCIDR3 (CL0 CR1)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR1     : 8;         ///<BIT [7:0] Returns 0xB1.
        uint32_t R1801DFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr3Cl0Cr1_t;

///  @brief 0x1801E004 : Programming Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR2          : 1;         ///<BIT [0] Trace unit enable bit:
        uint32_t R1801E004_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} ProgrammCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E00C : Trace Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IDLE_CL0_CR2        : 1;         ///<BIT [0] Idle status bit:
        uint32_t PMSTABLE_CL0_CR2    : 1;         ///<BIT [1] Programmers' model stable bit:
        uint32_t R1801E00C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} TraceStatRegisterCl0Cr2_t;

///  @brief 0x1801E010 : Trace Configuration Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801E010_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR2       : 2;         ///<BIT [2:1] Instruction P0 field.
        uint32_t BB_CL0_CR2           : 1;         ///<BIT [3] Branch broadcast mode bit:
        uint32_t CCI_CL0_CR2          : 1;         ///<BIT [4] Cycle counting instruction trace bit:
        uint32_t R1801E010_5_RSVD     : 1;         ///<BIT [5] Reserved.
        uint32_t CID_CL0_CR2          : 1;         ///<BIT [6] Context ID tracing bit:
        uint32_t VMID_CL0_CR2         : 1;         ///<BIT [7] Virtual context identifier tracing bit:
        uint32_t COND_CL0_CR2         : 3;         ///<BIT [10:8] Conditional instruction tracing bit.
        uint32_t TS_CL0_CR2           : 1;         ///<BIT [11] Global timestamp tracing bit:
        uint32_t RS_CL0_CR2           : 1;         ///<BIT [12] Return stack enable bit:
        uint32_t QE_CL0_CR2           : 2;         ///<BIT [14:13] Q element enable field:
        uint32_t VMIDOPT_CL0_CR2      : 1;         ///<BIT [15] Control bit to configure the Virtual context identifier value used by the trace unit, both for
        uint32_t DA_CL0_CR2           : 1;         ///<BIT [16] Data address tracing bit:
        uint32_t DV_CL0_CR2           : 1;         ///<BIT [17] Data value tracing bit:
        uint32_t R1801E010_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} TraceCfgRegisterCl0Cr2_t;

///  @brief 0x1801E020 : Event Control 0 Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT0_CL0_CR2 : 8;         ///<BIT [7:0] Always supported.
        uint32_t EVENT1_CL0_CR2 : 8;         ///<BIT [15:8] Only supported if TRCIDR0.NUMEVENT==0b11, 0b10, or 0b01.
        uint32_t EVENT2_CL0_CR2 : 8;         ///<BIT [23:16] Only supported if TRCIDR0.NUMEVENT==0b11 or 0b10.
        uint32_t EVENT3_CL0_CR2 : 8;         ///<BIT [31:24] Only supported if TRCIDR0.NUMEVENT==0b11.
    } b;
} EvtCtrl0RegisterCl0Cr2_t;

///  @brief 0x1801E024 : Event Control 1 Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INSTEN_CL0_CR2       : 4;         ///<BIT [3:0] Instruction event enable field.
        uint32_t DATAEN_CL0_CR2       : 1;         ///<BIT [4] Data event enable bit.
        uint32_t R1801E024_10_5_RSVD  : 6;         ///<BIT [10:5] Reserved.
        uint32_t ATB_CL0_CR2          : 1;         ///<BIT [11] AMBA Trace Bus (ATB) trigger enable bit:
        uint32_t LPOVERRIDE_CL0_CR2   : 1;         ///<BIT [12] Low-power state behavior override bit.
        uint32_t R1801E024_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} EvtCtrl1RegisterCl0Cr2_t;

///  @brief 0x1801E02C : Stall Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LEVEL_CL0_CR2        : 4;         ///<BIT [3:0] Threshold level field.
        uint32_t R1801E02C_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t ISTALL_CL0_CR2       : 1;         ///<BIT [8] Instruction stall bit.
        uint32_t DSTALL_CL0_CR2       : 1;         ///<BIT [9] Data stall bit.
        uint32_t INSTPRIORITY_CL0_CR2 : 1;         ///<BIT [10] Prioritize instruction trace bit.
        uint32_t DATADISCARD_CL0_CR2  : 2;         ///<BIT [12:11] Data discard field.
        uint32_t NOOVERFLOW_CL0_CR2   : 1;         ///<BIT [13] Trace overflow prevention bit:
        uint32_t R1801E02C_31_14_RSVD :18;         ///<BIT [31:14] Reserved.
    } b;
} StallCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E030 : Global Timestamp Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR2       : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801E030_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} GlobalTsCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E034 : Synchronization Period Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERIOD_CL0_CR2      : 5;         ///<BIT [4:0] Controls how many bytes of trace, the sum of instruction and data, that a trace unit can
        uint32_t R1801E034_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} SyncPeriodRegisterCl0Cr2_t;

///  @brief 0x1801E038 : Cycle Count Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD_CL0_CR2    :12;         ///<BIT [11:0] Sets the threshold value for instruction trace cycle counting.
        uint32_t R1801E038_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} CycleCntCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E03C : Branch Broadcast Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANGE_CL0_CR2       : 8;         ///<BIT [7:0] Address range field.
        uint32_t MODE_CL0_CR2        : 1;         ///<BIT [8] Mode bit:
        uint32_t R1801E03C_31_9_RSVD :23;         ///<BIT [31:9] Reserved.
    } b;
} BranchBroadcasCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E040 : Trace ID Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRACEID_CL0_CR2     : 7;         ///<BIT [6:0] Trace ID field.
        uint32_t R1801E040_31_7_RSVD :25;         ///<BIT [31:7] Reserved.
    } b;
} TraceIdRegisterCl0Cr2_t;

///  @brief 0x1801E080 : ViewInst Main Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR2        : 8;         ///<BIT [7:0] An event selector.
        uint32_t R1801E080_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t SSSTATUS_CL0_CR2     : 1;         ///<BIT [9] When TRCIDR4.NUMACPAIRS > 0 or TRCIDR4.NUMPC > 0, this bit returns the status
        uint32_t TRCRESET_CL0_CR2     : 1;         ///<BIT [10] Controls whether a trace unit must trace a Reset exception:
        uint32_t TRCERR_CL0_CR2       : 1;         ///<BIT [11] When TRCIDR3.TRCERR==1, this bit controls whether a trace unit must trace a system
        uint32_t R1801E080_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t EXLEVEL_EXS_CL0_CR2  : 4;         ///<BIT [19:16] In Secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [23:20] In Non-secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t R1801E080_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstMainCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E084 : ViewInst Include-Exclude Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCLUDE_CL0_CR2      : 4;         ///<BIT [3:0] Include range field.
        uint32_t R1801E084_15_4_RSVD  :12;         ///<BIT [15:4] Reserved.
        uint32_t EXCLUDE_CL0_CR2      : 4;         ///<BIT [19:16] Exclude range field.
        uint32_t R1801E084_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} ViewinstIncludeExcludeCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E088 : ViewInst Start-Stop Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START_CL0_CR2        : 8;         ///<BIT [7:0] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of starting trace.
        uint32_t R1801E088_15_8_RSVD  : 8;         ///<BIT [15:8] Reserved.
        uint32_t STOP_CL0_CR2         : 8;         ///<BIT [23:16] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of stopping trace.
        uint32_t R1801E088_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstStartStopCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR2            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR2            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801E100_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9560_t;

///  @brief 0x1801E104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR2            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR2            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801E104_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9561_t;

///  @brief 0x1801E108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR2            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR2            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801E108_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9562_t;

///  @brief 0x1801E118 : Sequencer Reset Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_CL0_CR2         : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801E118_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} SeqRstCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E11C : Sequencer State Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATE_CL0_CR2       : 2;         ///<BIT [1:0] Sets or returns the state of the sequencer:
        uint32_t R1801E11C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} SeqStateRegisterCl0Cr2_t;

///  @brief 0x1801E140 : Counter Reload Value Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR2        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801E140_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9565_t;

///  @brief 0x1801E144 : Counter Reload Value Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR2        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801E144_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9566_t;

///  @brief 0x1801E150 : Counter Control Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR2     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR2     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR2      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR2     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801E150_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr2_t;

///  @brief 0x1801E154 : Counter Control Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR2     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR2     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR2      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR2     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801E154_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr2_9568_t;

///  @brief 0x1801E160 : Counter Value Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR2        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801E160_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr2_t;

///  @brief 0x1801E164 : Counter Value Registers, n=0-3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR2        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801E164_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr2_9570_t;

///  @brief 0x1801E1C0 : ID Register 11 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUPPORT_CL0_CR2     : 4;         ///<BIT [3:0] Set to 0.
        uint32_t R1801E1C0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} IdRegister11Cl0Cr2_9577_t;

///  @brief 0x1801E1E0 : ID Register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801E1E0_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR2       : 2;         ///<BIT [2:1] P0 tracing support field.
        uint32_t TRCDATA_CL0_CR2      : 2;         ///<BIT [4:3] Conditional tracing field.
        uint32_t TRCBB_CL0_CR2        : 1;         ///<BIT [5] Branch broadcast tracing support bit.
        uint32_t TRCCOND_CL0_CR2      : 1;         ///<BIT [6] Conditional instruction tracing support bit.
        uint32_t TRCCCI_CL0_CR2       : 1;         ///<BIT [7] Cycle counting instruction bit.
        uint32_t R1801E1E0_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t RETSTACK_CL0_CR2     : 1;         ///<BIT [9] Return stack bit.
        uint32_t NUMEVENT_CL0_CR2     : 2;         ///<BIT [11:10] Number of events field.
        uint32_t CONDTYPE_CL0_CR2     : 2;         ///<BIT [13:12] Conditional tracing field.
        uint32_t QFILT_CL0_CR2        : 1;         ///<BIT [14] When QSUPP > 0b00 this is the Q element filtering support field.
        uint32_t QSUPP_CL0_CR2        : 2;         ///<BIT [16:15] Q element support field.
        uint32_t TRCEXDATA_CL0_CR2    : 1;         ///<BIT [17] Indicates support for the tracing of data transfers for exceptions and exception returns on
        uint32_t R1801E1E0_23_18_RSVD : 6;         ///<BIT [23:18] Reserved.
        uint32_t TSSIZE_CL0_CR2       : 5;         ///<BIT [28:24] Global timestamp size field.
        uint32_t COMMOPT_CL0_CR2      : 1;         ///<BIT [29] Commit mode field.
        uint32_t R1801E1E0_31_30_RSVD : 2;         ///<BIT [31:30] Reserved.
    } b;
} IdRegister0Cl0Cr2_t;

///  @brief 0x1801E1E4 : ID Register 1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_CL0_CR2     : 4;         ///<BIT [3:0] Returns an IMPLEMENTATION DEFINED value that identifies the revision of:
        uint32_t TRCARCHMIN_CL0_CR2   : 4;         ///<BIT [7:4] Identifies the minor version number of the trace unit architecture.
        uint32_t TRCARCHMAJ_CL0_CR2   : 4;         ///<BIT [11:8] Indicates the major version number of the trace unit architecture.
        uint32_t R1801E1E4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t R1801E1E4_23_16_RSVD : 8;         ///<BIT [23:16] Reserved.
        uint32_t DESIGNER_CL0_CR2     : 8;         ///<BIT [31:24] Indicates which company designed the trace unit.
    } b;
} IdRegister1Cl0Cr2_t;

///  @brief 0x1801E1E8 : ID Register 2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IASIZE_CL0_CR2   : 5;         ///<BIT [4:0] Indicates the instruction address size.
        uint32_t CIDSIZE_CL0_CR2  : 5;         ///<BIT [9:5] Indicates the Context ID size.
        uint32_t VMIDSIZE_CL0_CR2 : 5;         ///<BIT [14:10] Indicates the trace unit Virtual context identifier size.
        uint32_t DASIZE_CL0_CR2   : 5;         ///<BIT [19:15] Indicates the data address size in bytes.
        uint32_t DVSIZE_CL0_CR2   : 5;         ///<BIT [24:20] Indicates the data value size in bytes.
        uint32_t CCSIZE_CL0_CR2   : 4;         ///<BIT [28:25] Indicates the size of the cycle counter in bits minus 12.
        uint32_t VMIDOPT_CL0_CR2  : 3;         ///<BIT [31:29] Indicates the options for observing the Virtual context identifier in the PE:
    } b;
} IdRegister2Cl0Cr2_t;

///  @brief 0x1801E1EC : ID Register 3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCITMIN_CL0_CR2      :12;         ///<BIT [11:0] Indicates the minimum value that can be programmed in TRCCCCTLR.THRESHOLD.
        uint32_t NUMPROCLO_CL0_CR2    : 2;         ///<BIT [13:12] bits[13:12], and bits [30:28]
        uint32_t R1801E1EC_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t S_CL0_CR2            : 4;         ///<BIT [19:16] In Secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t NS_CL0_CR2           : 4;         ///<BIT [23:20] In Non-secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t TRCERR_CL0_CR2       : 1;         ///<BIT [24] Indicates if TRCVICTLR.TRCERR is supported:
        uint32_t SYNCPR_CL0_CR2       : 1;         ///<BIT [25] Indicates if an implementation has a fixed synchronization period:
        uint32_t STALLCTL_CL0_CR2     : 1;         ///<BIT [26] Indicates if TRCSTALLCTLR is supported:
        uint32_t SYSSTALL_CL0_CR2     : 1;         ///<BIT [27] Indicates if the implementation can support stall control:
        uint32_t NUMPROCHI_CL0_CR2    : 3;         ///<BIT [30:28] bits[30:28], and bits [13:12]
        uint32_t NOOVERFLOW_CL0_CR2   : 1;         ///<BIT [31] Indicates if TRCSTALLCTLR.NOOVERFLOW is supported:
    } b;
} IdRegister3Cl0Cr2_t;

///  @brief 0x1801E1F0 : ID Register 4 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMACPAIRS_CL0_CR2  : 4;         ///<BIT [3:0] Indicates the number of address comparator pairs that are available for tracing.
        uint32_t NUMDVC_CL0_CR2      : 4;         ///<BIT [7:4] Indicates the number of data value comparators that are available for tracing.
        uint32_t SUPPDAC_CL0_CR2     : 1;         ///<BIT [8] Indicates if the implementation can support data address comparisons:
        uint32_t R1801E1F0_11_9_RSVD : 3;         ///<BIT [11:9] Reserved.
        uint32_t NUMPC_CL0_CR2       : 4;         ///<BIT [15:12] Indicates the number of PE comparator inputs that are available for tracing.
        uint32_t NUMRSPAIR_CL0_CR2   : 4;         ///<BIT [19:16] Indicates the number of resource selection pairs that are available for tracing.
        uint32_t NUMSSCC_CL0_CR2     : 4;         ///<BIT [23:20] Indicates the number of single-shot comparator controls that are available for tracing.
        uint32_t NUMCIDC_CL0_CR2     : 4;         ///<BIT [27:24] Indicates the number of Context ID comparators that are available for tracing.
        uint32_t NUMVMIDC_CL0_CR2    : 4;         ///<BIT [31:28] Indicates the number of Virtual context identifier comparators that are available for tracing.
    } b;
} IdRegister4Cl0Cr2_t;

///  @brief 0x1801E1F4 : ID Register 5 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMEXTIN_CL0_CR2     : 9;         ///<BIT [8:0] Indicates how many external inputs are implemented.
        uint32_t NUMEXTINSEL_CL0_CR2  : 3;         ///<BIT [11:9] Indicates how many external input select resources are implemented.
        uint32_t R1801E1F4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t TRACEIDSIZE_CL0_CR2  : 6;         ///<BIT [21:16] Indicates the trace ID width.
        uint32_t ATBTRIG_CL0_CR2      : 1;         ///<BIT [22] Indicates if the implementation can support ATB triggers:
        uint32_t LPOVERRIDE_CL0_CR2   : 1;         ///<BIT [23] Indicates if the implementation can support low-power state override:
        uint32_t R1801E1F4_24_RSVD    : 1;         ///<BIT [24] Reserved.
        uint32_t NUMSEQSTATE_CL0_CR2  : 3;         ///<BIT [27:25] Indicates the number of sequencer states that are implemented.
        uint32_t NUMCNTR_CL0_CR2      : 3;         ///<BIT [30:28] Indicates the number of counters that are available for tracing.
        uint32_t REDFUNCNTR_CL0_CR2   : 1;         ///<BIT [31] Indicates if the reduced function counter is implemented:
    } b;
} IdRegister5Cl0Cr2_t;

///  @brief 0x1801E208 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E208_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9584_t;

///  @brief 0x1801E20C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E20C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9585_t;

///  @brief 0x1801E210 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E210_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9586_t;

///  @brief 0x1801E214 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E214_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9587_t;

///  @brief 0x1801E218 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E218_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9588_t;

///  @brief 0x1801E21C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E21C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9589_t;

///  @brief 0x1801E220 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E220_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9590_t;

///  @brief 0x1801E224 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E224_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9591_t;

///  @brief 0x1801E228 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E228_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9592_t;

///  @brief 0x1801E22C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E22C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9593_t;

///  @brief 0x1801E230 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E230_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9594_t;

///  @brief 0x1801E234 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E234_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9595_t;

///  @brief 0x1801E238 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E238_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9596_t;

///  @brief 0x1801E23C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR2       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR2        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR2          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR2      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801E23C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9597_t;

///  @brief 0x1801E280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR2          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR2          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR2          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801E280_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9598_t;

///  @brief 0x1801E284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR2          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR2          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR2          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801E284_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9599_t;

///  @brief 0x1801E2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR2        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR2          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR2          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR2          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801E2A0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR2      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9600_t;

///  @brief 0x1801E2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR2        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR2          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR2          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR2          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801E2A4_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR2      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9601_t;

///  @brief 0x1801E300 : OS Lock Access Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLK_CL0_CR2        : 1;         ///<BIT [0] OS Lock control bit:
        uint32_t R1801E300_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} OsLockAccessRegisterCl0Cr2_t;

///  @brief 0x1801E304 : OS Lock Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLM0_CL0_CR2       : 1;         ///<BIT [0] OS Lock model field.
        uint32_t OSLK_CL0_CR2        : 1;         ///<BIT [1] OS Lock status bit:
        uint32_t TT_CL0_CR2          : 1;         ///<BIT [2] This bit is RAZ, which indicates that software must perform a 32-bit write to update the
        uint32_t OSLM3_CL0_CR2       : 1;         ///<BIT [3] OS Lock model field.
        uint32_t R1801E304_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} OsLockStatRegisterCl0Cr2_t;

///  @brief 0x1801E310 : PowerDown Control Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801E310_2_0_RSVD  : 3;         ///<BIT [2:0] Reserved.
        uint32_t PU_CL0_CR2          : 1;         ///<BIT [3] Powerup request bit:
        uint32_t R1801E310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} PdCtrlRegisterCl0Cr2_t;

///  @brief 0x1801E314 : PowerDown Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWER_CL0_CR2       : 1;         ///<BIT [0] Power status bit:
        uint32_t STICKYPD_CL0_CR2    : 1;         ///<BIT [1] Sticky powerdown status bit.
        uint32_t R1801E314_4_2_RSVD  : 3;         ///<BIT [4:2] Reserved.
        uint32_t OSLK_CL0_CR2        : 1;         ///<BIT [5] OS Lock status bit:
        uint32_t R1801E314_31_6_RSVD :26;         ///<BIT [31:6] Reserved.
    } b;
} PdStatRegisterCl0Cr2_t;

///  @brief 0x1801E480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E480_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E480_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9607_t;

///  @brief 0x1801E488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E488_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E488_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9608_t;

///  @brief 0x1801E490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E490_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E490_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9609_t;

///  @brief 0x1801E498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E498_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E498_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9610_t;

///  @brief 0x1801E4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E4A0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E4A0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9611_t;

///  @brief 0x1801E4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E4A8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E4A8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9612_t;

///  @brief 0x1801E4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E4B0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E4B0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9613_t;

///  @brief 0x1801E4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR2         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR2  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR2      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801E4B8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR2    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR2   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR2    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR2     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR2    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR2         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801E4B8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9614_t;

///  @brief 0x1801E680 : Context ID Comparator Control Register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMC0_CL0_CR2 : 8;         ///<BIT [7:0] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==0.
        uint32_t COMP1_CL0_CR2 : 8;         ///<BIT [15:8] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==1.
        uint32_t COMP2_CL0_CR2 : 8;         ///<BIT [23:16] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==2.
        uint32_t COMP3_CL0_CR2 : 8;         ///<BIT [31:24] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==3.
    } b;
} ContextIdComparatCtrlRegister0Cl0Cr2_t;

///  @brief 0x1801EF00 : Integration Mode Control register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR2         : 1;         ///<BIT [0] Integration mode enable bit:
        uint32_t R1801EF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} IntegratModeCtrlRegisterCl0Cr2_t;

///  @brief 0x1801EFA0 : Claim Tag Set register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_CL0_CR2 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR2 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagSetRegisterCl0Cr2_t;

///  @brief 0x1801EFA4 : Claim Tag Clear register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLR_CL0_CR2 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR2 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagClrRegisterCl0Cr2_t;

///  @brief 0x1801EFA8 : Device Affinity register 0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR2         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR2         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR2         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t R1801EFA8_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DeviceAffinityRegister0Cl0Cr2_t;

///  @brief 0x1801EFAC : Device Affinity register 1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR2        : 8;         ///<BIT [7:0] in a 64-bit architecture
        uint32_t R1801EFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceAffinityRegister1Cl0Cr2_t;

///  @brief 0x1801EFB4 : Software Lock Status Register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR2         : 1;         ///<BIT [0] For a read access from the memory-mapped interface, this bit indicates if the trace unit
        uint32_t SLK_CL0_CR2         : 1;         ///<BIT [1] When TRCLSR.SLI ==1, this bit returns the Software Lock status:
        uint32_t TT_CL0_CR2          : 1;         ///<BIT [2] Indicates that the TRCLAR is a 32-bit register:
        uint32_t R1801EFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} SwLockStatRegisterCl0Cr2_t;

///  @brief 0x1801EFB8 : Authentication Status register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR2         : 2;         ///<BIT [1:0] Indicates whether the trace unit supports Non-secure invasive debug:
        uint32_t NSNID_CL0_CR2        : 2;         ///<BIT [3:2] These bits indicate whether the system enables the trace unit to support Non-secure
        uint32_t SID_CL0_CR2          : 2;         ///<BIT [5:4] Indicates whether the trace unit supports Secure invasive debug:
        uint32_t SNID_CL0_CR2         : 2;         ///<BIT [7:6] Indicates whether the system enables the trace unit to support Secure non-invasive debug:
        uint32_t HID_CL0_CR2          : 2;         ///<BIT [9:8] These bits indicate whether an invasive debug enable for EL2 is implemented, and whether
        uint32_t HNID_CL0_CR2         : 2;         ///<BIT [11:10] These bits indicate whether a non-invasive debug enable for EL2 is implemented, and
        uint32_t R1801EFB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} AuthentiStatRegisterCl0Cr2_t;

///  @brief 0x1801EFBC : Device Architecture register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR2    :16;         ///<BIT [15:0] Architecture ID.
        uint32_t REVISION_CL0_CR2  : 4;         ///<BIT [19:16] Identifies the revision number of the trace unit architecture.
        uint32_t PRESENT_CL0_CR2   : 1;         ///<BIT [20] Indicates the presence of this register.
        uint32_t ARCHITECT_CL0_CR2 :11;         ///<BIT [31:21] Defines the architect of the component.
    } b;
} DeviceArchitecRegisterCl0Cr2_t;

///  @brief 0x1801EFCC : Device Type register (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR2       : 4;         ///<BIT [3:0] Returns 0x3, to indicate that the trace unit is a trace source.
        uint32_t SUB_CL0_CR2         : 4;         ///<BIT [7:4] Returns 0x1, to indicate that the trace unit generates PE trace.
        uint32_t R1801EFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceTypeRegisterCl0Cr2_t;

///  @brief 0x1801EFD0 : TRCPIDR4 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR2       : 4;         ///<BIT [3:0] The implementation defined JEP106 continuation code.
        uint32_t SIZE_CL0_CR2        : 4;         ///<BIT [7:4] res0.
        uint32_t R1801EFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr4Cl0Cr2_t;

///  @brief 0x1801EFE0 : TRCPIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR2      : 8;         ///<BIT [7:0] Bits[7:0] of the implementation defined part number.
        uint32_t R1801EFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr0Cl0Cr2_t;

///  @brief 0x1801EFE4 : TRCPIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR2      : 4;         ///<BIT [3:0] Bits[11:8] of the implementation defined part number.
        uint32_t DES_0_CL0_CR2       : 4;         ///<BIT [7:4] Bits[3:0] of the implementation defined JEP106 identification code.
        uint32_t R1801EFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr1Cl0Cr2_t;

///  @brief 0x1801EFE8 : TRCPIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR2       : 3;         ///<BIT [2:0] Bits[6:4] of the implementation defined JEP106 identification code.
        uint32_t JEDEC_CL0_CR2       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR2    : 4;         ///<BIT [7:4] The implementation defined revision number for the trace unit implementation.
        uint32_t R1801EFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr2Cl0Cr2_t;

///  @brief 0x1801EFEC : TRCPIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR2        : 4;         ///<BIT [3:0] An implementation defined value that indicates an endorsed modification to the implementation.
        uint32_t REVAND_CL0_CR2      : 4;         ///<BIT [7:4] The implementation defined manufacturing revision number for the implementation.
        uint32_t R1801EFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr3Cl0Cr2_t;

///  @brief 0x1801EFF0 : TRCCIDR0 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR2     : 8;         ///<BIT [7:0] Returns 0x0D.
        uint32_t R1801EFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr0Cl0Cr2_t;

///  @brief 0x1801EFF4 : TRCCIDR1 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR2     : 4;         ///<BIT [3:0] Returns 0x0.
        uint32_t CLASS_CL0_CR2       : 4;         ///<BIT [7:4] Returns 0x9, to indicate that the trace unit is a debug component, with CoreSight architecture compliant management registers.
        uint32_t R1801EFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr1Cl0Cr2_t;

///  @brief 0x1801EFF8 : TRCCIDR2 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR2     : 8;         ///<BIT [7:0] Returns 0x05.
        uint32_t R1801EFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr2Cl0Cr2_t;

///  @brief 0x1801EFFC : TRCCIDR3 (CL0 CR2)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR2     : 8;         ///<BIT [7:0] Returns 0xB1.
        uint32_t R1801EFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr3Cl0Cr2_t;

///  @brief 0x1801F004 : Programming Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_CL0_CR3          : 1;         ///<BIT [0] Trace unit enable bit:
        uint32_t R1801F004_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} ProgrammCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F00C : Trace Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IDLE_CL0_CR3        : 1;         ///<BIT [0] Idle status bit:
        uint32_t PMSTABLE_CL0_CR3    : 1;         ///<BIT [1] Programmers' model stable bit:
        uint32_t R1801F00C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} TraceStatRegisterCl0Cr3_t;

///  @brief 0x1801F010 : Trace Configuration Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801F010_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR3       : 2;         ///<BIT [2:1] Instruction P0 field.
        uint32_t BB_CL0_CR3           : 1;         ///<BIT [3] Branch broadcast mode bit:
        uint32_t CCI_CL0_CR3          : 1;         ///<BIT [4] Cycle counting instruction trace bit:
        uint32_t R1801F010_5_RSVD     : 1;         ///<BIT [5] Reserved.
        uint32_t CID_CL0_CR3          : 1;         ///<BIT [6] Context ID tracing bit:
        uint32_t VMID_CL0_CR3         : 1;         ///<BIT [7] Virtual context identifier tracing bit:
        uint32_t COND_CL0_CR3         : 3;         ///<BIT [10:8] Conditional instruction tracing bit.
        uint32_t TS_CL0_CR3           : 1;         ///<BIT [11] Global timestamp tracing bit:
        uint32_t RS_CL0_CR3           : 1;         ///<BIT [12] Return stack enable bit:
        uint32_t QE_CL0_CR3           : 2;         ///<BIT [14:13] Q element enable field:
        uint32_t VMIDOPT_CL0_CR3      : 1;         ///<BIT [15] Control bit to configure the Virtual context identifier value used by the trace unit, both for
        uint32_t DA_CL0_CR3           : 1;         ///<BIT [16] Data address tracing bit:
        uint32_t DV_CL0_CR3           : 1;         ///<BIT [17] Data value tracing bit:
        uint32_t R1801F010_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} TraceCfgRegisterCl0Cr3_t;

///  @brief 0x1801F020 : Event Control 0 Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT0_CL0_CR3 : 8;         ///<BIT [7:0] Always supported.
        uint32_t EVENT1_CL0_CR3 : 8;         ///<BIT [15:8] Only supported if TRCIDR0.NUMEVENT==0b11, 0b10, or 0b01.
        uint32_t EVENT2_CL0_CR3 : 8;         ///<BIT [23:16] Only supported if TRCIDR0.NUMEVENT==0b11 or 0b10.
        uint32_t EVENT3_CL0_CR3 : 8;         ///<BIT [31:24] Only supported if TRCIDR0.NUMEVENT==0b11.
    } b;
} EvtCtrl0RegisterCl0Cr3_t;

///  @brief 0x1801F024 : Event Control 1 Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INSTEN_CL0_CR3       : 4;         ///<BIT [3:0] Instruction event enable field.
        uint32_t DATAEN_CL0_CR3       : 1;         ///<BIT [4] Data event enable bit.
        uint32_t R1801F024_10_5_RSVD  : 6;         ///<BIT [10:5] Reserved.
        uint32_t ATB_CL0_CR3          : 1;         ///<BIT [11] AMBA Trace Bus (ATB) trigger enable bit:
        uint32_t LPOVERRIDE_CL0_CR3   : 1;         ///<BIT [12] Low-power state behavior override bit.
        uint32_t R1801F024_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} EvtCtrl1RegisterCl0Cr3_t;

///  @brief 0x1801F02C : Stall Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LEVEL_CL0_CR3        : 4;         ///<BIT [3:0] Threshold level field.
        uint32_t R1801F02C_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t ISTALL_CL0_CR3       : 1;         ///<BIT [8] Instruction stall bit.
        uint32_t DSTALL_CL0_CR3       : 1;         ///<BIT [9] Data stall bit.
        uint32_t INSTPRIORITY_CL0_CR3 : 1;         ///<BIT [10] Prioritize instruction trace bit.
        uint32_t DATADISCARD_CL0_CR3  : 2;         ///<BIT [12:11] Data discard field.
        uint32_t NOOVERFLOW_CL0_CR3   : 1;         ///<BIT [13] Trace overflow prevention bit:
        uint32_t R1801F02C_31_14_RSVD :18;         ///<BIT [31:14] Reserved.
    } b;
} StallCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F030 : Global Timestamp Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR3       : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801F030_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} GlobalTsCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F034 : Synchronization Period Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERIOD_CL0_CR3      : 5;         ///<BIT [4:0] Controls how many bytes of trace, the sum of instruction and data, that a trace unit can
        uint32_t R1801F034_31_5_RSVD :27;         ///<BIT [31:5] Reserved.
    } b;
} SyncPeriodRegisterCl0Cr3_t;

///  @brief 0x1801F038 : Cycle Count Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD_CL0_CR3    :12;         ///<BIT [11:0] Sets the threshold value for instruction trace cycle counting.
        uint32_t R1801F038_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} CycleCntCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F03C : Branch Broadcast Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANGE_CL0_CR3       : 8;         ///<BIT [7:0] Address range field.
        uint32_t MODE_CL0_CR3        : 1;         ///<BIT [8] Mode bit:
        uint32_t R1801F03C_31_9_RSVD :23;         ///<BIT [31:9] Reserved.
    } b;
} BranchBroadcasCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F040 : Trace ID Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRACEID_CL0_CR3     : 7;         ///<BIT [6:0] Trace ID field.
        uint32_t R1801F040_31_7_RSVD :25;         ///<BIT [31:7] Reserved.
    } b;
} TraceIdRegisterCl0Cr3_t;

///  @brief 0x1801F080 : ViewInst Main Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_CL0_CR3        : 8;         ///<BIT [7:0] An event selector.
        uint32_t R1801F080_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t SSSTATUS_CL0_CR3     : 1;         ///<BIT [9] When TRCIDR4.NUMACPAIRS > 0 or TRCIDR4.NUMPC > 0, this bit returns the status
        uint32_t TRCRESET_CL0_CR3     : 1;         ///<BIT [10] Controls whether a trace unit must trace a Reset exception:
        uint32_t TRCERR_CL0_CR3       : 1;         ///<BIT [11] When TRCIDR3.TRCERR==1, this bit controls whether a trace unit must trace a system
        uint32_t R1801F080_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t EXLEVEL_EXS_CL0_CR3  : 4;         ///<BIT [19:16] In Secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [23:20] In Non-secure state, each bit controls whether instruction tracing is enabled for the
        uint32_t R1801F080_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstMainCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F084 : ViewInst Include-Exclude Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCLUDE_CL0_CR3      : 4;         ///<BIT [3:0] Include range field.
        uint32_t R1801F084_15_4_RSVD  :12;         ///<BIT [15:4] Reserved.
        uint32_t EXCLUDE_CL0_CR3      : 4;         ///<BIT [19:16] Exclude range field.
        uint32_t R1801F084_31_20_RSVD :12;         ///<BIT [31:20] Reserved.
    } b;
} ViewinstIncludeExcludeCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F088 : ViewInst Start-Stop Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START_CL0_CR3        : 8;         ///<BIT [7:0] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of starting trace.
        uint32_t R1801F088_15_8_RSVD  : 8;         ///<BIT [15:8] Reserved.
        uint32_t STOP_CL0_CR3         : 8;         ///<BIT [23:16] Selects which PE comparator inputs are in use with ViewInst start-stop control, for the purpose of stopping trace.
        uint32_t R1801F088_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} ViewinstStartStopCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR3            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR3            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801F100_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9650_t;

///  @brief 0x1801F104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR3            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR3            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801F104_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9651_t;

///  @brief 0x1801F108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t F_CL0_CR3            : 8;         ///<BIT [7:0] F<n>, bits[7:0] Forward field.
        uint32_t B_CL0_CR3            : 8;         ///<BIT [15:8] B<n>, bits[15:8] Backward field.
        uint32_t R1801F108_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} SeqStateTransitiCtrlRegisterN02_9652_t;

///  @brief 0x1801F118 : Sequencer Reset Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_CL0_CR3         : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t R1801F118_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} SeqRstCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F11C : Sequencer State Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATE_CL0_CR3       : 2;         ///<BIT [1:0] Sets or returns the state of the sequencer:
        uint32_t R1801F11C_31_2_RSVD :30;         ///<BIT [31:2] Reserved.
    } b;
} SeqStateRegisterCl0Cr3_t;

///  @brief 0x1801F140 : Counter Reload Value Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR3        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801F140_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9655_t;

///  @brief 0x1801F144 : Counter Reload Value Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR3        :16;         ///<BIT [15:0] Contains the reload value for counter >n>.
        uint32_t R1801F144_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrReloadValRegisterN03Cl0_9656_t;

///  @brief 0x1801F150 : Counter Control Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR3     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR3     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR3      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR3     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801F150_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr3_t;

///  @brief 0x1801F154 : Counter Control Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTEVENT_CL0_CR3     : 8;         ///<BIT [7:0] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDEVENT_CL0_CR3     : 8;         ///<BIT [15:8] An event selector, as Activating a trace unit event with a selected trace unit resource or pair
        uint32_t RLDSELF_CL0_CR3      : 1;         ///<BIT [16] Controls whether a reload event occurs for counter <n>, when counter <n> reaches zero:
        uint32_t CNTCHAIN_CL0_CR3     : 1;         ///<BIT [17] For TRCCNTCTLR3 and TRCCNTCTLR1, this bit controls whether counter <n>
        uint32_t R1801F154_31_18_RSVD :14;         ///<BIT [31:18] Reserved.
    } b;
} CntrCtrlRegisterN03Cl0Cr3_9658_t;

///  @brief 0x1801F160 : Counter Value Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR3        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801F160_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr3_t;

///  @brief 0x1801F164 : Counter Value Registers, n=0-3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALUE_CL0_CR3        :16;         ///<BIT [15:0] Contains the count value of counter <n>.
        uint32_t R1801F164_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrValRegisterN03Cl0Cr3_9660_t;

///  @brief 0x1801F1C0 : ID Register 11 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUPPORT_CL0_CR3     : 4;         ///<BIT [3:0] Set to 0.
        uint32_t R1801F1C0_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} IdRegister11Cl0Cr3_9667_t;

///  @brief 0x1801F1E0 : ID Register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801F1E0_0_RSVD     : 1;         ///<BIT [0] Reserved.
        uint32_t INSTC0_CL0_CR3       : 2;         ///<BIT [2:1] P0 tracing support field.
        uint32_t TRCDATA_CL0_CR3      : 2;         ///<BIT [4:3] Conditional tracing field.
        uint32_t TRCBB_CL0_CR3        : 1;         ///<BIT [5] Branch broadcast tracing support bit.
        uint32_t TRCCOND_CL0_CR3      : 1;         ///<BIT [6] Conditional instruction tracing support bit.
        uint32_t TRCCCI_CL0_CR3       : 1;         ///<BIT [7] Cycle counting instruction bit.
        uint32_t R1801F1E0_8_RSVD     : 1;         ///<BIT [8] Reserved.
        uint32_t RETSTACK_CL0_CR3     : 1;         ///<BIT [9] Return stack bit.
        uint32_t NUMEVENT_CL0_CR3     : 2;         ///<BIT [11:10] Number of events field.
        uint32_t CONDTYPE_CL0_CR3     : 2;         ///<BIT [13:12] Conditional tracing field.
        uint32_t QFILT_CL0_CR3        : 1;         ///<BIT [14] When QSUPP > 0b00 this is the Q element filtering support field.
        uint32_t QSUPP_CL0_CR3        : 2;         ///<BIT [16:15] Q element support field.
        uint32_t TRCEXDATA_CL0_CR3    : 1;         ///<BIT [17] Indicates support for the tracing of data transfers for exceptions and exception returns on
        uint32_t R1801F1E0_23_18_RSVD : 6;         ///<BIT [23:18] Reserved.
        uint32_t TSSIZE_CL0_CR3       : 5;         ///<BIT [28:24] Global timestamp size field.
        uint32_t COMMOPT_CL0_CR3      : 1;         ///<BIT [29] Commit mode field.
        uint32_t R1801F1E0_31_30_RSVD : 2;         ///<BIT [31:30] Reserved.
    } b;
} IdRegister0Cl0Cr3_t;

///  @brief 0x1801F1E4 : ID Register 1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_CL0_CR3     : 4;         ///<BIT [3:0] Returns an IMPLEMENTATION DEFINED value that identifies the revision of:
        uint32_t TRCARCHMIN_CL0_CR3   : 4;         ///<BIT [7:4] Identifies the minor version number of the trace unit architecture.
        uint32_t TRCARCHMAJ_CL0_CR3   : 4;         ///<BIT [11:8] Indicates the major version number of the trace unit architecture.
        uint32_t R1801F1E4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t R1801F1E4_23_16_RSVD : 8;         ///<BIT [23:16] Reserved.
        uint32_t DESIGNER_CL0_CR3     : 8;         ///<BIT [31:24] Indicates which company designed the trace unit.
    } b;
} IdRegister1Cl0Cr3_t;

///  @brief 0x1801F1E8 : ID Register 2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IASIZE_CL0_CR3   : 5;         ///<BIT [4:0] Indicates the instruction address size.
        uint32_t CIDSIZE_CL0_CR3  : 5;         ///<BIT [9:5] Indicates the Context ID size.
        uint32_t VMIDSIZE_CL0_CR3 : 5;         ///<BIT [14:10] Indicates the trace unit Virtual context identifier size.
        uint32_t DASIZE_CL0_CR3   : 5;         ///<BIT [19:15] Indicates the data address size in bytes.
        uint32_t DVSIZE_CL0_CR3   : 5;         ///<BIT [24:20] Indicates the data value size in bytes.
        uint32_t CCSIZE_CL0_CR3   : 4;         ///<BIT [28:25] Indicates the size of the cycle counter in bits minus 12.
        uint32_t VMIDOPT_CL0_CR3  : 3;         ///<BIT [31:29] Indicates the options for observing the Virtual context identifier in the PE:
    } b;
} IdRegister2Cl0Cr3_t;

///  @brief 0x1801F1EC : ID Register 3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCITMIN_CL0_CR3      :12;         ///<BIT [11:0] Indicates the minimum value that can be programmed in TRCCCCTLR.THRESHOLD.
        uint32_t NUMPROCLO_CL0_CR3    : 2;         ///<BIT [13:12] bits[13:12], and bits [30:28]
        uint32_t R1801F1EC_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t S_CL0_CR3            : 4;         ///<BIT [19:16] In Secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t NS_CL0_CR3           : 4;         ///<BIT [23:20] In Non-secure state, each bit indicates whether instruction tracing is supported for the
        uint32_t TRCERR_CL0_CR3       : 1;         ///<BIT [24] Indicates if TRCVICTLR.TRCERR is supported:
        uint32_t SYNCPR_CL0_CR3       : 1;         ///<BIT [25] Indicates if an implementation has a fixed synchronization period:
        uint32_t STALLCTL_CL0_CR3     : 1;         ///<BIT [26] Indicates if TRCSTALLCTLR is supported:
        uint32_t SYSSTALL_CL0_CR3     : 1;         ///<BIT [27] Indicates if the implementation can support stall control:
        uint32_t NUMPROCHI_CL0_CR3    : 3;         ///<BIT [30:28] bits[30:28], and bits [13:12]
        uint32_t NOOVERFLOW_CL0_CR3   : 1;         ///<BIT [31] Indicates if TRCSTALLCTLR.NOOVERFLOW is supported:
    } b;
} IdRegister3Cl0Cr3_t;

///  @brief 0x1801F1F0 : ID Register 4 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMACPAIRS_CL0_CR3  : 4;         ///<BIT [3:0] Indicates the number of address comparator pairs that are available for tracing.
        uint32_t NUMDVC_CL0_CR3      : 4;         ///<BIT [7:4] Indicates the number of data value comparators that are available for tracing.
        uint32_t SUPPDAC_CL0_CR3     : 1;         ///<BIT [8] Indicates if the implementation can support data address comparisons:
        uint32_t R1801F1F0_11_9_RSVD : 3;         ///<BIT [11:9] Reserved.
        uint32_t NUMPC_CL0_CR3       : 4;         ///<BIT [15:12] Indicates the number of PE comparator inputs that are available for tracing.
        uint32_t NUMRSPAIR_CL0_CR3   : 4;         ///<BIT [19:16] Indicates the number of resource selection pairs that are available for tracing.
        uint32_t NUMSSCC_CL0_CR3     : 4;         ///<BIT [23:20] Indicates the number of single-shot comparator controls that are available for tracing.
        uint32_t NUMCIDC_CL0_CR3     : 4;         ///<BIT [27:24] Indicates the number of Context ID comparators that are available for tracing.
        uint32_t NUMVMIDC_CL0_CR3    : 4;         ///<BIT [31:28] Indicates the number of Virtual context identifier comparators that are available for tracing.
    } b;
} IdRegister4Cl0Cr3_t;

///  @brief 0x1801F1F4 : ID Register 5 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMEXTIN_CL0_CR3     : 9;         ///<BIT [8:0] Indicates how many external inputs are implemented.
        uint32_t NUMEXTINSEL_CL0_CR3  : 3;         ///<BIT [11:9] Indicates how many external input select resources are implemented.
        uint32_t R1801F1F4_15_12_RSVD : 4;         ///<BIT [15:12] Reserved.
        uint32_t TRACEIDSIZE_CL0_CR3  : 6;         ///<BIT [21:16] Indicates the trace ID width.
        uint32_t ATBTRIG_CL0_CR3      : 1;         ///<BIT [22] Indicates if the implementation can support ATB triggers:
        uint32_t LPOVERRIDE_CL0_CR3   : 1;         ///<BIT [23] Indicates if the implementation can support low-power state override:
        uint32_t R1801F1F4_24_RSVD    : 1;         ///<BIT [24] Reserved.
        uint32_t NUMSEQSTATE_CL0_CR3  : 3;         ///<BIT [27:25] Indicates the number of sequencer states that are implemented.
        uint32_t NUMCNTR_CL0_CR3      : 3;         ///<BIT [30:28] Indicates the number of counters that are available for tracing.
        uint32_t REDFUNCNTR_CL0_CR3   : 1;         ///<BIT [31] Indicates if the reduced function counter is implemented:
    } b;
} IdRegister5Cl0Cr3_t;

///  @brief 0x1801F208 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F208_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9674_t;

///  @brief 0x1801F20C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F20C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9675_t;

///  @brief 0x1801F210 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F210_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9676_t;

///  @brief 0x1801F214 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F214_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9677_t;

///  @brief 0x1801F218 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F218_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9678_t;

///  @brief 0x1801F21C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F21C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9679_t;

///  @brief 0x1801F220 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F220_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9680_t;

///  @brief 0x1801F224 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F224_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9681_t;

///  @brief 0x1801F228 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F228_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9682_t;

///  @brief 0x1801F22C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F22C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9683_t;

///  @brief 0x1801F230 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F230_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9684_t;

///  @brief 0x1801F234 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F234_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9685_t;

///  @brief 0x1801F238 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F238_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9686_t;

///  @brief 0x1801F23C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT_CL0_CR3       :16;         ///<BIT [15:0] Selects one or more resources from the group that the GROUP field selects.
        uint32_t GROUP_CL0_CR3        : 4;         ///<BIT [19:16] Selects a group of resources.
        uint32_t INV_CL0_CR3          : 1;         ///<BIT [20] Controls whether the resource, that GROUP and SELECT selects, is inverted:
        uint32_t PAIRINV_CL0_CR3      : 1;         ///<BIT [21] For TRCRSCTLRn where n=2, 4, 6, 8, �, or 30, this bit controls whether the combined
        uint32_t R1801F23C_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} ResourceSelectioCtrlRegisterN231Cl0_9687_t;

///  @brief 0x1801F280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR3          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR3          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR3          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801F280_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9688_t;

///  @brief 0x1801F284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SAC_CL0_CR3          :16;         ///<BIT [15:0] Selects one or more single address comparators for single-shot control.
        uint32_t ARC_CL0_CR3          : 8;         ///<BIT [23:16] Selects one or more address range comparators for single-shot control.
        uint32_t RST_CL0_CR3          : 1;         ///<BIT [24] Controls whether the single-shot comparator resource is reset when it fires.
        uint32_t R1801F284_31_25_RSVD : 7;         ///<BIT [31:25] Reserved.
    } b;
} SingleShotComparatCtrlRegisterN07_9689_t;

///  @brief 0x1801F2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR3        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR3          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR3          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR3          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801F2A0_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR3      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9690_t;

///  @brief 0x1801F2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INST_CL0_CR3        : 1;         ///<BIT [0] Instruction address comparator support bit.
        uint32_t DA_CL0_CR3          : 1;         ///<BIT [1] Data address comparator support bit.
        uint32_t DV_CL0_CR3          : 1;         ///<BIT [2] Data value comparator support bit.
        uint32_t PC_CL0_CR3          : 1;         ///<BIT [3] PE comparator input support.
        uint32_t R1801F2A4_30_4_RSVD :27;         ///<BIT [30:4] Reserved.
        uint32_t STATUS_CL0_CR3      : 1;         ///<BIT [31] Single-shot status bit.
    } b;
} SingleShotComparatStatRegisterN07_9691_t;

///  @brief 0x1801F300 : OS Lock Access Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLK_CL0_CR3        : 1;         ///<BIT [0] OS Lock control bit:
        uint32_t R1801F300_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} OsLockAccessRegisterCl0Cr3_t;

///  @brief 0x1801F304 : OS Lock Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OSLM0_CL0_CR3       : 1;         ///<BIT [0] OS Lock model field.
        uint32_t OSLK_CL0_CR3        : 1;         ///<BIT [1] OS Lock status bit:
        uint32_t TT_CL0_CR3          : 1;         ///<BIT [2] This bit is RAZ, which indicates that software must perform a 32-bit write to update the
        uint32_t OSLM3_CL0_CR3       : 1;         ///<BIT [3] OS Lock model field.
        uint32_t R1801F304_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} OsLockStatRegisterCl0Cr3_t;

///  @brief 0x1801F310 : PowerDown Control Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1801F310_2_0_RSVD  : 3;         ///<BIT [2:0] Reserved.
        uint32_t PU_CL0_CR3          : 1;         ///<BIT [3] Powerup request bit:
        uint32_t R1801F310_31_4_RSVD :28;         ///<BIT [31:4] Reserved.
    } b;
} PdCtrlRegisterCl0Cr3_t;

///  @brief 0x1801F314 : PowerDown Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWER_CL0_CR3       : 1;         ///<BIT [0] Power status bit:
        uint32_t STICKYPD_CL0_CR3    : 1;         ///<BIT [1] Sticky powerdown status bit.
        uint32_t R1801F314_4_2_RSVD  : 3;         ///<BIT [4:2] Reserved.
        uint32_t OSLK_CL0_CR3        : 1;         ///<BIT [5] OS Lock status bit:
        uint32_t R1801F314_31_6_RSVD :26;         ///<BIT [31:6] Reserved.
    } b;
} PdStatRegisterCl0Cr3_t;

///  @brief 0x1801F480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F480_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F480_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9697_t;

///  @brief 0x1801F488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F488_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F488_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9698_t;

///  @brief 0x1801F490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F490_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F490_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9699_t;

///  @brief 0x1801F498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F498_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F498_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9700_t;

///  @brief 0x1801F4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F4A0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F4A0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9701_t;

///  @brief 0x1801F4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F4A8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F4A8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9702_t;

///  @brief 0x1801F4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F4B0_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F4B0_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9703_t;

///  @brief 0x1801F4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE_CL0_CR3         : 2;         ///<BIT [1:0] Controls what type of comparison the trace unit performs:
        uint32_t CONTEXTTYPE_CL0_CR3  : 2;         ///<BIT [3:2] When TRCIDR4.NUMCIDC?0b0001 or TRCIDR4.NUMVMIDC?0b0001 this field
        uint32_t CONTEXT_CL0_CR3      : 3;         ///<BIT [6:4] WhenTRCIDR4.NUMCIDC > 0b0001 or TRCIDR4.NUMVMIDC > 0b0001 these bits
        uint32_t R1801F4B8_7_RSVD     : 1;         ///<BIT [7] Reserved.
        uint32_t EXLEVEL_S_CL0_CR3    : 4;         ///<BIT [11:8] In Secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t EXLEVEL_NS_CL0_CR3   : 4;         ///<BIT [15:12] In Non-secure state, each bit controls whether a comparison can occur for the corresponding
        uint32_t DATAMATCH_CL0_CR3    : 2;         ///<BIT [17:16] Controls how the trace unit performs a data value comparison:
        uint32_t DATASIZE_CL0_CR3     : 2;         ///<BIT [19:18] Controls the width of the data value comparison:
        uint32_t DATARANGE_CL0_CR3    : 1;         ///<BIT [20] Controls whether a data value comparison uses the single address comparator or the address
        uint32_t DTBM_CL0_CR3         : 1;         ///<BIT [21] Controls whether data address comparisons use the data address [63:56] bits:
        uint32_t R1801F4B8_31_22_RSVD :10;         ///<BIT [31:22] Reserved.
    } b;
} AddrComparatAccessTypeRegisterN015_9704_t;

///  @brief 0x1801F680 : Context ID Comparator Control Register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMC0_CL0_CR3 : 8;         ///<BIT [7:0] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==0.
        uint32_t COMP1_CL0_CR3 : 8;         ///<BIT [15:8] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==1.
        uint32_t COMP2_CL0_CR3 : 8;         ///<BIT [23:16] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==2.
        uint32_t COMP3_CL0_CR3 : 8;         ///<BIT [31:24] Controls the mask value that the trace unit applies to TRCCIDCVRn, where n==3.
    } b;
} ContextIdComparatCtrlRegister0Cl0Cr3_t;

///  @brief 0x1801FF00 : Integration Mode Control register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IME_CL0_CR3         : 1;         ///<BIT [0] Integration mode enable bit:
        uint32_t R1801FF00_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} IntegratModeCtrlRegisterCl0Cr3_t;

///  @brief 0x1801FFA0 : Claim Tag Set register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_CL0_CR3 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR3 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagSetRegisterCl0Cr3_t;

///  @brief 0x1801FFA4 : Claim Tag Clear register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLR_CL0_CR3 : 8;         ///<BIT [7:0] When a write to one of these bits occurs, with the value:
        uint32_t RAZ_CL0_CR3 :24;         ///<BIT [31:8] RAZ/SBZ
    } b;
} ClaimTagClrRegisterCl0Cr3_t;

///  @brief 0x1801FFA8 : Device Affinity register 0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF0_CL0_CR3         : 8;         ///<BIT [7:0] Affinity level 0.
        uint32_t AFF1_CL0_CR3         : 8;         ///<BIT [15:8] Affinity level 1.
        uint32_t AFF2_CL0_CR3         : 8;         ///<BIT [23:16] Affinity level 2.
        uint32_t R1801FFA8_31_24_RSVD : 8;         ///<BIT [31:24] Reserved.
    } b;
} DeviceAffinityRegister0Cl0Cr3_t;

///  @brief 0x1801FFAC : Device Affinity register 1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AFF3_CL0_CR3        : 8;         ///<BIT [7:0] in a 64-bit architecture
        uint32_t R1801FFAC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceAffinityRegister1Cl0Cr3_t;

///  @brief 0x1801FFB4 : Software Lock Status Register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLI_CL0_CR3         : 1;         ///<BIT [0] For a read access from the memory-mapped interface, this bit indicates if the trace unit
        uint32_t SLK_CL0_CR3         : 1;         ///<BIT [1] When TRCLSR.SLI ==1, this bit returns the Software Lock status:
        uint32_t TT_CL0_CR3          : 1;         ///<BIT [2] Indicates that the TRCLAR is a 32-bit register:
        uint32_t R1801FFB4_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} SwLockStatRegisterCl0Cr3_t;

///  @brief 0x1801FFB8 : Authentication Status register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID_CL0_CR3         : 2;         ///<BIT [1:0] Indicates whether the trace unit supports Non-secure invasive debug:
        uint32_t NSNID_CL0_CR3        : 2;         ///<BIT [3:2] These bits indicate whether the system enables the trace unit to support Non-secure
        uint32_t SID_CL0_CR3          : 2;         ///<BIT [5:4] Indicates whether the trace unit supports Secure invasive debug:
        uint32_t SNID_CL0_CR3         : 2;         ///<BIT [7:6] Indicates whether the system enables the trace unit to support Secure non-invasive debug:
        uint32_t HID_CL0_CR3          : 2;         ///<BIT [9:8] These bits indicate whether an invasive debug enable for EL2 is implemented, and whether
        uint32_t HNID_CL0_CR3         : 2;         ///<BIT [11:10] These bits indicate whether a non-invasive debug enable for EL2 is implemented, and
        uint32_t R1801FFB8_31_12_RSVD :20;         ///<BIT [31:12] Reserved.
    } b;
} AuthentiStatRegisterCl0Cr3_t;

///  @brief 0x1801FFBC : Device Architecture register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARCHID_CL0_CR3    :16;         ///<BIT [15:0] Architecture ID.
        uint32_t REVISION_CL0_CR3  : 4;         ///<BIT [19:16] Identifies the revision number of the trace unit architecture.
        uint32_t PRESENT_CL0_CR3   : 1;         ///<BIT [20] Indicates the presence of this register.
        uint32_t ARCHITECT_CL0_CR3 :11;         ///<BIT [31:21] Defines the architect of the component.
    } b;
} DeviceArchitecRegisterCl0Cr3_t;

///  @brief 0x1801FFCC : Device Type register (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAJOR_CL0_CR3       : 4;         ///<BIT [3:0] Returns 0x3, to indicate that the trace unit is a trace source.
        uint32_t SUB_CL0_CR3         : 4;         ///<BIT [7:4] Returns 0x1, to indicate that the trace unit generates PE trace.
        uint32_t R1801FFCC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} DeviceTypeRegisterCl0Cr3_t;

///  @brief 0x1801FFD0 : TRCPIDR4 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2_CL0_CR3       : 4;         ///<BIT [3:0] The implementation defined JEP106 continuation code.
        uint32_t SIZE_CL0_CR3        : 4;         ///<BIT [7:4] res0.
        uint32_t R1801FFD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr4Cl0Cr3_t;

///  @brief 0x1801FFE0 : TRCPIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0_CL0_CR3      : 8;         ///<BIT [7:0] Bits[7:0] of the implementation defined part number.
        uint32_t R1801FFE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr0Cl0Cr3_t;

///  @brief 0x1801FFE4 : TRCPIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1_CL0_CR3      : 4;         ///<BIT [3:0] Bits[11:8] of the implementation defined part number.
        uint32_t DES_0_CL0_CR3       : 4;         ///<BIT [7:4] Bits[3:0] of the implementation defined JEP106 identification code.
        uint32_t R1801FFE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr1Cl0Cr3_t;

///  @brief 0x1801FFE8 : TRCPIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1_CL0_CR3       : 3;         ///<BIT [2:0] Bits[6:4] of the implementation defined JEP106 identification code.
        uint32_t JEDEC_CL0_CR3       : 1;         ///<BIT [3] RAO.
        uint32_t REVISION_CL0_CR3    : 4;         ///<BIT [7:4] The implementation defined revision number for the trace unit implementation.
        uint32_t R1801FFE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr2Cl0Cr3_t;

///  @brief 0x1801FFEC : TRCPIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD_CL0_CR3        : 4;         ///<BIT [3:0] An implementation defined value that indicates an endorsed modification to the implementation.
        uint32_t REVAND_CL0_CR3      : 4;         ///<BIT [7:4] The implementation defined manufacturing revision number for the implementation.
        uint32_t R1801FFEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trcpidr3Cl0Cr3_t;

///  @brief 0x1801FFF0 : TRCCIDR0 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0_CL0_CR3     : 8;         ///<BIT [7:0] Returns 0x0D.
        uint32_t R1801FFF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr0Cl0Cr3_t;

///  @brief 0x1801FFF4 : TRCCIDR1 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1_CL0_CR3     : 4;         ///<BIT [3:0] Returns 0x0.
        uint32_t CLASS_CL0_CR3       : 4;         ///<BIT [7:4] Returns 0x9, to indicate that the trace unit is a debug component, with CoreSight architecture compliant management registers.
        uint32_t R1801FFF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr1Cl0Cr3_t;

///  @brief 0x1801FFF8 : TRCCIDR2 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2_CL0_CR3     : 8;         ///<BIT [7:0] Returns 0x05.
        uint32_t R1801FFF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr2Cl0Cr3_t;

///  @brief 0x1801FFFC : TRCCIDR3 (CL0 CR3)
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_3_CL0_CR3     : 8;         ///<BIT [7:0] Returns 0xB1.
        uint32_t R1801FFFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} Trccidr3Cl0Cr3_t;

/// @brief 0x18000000-0x18020000 : ArmR8Local_t MODULE
typedef struct
{
    RomentryCl0Cr0_t romentryCl0Cr0;                                                                        ///< 0x18000000 : ROMENTRY0 (CL0 CR0)
    RomentryCl0Cr0_8826_t romentryCl0Cr0_8826;                                                              ///< 0x18000004 : ROMENTRY1 (CL0 CR0)
    RomentryCl0Cr0_8827_t romentryCl0Cr0_8827;                                                              ///< 0x18000008 : ROMENTRY2 (CL0 CR0)
    RomentryCl0Cr0_8828_t romentryCl0Cr0_8828;                                                              ///< 0x1800000C : ROMENTRY3 (CL0 CR0)
    RomentryCl0Cr0_8829_t romentryCl0Cr0_8829;                                                              ///< 0x18000010 : ROMENTRY4 (CL0 CR0)
    RomentryCl0Cr0_8830_t romentryCl0Cr0_8830;                                                              ///< 0x18000014 : ROMENTRY5 (CL0 CR0)
    RomentryCl0Cr0_8831_t romentryCl0Cr0_8831;                                                              ///< 0x18000018 : ROMENTRY6 (CL0 CR0)
    RomentryCl0Cr0_8832_t romentryCl0Cr0_8832;                                                              ///< 0x1800001C : ROMENTRY7 (CL0 CR0)
    RomentryCl0Cr0_8833_t romentryCl0Cr0_8833;                                                              ///< 0x18000020 : ROMENTRY8 (CL0 CR0)
    RomentryCl0Cr0_8834_t romentryCl0Cr0_8834;                                                              ///< 0x18000024 : ROMENTRY9 (CL0 CR0)
    RomentryCl0Cr0_8835_t romentryCl0Cr0_8835;                                                              ///< 0x18000028 : ROMENTRY10 (CL0 CR0)
    RomentryCl0Cr0_8836_t romentryCl0Cr0_8836;                                                              ///< 0x1800002C : ROMENTRY11 (CL0 CR0)
    RomentryCl0Cr0_8837_t romentryCl0Cr0_8837;                                                              ///< 0x18000030 : ROMENTRY12 (CL0 CR0)
    RomentryCl0Cr0_8838_t romentryCl0Cr0_8838;                                                              ///< 0x18000034 : ROMENTRY13 (CL0 CR0)
    RomentryCl0Cr0_8839_t romentryCl0Cr0_8839;                                                              ///< 0x18000038 : ROMENTRY14 (CL0 CR0)
    RomentryCl0Cr0_8840_t romentryCl0Cr0_8840;                                                              ///< 0x1800003C : ROMENTRY15 (CL0 CR0)
    uint8_t rsvd_R18000040[3984];                                                                           ///< 0x18000040 - 0x18000FCF : Reserved.
    Rompidr4Cl0Cr0_t rompidr4Cl0Cr0;                                                                        ///< 0x18000FD0 : ROMPIDR4 (CL0 CR0)
    uint8_t rsvd_R18000FD4[12];                                                                             ///< 0x18000FD4 - 0x18000FDF : Reserved.
    Rompidr0Cl0Cr0_t rompidr0Cl0Cr0;                                                                        ///< 0x18000FE0 : ROMPIDR0 (CL0 CR0)
    Rompidr1Cl0Cr0_t rompidr1Cl0Cr0;                                                                        ///< 0x18000FE4 : ROMPIDR1 (CL0 CR0)
    Rompidr2Cl0Cr0_t rompidr2Cl0Cr0;                                                                        ///< 0x18000FE8 : ROMPIDR2 (CL0 CR0)
    Rompidr3Cl0Cr0_t rompidr3Cl0Cr0;                                                                        ///< 0x18000FEC : ROMPIDR3 (CL0 CR0)
    Romcidr0Cl0Cr0_t romcidr0Cl0Cr0;                                                                        ///< 0x18000FF0 : ROMCIDR0 (CL0 CR0)
    Romcidr1Cl0Cr0_t romcidr1Cl0Cr0;                                                                        ///< 0x18000FF4 : ROMCIDR1 (CL0 CR0)
    Romcidr2Cl0Cr0_t romcidr2Cl0Cr0;                                                                        ///< 0x18000FF8 : ROMCIDR2 (CL0 CR0)
    Romcidr3Cl0Cr0_t romcidr3Cl0Cr0;                                                                        ///< 0x18000FFC : ROMCIDR3 (CL0 CR0)
    uint8_t rsvd_R18001000[61440];                                                                          ///< 0x18001000 - 0x1800FFFF : Reserved.
    uint32_t DBGDIDR_CL0_CR0;                                                                               ///< 0x18010000 : DBGDIDR (CL0 CR0)
    uint8_t rsvd_R18010004[20];                                                                             ///< 0x18010004 - 0x18010017 : Reserved.
    uint32_t DBGWFAR_CL0_CR0;                                                                               ///< 0x18010018 : DBGWFAR (CL0 CR0)
    uint32_t VECT_CATCH_CL0_CR0;                                                                            ///< 0x1801001C : Vector Catch Register (CL0 CR0)
    uint8_t rsvd_R18010020[96];                                                                             ///< 0x18010020 - 0x1801007F : Reserved.
    uint32_t UPDATEDTRRX_CL0_CR0;                                                                           ///< 0x18010080 : Debug Data Transfer Register, Receive (CL0 CR0)
    uint32_t ITR_CL0_CR0;                                                                                   ///< 0x18010084 : Program Counter Sampling Register (CL0 CR0)
    ExtDbgStatAndCtrlRegisterCl0Cr0_t extDbgStatAndCtrlRegisterCl0Cr0;                                      ///< 0x18010088 : External Debug Status and Control Register (CL0 CR0)
    uint32_t RETURNDTRTX_CL0_CR0;                                                                           ///< 0x1801008C : Debug Data Transfer Register, Transmit (CL0 CR0)
    ExtDbgReserveCtrlRegisterCl0Cr0_t extDbgReserveCtrlRegisterCl0Cr0;                                      ///< 0x18010090 : External Debug Reserve Control Register (CL0 CR0)
    uint8_t rsvd_R18010094[108];                                                                            ///< 0x18010094 - 0x180100FF : Reserved.
    DbgBreakpoiValRegisterCl0Cr0_t dbgBreakpoiValRegisterCl0Cr0;                                            ///< 0x18010100 : Debug Breakpoint Value Registers (CL0 CR0)
    uint8_t rsvd_R18010104[60];                                                                             ///< 0x18010104 - 0x1801013F : Reserved.
    DbgBreakpoiCtrlRegisterCl0Cr0_t dbgBreakpoiCtrlRegisterCl0Cr0;                                          ///< 0x18010140 : Debug Breakpoint Control Registers (CL0 CR0)
    uint8_t rsvd_R18010144[60];                                                                             ///< 0x18010144 - 0x1801017F : Reserved.
    DbgWatchpoiValRegisterCl0Cr0_t dbgWatchpoiValRegisterCl0Cr0;                                            ///< 0x18010180 : Debug Watchpoint Value Registers (CL0 CR0)
    uint8_t rsvd_R18010184[60];                                                                             ///< 0x18010184 - 0x180101BF : Reserved.
    DbgWatchpoiCtrlRegisterCl0Cr0_t dbgWatchpoiCtrlRegisterCl0Cr0;                                          ///< 0x180101C0 : Debug Watchpoint Control Registers (CL0 CR0)
    uint8_t rsvd_R180101C4[332];                                                                            ///< 0x180101C4 - 0x1801030F : Reserved.
    ExtDbgPowerRstCtrlRegisterCl0Cr0_t extDbgPowerRstCtrlRegisterCl0Cr0;                                    ///< 0x18010310 : External Debug Power/Reset Control Register (CL0 CR0)
    ExtDbgProcessoStatRegisterCl0Cr0_t extDbgProcessoStatRegisterCl0Cr0;                                    ///< 0x18010314 : External Debug Processor Status Register (CL0 CR0)
    uint8_t rsvd_R18010318[2536];                                                                           ///< 0x18010318 - 0x18010CFF : Reserved.
    uint32_t MIDR_CL0_CR0;                                                                                  ///< 0x18010D00 : MIDR (CL0 CR0)
    uint32_t CACHE_TYPE_CL0_CR0;                                                                            ///< 0x18010D04 : Cache Type Register (CL0 CR0)
    uint32_t TCM_TYPE_CL0_CR0;                                                                              ///< 0x18010D08 : TCM Type Register (CL0 CR0)
    uint32_t MIDR_ALIAS1_CL0_CR0;                                                                           ///< 0x18010D0C : MIDR Alias (CL0 CR0)
    uint32_t MPU_TYPE_CL0_CR0;                                                                              ///< 0x18010D10 : MPU type register (CL0 CR0)
    uint32_t MPROC_AFFINITY_CL0_CR0;                                                                        ///< 0x18010D14 : Multiprocessor Affinity Register (CL0 CR0)
    uint32_t REV_ID_CL0_CR0;                                                                                ///< 0x18010D18 : Revision ID Register (CL0 CR0)
    uint32_t MIDR_ALIAS2_CL0_CR0;                                                                           ///< 0x18010D1C : MIDR Alias (CL0 CR0)
    uint32_t PROC_FEAT0_CL0_CR0;                                                                            ///< 0x18010D20 : Processor Feature Register 0 (CL0 CR0)
    uint32_t PROC_FEAT1_CL0_CR0;                                                                            ///< 0x18010D24 : Processor Feature Register 1 (CL0 CR0)
    uint32_t DEBUG_FEAT_CL0_CR0;                                                                            ///< 0x18010D28 : Debug Feature Register 0 (CL0 CR0)
    uint32_t AUX_FEAT_CL0_CR0;                                                                              ///< 0x18010D2C : Auxiliary Feature Register 0 (CL0 CR0)
    uint32_t MEM_MDL_FEAT0_CL0_CR0;                                                                         ///< 0x18010D30 : Memory Model Feature Register 0 (CL0 CR0)
    uint32_t MEM_MDL_FEAT1_CL0_CR0;                                                                         ///< 0x18010D34 : Memory Model Feature Register 1 (CL0 CR0)
    uint32_t MEM_MDL_FEAT2_CL0_CR0;                                                                         ///< 0x18010D38 : Memory Model Feature Register 2 (CL0 CR0)
    uint32_t MEM_MDL_FEAT3_CL0_CR0;                                                                         ///< 0x18010D3C : Memory Model Feature Register 3 (CL0 CR0)
    uint32_t INSTR_SET_ATTR0_CL0_CR0;                                                                       ///< 0x18010D40 : Instruction Set Attribute Register 0 (CL0 CR0)
    uint32_t INSTR_SET_ATTR1_CL0_CR0;                                                                       ///< 0x18010D44 : Instruction Set Attribute Register 1 (CL0 CR0)
    uint32_t INSTR_SET_ATTR2_CL0_CR0;                                                                       ///< 0x18010D48 : Instruction Set Attribute Register 2 (CL0 CR0)
    uint32_t INSTR_SET_ATTR3_CL0_CR0;                                                                       ///< 0x18010D4C : Instruction Set Attribute Register 3 (CL0 CR0)
    uint32_t INSTR_SET_ATTR4_CL0_CR0;                                                                       ///< 0x18010D50 : Instruction Set Attribute Register 4 (CL0 CR0)
    uint32_t INSTR_SET_ATTR5_CL0_CR0;                                                                       ///< 0x18010D54 : Instruction Set Attribute Register 5 (CL0 CR0)
    uint8_t rsvd_R18010D58[584];                                                                            ///< 0x18010D58 - 0x18010F9F : Reserved.
    DbgClaimTagSetRegisterCl0Cr0_t dbgClaimTagSetRegisterCl0Cr0;                                            ///< 0x18010FA0 : Debug Claim Tag Set register (CL0 CR0)
    DbgClaimTagClrRegisterCl0Cr0_t dbgClaimTagClrRegisterCl0Cr0;                                            ///< 0x18010FA4 : Debug Claim Tag Clear register (CL0 CR0)
    uint8_t rsvd_R18010FA8[8];                                                                              ///< 0x18010FA8 - 0x18010FAF : Reserved.
    uint32_t KEY_CL0_CR0;                                                                                   ///< 0x18010FB0 : External Debug Lock Access Register (CL0 CR0)
    ExtDbgLockStatRegisterCl0Cr0_t extDbgLockStatRegisterCl0Cr0;                                            ///< 0x18010FB4 : External Debug Lock Status Register (CL0 CR0)
    DbgAuthentiStatRegisterCl0Cr0_t dbgAuthentiStatRegisterCl0Cr0;                                          ///< 0x18010FB8 : Debug Authentication Status register (CL0 CR0)
    uint8_t rsvd_R18010FBC[8];                                                                              ///< 0x18010FBC - 0x18010FC3 : Reserved.
    ExtDbgDeviceIdRegister1Cl0Cr0_t extDbgDeviceIdRegister1Cl0Cr0;                                          ///< 0x18010FC4 : External Debug Device ID register 1 (CL0 CR0)
    ExtDbgDeviceIdRegister0Cl0Cr0_t extDbgDeviceIdRegister0Cl0Cr0;                                          ///< 0x18010FC8 : External Debug Device ID register 0 (CL0 CR0)
    ExtDbgDeviceTypeRegisterCl0Cr0_t extDbgDeviceTypeRegisterCl0Cr0;                                        ///< 0x18010FCC : External Debug Device Type register (CL0 CR0)
    Dbgpidr4Cl0Cr0_t dbgpidr4Cl0Cr0;                                                                        ///< 0x18010FD0 : DBGPIDR4 (CL0 CR0)
    uint8_t rsvd_R18010FD4[12];                                                                             ///< 0x18010FD4 - 0x18010FDF : Reserved.
    Dbgpidr0Cl0Cr0_t dbgpidr0Cl0Cr0;                                                                        ///< 0x18010FE0 : DBGPIDR0 (CL0 CR0)
    Dbgpidr1Cl0Cr0_t dbgpidr1Cl0Cr0;                                                                        ///< 0x18010FE4 : DBGPIDR1 (CL0 CR0)
    Dbgpidr2Cl0Cr0_t dbgpidr2Cl0Cr0;                                                                        ///< 0x18010FE8 : DBGPIDR2 (CL0 CR0)
    Dbgpidr3Cl0Cr0_t dbgpidr3Cl0Cr0;                                                                        ///< 0x18010FEC : DBGPIDR3 (CL0 CR0)
    Dbgcidr0Cl0Cr0_t dbgcidr0Cl0Cr0;                                                                        ///< 0x18010FF0 : DBGCIDR0 (CL0 CR0)
    Dbgcidr1Cl0Cr0_t dbgcidr1Cl0Cr0;                                                                        ///< 0x18010FF4 : DBGCIDR1 (CL0 CR0)
    Dbgcidr2Cl0Cr0_t dbgcidr2Cl0Cr0;                                                                        ///< 0x18010FF8 : DBGCIDR2 (CL0 CR0)
    Dbgcidr3Cl0Cr0_t dbgcidr3Cl0Cr0;                                                                        ///< 0x18010FFC : DBGCIDR3 (CL0 CR0)
    uint32_t EVENTCOUNTERN_CL0_CR0;                                                                         ///< 0x18011000 : Performance Monitors Event Count Registers (CL0 CR0)
    uint8_t rsvd_R18011004[244];                                                                            ///< 0x18011004 - 0x180110F7 : Reserved.
    uint32_t CCNT_63_32__CL0_CR0;                                                                           ///< 0x180110F8 : Performance Monitors Cycle Counter High (CL0 CR0)
    uint32_t CCNT_31_0__CL0_CR0;                                                                            ///< 0x180110FC : Performance Monitors Cycle Counter Low (CL0 CR0)
    uint8_t rsvd_R18011100[768];                                                                            ///< 0x18011100 - 0x180113FF : Reserved.
    PerformaMonitorsEvtTypeRegisterCl0Cr0_t performaMonitorsEvtTypeRegisterCl0Cr0;                          ///< 0x18011400 : Performance Monitors Event Type Registers (CL0 CR0)
    uint8_t rsvd_R18011404[120];                                                                            ///< 0x18011404 - 0x1801147B : Reserved.
    PerformaMonitorsCycleCntrFilterRegisterCl0Cr0_t performaMonitorsCycleCntrFilterRegisterCl0Cr0;          ///< 0x1801147C : Performance Monitors Cycle Counter Filter Register (CL0 CR0)
    uint8_t rsvd_R18011480[1920];                                                                           ///< 0x18011480 - 0x18011BFF : Reserved.
    PerformaMonitorsCntEnSetRegisterCl0Cr0_t performaMonitorsCntEnSetRegisterCl0Cr0;                        ///< 0x18011C00 : Performance Monitors Count Enable Set register (CL0 CR0)
    uint8_t rsvd_R18011C04[28];                                                                             ///< 0x18011C04 - 0x18011C1F : Reserved.
    PerformaMonitorsCntEnClrRegisterCl0Cr0_t performaMonitorsCntEnClrRegisterCl0Cr0;                        ///< 0x18011C20 : Performance Monitors Count Enable Clear register (CL0 CR0)
    uint8_t rsvd_R18011C24[28];                                                                             ///< 0x18011C24 - 0x18011C3F : Reserved.
    PerformaMonitorsIntrEnSetRegisterCl0Cr0_t performaMonitorsIntrEnSetRegisterCl0Cr0;                      ///< 0x18011C40 : Performance Monitors Interrupt Enable Set register (CL0 CR0)
    uint8_t rsvd_R18011C44[28];                                                                             ///< 0x18011C44 - 0x18011C5F : Reserved.
    PerformaMonitorsIntrEnClrRegisterCl0Cr0_t performaMonitorsIntrEnClrRegisterCl0Cr0;                      ///< 0x18011C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR0)
    uint8_t rsvd_R18011C64[28];                                                                             ///< 0x18011C64 - 0x18011C7F : Reserved.
    PerformaMonitorsOflowFlagStatClrRegisterCl0_t performaMonitorsOflowFlagStatClrRegisterCl0;              ///< 0x18011C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR0)
    uint8_t rsvd_R18011C84[28];                                                                             ///< 0x18011C84 - 0x18011C9F : Reserved.
    PerformaMonitorsSwIncremenRegisterCl0Cr0_t performaMonitorsSwIncremenRegisterCl0Cr0;                    ///< 0x18011CA0 : Performance Monitors Software Increment register (CL0 CR0)
    uint8_t rsvd_R18011CA4[28];                                                                             ///< 0x18011CA4 - 0x18011CBF : Reserved.
    PerformaMonitorsOflowFlagStatSetRegisterCl0_t performaMonitorsOflowFlagStatSetRegisterCl0;              ///< 0x18011CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR0)
    uint8_t rsvd_R18011CC4[316];                                                                            ///< 0x18011CC4 - 0x18011DFF : Reserved.
    PerformaMonitorsCfgRegisterCl0Cr0_t performaMonitorsCfgRegisterCl0Cr0;                                  ///< 0x18011E00 : Performance Monitors Configuration Register (CL0 CR0)
    PerformaMonitorsCtrlRegisterCl0Cr0_t performaMonitorsCtrlRegisterCl0Cr0;                                ///< 0x18011E04 : Performance Monitors Control Register (CL0 CR0)
    UserEnRegisterCl0Cr0_t userEnRegisterCl0Cr0;                                                            ///< 0x18011E08 : User Enable Register (CL0 CR0)
    uint8_t rsvd_R18011E0C[20];                                                                             ///< 0x18011E0C - 0x18011E1F : Reserved.
    PerformaMonitorsCommonEvtIdentifiRegister0Cl0_t performaMonitorsCommonEvtIdentifiRegister0Cl0;          ///< 0x18011E20 : Performance Monitors Common Event Identification register 0 (CL0 CR0)
    PerformaMonitorsCommonEvtIdentifiRegister1Cl0_t performaMonitorsCommonEvtIdentifiRegister1Cl0;          ///< 0x18011E24 : Performance Monitors Common Event Identification register 1 (CL0 CR0)
    uint8_t rsvd_R18011E28[396];                                                                            ///< 0x18011E28 - 0x18011FB3 : Reserved.
    PerformaMonitorsLockStatRegisterCl0Cr0_t performaMonitorsLockStatRegisterCl0Cr0;                        ///< 0x18011FB4 : Performance Monitors Lock Status Register (CL0 CR0)
    PerformaMonitorsAuthentiStatRegisterCl0Cr0_t performaMonitorsAuthentiStatRegisterCl0Cr0;                ///< 0x18011FB8 : Performance Monitors Authentication Status register (CL0 CR0)
    PerformaMonitorsDeviceArchitecRegisterCl0Cr0_t performaMonitorsDeviceArchitecRegisterCl0Cr0;            ///< 0x18011FBC : Performance Monitors Device Architecture register (CL0 CR0)
    uint8_t rsvd_R18011FC0[12];                                                                             ///< 0x18011FC0 - 0x18011FCB : Reserved.
    PerformaMonitorsDeviceTypeRegisterCl0Cr0_t performaMonitorsDeviceTypeRegisterCl0Cr0;                    ///< 0x18011FCC : Performance Monitors Device Type register (CL0 CR0)
    Pmpidr4Cl0Cr0_t pmpidr4Cl0Cr0;                                                                          ///< 0x18011FD0 : PMPIDR4 (CL0 CR0)
    uint8_t rsvd_R18011FD4[12];                                                                             ///< 0x18011FD4 - 0x18011FDF : Reserved.
    Pmpidr0Cl0Cr0_t pmpidr0Cl0Cr0;                                                                          ///< 0x18011FE0 : PMPIDR0 (CL0 CR0)
    Pmpidr1Cl0Cr0_t pmpidr1Cl0Cr0;                                                                          ///< 0x18011FE4 : PMPIDR1 (CL0 CR0)
    Pmpidr2Cl0Cr0_t pmpidr2Cl0Cr0;                                                                          ///< 0x18011FE8 : PMPIDR2 (CL0 CR0)
    Pmpidr3Cl0Cr0_t pmpidr3Cl0Cr0;                                                                          ///< 0x18011FEC : PMPIDR3 (CL0 CR0)
    Pmcidr0Cl0Cr0_t pmcidr0Cl0Cr0;                                                                          ///< 0x18011FF0 : PMCIDR0 (CL0 CR0)
    Pmcidr1Cl0Cr0_t pmcidr1Cl0Cr0;                                                                          ///< 0x18011FF4 : PMCIDR1 (CL0 CR0)
    Pmcidr2Cl0Cr0_t pmcidr2Cl0Cr0;                                                                          ///< 0x18011FF8 : PMCIDR2 (CL0 CR0)
    Pmcidr3Cl0Cr0_t pmcidr3Cl0Cr0;                                                                          ///< 0x18011FFC : PMCIDR3 (CL0 CR0)
    uint32_t DBGDIDR_CL0_CR1;                                                                               ///< 0x18012000 : DBGDIDR (CL0 CR1)
    uint8_t rsvd_R18012004[20];                                                                             ///< 0x18012004 - 0x18012017 : Reserved.
    uint32_t DBGWFAR_CL0_CR1;                                                                               ///< 0x18012018 : DBGWFAR (CL0 CR1)
    uint32_t VECT_CATCH_CL0_CR1;                                                                            ///< 0x1801201C : Vector Catch Register (CL0 CR1)
    uint8_t rsvd_R18012020[96];                                                                             ///< 0x18012020 - 0x1801207F : Reserved.
    uint32_t UPDATEDTRRX_CL0_CR1;                                                                           ///< 0x18012080 : Debug Data Transfer Register, Receive (CL0 CR1)
    uint32_t ITR_CL0_CR1;                                                                                   ///< 0x18012084 : Instruction Transfer Register (CL0 CR1)
    ExtDbgStatAndCtrlRegisterCl0Cr1_t extDbgStatAndCtrlRegisterCl0Cr1;                                      ///< 0x18012088 : External Debug Status and Control Register (CL0 CR1)
    uint32_t RETURNDTRTX_CL0_CR1;                                                                           ///< 0x1801208C : Debug Data Transfer Register, Transmit (CL0 CR1)
    ExtDbgReserveCtrlRegisterCl0Cr1_t extDbgReserveCtrlRegisterCl0Cr1;                                      ///< 0x18012090 : External Debug Reserve Control Register (CL0 CR1)
    uint8_t rsvd_R18012094[108];                                                                            ///< 0x18012094 - 0x180120FF : Reserved.
    DbgBreakpoiValRegisterCl0Cr1_t dbgBreakpoiValRegisterCl0Cr1;                                            ///< 0x18012100 : Debug Breakpoint Value Registers (CL0 CR1)
    uint8_t rsvd_R18012104[60];                                                                             ///< 0x18012104 - 0x1801213F : Reserved.
    DbgBreakpoiCtrlRegisterCl0Cr1_t dbgBreakpoiCtrlRegisterCl0Cr1;                                          ///< 0x18012140 : Debug Breakpoint Control Registers (CL0 CR1)
    uint8_t rsvd_R18012144[60];                                                                             ///< 0x18012144 - 0x1801217F : Reserved.
    DbgWatchpoiValRegisterCl0Cr1_t dbgWatchpoiValRegisterCl0Cr1;                                            ///< 0x18012180 : Debug Watchpoint Value Registers (CL0 CR1)
    uint8_t rsvd_R18012184[60];                                                                             ///< 0x18012184 - 0x180121BF : Reserved.
    DbgWatchpoiCtrlRegisterCl0Cr1_t dbgWatchpoiCtrlRegisterCl0Cr1;                                          ///< 0x180121C0 : Debug Watchpoint Control Registers (CL0 CR1)
    uint8_t rsvd_R180121C4[332];                                                                            ///< 0x180121C4 - 0x1801230F : Reserved.
    ExtDbgPowerRstCtrlRegisterCl0Cr1_t extDbgPowerRstCtrlRegisterCl0Cr1;                                    ///< 0x18012310 : External Debug Power/Reset Control Register (CL0 CR1)
    ExtDbgProcessoStatRegisterCl0Cr1_t extDbgProcessoStatRegisterCl0Cr1;                                    ///< 0x18012314 : External Debug Processor Status Register (CL0 CR1)
    uint8_t rsvd_R18012318[2536];                                                                           ///< 0x18012318 - 0x18012CFF : Reserved.
    uint32_t MIDR_CL0_CR1;                                                                                  ///< 0x18012D00 : MIDR (CL0 CR1)
    uint32_t CACHE_TYPE_CL0_CR1;                                                                            ///< 0x18012D04 : Cache Type Register (CL0 CR1)
    uint32_t TCM_TYPE_CL0_CR1;                                                                              ///< 0x18012D08 : TCM Type Register (CL0 CR1)
    uint32_t MIDR_ALIAS1_CL0_CR1;                                                                           ///< 0x18012D0C : MIDR Alias (CL0 CR1)
    uint32_t MPU_TYPE_CL0_CR1;                                                                              ///< 0x18012D10 : MPU type register (CL0 CR1)
    uint32_t MPROC_AFFINITY_CL0_CR1;                                                                        ///< 0x18012D14 : Multiprocessor Affinity Register (CL0 CR1)
    uint32_t REV_ID_CL0_CR1;                                                                                ///< 0x18012D18 : Revision ID Register (CL0 CR1)
    uint32_t MIDR_ALIAS2_CL0_CR1;                                                                           ///< 0x18012D1C : MIDR Alias (CL0 CR1)
    uint32_t PROC_FEAT0_CL0_CR1;                                                                            ///< 0x18012D20 : Processor Feature Register 0 (CL0 CR1)
    uint32_t PROC_FEAT1_CL0_CR1;                                                                            ///< 0x18012D24 : Processor Feature Register 1 (CL0 CR1)
    uint32_t DEBUG_FEAT_CL0_CR1;                                                                            ///< 0x18012D28 : Debug Feature Register 0 (CL0 CR1)
    uint32_t AUX_FEAT_CL0_CR1;                                                                              ///< 0x18012D2C : Auxiliary Feature Register 0 (CL0 CR1)
    uint32_t MEM_MDL_FEAT0_CL0_CR1;                                                                         ///< 0x18012D30 : Memory Model Feature Register 0 (CL0 CR1)
    uint32_t MEM_MDL_FEAT1_CL0_CR1;                                                                         ///< 0x18012D34 : Memory Model Feature Register 1 (CL0 CR1)
    uint32_t MEM_MDL_FEAT2_CL0_CR1;                                                                         ///< 0x18012D38 : Memory Model Feature Register 2 (CL0 CR1)
    uint32_t MEM_MDL_FEAT3_CL0_CR1;                                                                         ///< 0x18012D3C : Memory Model Feature Register 3 (CL0 CR1)
    uint32_t INSTR_SET_ATTR0_CL0_CR1;                                                                       ///< 0x18012D40 : Instruction Set Attribute Register 0 (CL0 CR1)
    uint32_t INSTR_SET_ATTR1_CL0_CR1;                                                                       ///< 0x18012D44 : Instruction Set Attribute Register 1 (CL0 CR1)
    uint32_t INSTR_SET_ATTR2_CL0_CR1;                                                                       ///< 0x18012D48 : Instruction Set Attribute Register 2 (CL0 CR1)
    uint32_t INSTR_SET_ATTR3_CL0_CR1;                                                                       ///< 0x18012D4C : Instruction Set Attribute Register 3 (CL0 CR1)
    uint32_t INSTR_SET_ATTR4_CL0_CR1;                                                                       ///< 0x18012D50 : Instruction Set Attribute Register 4 (CL0 CR1)
    uint32_t INSTR_SET_ATTR5_CL0_CR1;                                                                       ///< 0x18012D54 : Instruction Set Attribute Register 5 (CL0 CR1)
    uint8_t rsvd_R18012D58[584];                                                                            ///< 0x18012D58 - 0x18012F9F : Reserved.
    DbgClaimTagSetRegisterCl0Cr1_t dbgClaimTagSetRegisterCl0Cr1;                                            ///< 0x18012FA0 : Debug Claim Tag Set register (CL0 CR1)
    DbgClaimTagClrRegisterCl0Cr1_t dbgClaimTagClrRegisterCl0Cr1;                                            ///< 0x18012FA4 : Debug Claim Tag Clear register (CL0 CR1)
    uint8_t rsvd_R18012FA8[8];                                                                              ///< 0x18012FA8 - 0x18012FAF : Reserved.
    uint32_t KEY_CL0_CR1;                                                                                   ///< 0x18012FB0 : External Debug Lock Access Register (CL0 CR1)
    ExtDbgLockStatRegisterCl0Cr1_t extDbgLockStatRegisterCl0Cr1;                                            ///< 0x18012FB4 : External Debug Lock Status Register (CL0 CR1)
    DbgAuthentiStatRegisterCl0Cr1_t dbgAuthentiStatRegisterCl0Cr1;                                          ///< 0x18012FB8 : Debug Authentication Status register (CL0 CR1)
    uint8_t rsvd_R18012FBC[8];                                                                              ///< 0x18012FBC - 0x18012FC3 : Reserved.
    ExtDbgDeviceIdRegister1Cl0Cr1_t extDbgDeviceIdRegister1Cl0Cr1;                                          ///< 0x18012FC4 : External Debug Device ID register 1 (CL0 CR1)
    ExtDbgDeviceIdRegister0Cl0Cr1_t extDbgDeviceIdRegister0Cl0Cr1;                                          ///< 0x18012FC8 : External Debug Device ID register 0 (CL0 CR1)
    ExtDbgDeviceTypeRegisterCl0Cr1_t extDbgDeviceTypeRegisterCl0Cr1;                                        ///< 0x18012FCC : External Debug Device Type register (CL0 CR1)
    Dbgpidr4Cl0Cr1_t dbgpidr4Cl0Cr1;                                                                        ///< 0x18012FD0 : DBGPIDR4 (CL0 CR1)
    uint8_t rsvd_R18012FD4[12];                                                                             ///< 0x18012FD4 - 0x18012FDF : Reserved.
    Dbgpidr0Cl0Cr1_t dbgpidr0Cl0Cr1;                                                                        ///< 0x18012FE0 : DBGPIDR0 (CL0 CR1)
    Dbgpidr1Cl0Cr1_t dbgpidr1Cl0Cr1;                                                                        ///< 0x18012FE4 : DBGPIDR1 (CL0 CR1)
    Dbgpidr2Cl0Cr1_t dbgpidr2Cl0Cr1;                                                                        ///< 0x18012FE8 : DBGPIDR2 (CL0 CR1)
    Dbgpidr3Cl0Cr1_t dbgpidr3Cl0Cr1;                                                                        ///< 0x18012FEC : DBGPIDR3 (CL0 CR1)
    Dbgcidr0Cl0Cr1_t dbgcidr0Cl0Cr1;                                                                        ///< 0x18012FF0 : DBGCIDR0 (CL0 CR1)
    Dbgcidr1Cl0Cr1_t dbgcidr1Cl0Cr1;                                                                        ///< 0x18012FF4 : DBGCIDR1 (CL0 CR1)
    Dbgcidr2Cl0Cr1_t dbgcidr2Cl0Cr1;                                                                        ///< 0x18012FF8 : DBGCIDR2 (CL0 CR1)
    Dbgcidr3Cl0Cr1_t dbgcidr3Cl0Cr1;                                                                        ///< 0x18012FFC : DBGCIDR3 (CL0 CR1)
    uint32_t EVENTCOUNTERN_CL0_CR1;                                                                         ///< 0x18013000 : Performance Monitors Event Count Registers (CL0 CR1)
    uint8_t rsvd_R18013004[244];                                                                            ///< 0x18013004 - 0x180130F7 : Reserved.
    uint32_t CCNT_63_32__CL0_CR1;                                                                           ///< 0x180130F8 : Performance Monitors Cycle Counter High (CL0 CR1)
    uint32_t CCNT_31_0__CL0_CR1;                                                                            ///< 0x180130FC : Performance Monitors Cycle Counter Low (CL0 CR1)
    uint8_t rsvd_R18013100[768];                                                                            ///< 0x18013100 - 0x180133FF : Reserved.
    PerformaMonitorsEvtTypeRegisterCl0Cr1_t performaMonitorsEvtTypeRegisterCl0Cr1;                          ///< 0x18013400 : Performance Monitors Event Type Registers (CL0 CR1)
    uint8_t rsvd_R18013404[120];                                                                            ///< 0x18013404 - 0x1801347B : Reserved.
    PerformaMonitorsCycleCntrFilterRegisterCl0Cr1_t performaMonitorsCycleCntrFilterRegisterCl0Cr1;          ///< 0x1801347C : Performance Monitors Cycle Counter Filter Register (CL0 CR1)
    uint8_t rsvd_R18013480[1920];                                                                           ///< 0x18013480 - 0x18013BFF : Reserved.
    PerformaMonitorsCntEnSetRegisterCl0Cr1_t performaMonitorsCntEnSetRegisterCl0Cr1;                        ///< 0x18013C00 : Performance Monitors Count Enable Set register (CL0 CR1)
    uint8_t rsvd_R18013C04[28];                                                                             ///< 0x18013C04 - 0x18013C1F : Reserved.
    PerformaMonitorsCntEnClrRegisterCl0Cr1_t performaMonitorsCntEnClrRegisterCl0Cr1;                        ///< 0x18013C20 : Performance Monitors Count Enable Clear register (CL0 CR1)
    uint8_t rsvd_R18013C24[28];                                                                             ///< 0x18013C24 - 0x18013C3F : Reserved.
    PerformaMonitorsIntrEnSetRegisterCl0Cr1_t performaMonitorsIntrEnSetRegisterCl0Cr1;                      ///< 0x18013C40 : Performance Monitors Interrupt Enable Set register (CL0 CR1)
    uint8_t rsvd_R18013C44[28];                                                                             ///< 0x18013C44 - 0x18013C5F : Reserved.
    PerformaMonitorsIntrEnClrRegisterCl0Cr1_t performaMonitorsIntrEnClrRegisterCl0Cr1;                      ///< 0x18013C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR1)
    uint8_t rsvd_R18013C64[28];                                                                             ///< 0x18013C64 - 0x18013C7F : Reserved.
    PerformaMonitorsOflowFlagStatClrRegisterCl0_8995_t performaMonitorsOflowFlagStatClrRegisterCl0_8995;    ///< 0x18013C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR1)
    uint8_t rsvd_R18013C84[28];                                                                             ///< 0x18013C84 - 0x18013C9F : Reserved.
    PerformaMonitorsSwIncremenRegisterCl0Cr1_t performaMonitorsSwIncremenRegisterCl0Cr1;                    ///< 0x18013CA0 : Performance Monitors Software Increment register (CL0 CR1)
    uint8_t rsvd_R18013CA4[28];                                                                             ///< 0x18013CA4 - 0x18013CBF : Reserved.
    PerformaMonitorsOflowFlagStatSetRegisterCl0_8997_t performaMonitorsOflowFlagStatSetRegisterCl0_8997;    ///< 0x18013CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR1)
    uint8_t rsvd_R18013CC4[316];                                                                            ///< 0x18013CC4 - 0x18013DFF : Reserved.
    PerformaMonitorsCfgRegisterCl0Cr1_t performaMonitorsCfgRegisterCl0Cr1;                                  ///< 0x18013E00 : Performance Monitors Configuration Register (CL0 CR1)
    PerformaMonitorsCtrlRegisterCl0Cr1_t performaMonitorsCtrlRegisterCl0Cr1;                                ///< 0x18013E04 : Performance Monitors Control Register (CL0 CR1)
    UserEnRegisterCl0Cr1_t userEnRegisterCl0Cr1;                                                            ///< 0x18013E08 : User Enable Register (CL0 CR1)
    uint8_t rsvd_R18013E0C[20];                                                                             ///< 0x18013E0C - 0x18013E1F : Reserved.
    PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9001_t performaMonitorsCommonEvtIdentifiRegister0Cl0_9001;///< 0x18013E20 : Performance Monitors Common Event Identification register 0 (CL0 CR1)
    PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9002_t performaMonitorsCommonEvtIdentifiRegister1Cl0_9002;///< 0x18013E24 : Performance Monitors Common Event Identification register 1 (CL0 CR1)
    uint8_t rsvd_R18013E28[396];                                                                            ///< 0x18013E28 - 0x18013FB3 : Reserved.
    PerformaMonitorsLockStatRegisterCl0Cr1_t performaMonitorsLockStatRegisterCl0Cr1;                        ///< 0x18013FB4 : Performance Monitors Lock Status Register (CL0 CR1)
    PerformaMonitorsAuthentiStatRegisterCl0Cr1_t performaMonitorsAuthentiStatRegisterCl0Cr1;                ///< 0x18013FB8 : Performance Monitors Authentication Status register (CL0 CR1)
    PerformaMonitorsDeviceArchitecRegisterCl0Cr1_t performaMonitorsDeviceArchitecRegisterCl0Cr1;            ///< 0x18013FBC : Performance Monitors Device Architecture register (CL0 CR1)
    uint8_t rsvd_R18013FC0[12];                                                                             ///< 0x18013FC0 - 0x18013FCB : Reserved.
    PerformaMonitorsDeviceTypeRegisterCl0Cr1_t performaMonitorsDeviceTypeRegisterCl0Cr1;                    ///< 0x18013FCC : Performance Monitors Device Type register (CL0 CR1)
    Pmpidr4Cl0Cr1_t pmpidr4Cl0Cr1;                                                                          ///< 0x18013FD0 : PMPIDR4 (CL0 CR1)
    uint8_t rsvd_R18013FD4[12];                                                                             ///< 0x18013FD4 - 0x18013FDF : Reserved.
    Pmpidr0Cl0Cr1_t pmpidr0Cl0Cr1;                                                                          ///< 0x18013FE0 : PMPIDR0 (CL0 CR1)
    Pmpidr1Cl0Cr1_t pmpidr1Cl0Cr1;                                                                          ///< 0x18013FE4 : PMPIDR1 (CL0 CR1)
    Pmpidr2Cl0Cr1_t pmpidr2Cl0Cr1;                                                                          ///< 0x18013FE8 : PMPIDR2 (CL0 CR1)
    Pmpidr3Cl0Cr1_t pmpidr3Cl0Cr1;                                                                          ///< 0x18013FEC : PMPIDR3 (CL0 CR1)
    Pmcidr0Cl0Cr1_t pmcidr0Cl0Cr1;                                                                          ///< 0x18013FF0 : PMCIDR0 (CL0 CR1)
    Pmcidr1Cl0Cr1_t pmcidr1Cl0Cr1;                                                                          ///< 0x18013FF4 : PMCIDR1 (CL0 CR1)
    Pmcidr2Cl0Cr1_t pmcidr2Cl0Cr1;                                                                          ///< 0x18013FF8 : PMCIDR2 (CL0 CR1)
    Pmcidr3Cl0Cr1_t pmcidr3Cl0Cr1;                                                                          ///< 0x18013FFC : PMCIDR3 (CL0 CR1)
    uint32_t DBGDIDR_CL0_CR2;                                                                               ///< 0x18014000 : DBGDIDR (CL0 CR2)
    uint8_t rsvd_R18014004[20];                                                                             ///< 0x18014004 - 0x18014017 : Reserved.
    uint32_t DBGWFAR_CL0_CR2;                                                                               ///< 0x18014018 : DBGWFAR (CL0 CR2)
    uint32_t VECT_CATCH_CL0_CR2;                                                                            ///< 0x1801401C : Vector Catch Register (CL0 CR2)
    uint8_t rsvd_R18014020[96];                                                                             ///< 0x18014020 - 0x1801407F : Reserved.
    uint32_t UPDATEDTRRX_CL0_CR2;                                                                           ///< 0x18014080 : Debug Data Transfer Register, Receive (CL0 CR2)
    uint32_t ITR_CL0_CR2;                                                                                   ///< 0x18014084 : Program Counter Sampling Register (CL0 CR2)
    ExtDbgStatAndCtrlRegisterCl0Cr2_t extDbgStatAndCtrlRegisterCl0Cr2;                                      ///< 0x18014088 : External Debug Status and Control Register (CL0 CR2)
    uint32_t RETURNDTRTX_CL0_CR2;                                                                           ///< 0x1801408C : Debug Data Transfer Register, Transmit (CL0 CR2)
    ExtDbgReserveCtrlRegisterCl0Cr2_t extDbgReserveCtrlRegisterCl0Cr2;                                      ///< 0x18014090 : External Debug Reserve Control Register (CL0 CR2)
    uint8_t rsvd_R18014094[108];                                                                            ///< 0x18014094 - 0x180140FF : Reserved.
    DbgBreakpoiValRegisterCl0Cr2_t dbgBreakpoiValRegisterCl0Cr2;                                            ///< 0x18014100 : Debug Breakpoint Value Registers (CL0 CR2)
    uint8_t rsvd_R18014104[60];                                                                             ///< 0x18014104 - 0x1801413F : Reserved.
    DbgBreakpoiCtrlRegisterCl0Cr2_t dbgBreakpoiCtrlRegisterCl0Cr2;                                          ///< 0x18014140 : Debug Breakpoint Control Registers (CL0 CR2)
    uint8_t rsvd_R18014144[60];                                                                             ///< 0x18014144 - 0x1801417F : Reserved.
    DbgWatchpoiValRegisterCl0Cr2_t dbgWatchpoiValRegisterCl0Cr2;                                            ///< 0x18014180 : Debug Watchpoint Value Registers (CL0 CR2)
    uint8_t rsvd_R18014184[60];                                                                             ///< 0x18014184 - 0x180141BF : Reserved.
    DbgWatchpoiCtrlRegisterCl0Cr2_t dbgWatchpoiCtrlRegisterCl0Cr2;                                          ///< 0x180141C0 : Debug Watchpoint Control Registers (CL0 CR2)
    uint8_t rsvd_R180141C4[332];                                                                            ///< 0x180141C4 - 0x1801430F : Reserved.
    ExtDbgPowerRstCtrlRegisterCl0Cr2_t extDbgPowerRstCtrlRegisterCl0Cr2;                                    ///< 0x18014310 : External Debug Power/Reset Control Register (CL0 CR2)
    ExtDbgProcessoStatRegisterCl0Cr2_t extDbgProcessoStatRegisterCl0Cr2;                                    ///< 0x18014314 : External Debug Processor Status Register (CL0 CR2)
    uint8_t rsvd_R18014318[2536];                                                                           ///< 0x18014318 - 0x18014CFF : Reserved.
    uint32_t MIDR_CL0_CR2;                                                                                  ///< 0x18014D00 : MIDR (CL0 CR2)
    uint32_t CACHE_TYPE_CL0_CR2;                                                                            ///< 0x18014D04 : Cache Type Register (CL0 CR2)
    uint32_t TCM_TYPE_CL0_CR2;                                                                              ///< 0x18014D08 : TCM Type Register (CL0 CR2)
    uint32_t MIDR_ALIAS1_CL0_CR2;                                                                           ///< 0x18014D0C : MIDR Alias (CL0 CR2)
    uint32_t MPU_TYPE_CL0_CR2;                                                                              ///< 0x18014D10 : MPU type register (CL0 CR2)
    uint32_t MPROC_AFFINITY_CL0_CR2;                                                                        ///< 0x18014D14 : Multiprocessor Affinity Register (CL0 CR2)
    uint32_t REV_ID_CL0_CR2;                                                                                ///< 0x18014D18 : Revision ID Register (CL0 CR2)
    uint32_t MIDR_ALIAS2_CL0_CR2;                                                                           ///< 0x18014D1C : MIDR Alias (CL0 CR2)
    uint32_t PROC_FEAT0_CL0_CR2;                                                                            ///< 0x18014D20 : Processor Feature Register 0 (CL0 CR2)
    uint32_t PROC_FEAT1_CL0_CR2;                                                                            ///< 0x18014D24 : Processor Feature Register 1 (CL0 CR2)
    uint32_t DEBUG_FEAT_CL0_CR2;                                                                            ///< 0x18014D28 : Debug Feature Register 0 (CL0 CR2)
    uint32_t AUX_FEAT_CL0_CR2;                                                                              ///< 0x18014D2C : Auxiliary Feature Register 0 (CL0 CR2)
    uint32_t MEM_MDL_FEAT0_CL0_CR2;                                                                         ///< 0x18014D30 : Memory Model Feature Register 0 (CL0 CR2)
    uint32_t MEM_MDL_FEAT1_CL0_CR2;                                                                         ///< 0x18014D34 : Memory Model Feature Register 1 (CL0 CR2)
    uint32_t MEM_MDL_FEAT2_CL0_CR2;                                                                         ///< 0x18014D38 : Memory Model Feature Register 2 (CL0 CR2)
    uint32_t MEM_MDL_FEAT3_CL0_CR2;                                                                         ///< 0x18014D3C : Memory Model Feature Register 3 (CL0 CR2)
    uint32_t INSTR_SET_ATTR0_CL0_CR2;                                                                       ///< 0x18014D40 : Instruction Set Attribute Register 0 (CL0 CR2)
    uint32_t INSTR_SET_ATTR1_CL0_CR2;                                                                       ///< 0x18014D44 : Instruction Set Attribute Register 1 (CL0 CR2)
    uint32_t INSTR_SET_ATTR2_CL0_CR2;                                                                       ///< 0x18014D48 : Instruction Set Attribute Register 2 (CL0 CR2)
    uint32_t INSTR_SET_ATTR3_CL0_CR2;                                                                       ///< 0x18014D4C : Instruction Set Attribute Register 3 (CL0 CR2)
    uint32_t INSTR_SET_ATTR4_CL0_CR2;                                                                       ///< 0x18014D50 : Instruction Set Attribute Register 4 (CL0 CR2)
    uint32_t INSTR_SET_ATTR5_CL0_CR2;                                                                       ///< 0x18014D54 : Instruction Set Attribute Register 5 (CL0 CR2)
    uint8_t rsvd_R18014D58[584];                                                                            ///< 0x18014D58 - 0x18014F9F : Reserved.
    DbgClaimTagSetRegisterCl0Cr2_t dbgClaimTagSetRegisterCl0Cr2;                                            ///< 0x18014FA0 : Debug Claim Tag Set register (CL0 CR2)
    DbgClaimTagClrRegisterCl0Cr2_t dbgClaimTagClrRegisterCl0Cr2;                                            ///< 0x18014FA4 : Debug Claim Tag Clear register (CL0 CR2)
    uint8_t rsvd_R18014FA8[8];                                                                              ///< 0x18014FA8 - 0x18014FAF : Reserved.
    uint32_t KEY_CL0_CR2;                                                                                   ///< 0x18014FB0 : External Debug Lock Access Register (CL0 CR2)
    ExtDbgLockStatRegisterCl0Cr2_t extDbgLockStatRegisterCl0Cr2;                                            ///< 0x18014FB4 : External Debug Lock Status Register (CL0 CR2)
    DbgAuthentiStatRegisterCl0Cr2_t dbgAuthentiStatRegisterCl0Cr2;                                          ///< 0x18014FB8 : Debug Authentication Status register (CL0 CR2)
    uint8_t rsvd_R18014FBC[8];                                                                              ///< 0x18014FBC - 0x18014FC3 : Reserved.
    ExtDbgDeviceIdRegister1Cl0Cr2_t extDbgDeviceIdRegister1Cl0Cr2;                                          ///< 0x18014FC4 : External Debug Device ID register 1 (CL0 CR2)
    ExtDbgDeviceIdRegister0Cl0Cr2_t extDbgDeviceIdRegister0Cl0Cr2;                                          ///< 0x18014FC8 : External Debug Device ID register 0 (CL0 CR2)
    ExtDbgDeviceTypeRegisterCl0Cr2_t extDbgDeviceTypeRegisterCl0Cr2;                                        ///< 0x18014FCC : External Debug Device Type register (CL0 CR2)
    Dbgpidr4Cl0Cr2_t dbgpidr4Cl0Cr2;                                                                        ///< 0x18014FD0 : DBGPIDR4 (CL0 CR2)
    uint8_t rsvd_R18014FD4[12];                                                                             ///< 0x18014FD4 - 0x18014FDF : Reserved.
    Dbgpidr0Cl0Cr2_t dbgpidr0Cl0Cr2;                                                                        ///< 0x18014FE0 : DBGPIDR0 (CL0 CR2)
    Dbgpidr1Cl0Cr2_t dbgpidr1Cl0Cr2;                                                                        ///< 0x18014FE4 : DBGPIDR1 (CL0 CR2)
    Dbgpidr2Cl0Cr2_t dbgpidr2Cl0Cr2;                                                                        ///< 0x18014FE8 : DBGPIDR2 (CL0 CR2)
    Dbgpidr3Cl0Cr2_t dbgpidr3Cl0Cr2;                                                                        ///< 0x18014FEC : DBGPIDR3 (CL0 CR2)
    Dbgcidr0Cl0Cr2_t dbgcidr0Cl0Cr2;                                                                        ///< 0x18014FF0 : DBGCIDR0 (CL0 CR2)
    Dbgcidr1Cl0Cr2_t dbgcidr1Cl0Cr2;                                                                        ///< 0x18014FF4 : DBGCIDR1 (CL0 CR2)
    Dbgcidr2Cl0Cr2_t dbgcidr2Cl0Cr2;                                                                        ///< 0x18014FF8 : DBGCIDR2 (CL0 CR2)
    Dbgcidr3Cl0Cr2_t dbgcidr3Cl0Cr2;                                                                        ///< 0x18014FFC : DBGCIDR3 (CL0 CR2)
    uint32_t EVENTCOUNTERN_CL0_CR2;                                                                         ///< 0x18015000 : Performance Monitors Event Count Registers (CL0 CR2)
    uint8_t rsvd_R18015004[244];                                                                            ///< 0x18015004 - 0x180150F7 : Reserved.
    uint32_t CCNT_63_32__CL0_CR2;                                                                           ///< 0x180150F8 : Performance Monitors Cycle Counter High (CL0 CR2)
    uint32_t CCNT_31_0__CL0_CR2;                                                                            ///< 0x180150FC : Performance Monitors Cycle Counter Low (CL0 CR2)
    uint8_t rsvd_R18015100[768];                                                                            ///< 0x18015100 - 0x180153FF : Reserved.
    PerformaMonitorsEvtTypeRegisterCl0Cr2_t performaMonitorsEvtTypeRegisterCl0Cr2;                          ///< 0x18015400 : Performance Monitors Event Type Registers (CL0 CR2)
    uint8_t rsvd_R18015404[120];                                                                            ///< 0x18015404 - 0x1801547B : Reserved.
    PerformaMonitorsCycleCntrFilterRegisterCl0Cr2_t performaMonitorsCycleCntrFilterRegisterCl0Cr2;          ///< 0x1801547C : Performance Monitors Cycle Counter Filter Register (CL0 CR2)
    uint8_t rsvd_R18015480[1920];                                                                           ///< 0x18015480 - 0x18015BFF : Reserved.
    PerformaMonitorsCntEnSetRegisterCl0Cr2_t performaMonitorsCntEnSetRegisterCl0Cr2;                        ///< 0x18015C00 : Performance Monitors Count Enable Set register (CL0 CR2)
    uint8_t rsvd_R18015C04[28];                                                                             ///< 0x18015C04 - 0x18015C1F : Reserved.
    PerformaMonitorsCntEnClrRegisterCl0Cr2_t performaMonitorsCntEnClrRegisterCl0Cr2;                        ///< 0x18015C20 : Performance Monitors Count Enable Clear register (CL0 CR2)
    uint8_t rsvd_R18015C24[28];                                                                             ///< 0x18015C24 - 0x18015C3F : Reserved.
    PerformaMonitorsIntrEnSetRegisterCl0Cr2_t performaMonitorsIntrEnSetRegisterCl0Cr2;                      ///< 0x18015C40 : Performance Monitors Interrupt Enable Set register (CL0 CR2)
    uint8_t rsvd_R18015C44[28];                                                                             ///< 0x18015C44 - 0x18015C5F : Reserved.
    PerformaMonitorsIntrEnClrRegisterCl0Cr2_t performaMonitorsIntrEnClrRegisterCl0Cr2;                      ///< 0x18015C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR2)
    uint8_t rsvd_R18015C64[28];                                                                             ///< 0x18015C64 - 0x18015C7F : Reserved.
    PerformaMonitorsOflowFlagStatClrRegisterCl0_9078_t performaMonitorsOflowFlagStatClrRegisterCl0_9078;    ///< 0x18015C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR2)
    uint8_t rsvd_R18015C84[28];                                                                             ///< 0x18015C84 - 0x18015C9F : Reserved.
    PerformaMonitorsSwIncremenRegisterCl0Cr2_t performaMonitorsSwIncremenRegisterCl0Cr2;                    ///< 0x18015CA0 : Performance Monitors Software Increment register (CL0 CR2)
    uint8_t rsvd_R18015CA4[28];                                                                             ///< 0x18015CA4 - 0x18015CBF : Reserved.
    PerformaMonitorsOflowFlagStatSetRegisterCl0_9080_t performaMonitorsOflowFlagStatSetRegisterCl0_9080;    ///< 0x18015CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR2)
    uint8_t rsvd_R18015CC4[316];                                                                            ///< 0x18015CC4 - 0x18015DFF : Reserved.
    PerformaMonitorsCfgRegisterCl0Cr2_t performaMonitorsCfgRegisterCl0Cr2;                                  ///< 0x18015E00 : Performance Monitors Configuration Register (CL0 CR2)
    PerformaMonitorsCtrlRegisterCl0Cr2_t performaMonitorsCtrlRegisterCl0Cr2;                                ///< 0x18015E04 : Performance Monitors Control Register (CL0 CR2)
    UserEnRegisterCl0Cr2_t userEnRegisterCl0Cr2;                                                            ///< 0x18015E08 : User Enable Register (CL0 CR2)
    uint8_t rsvd_R18015E0C[20];                                                                             ///< 0x18015E0C - 0x18015E1F : Reserved.
    PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9084_t performaMonitorsCommonEvtIdentifiRegister0Cl0_9084;///< 0x18015E20 : Performance Monitors Common Event Identification register 0 (CL0 CR2)
    PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9085_t performaMonitorsCommonEvtIdentifiRegister1Cl0_9085;///< 0x18015E24 : Performance Monitors Common Event Identification register 1 (CL0 CR2)
    uint8_t rsvd_R18015E28[396];                                                                            ///< 0x18015E28 - 0x18015FB3 : Reserved.
    PerformaMonitorsLockStatRegisterCl0Cr2_t performaMonitorsLockStatRegisterCl0Cr2;                        ///< 0x18015FB4 : Performance Monitors Lock Status Register (CL0 CR2)
    PerformaMonitorsAuthentiStatRegisterCl0Cr2_t performaMonitorsAuthentiStatRegisterCl0Cr2;                ///< 0x18015FB8 : Performance Monitors Authentication Status register (CL0 CR2)
    PerformaMonitorsDeviceArchitecRegisterCl0Cr2_t performaMonitorsDeviceArchitecRegisterCl0Cr2;            ///< 0x18015FBC : Performance Monitors Device Architecture register (CL0 CR2)
    uint8_t rsvd_R18015FC0[12];                                                                             ///< 0x18015FC0 - 0x18015FCB : Reserved.
    PerformaMonitorsDeviceTypeRegisterCl0Cr2_t performaMonitorsDeviceTypeRegisterCl0Cr2;                    ///< 0x18015FCC : Performance Monitors Device Type register (CL0 CR2)
    Pmpidr4Cl0Cr2_t pmpidr4Cl0Cr2;                                                                          ///< 0x18015FD0 : PMPIDR4 (CL0 CR2)
    uint8_t rsvd_R18015FD4[12];                                                                             ///< 0x18015FD4 - 0x18015FDF : Reserved.
    Pmpidr0Cl0Cr2_t pmpidr0Cl0Cr2;                                                                          ///< 0x18015FE0 : PMPIDR0 (CL0 CR2)
    Pmpidr1Cl0Cr2_t pmpidr1Cl0Cr2;                                                                          ///< 0x18015FE4 : PMPIDR1 (CL0 CR2)
    Pmpidr2Cl0Cr2_t pmpidr2Cl0Cr2;                                                                          ///< 0x18015FE8 : PMPIDR2 (CL0 CR2)
    Pmpidr3Cl0Cr2_t pmpidr3Cl0Cr2;                                                                          ///< 0x18015FEC : PMPIDR3 (CL0 CR2)
    Pmcidr0Cl0Cr2_t pmcidr0Cl0Cr2;                                                                          ///< 0x18015FF0 : PMCIDR0 (CL0 CR2)
    Pmcidr1Cl0Cr2_t pmcidr1Cl0Cr2;                                                                          ///< 0x18015FF4 : PMCIDR1 (CL0 CR2)
    Pmcidr2Cl0Cr2_t pmcidr2Cl0Cr2;                                                                          ///< 0x18015FF8 : PMCIDR2 (CL0 CR2)
    Pmcidr3Cl0Cr2_t pmcidr3Cl0Cr2;                                                                          ///< 0x18015FFC : PMCIDR3 (CL0 CR2)
    uint32_t DBGDIDR_CL0_CR3;                                                                               ///< 0x18016000 : DBGDIDR (CL0 CR3)
    uint8_t rsvd_R18016004[20];                                                                             ///< 0x18016004 - 0x18016017 : Reserved.
    uint32_t DBGWFAR_CL0_CR3;                                                                               ///< 0x18016018 : DBGWFAR (CL0 CR3)
    uint32_t VECT_CATCH_CL0_CR3;                                                                            ///< 0x1801601C : Vector Catch Register (CL0 CR3)
    uint8_t rsvd_R18016020[96];                                                                             ///< 0x18016020 - 0x1801607F : Reserved.
    uint32_t UPDATEDTRRX_CL0_CR3;                                                                           ///< 0x18016080 : Debug Data Transfer Register, Receive (CL0 CR3)
    uint32_t ITR_CL0_CR3;                                                                                   ///< 0x18016084 : Instruction Transfer Register (CL0 CR3)
    ExtDbgStatAndCtrlRegisterCl0Cr3_t extDbgStatAndCtrlRegisterCl0Cr3;                                      ///< 0x18016088 : External Debug Status and Control Register (CL0 CR3)
    uint32_t RETURNDTRTX_CL0_CR3;                                                                           ///< 0x1801608C : Debug Data Transfer Register, Transmit (CL0 CR3)
    ExtDbgReserveCtrlRegisterCl0Cr3_t extDbgReserveCtrlRegisterCl0Cr3;                                      ///< 0x18016090 : External Debug Reserve Control Register (CL0 CR3)
    uint8_t rsvd_R18016094[108];                                                                            ///< 0x18016094 - 0x180160FF : Reserved.
    DbgBreakpoiValRegisterCl0Cr3_t dbgBreakpoiValRegisterCl0Cr3;                                            ///< 0x18016100 : Debug Breakpoint Value Registers (CL0 CR3)
    uint8_t rsvd_R18016104[60];                                                                             ///< 0x18016104 - 0x1801613F : Reserved.
    DbgBreakpoiCtrlRegisterCl0Cr3_t dbgBreakpoiCtrlRegisterCl0Cr3;                                          ///< 0x18016140 : Debug Breakpoint Control Registers (CL0 CR3)
    uint8_t rsvd_R18016144[60];                                                                             ///< 0x18016144 - 0x1801617F : Reserved.
    DbgWatchpoiValRegisterCl0Cr3_t dbgWatchpoiValRegisterCl0Cr3;                                            ///< 0x18016180 : Debug Watchpoint Value Registers (CL0 CR3)
    uint8_t rsvd_R18016184[60];                                                                             ///< 0x18016184 - 0x180161BF : Reserved.
    DbgWatchpoiCtrlRegisterCl0Cr3_t dbgWatchpoiCtrlRegisterCl0Cr3;                                          ///< 0x180161C0 : Debug Watchpoint Control Registers (CL0 CR3)
    uint8_t rsvd_R180161C4[332];                                                                            ///< 0x180161C4 - 0x1801630F : Reserved.
    ExtDbgPowerRstCtrlRegisterCl0Cr3_t extDbgPowerRstCtrlRegisterCl0Cr3;                                    ///< 0x18016310 : External Debug Power/Reset Control Register (CL0 CR3)
    ExtDbgProcessoStatRegisterCl0Cr3_t extDbgProcessoStatRegisterCl0Cr3;                                    ///< 0x18016314 : External Debug Processor Status Register (CL0 CR3)
    uint8_t rsvd_R18016318[2536];                                                                           ///< 0x18016318 - 0x18016CFF : Reserved.
    uint32_t MIDR_CL0_CR3;                                                                                  ///< 0x18016D00 : MIDR (CL0 CR3)
    uint32_t CACHE_TYPE_CL0_CR3;                                                                            ///< 0x18016D04 : Cache Type Register (CL0 CR3)
    uint32_t TCM_TYPE_CL0_CR3;                                                                              ///< 0x18016D08 : TCM Type Register (CL0 CR3)
    uint32_t MIDR_ALIAS1_CL0_CR3;                                                                           ///< 0x18016D0C : MIDR Alias (CL0 CR3)
    uint32_t MPU_TYPE_CL0_CR3;                                                                              ///< 0x18016D10 : MPU type register (CL0 CR3)
    uint32_t MPROC_AFFINITY_CL0_CR3;                                                                        ///< 0x18016D14 : Multiprocessor Affinity Register (CL0 CR3)
    uint32_t REV_ID_CL0_CR3;                                                                                ///< 0x18016D18 : Revision ID Register (CL0 CR3)
    uint32_t MIDR_ALIAS2_CL0_CR3;                                                                           ///< 0x18016D1C : MIDR Alias (CL0 CR3)
    uint32_t PROC_FEAT0_CL0_CR3;                                                                            ///< 0x18016D20 : Processor Feature Register 0 (CL0 CR3)
    uint32_t PROC_FEAT1_CL0_CR3;                                                                            ///< 0x18016D24 : Processor Feature Register 1 (CL0 CR3)
    uint32_t DEBUG_FEAT_CL0_CR3;                                                                            ///< 0x18016D28 : Debug Feature Register 0 (CL0 CR3)
    uint32_t AUX_FEAT_CL0_CR3;                                                                              ///< 0x18016D2C : Auxiliary Feature Register 0 (CL0 CR3)
    uint32_t MEM_MDL_FEAT0_CL0_CR3;                                                                         ///< 0x18016D30 : Memory Model Feature Register 0 (CL0 CR3)
    uint32_t MEM_MDL_FEAT1_CL0_CR3;                                                                         ///< 0x18016D34 : Memory Model Feature Register 1 (CL0 CR3)
    uint32_t MEM_MDL_FEAT2_CL0_CR3;                                                                         ///< 0x18016D38 : Memory Model Feature Register 2 (CL0 CR3)
    uint32_t MEM_MDL_FEAT3_CL0_CR3;                                                                         ///< 0x18016D3C : Memory Model Feature Register 3 (CL0 CR3)
    uint32_t INSTR_SET_ATTR0_CL0_CR3;                                                                       ///< 0x18016D40 : Instruction Set Attribute Register 0 (CL0 CR3)
    uint32_t INSTR_SET_ATTR1_CL0_CR3;                                                                       ///< 0x18016D44 : Instruction Set Attribute Register 1 (CL0 CR3)
    uint32_t INSTR_SET_ATTR2_CL0_CR3;                                                                       ///< 0x18016D48 : Instruction Set Attribute Register 2 (CL0 CR3)
    uint32_t INSTR_SET_ATTR3_CL0_CR3;                                                                       ///< 0x18016D4C : Instruction Set Attribute Register 3 (CL0 CR3)
    uint32_t INSTR_SET_ATTR4_CL0_CR3;                                                                       ///< 0x18016D50 : Instruction Set Attribute Register 4 (CL0 CR3)
    uint32_t INSTR_SET_ATTR5_CL0_CR3;                                                                       ///< 0x18016D54 : Instruction Set Attribute Register 5 (CL0 CR3)
    uint8_t rsvd_R18016D58[584];                                                                            ///< 0x18016D58 - 0x18016F9F : Reserved.
    DbgClaimTagSetRegisterCl0Cr3_t dbgClaimTagSetRegisterCl0Cr3;                                            ///< 0x18016FA0 : Debug Claim Tag Set register (CL0 CR3)
    DbgClaimTagClrRegisterCl0Cr3_t dbgClaimTagClrRegisterCl0Cr3;                                            ///< 0x18016FA4 : Debug Claim Tag Clear register (CL0 CR3)
    uint8_t rsvd_R18016FA8[8];                                                                              ///< 0x18016FA8 - 0x18016FAF : Reserved.
    uint32_t KEY_CL0_CR3;                                                                                   ///< 0x18016FB0 : External Debug Lock Access Register (CL0 CR3)
    ExtDbgLockStatRegisterCl0Cr3_t extDbgLockStatRegisterCl0Cr3;                                            ///< 0x18016FB4 : External Debug Lock Status Register (CL0 CR3)
    DbgAuthentiStatRegisterCl0Cr3_t dbgAuthentiStatRegisterCl0Cr3;                                          ///< 0x18016FB8 : Debug Authentication Status register (CL0 CR3)
    uint8_t rsvd_R18016FBC[8];                                                                              ///< 0x18016FBC - 0x18016FC3 : Reserved.
    ExtDbgDeviceIdRegister1Cl0Cr3_t extDbgDeviceIdRegister1Cl0Cr3;                                          ///< 0x18016FC4 : External Debug Device ID register 1 (CL0 CR3)
    ExtDbgDeviceIdRegister0Cl0Cr3_t extDbgDeviceIdRegister0Cl0Cr3;                                          ///< 0x18016FC8 : External Debug Device ID register 0 (CL0 CR3)
    ExtDbgDeviceTypeRegisterCl0Cr3_t extDbgDeviceTypeRegisterCl0Cr3;                                        ///< 0x18016FCC : External Debug Device Type register (CL0 CR3)
    Dbgpidr4Cl0Cr3_t dbgpidr4Cl0Cr3;                                                                        ///< 0x18016FD0 : DBGPIDR4 (CL0 CR3)
    uint8_t rsvd_R18016FD4[12];                                                                             ///< 0x18016FD4 - 0x18016FDF : Reserved.
    Dbgpidr0Cl0Cr3_t dbgpidr0Cl0Cr3;                                                                        ///< 0x18016FE0 : DBGPIDR0 (CL0 CR3)
    Dbgpidr1Cl0Cr3_t dbgpidr1Cl0Cr3;                                                                        ///< 0x18016FE4 : DBGPIDR1 (CL0 CR3)
    Dbgpidr2Cl0Cr3_t dbgpidr2Cl0Cr3;                                                                        ///< 0x18016FE8 : DBGPIDR2 (CL0 CR3)
    Dbgpidr3Cl0Cr3_t dbgpidr3Cl0Cr3;                                                                        ///< 0x18016FEC : DBGPIDR3 (CL0 CR3)
    Dbgcidr0Cl0Cr3_t dbgcidr0Cl0Cr3;                                                                        ///< 0x18016FF0 : DBGCIDR0 (CL0 CR3)
    Dbgcidr1Cl0Cr3_t dbgcidr1Cl0Cr3;                                                                        ///< 0x18016FF4 : DBGCIDR1 (CL0 CR3)
    Dbgcidr2Cl0Cr3_t dbgcidr2Cl0Cr3;                                                                        ///< 0x18016FF8 : DBGCIDR2 (CL0 CR3)
    Dbgcidr3Cl0Cr3_t dbgcidr3Cl0Cr3;                                                                        ///< 0x18016FFC : DBGCIDR3 (CL0 CR3)
    uint32_t EVENTCOUNTERN_CL0_CR3;                                                                         ///< 0x18017000 : Performance Monitors Event Count Registers (CL0 CR3)
    uint8_t rsvd_R18017004[244];                                                                            ///< 0x18017004 - 0x180170F7 : Reserved.
    uint32_t CCNT_63_32__CL0_CR3;                                                                           ///< 0x180170F8 : Performance Monitors Cycle Counter High (CL0 CR3)
    uint32_t CCNT_31_0__CL0_CR3;                                                                            ///< 0x180170FC : Performance Monitors Cycle Counter Low (CL0 CR3)
    uint8_t rsvd_R18017100[768];                                                                            ///< 0x18017100 - 0x180173FF : Reserved.
    PerformaMonitorsEvtTypeRegisterCl0Cr3_t performaMonitorsEvtTypeRegisterCl0Cr3;                          ///< 0x18017400 : Performance Monitors Event Type Registers (CL0 CR3)
    uint8_t rsvd_R18017404[120];                                                                            ///< 0x18017404 - 0x1801747B : Reserved.
    PerformaMonitorsCycleCntrFilterRegisterCl0Cr3_t performaMonitorsCycleCntrFilterRegisterCl0Cr3;          ///< 0x1801747C : Performance Monitors Cycle Counter Filter Register (CL0 CR3)
    uint8_t rsvd_R18017480[1920];                                                                           ///< 0x18017480 - 0x18017BFF : Reserved.
    PerformaMonitorsCntEnSetRegisterCl0Cr3_t performaMonitorsCntEnSetRegisterCl0Cr3;                        ///< 0x18017C00 : Performance Monitors Count Enable Set register (CL0 CR3)
    uint8_t rsvd_R18017C04[28];                                                                             ///< 0x18017C04 - 0x18017C1F : Reserved.
    PerformaMonitorsCntEnClrRegisterCl0Cr3_t performaMonitorsCntEnClrRegisterCl0Cr3;                        ///< 0x18017C20 : Performance Monitors Count Enable Clear register (CL0 CR3)
    uint8_t rsvd_R18017C24[28];                                                                             ///< 0x18017C24 - 0x18017C3F : Reserved.
    PerformaMonitorsIntrEnSetRegisterCl0Cr3_t performaMonitorsIntrEnSetRegisterCl0Cr3;                      ///< 0x18017C40 : Performance Monitors Interrupt Enable Set register (CL0 CR3)
    uint8_t rsvd_R18017C44[28];                                                                             ///< 0x18017C44 - 0x18017C5F : Reserved.
    PerformaMonitorsIntrEnClrRegisterCl0Cr3_t performaMonitorsIntrEnClrRegisterCl0Cr3;                      ///< 0x18017C60 : Performance Monitors Interrupt Enable Clear register (CL0 CR3)
    uint8_t rsvd_R18017C64[28];                                                                             ///< 0x18017C64 - 0x18017C7F : Reserved.
    PerformaMonitorsOflowFlagStatClrRegisterCl0_9161_t performaMonitorsOflowFlagStatClrRegisterCl0_9161;    ///< 0x18017C80 : Performance Monitors Overflow Flag Status Clear register (CL0 CR3)
    uint8_t rsvd_R18017C84[28];                                                                             ///< 0x18017C84 - 0x18017C9F : Reserved.
    PerformaMonitorsSwIncremenRegisterCl0Cr3_t performaMonitorsSwIncremenRegisterCl0Cr3;                    ///< 0x18017CA0 : Performance Monitors Software Increment register (CL0 CR3)
    uint8_t rsvd_R18017CA4[28];                                                                             ///< 0x18017CA4 - 0x18017CBF : Reserved.
    PerformaMonitorsOflowFlagStatSetRegisterCl0_9163_t performaMonitorsOflowFlagStatSetRegisterCl0_9163;    ///< 0x18017CC0 : Performance Monitors Overflow Flag Status Set register (CL0 CR3)
    uint8_t rsvd_R18017CC4[316];                                                                            ///< 0x18017CC4 - 0x18017DFF : Reserved.
    PerformaMonitorsCfgRegisterCl0Cr3_t performaMonitorsCfgRegisterCl0Cr3;                                  ///< 0x18017E00 : Performance Monitors Configuration Register (CL0 CR3)
    PerformaMonitorsCtrlRegisterCl0Cr3_t performaMonitorsCtrlRegisterCl0Cr3;                                ///< 0x18017E04 : Performance Monitors Control Register (CL0 CR3)
    UserEnRegisterCl0Cr3_t userEnRegisterCl0Cr3;                                                            ///< 0x18017E08 : User Enable Register (CL0 CR3)
    uint8_t rsvd_R18017E0C[20];                                                                             ///< 0x18017E0C - 0x18017E1F : Reserved.
    PerformaMonitorsCommonEvtIdentifiRegister0Cl0_9167_t performaMonitorsCommonEvtIdentifiRegister0Cl0_9167;///< 0x18017E20 : Performance Monitors Common Event Identification register 0 (CL0 CR3)
    PerformaMonitorsCommonEvtIdentifiRegister1Cl0_9168_t performaMonitorsCommonEvtIdentifiRegister1Cl0_9168;///< 0x18017E24 : Performance Monitors Common Event Identification register 1 (CL0 CR3)
    uint8_t rsvd_R18017E28[396];                                                                            ///< 0x18017E28 - 0x18017FB3 : Reserved.
    PerformaMonitorsLockStatRegisterCl0Cr3_t performaMonitorsLockStatRegisterCl0Cr3;                        ///< 0x18017FB4 : Performance Monitors Lock Status Register (CL0 CR3)
    PerformaMonitorsAuthentiStatRegisterCl0Cr3_t performaMonitorsAuthentiStatRegisterCl0Cr3;                ///< 0x18017FB8 : Performance Monitors Authentication Status register (CL0 CR3)
    PerformaMonitorsDeviceArchitecRegisterCl0Cr3_t performaMonitorsDeviceArchitecRegisterCl0Cr3;            ///< 0x18017FBC : Performance Monitors Device Architecture register (CL0 CR3)
    uint8_t rsvd_R18017FC0[12];                                                                             ///< 0x18017FC0 - 0x18017FCB : Reserved.
    PerformaMonitorsDeviceTypeRegisterCl0Cr3_t performaMonitorsDeviceTypeRegisterCl0Cr3;                    ///< 0x18017FCC : Performance Monitors Device Type register (CL0 CR3)
    Pmpidr4Cl0Cr3_t pmpidr4Cl0Cr3;                                                                          ///< 0x18017FD0 : PMPIDR4 (CL0 CR3)
    uint8_t rsvd_R18017FD4[12];                                                                             ///< 0x18017FD4 - 0x18017FDF : Reserved.
    Pmpidr0Cl0Cr3_t pmpidr0Cl0Cr3;                                                                          ///< 0x18017FE0 : PMPIDR0 (CL0 CR3)
    Pmpidr1Cl0Cr3_t pmpidr1Cl0Cr3;                                                                          ///< 0x18017FE4 : PMPIDR1 (CL0 CR3)
    Pmpidr2Cl0Cr3_t pmpidr2Cl0Cr3;                                                                          ///< 0x18017FE8 : PMPIDR2 (CL0 CR3)
    Pmpidr3Cl0Cr3_t pmpidr3Cl0Cr3;                                                                          ///< 0x18017FEC : PMPIDR3 (CL0 CR3)
    Pmcidr0Cl0Cr3_t pmcidr0Cl0Cr3;                                                                          ///< 0x18017FF0 : PMCIDR0 (CL0 CR3)
    Pmcidr1Cl0Cr3_t pmcidr1Cl0Cr3;                                                                          ///< 0x18017FF4 : PMCIDR1 (CL0 CR3)
    Pmcidr2Cl0Cr3_t pmcidr2Cl0Cr3;                                                                          ///< 0x18017FF8 : PMCIDR2 (CL0 CR3)
    Pmcidr3Cl0Cr3_t pmcidr3Cl0Cr3;                                                                          ///< 0x18017FFC : PMCIDR3 (CL0 CR3)
    CtiCtrlRegisterCl0Cr0_t ctiCtrlRegisterCl0Cr0;                                                          ///< 0x18018000 : CTI Control register (CL0 CR0)
    uint8_t rsvd_R18018004[12];                                                                             ///< 0x18018004 - 0x1801800F : Reserved.
    CtiOutputTrigAcknowleRegisterCl0Cr0_t ctiOutputTrigAcknowleRegisterCl0Cr0;                              ///< 0x18018010 : CTI Output Trigger Acknowledge register (CL0 CR0)
    CtiAppTrigSetRegisterCl0Cr0_t ctiAppTrigSetRegisterCl0Cr0;                                              ///< 0x18018014 : CTI Application Trigger Set register (CL0 CR0)
    CtiAppTrigClrRegisterCl0Cr0_t ctiAppTrigClrRegisterCl0Cr0;                                              ///< 0x18018018 : CTI Application Trigger Clear register (CL0 CR0)
    CtiAppPlsRegisterCl0Cr0_t ctiAppPlsRegisterCl0Cr0;                                                      ///< 0x1801801C : CTI Application Pulse register (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_t ctiInTrigToOutputChanEnRegister;                                      ///< 0x18018020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9188_t ctiInTrigToOutputChanEnRegister_9188;                            ///< 0x18018024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9189_t ctiInTrigToOutputChanEnRegister_9189;                            ///< 0x18018028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9190_t ctiInTrigToOutputChanEnRegister_9190;                            ///< 0x1801802C : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9191_t ctiInTrigToOutputChanEnRegister_9191;                            ///< 0x18018030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9192_t ctiInTrigToOutputChanEnRegister_9192;                            ///< 0x18018034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9193_t ctiInTrigToOutputChanEnRegister_9193;                            ///< 0x18018038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    CtiInTrigToOutputChanEnRegister_9194_t ctiInTrigToOutputChanEnRegister_9194;                            ///< 0x1801803C : CTI Input Trigger to Output Channel Enable registers (CL0 CR0)
    uint8_t rsvd_R18018040[96];                                                                             ///< 0x18018040 - 0x1801809F : Reserved.
    CtiInChanToOutputTrigEnRegister_t ctiInChanToOutputTrigEnRegister;                                      ///< 0x180180A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9196_t ctiInChanToOutputTrigEnRegister_9196;                            ///< 0x180180A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9197_t ctiInChanToOutputTrigEnRegister_9197;                            ///< 0x180180A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9198_t ctiInChanToOutputTrigEnRegister_9198;                            ///< 0x180180AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9199_t ctiInChanToOutputTrigEnRegister_9199;                            ///< 0x180180B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9200_t ctiInChanToOutputTrigEnRegister_9200;                            ///< 0x180180B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9201_t ctiInChanToOutputTrigEnRegister_9201;                            ///< 0x180180B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    CtiInChanToOutputTrigEnRegister_9202_t ctiInChanToOutputTrigEnRegister_9202;                            ///< 0x180180BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR0)
    uint8_t rsvd_R180180C0[112];                                                                            ///< 0x180180C0 - 0x1801812F : Reserved.
    CtiTrigInStatRegisterCl0Cr0_t ctiTrigInStatRegisterCl0Cr0;                                              ///< 0x18018130 : CTI Trigger In Status register (CL0 CR0)
    CtiTrigOutStatRegisterCl0Cr0_t ctiTrigOutStatRegisterCl0Cr0;                                            ///< 0x18018134 : CTI Trigger Out Status register (CL0 CR0)
    CtiChanInStatRegisterCl0Cr0_t ctiChanInStatRegisterCl0Cr0;                                              ///< 0x18018138 : CTI Channel In Status register (CL0 CR0)
    CtiChanOutStatRegisterCl0Cr0_t ctiChanOutStatRegisterCl0Cr0;                                            ///< 0x1801813C : CTI Channel Out Status register (CL0 CR0)
    CtiChanGateEnRegisterCl0Cr0_t ctiChanGateEnRegisterCl0Cr0;                                              ///< 0x18018140 : CTI Channel Gate Enable register (CL0 CR0)
    CtiExtMultipleCtrlRegisterCl0Cr0_t ctiExtMultipleCtrlRegisterCl0Cr0;                                    ///< 0x18018144 : CTI External Multiplexer Control register (CL0 CR0)
    uint8_t rsvd_R18018148[3512];                                                                           ///< 0x18018148 - 0x18018EFF : Reserved.
    CtiIntegratModeCtrlRegisterCl0Cr0_t ctiIntegratModeCtrlRegisterCl0Cr0;                                  ///< 0x18018F00 : CTI Integration mode Control register (CL0 CR0)
    uint8_t rsvd_R18018F04[156];                                                                            ///< 0x18018F04 - 0x18018F9F : Reserved.
    CtiClaimTagSetRegisterCl0Cr0_t ctiClaimTagSetRegisterCl0Cr0;                                            ///< 0x18018FA0 : CTI Claim Tag Set register (CL0 CR0)
    CtiClaimTagClrRegisterCl0Cr0_t ctiClaimTagClrRegisterCl0Cr0;                                            ///< 0x18018FA4 : CTI Claim Tag Clear register (CL0 CR0)
    CtiDeviceAffinityRegister0Cl0Cr0_t ctiDeviceAffinityRegister0Cl0Cr0;                                    ///< 0x18018FA8 : CTI Device Affinity register 0 (CL0 CR0)
    CtiDeviceAffinityRegister1Cl0Cr0_t ctiDeviceAffinityRegister1Cl0Cr0;                                    ///< 0x18018FAC : CTI Device Affinity register 1 (CL0 CR0)
    uint8_t rsvd_R18018FB0[4];                                                                              ///< 0x18018FB0 - 0x18018FB3 : Reserved.
    CtiLockStatRegisterCl0Cr0_t ctiLockStatRegisterCl0Cr0;                                                  ///< 0x18018FB4 : CTI Lock Status Register (CL0 CR0)
    CtiAuthentiStatRegisterCl0Cr0_t ctiAuthentiStatRegisterCl0Cr0;                                          ///< 0x18018FB8 : CTI Authentication Status register (CL0 CR0)
    CtiDeviceArchitecRegisterCl0Cr0_t ctiDeviceArchitecRegisterCl0Cr0;                                      ///< 0x18018FBC : CTI Device Architecture register (CL0 CR0)
    uint8_t rsvd_R18018FC0[8];                                                                              ///< 0x18018FC0 - 0x18018FC7 : Reserved.
    CtiDeviceIdRegister0Cl0Cr0_t ctiDeviceIdRegister0Cl0Cr0;                                                ///< 0x18018FC8 : CTI Device ID register 0 (CL0 CR0)
    CtiDeviceTypeRegisterCl0Cr0_t ctiDeviceTypeRegisterCl0Cr0;                                              ///< 0x18018FCC : CTI Device Type register (CL0 CR0)
    Ctipidr4Cl0Cr0_t ctipidr4Cl0Cr0;                                                                        ///< 0x18018FD0 : CTIPIDR4 (CL0 CR0)
    uint8_t rsvd_R18018FD4[12];                                                                             ///< 0x18018FD4 - 0x18018FDF : Reserved.
    Ctipidr0Cl0Cr0_t ctipidr0Cl0Cr0;                                                                        ///< 0x18018FE0 : CTIPIDR0 (CL0 CR0)
    Ctipidr1Cl0Cr0_t ctipidr1Cl0Cr0;                                                                        ///< 0x18018FE4 : CTIPIDR1 (CL0 CR0)
    Ctipidr2Cl0Cr0_t ctipidr2Cl0Cr0;                                                                        ///< 0x18018FE8 : CTIPIDR2 (CL0 CR0)
    Ctipidr3Cl0Cr0_t ctipidr3Cl0Cr0;                                                                        ///< 0x18018FEC : CTIPIDR3 (CL0 CR0)
    Cticidr0Cl0Cr0_t cticidr0Cl0Cr0;                                                                        ///< 0x18018FF0 : CTICIDR0 (CL0 CR0)
    Cticidr1Cl0Cr0_t cticidr1Cl0Cr0;                                                                        ///< 0x18018FF4 : CTICIDR1 (CL0 CR0)
    Cticidr2Cl0Cr0_t cticidr2Cl0Cr0;                                                                        ///< 0x18018FF8 : CTICIDR2 (CL0 CR0)
    Cticidr3Cl0Cr0_t cticidr3Cl0Cr0;                                                                        ///< 0x18018FFC : CTICIDR3 (CL0 CR0)
    CtiCtrlRegisterCl0Cr1_t ctiCtrlRegisterCl0Cr1;                                                          ///< 0x18019000 : CTI Control register (CL0 CR1)
    uint8_t rsvd_R18019004[12];                                                                             ///< 0x18019004 - 0x1801900F : Reserved.
    CtiOutputTrigAcknowleRegisterCl0Cr1_t ctiOutputTrigAcknowleRegisterCl0Cr1;                              ///< 0x18019010 : CTI Output Trigger Acknowledge register (CL0 CR1)
    CtiAppTrigSetRegisterCl0Cr1_t ctiAppTrigSetRegisterCl0Cr1;                                              ///< 0x18019014 : CTI Application Trigger Set register (CL0 CR1)
    CtiAppTrigClrRegisterCl0Cr1_t ctiAppTrigClrRegisterCl0Cr1;                                              ///< 0x18019018 : CTI Application Trigger Clear register (CL0 CR1)
    CtiAppPlsRegisterCl0Cr1_t ctiAppPlsRegisterCl0Cr1;                                                      ///< 0x1801901C : CTI Application Pulse register (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9233_t ctiInTrigToOutputChanEnRegister_9233;                            ///< 0x18019020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9234_t ctiInTrigToOutputChanEnRegister_9234;                            ///< 0x18019024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9235_t ctiInTrigToOutputChanEnRegister_9235;                            ///< 0x18019028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9236_t ctiInTrigToOutputChanEnRegister_9236;                            ///< 0x1801902C : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9237_t ctiInTrigToOutputChanEnRegister_9237;                            ///< 0x18019030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9238_t ctiInTrigToOutputChanEnRegister_9238;                            ///< 0x18019034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9239_t ctiInTrigToOutputChanEnRegister_9239;                            ///< 0x18019038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    CtiInTrigToOutputChanEnRegister_9240_t ctiInTrigToOutputChanEnRegister_9240;                            ///< 0x1801903C : CTI Input Trigger to Output Channel Enable registers (CL0 CR1)
    uint8_t rsvd_R18019040[96];                                                                             ///< 0x18019040 - 0x1801909F : Reserved.
    CtiInChanToOutputTrigEnRegister_9241_t ctiInChanToOutputTrigEnRegister_9241;                            ///< 0x180190A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9242_t ctiInChanToOutputTrigEnRegister_9242;                            ///< 0x180190A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9243_t ctiInChanToOutputTrigEnRegister_9243;                            ///< 0x180190A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9244_t ctiInChanToOutputTrigEnRegister_9244;                            ///< 0x180190AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9245_t ctiInChanToOutputTrigEnRegister_9245;                            ///< 0x180190B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9246_t ctiInChanToOutputTrigEnRegister_9246;                            ///< 0x180190B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9247_t ctiInChanToOutputTrigEnRegister_9247;                            ///< 0x180190B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    CtiInChanToOutputTrigEnRegister_9248_t ctiInChanToOutputTrigEnRegister_9248;                            ///< 0x180190BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR1)
    uint8_t rsvd_R180190C0[112];                                                                            ///< 0x180190C0 - 0x1801912F : Reserved.
    CtiTrigInStatRegisterCl0Cr1_t ctiTrigInStatRegisterCl0Cr1;                                              ///< 0x18019130 : CTI Trigger In Status register (CL0 CR1)
    CtiTrigOutStatRegisterCl0Cr1_t ctiTrigOutStatRegisterCl0Cr1;                                            ///< 0x18019134 : CTI Trigger Out Status register (CL0 CR1)
    CtiChanInStatRegisterCl0Cr1_t ctiChanInStatRegisterCl0Cr1;                                              ///< 0x18019138 : CTI Channel In Status register (CL0 CR1)
    CtiChanOutStatRegisterCl0Cr1_t ctiChanOutStatRegisterCl0Cr1;                                            ///< 0x1801913C : CTI Channel Out Status register (CL0 CR1)
    CtiChanGateEnRegisterCl0Cr1_t ctiChanGateEnRegisterCl0Cr1;                                              ///< 0x18019140 : CTI Channel Gate Enable register (CL0 CR1)
    CtiExtMultipleCtrlRegisterCl0Cr1_t ctiExtMultipleCtrlRegisterCl0Cr1;                                    ///< 0x18019144 : CTI External Multiplexer Control register (CL0 CR1)
    uint8_t rsvd_R18019148[3512];                                                                           ///< 0x18019148 - 0x18019EFF : Reserved.
    CtiIntegratModeCtrlRegisterCl0Cr1_t ctiIntegratModeCtrlRegisterCl0Cr1;                                  ///< 0x18019F00 : CTI Integration mode Control register (CL0 CR1)
    uint8_t rsvd_R18019F04[156];                                                                            ///< 0x18019F04 - 0x18019F9F : Reserved.
    CtiClaimTagSetRegisterCl0Cr1_t ctiClaimTagSetRegisterCl0Cr1;                                            ///< 0x18019FA0 : CTI Claim Tag Set register (CL0 CR1)
    CtiClaimTagClrRegisterCl0Cr1_t ctiClaimTagClrRegisterCl0Cr1;                                            ///< 0x18019FA4 : CTI Claim Tag Clear register (CL0 CR1)
    CtiDeviceAffinityRegister0Cl0Cr1_t ctiDeviceAffinityRegister0Cl0Cr1;                                    ///< 0x18019FA8 : CTI Device Affinity register 0 (CL0 CR1)
    CtiDeviceAffinityRegister1Cl0Cr1_t ctiDeviceAffinityRegister1Cl0Cr1;                                    ///< 0x18019FAC : CTI Device Affinity register 1 (CL0 CR1)
    uint8_t rsvd_R18019FB0[4];                                                                              ///< 0x18019FB0 - 0x18019FB3 : Reserved.
    CtiLockStatRegisterCl0Cr1_t ctiLockStatRegisterCl0Cr1;                                                  ///< 0x18019FB4 : CTI Lock Status Register (CL0 CR1)
    CtiAuthentiStatRegisterCl0Cr1_t ctiAuthentiStatRegisterCl0Cr1;                                          ///< 0x18019FB8 : CTI Authentication Status register (CL0 CR1)
    CtiDeviceArchitecRegisterCl0Cr1_t ctiDeviceArchitecRegisterCl0Cr1;                                      ///< 0x18019FBC : CTI Device Architecture register (CL0 CR1)
    uint8_t rsvd_R18019FC0[8];                                                                              ///< 0x18019FC0 - 0x18019FC7 : Reserved.
    CtiDeviceIdRegister0Cl0Cr1_t ctiDeviceIdRegister0Cl0Cr1;                                                ///< 0x18019FC8 : CTI Device ID register 0 (CL0 CR1)
    CtiDeviceTypeRegisterCl0Cr1_t ctiDeviceTypeRegisterCl0Cr1;                                              ///< 0x18019FCC : CTI Device Type register (CL0 CR1)
    Ctipidr4Cl0Cr1_t ctipidr4Cl0Cr1;                                                                        ///< 0x18019FD0 : CTIPIDR4 (CL0 CR1)
    uint8_t rsvd_R18019FD4[12];                                                                             ///< 0x18019FD4 - 0x18019FDF : Reserved.
    Ctipidr0Cl0Cr1_t ctipidr0Cl0Cr1;                                                                        ///< 0x18019FE0 : CTIPIDR0 (CL0 CR1)
    Ctipidr1Cl0Cr1_t ctipidr1Cl0Cr1;                                                                        ///< 0x18019FE4 : CTIPIDR1 (CL0 CR1)
    Ctipidr2Cl0Cr1_t ctipidr2Cl0Cr1;                                                                        ///< 0x18019FE8 : CTIPIDR2 (CL0 CR1)
    Ctipidr3Cl0Cr1_t ctipidr3Cl0Cr1;                                                                        ///< 0x18019FEC : CTIPIDR3 (CL0 CR1)
    Cticidr0Cl0Cr1_t cticidr0Cl0Cr1;                                                                        ///< 0x18019FF0 : CTICIDR0 (CL0 CR1)
    Cticidr1Cl0Cr1_t cticidr1Cl0Cr1;                                                                        ///< 0x18019FF4 : CTICIDR1 (CL0 CR1)
    Cticidr2Cl0Cr1_t cticidr2Cl0Cr1;                                                                        ///< 0x18019FF8 : CTICIDR2 (CL0 CR1)
    Cticidr3Cl0Cr1_t cticidr3Cl0Cr1;                                                                        ///< 0x18019FFC : CTICIDR3 (CL0 CR1)
    CtiCtrlRegisterCl0Cr2_t ctiCtrlRegisterCl0Cr2;                                                          ///< 0x1801A000 : CTI Control register (CL0 CR2)
    uint8_t rsvd_R1801A004[12];                                                                             ///< 0x1801A004 - 0x1801A00F : Reserved.
    CtiOutputTrigAcknowleRegisterCl0Cr2_t ctiOutputTrigAcknowleRegisterCl0Cr2;                              ///< 0x1801A010 : CTI Output Trigger Acknowledge register (CL0 CR2)
    CtiAppTrigSetRegisterCl0Cr2_t ctiAppTrigSetRegisterCl0Cr2;                                              ///< 0x1801A014 : CTI Application Trigger Set register (CL0 CR2)
    CtiAppTrigClrRegisterCl0Cr2_t ctiAppTrigClrRegisterCl0Cr2;                                              ///< 0x1801A018 : CTI Application Trigger Clear register (CL0 CR2)
    CtiAppPlsRegisterCl0Cr2_t ctiAppPlsRegisterCl0Cr2;                                                      ///< 0x1801A01C : CTI Application Pulse register (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9279_t ctiInTrigToOutputChanEnRegister_9279;                            ///< 0x1801A020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9280_t ctiInTrigToOutputChanEnRegister_9280;                            ///< 0x1801A024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9281_t ctiInTrigToOutputChanEnRegister_9281;                            ///< 0x1801A028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9282_t ctiInTrigToOutputChanEnRegister_9282;                            ///< 0x1801A02C : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9283_t ctiInTrigToOutputChanEnRegister_9283;                            ///< 0x1801A030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9284_t ctiInTrigToOutputChanEnRegister_9284;                            ///< 0x1801A034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9285_t ctiInTrigToOutputChanEnRegister_9285;                            ///< 0x1801A038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    CtiInTrigToOutputChanEnRegister_9286_t ctiInTrigToOutputChanEnRegister_9286;                            ///< 0x1801A03C : CTI Input Trigger to Output Channel Enable registers (CL0 CR2)
    uint8_t rsvd_R1801A040[96];                                                                             ///< 0x1801A040 - 0x1801A09F : Reserved.
    CtiInChanToOutputTrigEnRegister_9287_t ctiInChanToOutputTrigEnRegister_9287;                            ///< 0x1801A0A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9288_t ctiInChanToOutputTrigEnRegister_9288;                            ///< 0x1801A0A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9289_t ctiInChanToOutputTrigEnRegister_9289;                            ///< 0x1801A0A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9290_t ctiInChanToOutputTrigEnRegister_9290;                            ///< 0x1801A0AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9291_t ctiInChanToOutputTrigEnRegister_9291;                            ///< 0x1801A0B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9292_t ctiInChanToOutputTrigEnRegister_9292;                            ///< 0x1801A0B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9293_t ctiInChanToOutputTrigEnRegister_9293;                            ///< 0x1801A0B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    CtiInChanToOutputTrigEnRegister_9294_t ctiInChanToOutputTrigEnRegister_9294;                            ///< 0x1801A0BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR2)
    uint8_t rsvd_R1801A0C0[112];                                                                            ///< 0x1801A0C0 - 0x1801A12F : Reserved.
    CtiTrigInStatRegisterCl0Cr2_t ctiTrigInStatRegisterCl0Cr2;                                              ///< 0x1801A130 : CTI Trigger In Status register (CL0 CR2)
    CtiTrigOutStatRegisterCl0Cr2_t ctiTrigOutStatRegisterCl0Cr2;                                            ///< 0x1801A134 : CTI Trigger Out Status register (CL0 CR2)
    CtiChanInStatRegisterCl0Cr2_t ctiChanInStatRegisterCl0Cr2;                                              ///< 0x1801A138 : CTI Channel In Status register (CL0 CR2)
    CtiChanOutStatRegisterCl0Cr2_t ctiChanOutStatRegisterCl0Cr2;                                            ///< 0x1801A13C : CTI Channel Out Status register (CL0 CR2)
    CtiChanGateEnRegisterCl0Cr2_t ctiChanGateEnRegisterCl0Cr2;                                              ///< 0x1801A140 : CTI Channel Gate Enable register (CL0 CR2)
    CtiExtMultipleCtrlRegisterCl0Cr2_t ctiExtMultipleCtrlRegisterCl0Cr2;                                    ///< 0x1801A144 : CTI External Multiplexer Control register (CL0 CR2)
    uint8_t rsvd_R1801A148[3512];                                                                           ///< 0x1801A148 - 0x1801AEFF : Reserved.
    CtiIntegratModeCtrlRegisterCl0Cr2_t ctiIntegratModeCtrlRegisterCl0Cr2;                                  ///< 0x1801AF00 : CTI Integration mode Control register (CL0 CR2)
    uint8_t rsvd_R1801AF04[156];                                                                            ///< 0x1801AF04 - 0x1801AF9F : Reserved.
    CtiClaimTagSetRegisterCl0Cr2_t ctiClaimTagSetRegisterCl0Cr2;                                            ///< 0x1801AFA0 : CTI Claim Tag Set register (CL0 CR2)
    CtiClaimTagClrRegisterCl0Cr2_t ctiClaimTagClrRegisterCl0Cr2;                                            ///< 0x1801AFA4 : CTI Claim Tag Clear register (CL0 CR2)
    CtiDeviceAffinityRegister0Cl0Cr2_t ctiDeviceAffinityRegister0Cl0Cr2;                                    ///< 0x1801AFA8 : CTI Device Affinity register 0 (CL0 CR2)
    CtiDeviceAffinityRegister1Cl0Cr2_t ctiDeviceAffinityRegister1Cl0Cr2;                                    ///< 0x1801AFAC : CTI Device Affinity register 1 (CL0 CR2)
    uint8_t rsvd_R1801AFB0[4];                                                                              ///< 0x1801AFB0 - 0x1801AFB3 : Reserved.
    CtiLockStatRegisterCl0Cr2_t ctiLockStatRegisterCl0Cr2;                                                  ///< 0x1801AFB4 : CTI Lock Status Register (CL0 CR2)
    CtiAuthentiStatRegisterCl0Cr2_t ctiAuthentiStatRegisterCl0Cr2;                                          ///< 0x1801AFB8 : CTI Authentication Status register (CL0 CR2)
    CtiDeviceArchitecRegisterCl0Cr2_t ctiDeviceArchitecRegisterCl0Cr2;                                      ///< 0x1801AFBC : CTI Device Architecture register (CL0 CR2)
    uint8_t rsvd_R1801AFC0[8];                                                                              ///< 0x1801AFC0 - 0x1801AFC7 : Reserved.
    CtiDeviceIdRegister0Cl0Cr2_t ctiDeviceIdRegister0Cl0Cr2;                                                ///< 0x1801AFC8 : CTI Device ID register 0 (CL0 CR2)
    CtiDeviceTypeRegisterCl0Cr2_t ctiDeviceTypeRegisterCl0Cr2;                                              ///< 0x1801AFCC : CTI Device Type register (CL0 CR2)
    Ctipidr4Cl0Cr2_t ctipidr4Cl0Cr2;                                                                        ///< 0x1801AFD0 : CTIPIDR4 (CL0 CR2)
    uint8_t rsvd_R1801AFD4[12];                                                                             ///< 0x1801AFD4 - 0x1801AFDF : Reserved.
    Ctipidr0Cl0Cr2_t ctipidr0Cl0Cr2;                                                                        ///< 0x1801AFE0 : CTIPIDR0 (CL0 CR2)
    Ctipidr1Cl0Cr2_t ctipidr1Cl0Cr2;                                                                        ///< 0x1801AFE4 : CTIPIDR1 (CL0 CR2)
    Ctipidr2Cl0Cr2_t ctipidr2Cl0Cr2;                                                                        ///< 0x1801AFE8 : CTIPIDR2 (CL0 CR2)
    Ctipidr3Cl0Cr2_t ctipidr3Cl0Cr2;                                                                        ///< 0x1801AFEC : CTIPIDR3 (CL0 CR2)
    Cticidr0Cl0Cr2_t cticidr0Cl0Cr2;                                                                        ///< 0x1801AFF0 : CTICIDR0 (CL0 CR2)
    Cticidr1Cl0Cr2_t cticidr1Cl0Cr2;                                                                        ///< 0x1801AFF4 : CTICIDR1 (CL0 CR2)
    Cticidr2Cl0Cr2_t cticidr2Cl0Cr2;                                                                        ///< 0x1801AFF8 : CTICIDR2 (CL0 CR2)
    Cticidr3Cl0Cr2_t cticidr3Cl0Cr2;                                                                        ///< 0x1801AFFC : CTICIDR3 (CL0 CR2)
    CtiCtrlRegisterCl0Cr3_t ctiCtrlRegisterCl0Cr3;                                                          ///< 0x1801B000 : CTI Control register (CL0 CR3)
    uint8_t rsvd_R1801B004[12];                                                                             ///< 0x1801B004 - 0x1801B00F : Reserved.
    CtiOutputTrigAcknowleRegisterCl0Cr3_t ctiOutputTrigAcknowleRegisterCl0Cr3;                              ///< 0x1801B010 : CTI Output Trigger Acknowledge register (CL0 CR3)
    CtiAppTrigSetRegisterCl0Cr3_t ctiAppTrigSetRegisterCl0Cr3;                                              ///< 0x1801B014 : CTI Application Trigger Set register (CL0 CR3)
    CtiAppTrigClrRegisterCl0Cr3_t ctiAppTrigClrRegisterCl0Cr3;                                              ///< 0x1801B018 : CTI Application Trigger Clear register (CL0 CR3)
    CtiAppPlsRegisterCl0Cr3_t ctiAppPlsRegisterCl0Cr3;                                                      ///< 0x1801B01C : CTI Application Pulse register (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9325_t ctiInTrigToOutputChanEnRegister_9325;                            ///< 0x1801B020 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9326_t ctiInTrigToOutputChanEnRegister_9326;                            ///< 0x1801B024 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9327_t ctiInTrigToOutputChanEnRegister_9327;                            ///< 0x1801B028 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9328_t ctiInTrigToOutputChanEnRegister_9328;                            ///< 0x1801B02C : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9329_t ctiInTrigToOutputChanEnRegister_9329;                            ///< 0x1801B030 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9330_t ctiInTrigToOutputChanEnRegister_9330;                            ///< 0x1801B034 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9331_t ctiInTrigToOutputChanEnRegister_9331;                            ///< 0x1801B038 : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    CtiInTrigToOutputChanEnRegister_9332_t ctiInTrigToOutputChanEnRegister_9332;                            ///< 0x1801B03C : CTI Input Trigger to Output Channel Enable registers (CL0 CR3)
    uint8_t rsvd_R1801B040[96];                                                                             ///< 0x1801B040 - 0x1801B09F : Reserved.
    CtiInChanToOutputTrigEnRegister_9333_t ctiInChanToOutputTrigEnRegister_9333;                            ///< 0x1801B0A0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9334_t ctiInChanToOutputTrigEnRegister_9334;                            ///< 0x1801B0A4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9335_t ctiInChanToOutputTrigEnRegister_9335;                            ///< 0x1801B0A8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9336_t ctiInChanToOutputTrigEnRegister_9336;                            ///< 0x1801B0AC : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9337_t ctiInChanToOutputTrigEnRegister_9337;                            ///< 0x1801B0B0 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9338_t ctiInChanToOutputTrigEnRegister_9338;                            ///< 0x1801B0B4 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9339_t ctiInChanToOutputTrigEnRegister_9339;                            ///< 0x1801B0B8 : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    CtiInChanToOutputTrigEnRegister_9340_t ctiInChanToOutputTrigEnRegister_9340;                            ///< 0x1801B0BC : CTI Input Channel to Output Trigger Enable registers (CL0 CR3)
    uint8_t rsvd_R1801B0C0[112];                                                                            ///< 0x1801B0C0 - 0x1801B12F : Reserved.
    CtiTrigInStatRegisterCl0Cr3_t ctiTrigInStatRegisterCl0Cr3;                                              ///< 0x1801B130 : CTI Trigger In Status register (CL0 CR3)
    CtiTrigOutStatRegisterCl0Cr3_t ctiTrigOutStatRegisterCl0Cr3;                                            ///< 0x1801B134 : CTI Trigger Out Status register (CL0 CR3)
    CtiChanInStatRegisterCl0Cr3_t ctiChanInStatRegisterCl0Cr3;                                              ///< 0x1801B138 : CTI Channel In Status register (CL0 CR3)
    CtiChanOutStatRegisterCl0Cr3_t ctiChanOutStatRegisterCl0Cr3;                                            ///< 0x1801B13C : CTI Channel Out Status register (CL0 CR3)
    CtiChanGateEnRegisterCl0Cr3_t ctiChanGateEnRegisterCl0Cr3;                                              ///< 0x1801B140 : CTI Channel Gate Enable register (CL0 CR3)
    CtiExtMultipleCtrlRegisterCl0Cr3_t ctiExtMultipleCtrlRegisterCl0Cr3;                                    ///< 0x1801B144 : CTI External Multiplexer Control register (CL0 CR3)
    uint8_t rsvd_R1801B148[3512];                                                                           ///< 0x1801B148 - 0x1801BEFF : Reserved.
    CtiIntegratModeCtrlRegisterCl0Cr3_t ctiIntegratModeCtrlRegisterCl0Cr3;                                  ///< 0x1801BF00 : CTI Integration mode Control register (CL0 CR3)
    uint8_t rsvd_R1801BF04[156];                                                                            ///< 0x1801BF04 - 0x1801BF9F : Reserved.
    CtiClaimTagSetRegisterCl0Cr3_t ctiClaimTagSetRegisterCl0Cr3;                                            ///< 0x1801BFA0 : CTI Claim Tag Set register (CL0 CR3)
    CtiClaimTagClrRegisterCl0Cr3_t ctiClaimTagClrRegisterCl0Cr3;                                            ///< 0x1801BFA4 : CTI Claim Tag Clear register (CL0 CR3)
    CtiDeviceAffinityRegister0Cl0Cr3_t ctiDeviceAffinityRegister0Cl0Cr3;                                    ///< 0x1801BFA8 : CTI Device Affinity register 0 (CL0 CR3)
    CtiDeviceAffinityRegister1Cl0Cr3_t ctiDeviceAffinityRegister1Cl0Cr3;                                    ///< 0x1801BFAC : CTI Device Affinity register 1 (CL0 CR3)
    uint8_t rsvd_R1801BFB0[4];                                                                              ///< 0x1801BFB0 - 0x1801BFB3 : Reserved.
    CtiLockStatRegisterCl0Cr3_t ctiLockStatRegisterCl0Cr3;                                                  ///< 0x1801BFB4 : CTI Lock Status Register (CL0 CR3)
    CtiAuthentiStatRegisterCl0Cr3_t ctiAuthentiStatRegisterCl0Cr3;                                          ///< 0x1801BFB8 : CTI Authentication Status register (CL0 CR3)
    CtiDeviceArchitecRegisterCl0Cr3_t ctiDeviceArchitecRegisterCl0Cr3;                                      ///< 0x1801BFBC : CTI Device Architecture register (CL0 CR3)
    uint8_t rsvd_R1801BFC0[8];                                                                              ///< 0x1801BFC0 - 0x1801BFC7 : Reserved.
    CtiDeviceIdRegister0Cl0Cr3_t ctiDeviceIdRegister0Cl0Cr3;                                                ///< 0x1801BFC8 : CTI Device ID register 0 (CL0 CR3)
    CtiDeviceTypeRegisterCl0Cr3_t ctiDeviceTypeRegisterCl0Cr3;                                              ///< 0x1801BFCC : CTI Device Type register (CL0 CR3)
    Ctipidr4Cl0Cr3_t ctipidr4Cl0Cr3;                                                                        ///< 0x1801BFD0 : CTIPIDR4 (CL0 CR3)
    uint8_t rsvd_R1801BFD4[12];                                                                             ///< 0x1801BFD4 - 0x1801BFDF : Reserved.
    Ctipidr0Cl0Cr3_t ctipidr0Cl0Cr3;                                                                        ///< 0x1801BFE0 : CTIPIDR0 (CL0 CR3)
    Ctipidr1Cl0Cr3_t ctipidr1Cl0Cr3;                                                                        ///< 0x1801BFE4 : CTIPIDR1 (CL0 CR3)
    Ctipidr2Cl0Cr3_t ctipidr2Cl0Cr3;                                                                        ///< 0x1801BFE8 : CTIPIDR2 (CL0 CR3)
    Ctipidr3Cl0Cr3_t ctipidr3Cl0Cr3;                                                                        ///< 0x1801BFEC : CTIPIDR3 (CL0 CR3)
    Cticidr0Cl0Cr3_t cticidr0Cl0Cr3;                                                                        ///< 0x1801BFF0 : CTICIDR0 (CL0 CR3)
    Cticidr1Cl0Cr3_t cticidr1Cl0Cr3;                                                                        ///< 0x1801BFF4 : CTICIDR1 (CL0 CR3)
    Cticidr2Cl0Cr3_t cticidr2Cl0Cr3;                                                                        ///< 0x1801BFF8 : CTICIDR2 (CL0 CR3)
    Cticidr3Cl0Cr3_t cticidr3Cl0Cr3;                                                                        ///< 0x1801BFFC : CTICIDR3 (CL0 CR3)
    uint8_t rsvd_R1801C000[4];                                                                              ///< 0x1801C000 - 0x1801C003 : Reserved.
    ProgrammCtrlRegisterCl0Cr0_t programmCtrlRegisterCl0Cr0;                                                ///< 0x1801C004 : Programming Control Register (CL0 CR0)
    uint8_t rsvd_R1801C008[4];                                                                              ///< 0x1801C008 - 0x1801C00B : Reserved.
    TraceStatRegisterCl0Cr0_t traceStatRegisterCl0Cr0;                                                      ///< 0x1801C00C : Trace Status Register (CL0 CR0)
    TraceCfgRegisterCl0Cr0_t traceCfgRegisterCl0Cr0;                                                        ///< 0x1801C010 : Trace Configuration Register (CL0 CR0)
    uint8_t rsvd_R1801C014[12];                                                                             ///< 0x1801C014 - 0x1801C01F : Reserved.
    EvtCtrl0RegisterCl0Cr0_t evtCtrl0RegisterCl0Cr0;                                                        ///< 0x1801C020 : Event Control 0 Register (CL0 CR0)
    EvtCtrl1RegisterCl0Cr0_t evtCtrl1RegisterCl0Cr0;                                                        ///< 0x1801C024 : Event Control 1 Register (CL0 CR0)
    uint8_t rsvd_R1801C028[4];                                                                              ///< 0x1801C028 - 0x1801C02B : Reserved.
    StallCtrlRegisterCl0Cr0_t stallCtrlRegisterCl0Cr0;                                                      ///< 0x1801C02C : Stall Control Register (CL0 CR0)
    GlobalTsCtrlRegisterCl0Cr0_t globalTsCtrlRegisterCl0Cr0;                                                ///< 0x1801C030 : Global Timestamp Control Register (CL0 CR0)
    SyncPeriodRegisterCl0Cr0_t syncPeriodRegisterCl0Cr0;                                                    ///< 0x1801C034 : Synchronization Period Register (CL0 CR0)
    CycleCntCtrlRegisterCl0Cr0_t cycleCntCtrlRegisterCl0Cr0;                                                ///< 0x1801C038 : Cycle Count Control Register (CL0 CR0)
    BranchBroadcasCtrlRegisterCl0Cr0_t branchBroadcasCtrlRegisterCl0Cr0;                                    ///< 0x1801C03C : Branch Broadcast Control Register (CL0 CR0)
    TraceIdRegisterCl0Cr0_t traceIdRegisterCl0Cr0;                                                          ///< 0x1801C040 : Trace ID Register (CL0 CR0)
    uint8_t rsvd_R1801C044[60];                                                                             ///< 0x1801C044 - 0x1801C07F : Reserved.
    ViewinstMainCtrlRegisterCl0Cr0_t viewinstMainCtrlRegisterCl0Cr0;                                        ///< 0x1801C080 : ViewInst Main Control Register (CL0 CR0)
    ViewinstIncludeExcludeCtrlRegisterCl0Cr0_t viewinstIncludeExcludeCtrlRegisterCl0Cr0;                    ///< 0x1801C084 : ViewInst Include-Exclude Control Register (CL0 CR0)
    ViewinstStartStopCtrlRegisterCl0Cr0_t viewinstStartStopCtrlRegisterCl0Cr0;                              ///< 0x1801C088 : ViewInst Start-Stop Control Register (CL0 CR0)
    uint8_t rsvd_R1801C08C[116];                                                                            ///< 0x1801C08C - 0x1801C0FF : Reserved.
    SeqStateTransitiCtrlRegisterN02_t seqStateTransitiCtrlRegisterN02;                                      ///< 0x1801C100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
    SeqStateTransitiCtrlRegisterN02_9381_t seqStateTransitiCtrlRegisterN02_9381;                            ///< 0x1801C104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
    SeqStateTransitiCtrlRegisterN02_9382_t seqStateTransitiCtrlRegisterN02_9382;                            ///< 0x1801C108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR0)
    uint8_t rsvd_R1801C10C[12];                                                                             ///< 0x1801C10C - 0x1801C117 : Reserved.
    SeqRstCtrlRegisterCl0Cr0_t seqRstCtrlRegisterCl0Cr0;                                                    ///< 0x1801C118 : Sequencer Reset Control Register (CL0 CR0)
    SeqStateRegisterCl0Cr0_t seqStateRegisterCl0Cr0;                                                        ///< 0x1801C11C : Sequencer State Register (CL0 CR0)
    uint8_t rsvd_R1801C120[32];                                                                             ///< 0x1801C120 - 0x1801C13F : Reserved.
    CntrReloadValRegisterN03Cl0_t cntrReloadValRegisterN03Cl0;                                              ///< 0x1801C140 : Counter Reload Value Registers, n=0-3 (CL0 CR0)
    CntrReloadValRegisterN03Cl0_9386_t cntrReloadValRegisterN03Cl0_9386;                                    ///< 0x1801C144 : Counter Reload Value Registers, n=0-3 (CL0 CR0)
    uint8_t rsvd_R1801C148[8];                                                                              ///< 0x1801C148 - 0x1801C14F : Reserved.
    CntrCtrlRegisterN03Cl0Cr0_t cntrCtrlRegisterN03Cl0Cr0;                                                  ///< 0x1801C150 : Counter Control Registers, n=0-3 (CL0 CR0)
    CntrCtrlRegisterN03Cl0Cr0_9388_t cntrCtrlRegisterN03Cl0Cr0_9388;                                        ///< 0x1801C154 : Counter Control Registers, n=0-3 (CL0 CR0)
    uint8_t rsvd_R1801C158[8];                                                                              ///< 0x1801C158 - 0x1801C15F : Reserved.
    CntrValRegisterN03Cl0Cr0_t cntrValRegisterN03Cl0Cr0;                                                    ///< 0x1801C160 : Counter Value Registers, n=0-3 (CL0 CR0)
    CntrValRegisterN03Cl0Cr0_9390_t cntrValRegisterN03Cl0Cr0_9390;                                          ///< 0x1801C164 : Counter Value Registers, n=0-3 (CL0 CR0)
    uint8_t rsvd_R1801C168[24];                                                                             ///< 0x1801C168 - 0x1801C17F : Reserved.
    uint32_t MAXSPEC_CL0_CR0;                                                                               ///< 0x1801C180 : ID Register 8 (CL0 CR0)
    uint32_t NUMC0KEY_CL0_CR0;                                                                              ///< 0x1801C184 : ID Register 9 (CL0 CR0)
    uint32_t NUMP1KEY_CL0_CR0;                                                                              ///< 0x1801C188 : ID Register 10 (CL0 CR0)
    uint32_t NUMP1SPC_CL0_CR0;                                                                              ///< 0x1801C18C : ID Register 11 (CL0 CR0)
    uint32_t NUMCONDKEY_CL0_CR0;                                                                            ///< 0x1801C190 : ID Register 12 (CL0 CR0)
    uint32_t NUMCONDSPC_CL0_CR0;                                                                            ///< 0x1801C194 : ID Register 13 (CL0 CR0)
    uint8_t rsvd_R1801C198[40];                                                                             ///< 0x1801C198 - 0x1801C1BF : Reserved.
    IdRegister11Cl0Cr0_9397_t idRegister11Cl0Cr0_9397;                                                      ///< 0x1801C1C0 : ID Register 11 (CL0 CR0)
    uint8_t rsvd_R1801C1C4[28];                                                                             ///< 0x1801C1C4 - 0x1801C1DF : Reserved.
    IdRegister0Cl0Cr0_t idRegister0Cl0Cr0;                                                                  ///< 0x1801C1E0 : ID Register 0 (CL0 CR0)
    IdRegister1Cl0Cr0_t idRegister1Cl0Cr0;                                                                  ///< 0x1801C1E4 : ID Register 1 (CL0 CR0)
    IdRegister2Cl0Cr0_t idRegister2Cl0Cr0;                                                                  ///< 0x1801C1E8 : ID Register 2 (CL0 CR0)
    IdRegister3Cl0Cr0_t idRegister3Cl0Cr0;                                                                  ///< 0x1801C1EC : ID Register 3 (CL0 CR0)
    IdRegister4Cl0Cr0_t idRegister4Cl0Cr0;                                                                  ///< 0x1801C1F0 : ID Register 4 (CL0 CR0)
    IdRegister5Cl0Cr0_t idRegister5Cl0Cr0;                                                                  ///< 0x1801C1F4 : ID Register 5 (CL0 CR0)
    uint8_t rsvd_R1801C1F8[16];                                                                             ///< 0x1801C1F8 - 0x1801C207 : Reserved.
    ResourceSelectioCtrlRegisterN231Cl0_t resourceSelectioCtrlRegisterN231Cl0;                              ///< 0x1801C208 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9405_t resourceSelectioCtrlRegisterN231Cl0_9405;                    ///< 0x1801C20C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9406_t resourceSelectioCtrlRegisterN231Cl0_9406;                    ///< 0x1801C210 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9407_t resourceSelectioCtrlRegisterN231Cl0_9407;                    ///< 0x1801C214 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9408_t resourceSelectioCtrlRegisterN231Cl0_9408;                    ///< 0x1801C218 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9409_t resourceSelectioCtrlRegisterN231Cl0_9409;                    ///< 0x1801C21C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9410_t resourceSelectioCtrlRegisterN231Cl0_9410;                    ///< 0x1801C220 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9411_t resourceSelectioCtrlRegisterN231Cl0_9411;                    ///< 0x1801C224 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9412_t resourceSelectioCtrlRegisterN231Cl0_9412;                    ///< 0x1801C228 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9413_t resourceSelectioCtrlRegisterN231Cl0_9413;                    ///< 0x1801C22C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9414_t resourceSelectioCtrlRegisterN231Cl0_9414;                    ///< 0x1801C230 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9415_t resourceSelectioCtrlRegisterN231Cl0_9415;                    ///< 0x1801C234 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9416_t resourceSelectioCtrlRegisterN231Cl0_9416;                    ///< 0x1801C238 : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    ResourceSelectioCtrlRegisterN231Cl0_9417_t resourceSelectioCtrlRegisterN231Cl0_9417;                    ///< 0x1801C23C : Resource Selection Control Registers, n=2-31 (CL0 CR0)
    uint8_t rsvd_R1801C240[64];                                                                             ///< 0x1801C240 - 0x1801C27F : Reserved.
    SingleShotComparatCtrlRegisterN07_t singleShotComparatCtrlRegisterN07;                                  ///< 0x1801C280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR0)
    SingleShotComparatCtrlRegisterN07_9419_t singleShotComparatCtrlRegisterN07_9419;                        ///< 0x1801C284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR0)
    uint8_t rsvd_R1801C288[24];                                                                             ///< 0x1801C288 - 0x1801C29F : Reserved.
    SingleShotComparatStatRegisterN07_t singleShotComparatStatRegisterN07;                                  ///< 0x1801C2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR0)
    SingleShotComparatStatRegisterN07_9421_t singleShotComparatStatRegisterN07_9421;                        ///< 0x1801C2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR0)
    uint8_t rsvd_R1801C2A8[88];                                                                             ///< 0x1801C2A8 - 0x1801C2FF : Reserved.
    OsLockAccessRegisterCl0Cr0_t osLockAccessRegisterCl0Cr0;                                                ///< 0x1801C300 : OS Lock Access Register (CL0 CR0)
    OsLockStatRegisterCl0Cr0_t osLockStatRegisterCl0Cr0;                                                    ///< 0x1801C304 : OS Lock Status Register (CL0 CR0)
    uint8_t rsvd_R1801C308[8];                                                                              ///< 0x1801C308 - 0x1801C30F : Reserved.
    PdCtrlRegisterCl0Cr0_t pdCtrlRegisterCl0Cr0;                                                            ///< 0x1801C310 : PowerDown Control Register (CL0 CR0)
    PdStatRegisterCl0Cr0_t pdStatRegisterCl0Cr0;                                                            ///< 0x1801C314 : PowerDown Status Register (CL0 CR0)
    uint8_t rsvd_R1801C318[232];                                                                            ///< 0x1801C318 - 0x1801C3FF : Reserved.
    uint32_t ADDRESS_CL0_CR0;                                                                               ///< 0x1801C400 : Address Comparator Value Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C404[124];                                                                            ///< 0x1801C404 - 0x1801C47F : Reserved.
    AddrComparatAccessTypeRegisterN015_t addrComparatAccessTypeRegisterN015;                                ///< 0x1801C480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C484[4];                                                                              ///< 0x1801C484 - 0x1801C487 : Reserved.
    AddrComparatAccessTypeRegisterN015_9428_t addrComparatAccessTypeRegisterN015_9428;                      ///< 0x1801C488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C48C[4];                                                                              ///< 0x1801C48C - 0x1801C48F : Reserved.
    AddrComparatAccessTypeRegisterN015_9429_t addrComparatAccessTypeRegisterN015_9429;                      ///< 0x1801C490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C494[4];                                                                              ///< 0x1801C494 - 0x1801C497 : Reserved.
    AddrComparatAccessTypeRegisterN015_9430_t addrComparatAccessTypeRegisterN015_9430;                      ///< 0x1801C498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C49C[4];                                                                              ///< 0x1801C49C - 0x1801C49F : Reserved.
    AddrComparatAccessTypeRegisterN015_9431_t addrComparatAccessTypeRegisterN015_9431;                      ///< 0x1801C4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C4A4[4];                                                                              ///< 0x1801C4A4 - 0x1801C4A7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9432_t addrComparatAccessTypeRegisterN015_9432;                      ///< 0x1801C4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C4AC[4];                                                                              ///< 0x1801C4AC - 0x1801C4AF : Reserved.
    AddrComparatAccessTypeRegisterN015_9433_t addrComparatAccessTypeRegisterN015_9433;                      ///< 0x1801C4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C4B4[4];                                                                              ///< 0x1801C4B4 - 0x1801C4B7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9434_t addrComparatAccessTypeRegisterN015_9434;                      ///< 0x1801C4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR0)
    uint8_t rsvd_R1801C4BC[68];                                                                             ///< 0x1801C4BC - 0x1801C4FF : Reserved.
    uint32_t VALUE_CL0_CR0;                                                                                 ///< 0x1801C500 : Data Value Comparator Value Registers, n=0-7 (CL0 CR0)
    uint8_t rsvd_R1801C504[124];                                                                            ///< 0x1801C504 - 0x1801C57F : Reserved.
    uint32_t MASK_CL0_CR0;                                                                                  ///< 0x1801C580 : Data Value Comparator Mask Registers, n=0-7 (CL0 CR0)
    uint8_t rsvd_R1801C584[252];                                                                            ///< 0x1801C584 - 0x1801C67F : Reserved.
    ContextIdComparatCtrlRegister0Cl0Cr0_t contextIdComparatCtrlRegister0Cl0Cr0;                            ///< 0x1801C680 : Context ID Comparator Control Register 0 (CL0 CR0)
    uint8_t rsvd_R1801C684[2172];                                                                           ///< 0x1801C684 - 0x1801CEFF : Reserved.
    IntegratModeCtrlRegisterCl0Cr0_t integratModeCtrlRegisterCl0Cr0;                                        ///< 0x1801CF00 : Integration Mode Control register (CL0 CR0)
    uint8_t rsvd_R1801CF04[156];                                                                            ///< 0x1801CF04 - 0x1801CF9F : Reserved.
    ClaimTagSetRegisterCl0Cr0_t claimTagSetRegisterCl0Cr0;                                                  ///< 0x1801CFA0 : Claim Tag Set register (CL0 CR0)
    ClaimTagClrRegisterCl0Cr0_t claimTagClrRegisterCl0Cr0;                                                  ///< 0x1801CFA4 : Claim Tag Clear register (CL0 CR0)
    DeviceAffinityRegister0Cl0Cr0_t deviceAffinityRegister0Cl0Cr0;                                          ///< 0x1801CFA8 : Device Affinity register 0 (CL0 CR0)
    DeviceAffinityRegister1Cl0Cr0_t deviceAffinityRegister1Cl0Cr0;                                          ///< 0x1801CFAC : Device Affinity register 1 (CL0 CR0)
    uint8_t rsvd_R1801CFB0[4];                                                                              ///< 0x1801CFB0 - 0x1801CFB3 : Reserved.
    SwLockStatRegisterCl0Cr0_t swLockStatRegisterCl0Cr0;                                                    ///< 0x1801CFB4 : Software Lock Status Register (CL0 CR0)
    AuthentiStatRegisterCl0Cr0_t authentiStatRegisterCl0Cr0;                                                ///< 0x1801CFB8 : Authentication Status register (CL0 CR0)
    DeviceArchitecRegisterCl0Cr0_t deviceArchitecRegisterCl0Cr0;                                            ///< 0x1801CFBC : Device Architecture register (CL0 CR0)
    uint8_t rsvd_R1801CFC0[12];                                                                             ///< 0x1801CFC0 - 0x1801CFCB : Reserved.
    DeviceTypeRegisterCl0Cr0_t deviceTypeRegisterCl0Cr0;                                                    ///< 0x1801CFCC : Device Type register (CL0 CR0)
    Trcpidr4Cl0Cr0_t trcpidr4Cl0Cr0;                                                                        ///< 0x1801CFD0 : TRCPIDR4 (CL0 CR0)
    uint8_t rsvd_R1801CFD4[12];                                                                             ///< 0x1801CFD4 - 0x1801CFDF : Reserved.
    Trcpidr0Cl0Cr0_t trcpidr0Cl0Cr0;                                                                        ///< 0x1801CFE0 : TRCPIDR0 (CL0 CR0)
    Trcpidr1Cl0Cr0_t trcpidr1Cl0Cr0;                                                                        ///< 0x1801CFE4 : TRCPIDR1 (CL0 CR0)
    Trcpidr2Cl0Cr0_t trcpidr2Cl0Cr0;                                                                        ///< 0x1801CFE8 : TRCPIDR2 (CL0 CR0)
    Trcpidr3Cl0Cr0_t trcpidr3Cl0Cr0;                                                                        ///< 0x1801CFEC : TRCPIDR3 (CL0 CR0)
    Trccidr0Cl0Cr0_t trccidr0Cl0Cr0;                                                                        ///< 0x1801CFF0 : TRCCIDR0 (CL0 CR0)
    Trccidr1Cl0Cr0_t trccidr1Cl0Cr0;                                                                        ///< 0x1801CFF4 : TRCCIDR1 (CL0 CR0)
    Trccidr2Cl0Cr0_t trccidr2Cl0Cr0;                                                                        ///< 0x1801CFF8 : TRCCIDR2 (CL0 CR0)
    Trccidr3Cl0Cr0_t trccidr3Cl0Cr0;                                                                        ///< 0x1801CFFC : TRCCIDR3 (CL0 CR0)
    uint8_t rsvd_R1801D000[4];                                                                              ///< 0x1801D000 - 0x1801D003 : Reserved.
    ProgrammCtrlRegisterCl0Cr1_t programmCtrlRegisterCl0Cr1;                                                ///< 0x1801D004 : Programming Control Register (CL0 CR1)
    uint8_t rsvd_R1801D008[4];                                                                              ///< 0x1801D008 - 0x1801D00B : Reserved.
    TraceStatRegisterCl0Cr1_t traceStatRegisterCl0Cr1;                                                      ///< 0x1801D00C : Trace Status Register (CL0 CR1)
    TraceCfgRegisterCl0Cr1_t traceCfgRegisterCl0Cr1;                                                        ///< 0x1801D010 : Trace Configuration Register (CL0 CR1)
    uint8_t rsvd_R1801D014[12];                                                                             ///< 0x1801D014 - 0x1801D01F : Reserved.
    EvtCtrl0RegisterCl0Cr1_t evtCtrl0RegisterCl0Cr1;                                                        ///< 0x1801D020 : Event Control 0 Register (CL0 CR1)
    EvtCtrl1RegisterCl0Cr1_t evtCtrl1RegisterCl0Cr1;                                                        ///< 0x1801D024 : Event Control 1 Register (CL0 CR1)
    uint8_t rsvd_R1801D028[4];                                                                              ///< 0x1801D028 - 0x1801D02B : Reserved.
    StallCtrlRegisterCl0Cr1_t stallCtrlRegisterCl0Cr1;                                                      ///< 0x1801D02C : Stall Control Register (CL0 CR1)
    GlobalTsCtrlRegisterCl0Cr1_t globalTsCtrlRegisterCl0Cr1;                                                ///< 0x1801D030 : Global Timestamp Control Register (CL0 CR1)
    SyncPeriodRegisterCl0Cr1_t syncPeriodRegisterCl0Cr1;                                                    ///< 0x1801D034 : Synchronization Period Register (CL0 CR1)
    CycleCntCtrlRegisterCl0Cr1_t cycleCntCtrlRegisterCl0Cr1;                                                ///< 0x1801D038 : Cycle Count Control Register (CL0 CR1)
    BranchBroadcasCtrlRegisterCl0Cr1_t branchBroadcasCtrlRegisterCl0Cr1;                                    ///< 0x1801D03C : Branch Broadcast Control Register (CL0 CR1)
    TraceIdRegisterCl0Cr1_t traceIdRegisterCl0Cr1;                                                          ///< 0x1801D040 : Trace ID Register (CL0 CR1)
    uint8_t rsvd_R1801D044[60];                                                                             ///< 0x1801D044 - 0x1801D07F : Reserved.
    ViewinstMainCtrlRegisterCl0Cr1_t viewinstMainCtrlRegisterCl0Cr1;                                        ///< 0x1801D080 : ViewInst Main Control Register (CL0 CR1)
    ViewinstIncludeExcludeCtrlRegisterCl0Cr1_t viewinstIncludeExcludeCtrlRegisterCl0Cr1;                    ///< 0x1801D084 : ViewInst Include-Exclude Control Register (CL0 CR1)
    ViewinstStartStopCtrlRegisterCl0Cr1_t viewinstStartStopCtrlRegisterCl0Cr1;                              ///< 0x1801D088 : ViewInst Start-Stop Control Register (CL0 CR1)
    uint8_t rsvd_R1801D08C[116];                                                                            ///< 0x1801D08C - 0x1801D0FF : Reserved.
    SeqStateTransitiCtrlRegisterN02_9470_t seqStateTransitiCtrlRegisterN02_9470;                            ///< 0x1801D100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
    SeqStateTransitiCtrlRegisterN02_9471_t seqStateTransitiCtrlRegisterN02_9471;                            ///< 0x1801D104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
    SeqStateTransitiCtrlRegisterN02_9472_t seqStateTransitiCtrlRegisterN02_9472;                            ///< 0x1801D108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR1)
    uint8_t rsvd_R1801D10C[12];                                                                             ///< 0x1801D10C - 0x1801D117 : Reserved.
    SeqRstCtrlRegisterCl0Cr1_t seqRstCtrlRegisterCl0Cr1;                                                    ///< 0x1801D118 : Sequencer Reset Control Register (CL0 CR1)
    SeqStateRegisterCl0Cr1_t seqStateRegisterCl0Cr1;                                                        ///< 0x1801D11C : Sequencer State Register (CL0 CR1)
    uint8_t rsvd_R1801D120[32];                                                                             ///< 0x1801D120 - 0x1801D13F : Reserved.
    CntrReloadValRegisterN03Cl0_9475_t cntrReloadValRegisterN03Cl0_9475;                                    ///< 0x1801D140 : Counter Reload Value Registers, n=0-3 (CL0 CR1)
    CntrReloadValRegisterN03Cl0_9476_t cntrReloadValRegisterN03Cl0_9476;                                    ///< 0x1801D144 : Counter Reload Value Registers, n=0-3 (CL0 CR1)
    uint8_t rsvd_R1801D148[8];                                                                              ///< 0x1801D148 - 0x1801D14F : Reserved.
    CntrCtrlRegisterN03Cl0Cr1_t cntrCtrlRegisterN03Cl0Cr1;                                                  ///< 0x1801D150 : Counter Control Registers, n=0-3 (CL0 CR1)
    CntrCtrlRegisterN03Cl0Cr1_9478_t cntrCtrlRegisterN03Cl0Cr1_9478;                                        ///< 0x1801D154 : Counter Control Registers, n=0-3 (CL0 CR1)
    uint8_t rsvd_R1801D158[8];                                                                              ///< 0x1801D158 - 0x1801D15F : Reserved.
    CntrValRegisterN03Cl0Cr1_t cntrValRegisterN03Cl0Cr1;                                                    ///< 0x1801D160 : Counter Value Registers, n=0-3 (CL0 CR1)
    CntrValRegisterN03Cl0Cr1_9480_t cntrValRegisterN03Cl0Cr1_9480;                                          ///< 0x1801D164 : Counter Value Registers, n=0-3 (CL0 CR1)
    uint8_t rsvd_R1801D168[24];                                                                             ///< 0x1801D168 - 0x1801D17F : Reserved.
    uint32_t MAXSPEC_CL0_CR1;                                                                               ///< 0x1801D180 : ID Register 8 (CL0 CR1)
    uint32_t NUMC0KEY_CL0_CR1;                                                                              ///< 0x1801D184 : ID Register 9 (CL0 CR1)
    uint32_t NUMP1KEY_CL0_CR1;                                                                              ///< 0x1801D188 : ID Register 10 (CL0 CR1)
    uint32_t NUMP1SPC_CL0_CR1;                                                                              ///< 0x1801D18C : ID Register 11 (CL0 CR1)
    uint32_t NUMCONDKEY_CL0_CR1;                                                                            ///< 0x1801D190 : ID Register 12 (CL0 CR1)
    uint32_t NUMCONDSPC_CL0_CR1;                                                                            ///< 0x1801D194 : ID Register 13 (CL0 CR1)
    uint8_t rsvd_R1801D198[40];                                                                             ///< 0x1801D198 - 0x1801D1BF : Reserved.
    IdRegister11Cl0Cr1_9487_t idRegister11Cl0Cr1_9487;                                                      ///< 0x1801D1C0 : ID Register 11 (CL0 CR1)
    uint8_t rsvd_R1801D1C4[28];                                                                             ///< 0x1801D1C4 - 0x1801D1DF : Reserved.
    IdRegister0Cl0Cr1_t idRegister0Cl0Cr1;                                                                  ///< 0x1801D1E0 : ID Register 0 (CL0 CR1)
    IdRegister1Cl0Cr1_t idRegister1Cl0Cr1;                                                                  ///< 0x1801D1E4 : ID Register 1 (CL0 CR1)
    IdRegister2Cl0Cr1_t idRegister2Cl0Cr1;                                                                  ///< 0x1801D1E8 : ID Register 2 (CL0 CR1)
    IdRegister3Cl0Cr1_t idRegister3Cl0Cr1;                                                                  ///< 0x1801D1EC : ID Register 3 (CL0 CR1)
    IdRegister4Cl0Cr1_t idRegister4Cl0Cr1;                                                                  ///< 0x1801D1F0 : ID Register 4 (CL0 CR1)
    IdRegister5Cl0Cr1_t idRegister5Cl0Cr1;                                                                  ///< 0x1801D1F4 : ID Register 5 (CL0 CR1)
    uint8_t rsvd_R1801D1F8[16];                                                                             ///< 0x1801D1F8 - 0x1801D207 : Reserved.
    ResourceSelectioCtrlRegisterN231Cl0_9494_t resourceSelectioCtrlRegisterN231Cl0_9494;                    ///< 0x1801D208 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9495_t resourceSelectioCtrlRegisterN231Cl0_9495;                    ///< 0x1801D20C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9496_t resourceSelectioCtrlRegisterN231Cl0_9496;                    ///< 0x1801D210 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9497_t resourceSelectioCtrlRegisterN231Cl0_9497;                    ///< 0x1801D214 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9498_t resourceSelectioCtrlRegisterN231Cl0_9498;                    ///< 0x1801D218 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9499_t resourceSelectioCtrlRegisterN231Cl0_9499;                    ///< 0x1801D21C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9500_t resourceSelectioCtrlRegisterN231Cl0_9500;                    ///< 0x1801D220 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9501_t resourceSelectioCtrlRegisterN231Cl0_9501;                    ///< 0x1801D224 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9502_t resourceSelectioCtrlRegisterN231Cl0_9502;                    ///< 0x1801D228 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9503_t resourceSelectioCtrlRegisterN231Cl0_9503;                    ///< 0x1801D22C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9504_t resourceSelectioCtrlRegisterN231Cl0_9504;                    ///< 0x1801D230 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9505_t resourceSelectioCtrlRegisterN231Cl0_9505;                    ///< 0x1801D234 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9506_t resourceSelectioCtrlRegisterN231Cl0_9506;                    ///< 0x1801D238 : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    ResourceSelectioCtrlRegisterN231Cl0_9507_t resourceSelectioCtrlRegisterN231Cl0_9507;                    ///< 0x1801D23C : Resource Selection Control Registers, n=2-31 (CL0 CR1)
    uint8_t rsvd_R1801D240[64];                                                                             ///< 0x1801D240 - 0x1801D27F : Reserved.
    SingleShotComparatCtrlRegisterN07_9508_t singleShotComparatCtrlRegisterN07_9508;                        ///< 0x1801D280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR1)
    SingleShotComparatCtrlRegisterN07_9509_t singleShotComparatCtrlRegisterN07_9509;                        ///< 0x1801D284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR1)
    uint8_t rsvd_R1801D288[24];                                                                             ///< 0x1801D288 - 0x1801D29F : Reserved.
    SingleShotComparatStatRegisterN07_9510_t singleShotComparatStatRegisterN07_9510;                        ///< 0x1801D2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR1)
    SingleShotComparatStatRegisterN07_9511_t singleShotComparatStatRegisterN07_9511;                        ///< 0x1801D2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR1)
    uint8_t rsvd_R1801D2A8[88];                                                                             ///< 0x1801D2A8 - 0x1801D2FF : Reserved.
    OsLockAccessRegisterCl0Cr1_t osLockAccessRegisterCl0Cr1;                                                ///< 0x1801D300 : OS Lock Access Register (CL0 CR1)
    OsLockStatRegisterCl0Cr1_t osLockStatRegisterCl0Cr1;                                                    ///< 0x1801D304 : OS Lock Status Register (CL0 CR1)
    uint8_t rsvd_R1801D308[8];                                                                              ///< 0x1801D308 - 0x1801D30F : Reserved.
    PdCtrlRegisterCl0Cr1_t pdCtrlRegisterCl0Cr1;                                                            ///< 0x1801D310 : PowerDown Control Register (CL0 CR1)
    PdStatRegisterCl0Cr1_t pdStatRegisterCl0Cr1;                                                            ///< 0x1801D314 : PowerDown Status Register (CL0 CR1)
    uint8_t rsvd_R1801D318[232];                                                                            ///< 0x1801D318 - 0x1801D3FF : Reserved.
    uint32_t ADDRESS_CL0_CR1;                                                                               ///< 0x1801D400 : Address Comparator Value Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D404[124];                                                                            ///< 0x1801D404 - 0x1801D47F : Reserved.
    AddrComparatAccessTypeRegisterN015_9517_t addrComparatAccessTypeRegisterN015_9517;                      ///< 0x1801D480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D484[4];                                                                              ///< 0x1801D484 - 0x1801D487 : Reserved.
    AddrComparatAccessTypeRegisterN015_9518_t addrComparatAccessTypeRegisterN015_9518;                      ///< 0x1801D488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D48C[4];                                                                              ///< 0x1801D48C - 0x1801D48F : Reserved.
    AddrComparatAccessTypeRegisterN015_9519_t addrComparatAccessTypeRegisterN015_9519;                      ///< 0x1801D490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D494[4];                                                                              ///< 0x1801D494 - 0x1801D497 : Reserved.
    AddrComparatAccessTypeRegisterN015_9520_t addrComparatAccessTypeRegisterN015_9520;                      ///< 0x1801D498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D49C[4];                                                                              ///< 0x1801D49C - 0x1801D49F : Reserved.
    AddrComparatAccessTypeRegisterN015_9521_t addrComparatAccessTypeRegisterN015_9521;                      ///< 0x1801D4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D4A4[4];                                                                              ///< 0x1801D4A4 - 0x1801D4A7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9522_t addrComparatAccessTypeRegisterN015_9522;                      ///< 0x1801D4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D4AC[4];                                                                              ///< 0x1801D4AC - 0x1801D4AF : Reserved.
    AddrComparatAccessTypeRegisterN015_9523_t addrComparatAccessTypeRegisterN015_9523;                      ///< 0x1801D4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D4B4[4];                                                                              ///< 0x1801D4B4 - 0x1801D4B7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9524_t addrComparatAccessTypeRegisterN015_9524;                      ///< 0x1801D4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR1)
    uint8_t rsvd_R1801D4BC[68];                                                                             ///< 0x1801D4BC - 0x1801D4FF : Reserved.
    uint32_t VALUE_CL0_CR1;                                                                                 ///< 0x1801D500 : Data Value Comparator Value Registers, n=0-7 (CL0 CR1)
    uint8_t rsvd_R1801D504[124];                                                                            ///< 0x1801D504 - 0x1801D57F : Reserved.
    uint32_t MASK_CL0_CR1;                                                                                  ///< 0x1801D580 : Data Value Comparator Mask Registers, n=0-7 (CL0 CR1)
    uint8_t rsvd_R1801D584[252];                                                                            ///< 0x1801D584 - 0x1801D67F : Reserved.
    ContextIdComparatCtrlRegister0Cl0Cr1_t contextIdComparatCtrlRegister0Cl0Cr1;                            ///< 0x1801D680 : Context ID Comparator Control Register 0 (CL0 CR1)
    uint8_t rsvd_R1801D684[2172];                                                                           ///< 0x1801D684 - 0x1801DEFF : Reserved.
    IntegratModeCtrlRegisterCl0Cr1_t integratModeCtrlRegisterCl0Cr1;                                        ///< 0x1801DF00 : Integration Mode Control register (CL0 CR1)
    uint8_t rsvd_R1801DF04[156];                                                                            ///< 0x1801DF04 - 0x1801DF9F : Reserved.
    ClaimTagSetRegisterCl0Cr1_t claimTagSetRegisterCl0Cr1;                                                  ///< 0x1801DFA0 : Claim Tag Set register (CL0 CR1)
    ClaimTagClrRegisterCl0Cr1_t claimTagClrRegisterCl0Cr1;                                                  ///< 0x1801DFA4 : Claim Tag Clear register (CL0 CR1)
    DeviceAffinityRegister0Cl0Cr1_t deviceAffinityRegister0Cl0Cr1;                                          ///< 0x1801DFA8 : Device Affinity register 0 (CL0 CR1)
    DeviceAffinityRegister1Cl0Cr1_t deviceAffinityRegister1Cl0Cr1;                                          ///< 0x1801DFAC : Device Affinity register 1 (CL0 CR1)
    uint8_t rsvd_R1801DFB0[4];                                                                              ///< 0x1801DFB0 - 0x1801DFB3 : Reserved.
    SwLockStatRegisterCl0Cr1_t swLockStatRegisterCl0Cr1;                                                    ///< 0x1801DFB4 : Software Lock Status Register (CL0 CR1)
    AuthentiStatRegisterCl0Cr1_t authentiStatRegisterCl0Cr1;                                                ///< 0x1801DFB8 : Authentication Status register (CL0 CR1)
    DeviceArchitecRegisterCl0Cr1_t deviceArchitecRegisterCl0Cr1;                                            ///< 0x1801DFBC : Device Architecture register (CL0 CR1)
    uint8_t rsvd_R1801DFC0[12];                                                                             ///< 0x1801DFC0 - 0x1801DFCB : Reserved.
    DeviceTypeRegisterCl0Cr1_t deviceTypeRegisterCl0Cr1;                                                    ///< 0x1801DFCC : Device Type register (CL0 CR1)
    Trcpidr4Cl0Cr1_t trcpidr4Cl0Cr1;                                                                        ///< 0x1801DFD0 : TRCPIDR4 (CL0 CR1)
    uint8_t rsvd_R1801DFD4[12];                                                                             ///< 0x1801DFD4 - 0x1801DFDF : Reserved.
    Trcpidr0Cl0Cr1_t trcpidr0Cl0Cr1;                                                                        ///< 0x1801DFE0 : TRCPIDR0 (CL0 CR1)
    Trcpidr1Cl0Cr1_t trcpidr1Cl0Cr1;                                                                        ///< 0x1801DFE4 : TRCPIDR1 (CL0 CR1)
    Trcpidr2Cl0Cr1_t trcpidr2Cl0Cr1;                                                                        ///< 0x1801DFE8 : TRCPIDR2 (CL0 CR1)
    Trcpidr3Cl0Cr1_t trcpidr3Cl0Cr1;                                                                        ///< 0x1801DFEC : TRCPIDR3 (CL0 CR1)
    Trccidr0Cl0Cr1_t trccidr0Cl0Cr1;                                                                        ///< 0x1801DFF0 : TRCCIDR0 (CL0 CR1)
    Trccidr1Cl0Cr1_t trccidr1Cl0Cr1;                                                                        ///< 0x1801DFF4 : TRCCIDR1 (CL0 CR1)
    Trccidr2Cl0Cr1_t trccidr2Cl0Cr1;                                                                        ///< 0x1801DFF8 : TRCCIDR2 (CL0 CR1)
    Trccidr3Cl0Cr1_t trccidr3Cl0Cr1;                                                                        ///< 0x1801DFFC : TRCCIDR3 (CL0 CR1)
    uint8_t rsvd_R1801E000[4];                                                                              ///< 0x1801E000 - 0x1801E003 : Reserved.
    ProgrammCtrlRegisterCl0Cr2_t programmCtrlRegisterCl0Cr2;                                                ///< 0x1801E004 : Programming Control Register (CL0 CR2)
    uint8_t rsvd_R1801E008[4];                                                                              ///< 0x1801E008 - 0x1801E00B : Reserved.
    TraceStatRegisterCl0Cr2_t traceStatRegisterCl0Cr2;                                                      ///< 0x1801E00C : Trace Status Register (CL0 CR2)
    TraceCfgRegisterCl0Cr2_t traceCfgRegisterCl0Cr2;                                                        ///< 0x1801E010 : Trace Configuration Register (CL0 CR2)
    uint8_t rsvd_R1801E014[12];                                                                             ///< 0x1801E014 - 0x1801E01F : Reserved.
    EvtCtrl0RegisterCl0Cr2_t evtCtrl0RegisterCl0Cr2;                                                        ///< 0x1801E020 : Event Control 0 Register (CL0 CR2)
    EvtCtrl1RegisterCl0Cr2_t evtCtrl1RegisterCl0Cr2;                                                        ///< 0x1801E024 : Event Control 1 Register (CL0 CR2)
    uint8_t rsvd_R1801E028[4];                                                                              ///< 0x1801E028 - 0x1801E02B : Reserved.
    StallCtrlRegisterCl0Cr2_t stallCtrlRegisterCl0Cr2;                                                      ///< 0x1801E02C : Stall Control Register (CL0 CR2)
    GlobalTsCtrlRegisterCl0Cr2_t globalTsCtrlRegisterCl0Cr2;                                                ///< 0x1801E030 : Global Timestamp Control Register (CL0 CR2)
    SyncPeriodRegisterCl0Cr2_t syncPeriodRegisterCl0Cr2;                                                    ///< 0x1801E034 : Synchronization Period Register (CL0 CR2)
    CycleCntCtrlRegisterCl0Cr2_t cycleCntCtrlRegisterCl0Cr2;                                                ///< 0x1801E038 : Cycle Count Control Register (CL0 CR2)
    BranchBroadcasCtrlRegisterCl0Cr2_t branchBroadcasCtrlRegisterCl0Cr2;                                    ///< 0x1801E03C : Branch Broadcast Control Register (CL0 CR2)
    TraceIdRegisterCl0Cr2_t traceIdRegisterCl0Cr2;                                                          ///< 0x1801E040 : Trace ID Register (CL0 CR2)
    uint8_t rsvd_R1801E044[60];                                                                             ///< 0x1801E044 - 0x1801E07F : Reserved.
    ViewinstMainCtrlRegisterCl0Cr2_t viewinstMainCtrlRegisterCl0Cr2;                                        ///< 0x1801E080 : ViewInst Main Control Register (CL0 CR2)
    ViewinstIncludeExcludeCtrlRegisterCl0Cr2_t viewinstIncludeExcludeCtrlRegisterCl0Cr2;                    ///< 0x1801E084 : ViewInst Include-Exclude Control Register (CL0 CR2)
    ViewinstStartStopCtrlRegisterCl0Cr2_t viewinstStartStopCtrlRegisterCl0Cr2;                              ///< 0x1801E088 : ViewInst Start-Stop Control Register (CL0 CR2)
    uint8_t rsvd_R1801E08C[116];                                                                            ///< 0x1801E08C - 0x1801E0FF : Reserved.
    SeqStateTransitiCtrlRegisterN02_9560_t seqStateTransitiCtrlRegisterN02_9560;                            ///< 0x1801E100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
    SeqStateTransitiCtrlRegisterN02_9561_t seqStateTransitiCtrlRegisterN02_9561;                            ///< 0x1801E104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
    SeqStateTransitiCtrlRegisterN02_9562_t seqStateTransitiCtrlRegisterN02_9562;                            ///< 0x1801E108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR2)
    uint8_t rsvd_R1801E10C[12];                                                                             ///< 0x1801E10C - 0x1801E117 : Reserved.
    SeqRstCtrlRegisterCl0Cr2_t seqRstCtrlRegisterCl0Cr2;                                                    ///< 0x1801E118 : Sequencer Reset Control Register (CL0 CR2)
    SeqStateRegisterCl0Cr2_t seqStateRegisterCl0Cr2;                                                        ///< 0x1801E11C : Sequencer State Register (CL0 CR2)
    uint8_t rsvd_R1801E120[32];                                                                             ///< 0x1801E120 - 0x1801E13F : Reserved.
    CntrReloadValRegisterN03Cl0_9565_t cntrReloadValRegisterN03Cl0_9565;                                    ///< 0x1801E140 : Counter Reload Value Registers, n=0-3 (CL0 CR2)
    CntrReloadValRegisterN03Cl0_9566_t cntrReloadValRegisterN03Cl0_9566;                                    ///< 0x1801E144 : Counter Reload Value Registers, n=0-3 (CL0 CR2)
    uint8_t rsvd_R1801E148[8];                                                                              ///< 0x1801E148 - 0x1801E14F : Reserved.
    CntrCtrlRegisterN03Cl0Cr2_t cntrCtrlRegisterN03Cl0Cr2;                                                  ///< 0x1801E150 : Counter Control Registers, n=0-3 (CL0 CR2)
    CntrCtrlRegisterN03Cl0Cr2_9568_t cntrCtrlRegisterN03Cl0Cr2_9568;                                        ///< 0x1801E154 : Counter Control Registers, n=0-3 (CL0 CR2)
    uint8_t rsvd_R1801E158[8];                                                                              ///< 0x1801E158 - 0x1801E15F : Reserved.
    CntrValRegisterN03Cl0Cr2_t cntrValRegisterN03Cl0Cr2;                                                    ///< 0x1801E160 : Counter Value Registers, n=0-3 (CL0 CR2)
    CntrValRegisterN03Cl0Cr2_9570_t cntrValRegisterN03Cl0Cr2_9570;                                          ///< 0x1801E164 : Counter Value Registers, n=0-3 (CL0 CR2)
    uint8_t rsvd_R1801E168[24];                                                                             ///< 0x1801E168 - 0x1801E17F : Reserved.
    uint32_t MAXSPEC_CL0_CR2;                                                                               ///< 0x1801E180 : ID Register 8 (CL0 CR2)
    uint32_t NUMC0KEY_CL0_CR2;                                                                              ///< 0x1801E184 : ID Register 9 (CL0 CR2)
    uint32_t NUMP1KEY_CL0_CR2;                                                                              ///< 0x1801E188 : ID Register 10 (CL0 CR2)
    uint32_t NUMP1SPC_CL0_CR2;                                                                              ///< 0x1801E18C : ID Register 11 (CL0 CR2)
    uint32_t NUMCONDKEY_CL0_CR2;                                                                            ///< 0x1801E190 : ID Register 12 (CL0 CR2)
    uint32_t NUMCONDSPC_CL0_CR2;                                                                            ///< 0x1801E194 : ID Register 13 (CL0 CR2)
    uint8_t rsvd_R1801E198[40];                                                                             ///< 0x1801E198 - 0x1801E1BF : Reserved.
    IdRegister11Cl0Cr2_9577_t idRegister11Cl0Cr2_9577;                                                      ///< 0x1801E1C0 : ID Register 11 (CL0 CR2)
    uint8_t rsvd_R1801E1C4[28];                                                                             ///< 0x1801E1C4 - 0x1801E1DF : Reserved.
    IdRegister0Cl0Cr2_t idRegister0Cl0Cr2;                                                                  ///< 0x1801E1E0 : ID Register 0 (CL0 CR2)
    IdRegister1Cl0Cr2_t idRegister1Cl0Cr2;                                                                  ///< 0x1801E1E4 : ID Register 1 (CL0 CR2)
    IdRegister2Cl0Cr2_t idRegister2Cl0Cr2;                                                                  ///< 0x1801E1E8 : ID Register 2 (CL0 CR2)
    IdRegister3Cl0Cr2_t idRegister3Cl0Cr2;                                                                  ///< 0x1801E1EC : ID Register 3 (CL0 CR2)
    IdRegister4Cl0Cr2_t idRegister4Cl0Cr2;                                                                  ///< 0x1801E1F0 : ID Register 4 (CL0 CR2)
    IdRegister5Cl0Cr2_t idRegister5Cl0Cr2;                                                                  ///< 0x1801E1F4 : ID Register 5 (CL0 CR2)
    uint8_t rsvd_R1801E1F8[16];                                                                             ///< 0x1801E1F8 - 0x1801E207 : Reserved.
    ResourceSelectioCtrlRegisterN231Cl0_9584_t resourceSelectioCtrlRegisterN231Cl0_9584;                    ///< 0x1801E208 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9585_t resourceSelectioCtrlRegisterN231Cl0_9585;                    ///< 0x1801E20C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9586_t resourceSelectioCtrlRegisterN231Cl0_9586;                    ///< 0x1801E210 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9587_t resourceSelectioCtrlRegisterN231Cl0_9587;                    ///< 0x1801E214 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9588_t resourceSelectioCtrlRegisterN231Cl0_9588;                    ///< 0x1801E218 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9589_t resourceSelectioCtrlRegisterN231Cl0_9589;                    ///< 0x1801E21C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9590_t resourceSelectioCtrlRegisterN231Cl0_9590;                    ///< 0x1801E220 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9591_t resourceSelectioCtrlRegisterN231Cl0_9591;                    ///< 0x1801E224 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9592_t resourceSelectioCtrlRegisterN231Cl0_9592;                    ///< 0x1801E228 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9593_t resourceSelectioCtrlRegisterN231Cl0_9593;                    ///< 0x1801E22C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9594_t resourceSelectioCtrlRegisterN231Cl0_9594;                    ///< 0x1801E230 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9595_t resourceSelectioCtrlRegisterN231Cl0_9595;                    ///< 0x1801E234 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9596_t resourceSelectioCtrlRegisterN231Cl0_9596;                    ///< 0x1801E238 : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    ResourceSelectioCtrlRegisterN231Cl0_9597_t resourceSelectioCtrlRegisterN231Cl0_9597;                    ///< 0x1801E23C : Resource Selection Control Registers, n=2-31 (CL0 CR2)
    uint8_t rsvd_R1801E240[64];                                                                             ///< 0x1801E240 - 0x1801E27F : Reserved.
    SingleShotComparatCtrlRegisterN07_9598_t singleShotComparatCtrlRegisterN07_9598;                        ///< 0x1801E280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR2)
    SingleShotComparatCtrlRegisterN07_9599_t singleShotComparatCtrlRegisterN07_9599;                        ///< 0x1801E284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR2)
    uint8_t rsvd_R1801E288[24];                                                                             ///< 0x1801E288 - 0x1801E29F : Reserved.
    SingleShotComparatStatRegisterN07_9600_t singleShotComparatStatRegisterN07_9600;                        ///< 0x1801E2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR2)
    SingleShotComparatStatRegisterN07_9601_t singleShotComparatStatRegisterN07_9601;                        ///< 0x1801E2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR2)
    uint8_t rsvd_R1801E2A8[88];                                                                             ///< 0x1801E2A8 - 0x1801E2FF : Reserved.
    OsLockAccessRegisterCl0Cr2_t osLockAccessRegisterCl0Cr2;                                                ///< 0x1801E300 : OS Lock Access Register (CL0 CR2)
    OsLockStatRegisterCl0Cr2_t osLockStatRegisterCl0Cr2;                                                    ///< 0x1801E304 : OS Lock Status Register (CL0 CR2)
    uint8_t rsvd_R1801E308[8];                                                                              ///< 0x1801E308 - 0x1801E30F : Reserved.
    PdCtrlRegisterCl0Cr2_t pdCtrlRegisterCl0Cr2;                                                            ///< 0x1801E310 : PowerDown Control Register (CL0 CR2)
    PdStatRegisterCl0Cr2_t pdStatRegisterCl0Cr2;                                                            ///< 0x1801E314 : PowerDown Status Register (CL0 CR2)
    uint8_t rsvd_R1801E318[232];                                                                            ///< 0x1801E318 - 0x1801E3FF : Reserved.
    uint32_t ADDRESS_CL0_CR2;                                                                               ///< 0x1801E400 : Address Comparator Value Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E404[124];                                                                            ///< 0x1801E404 - 0x1801E47F : Reserved.
    AddrComparatAccessTypeRegisterN015_9607_t addrComparatAccessTypeRegisterN015_9607;                      ///< 0x1801E480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E484[4];                                                                              ///< 0x1801E484 - 0x1801E487 : Reserved.
    AddrComparatAccessTypeRegisterN015_9608_t addrComparatAccessTypeRegisterN015_9608;                      ///< 0x1801E488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E48C[4];                                                                              ///< 0x1801E48C - 0x1801E48F : Reserved.
    AddrComparatAccessTypeRegisterN015_9609_t addrComparatAccessTypeRegisterN015_9609;                      ///< 0x1801E490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E494[4];                                                                              ///< 0x1801E494 - 0x1801E497 : Reserved.
    AddrComparatAccessTypeRegisterN015_9610_t addrComparatAccessTypeRegisterN015_9610;                      ///< 0x1801E498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E49C[4];                                                                              ///< 0x1801E49C - 0x1801E49F : Reserved.
    AddrComparatAccessTypeRegisterN015_9611_t addrComparatAccessTypeRegisterN015_9611;                      ///< 0x1801E4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E4A4[4];                                                                              ///< 0x1801E4A4 - 0x1801E4A7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9612_t addrComparatAccessTypeRegisterN015_9612;                      ///< 0x1801E4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E4AC[4];                                                                              ///< 0x1801E4AC - 0x1801E4AF : Reserved.
    AddrComparatAccessTypeRegisterN015_9613_t addrComparatAccessTypeRegisterN015_9613;                      ///< 0x1801E4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E4B4[4];                                                                              ///< 0x1801E4B4 - 0x1801E4B7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9614_t addrComparatAccessTypeRegisterN015_9614;                      ///< 0x1801E4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR2)
    uint8_t rsvd_R1801E4BC[68];                                                                             ///< 0x1801E4BC - 0x1801E4FF : Reserved.
    uint32_t VALUE_CL0_CR2;                                                                                 ///< 0x1801E500 : Data Value Comparator Value Registers, n=0-7 (CL0 CR2)
    uint8_t rsvd_R1801E504[124];                                                                            ///< 0x1801E504 - 0x1801E57F : Reserved.
    uint32_t MASK_CL0_CR2;                                                                                  ///< 0x1801E580 : Data Value Comparator Mask Registers, n=0-7 (CL0 CR2)
    uint8_t rsvd_R1801E584[252];                                                                            ///< 0x1801E584 - 0x1801E67F : Reserved.
    ContextIdComparatCtrlRegister0Cl0Cr2_t contextIdComparatCtrlRegister0Cl0Cr2;                            ///< 0x1801E680 : Context ID Comparator Control Register 0 (CL0 CR2)
    uint8_t rsvd_R1801E684[2172];                                                                           ///< 0x1801E684 - 0x1801EEFF : Reserved.
    IntegratModeCtrlRegisterCl0Cr2_t integratModeCtrlRegisterCl0Cr2;                                        ///< 0x1801EF00 : Integration Mode Control register (CL0 CR2)
    uint8_t rsvd_R1801EF04[156];                                                                            ///< 0x1801EF04 - 0x1801EF9F : Reserved.
    ClaimTagSetRegisterCl0Cr2_t claimTagSetRegisterCl0Cr2;                                                  ///< 0x1801EFA0 : Claim Tag Set register (CL0 CR2)
    ClaimTagClrRegisterCl0Cr2_t claimTagClrRegisterCl0Cr2;                                                  ///< 0x1801EFA4 : Claim Tag Clear register (CL0 CR2)
    DeviceAffinityRegister0Cl0Cr2_t deviceAffinityRegister0Cl0Cr2;                                          ///< 0x1801EFA8 : Device Affinity register 0 (CL0 CR2)
    DeviceAffinityRegister1Cl0Cr2_t deviceAffinityRegister1Cl0Cr2;                                          ///< 0x1801EFAC : Device Affinity register 1 (CL0 CR2)
    uint8_t rsvd_R1801EFB0[4];                                                                              ///< 0x1801EFB0 - 0x1801EFB3 : Reserved.
    SwLockStatRegisterCl0Cr2_t swLockStatRegisterCl0Cr2;                                                    ///< 0x1801EFB4 : Software Lock Status Register (CL0 CR2)
    AuthentiStatRegisterCl0Cr2_t authentiStatRegisterCl0Cr2;                                                ///< 0x1801EFB8 : Authentication Status register (CL0 CR2)
    DeviceArchitecRegisterCl0Cr2_t deviceArchitecRegisterCl0Cr2;                                            ///< 0x1801EFBC : Device Architecture register (CL0 CR2)
    uint8_t rsvd_R1801EFC0[12];                                                                             ///< 0x1801EFC0 - 0x1801EFCB : Reserved.
    DeviceTypeRegisterCl0Cr2_t deviceTypeRegisterCl0Cr2;                                                    ///< 0x1801EFCC : Device Type register (CL0 CR2)
    Trcpidr4Cl0Cr2_t trcpidr4Cl0Cr2;                                                                        ///< 0x1801EFD0 : TRCPIDR4 (CL0 CR2)
    uint8_t rsvd_R1801EFD4[12];                                                                             ///< 0x1801EFD4 - 0x1801EFDF : Reserved.
    Trcpidr0Cl0Cr2_t trcpidr0Cl0Cr2;                                                                        ///< 0x1801EFE0 : TRCPIDR0 (CL0 CR2)
    Trcpidr1Cl0Cr2_t trcpidr1Cl0Cr2;                                                                        ///< 0x1801EFE4 : TRCPIDR1 (CL0 CR2)
    Trcpidr2Cl0Cr2_t trcpidr2Cl0Cr2;                                                                        ///< 0x1801EFE8 : TRCPIDR2 (CL0 CR2)
    Trcpidr3Cl0Cr2_t trcpidr3Cl0Cr2;                                                                        ///< 0x1801EFEC : TRCPIDR3 (CL0 CR2)
    Trccidr0Cl0Cr2_t trccidr0Cl0Cr2;                                                                        ///< 0x1801EFF0 : TRCCIDR0 (CL0 CR2)
    Trccidr1Cl0Cr2_t trccidr1Cl0Cr2;                                                                        ///< 0x1801EFF4 : TRCCIDR1 (CL0 CR2)
    Trccidr2Cl0Cr2_t trccidr2Cl0Cr2;                                                                        ///< 0x1801EFF8 : TRCCIDR2 (CL0 CR2)
    Trccidr3Cl0Cr2_t trccidr3Cl0Cr2;                                                                        ///< 0x1801EFFC : TRCCIDR3 (CL0 CR2)
    uint8_t rsvd_R1801F000[4];                                                                              ///< 0x1801F000 - 0x1801F003 : Reserved.
    ProgrammCtrlRegisterCl0Cr3_t programmCtrlRegisterCl0Cr3;                                                ///< 0x1801F004 : Programming Control Register (CL0 CR3)
    uint8_t rsvd_R1801F008[4];                                                                              ///< 0x1801F008 - 0x1801F00B : Reserved.
    TraceStatRegisterCl0Cr3_t traceStatRegisterCl0Cr3;                                                      ///< 0x1801F00C : Trace Status Register (CL0 CR3)
    TraceCfgRegisterCl0Cr3_t traceCfgRegisterCl0Cr3;                                                        ///< 0x1801F010 : Trace Configuration Register (CL0 CR3)
    uint8_t rsvd_R1801F014[12];                                                                             ///< 0x1801F014 - 0x1801F01F : Reserved.
    EvtCtrl0RegisterCl0Cr3_t evtCtrl0RegisterCl0Cr3;                                                        ///< 0x1801F020 : Event Control 0 Register (CL0 CR3)
    EvtCtrl1RegisterCl0Cr3_t evtCtrl1RegisterCl0Cr3;                                                        ///< 0x1801F024 : Event Control 1 Register (CL0 CR3)
    uint8_t rsvd_R1801F028[4];                                                                              ///< 0x1801F028 - 0x1801F02B : Reserved.
    StallCtrlRegisterCl0Cr3_t stallCtrlRegisterCl0Cr3;                                                      ///< 0x1801F02C : Stall Control Register (CL0 CR3)
    GlobalTsCtrlRegisterCl0Cr3_t globalTsCtrlRegisterCl0Cr3;                                                ///< 0x1801F030 : Global Timestamp Control Register (CL0 CR3)
    SyncPeriodRegisterCl0Cr3_t syncPeriodRegisterCl0Cr3;                                                    ///< 0x1801F034 : Synchronization Period Register (CL0 CR3)
    CycleCntCtrlRegisterCl0Cr3_t cycleCntCtrlRegisterCl0Cr3;                                                ///< 0x1801F038 : Cycle Count Control Register (CL0 CR3)
    BranchBroadcasCtrlRegisterCl0Cr3_t branchBroadcasCtrlRegisterCl0Cr3;                                    ///< 0x1801F03C : Branch Broadcast Control Register (CL0 CR3)
    TraceIdRegisterCl0Cr3_t traceIdRegisterCl0Cr3;                                                          ///< 0x1801F040 : Trace ID Register (CL0 CR3)
    uint8_t rsvd_R1801F044[60];                                                                             ///< 0x1801F044 - 0x1801F07F : Reserved.
    ViewinstMainCtrlRegisterCl0Cr3_t viewinstMainCtrlRegisterCl0Cr3;                                        ///< 0x1801F080 : ViewInst Main Control Register (CL0 CR3)
    ViewinstIncludeExcludeCtrlRegisterCl0Cr3_t viewinstIncludeExcludeCtrlRegisterCl0Cr3;                    ///< 0x1801F084 : ViewInst Include-Exclude Control Register (CL0 CR3)
    ViewinstStartStopCtrlRegisterCl0Cr3_t viewinstStartStopCtrlRegisterCl0Cr3;                              ///< 0x1801F088 : ViewInst Start-Stop Control Register (CL0 CR3)
    uint8_t rsvd_R1801F08C[116];                                                                            ///< 0x1801F08C - 0x1801F0FF : Reserved.
    SeqStateTransitiCtrlRegisterN02_9650_t seqStateTransitiCtrlRegisterN02_9650;                            ///< 0x1801F100 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
    SeqStateTransitiCtrlRegisterN02_9651_t seqStateTransitiCtrlRegisterN02_9651;                            ///< 0x1801F104 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
    SeqStateTransitiCtrlRegisterN02_9652_t seqStateTransitiCtrlRegisterN02_9652;                            ///< 0x1801F108 : Sequencer State Transition Control Registers, n=0-2 (CL0 CR3)
    uint8_t rsvd_R1801F10C[12];                                                                             ///< 0x1801F10C - 0x1801F117 : Reserved.
    SeqRstCtrlRegisterCl0Cr3_t seqRstCtrlRegisterCl0Cr3;                                                    ///< 0x1801F118 : Sequencer Reset Control Register (CL0 CR3)
    SeqStateRegisterCl0Cr3_t seqStateRegisterCl0Cr3;                                                        ///< 0x1801F11C : Sequencer State Register (CL0 CR3)
    uint8_t rsvd_R1801F120[32];                                                                             ///< 0x1801F120 - 0x1801F13F : Reserved.
    CntrReloadValRegisterN03Cl0_9655_t cntrReloadValRegisterN03Cl0_9655;                                    ///< 0x1801F140 : Counter Reload Value Registers, n=0-3 (CL0 CR3)
    CntrReloadValRegisterN03Cl0_9656_t cntrReloadValRegisterN03Cl0_9656;                                    ///< 0x1801F144 : Counter Reload Value Registers, n=0-3 (CL0 CR3)
    uint8_t rsvd_R1801F148[8];                                                                              ///< 0x1801F148 - 0x1801F14F : Reserved.
    CntrCtrlRegisterN03Cl0Cr3_t cntrCtrlRegisterN03Cl0Cr3;                                                  ///< 0x1801F150 : Counter Control Registers, n=0-3 (CL0 CR3)
    CntrCtrlRegisterN03Cl0Cr3_9658_t cntrCtrlRegisterN03Cl0Cr3_9658;                                        ///< 0x1801F154 : Counter Control Registers, n=0-3 (CL0 CR3)
    uint8_t rsvd_R1801F158[8];                                                                              ///< 0x1801F158 - 0x1801F15F : Reserved.
    CntrValRegisterN03Cl0Cr3_t cntrValRegisterN03Cl0Cr3;                                                    ///< 0x1801F160 : Counter Value Registers, n=0-3 (CL0 CR3)
    CntrValRegisterN03Cl0Cr3_9660_t cntrValRegisterN03Cl0Cr3_9660;                                          ///< 0x1801F164 : Counter Value Registers, n=0-3 (CL0 CR3)
    uint8_t rsvd_R1801F168[24];                                                                             ///< 0x1801F168 - 0x1801F17F : Reserved.
    uint32_t MAXSPEC_CL0_CR3;                                                                               ///< 0x1801F180 : ID Register 8 (CL0 CR3)
    uint32_t NUMC0KEY_CL0_CR3;                                                                              ///< 0x1801F184 : ID Register 9 (CL0 CR3)
    uint32_t NUMP1KEY_CL0_CR3;                                                                              ///< 0x1801F188 : ID Register 10 (CL0 CR3)
    uint32_t NUMP1SPC_CL0_CR3;                                                                              ///< 0x1801F18C : ID Register 11 (CL0 CR3)
    uint32_t NUMCONDKEY_CL0_CR3;                                                                            ///< 0x1801F190 : ID Register 12 (CL0 CR3)
    uint32_t NUMCONDSPC_CL0_CR3;                                                                            ///< 0x1801F194 : ID Register 13 (CL0 CR3)
    uint8_t rsvd_R1801F198[40];                                                                             ///< 0x1801F198 - 0x1801F1BF : Reserved.
    IdRegister11Cl0Cr3_9667_t idRegister11Cl0Cr3_9667;                                                      ///< 0x1801F1C0 : ID Register 11 (CL0 CR3)
    uint8_t rsvd_R1801F1C4[28];                                                                             ///< 0x1801F1C4 - 0x1801F1DF : Reserved.
    IdRegister0Cl0Cr3_t idRegister0Cl0Cr3;                                                                  ///< 0x1801F1E0 : ID Register 0 (CL0 CR3)
    IdRegister1Cl0Cr3_t idRegister1Cl0Cr3;                                                                  ///< 0x1801F1E4 : ID Register 1 (CL0 CR3)
    IdRegister2Cl0Cr3_t idRegister2Cl0Cr3;                                                                  ///< 0x1801F1E8 : ID Register 2 (CL0 CR3)
    IdRegister3Cl0Cr3_t idRegister3Cl0Cr3;                                                                  ///< 0x1801F1EC : ID Register 3 (CL0 CR3)
    IdRegister4Cl0Cr3_t idRegister4Cl0Cr3;                                                                  ///< 0x1801F1F0 : ID Register 4 (CL0 CR3)
    IdRegister5Cl0Cr3_t idRegister5Cl0Cr3;                                                                  ///< 0x1801F1F4 : ID Register 5 (CL0 CR3)
    uint8_t rsvd_R1801F1F8[16];                                                                             ///< 0x1801F1F8 - 0x1801F207 : Reserved.
    ResourceSelectioCtrlRegisterN231Cl0_9674_t resourceSelectioCtrlRegisterN231Cl0_9674;                    ///< 0x1801F208 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9675_t resourceSelectioCtrlRegisterN231Cl0_9675;                    ///< 0x1801F20C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9676_t resourceSelectioCtrlRegisterN231Cl0_9676;                    ///< 0x1801F210 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9677_t resourceSelectioCtrlRegisterN231Cl0_9677;                    ///< 0x1801F214 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9678_t resourceSelectioCtrlRegisterN231Cl0_9678;                    ///< 0x1801F218 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9679_t resourceSelectioCtrlRegisterN231Cl0_9679;                    ///< 0x1801F21C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9680_t resourceSelectioCtrlRegisterN231Cl0_9680;                    ///< 0x1801F220 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9681_t resourceSelectioCtrlRegisterN231Cl0_9681;                    ///< 0x1801F224 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9682_t resourceSelectioCtrlRegisterN231Cl0_9682;                    ///< 0x1801F228 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9683_t resourceSelectioCtrlRegisterN231Cl0_9683;                    ///< 0x1801F22C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9684_t resourceSelectioCtrlRegisterN231Cl0_9684;                    ///< 0x1801F230 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9685_t resourceSelectioCtrlRegisterN231Cl0_9685;                    ///< 0x1801F234 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9686_t resourceSelectioCtrlRegisterN231Cl0_9686;                    ///< 0x1801F238 : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    ResourceSelectioCtrlRegisterN231Cl0_9687_t resourceSelectioCtrlRegisterN231Cl0_9687;                    ///< 0x1801F23C : Resource Selection Control Registers, n=2-31 (CL0 CR3)
    uint8_t rsvd_R1801F240[64];                                                                             ///< 0x1801F240 - 0x1801F27F : Reserved.
    SingleShotComparatCtrlRegisterN07_9688_t singleShotComparatCtrlRegisterN07_9688;                        ///< 0x1801F280 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR3)
    SingleShotComparatCtrlRegisterN07_9689_t singleShotComparatCtrlRegisterN07_9689;                        ///< 0x1801F284 : Single-shot Comparator Control Registers, n=0-7 (CL0 CR3)
    uint8_t rsvd_R1801F288[24];                                                                             ///< 0x1801F288 - 0x1801F29F : Reserved.
    SingleShotComparatStatRegisterN07_9690_t singleShotComparatStatRegisterN07_9690;                        ///< 0x1801F2A0 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR3)
    SingleShotComparatStatRegisterN07_9691_t singleShotComparatStatRegisterN07_9691;                        ///< 0x1801F2A4 : Single-shot Comparator Status Registers, n=0-7 (CL0 CR3)
    uint8_t rsvd_R1801F2A8[88];                                                                             ///< 0x1801F2A8 - 0x1801F2FF : Reserved.
    OsLockAccessRegisterCl0Cr3_t osLockAccessRegisterCl0Cr3;                                                ///< 0x1801F300 : OS Lock Access Register (CL0 CR3)
    OsLockStatRegisterCl0Cr3_t osLockStatRegisterCl0Cr3;                                                    ///< 0x1801F304 : OS Lock Status Register (CL0 CR3)
    uint8_t rsvd_R1801F308[8];                                                                              ///< 0x1801F308 - 0x1801F30F : Reserved.
    PdCtrlRegisterCl0Cr3_t pdCtrlRegisterCl0Cr3;                                                            ///< 0x1801F310 : PowerDown Control Register (CL0 CR3)
    PdStatRegisterCl0Cr3_t pdStatRegisterCl0Cr3;                                                            ///< 0x1801F314 : PowerDown Status Register (CL0 CR3)
    uint8_t rsvd_R1801F318[232];                                                                            ///< 0x1801F318 - 0x1801F3FF : Reserved.
    uint32_t ADDRESS_CL0_CR3;                                                                               ///< 0x1801F400 : Address Comparator Value Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F404[124];                                                                            ///< 0x1801F404 - 0x1801F47F : Reserved.
    AddrComparatAccessTypeRegisterN015_9697_t addrComparatAccessTypeRegisterN015_9697;                      ///< 0x1801F480 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F484[4];                                                                              ///< 0x1801F484 - 0x1801F487 : Reserved.
    AddrComparatAccessTypeRegisterN015_9698_t addrComparatAccessTypeRegisterN015_9698;                      ///< 0x1801F488 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F48C[4];                                                                              ///< 0x1801F48C - 0x1801F48F : Reserved.
    AddrComparatAccessTypeRegisterN015_9699_t addrComparatAccessTypeRegisterN015_9699;                      ///< 0x1801F490 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F494[4];                                                                              ///< 0x1801F494 - 0x1801F497 : Reserved.
    AddrComparatAccessTypeRegisterN015_9700_t addrComparatAccessTypeRegisterN015_9700;                      ///< 0x1801F498 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F49C[4];                                                                              ///< 0x1801F49C - 0x1801F49F : Reserved.
    AddrComparatAccessTypeRegisterN015_9701_t addrComparatAccessTypeRegisterN015_9701;                      ///< 0x1801F4A0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F4A4[4];                                                                              ///< 0x1801F4A4 - 0x1801F4A7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9702_t addrComparatAccessTypeRegisterN015_9702;                      ///< 0x1801F4A8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F4AC[4];                                                                              ///< 0x1801F4AC - 0x1801F4AF : Reserved.
    AddrComparatAccessTypeRegisterN015_9703_t addrComparatAccessTypeRegisterN015_9703;                      ///< 0x1801F4B0 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F4B4[4];                                                                              ///< 0x1801F4B4 - 0x1801F4B7 : Reserved.
    AddrComparatAccessTypeRegisterN015_9704_t addrComparatAccessTypeRegisterN015_9704;                      ///< 0x1801F4B8 : Address Comparator Access Type Registers, n=0-15 (CL0 CR3)
    uint8_t rsvd_R1801F4BC[68];                                                                             ///< 0x1801F4BC - 0x1801F4FF : Reserved.
    uint32_t VALUE_CL0_CR3;                                                                                 ///< 0x1801F500 : Data Value Comparator Value Registers, n=0-7 (CL0 CR3)
    uint8_t rsvd_R1801F504[124];                                                                            ///< 0x1801F504 - 0x1801F57F : Reserved.
    uint32_t MASK_CL0_CR3;                                                                                  ///< 0x1801F580 : Data Value Comparator Mask Registers, n=0-7 (CL0 CR3)
    uint8_t rsvd_R1801F584[252];                                                                            ///< 0x1801F584 - 0x1801F67F : Reserved.
    ContextIdComparatCtrlRegister0Cl0Cr3_t contextIdComparatCtrlRegister0Cl0Cr3;                            ///< 0x1801F680 : Context ID Comparator Control Register 0 (CL0 CR3)
    uint8_t rsvd_R1801F684[2172];                                                                           ///< 0x1801F684 - 0x1801FEFF : Reserved.
    IntegratModeCtrlRegisterCl0Cr3_t integratModeCtrlRegisterCl0Cr3;                                        ///< 0x1801FF00 : Integration Mode Control register (CL0 CR3)
    uint8_t rsvd_R1801FF04[156];                                                                            ///< 0x1801FF04 - 0x1801FF9F : Reserved.
    ClaimTagSetRegisterCl0Cr3_t claimTagSetRegisterCl0Cr3;                                                  ///< 0x1801FFA0 : Claim Tag Set register (CL0 CR3)
    ClaimTagClrRegisterCl0Cr3_t claimTagClrRegisterCl0Cr3;                                                  ///< 0x1801FFA4 : Claim Tag Clear register (CL0 CR3)
    DeviceAffinityRegister0Cl0Cr3_t deviceAffinityRegister0Cl0Cr3;                                          ///< 0x1801FFA8 : Device Affinity register 0 (CL0 CR3)
    DeviceAffinityRegister1Cl0Cr3_t deviceAffinityRegister1Cl0Cr3;                                          ///< 0x1801FFAC : Device Affinity register 1 (CL0 CR3)
    uint8_t rsvd_R1801FFB0[4];                                                                              ///< 0x1801FFB0 - 0x1801FFB3 : Reserved.
    SwLockStatRegisterCl0Cr3_t swLockStatRegisterCl0Cr3;                                                    ///< 0x1801FFB4 : Software Lock Status Register (CL0 CR3)
    AuthentiStatRegisterCl0Cr3_t authentiStatRegisterCl0Cr3;                                                ///< 0x1801FFB8 : Authentication Status register (CL0 CR3)
    DeviceArchitecRegisterCl0Cr3_t deviceArchitecRegisterCl0Cr3;                                            ///< 0x1801FFBC : Device Architecture register (CL0 CR3)
    uint8_t rsvd_R1801FFC0[12];                                                                             ///< 0x1801FFC0 - 0x1801FFCB : Reserved.
    DeviceTypeRegisterCl0Cr3_t deviceTypeRegisterCl0Cr3;                                                    ///< 0x1801FFCC : Device Type register (CL0 CR3)
    Trcpidr4Cl0Cr3_t trcpidr4Cl0Cr3;                                                                        ///< 0x1801FFD0 : TRCPIDR4 (CL0 CR3)
    uint8_t rsvd_R1801FFD4[12];                                                                             ///< 0x1801FFD4 - 0x1801FFDF : Reserved.
    Trcpidr0Cl0Cr3_t trcpidr0Cl0Cr3;                                                                        ///< 0x1801FFE0 : TRCPIDR0 (CL0 CR3)
    Trcpidr1Cl0Cr3_t trcpidr1Cl0Cr3;                                                                        ///< 0x1801FFE4 : TRCPIDR1 (CL0 CR3)
    Trcpidr2Cl0Cr3_t trcpidr2Cl0Cr3;                                                                        ///< 0x1801FFE8 : TRCPIDR2 (CL0 CR3)
    Trcpidr3Cl0Cr3_t trcpidr3Cl0Cr3;                                                                        ///< 0x1801FFEC : TRCPIDR3 (CL0 CR3)
    Trccidr0Cl0Cr3_t trccidr0Cl0Cr3;                                                                        ///< 0x1801FFF0 : TRCCIDR0 (CL0 CR3)
    Trccidr1Cl0Cr3_t trccidr1Cl0Cr3;                                                                        ///< 0x1801FFF4 : TRCCIDR1 (CL0 CR3)
    Trccidr2Cl0Cr3_t trccidr2Cl0Cr3;                                                                        ///< 0x1801FFF8 : TRCCIDR2 (CL0 CR3)
    Trccidr3Cl0Cr3_t trccidr3Cl0Cr3;                                                                        ///< 0x1801FFFC : TRCCIDR3 (CL0 CR3)
} ArmR8Local_t;
COMPILE_ASSERT(offsetof(ArmR8Local_t,trccidr3Cl0Cr3)==0x1801FFFC-0x18000000,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------

extern volatile ArmR8Local_t rArmR8Local;    ///< 0x18000000-0x18020000 : ArmR8Local_t

