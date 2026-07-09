//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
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
#include "RegClockPll.h"
#include "HalClock.h"
#include "HalCpu.h"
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

///  @brief value for ref clock ready interrupt status
#define PCIE_REFCLK_RDY_INTR_STATUS_VALUE   (cPciePort0RefClkRxRdyRisingIntrStatus      \
                                             | cPciePort0RefClkRxRdyFallingIntrStatus   \
                                             | cPciePort0RefClkRxRdyRawIntrStatus       \
                                             | cPciePort1RefClkRxRdyRisingIntrStatus    \
                                             | cPciePort1RefClkRxRdyFallingIntrStatus   \
                                             | cPciePort1RefClkRxRdyRawIntrStatus)

///  @brief value for ref clock ready interrupt mask
#define PCIE_REFCLK_RDY_INTR_ENABLE_VALUE   (cPciePort0RefClkRxRdyRisingIntrEnableBit        \
                                             | cPciePort0RefClkRxRdyFallingIntrEnableBit     \
                                             | cPciePort1RefClkRxRdyRisingIntrEnableBit      \
                                             | cPciePort1RefClkRxRdyFallingIntrEnableBit)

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
/// @brief Save the value of oscillator clock frequency in MHz unit
static uint32_t gOscFreqMhz = 20;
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
    @brief Save the OSC clock (MHz).

    @param[in]  oscFreqMhz    oscillator frequency

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_SetOscClock(uint32_t oscFreqMhz)
{
    /// Save the OSC clock frequency.
    gOscFreqMhz = oscFreqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the OSC clock (MHz).

    @param[in]  non

    @return     oscFreqMhz    oscillator frequency
                              By default, this value is 20 if firmware don't set Osc clock
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetOscClock(void)
{
    return gOscFreqMhz;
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
    if (portId == cPciePort0)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X4_BUTTON_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X4_BUTTON_RST = 0;
    }
    else  //(portId == cPciePort1)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X2_BUTTON_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X2_BUTTON_RST = 0;
    }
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
    @brief check if pcie Ref CK ready

    @param[in]  portId    Pcie port index

    @return     true:     Ref CK ready
                false     Ref CK not ready
**/
//-----------------------------------------------------------------------------
bool HalClock_IsPcieRefCkRdy(PciePort_t portId)
{
    return true;
}

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Reference Clock

    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_ConfigPcieRefClock(PciePort_t portId)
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

//-----------------------------------------------------------------------------
/**
    @brief enable/disable PCIE_0/1 Clock RX ready edge detect interrupt

    @param[in]  intrBit        refer to PcieRefClkRxRdyIntrEnableBit_t
    @param[in]  enable         false:disable interrupt;true:enable interrupt;

    @return     Error_t
                               cEcUnsupported:Unsupported for current version
                               cEcNoError:success
**/
//-----------------------------------------------------------------------------
Error_t HalClock_EnablePcieRxClkRdyIntr(uint32_t intrBit, bool enable)
{
    uint32_t value = rClockAndPll.pcieRefclkControl.all;

    //avoid misclear other interrupt status bit due to W1C
    value &= ~PCIE_REFCLK_RDY_INTR_STATUS_VALUE;

    //only retain enable bits,discard other bits.
    intrBit &= PCIE_REFCLK_RDY_INTR_ENABLE_VALUE;

    if(enable)
    {
        value &= (~intrBit);
    }
    else
    {
        value |= intrBit;
    }

    rClockAndPll.pcieRefclkControl.all = value;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  void

    @return     uint32_t        refer to PcieRefClkRxRdyIntrStatus_t
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetPcieRxClkRdyIntrStatus(void)
{
    return rClockAndPll.pcieRefclkControl.all & PCIE_REFCLK_RDY_INTR_STATUS_VALUE;
}

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  intrStatus      refer to PcieRefClkRxRdyIntrStatus_t

    @return     Error_t
                                cEcUnsupported:Unsupported for current version
                                cEcNoError:success
**/
//-----------------------------------------------------------------------------
Error_t HalClock_ClrPcieRxClkRdyIntrStatus(uint32_t intrStatus)
{
    uint32_t value = rClockAndPll.pcieRefclkControl.all & PCIE_REFCLK_RDY_INTR_ENABLE_VALUE;

    intrStatus &= PCIE_REFCLK_RDY_INTR_STATUS_VALUE;

    //avoid set interrrupt mask bit when clear interrupt status
    rClockAndPll.pcieRefclkControl.all = value | intrStatus;

    return cEcNoError;
}

