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
//! @brief flc Registers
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
        uint32_t FLLC_SEG0_NXT_SSD_PTR       :16;     ///<BIT [15:0] FLLC_SEG0_NXT_SSD_PTR
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcSegment0NextSsdPointer150_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SEG0_START_ADDR_32_39  :8;      ///<BIT [7:0] FLLC_SEG0_START_ADDR_32_39
        uint32_t FLLC_SEG1_START_ADDR_32_39  :8;      ///<BIT [15:8] FLLC_SEG1_START_ADDR_32_39
        uint32_t FLLC_SEG2_START_ADDR_32_39  :8;      ///<BIT [23:16] FLLC_SEG2_START_ADDR_32_39
        uint32_t FLLC_SEG3_START_ADDR_32_39  :8;      ///<BIT [31:24] FLLC_SEG3_START_ADDR_32_39
    } b;
} FllcSeg0Seg3StartAddr3239_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SEG0_CUR_SSD_PTR       :16;     ///<BIT [15:0] FLLC_SEG0_CUR_SSD_PTR
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcSegment0CurrentSsdPointer150_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SEG0_END_ADDR_32_39    :8;      ///<BIT [7:0] FLLC_SEG0_END_ADDR_32_39
        uint32_t FLLC_SEG1_END_ADDR_32_39    :8;      ///<BIT [15:8] FLLC_SEG1_END_ADDR_32_39
        uint32_t FLLC_SEG2_END_ADDR_32_39    :8;      ///<BIT [23:16] FLLC_SEG2_END_ADDR_32_39
        uint32_t FLLC_SEG3_END_ADDR_32_39    :8;      ///<BIT [31:24] FLLC_SEG3_END_ADDR_32_39
    } b;
} FllcSeg0Seg3EndAddr3239_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_AUFMT_CACHE_CLR        :1;      ///<BIT [0] FLLC_AUFMT_CACHE_CLR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} FllcAuFormatCacheClear_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_MON_SEL                :8;      ///<BIT [7:0] FLLC_MON_SEL
        uint32_t FLLC_MON_SEG_SEL            :4;      ///<BIT [11:8] FLLC_MON_SEG_SEL
        uint32_t RSVD_12_14                  :3;      ///<BIT [14:12] rsvd_12_14
        uint32_t FLLC_RST                    :1;      ///<BIT [15] FLLC_RST
        uint32_t FLLC_STOP_LLIST_PNT         :16;     ///<BIT [31:16] FLLC_STOP_LLIST_PNT
    } b;
} FllcBlockResetOrTestMonitorSelectOrStopLinkedListPointer_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_TEST_OUTPUT_MON        :16;     ///<BIT [15:0] FLLC_TEST_OUTPUT_MON
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcTestOutputMonitor_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_RD_NXT_LINK_PTR        :16;     ///<BIT [15:0] FLLC_RD_NXT_LINK_PTR
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcReadNextLinkedListPointer_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_WR_NXT_LINK_PTR        :16;     ///<BIT [15:0] FLLC_WR_NXT_LINK_PTR
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcWriteNextLinkedListPointer_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SSD_SEG_ERR_W1C        :16;     ///<BIT [15:0] FLLC_SSD_SEG_ERR_W1C
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcSsdSegErrW1c_t;

/// @brief 0xBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SSD_SIZE_MODE          :1;      ///<BIT [0] FLLC_SSD_SIZE_MODE
        uint32_t RSVD_1                      :1;      ///<BIT [1] rsvd_1
        uint32_t FLLC_SSD_ADDR_MODE          :1;      ///<BIT [2] FLLC_SSD_ADDR_MODE
        uint32_t FLLC_SSD_END_ADDR_MODE      :1;      ///<BIT [3] FLLC_SSD_END_ADDR_MODE
        uint32_t FLLC_SSD_LEN_MODE           :1;      ///<BIT [4] FLLC_SSD_LEN_MODE
        uint32_t FLLC_SSD_CNT_RD_EN          :1;      ///<BIT [5] FLLC_SSD_CNT_RD_EN
        uint32_t FLLC_SSD_CNT_WR_EN          :1;      ///<BIT [6] FLLC_SSD_CNT_WR_EN
        uint32_t RSVD_7                      :1;      ///<BIT [7] fllc_ssd_addr_mode_enh
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} FllcSubsegmentDescMode1_t;

