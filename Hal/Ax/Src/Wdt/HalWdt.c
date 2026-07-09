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
//! @file   HalWdt.c
//! @brief  The Watchdog Timer module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "RegWdTimer.h"
#include "RegClockPll.h"
#include "RegApb.h"
#include "HalWdt.h"
#include "HalClock.h"
//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
static uint32_t wdtPrescaleTbl[5];

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

void HalWdt_PrescaleOneTimeInit(void)
{
    uint32_t clockApb = 0;
    uint32_t index;

    clockApb = HalClock_GetSysClock();

    for (index = 0; index < 5; index++)
    {
        wdtPrescaleTbl[index] = clockApb * 1000 / (64 << (2 * index));
    }
}

void HalWdt_Enable(bool en)
{
    rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT = en? 1 : 0;
}

Error_t HalWdt_SetInitialValue(uint32_t milliseconds)
{
    uint32_t idx;

    for (idx = 0; idx < sizeof(wdtPrescaleTbl) / sizeof(uint32_t); idx++)
    {
        if (milliseconds < (0xFFFF / wdtPrescaleTbl[idx]))
        {
            rSocWatchdogTimer.watchdogTimerControl.b.PR_SCL_SET = idx;
            rSocWatchdogTimer.watchdogTimerCounter = milliseconds * wdtPrescaleTbl[idx];

            return cEcNoError;
        }
    }

    return cEcOutOfRange;
}

Error_t HalWdt_Feed(uint32_t milliseconds)
{
    uint32_t prescale = wdtPrescaleTbl[rSocWatchdogTimer.watchdogTimerControl.b.PR_SCL_SET];

    if (milliseconds < (0xFFFF / prescale))
    {
        rSocWatchdogTimer.watchdogTimerCounter = milliseconds * prescale;

        return cEcNoError;
    }

    return cEcOutOfRange;
}

Error_t HalWdt_EnableCmpMode(uint32_t cmpMilliseconds, bool intrEn)
{
    uint32_t cmpCnt = cmpMilliseconds * wdtPrescaleTbl[rSocWatchdogTimer.watchdogTimerControl.b.PR_SCL_SET];

    if (cmpCnt > rSocWatchdogTimer.watchdogTimerCounter)
    {
        return cEcError;
    }

    rSocWatchdogTimer.watchdogTimerCompare = cmpCnt;
    if (intrEn)
    {
        rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_ALM_INTR = 1;
    }
    else
    {
        rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_ALM_INTR = 0;
    }

    return cEcNoError;
}

void HalWdt_EnableRebootMode(WdtRebootMode_t rebootMode)
{
    switch (rebootMode)
    {
        case cWdtNoRebootWithIntr:
            rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_REBOOT = 0;
            rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_TO_INTR = 1;
            break;

        case cWdtWarmReboot:
        default:
            rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_REBOOT = 1;
            rSocWatchdogTimer.watchdogTimerControl.b.EN_WDT_TO_INTR = 0;
            rClockAndPll.pcieResetControl.b.WDT_RST_SEL = 0;
            rApb.apbWarmResetControl1.b.WDT_RST_SEL = 0;
            break;
    }
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
