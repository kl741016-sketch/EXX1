//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file  SystemTimers.h
//! @brief System Timer Module. The timer module enables other modules to
//! register a timer. When the timer has expired a call-back function will
//! be called to execute the timer specific code.
//!
//=============================================================================

#include <stdbool.h>
#include <stdint.h>

//-----------------------------------------------------------------------------
//  Public data structure definitions and defines
//-----------------------------------------------------------------------------
// ------------Undef------------
#define MANUFACTURING_SELF_TEST (0)
#define DEVICE_DATA_MANAGEMENT  (0)
// -----------------------------
/**
 * System Timer Mode.
 */
typedef enum SystemTimerMode_t
{
    cSystemTimerModeContinuous,                    ///< The timer will execute every x ms.
    cSystemTimerModeSingleShot                     ///< The timer will only execute once.
} SystemTimerMode_t;

/**
 * This enumerator describes the available timers.
 */
typedef enum SystemTimer_t
{
    cSystemTimerInternal,                        ///< For SystemTimer internal usage only
    cSystemTimerPing,                            ///< Test
    cSystemTimerPong,                            ///< Test
#if (MANUFACTURING_SELF_TEST == FEATURE_SUPPORTED)
    cSystemTimerMstStateBypass,
#endif
#if (DEVICE_DATA_MANAGEMENT == FEATURE_SUPPORTED)
    cSystemTimerDdmSyncAll,                      ///< For DDM data syncronization to keep DDM data update periodically
#endif
    cSystemTimerTemparetureSample,
    cSystemTimerDumpTemperature,
    cSystemTimerWorkLoadLog,
    cSystemTimerSentinel                         ///< Sentinel; Marks last in list. DO NOT MOVE!
} SystemTimer_t;

/**
 *  System Timer Handler function. This call-back function is called by the system
 *  timer module when a timer has expired.
 */
typedef void (*SystemTimerHandlerPtr_t)(void);

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

/**
 *  Enables a 10 millisecond resolution timer on a specific priority.
 *
 *  @param[in ]  timer       Timer to be enabled
 *  @param[in ]  pHandler    Timer handler function
 *  @param[in ]  interval    Timer interval (in multiples of 100 ms)
 *  @param[in ]  timerMode   Timer mode: continuous, single shot
 *  @returns     nothing
 */
void SystemTimer_TimerEnable(SystemTimer_t timer, SystemTimerHandlerPtr_t pHandler,
                                            uint32_t interval, SystemTimerMode_t timerMode);

/**
 *  Disables a 10 millisecond resolution timer.
 *
 *  @param[in ]  timer       Timer to be disabled
 *  @returns     nothing
 */
void SystemTimer_TimerDisable(SystemTimer_t timer);

/**
 *  Is a 10 millisecond resolution timer running?
 *
 *  @param[in ]  timer    The timer's identifier
 *  @returns     True if the timer is running.
 */
bool SystemTimer_TimerIsTimerRunning(SystemTimer_t timer);
