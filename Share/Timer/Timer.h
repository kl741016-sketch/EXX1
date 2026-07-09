// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
/***********************************************************************************
*
* @file Timer.h
*
* The Timer module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "TargetRef.h"
#include "HalTimer.h"
#include "HalIrq.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define KERNEL_TIMER        (cTimerId1)
#define KERNEL_TIMER2       (cTimerId2)
#define KERNEL_TIMER3       (cTimerId3)
#define KERNEL_TIMER4       (cTimerId4)

//-----------------------------------------------------------------------------
/**
    Waits until the given expression is TRUE or until the timeout period has expired.

    @param[in]  expression    expression
    @param[in]  timeOutUsec   time out period in microseconds
    @param[in]  debugOutput   true if debug output needs to be done; false otherwise
    @param[out] pTimedOut     (bool*) true when the timeout period has expired.
                              This parameter is optional and may be NULL.
    @return     void
**/
//-----------------------------------------------------------------------------
#define Timer_WaitUntil(expression, timeOutUsec, pTimedOut)       do\
{                                                                   \
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();              \
                                                                    \
    if ((pTimedOut) != NULL)                                        \
    {                                                               \
        *((bool*)(pTimedOut)) = false;                              \
    }                                                               \
                                                                    \
    while (!(expression))                                           \
    {                                                               \
        if (HalTimer_GetElapsedTimeUsec(tick) > (timeOutUsec))      \
        {                                                           \
            if ((pTimedOut) != NULL)                                \
            {                                                       \
                *((bool*)(pTimedOut)) = true;                       \
            }                                                       \
            break;                                                  \
        }                                                           \
    }                                                               \
}while(0)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-time initialization of timer.

    @details
            - Set up the periodic timer-0 for kernel.
            - Set up the delay counter timer-1

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Register timer sub-ISR per specific timer.

    @param[in]  timerId     Timer ID
    @param[in]  irqHandler  Timer ISR

    @return     Error_t     Error code
**/
//-----------------------------------------------------------------------------
Error_t Timer_ResigsterIsr(TimerId_t timerId, IrqHandler_t irqHandler);

//-----------------------------------------------------------------------------
/**
    @brief Timer interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_IrqHandler(uint32_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Setting the timer2 clock.

    @param[in]  clock_time   clock (sec)

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer2Clk(uint32_t clock_time);

//-----------------------------------------------------------------------------
/**
    @brief Timer3 interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_Timer3IrqHandler(uint32_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Setting the timer3 clock.

    @param[in]  clock_time   clock (sec)

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer3Clk(void);

//-----------------------------------------------------------------------------
/**
    @brief Timer4 interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_Timer4IrqHandler(uint32_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Setting the timer4 clock.

    @param[in]  clock_time   clock (sec)

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer4Clk(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
     @brief Handler for periodic timer (1 Second)

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_TimerHandlerPeriodic1S(uint32_t irqId);
