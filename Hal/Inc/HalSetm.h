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
* @file HalSetm.h
*
* Pure HAL API definition for SETM(Serial Embedded Trace Macrocell) HW control.
*
***********************************************************************************/

#pragma once

#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief SETM power mode
typedef enum
{
    cSetmPowerDown = 0,          ///< SETM POWER DOWN
    cSetmPowerOn,                 ///< SETM POWER UP
    cSetmPowerEnd
} SetmPowerMode_t;

/// @brief SETM TX Data Rate Speed
typedef enum
{
    cSetmTxRateSpeed1P5 = 0,          ///< 1.5 Gbps
    cSetmTxRateSpeed3,                ///< 3 Gbps
    cSetmTxRateSpeed6,                ///< 6 Gbps
    cSetmTxRateSpeed12,               ///< 12 Gbps
    cSetmTxRateSpeed2P125,            ///< 2.125 Gbps
    cSetmTxRateSpeed4P25,             ///< 4.25 Gbps
    cSetmTxRateSpeed6P25,             ///< 6.25 Gbps
    cSetmTxRateSpeed12P5,             ///< 12.5 Gbps
    cSetmTxRateSpeedEnd
} SetmTxDataRateSpeed;

/// @brief SETM Bus Width selection
typedef enum
{
    cSetmBusWidth20Bit = 0,          ///< SETM Bus Width 20-bit
    cSetmBusWidth40Bit               ///< SETM Bus Width 40-bit
} SetmBusWidth_t;

/// @brief SETM Reference Clock Selection
typedef enum
{
    cSetmRefClkGroup1 = 0,             ///< Reference clock comes from group 1 PIN_REFCLKC_IN_SIDE_A_G1 or PIN_REFCLKC_IN_SIDE_B_G1
    cSetmRefClkGroup2                  ///< Reference clock comes from group 2 PIN_REFCLKC_IN_SIDE_A_G2 or PIN_REFCLKC_IN_SIDE_B_G2
} SetmRefClockSel_t;

/// @brief SETM Phy mode
typedef enum
{
    cSetmPhyNormalMode = 0,             ///< PHY is in normal mode
    cSetmPhyIsolationMode               ///< PHY is in isolation mode
} SetmPhyMode_t;

/// @brief SETM Reference Clock frequency
typedef enum
{
    cSetmRefClkFreq20 = 0,             ///< Reference clock frequency 20 MHz
    cSetmRefClkFreq25,                 ///< Reference clock frequency 25 MHz
    cSetmRefClkFreq30,                 ///< Reference clock frequency 30 MHz
    cSetmRefClkFreq40,                 ///< Reference clock frequency 40 MHz
    cSetmRefClkFreq50,                 ///< Reference clock frequency 50 MHz
    cSetmRefClkFreq62P5,               ///< Reference clock frequency 62.5 MHz
    cSetmRefClkFreq75,                 ///< Reference clock frequency 75 MHz
    cSetmRefClkFreq100,                 ///< Reference clock frequency 100 MHz
    cSetmRefClkFreqEnd
} SetmRefClockFreqSet_t;

/// @brief SETM Port list
typedef enum
{
    cSetmPortA = 0,          ///< SETM Port A
    cSetmPortB               ///< SETM Port B
} SetmPortSel_t;

/// @brief SETM Dual Channel Mode
typedef enum
{
    cSetmPhyUsedOneBus = 0,          ///< All PHYs are used for one input bus
    cSetmPhySplitBothBus             ///< The PHYs are split evenly across both input buses.
} SetmPortModeSel_t;

/// @brief The frequency of clock is data rate divided
typedef enum
{
    cSetmRateDivededBy8 = 0,          ///< The frequency of this clock is data rate divided by 8
    cSetmRateDivededBy32,             ///< The frequency of this clock is data rate divided by 32
    cSetmRateDivededBy33,             ///< The frequency of this clock is data rate divided by 33
    cSetmRateDivededBy34,             ///< The frequency of this clock is data rate divided by 34
    cSetmRateDivededEnd               ///< The PHYs are split evenly across both input buses.
} SetmRateDiveded_t;

/// @brief SETM Port Size
typedef enum
{
    cSetmPortSize8bit = 0x01,      ///< 8 bits
    cSetmPortSize16bit = 0x02,     ///< 16 bits
    cSetmPortSize32bit = 0x04,     ///< 32 bits
    cSetmPortSize64bit = 0x06      ///< 64 bits
} SetmPortSizeSel_t;

