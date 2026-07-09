// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//!
//! @file   HalWdt.h
//! @brief  The Watchdog Timer module APIs header file.
//!
//=============================================================================

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "RegWdTimer.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief watchdog reboot mode
typedef enum
{
    cWdtNoRebootWithIntr = 0,       ///< No reboot, but generate TO interrupt
    cWdtWarmReboot,                 ///< Warm reboot after TO
} WdtRebootMode_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

/**
 *  @brief Inits pre-scale counter of Watchdog timer.
 */
void HalWdt_PrescaleOneTimeInit(void);

/**
 *  @brief Enable Watchdog timer.
 *
 *  @param[in]  en            Enable or Disable watchdog timer
 */
void HalWdt_Enable(bool en);

/**
 *  @brief Set initial value of Watchdog timer.
 *
 *  @param[in]  milliseconds  Initial value in milliseconds
 *  @return     Error_t       cEcOutOfRange: exceed the maximum interval
 *                            cEcNoError: No Error
 */
Error_t HalWdt_SetInitialValue(uint32_t milliseconds);

/**
 *  @brief Feed Watchdog timer.
 *
 *  @param[in]  milliseconds  Fed value in milliseconds
 *  @return     Error_t       cEcOutOfRange: exceed the maximum interval
 *                            cEcNoError: No Error
 */
Error_t HalWdt_Feed(uint32_t milliseconds);

/**
 *  @brief Enable compare mode of Watchdog timer.
 *
 *  @param[in]  cmpMilliseconds   compare value in milliseconds
 *  @param[in]  intrEn            Enable or Disable compare alarm interrupt
 *  @return     Error_t           cEcError: Invalid compare value, exceed initial value
                                  cEcNoError: No Error
 */
Error_t HalWdt_EnableCmpMode(uint32_t cmpMilliseconds, bool intrEn);

/**
 *  @brief Configure reboot mode of Watchdog timer.
 *
 *  @param[in]  rebootMode    Reboot mode
 */
void HalWdt_EnableRebootMode(WdtRebootMode_t rebootMode);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Get interrupt status of Watchdog timer.
 *
 *  @return     interrupt           BIT0: Alarm interrupt for compare mode
 *                                  BIT1: Timeout interrupt for expired
 *                                  BIT2: Rebooted status
 */
ATTR_ALWAYS_INLINE static uint32_t HalWdt_GetIntrStatus(void)
{
    return rSocWatchdogTimer.watchdogTimerIntrStatus.all;
}

/**
 *  @brief Clear interrupt status of Watchdog timer.
 *
 *  @param[in]  interrupt           BIT0: Alarm interrupt for compare mode
 *                                  BIT1: Timeout interrupt for expired
 *                                  BIT2: Rebooted status
 */
ATTR_ALWAYS_INLINE static void HalWdt_ClearIntrStatus(uint32_t interrupt)
{
    rSocWatchdogTimer.watchdogTimerIntrStatus.all = interrupt;
}

#ifdef __cplusplus
}
#endif
