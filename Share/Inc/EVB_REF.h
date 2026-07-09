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

//-----------------------------------------------------------------------------
// Target configuration (EVAL board and reference setting)
//-----------------------------------------------------------------------------
#define HW_TYPE                     (HW_TYPE_SOC)

//-----------------------------------------------------------------------------
// Clock tree and frequency definitions
//-----------------------------------------------------------------------------
/// @brief  Clock source definition
#define SRC_OSC                     0
#define SRC_TBG_A                   1
#define SRC_TBG_B                   2
#define SRC_TBG_C                   3
#define SRC_TBG_D                   4

/// @brief  OSC and TBG clock frequency definition
#define OSC_FREQ_MHZ                40

#define TBG_A_FREQ_MHZ              1200        ///< FW set DDR frequency
#define TBG_B_FREQ_MHZ              1000        ///< FW set frequency of R8
#define TBG_C_FREQ_MHZ              1200        ///< FW set clock of MCU and system modules PLL
#define TBG_D_FREQ_MHZ              400         ///< FW set frequency based on NAND I/F speed

/// @brief Delay timer clock definition
#define GLOBAL_TIMER_FREQ_HZ        (2 * MHZ)   ///< 0.5 usec

/// @brief UART clock definition
#define UART_BAUD_RATE              115200

/// @brief serial flash/SPI clock definition
#define SFLASH_BAUD_RATE            20

#define DDR_NOT_AVAILABLE           (false)

//-----------------------------------------------------------------------------
// ARM LIB/Semi-hosting
//-----------------------------------------------------------------------------
#define ARM_LIB_STACKHEAP_SIZE      256         ///< Semi-hosting print-out messages were corrupted when 256 bytes.
#define STDIO_SEMI_HOSTING          (DISABLE)

