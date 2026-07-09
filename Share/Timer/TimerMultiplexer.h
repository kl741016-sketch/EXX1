//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief  Header file for Timer Multiplexer
//!
//=============================================================================
#include "HalCpu.h"
#include <stdbool.h>
#include <stdint.h>

/********************************************************************************
 *                                                                              *
 *  Public Type Definitions                                                     *
 *                                                                              *
 ********************************************************************************/

/**
 *  Timer client expired callback function type definition.
 *
 *  @param    ExpiredTimer [in] The timer that has expired
 */
typedef void (*OnTimerClientExpiredPtr)(uint32_t expiredTimer);

/**
 *  Timer subscription request function type definition.
 *  Called when the timer-multiplexer's source needs to be reprogrammed
 *
 *  @param    TimeStamp [in] The time at which the timer should expire
 */
typedef void (*OnUpdateTimerMultiplexerSourcePtr)(uint64_t timeStamp);

/**
 *  Timer Multiplexer inactivity function type definition.
 *  Called when the timer-multiplexer becomes inactive.
 *
 */
typedef void (*OnTimerMultiplexerInactivePtr)(void);

/**
 *  Information of all clients from this timer-multiplexer
 */
typedef struct TimerMultiplexerTimer_t
{
    bool     enabled;            ///< True if the timer is enabled
    uint64_t expiryTimeStamp;    ///< TimeStamp of the next timer expiry
} TimerMultiplexerTimer_t;

/**
 *  Information of from this timer-multiplexer
 */
typedef struct TimerMultiplexer_t
{
    uint64_t                            nextExpiryTimeStamp;         ///< ExpiryTimeStamp of the next expiring timer from this timer-multiplexer
    bool                                nextExpiryTimeStampValid;    ///< True if NextExpiryTimeStamp contains a valid TimeStamp. False if no timer is enabled.
    uint32_t                            numberOfTimers;              ///< The number of clients in the timer-multiplexer
    uint64_t                            resolution;                  ///< The resolution in us. All ExpiryTimeStamps are rounded to a multiple of this.
    uint32_t                            numberOfActiveTimers;        ///< The amount of active timers in the multiplexer
    OnTimerClientExpiredPtr             pOnTimerExpired;             ///< Called when a specific Client has expired
    OnUpdateTimerMultiplexerSourcePtr   pOnSubscriptionRequest;      ///< Called when the timer-multiplexer's source needs to be reprogrammed
    OnTimerMultiplexerInactivePtr       pOnTimerMultiplexerInactive; ///< Called when the timer multiplexer becomes inactive.
} TimerMultiplexer_t;

/**
 *  Macro to instantiate the local timer-multiplexer variables
 *  @param Name               [In] Name of the TimerMultiplexer
 *  @param NumberOfTimers     [In] Number of timers (clients) in this Multiplexer
 *  @param Resolution         [In] Resolution of this Multiplexer. Used to reduce the overhead.
 *  @param pTimerExpired      [In] Function that is called when the one or more timers is/are expired
 *  @param pTimerSubscription [In] Each Multiplexer has a timer source, to which it indicates at what timestamp it needs to be triggered. This function is called when the multiplexer needs to make a new request to its source
 */
#define InstantiateTimerMultiplexer(Name, NumberOfTimers, Resolution, pTimerExpired, pTimerSubscription) \
    static TimerMultiplexerTimer_t  _##Name##Timer[NumberOfTimers];                                      \
    static TimerMultiplexer_t       _##Name##TimerMultiplexer = {0, false, NumberOfTimers, Resolution, 0, pTimerExpired, pTimerSubscription, NULL}

/********************************************************************************
 *                                                                              *
 *  Public Function Definitions                                                 *
 *                                                                              *
 ********************************************************************************/
