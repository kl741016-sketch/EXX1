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
    if(ledbMode != cPadLedbHighSinkingCurrentMode)
    {
        rPadControls.padControl.all |= (1 << (pad+1));            // Low Sinking Current, 6mA at 0.4V
    }
    else
    {
        rPadControls.padControl.all &= ~(1 << (pad+1));           // High Sinking Current, 20mA at 0.4V
    }

    if(ledbMode != cPadNormalVilhMode)
    {
        rPadControls.padControl.all |= (1 << (pad));              // HigherVilhMode
    }
    else
    {
        rPadControls.padControl.all &= ~(1 << (pad));             // NormalVilhMode
    }
}
