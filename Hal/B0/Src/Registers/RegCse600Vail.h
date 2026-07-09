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
//! @brief cse600_vail Registers
//!
//=============================================================================

// Source data version: r1p0_0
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
        uint32_t EXTMASK                     :8;      ///<BIT [7:0] EXTMASK
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Extmaskn0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACTRL                       :16;     ///<BIT [15:0] ACTRL
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} Altcompctrln0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTCOMP                     :8;      ///<BIT [7:0] EXTCOMP
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Extcompn0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIGQUALMASK                 :4;      ///<BIT [3:0] SIGQUALMASK
        uint32_t RESERVED                    :28;     ///<BIT [31:4] Reserved
    } b;
} Qualmaskn0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BYTESEL                     :16;     ///<BIT [15:0] BYTESEL
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} Twbseln0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIGQUALCOMP                 :4;      ///<BIT [3:0] SIGQUALCOMP
        uint32_t RESERVED                    :28;     ///<BIT [31:4] Reserved
    } b;
} Qualcompn0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COMP                        :3;      ///<BIT [2:0] COMP
        uint32_t COMPSEL                     :1;      ///<BIT [3] COMPSEL
        uint32_t WATCHRST                    :1;      ///<BIT [4] WATCHRST
        uint32_t COUNTSRC                    :1;      ///<BIT [5] COUNTSRC
        uint32_t TRACE                       :2;      ///<BIT [7:6] TRACE
        uint32_t COUNTCLR                    :1;      ///<BIT [8] COUNTCLR
        uint32_t COUNTBRK                    :1;      ///<BIT [9] COUNTBRK
        uint32_t CAPTID                      :2;      ///<BIT [11:10] CAPTID
        uint32_t ALTCOMP                     :3;      ///<BIT [14:12] ALTCOMP
        uint32_t ALTCOMPSEL                  :1;      ///<BIT [15] ALTCOMPSEL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} Trigctrln0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NEXTSTATE                   :5;      ///<BIT [4:0] NEXTSTATE
        uint32_t RESERVED                    :27;     ///<BIT [31:5] Reserved
    } b;
} Nextstaten0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIGSEL                      :12;     ///<BIT [11:0] SIGSEL
        uint32_t RESERVED                    :20;     ///<BIT [31:12] Reserved
    } b;
} Sigseln0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTRL                        :16;     ///<BIT [15:0] CTRL
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} Compctrln0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ALTNEXTSTATE                :5;      ///<BIT [4:0] ALTNEXTSTATE
        uint32_t RESERVED                    :27;     ///<BIT [31:5] Reserved
    } b;
} Altnextstaten0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TCSEL0                      :4;      ///<BIT [3:0] TCSEL0
        uint32_t TCSEL1                      :4;      ///<BIT [7:4] TCSEL1
        uint32_t RESERVED_TC                 :4;      ///<BIT [11:8] Reserved_tc
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] TSINT
        uint32_t RSVD_16                     :1;      ///<BIT [16] TSEN
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} Timectrl_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASYNC_INTERVAL              :8;      ///<BIT [7:0] ASYNC_INTERVAL
        uint32_t ATID_VALUE                  :7;      ///<BIT [14:8] ATID_VALUE
        uint32_t ATID_TRIG_EN                :1;      ///<BIT [15] ATID_TRIG_EN
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] Reserved
        uint32_t PREDICT                     :1;      ///<BIT [31] PREDICT
    } b;
} Atbctrl_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTTRIGOUT                   :2;      ///<BIT [1:0] CTTRIGOUT
        uint32_t STOPCLOCK                   :1;      ///<BIT [2] STOPCLOCK
        uint32_t TRACE                       :1;      ///<BIT [3] TRACE
        uint32_t ELAOUTPUT                   :4;      ///<BIT [7:4] ELAOUTPUT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Ptaction_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POSITION1                   :3;      ///<BIT [2:0] POSITION1
        uint32_t POSITION2                   :3;      ///<BIT [5:3] POSITION2
        uint32_t POSITION3                   :3;      ///<BIT [8:6] POSITION3
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] POSITION4
        uint32_t RESERVED                    :20;     ///<BIT [31:12] Reserved
    } b;
} Cntsel_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTTRIGOUT                   :2;      ///<BIT [1:0] CTTRIGOUT
        uint32_t STOPCLOCK                   :1;      ///<BIT [2] STOPCLOCK
        uint32_t TRACE                       :1;      ///<BIT [3] TRACE
        uint32_t ELAOUTPUT                   :4;      ///<BIT [7:4] ELAOUTPUT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Cavr_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAPTID                      :10;     ///<BIT [9:0] CAPTID
        uint32_t RESERVED                    :22;     ///<BIT [31:10] Reserved
    } b;
} Rdcaptid_t;

