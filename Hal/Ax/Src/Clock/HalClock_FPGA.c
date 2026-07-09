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
/***********************************************************************************
*
* @file HalClock_FPGA.c
*
* The Clock and TBG(Time Base Generator) module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalClock.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define DDR_CLOCK_FREQ_MHZ            10           ///< DDR clock definition
#define R8_CLUSTER0_FREQ_MHZ          3            ///< R8 cluster0 clock definition
#define R8_CLUSTER1_FREQ_MHZ          3            ///< R8 cluster1 clock definition
#define SYSAXI_CLOCK_FREQ_MHZ         2            ///< SYS_AXI clock definition
#define NVME_CLOCK_FREQ_MHZ           2            ///< NVME clock definition
#define UART_CLOCK_FREQ_MHZ           2            ///< Uart clock definition
#define TIMER_CLOCK_FREQ_HZ           (410 * KHZ)  ///< Timer clock definition

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Return Ddr clock frequency.

    @param[in]  void

    @return     uint32_t   Ddr source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetDdrClock(void)
{
    return DDR_CLOCK_FREQ_MHZ;
}

//-----------------------------------------------------------------------------
/**
    @brief Return UART clock frequency.

    @param[in]  void

    @return     uint32_t   Uart source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetUartClock(void)
{
    return UART_CLOCK_FREQ_MHZ;             ///< return current uart frequency in FPGAR2.0
}

//-----------------------------------------------------------------------------
/**
    @brief Return Timer clock frequency.

    @param[in]  void

    @return     uint32_t   Timer source clock frequency in Hz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetTimerClock(void)
{
    return TIMER_CLOCK_FREQ_HZ;           ///< return current timer frequency in FPGAR3.0
}

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 0.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 cluster 0 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster0Clock(void)
{
    return R8_CLUSTER0_FREQ_MHZ;         ///< return current R8 Cluster0 frequency in FPGAR2.0
}

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 1.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 1 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster1Clock(void)
{
    return R8_CLUSTER1_FREQ_MHZ;         ///< return current R8 Cluster1 frequency in FPGAR2.0
}

//-----------------------------------------------------------------------------
/**
    @brief Returns the clock frequency of System AXI.

    @param[in]  void

    @return     uint32_t   Returns the clock frequency of System AXI.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetSysClock(void)
{
    return SYSAXI_CLOCK_FREQ_MHZ;       ///< return SYS_AXI frequency in FPGAR
}

//-----------------------------------------------------------------------------
/**
    @brief Return NVME clock frequency.

    @param[in]  void

    @return     uint32_t   NVME source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetNvmeClock(void)
{
    return NVME_CLOCK_FREQ_MHZ;          ///< return current Nvme frequency in FPGAR2.0
}

//-----------------------------------------------------------------------------
/**
    @brief Button reset Pcie controller(reset Pcie Mac)
           This function should called first when a rising edge PERST# interrupt is
           triggered

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_PcieButtonReset(PciePort_t portId)
{
}

//-----------------------------------------------------------------------------
/**
    @brief cold reset Pcie controller(reset Pcie phy and Mac)

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_PcieColdReset(PciePort_t portId)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Set NAND PHY clock frequency

    @param[in]  freqMhz     select of the frequency of NAND PHY clock to set corresponding frequency

    @return     uint32_t    actually set the frequency of NAND PHY clock in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetNandPhyClock(NandPhyClockFreq_t freqMhz)
{
    return 0;
}
