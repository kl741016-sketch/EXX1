/*******************************************************************************//**
 *
 *  @file        TimerMultiplexer_C0.c
 *
 *  Timer Multiplexer: share a common timer source and multiplex into more timers
 *
 ***********************************************************************************/
//-----------------------------------------------------------------------------
//
// Copyright (c) 2011-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

/***********************************************************************************
 *                                                                                 *
 *  Dependencies                                                                   *
 *                                                                                 *
 ***********************************************************************************/
#include "Kernel.h"
#include "Mathematics.h"
#include "TimerMultiplexer.h"

#define ULLONG_MAX   0xffffffffffffffffULL ///< maximum value for an object of type unsigned long int

/***********************************************************************************
 *                                                                                 *

 *  Local Type Definitions                                                         *
 *                                                                                 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                 *
 *  Function ProtoTypes                                                            *
 *                                                                                 *
 ***********************************************************************************/

static void UpdateSubscription(TimerMultiplexer_t* pTimerMultiplexer, uint64_t timeStamp);
static ATTR_ALWAYS_INLINE uint64_t GetTimeDifference(uint64_t timeStamp1, uint64_t timeStamp2);

/***********************************************************************************
 *                                                                                 *
 *  Variable Instantiations                                                        *
 *                                                                                 *
 ***********************************************************************************/
static const uint64_t cTimerInvalidTime = ULLONG_MAX; ///< The maximum value of an unsigned long long, nobody should ever want a delay that long.

/***********************************************************************************
 *                                                                                 *
 *   Public Functions                                                              *
 *                                                                                 *
 ***********************************************************************************/

void _TimerMultiplexerOnTimerExpired(const TimerMultiplexerTimer_t* pTimer, TimerMultiplexer_t* pTimerMultiplexer)
{
    uint32_t timerIndex;
    uint64_t nextRemainingTime = cTimerInvalidTime;
    uint64_t currentTimeStamp = Kernel_GetTimeMsec();

    pTimerMultiplexer->nextExpiryTimeStampValid = false;

    for (timerIndex = 0; timerIndex < pTimerMultiplexer->numberOfTimers; timerIndex++)
    {
        if (pTimer->enabled)
        {
            uint64_t RemainingTime = pTimer->expiryTimeStamp - currentTimeStamp;

            if (RemainingTime == 0)
            {
                pTimerMultiplexer->pOnTimerExpired(timerIndex);
            }
            else if (RemainingTime < nextRemainingTime)
            {
                nextRemainingTime = RemainingTime;
            }
        }

        pTimer++;
    }

    if (nextRemainingTime != cTimerInvalidTime)
    {
        UpdateSubscription(pTimerMultiplexer, currentTimeStamp + nextRemainingTime);
    }
}

void _TimerMultiplexerEnableTimer(TimerMultiplexerTimer_t* pTimer, TimerMultiplexer_t* pTimerMultiplexer, uint32_t Timer, uint64_t Timestamp)
{
    pTimer[Timer].expiryTimeStamp   = RoundUp64BitsToNextMultipleBoundary(Timestamp, pTimerMultiplexer->resolution);

    BEGIN_CS

    if (!pTimer[Timer].enabled)
    {
        pTimerMultiplexer->numberOfActiveTimers++;
    }

    pTimer[Timer].enabled = true;

    END_CS

    UpdateSubscription(pTimerMultiplexer, pTimer[Timer].expiryTimeStamp);
}

bool _TimerMultiplexerIsTimerEnabled(const TimerMultiplexerTimer_t* pTimer, uint32_t Timer)
{
    return pTimer[Timer].enabled;
}

uint64_t _TimerMultiplexerGetRemainingTime(const TimerMultiplexerTimer_t* pTimer, uint32_t Timer)
{
    uint64_t RemainingTime = 0;

    if (pTimer[Timer].enabled)
    {
        RemainingTime = pTimer[Timer].expiryTimeStamp - Kernel_GetTimeMsec();
    }

    return RemainingTime;
}

/***********************************************************************************
 *                                                                                 *
 *   Private Functions                                                             *
 *                                                                                 *
 ***********************************************************************************/

/**
 *  Given a specific timer-multiplexer and a Timestamp, check if the Timestamp is closer
 *  in time than the current first expiring timer, and update accordingly if required.
 *  Sends a request to the timer-multiplexer's source if required.
 *
 *  @param  pTimerMultiplexer    [in] Information of the specific timer multiplexer
 *  @param  timeStamp            [in] The given Timestamp
 *  @return nothing
 */
void UpdateSubscription(TimerMultiplexer_t* pTimerMultiplexer, uint64_t timeStamp)
{
    uint64_t remainingTimeBeforeNextTimerExpiry;
    uint64_t currentTimeStamp = Kernel_GetTimeMsec();
    uint64_t interval = GetTimeDifference(currentTimeStamp, timeStamp);

    // pTimerMultiplexer->nextExpiryTimeStamp may be read/written from different priorities
    BEGIN_CS
    remainingTimeBeforeNextTimerExpiry = GetTimeDifference(currentTimeStamp, pTimerMultiplexer->nextExpiryTimeStamp);
    if ((interval < remainingTimeBeforeNextTimerExpiry) || !pTimerMultiplexer->nextExpiryTimeStampValid)
    {
        pTimerMultiplexer->nextExpiryTimeStampValid = true;
        pTimerMultiplexer->nextExpiryTimeStamp = timeStamp;
        END_CS
        pTimerMultiplexer->pOnSubscriptionRequest(pTimerMultiplexer->nextExpiryTimeStamp);
    }
    else
    {
        END_CS
    }
}

/**
 * Calculates the difference between to timeStamps
 *
 * @param[in] timeStamp1        the first  timeStamp from which to calculate the difference
 * @param[in] timeStamp2        the second timeStamp to which to calculate the difference
 * @return    the time difference between timeStamp1 and timeStamp2. 0 if timeStamp2 was before timeStamp1.
 */
uint64_t GetTimeDifference(uint64_t timeStamp1, uint64_t timeStamp2)
{
    return (timeStamp2 > timeStamp1) ? timeStamp2 - timeStamp1 : 0;
}
