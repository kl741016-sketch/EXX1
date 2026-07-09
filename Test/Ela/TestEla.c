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

//=============================================================================
//!
//! @file   TestEla.c
//! @brief  The ELA test module routines.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "HalIpcc.h"
#include "HalMcod.h"

//-----------------------------------------------------------------------------
// Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Macros Definitions
//-----------------------------------------------------------------------------
#define AUX_DEBUG_QUALIFIRER_VALUE      (15)
#define AUX_MONITOR_BLK_COUNT           (5)
#define AUX_MONITOR_BUS_COUNT           (3)

//-----------------------------------------------------------------------------
// Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Function Declarations
//-----------------------------------------------------------------------------
static void SetAuxMonQual(uint32_t debugQualiferValue);

//-----------------------------------------------------------------------------
// Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Function Definitions
//-----------------------------------------------------------------------------

void Ela_McAuxTest(void)
{
    uint32_t i, j;

    SetAuxMonQual(AUX_DEBUG_QUALIFIRER_VALUE);

    for (i = 0; i <= AUX_MONITOR_BLK_COUNT; i++)
    {
        HalIpcc_SetMontiorBlk(i);

        for (j = 0; j <= AUX_MONITOR_BUS_COUNT; j++)
        {
          HalIpcc_SetMontiorBus(j);
          Debug_Log(cLogMonitor, cLogInfo, ("R0xF3500158 = 0x%08X\n", HalIpcc_GetDebugCtrlSignal()));
        }
    }
}

//-----------------------------------------------------------------------------
// Private Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Set Aux monitor qualifier
 *
 *  @param[in]  debugQualiferValue     The value to be set for Aux monitor qualifier.
 */
void SetAuxMonQual(uint32_t debugQualiferValue)
{
    Debug_Log(cLogMonitor, cLogInfo, ("Set Aux Monitor Qualifier, value = 0x%08X\n",debugQualiferValue));
    HalMcod_SetDebugQualifier(debugQualiferValue);
}