/// @brief SETM test pattern selection lists
typedef enum
{
    cSetmUserPattern80bit = 0,             ///< 80bit user pattern without 8/10 coding
    cSetmUserPattern64bit,                 ///< 64bit user pattern with 8/10 coding
    cSetmJitterPattern0 = 0x08,            ///< K28.5 (alternate running disparity)
    cSetmJitterPattern1,                   ///< 1T (101010 ......)
    cSetmJitterPattern2,                   ///< 2T (11001100 ......)
    cSetmJitterPattern3,                   ///< 4T (1111000011110000 ......)
    cSetmJitterPattern4,                   ///< 5T (1111100000 ......)40-bit mode only
    cSetmJitterPattern5,                   ///< 8T (1111111100000000 ......)32-bit mode only
    cSetmJitterPattern6,                   ///< 10T (11111111110000000000......)40-bit mode only
    cSetmPRBS7          = 0x10,            ///< 1 + X^6 + X^7
    cSetmPRBS9,                            ///< 1 + X^5 + X^9
    cSetmPRBS11,                           ///< 1 + X^9 + X^11
    cSetmPRBS11_0,                         ///< 1 + X^5 + X^6 + X^10 + X^11
    cSetmPRBS11_1,                         ///< 1 + X^5 + X^6 + X^9 + X^11
    cSetmPRBS11_2,                         ///< 1 + X^4 + X^6 + X^8 + X^11
    cSetmPRBS11_3,                         ///< 1 + X^4 + X^6 + X^7 + X^11
    cSetmPRBS15,                           ///< 1 + X^14 + X^15
    cSetmPRBS16,                           ///< 1 + X + X^3+ X^12 + X^16
    cSetmPRBS23,                           ///< 1 + X^18 + X^23
    cSetmPRBS31,                           ///< 1 + X^28 + X^31
    cSetmPRBS32,                           ///< 1 + X + X^2 + X^22 + X^32
    cSetmTestPatternEnd
} SetmTestPatternSel_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/**
    @brief Reset the PHY, when start PHY power-on sequence, should reset the phy

    @param[in]  resetInterLogic           PHY Soft Reset for Internal Logic except Control Registers.
                                          TRUE:Reset
                                          FALSE: Clear the reset bit
                resetReg                  PHY Register Soft Reset with Auto Clear.
                                          TRUE:Reset
                                          FALSE: not reset
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalSetm_PhyReset(bool resetInterLogic, bool resetReg);

//-----------------------------------------------------------------------------
/**
    @brief Configure the phy mode,This is used to isolate the PHY from outside logic to test it in standalone mode.

    @param[in]  refClkSel        configure the phy mode
                                 - cSetmPhyNormalMode:PHY is in normal mode
                                 - cSetmPhyIsolationMode:PHY is in isolation mode

    @return                      none
**/
//-----------------------------------------------------------------------------
void  HalSetm_ConfigPhyMode(SetmPhyMode_t phyMode);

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
void HalSetm_ConfigTxDataRateAndBusWidth(SetmTxDataRateSpeed rate, SetmBusWidth_t busWidth);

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
void HalSetm_ConfigTxGen(uint32_t genSel, bool txPreEmphasis, uint32_t preCursorRatio, bool txPostEmphasis, uint32_t postCursorRatio, bool txPeakAmplitudeCtrl, uint32_t peakAmplitudeDecreaseStep);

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
void  HalSetm_ConfigTxClock(bool enableClk500M, bool enableTxLane, bool enableTxdClkNt, SetmRateDiveded_t TxdClkNtSel);

//-----------------------------------------------------------------------------
/**
    @brief Configure the reference clock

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
void  HalSetm_ConfigRefClock(SetmRefClockSel_t refClkSel, SetmRefClockFreqSet_t refClkFreqSet);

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
void  HalSetm_ConfigTxSlewRate(uint32_t genSel, uint32_t txSlewCtrl0, uint32_t txSlewCtrl1, uint32_t enableTxSlewCtrlRate);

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
void  HalSetm_ConfigCalibrationTrigger(bool calStart,  uint32_t calBypass, bool enableCalCountMode, uint32_t calWithOutPreLoadVal);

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
void  HalSetm_ConfigPhyTest(bool enable, SetmTestPatternSel_t testMode);

//-----------------------------------------------------------------------------
/**
    @brief Configure Transmitter Polarity Invert control

    @param[in]  enable                    TRUE: Invert
                                          FALSE: Not Invert
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalSetm_EnableTransmitterPolarityInvert(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure the power mode

    @param[in]  powerMode        targeting pm mode to enter
                                 - cSetmPmDeepSleep:power down
                                 - cSetmPmActive:start power on sequence

    @return                      - cEcNoError:set succeed
                                 - cEcInvalidParameter: the input powerMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t  HalSetm_ConfigPowerMode(SetmPowerMode_t powerMode);

//-----------------------------------------------------------------------------
/**
    @brief Configure the port

    @param[in]  mode            determines how data is distributed across the PHYs.
                                - cSetmPhyUsedOneBus:All PHYs are used for one input bus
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
Error_t  HalSetm_PortSet(SetmPortModeSel_t mode, SetmPortSel_t portSel, SetmPortSizeSel_t portSizeSel, bool portSizeEnable);

//-----------------------------------------------------------------------------
/**
    @brief Get the PLL Ready for Tx. If this bit asserted, it means the PHY power-on sequence is finished

    @param[in]                   none

    @return     uint32_t         PLL status
                                 - 0:Pll not ready
                                 - 1:Pll ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsPllReady(void);

//-----------------------------------------------------------------------------
/**
    @brief check the test channel is ready or not ready to receive data

    @param[in]                   none

    @return     uint32_t         test channel status
                                 - 0:test channel not ready
                                 - 1:test channel ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsTestChReady(void);

//-----------------------------------------------------------------------------
/**
    @brief check the trace channel is ready or not ready to receive data

    @param[in]                   none

    @return     uint32_t         trace channel status
                                 - 0:trace channel not ready
                                 - 1:trace channel ready
**/
//-----------------------------------------------------------------------------
uint32_t HalSetm_IsTraceChReady(void);

#ifdef __cplusplus
}
#endif