/// @brief 0xEF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRIGIN                      :8;      ///<BIT [7:0] TRIGIN
        uint32_t RESERVED                    :24;     ///<BIT [31:8] Reserved
    } b;
} Ittrigin_t;

/// @brief 0xFB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NSID                        :2;      ///<BIT [1:0] NSID
        uint32_t NSNID                       :2;      ///<BIT [3:2] NSNID
        uint32_t SID                         :2;      ///<BIT [5:4] SID
        uint32_t SNID                        :2;      ///<BIT [7:6] SNID
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Authstatus_t;

typedef struct
{
    uint32_t ctrl;                                                          // 0x0 : CTRL / 
    Timectrl_t timectrl;                                                    // 0x4 : TIMECTRL / 
    uint32_t tssr;                                                          // 0x8 : TSSR / 
    Atbctrl_t atbctrl;                                                      // 0xC : ATBCTRL / 
    Ptaction_t ptaction;                                                    // 0x10 : PTACTION / 
    uint32_t auxctrl;                                                       // 0x14 : AUXCTRL / 
    Cntsel_t cntsel;                                                        // 0x18 : CNTSEL / 
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    uint32_t ctsr;                                                          // 0x20 : CTSR / 
    uint32_t ccvr;                                                          // 0x24 : CCVR / 
    Cavr_t cavr;                                                            // 0x28 : CAVR / 
    Rdcaptid_t rdcaptid;                                                    // 0x2C : RDCAPTID / 
    uint8_t rsvd30[208];                                                    // 0x30 : rsvd_30 / rsvd_30
    Sigseln0_t sigseln0;                                                    // 0x100 : SIGSELn / 
    Trigctrln0_t trigctrln0;                                                // 0x104 : TRIGCTRLn / 
    Nextstaten0_t nextstaten0;                                              // 0x108 : NEXTSTATEn / 
    uint32_t actionn0;                                                      // 0x10C : ACTIONn / 
    Altnextstaten0_t altnextstaten0;                                        // 0x110 : ALTNEXTSTATEn / 
    uint32_t altactionn0;                                                   // 0x114 : ALTACTIONn / 
    Compctrln0_t compctrln0;                                                // 0x118 : COMPCTRLn / 
    Altcompctrln0_t altcompctrln0;                                          // 0x11C : ALTCOMPCTRLn / 
    uint32_t countcompn0Countcomp;                                          // 0x120 : COUNTCOMPn / 
    uint8_t rsvd124[4];                                                     // 0x124 : rsvd_124 / rsvd_124
    Twbseln0_t twbseln0;                                                    // 0x128 : TWBSELn / 
    uint8_t rsvd12c[4];                                                     // 0x12C : rsvd_12c / rsvd_12c
    Extmaskn0_t extmaskn0;                                                  // 0x130 : EXTMASKn / 
    Extcompn0_t extcompn0;                                                  // 0x134 : EXTCOMPn / 
    Qualmaskn0_t qualmaskn0;                                                // 0x138 : QUALMASKn / 
    Qualcompn0_t qualcompn0;                                                // 0x13C : QUALCOMPn / 
    uint32_t sigmask0Sigmask[4];                                            // 0x140 : SIGMASK / 
    uint8_t rsvd150[48];                                                    // 0x150 : rsvd_150 / rsvd_150
    uint32_t sigcompn0Sigcomp[4];                                           // 0x180 : SIGCOMPn / 
    uint8_t rsvd190[112];                                                   // 0x190 : rsvd_190 / rsvd_190
    Sigseln0_t sigseln1;                                                    // 0x200 : SIGSELn / 
    Trigctrln0_t trigctrln1;                                                // 0x204 : TRIGCTRLn / 
    Nextstaten0_t nextstaten1;                                              // 0x208 : NEXTSTATEn / 
    uint32_t actionn1;                                                      // 0x20C : ACTIONn / 
    Altnextstaten0_t altnextstaten1;                                        // 0x210 : ALTNEXTSTATEn / 
    uint32_t altactionn1;                                                   // 0x214 : ALTACTIONn / 
    Compctrln0_t compctrln1;                                                // 0x218 : COMPCTRLn / 
    Altcompctrln0_t altcompctrln1;                                          // 0x21C : ALTCOMPCTRLn / 
    uint32_t countcompn1Countcomp;                                          // 0x220 : COUNTCOMPn / 
    uint8_t rsvd224[4];                                                     // 0x224 : rsvd_224 / rsvd_224
    Twbseln0_t twbseln1;                                                    // 0x228 : TWBSELn / 
    uint8_t rsvd22c[4];                                                     // 0x22C : rsvd_22c / rsvd_22c
    Extmaskn0_t extmaskn1;                                                  // 0x230 : EXTMASKn / 
    Extcompn0_t extcompn1;                                                  // 0x234 : EXTCOMPn / 
    Qualmaskn0_t qualmaskn1;                                                // 0x238 : QUALMASKn / 
    Qualcompn0_t qualcompn1;                                                // 0x23C : QUALCOMPn / 
    uint32_t sigmask1Sigmask[4];                                            // 0x240 : SIGMASK / 
    uint8_t rsvd250[48];                                                    // 0x250 : rsvd_250 / rsvd_250
    uint32_t sigcompn1Sigcomp[4];                                           // 0x280 : SIGCOMPn / 
    uint8_t rsvd290[112];                                                   // 0x290 : rsvd_290 / rsvd_290
    Sigseln0_t sigseln2;                                                    // 0x300 : SIGSELn / 
    Trigctrln0_t trigctrln2;                                                // 0x304 : TRIGCTRLn / 
    Nextstaten0_t nextstaten2;                                              // 0x308 : NEXTSTATEn / 
    uint32_t actionn2;                                                      // 0x30C : ACTIONn / 
    Altnextstaten0_t altnextstaten2;                                        // 0x310 : ALTNEXTSTATEn / 
    uint32_t altactionn2;                                                   // 0x314 : ALTACTIONn / 
    Compctrln0_t compctrln2;                                                // 0x318 : COMPCTRLn / 
    Altcompctrln0_t altcompctrln2;                                          // 0x31C : ALTCOMPCTRLn / 
    uint32_t countcompn2Countcomp;                                          // 0x320 : COUNTCOMPn / 
    uint8_t rsvd324[4];                                                     // 0x324 : rsvd_324 / rsvd_324
    Twbseln0_t twbseln2;                                                    // 0x328 : TWBSELn / 
    uint8_t rsvd32c[4];                                                     // 0x32C : rsvd_32c / rsvd_32c
    Extmaskn0_t extmaskn2;                                                  // 0x330 : EXTMASKn / 
    Extcompn0_t extcompn2;                                                  // 0x334 : EXTCOMPn / 
    Qualmaskn0_t qualmaskn2;                                                // 0x338 : QUALMASKn / 
    Qualcompn0_t qualcompn2;                                                // 0x33C : QUALCOMPn / 
    uint32_t sigmask2Sigmask[4];                                            // 0x340 : SIGMASK / 
    uint8_t rsvd350[48];                                                    // 0x350 : rsvd_350 / rsvd_350
    uint32_t sigcompn2Sigcomp[4];                                           // 0x380 : SIGCOMPn / 
    uint8_t rsvd390[112];                                                   // 0x390 : rsvd_390 / rsvd_390
    Sigseln0_t sigseln3;                                                    // 0x400 : SIGSELn / 
    Trigctrln0_t trigctrln3;                                                // 0x404 : TRIGCTRLn / 
    Nextstaten0_t nextstaten3;                                              // 0x408 : NEXTSTATEn / 
    uint32_t actionn3;                                                      // 0x40C : ACTIONn / 
    Altnextstaten0_t altnextstaten3;                                        // 0x410 : ALTNEXTSTATEn / 
    uint32_t altactionn3;                                                   // 0x414 : ALTACTIONn / 
    Compctrln0_t compctrln3;                                                // 0x418 : COMPCTRLn / 
    Altcompctrln0_t altcompctrln3;                                          // 0x41C : ALTCOMPCTRLn / 
    uint32_t countcompn3Countcomp;                                          // 0x420 : COUNTCOMPn / 
    uint8_t rsvd424[4];                                                     // 0x424 : rsvd_424 / rsvd_424
    Twbseln0_t twbseln3;                                                    // 0x428 : TWBSELn / 
    uint8_t rsvd42c[4];                                                     // 0x42C : rsvd_42c / rsvd_42c
    Extmaskn0_t extmaskn3;                                                  // 0x430 : EXTMASKn / 
    Extcompn0_t extcompn3;                                                  // 0x434 : EXTCOMPn / 
    Qualmaskn0_t qualmaskn3;                                                // 0x438 : QUALMASKn / 
    Qualcompn0_t qualcompn3;                                                // 0x43C : QUALCOMPn / 
    uint32_t sigmask3Sigmask[4];                                            // 0x440 : SIGMASK / 
    uint8_t rsvd450[48];                                                    // 0x450 : rsvd_450 / rsvd_450
    uint32_t sigcompn3Sigcomp[4];                                           // 0x480 : SIGCOMPn / 
    uint8_t rsvd490[112];                                                   // 0x490 : rsvd_490 / rsvd_490
    Sigseln0_t sigseln4;                                                    // 0x500 : SIGSELn / 
    Trigctrln0_t trigctrln4;                                                // 0x504 : TRIGCTRLn / 
    Nextstaten0_t nextstaten4;                                              // 0x508 : NEXTSTATEn / 
    uint32_t actionn4;                                                      // 0x50C : ACTIONn / 
    Altnextstaten0_t altnextstaten4;                                        // 0x510 : ALTNEXTSTATEn / 
    uint32_t altactionn4;                                                   // 0x514 : ALTACTIONn / 
    Compctrln0_t compctrln4;                                                // 0x518 : COMPCTRLn / 
    Altcompctrln0_t altcompctrln4;                                          // 0x51C : ALTCOMPCTRLn / 
    uint32_t countcompn4Countcomp;                                          // 0x520 : COUNTCOMPn / 
    uint8_t rsvd524[4];                                                     // 0x524 : rsvd_524 / rsvd_524
    Twbseln0_t twbseln4;                                                    // 0x528 : TWBSELn / 
    uint8_t rsvd52c[4];                                                     // 0x52C : rsvd_52c / rsvd_52c
    Extmaskn0_t extmaskn4;                                                  // 0x530 : EXTMASKn / 
    Extcompn0_t extcompn4;                                                  // 0x534 : EXTCOMPn / 
    Qualmaskn0_t qualmaskn4;                                                // 0x538 : QUALMASKn / 
    Qualcompn0_t qualcompn4;                                                // 0x53C : QUALCOMPn / 
    uint32_t sigmask4Sigmask[4];                                            // 0x540 : SIGMASK / 
    uint8_t rsvd550[48];                                                    // 0x550 : rsvd_550 / rsvd_550
    uint32_t sigcompn4Sigcomp[4];                                           // 0x580 : SIGCOMPn / 
    uint8_t rsvd590[2392];                                                  // 0x590 : rsvd_590 / rsvd_590
    uint32_t ittrigout;                                                     // 0xEE8 : ITTRIGOUT / 
    uint32_t itatbdata;                                                     // 0xEEC : ITATBDATA / 
    uint8_t rsvdEf0[4];                                                     // 0xEF0 : rsvd_ef0 / rsvd_ef0
    uint32_t itatbctr[2];                                                   // 0xEF4 : ITATBCTR0 / 
    Ittrigin_t ittrigin;                                                    // 0xEF8 : ITTRIGIN / 
    uint8_t rsvdEfc[4];                                                     // 0xEFC : rsvd_efc / rsvd_efc
    uint32_t itctrl;                                                        // 0xF00 : ITCTRL / 
    uint8_t rsvdF04[180];                                                   // 0xF04 : rsvd_f04 / rsvd_f04
    Authstatus_t authstatus;                                                // 0xFB8 : AUTHSTATUS / 
    uint32_t devarch;                                                       // 0xFBC : DEVARCH / 
    uint32_t devid[3];                                                      // 0xFC0 : DEVID2 / 
    uint32_t devtype;                                                       // 0xFCC : DEVTYPE / 
    uint32_t pidr4;                                                         // 0xFD0 : PIDR4 / 
    uint32_t pidr5;                                                         // 0xFD4 : PIDR5 / 
    uint32_t pidr6;                                                         // 0xFD8 : PIDR6 / 
    uint32_t pidr7;                                                         // 0xFDC : PIDR7 / 
    uint32_t pidr0;                                                         // 0xFE0 : PIDR0 / 
    uint32_t pidr1;                                                         // 0xFE4 : PIDR1 / 
    uint32_t pidr2;                                                         // 0xFE8 : PIDR2 / 
    uint32_t pidr3;                                                         // 0xFEC : PIDR3 / 
    uint32_t cidr[4];                                                       // 0xFF0 : CIDR0 / 
} Cse600Vail_t;

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Cse600Vail_t rCse600Vail; ///< 0x181A0000
