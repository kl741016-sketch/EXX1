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
//! @brief Physical_Address_Extension_Registers Registers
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
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] Reserved
        uint32_t END                         :8;      ///<BIT [31:24] End
    } b;
} PaeRangeEnd0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t USERM                       :3;      ///<BIT [2:0] USERM
        uint32_t RSVD_3_23                   :21;     ///<BIT [23:3] Reserved
        uint32_t BEGIN                       :8;      ///<BIT [31:24] Begin
    } b;
} PaeRangeBegin0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OFFSET                      :13;     ///<BIT [12:0] Offset
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} PaeRangeOffset0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :16;     ///<BIT [15:0] Enable
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} PaeEntryEnable_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STAT                        :1;      ///<BIT [0] Stat
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} PaeIntrStat_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} PaeIntrEnable_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLEAR                       :1;      ///<BIT [0] Clear
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} PaeIntrClear_t;

typedef struct
{
    PaeEntryEnable_t paeEntryEnable[5];                                     // 0x0 : PAE_Entry_Enable0 / PAE_Entry_Enable0.
    uint8_t rsvd14[12];                                                     // 0x14 : rsvd_14 / rsvd_14
    PaeIntrStat_t paeIntrStat;                                              // 0x20 : PAE_Intr_Stat / PAE_Intr_Stat.
    PaeIntrEnable_t paeIntrEnable;                                          // 0x24 : PAE_Intr_Enable / PAE_Intr_Enable.
    PaeIntrClear_t paeIntrClear;                                            // 0x28 : PAE_Intr_Clear / PAE_Intr_Clear.
    uint8_t rsvd2c[212];                                                    // 0x2C : rsvd_2c / rsvd_2c
    PaeRangeBegin0_t paeRangeBegin0;                                        // 0x100 : PAE_Range_Begin0 / PAE_Range_Begin0.
    PaeRangeEnd0_t paeRangeEnd0;                                            // 0x104 : PAE_Range_End0 / PAE_Range_End0.
    PaeRangeOffset0_t paeRangeOffset0;                                      // 0x108 : PAE_Range_Offset0 / PAE_Range_Offset0.
    uint8_t rsvd10c[4];                                                     // 0x10C : rsvd_10c / rsvd_10c
    PaeRangeBegin0_t paeRangeBegin1;                                        // 0x110 : PAE_Range_Begin1 / PAE_Range_Begin1.
    PaeRangeEnd0_t paeRangeEnd1;                                            // 0x114 : PAE_Range_End1 / PAE_Range_End1.
    PaeRangeOffset0_t paeRangeOffset1;                                      // 0x118 : PAE_Range_Offset1 / PAE_Range_Offset1.
    uint8_t rsvd11c[4];                                                     // 0x11C : rsvd_11c / rsvd_11c
    PaeRangeBegin0_t paeRangeBegin2;                                        // 0x120 : PAE_Range_Begin2 / PAE_Range_Begin2.
    PaeRangeEnd0_t paeRangeEnd2;                                            // 0x124 : PAE_Range_End2 / PAE_Range_End2.
    PaeRangeOffset0_t paeRangeOffset2;                                      // 0x128 : PAE_Range_Offset2 / PAE_Range_Offset2.
    uint8_t rsvd12c[4];                                                     // 0x12C : rsvd_12c / rsvd_12c
    PaeRangeBegin0_t paeRangeBegin3;                                        // 0x130 : PAE_Range_Begin3 / PAE_Range_Begin3.
    PaeRangeEnd0_t paeRangeEnd3;                                            // 0x134 : PAE_Range_End3 / PAE_Range_End3.
    PaeRangeOffset0_t paeRangeOffset3;                                      // 0x138 : PAE_Range_Offset3 / PAE_Range_Offset3.
    uint8_t rsvd13c[4];                                                     // 0x13C : rsvd_13c / rsvd_13c
    PaeRangeBegin0_t paeRangeBegin4;                                        // 0x140 : PAE_Range_Begin4 / PAE_Range_Begin4.
    PaeRangeEnd0_t paeRangeEnd4;                                            // 0x144 : PAE_Range_End4 / PAE_Range_End4.
    PaeRangeOffset0_t paeRangeOffset4;                                      // 0x148 : PAE_Range_Offset4 / PAE_Range_Offset4.
    uint8_t rsvd14c[4];                                                     // 0x14C : rsvd_14c / rsvd_14c
    PaeRangeBegin0_t paeRangeBegin5;                                        // 0x150 : PAE_Range_Begin5 / PAE_Range_Begin5.
    PaeRangeEnd0_t paeRangeEnd5;                                            // 0x154 : PAE_Range_End5 / PAE_Range_End5.
    PaeRangeOffset0_t paeRangeOffset5;                                      // 0x158 : PAE_Range_Offset5 / PAE_Range_Offset5.
    uint8_t rsvd15c[4];                                                     // 0x15C : rsvd_15c / rsvd_15c
    PaeRangeBegin0_t paeRangeBegin6;                                        // 0x160 : PAE_Range_Begin6 / PAE_Range_Begin6.
    PaeRangeEnd0_t paeRangeEnd6;                                            // 0x164 : PAE_Range_End6 / PAE_Range_End6.
    PaeRangeOffset0_t paeRangeOffset6;                                      // 0x168 : PAE_Range_Offset6 / PAE_Range_Offset6.
    uint8_t rsvd16c[4];                                                     // 0x16C : rsvd_16c / rsvd_16c
    PaeRangeBegin0_t paeRangeBegin7;                                        // 0x170 : PAE_Range_Begin7 / PAE_Range_Begin7.
    PaeRangeEnd0_t paeRangeEnd7;                                            // 0x174 : PAE_Range_End7 / PAE_Range_End7.
    PaeRangeOffset0_t paeRangeOffset7;                                      // 0x178 : PAE_Range_Offset7 / PAE_Range_Offset7.
    uint8_t rsvd17c[4];                                                     // 0x17C : rsvd_17c / rsvd_17c
    PaeRangeBegin0_t paeRangeBegin8;                                        // 0x180 : PAE_Range_Begin8 / PAE_Range_Begin8.
    PaeRangeEnd0_t paeRangeEnd8;                                            // 0x184 : PAE_Range_End8 / PAE_Range_End8.
    PaeRangeOffset0_t paeRangeOffset8;                                      // 0x188 : PAE_Range_Offset8 / PAE_Range_Offset8.
    uint8_t rsvd18c[4];                                                     // 0x18C : rsvd_18c / rsvd_18c
    PaeRangeBegin0_t paeRangeBegin9;                                        // 0x190 : PAE_Range_Begin9 / PAE_Range_Begin9.
    PaeRangeEnd0_t paeRangeEnd9;                                            // 0x194 : PAE_Range_End9 / PAE_Range_End9.
    PaeRangeOffset0_t paeRangeOffset9;                                      // 0x198 : PAE_Range_Offset9 / PAE_Range_Offset9.
    uint8_t rsvd19c[4];                                                     // 0x19C : rsvd_19c / rsvd_19c
    PaeRangeBegin0_t paeRangeBegin10;                                       // 0x1A0 : PAE_Range_Begin10 / PAE_Range_Begin10.
    PaeRangeEnd0_t paeRangeEnd10;                                           // 0x1A4 : PAE_Range_End10 / PAE_Range_End10.
    PaeRangeOffset0_t paeRangeOffset10;                                     // 0x1A8 : PAE_Range_Offset10 / PAE_Range_Offset10.
    uint8_t rsvd1ac[4];                                                     // 0x1AC : rsvd_1ac / rsvd_1ac
    PaeRangeBegin0_t paeRangeBegin11;                                       // 0x1B0 : PAE_Range_Begin11 / PAE_Range_Begin11.
    PaeRangeEnd0_t paeRangeEnd11;                                           // 0x1B4 : PAE_Range_End11 / PAE_Range_End11.
    PaeRangeOffset0_t paeRangeOffset11;                                     // 0x1B8 : PAE_Range_Offset11 / PAE_Range_Offset11.
    uint8_t rsvd1bc[4];                                                     // 0x1BC : rsvd_1bc / rsvd_1bc
    PaeRangeBegin0_t paeRangeBegin12;                                       // 0x1C0 : PAE_Range_Begin12 / PAE_Range_Begin12.
    PaeRangeEnd0_t paeRangeEnd12;                                           // 0x1C4 : PAE_Range_End12 / PAE_Range_End12.
    PaeRangeOffset0_t paeRangeOffset12;                                     // 0x1C8 : PAE_Range_Offset12 / PAE_Range_Offset12.
    uint8_t rsvd1cc[4];                                                     // 0x1CC : rsvd_1cc / rsvd_1cc
    PaeRangeBegin0_t paeRangeBegin13;                                       // 0x1D0 : PAE_Range_Begin13 / PAE_Range_Begin13.
    PaeRangeEnd0_t paeRangeEnd13;                                           // 0x1D4 : PAE_Range_End13 / PAE_Range_End13.
    PaeRangeOffset0_t paeRangeOffset13;                                     // 0x1D8 : PAE_Range_Offset13 / PAE_Range_Offset13.
    uint8_t rsvd1dc[4];                                                     // 0x1DC : rsvd_1dc / rsvd_1dc
    PaeRangeBegin0_t paeRangeBegin14;                                       // 0x1E0 : PAE_Range_Begin14 / PAE_Range_Begin14.
    PaeRangeEnd0_t paeRangeEnd14;                                           // 0x1E4 : PAE_Range_End14 / PAE_Range_End14.
    PaeRangeOffset0_t paeRangeOffset14;                                     // 0x1E8 : PAE_Range_Offset14 / PAE_Range_Offset14.
    uint8_t rsvd1ec[4];                                                     // 0x1EC : rsvd_1ec / rsvd_1ec
    PaeRangeBegin0_t paeRangeBegin15;                                       // 0x1F0 : PAE_Range_Begin15 / PAE_Range_Begin15.
    PaeRangeEnd0_t paeRangeEnd15;                                           // 0x1F4 : PAE_Range_End15 / PAE_Range_End15.
    PaeRangeOffset0_t paeRangeOffset15;                                     // 0x1F8 : PAE_Range_Offset15 / PAE_Range_Offset15.
    uint8_t endPadding[3588];                                               // 0x1FC :  / 
} PhysicalAddressExtension_t;

COMPILE_ASSERT(offsetof(PhysicalAddressExtension_t,paeEntryEnable)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PhysicalAddressExtension_t,paeIntrStat)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(PhysicalAddressExtension_t,paeIntrEnable)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(PhysicalAddressExtension_t,paeIntrClear)==0x28,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PhysicalAddressExtension_t rPae[2]; ///< 0x12100000