/// @brief 0xC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_ERR_DCMD_ID            :13;     ///<BIT [12:0] FLLC_ERR_DCMD_ID
        uint32_t FLLC_ERR_AIM_PTR            :12;     ///<BIT [24:13] FLLC_ERR_AIM_PTR
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} FllcAxiWrErrorAimPtrAndDcmdId_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_INTR                   :1;      ///<BIT [0] FLLC_INTR
        uint32_t FLLC_INTR_MASK              :1;      ///<BIT [1] FLLC_INTR_MASK
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} FllcIntr_t;

/// @brief 0x130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_CUR_RD_START_ADDR_32_39 :8;      ///<BIT [7:0] FLLC_CUR_RD_START_ADDR_32_39
        uint32_t FLLC_CUR_RD_END_ADDR_32_39  :8;      ///<BIT [15:8] FLLC_CUR_RD_END_ADDR_32_39
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcCurRdStartAddr3239OrCurRdEndAddr3239_t;

/// @brief 0x134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_CUR_WR_START_ADDR_32_39 :8;      ///<BIT [7:0] FLLC_CUR_WR_START_ADDR_32_39
        uint32_t FLLC_CUR_WR_END_ADDR_32_39  :8;      ///<BIT [15:8] FLLC_CUR_WR_END_ADDR_32_39
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcCurWrStartAddr3239OrCurWrEndAddr3239_t;

/// @brief 0x138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_RD_SSD_TBL_START_ADDR_32_39 :8;      ///<BIT [7:0] FLLC_RD_SSD_TBL_START_ADDR_32_39
        uint32_t FLLC_WR_SSD_TBL_START_ADDR_32_39 :8;      ///<BIT [15:8] FLLC_WR_SSD_TBL_START_ADDR_32_39
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FllcSsdTblStartAddr3239_t;

/// @brief 0xFFFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_DUMMY_HADDR_REG        :16;     ///<BIT [15:0] FLLC_DUMMY_HADDR_REG
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} FlcReserved_t;

