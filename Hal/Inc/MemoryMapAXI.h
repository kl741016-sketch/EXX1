// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
// SoC architecture
//-----------------------------------------------------------------------------

/// ITCM AXI Address
#define ITCM_C0C0_AXI_MASK                                  0x08000000          /// AXI mapped CPU0 CORE0 ITCM address
#define ITCM_C0C1_AXI_MASK                                  0x0A000000          /// AXI mapped CPU0 CORE1 ITCM address
#define ITCM_C0C2_AXI_MASK                                  0x0C000000          /// AXI mapped CPU0 CORE2 ITCM address
#define ITCM_C0C3_AXI_MASK                                  0x0E000000          /// AXI mapped CPU0 CORE3 ITCM address
#define ITCM_C1C0_AXI_MASK                                  0x09000000          /// AXI mapped CPU1 CORE0 ITCM address
#define ITCM_C1C1_AXI_MASK                                  0x0B000000          /// AXI mapped CPU1 CORE1 ITCM address
#define ITCM_C1C2_AXI_MASK                                  0x0D000000          /// AXI mapped CPU1 CORE2 ITCM address
#define ITCM_C1C3_AXI_MASK                                  0x0F000000          /// AXI mapped CPU1 CORE3 ITCM address
#define ITCM_M7C0_AXI_MASK                                  0x13020000          /// M7 Core0 ITCM AXI address
#define ITCM_M7C1_AXI_MASK                                  0x13040000          /// M7 Core1 ITCM AXI address

/// DTCM AXI Address
#define DTCM_C0C0_AXI_MASK                                  0x08800000          /// AXI mapped CPU0 CORE0 DTCM address
#define DTCM_C0C1_AXI_MASK                                  0x0A800000          /// AXI mapped CPU0 CORE1 DTCM address
#define DTCM_C0C2_AXI_MASK                                  0x0C800000          /// AXI mapped CPU0 CORE2 DTCM address
#define DTCM_C0C3_AXI_MASK                                  0x0E800000          /// AXI mapped CPU0 CORE3 DTCM address
#define DTCM_C1C0_AXI_MASK                                  0x09800000          /// AXI mapped CPU1 CORE0 DTCM address
#define DTCM_C1C1_AXI_MASK                                  0x0B800000          /// AXI mapped CPU1 CORE1 DTCM address
#define DTCM_C1C2_AXI_MASK                                  0x0D800000          /// AXI mapped CPU1 CORE2 DTCM address
#define DTCM_C1C3_AXI_MASK                                  0x0F800000          /// AXI mapped CPU1 CORE3 DTCM address
#define DTCM_M7C0_AXI_MASK                                  0x13030000          /// M7 Core0 DTCM AXI address
#define DTCM_M7C1_AXI_MASK                                  0x13050000          /// M7 Core1 DTCM AXI address

/// STCM AXI Address
#define STCM_R8_TO_M7_AXI_MASK(ADDR)                        (ADDR | 0xA0000000) /// STCM ADDR R8 To M7
#define STCM_M7_TO_R8_AXI_MASK(ADDR)                        (ADDR & 0x03FFFFFF) /// STCM ADDR M7 To R8

#ifdef __cplusplus
}
#endif
