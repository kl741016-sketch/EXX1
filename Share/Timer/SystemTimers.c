/*******************************************************************************//**
 *
 *  @file        SystemTimers.c
 *
 *  System Timer Module. The timer module enables other modules to register a
 *  timer. When the timer has expired a call-back function will be called to
 *  execute the timer specific code.
 *
 ***********************************************************************************/
//-----------------------------------------------------------------------------
//
// Copyright (c) 2004 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Kernel.h"
#include "SystemTimers.h"
#include "TimerMultiplexer.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/**
 *  System Timer data structure. This structure is used to store the settings
 *  of a timer.
 */
typedef struct Timer_t
{
    SystemTimerHandlerPtr_t  pHandler;     ///< Timer handler function
    uint32_t                 interval;     ///< Time interval (in ms)
    bool                     singleShot;   ///< When True the timer is disabled when expired
} Timer_t;

/**
 *  System Timer Information data structure. This structure contains all ms timers
 *  and timer relevant information.
 */
typedef struct SystemTimerInfo_t
{
    Timer_t  timer[cSystemTimerSentinel];   ///< timers
} SystemTimerInfo_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

static void OnTimerExpired(uint32_t timerIndex);
static void OnTimerSubscriptionRequest(uint64_t timeStamp);
static void OnTimerInactive(void);
static void OnTimerSourceExpired(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

static SystemTimerInfo_t systemTimerInfo;       ///< System Timer Information

//-----------------------------------------------------------------------------
//  Public functions
//-----------------------------------------------------------------------------

/**
 * Instantiate the multi-client 1 ms accuracy timer
 */
InstantiateTimerMultiplexer(systemTimer, cSystemTimerSentinel, 1,
                            OnTimerExpired, OnTimerSubscriptionRequest);

/***********************************************************************************
 *                                                                                 *
 *   Public Functions                                                              *
 *                                                                                 *
 ***********************************************************************************/

void SystemTimer_TimerEnable(SystemTimer_t timer, SystemTimerHandlerPtr_t pHandler, uint32_t interval, SystemTimerMode_t timerMode)
{
    if(timer < cSystemTimerSentinel)
    {
        uint64_t currentTimeStamp = Kernel_GetTimeMsec();

        systemTimerInfo.timer[timer].pHandler   = pHandler;
        systemTimerInfo.timer[timer].interval   = interval;
        systemTimerInfo.timer[timer].singleShot = (timerMode == cSystemTimerModeSingleShot);

        TimerMultiplexerEnableTimer(systemTimer, timer, currentTimeStamp + interval);

        TimerMultiplexerSubscribeToInactivity(systemTimer, (OnTimerMultiplexerInactivePtr)&OnTimerInactive);
    }
}

void SystemTimer_TimerDisable(SystemTimer_t timer)
{
    if(timer < cSystemTimerSentinel)
    {
        TimerMultiplexerDisableTimer(systemTimer, timer);
    }
}

bool SystemTimer_TimerIsTimerRunning(SystemTimer_t timer)
{
    bool ret = false;
    if(timer < cSystemTimerSentinel)
    {
        ret = TimerMultiplexerIsTimerRunning(systemTimer, timer);
    }

    return ret;
}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------

/**
 *  Called when a specific client from the millisecond timer-multiplexer has expired
 *
 *  @param[in]  timerIndex   The client's identification
 *  @returns    nothing
 *
 */
void OnTimerExpired(uint32_t timerIndex)
{
    if (systemTimerInfo.timer[timerIndex].singleShot)
    {
        TimerMultiplexerDisableTimer(systemTimer, timerIndex);
    }
    else
    {
        TimerMultiplexerEnableTimer(systemTimer, timerIndex, TimerMultiplexerGetExpiryTimestamp(systemTimer, timerIndex) + systemTimerInfo.timer[timerIndex].interval);
    }

    systemTimerInfo.timer[timerIndex].pHandler();
}

/**
 *  Called when the millisecond timer-multiplexer's source needs to be reprogrammed.
 *
 *  @param[in]  timeStamp   new time stamp
 *  @returns nothing
 */
void OnTimerSubscriptionRequest(uint64_t timeStamp)
{
    Kernel_ProgramTimer(timeStamp, OnTimerSourceExpired);
}

/**
 *  Called when the millisecond timer-multiplexer is inactive
 *
 *  @returns  nothing
 */
void OnTimerInactive(void)
{
    Kernel_ProgramTimer((uint64_t)0, NULL);
}

/**
 *  Called when the ms timer-multiplexer's source has expired
 *
 *  @returns nothing
 */
void OnTimerSourceExpired(void)
{
    TimerMultiplexerOnTimerExpired(systemTimer);
}
