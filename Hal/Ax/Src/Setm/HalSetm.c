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
* @file HalSetm.c
*
* The Setm module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalSetm.h"
#include "RegSetmPhy.h"
#include "RegSetm3.h"
#include "RegSetmPhyExt.h"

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
/**
    @brief Reset the PHY, when start PHY power-on sequence, should reset the phy first

    @param[in]  resetInterLogic           PHY Soft Reset for Internal Logic except Control Registers.
                                          TRUE:Reset
                                          FALSE: Clear the reset bit
                resetReg                  PHY Register Soft Reset with Auto Clear.
                                          TRUE:Reset
                                          FALSE: not reset
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalSetm_PhyReset(bool resetInterLogic, bool resetReg)
{
    rSetmPhy.phyCfgRegister0.b.SFT_RST_NO_REG = ((resetInterLogic==TRUE) ? 1 : 0);
    rSetmPhy.phyCfgRegister0.b.SFT_RST_ONLY_REG = ((resetReg==TRUE) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the phy mode

    @param[in]  phyMode          configure the phy mode
                                 - cSetmPhyNormalMode:PHY is in normal mode
                                 - cSetmPhyIsolationMode:PHY is in isolation mode

    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigPhyMode(SetmPhyMode_t phyMode)
{
    rSetmPhy.phyCfgRegister0.b.PHY_ISOLATE_MODE = phyMode;
}

//-----------------------------------------------------------------------------
/**
    @brief set the SETM Tx data rate speed and parallel data bus width

    @param[in]  rate              Bit Rate (Gbps) Selection
                                  - cSetmTxRateSpeed1P5:1.5 Gbps
                                  - cSetmTxRateSpeed3:3 Gbps
                                  - cSetmTxRateSpeed6:6 Gbps
                                  - cSetmTxRateSpeed12:12 Gbps
                                  - cSetmTxRateSpeed2P125:2.125 Gbps
                                  - cSetmTxRateSpeed4P25:4.25 Gbps
                                  - cSetmTxRateSpeed6P25:6.25 Gbps
                                  - cSetmTxRateSpeed12P5:12.5 Gbps
                busWidth          parallel data bus width
                                  - cSetmBusWidth20Bit:20-bit
                                  - cSetmBusWidth40Bit:40-bit
    @return                       none
**/
//-----------------------------------------------------------------------------
void HalSetm_ConfigTxDataRateAndBusWidth(SetmTxDataRateSpeed rate, SetmBusWidth_t busWidth)
{
    rSetmPhy.interfaceRegister1.b.PHY_GEN_TX_LANE_3_0 = rate;
    rSetmPhy.phyCfgRegister0.b.SEL_BITS = busWidth;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Gen table

    @param[in]  genSel                         GEN select
                                               -0:select Gen 1
                                               -1:select Gen 2
                                               -2:select Gen 3
                                               -3:select Gen 4
                txPreEmphasis                  Enable tx pre emphasis.
                                               - TRUE: enable
                                               - FALSE: disable
                preCursorRatio                 pre-cursor ratio
                txPostEmphasis                 Enable tx post emphasis.
                                               - TRUE: enable
                                               - FALSE: disable
                postCursorRatio                post cursor ratio
                txPeakAmplitudeCtrl            Enable tx peak amplitude control.
                                               - TRUE: enable
                                               - FALSE: disable
                peakAmplitudeDecreaseStep      peak amplitude decrease step
    @return                       none
**/
//-----------------------------------------------------------------------------
void HalSetm_ConfigTxGen(uint32_t genSel, bool txPreEmphasis, uint32_t preCursorRatio, bool txPostEmphasis, uint32_t postCursorRatio, bool txPeakAmplitudeCtrl, uint32_t peakAmplitudeDecreaseStep)
{
    //configure the tx pre emphasis and pre-cursor ratio
    rSetmPhy.genTableRegister0.all |= ((txPreEmphasis==TRUE) ? 1 : 0) << genSel;
    if(txPreEmphasis == TRUE)
    {
        rSetmPhy.genTableRegister1[0].all = GET_BITS(preCursorRatio, 3, 0) << (genSel * 4);
    }
    //configure the tx post emphasis and post-cursor ratio
    rSetmPhy.genTableRegister0.all |= ((txPostEmphasis==TRUE) ? 1 : 0) << (genSel + 4);
    if(txPreEmphasis == TRUE)
    {
        rSetmPhy.genTableRegister1[1].all = GET_BITS(postCursorRatio, 3, 0) << (genSel * 4);
    }
    //configure peak amplitude control and peak amplitude decrease step
    rSetmPhy.genTableRegister0.all |= ((txPeakAmplitudeCtrl==TRUE) ? 1 : 0) << (genSel + 8);
    if(txPreEmphasis == TRUE)
    {
        rSetmPhy.genTableRegister1[2].all = GET_BITS(peakAmplitudeDecreaseStep, 3, 0) << (genSel * 4);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable the TX lane and configure the TX clock

    @param[in]  enableClk500M    500 MHz Clock Enable
                                 - TRUE: enable
                                 - FALSE: disable
                enableTxLane     Tx Lane Enable
                                 - TRUE: enable
                                 - FALSE: disable
                enableTxdClkNt   PIN_TXDCLK_NT Output Enable.
                                 - TRUE: enable
                                 - FALSE: disable
                TxdClkNtSel      The frequency of this clock is data rate divided by N
                                 -cSetmRateDivededBy8:divided by 8
                                 -cSetmRateDivededBy32:divided by 32
                                 -cSetmRateDivededBy33:divided by 33
                                 -cSetmRateDivededBy34:divided by 34
    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigTxClock(bool enableClk500M, bool enableTxLane, bool enableTxdClkNt, SetmRateDiveded_t TxdClkNtSel)
{
    //Need double confirm with hardware
    rSetmPhy.phyCfgRegister2.b.CLK500M_EN = ((enableClk500M==TRUE) ? 1 : 0);
    rSetmPhy.phyCfgRegister2.b.TX_EN_LANE = ((enableTxLane==TRUE) ? 1 : 0);
    rSetmPhy.phyCfgRegister2.b.TXDCLK_NT_EN_LANE = ((enableTxdClkNt==TRUE) ? 1 : 0);
    rSetmPhy.phyCfgRegister2.b.TXDCLK_NT_SEL_LANE_1_0 = TxdClkNtSel;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the reference clock frequency

    @param[in]  refClkSel        Select the reference clock source
                                 - cSetmRefClkGroup1:Reference clock comes from group 1 PIN_REFCLKC_IN_SIDE_A_G1 or PIN_REFCLKC_IN_SIDE_B_G1
                                 - cSetmRefClkGroup2:Reference clock comes from group 2 PIN_REFCLKC_IN_SIDE_A_G2 or PIN_REFCLKC_IN_SIDE_B_G2
                refClkFreqSel    Set the correct reference clock frequency
                                 - cSetmRefClkFreq20:20 MHz
                                 - cSetmRefClkFreq25:25 MHz
                                 - cSetmRefClkFreq30:30 MHz
                                 - cSetmRefClkFreq40:40 MHz
                                 - cSetmRefClkFreq50:50 MHz
                                 - cSetmRefClkFreq62P5:62.5 MHz
                                 - cSetmRefClkFreq75:75 MHz
                                 - cSetmRefClkFreq100:100 MHz
    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigRefClock(SetmRefClockSel_t refClkSel, SetmRefClockFreqSet_t refClkFreqSet)
{
    rSetmPhy.interfaceRegister0.b.REFCLK_SEL = refClkSel;
    rSetmPhy.interfaceRegister5.b.REF_FREF_SEL_4_0 = refClkFreqSet;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Tx slew rate selection

    @param[in]  genSel                  GEN select
                                        -0:select Gen 1
                                        -1:select Gen 2
                                        -2:select Gen 3
                                        -3:select Gen 4
                txSlewCtrl0             Tx Slew Control 0
                txSlewCtrl1             Tx Slew Control 1
                enableTxSlewCtrlRate    Tx Slew Control Rate Enable(need to confirm with hardware)
                                        -0:enable Tx Slew Control 0
                                        -1:enable Tx Slew Control 1

    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigTxSlewRate(uint32_t genSel, uint32_t txSlewCtrl0, uint32_t txSlewCtrl1, uint32_t enableTxSlewCtrlRate)
{
    rSetmPhy.genTableRegister6[genSel/2].all |= GET_BITS(txSlewCtrl0, 1, 0) << (2 + ((genSel%2) * 8));
    rSetmPhy.genTableRegister6[genSel/2].all |= GET_BITS(txSlewCtrl1, 1, 0) << (4 + ((genSel%2) * 8));
    rSetmPhy.genTableRegister6[genSel/2].all |= GET_BITS(enableTxSlewCtrlRate, 1, 0) << ((genSel%2) * 8);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Calibration trigger

    @param[in]  calStart                Calibration Manual Start.
                                        -TRUE:enable
                                        -FALSE:disable
                calBypass               Bypass Power_on Calibration Sequence.
                enableCalCountMode      Calibration count mode Enable
                                        -TRUE:enable
                                        -FALSE:disable
                calWithOutPreLoadVal    Force Calibration Done_ Use Pre_loaded Value.

    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigCalibrationTrigger(bool calStart,  uint32_t calBypass, bool enableCalCountMode, uint32_t calWithOutPreLoadVal)
{
    if(TRUE == calStart)
    {
        rSetmPhy.phyCalibrationControl0.b.CAL_BYPASS = GET_BIT(calBypass, 0);
        rSetmPhy.phyCalibrationControl0.b.CAL_CONT_MODE_EN = ((enableCalCountMode==TRUE) ? 1 : 0);
        rSetmPhy.phyCalibrationControl0.b.EXT_FORCE_CAL_DONE = GET_BIT(calWithOutPreLoadVal, 0);
        rSetmPhy.phyCalibrationControl0.b.CAL_START = 1;
    }
    else
    {
        rSetmPhy.phyCalibrationControl0.b.CAL_START = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure test pattern selection and enable the phy test

    @param[in]  enable                  enable phy test
                                        -TRUE:enable
                                        -FALSE:disable
                testMode                test mode select
                                        cSetmUserPattern80bit: 80bit user pattern without 8/10 coding
                                        cSetmUserPattern64bit: 64bit user pattern with 8/10 coding
                                        cSetmJitterPattern0:   K28.5 (alternate running disparity)
                                        cSetmJitterPattern1:   1T (101010 ......)
                                        cSetmJitterPattern2:   2T (11001100 ......)
                                        cSetmJitterPattern3:   4T (1111000011110000 ......)
                                        cSetmJitterPattern4:   5T (1111100000 ......)40-bit mode only
                                        cSetmJitterPattern5:   8T (1111111100000000 ......)32-bit mode only
                                        cSetmJitterPattern6:   10T (11111111110000000000......)40-bit mode only
                                        cSetmPRBS7:            1 + X^6 + X^7
                                        cSetmPRBS9:            1 + X^5 + X^9
                                        cSetmPRBS11:           1 + X^9 + X^11
                                        cSetmPRBS11_0:         1 + X^5 + X^6 + X^10 + X^11
                                        cSetmPRBS11_1:         1 + X^5 + X^6 + X^9 + X^11
                                        cSetmPRBS11_2:         1 + X^4 + X^6 + X^8 + X^11
                                        cSetmPRBS11_3:         1 + X^4 + X^6 + X^7 + X^11
                                        cSetmPRBS15:           1 + X^14 + X^15
                                        cSetmPRBS16:           1 + X + X^3+ X^12 + X^16
                                        cSetmPRBS23:           1 + X^18 + X^23
                                        cSetmPRBS31:           1 + X^28 + X^31
                                        cSetmPRBS32:           1 + X + X^2 + X^22 + X^32

    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigPhyTest(bool enable, SetmTestPatternSel_t testMode)
{
    rSetmPhy.setm12g2txPhy12ffcR1p0RegmidasMainControlRegister.b.PT_EN_LANE = ((enable==TRUE) ? 1 : 0);
    rSetmPhy.setm12g2txPhy12ffcR1p0RegmidasMainControlRegister.b.PT_TX_PATTERN_SEL_LANE_5_0 = testMode;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Transmitter Polarity Invert control

    @param[in]  enable                    TRUE: Invert
                                          FALSE: Not Invert
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalSetm_EnableTransmitterPolarityInvert(bool enable)
{
    rSetmPhy.phyCfgRegister1.b.TXD_INV_LANE = ((enable==TRUE) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the power mode

    @param[in]  powerMode        targeting pm mode to enter
                                 - cSetmPowerDown:power down
                                 - cSetmPowerOn:start power on sequence

    @return                      - cEcNoError:set succeed
                                 - cEcInvalidParameter: the input powerMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t  HalSetm_ConfigPowerMode(SetmPowerMode_t powerMode)
{
    Error_t error = cEcNoError;
    switch(powerMode)
    {
        case cSetmPowerOn:
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_TX_B_REG = 1;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_TX_A_REG = 1;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_PLL0_REG = 1;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_PLL1_REG = 1;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_IVREF_REG = 1;
            break;

        case cSetmPowerDown:
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_TX_B_REG = 0;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_TX_A_REG = 0;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_PLL0_REG = 0;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_PLL1_REG = 0;
            rSetmPhyWrapper.phyWrapperPowerUpRegister.b.PU_IVREF_REG = 0;
            break;

        default:
            error = cEcInvalidParameter;
            break;

    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the port

    @param[in]  mode            determines how data is distributed across the PHYs.
                                - cSetmPhyUsedOneBus:All PHYs are used for one input bus
                                - cSetmPhySplitBothBus:The PHYs are split evenly across both input buses
                portSel         targeting Port
                                - cSetmPortA:Select Port A
                                - cSetmPortB:Select Port B
                                - cSetmPhySplitBothBus:The PHYs are split evenly across both input buses.
                portSizeSel     Port Size set
                                - cSetmPortSize8bit: 8 bits
                                - cSetmPortSize16bit: 16 bits
                                - cSetmPortSize32bit: 32 bits
                                - cSetmPortSize64bit: 64 bits
                portSizeSel     Enable the port size
                                - TRUE:Port size is determined by the value set in PORTB_SIZE
                                - FALSE:Port size is determined by TRACE_PORTSIZE inputs

    @return                      - cEcNoError:set succeed
                                 - cEcInvalidParameter: the input 'portSel' is invalid
**/
//-----------------------------------------------------------------------------
Error_t  HalSetm_PortSet(SetmPortModeSel_t mode, SetmPortSel_t portSel, SetmPortSizeSel_t portSizeSel, bool portSizeEnable)
{
    Error_t error = cEcNoError;

    rSetm3.cfg.b.DM  = mode;
    if(mode == cSetmPhySplitBothBus)
    {
        //configure port a
        rSetm3.cfg.b.ETM_0  = 1;
        rSetm3.cfg.b.PORTA_SIZE = portSizeSel;
        rSetm3.cfg.b.PAS_EN = ((portSizeEnable==TRUE) ? 1 : 0);
        //configure port b
        rSetm3.cfg.b.ETM_1  = 1;
        rSetm3.cfg.b.PORTB_SIZE = portSizeSel;
        rSetm3.cfg.b.PBS_EN = ((portSizeEnable==TRUE) ? 1 : 0);
    }
    else
    {
        switch(portSel)
        {
            case cSetmPortA:
                rSetm3.cfg.b.PORT_SEL  = 1;
                rSetm3.cfg.b.ETM_0  = 1;
                rSetm3.cfg.b.PORTA_SIZE = portSizeSel;
                rSetm3.cfg.b.PAS_EN = ((portSizeEnable==TRUE) ? 1 : 0);
                break;

            case cSetmPortB:
                rSetm3.cfg.b.PORT_SEL  = 0;
                rSetm3.cfg.b.ETM_1  = 1;
                rSetm3.cfg.b.PORTB_SIZE = portSizeSel;
                rSetm3.cfg.b.PBS_EN = ((portSizeEnable==TRUE) ? 1 : 0);
                break;

            default:
                error = cEcInvalidParameter;
                break;

        }
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the PLL Ready for Tx. If this bit asserted, it means the PHY power-on sequence is finished

    @param[in]                   none

    @return     uint32_t         PLL status
                                 - 0:Pll not ready
                                 - 1:Pll ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsPllReady(void)
{
    return rSetmPhy.pmControl2.b.PLL_READY_TX_LANE;
}

//-----------------------------------------------------------------------------
/**
    @brief check the test channel is ready or not ready to receive data

    @param[in]                   none

    @return     uint32_t         test channel status
                                 - 0:test channel not ready
                                 - 1:test channel ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsTestChReady(void)
{
    return rSetm3.status.b.TEST_CH_READY;
}

//-----------------------------------------------------------------------------
/**
    @brief check the trace channel is ready or not ready to receive data

    @param[in]                   none

    @return     uint32_t         trace channel status
                                 - 0:trace channel not ready
                                 - 1:trace channel ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsTraceChReady(void)
{
    return rSetm3.status.b.TRACE_CH_READY;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