/**
 *  Called when the first expiring timer has expired
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 */
#define TimerMultiplexerOnTimerExpired(Name) \
        _TimerMultiplexerOnTimerExpired(_##Name##Timer, &_##Name##TimerMultiplexer)

/**
 *  Called when the first expiring timer has expired. Do not use directly.
 *
 *  @param    pTimer            [in] The TimerMultiplexer timer information
 *  @param    pTimerMultiplexer [in] The TimerMultiplexer information
 */
void _TimerMultiplexerOnTimerExpired(const TimerMultiplexerTimer_t* pTimer, TimerMultiplexer_t* pTimerMultiplexer);

/**
 *  Enable the given timer
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 *  @param    Timestamp [in] Timestamp
 */
#define TimerMultiplexerEnableTimer(Name, TimerId, Timestamp) \
        _TimerMultiplexerEnableTimer(_##Name##Timer, &_##Name##TimerMultiplexer, (uint32_t) TimerId, Timestamp)

/**
 *  Enable the given timer. Do not use directly.
 *
 *  @param    pTimer            [in] The TimerMultiplexer timer information
 *  @param    pTimerMultiplexer [in] The TimerMultiplexer information
 *  @param    TimerId           [in] The timer's identifier
 *  @param    Timestamp         [in] Timestamp
 */
void _TimerMultiplexerEnableTimer(TimerMultiplexerTimer_t* pTimer, TimerMultiplexer_t* pTimerMultiplexer, uint32_t TimerId, uint64_t Timestamp);

/**
 *  Test if the given timer is enabled.
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 *  @return   Whether the timer is enabled.
 */
#define TimerMultiplexerIsTimerEnabled(Name, TimerId) \
        _TimerMultiplexerIsTimerEnabled(_##Name##Timer, (uint32_t) TimerId)

/**
 *  Test if the given timer is enabled. Do not used directly.
 *
 *  @param    TimerId   [in] The timer's identifier
 *  @return   Whether the timer is enabled.
 */
bool _TimerMultiplexerIsTimerEnabled(const TimerMultiplexerTimer_t* pTimer, uint32_t TimerId);

/**
 *  Disable the given timer
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 */
#define TimerMultiplexerDisableTimer(Name, TimerId) \
        _TimerMultiplexerDisableTimer(_##Name##Timer, &_##Name##TimerMultiplexer, (uint32_t) TimerId)

/**
 *  Disable the given timer. Do not use directly.
 *
 *  @param    pTimer                [in] The TimerMultiplexer timer information
 *  @param    pTimerMultiplexer     [in] The TimerMultiplexer
 *  @param    TimerId               [in] The timer's identifier
 */
static ATTR_ALWAYS_INLINE void _TimerMultiplexerDisableTimer(TimerMultiplexerTimer_t* pTimer, TimerMultiplexer_t* pTimerMultiplexer, uint32_t TimerId)
{
    BEGIN_CS

    if (pTimer[TimerId].enabled)
    {
        pTimerMultiplexer->numberOfActiveTimers--;
    }
    pTimer[TimerId].enabled = false;

    if ((pTimerMultiplexer->numberOfActiveTimers == 0) && (pTimerMultiplexer->pOnTimerMultiplexerInactive != NULL))
    {
        pTimerMultiplexer->nextExpiryTimeStampValid = false;
        pTimerMultiplexer->pOnTimerMultiplexerInactive();
        pTimerMultiplexer->pOnTimerMultiplexerInactive = NULL;
    }

    END_CS
}

/**
 *  Subscribe to the 'inactivity' of the Timer Multiplexer. This means that the
 *  callback will be called whenever no Timers are active in the timer multiplexer anymore.
 *
 *  @param    Name                          [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    pOnTimerMultiplexerInactive   [in] The callback that should be called when the timer multiplexer is/becomes inactive.
 */
#define TimerMultiplexerSubscribeToInactivity(Name, pOnTimerMultiplexerInactive) \
        _TimerMultiplexerSubscribeToInactivity(&_##Name##TimerMultiplexer, pOnTimerMultiplexerInactive)

/**
 *  Subscribe to the 'inactivity' of the Timer Multiplexer. This means that the
 *  callback will be called whenever no Timers are active in the timer multiplexer anymore.
 *
 *  @param    pTimerMultiplexer             [in] The TimerMultiplexer
 *  @param    pOnTimerMultiplexerInactive   [in] The timer's identifier
 */
static ATTR_ALWAYS_INLINE void _TimerMultiplexerSubscribeToInactivity(TimerMultiplexer_t* pTimerMultiplexer, OnTimerMultiplexerInactivePtr pOnTimerMultiplexerInactive)
{
    if (pTimerMultiplexer->numberOfActiveTimers == 0)
    {
        pOnTimerMultiplexerInactive();
    }
    else
    {
        pTimerMultiplexer->pOnTimerMultiplexerInactive = pOnTimerMultiplexerInactive;
    }
}

/**
 *  Gets the amount of active timers for a timer multiplexer
 *
 *  @param    Name                          [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 */
#define TimerMultiplexerGetNumberOfActiveTimers(Name) \
        _TimerMultiplexerGetNumberOfActiveTimers(&_##Name##TimerMultiplexer)

/**
 *  Gets the amount of active timers for a timer multiplexer
 *
 *  @param    pTimerMultiplexer [in] The TimerMultiplexer
 *  @return   The amount of active timers for this timer multiplexer.
 */
static ATTR_ALWAYS_INLINE uint32_t _TimerMultiplexerGetNumberOfActiveTimers(const TimerMultiplexer_t* pTimerMultiplexer)
{
    return pTimerMultiplexer->numberOfActiveTimers;
}

/**
 *  Gets the number of 10 milliseconds before the timer expires.
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 *  @return   The remaining time.
 */
#define TimerMultiplexerGetRemainingTime(Name, TimerId) \
        _TimerMultiplexerGetRemainingTime(_##Name##Timer, (uint32_t) TimerId)

/**
 *  Gets the number of 10 milliseconds before the timer expires. Do not use directly.
 *
 *  @param    pTimer    [in] The TimerMultiplexer timer information
 *  @param    timerId   [in] The timer's identifier
 *  @return   The remaining time.
 */
uint64_t _TimerMultiplexerGetRemainingTime(const TimerMultiplexerTimer_t* pTimer, uint32_t timerId);

/**
 *  Checks if the timer is still running
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 *  @return   true if the timer is still running.
 */
#define TimerMultiplexerIsTimerRunning(Name, TimerId) \
    _TimerMultiplexerIsTimerRunning(_##Name##Timer, (uint32_t) TimerId)

/**
 *  Checks if the timer is still running. Do not use directly.
 *
 *  @param    pTimer    [in] The TimerMultiplexer timer information
 *  @param    timerId   [in] The timer's identifier
 *  @return   true if the timer is still running.
 */
static ATTR_ALWAYS_INLINE bool _TimerMultiplexerIsTimerRunning(const TimerMultiplexerTimer_t* pTimer, uint32_t timerId)
{
    return pTimer[timerId].enabled;
}

/**
 *  Gets the expiry timestamp. If the timer is not running, it returns the expiry timestamp
 *  of the last run.
 *
 *  @param    Name      [in] Name of the TimerMultiplexer, as declared in InstantiateTimerMultiplexer
 *  @param    TimerId   [in] The timer's identifier
 *  @return   The last expiry TimeStamp
 */
#define TimerMultiplexerGetExpiryTimestamp(Name, TimerId) \
    _TimerMultiplexerGetExpiryTimestamp(_##Name##Timer, (uint32_t) TimerId)

/**
 *  Gets the expiry timestamp. If the timer is not running, it returns the expiry timestamp
 *  of the last run. Do not use directly.
 *
 *  @param    pTimer    [in] The TimerMultiplexer timer information
 *  @param    timerId   [in] The timer's identifier
 *  @return   The last expiry TimeStamp
 */
static ATTR_ALWAYS_INLINE uint64_t _TimerMultiplexerGetExpiryTimestamp(const TimerMultiplexerTimer_t* pTimer, uint32_t timerId)
{
    return pTimer[timerId].expiryTimeStamp;
}