typedef struct
{
    uint8_t rsvd17180000[4];                                                // 0x0 :  / 
    FllcAuFormatCacheClear_t fllcAuFormatCacheClear;                        // 0x4 : FLLC_04_REG / FLLC AU Format Cache Clear
    FllcBlockResetOrTestMonitorSelectOrStopLinkedListPointer_t fllcBlockResetOrTestMonitorSelectOrStopLinkedListPointer;// 0x8 : FLLC_08_REG / FLLC Block Reset Or Test Monitor Select Or Stop Linked List Pointer
    FllcTestOutputMonitor_t fllcTestOutputMonitor;                          // 0xC : FLLC_0C_REG / FLLC_TEST Output Monitor
    FllcReadNextLinkedListPointer_t fllcReadNextLinkedListPointer;          // 0x10 : FLLC_10_REG / FLLC_READ Next Linked List Pointer
    uint32_t fllcCurRdStartAddr031;                                         // 0x14 : FLLC_14_REG / FLLC_CUR_RD_START_ADDR_0_31
    uint32_t fllcCurRdEndAddr031;                                           // 0x18 : FLLC_18_REG / FLLC_CUR_RD_END_ADDR_0_31
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    FllcWriteNextLinkedListPointer_t fllcWriteNextLinkedListPointer;        // 0x20 : FLLC_20_REG / FLLC_WRITE Next Linked List Pointer
    uint32_t fllcCurWrStartAddr031;                                         // 0x24 : FLLC_24_REG / FLLC_CUR_WR_START_ADDR_0_31
    uint32_t fllcCurWrEndAddr031;                                           // 0x28 : FLLC_28_REG / FLLC_CUR_WR_END_ADDR_0_31
    FllcSsdSegErrW1c_t fllcSsdSegErrW1c;                                    // 0x2C : FLLC_2C_REG / FLLC_SSD_SEG_ERR_W1C
    uint32_t fllcSegment0TransferPointerOffset310FllcSeg0XfrPtrOffset031;   // 0x30 : FLLC_30_REG / FLLC Segment 0 Transfer Pointer Offset _31_0
    uint32_t fllcSegment1TransferPointerOffset310FllcSeg1XfrPtrOffset031;   // 0x34 : FLLC_34_REG / FLLC Segment 1 Transfer Pointer Offset _31_0
    uint32_t fllcSegment2TransferPointerOffset310FllcSeg2XfrPtrOffset031;   // 0x38 : FLLC_38_REG / FLLC Segment 2 Transfer Pointer Offset _31_0
    uint32_t fllcSegment3TransferPointerOffset310FllcSeg3XfrPtrOffset031;   // 0x3C : FLLC_3C_REG / FLLC Segment 3 Transfer Pointer Offset _31_0
    uint32_t fllcSegment4TransferPointerOffset310FllcSeg4XfrPtrOffset031;   // 0x40 : FLLC_40_REG / FLLC Segment 4 Transfer Pointer Offset _31_0
    uint32_t fllcSegment5TransferPointerOffset310FllcSeg5XfrPtrOffset031;   // 0x44 : FLLC_44_REG / FLLC Segment 5 Transfer Pointer Offset _31_0
    uint32_t fllcSegment6TransferPointerOffset310FllcSeg6XfrPtrOffset031;   // 0x48 : FLLC_48_REG / FLLC Segment 6 Transfer Pointer Offset _31_0
    uint32_t fllcSegment7TransferPointerOffset310FllcSeg7XfrPtrOffset031;   // 0x4C : FLLC_4C_REG / FLLC Segment 7 Transfer Pointer Offset _31_0
    uint32_t fllcSegment8TransferPointerOffset310FllcSeg8XfrPtrOffset031;   // 0x50 : FLLC_50_REG / FLLC Segment 8 Transfer Pointer Offset _31_0
    uint32_t fllcSegment9TransferPointerOffset310FllcSeg9XfrPtrOffset031;   // 0x54 : FLLC_54_REG / FLLC Segment 9 Transfer Pointer Offset _31_0
    uint32_t fllcSegment10TransferPointerOffset310FllcSeg10XfrPtrOffset031; // 0x58 : FLLC_58_REG / FLLC Segment 10 Transfer Pointer Offset _31_0
    uint32_t fllcSegment11TransferPointerOffset310FllcSeg11XfrPtrOffset031; // 0x5C : FLLC_5C_REG / FLLC Segment 11 Transfer Pointer Offset _31_0
    uint32_t fllcSegment12TransferPointerOffset310FllcSeg12XfrPtrOffset031; // 0x60 : FLLC_60_REG / FLLC Segment 12 Transfer Pointer Offset _31_0
    uint32_t fllcSegment13TransferPointerOffset310FllcSeg13XfrPtrOffset031; // 0x64 : FLLC_64_REG / FLLC Segment 13 Transfer Pointer Offset _31_0
    uint32_t fllcSegment14TransferPointerOffset310FllcSeg14XfrPtrOffset031; // 0x68 : FLLC_68_REG / FLLC Segment 14 Transfer Pointer Offset _31_0
    uint32_t fllcSegment15TransferPointerOffset310FllcSeg15XfrPtrOffset031; // 0x6C : FLLC_6C_REG / FLLC Segment 15 Transfer Pointer Offset _31_0
    FllcSegment0CurrentSsdPointer150_t fllcSegment0CurrentSsdPointer150[16];// 0x70 : FLLC_70_REG / FLLC Segment 0 Current SSD Pointer _15_0
    uint8_t rsvdB0[4];                                                      // 0xB0 : rsvd_b0 / rsvd_b0
    uint32_t fllcSsdTblStartAddr031FllcRdSsdTblStartAddr031;                // 0xB4 : FLLC_B4_REG / FLLC_SSD_TBL_START_ADDR_0_31
    uint32_t flcRsvdFllcWrSsdTblStartAddr031;                               // 0xB8 : FLLC_B8_REG / rsvd
    FllcSubsegmentDescMode1_t fllcSubsegmentDescMode1;                      // 0xBC : FLLC_BC_REG / FLLC_SUBSEGMENT Descriptor Mode 1
    FllcAxiWrErrorAimPtrAndDcmdId_t fllcAxiWrErrorAimPtrAndDcmdId;          // 0xC0 : FLLC_C0_REG / FLLC AXI WR Error _ AIM PTR and DCMD ID
    FllcIntr_t fllcIntr;                                                    // 0xC4 : FLLC_C4_REG / FLLC Interrupt
    uint8_t rsvdC8[104];                                                    // 0xC8 : rsvd_c8 / rsvd_c8
    FllcCurRdStartAddr3239OrCurRdEndAddr3239_t fllcCurRdStartAddr3239OrCurRdEndAddr3239;// 0x130 : FLLC_130_REG / FLLC_CUR_RD_START_ADDR_32_39 OR CUR_RD_END_ADDR_32_39
    FllcCurWrStartAddr3239OrCurWrEndAddr3239_t fllcCurWrStartAddr3239OrCurWrEndAddr3239;// 0x134 : FLLC_134_REG / FLLC_CUR_WR_START_ADDR_32_39 OR CUR_WR_END_ADDR_32_39
    FllcSsdTblStartAddr3239_t fllcSsdTblStartAddr3239;                      // 0x138 : FLLC_138_REG / FLLC_SSD_TBL_START_ADDR_32_39
    uint8_t rsvd13c[452];                                                   // 0x13C : rsvd_13c / rsvd_13c
    uint32_t fllcSeg0StartAddr031;                                          // 0x300 : FLLC_300_REG / FLLC_SEG0_START_ADDR_0_31
    uint32_t fllcSeg1StartAddr031;                                          // 0x304 : FLLC_304_REG / FLLC_SEG1_START_ADDR_0_31
    uint32_t fllcSeg2StartAddr031;                                          // 0x308 : FLLC_308_REG / FLLC_SEG2_START_ADDR_0_31
    uint32_t fllcSeg3StartAddr031;                                          // 0x30C : FLLC_30C_REG / FLLC_SEG3_START_ADDR_0_31
    uint32_t fllcSeg4StartAddr031;                                          // 0x310 : FLLC_310_REG / FLLC_SEG4_START_ADDR_0_31
    uint32_t fllcSeg5StartAddr031;                                          // 0x314 : FLLC_314_REG / FLLC_SEG5_START_ADDR_0_31
    uint32_t fllcSeg6StartAddr031;                                          // 0x318 : FLLC_318_REG / FLLC_SEG6_START_ADDR_0_31
    uint32_t fllcSeg7StartAddr031;                                          // 0x31C : FLLC_31C_REG / FLLC_SEG7_START_ADDR_0_31
    uint32_t fllcSeg8StartAddr031;                                          // 0x320 : FLLC_320_REG / FLLC_SEG8_START_ADDR_0_31
    uint32_t fllcSeg9StartAddr031;                                          // 0x324 : FLLC_324_REG / FLLC_SEG9_START_ADDR_0_31
    uint32_t fllcSeg10StartAddr031;                                         // 0x328 : FLLC_328_REG / FLLC_SEG10_START_ADDR_0_31
    uint32_t fllcSeg11StartAddr031;                                         // 0x32C : FLLC_32C_REG / FLLC_SEG11_START_ADDR_0_31
    uint32_t fllcSeg12StartAddr031;                                         // 0x330 : FLLC_330_REG / FLLC_SEG12_START_ADDR_0_31
    uint32_t fllcSeg13StartAddr031;                                         // 0x334 : FLLC_334_REG / FLLC_SEG13_START_ADDR_0_31
    uint32_t fllcSeg14StartAddr031;                                         // 0x338 : FLLC_338_REG / FLLC_SEG14_START_ADDR_0_31
    uint32_t fllcSeg15StartAddr031;                                         // 0x33C : FLLC_33C_REG / FLLC_SEG15_START_ADDR_0_31
    FllcSeg0Seg3StartAddr3239_t fllcSeg0Seg3StartAddr3239[4];               // 0x340 : FLLC_340_REG / FLLC SEG0_SEG3 START ADDR_32_39
    uint32_t fllcSeg0EndAddr031;                                            // 0x350 : FLLC_350_REG / FLLC_SEG0_END_ADDR_0_31
    uint32_t fllcSeg1EndAddr031;                                            // 0x354 : FLLC_354_REG / FLLC_SEG1_END_ADDR_0_31
    uint32_t fllcSeg2EndAddr031;                                            // 0x358 : FLLC_358_REG / FLLC_SEG2_END_ADDR_0_31
    uint32_t fllcSeg3EndAddr031;                                            // 0x35C : FLLC_35C_REG / FLLC_SEG3_END_ADDR_0_31
    uint32_t fllcSeg4EndAddr031;                                            // 0x360 : FLLC_360_REG / FLLC_SEG4_END_ADDR_0_31
    uint32_t fllcSeg5EndAddr031;                                            // 0x364 : FLLC_364_REG / FLLC_SEG5_END_ADDR_0_31
    uint32_t fllcSeg6EndAddr031;                                            // 0x368 : FLLC_368_REG / FLLC_SEG6_END_ADDR_0_31
    uint32_t fllcSeg7EndAddr031;                                            // 0x36C : FLLC_36C_REG / FLLC_SEG7_END_ADDR_0_31
    uint32_t fllcSeg8EndAddr031;                                            // 0x370 : FLLC_370_REG / FLLC_SEG8_END_ADDR_0_31
    uint32_t fllcSeg9EndAddr031;                                            // 0x374 : FLLC_374_REG / FLLC_SEG9_END_ADDR_0_31
    uint32_t fllcSeg10EndAddr031;                                           // 0x378 : FLLC_378_REG / FLLC_SEG10_END_ADDR_0_31
    uint32_t fllcSeg11EndAddr031;                                           // 0x37C : FLLC_37C_REG / FLLC_SEG11_END_ADDR_0_31
    uint32_t fllcSeg12EndAddr031;                                           // 0x380 : FLLC_380_REG / FLLC_SEG12_END_ADDR_0_31
    uint32_t fllcSeg13EndAddr031;                                           // 0x384 : FLLC_384_REG / FLLC_SEG13_END_ADDR_0_31
    uint32_t fllcSeg14EndAddr031;                                           // 0x388 : FLLC_388_REG / FLLC_SEG14_END_ADDR_0_31
    uint32_t fllcSeg15EndAddr031;                                           // 0x38C : FLLC_38C_REG / FLLC_SEG15_END_ADDR_0_31
    FllcSeg0Seg3EndAddr3239_t fllcSeg0Seg3EndAddr3239[4];                   // 0x390 : FLLC_390_REG / FLLC_SEG0_SEG3 END ADDR_32_39
    FllcSegment0NextSsdPointer150_t fllcSegment0NextSsdPointer150[16];      // 0x3A0 : FLLC_3A0_REG / FLLC Segment 0 Next SSD Pointer _15_0
    uint8_t rsvd3e0[64540];                                                 // 0x3E0 : rsvd_3e0 / rsvd_3e0
    FlcReserved_t flcReserved;                                              // 0xFFFC : FLLC_FFFC_REG / Reserved
} Flc_t;

