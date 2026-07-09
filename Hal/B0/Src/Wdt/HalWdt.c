//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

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
    for (uint32_t i = 0; i < sizeof(wdtPrescaleTbl) / sizeof(uint32_t); i++)
    {
        if (milliseconds < (0xFFFF / wdtPrescaleTbl[i]))
        {
            rSocWatchdogTimer.watchdogTimerControl.b.PR_SCL_SET = i;
            rSocWatchdogTimer.watchdogTimerCounter = milliseconds * wdtPrescaleTbl[i];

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
