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
// Target configuration (FPGA board and reference setting)
//-----------------------------------------------------------------------------
#define HW_TYPE                         (HW_TYPE_FPGA)

//-----------------------------------------------------------------------------
// Clock tree and frequency definitions
//-----------------------------------------------------------------------------
/// @brief  Clock source definition
#define SRC_OSC                         0
#define SRC_TBG_A                       1
#define SRC_TBG_B                       2
#define SRC_TBG_C                       3
#define SRC_TBG_D                       4

/// @brief  OSC and TBG clock frequency definition
#define FB1_PLL1_FREQ_MHZ               100                     // HAPS FPGA, master clock frequency
#define OSC_FREQ_MHZ                    20                      // no OSC, virtual

#define TBG_A_FREQ_MHZ                  (FB1_PLL1_FREQ_MHZ)       // no TBG A, virtual
#define TBG_B_FREQ_MHZ                  (FB1_PLL1_FREQ_MHZ/5)     // no TBG B, virtual
#define TBG_C_FREQ_MHZ                  (FB1_PLL1_FREQ_MHZ)       // no TBG C, virtual
#define TBG_D_FREQ_MHZ                  (FB1_PLL1_FREQ_MHZ)       // no TBG D, virtual

/// @brief  MC clock definition (DDR = 2xMC) -> Add BM here
#define BM_CLOCK_FREQ_MHZ               (TBG_A_FREQ_MHZ / 4)

/// @brief  CPU clock definition
#define CPU_CLOCK_FREQ_MHZ              (TBG_B_FREQ_MHZ)

/// @brief Nand flash clock definition
#define NFLASH_CLOCK_FREQ_MHZ           (TBG_C_FREQ_MHZ / 2)

/// @brief ECU clock definition
#define ECU_CLOCK_FREQ_MHZ              (TBG_D_FREQ_MHZ / 2)

/// @brief  AXI  clock definition
#define AXI_CLOCK_SRC                   (SRC_CPU)
#define AXI_CLOCK_FREQ_MHZ              (CPU_CLOCK_FREQ_MHZ)

/// @brief  Watchdog clock definition
#define WDT_CLOCK_SRC                   (SRC_CPU)
#define WDT_CLOCK_FREQ_MHZ              (CPU_CLOCK_FREQ_MHZ)

/// @brief TIMER clock definition
#define TIMER_CLOCK_SRC                 (SRC_CPU)
#define TIMER_CLOCK_FREQ_MHZ            (CPU_CLOCK_FREQ_MHZ / 2)
#define GLOBAL_TIMER_FREQ_HZ            (200 * KHZ)           ///< 5 usec

/// @brief UART clock definition
#define UART_CLOCK_SRC                  (SRC_CPU)
#define UART_CLOCK_FREQ_MHZ             (CPU_CLOCK_FREQ_MHZ / 2)
#define UART_BAUD_RATE                  9600

/// @brief serial flash/SPI clock definition
#define SFLASH_CLOCK_SRC                (SRC_CPU)
#define SFLASH_CLOCK_FREQ_MHZ           (CPU_CLOCK_FREQ_MHZ / 2)
#define SFLASH_BAUD_RATE                20

#define DDR_NOT_AVAILABLE               (false)
//-----------------------------------------------------------------------------
// ARM LIB/Semi-hosting
//-----------------------------------------------------------------------------
#define ARM_LIB_STACKHEAP_SIZE          256         ///< Semi-hosting print-out messages were corrupted when 256 bytes.
#define STDIO_SEMI_HOSTING              (DISABLE)