COMPILE_ASSERT(offsetof(Flc_t,fllcAuFormatCacheClear)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcBlockResetOrTestMonitorSelectOrStopLinkedListPointer)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcTestOutputMonitor)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcReadNextLinkedListPointer)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurRdStartAddr031)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurRdEndAddr031)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcWriteNextLinkedListPointer)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurWrStartAddr031)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurWrEndAddr031)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSsdSegErrW1c)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment0TransferPointerOffset310FllcSeg0XfrPtrOffset031)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment1TransferPointerOffset310FllcSeg1XfrPtrOffset031)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment2TransferPointerOffset310FllcSeg2XfrPtrOffset031)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment3TransferPointerOffset310FllcSeg3XfrPtrOffset031)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment4TransferPointerOffset310FllcSeg4XfrPtrOffset031)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment5TransferPointerOffset310FllcSeg5XfrPtrOffset031)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment6TransferPointerOffset310FllcSeg6XfrPtrOffset031)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment7TransferPointerOffset310FllcSeg7XfrPtrOffset031)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment8TransferPointerOffset310FllcSeg8XfrPtrOffset031)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment9TransferPointerOffset310FllcSeg9XfrPtrOffset031)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment10TransferPointerOffset310FllcSeg10XfrPtrOffset031)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment11TransferPointerOffset310FllcSeg11XfrPtrOffset031)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment12TransferPointerOffset310FllcSeg12XfrPtrOffset031)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment13TransferPointerOffset310FllcSeg13XfrPtrOffset031)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment14TransferPointerOffset310FllcSeg14XfrPtrOffset031)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSegment15TransferPointerOffset310FllcSeg15XfrPtrOffset031)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSsdTblStartAddr031FllcRdSsdTblStartAddr031)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,flcRsvdFllcWrSsdTblStartAddr031)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSubsegmentDescMode1)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcAxiWrErrorAimPtrAndDcmdId)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcIntr)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurRdStartAddr3239OrCurRdEndAddr3239)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcCurWrStartAddr3239OrCurWrEndAddr3239)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSsdTblStartAddr3239)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg0StartAddr031)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg1StartAddr031)==0x304,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg2StartAddr031)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg3StartAddr031)==0x30C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg4StartAddr031)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg5StartAddr031)==0x314,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg6StartAddr031)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg7StartAddr031)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg8StartAddr031)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg9StartAddr031)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg10StartAddr031)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg11StartAddr031)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg12StartAddr031)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg13StartAddr031)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg14StartAddr031)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg15StartAddr031)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg0EndAddr031)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg1EndAddr031)==0x354,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg2EndAddr031)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg3EndAddr031)==0x35C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg4EndAddr031)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg5EndAddr031)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg6EndAddr031)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg7EndAddr031)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg8EndAddr031)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg9EndAddr031)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg10EndAddr031)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg11EndAddr031)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg12EndAddr031)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg13EndAddr031)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg14EndAddr031)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,fllcSeg15EndAddr031)==0x38C,"check register structure offset");
COMPILE_ASSERT(offsetof(Flc_t,flcReserved)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Flc_t rFlc; ///< 0x17180000
extern volatile Flc_t rFlcFpp; ///< 0xF7180000
