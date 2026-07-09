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
* @file HalPadCtrl.h
*
* <Pure HAL API definition for Pad HW control>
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
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// FLT_SEL for Deglitch Circuitry
typedef enum
{
    cPadNormalMode = 0,                         ///< Normal mode, no deglitch filter
    cPad10nsSpikeFilter,                        ///< 10ns spike filter
    cPad50nsSpikeFilter,                        ///< 50ns spike filter
    cPadModeEnd
} PadFltModeSel_t;

typedef enum
{
    cPadSdaScl0 = 0,                            ///< Pad_SDA_SCL_0
    cPadClkreqRstn0 = 2,                        ///< Pad_CLKREQ_RSTN0
    cPadSdaScl1Smbalert = 4,                    ///< Pad_SDA_SCL_1_SMBALERT
    cPadClkreqRstn1 = 6,                        ///< Pad_CLKREQ_RSTN1
    cPadTx = 8,                                 ///< Pad_TX
    cPadRx = 10,                                ///< Pad_RX
    cPadGpio11 = 12                             ///< Pad_GPIO11
} PadSel_t;

typedef enum
{
    cPadLedbHighSinkingCurrentMode = 0,         ///< LEDB = 0,High Sinking Current, 20mA at 0.4V
    cPadLedbLowSinkingCurrentMode               ///< LEDB = 1,Low Sinking Current, 6mA at 0.4V
} PadLedbSinkingCurrentModeSel_t;

typedef enum
{
    cPadNormalVilhMode  = 0,                    ///< HI_VILH_EN = 0,Normal VIL/VIH for 0-1.8V input voltage
    cPadHigherVilhMode                          ///< HI_VILH_EN = 1,Higher VIL/VIH for 0-3.3V input voltage
} PadVilhModeSel_t;

//-----------------------------------------------------------------------------
/**
    @brief Set Pad Flt Mode

    @param[in]  fltMode      set deglitch filter mode for Pad.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPad_SelectPadFltMode(PadFltModeSel_t fltMode);
//-----------------------------------------------------------------------------
/**
    @brief Configrate Pad.

    @param[in]  Pad           specifies the pin bit to be Configrated.
    @param[in]  ledbMode      set Ledb Mode for the selected bit.
    @param[in]  vilhMode      set Vilh Mode for the selected bit.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPad_PadConfigration(PadSel_t pad,PadLedbSinkingCurrentModeSel_t ledbMode, PadVilhModeSel_t vilhMode);

#ifdef __cplusplus
}
#endif
