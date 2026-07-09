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
* @file HalPadCtrl.c
*
* The Pad Control module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalPadCtrl.h"
#include "RegPadCtrl.h"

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

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Set Pad Flt Mode

    @param[in]  fltMode      set deglitch filter mode for Pad.
                             Active high, to enable deglitch circuitry
                             FLT_SEL[1:0] = 00 - Normal mode, no deglitch filter
                             FLT_SEL[1:0] = 01 - 10ns spike filter
                             FLT_SEL[1:0] = 10 - 50ns spike filter
                             FLT_SEL[1:0] = 11 - not allowed
    @return     None
**/
//-----------------------------------------------------------------------------
void HalPad_SelectPadFltMode(PadFltModeSel_t fltMode)

{
    rPadControls.padControl.b.FLT_SEL = fltMode;
}

//-----------------------------------------------------------------------------
/**
    @brief Configrate Pad Pin.

    @param[in]  pad        specifies the pin bit to be Configrated.
    @param[in]  ledbMode      set Ledb Mode for the selected bit.
    @param[in]  vilhMode      set Vilh Mode for the selected bit.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPad_PadConfigration(PadSel_t pad,PadLedbSinkingCurrentModeSel_t ledbMode, PadVilhModeSel_t vilhMode)
{
    if (ledbMode != cPadLedbHighSinkingCurrentMode)
    {
        rPadControls.padControl.all |= (1 << (pad+1));            // Low Sinking Current, 6mA at 0.4V
    }
    else
    {
        rPadControls.padControl.all &= ~(1 << (pad+1));           // High Sinking Current, 20mA at 0.4V
    }

    if (ledbMode != cPadNormalVilhMode)
    {
        rPadControls.padControl.all |= (1 << (pad));              // HigherVilhMode
    }
    else
    {
        rPadControls.padControl.all &= ~(1 << (pad));             // NormalVilhMode
    }
}
