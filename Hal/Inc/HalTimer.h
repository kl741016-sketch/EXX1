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
/***********************************************************************************
*
* @file HalTimer.h
*
* The Timer module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalCpu.h"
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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief The identify of timer
typedef enum
{
    cTimerId1    = 1,           ///< Timer1
    cTimerId2,                  ///< Timer2
    cTimerId3,                  ///< Timer3
    cTimerId4,                  ///< Timer4
    cNumberOfTimers             ///< Number of Timers
} TimerId_t;

/// @brief The type of timer
typedef enum
{
    cTimerOneShot       = 0,    ///< one shot timer
    cTimerCycle,                ///< re-triggerable at End-Count pulse
    cTimerTriggerLimited,       ///< start on internal signals selected by TRIGGER-SOURCE bits,  re-triggerable after end-count pulse
    cTimerTriggerUnlimited      ///< Start on internal signals selected by TRIGGER-SOURCE bits,
} TimerType_t;                  ///< re-triggerable at any time during count or after end-count pulse.

/// @brief timer trigger source
typedef enum
{
    cTimer1TriggerCnt2End       = 0x0,    ///< counter 2 end count      ///< timer1 trigger source
    cTimer1TriggerCnt3End       = 0x1,    ///< counter 3 end count
    cTimer1TriggerPcieDmaInt0   = 0x3,    ///< PCIe DMA interrupt 0
    cTimer1TriggerPcieDmaInt1   = 0x4,    ///< PCIe DMA interrupt 1
    cTimer1TriggerPcieDmaInt2   = 0x5,    ///< PCIe DMA interrupt 2
    cTimer1TriggerNvmeInt       = 0x9,    ///< NVMe interrupt
    cTimer1TriggerAonBlockInt   = 0xD,    ///< Always-On block interrupt
    cTimer1TriggerNfcInt        = 0xE,    ///< NAND Flash Conntroller interrupt

    cTimer2TriggerCnt3End       = 0x0,    ///< counter 3 end count      ///< timer2 trigger source
    cTimer2TriggerCnt4End       = 0x1,    ///< counter 4 end count
    cTimer2TriggerPcieDmaInt0   = 0x2,    ///< PCIe DMA interrupt 0
    cTimer2TriggerPcieDmaInt1   = 0x3,    ///< PCIe DMA interrupt 1
    cTimer2TriggerPcieDmaInt2   = 0x4,    ///< PCIe DMA interrupt 2
    cTimer2TriggerNvmeInt       = 0x8,    ///< NVMe interrupt
    cTimer2TriggerAonBlockInt   = 0xC,    ///< Always-On block interrupt
    cTimer2TriggerNfcInt        = 0xD,    ///< NAND Flash Conntroller interrupt

    cTimer3TriggerCnt4End       = 0x0,    ///< counter 4 end count      ///< timer3 trigger source
    cTimer3TriggerCnt0End       = 0x1,    ///< counter 0 end count
    cTimer3TriggerPcieDmaInt1   = 0x2,    ///< PCIe DMA interrupt 1
    cTimer3TriggerPcieDmaInt2   = 0x3,    ///< PCIe DMA interrupt 2
    cTimer3TriggerNvmeInt       = 0x7,    ///< NVMe interrupt
    cTimer3TriggerAonBlockInt   = 0xB,    ///< Always-On block interrupt
    cTimer3TriggerNfcInt        = 0xC,    ///< NAND Flash Conntroller interrupt

    cTimer4TriggerCnt0End       = 0x0,    ///< counter 0 end count      ///< timer4 trigger source
    cTimer4TriggerCnt1End       = 0x1,    ///< counter 1 end count
    cTimer4TriggerPcieDmaInt2   = 0x2,    ///< PCIe DMA interrupt 2
    cTimer4TriggerNvmeInt       = 0x6,    ///< NVMe interrupt
    cTimer4TriggerAonBlockInt   = 0xA,    ///< Always-On block interrupt
    cTimer4TriggerNfcInt        = 0xB     ///< NAND Flash Conntroller interrupt
} TimerTriggerSource_t;

typedef uint64_t TimerTick_t;           ///< data type for timer tick

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-time initialization of timer H/W.

    @details
            - Default disable all timer interrupt.
            - And clear all the interrupt status.
            - Setup timer0 for delay counter

    @param[in]  delayTimerFreq    The frequency of global timer, unit Hz

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_OneTimeInit(uint32_t delayTimerFreq);

//-----------------------------------------------------------------------------
/**
    @brief  Store the freqency of global timer to local.

    @param[in]  timerFreq   the frequency of the global timer counter in Hz

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetGlobalTimerFreq(uint32_t timerFreq);

//-----------------------------------------------------------------------------
/**
    @brief Setup global timer to free running that starts counting up from 0 after the timer reset is de-asserted.

    @param[in]  freq        the frequency of the global timer counter in Hz

    @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_SetupGlobalTimer(uint32_t freq);

//-----------------------------------------------------------------------------
/**
    @brief Setup timer and assert interrupt when timer is expired\n

    @param[in]  timerId     the index of timer
    @param[in]  type        the type of timer
    @param[in]  freq        the frequency of the timer counter in Hz
    @param[in]  initCnt     initial count

    @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_SetupTimer(TimerId_t timerId, TimerType_t type, uint32_t freq, uint64_t initCnt);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable timer

    @param[in]  timerId        the index of timer
    @param[in]  enable         enable/disable timer

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_EnableTimer(TimerId_t timerId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Setup timer trigger source

    @param[in]  timerId        the index of timer
    @param[in]  triggerSource  timer trigger source

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetupTriggerSource(TimerId_t timerId, TimerTriggerSource_t triggerSource);

//-----------------------------------------------------------------------------
/**
    @brief Setup Timer type

    @param[in]  timerId       the index of timer
    @param[in]  type          timer type

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetupTimerType(TimerId_t timerId, TimerType_t type);

//-----------------------------------------------------------------------------
/**
    @brief Set Timer initial count.

    @param[in]  timerId       the index of timer
    @param[in]  initCnt       Initial count

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetInitialCount(TimerId_t timerId, uint64_t initCnt);

//-----------------------------------------------------------------------------
/**
    @brief Set the frequency of the timer tick clock.

    @param[in]  timerId     the index of timer
    @param[in]  freq        the frequency of the timer tick clock in Hz

    @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_SetTickFreq(TimerId_t timerId, uint32_t freq);

//-----------------------------------------------------------------------------
/**
    @brief Read global timer counter tick value.

    @param[in]  void

    @return     TimerTick_t     current timer counter tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_ReadGlobalTimerTick(void);

//-----------------------------------------------------------------------------
/**
    @brief Read a current timer counter tick value.

    @param[in]  timerId         the index of timer

    @return     TimerTick_t     current timer counter tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_ReadTimerTick(TimerId_t timerId);

//-----------------------------------------------------------------------------
/**
    @brief Enables the interrupt of the timer

    @param[in]  timerId         the index of timer

    @return     void
**/
//----------------------------------------------------------------------------
Error_t HalTimer_EnableInterrupt(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId);

//-----------------------------------------------------------------------------
/**
    @brief Disables the interrupt of the timer

    @param[in]  timerId         the index of timer

    @return     void
**/
//----------------------------------------------------------------------------
Error_t HalTimer_DisableInterrupt(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId);

//-----------------------------------------------------------------------------
/**
    @brief  Get value of interrupt pending status of all counters.

    @param[in]  void

    @return     uint32_t        return the value of interrupt pending status
**/
//-----------------------------------------------------------------------------
uint32_t HalTimer_GetInterruptStatus(ClusterId_t clusterId, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Clear timer interrupt.

    @param[in]  timerId         the index of timer

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_ClearInterruptStatus(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId);

//-----------------------------------------------------------------------------
/**
    @brief Get global timer is active or not

    @param[in]  void

    @return     bool        return true when global timer is running
**/
//----------------------------------------------------------------------------
bool HalTimer_IsGlobalTimerActive(void);

//-----------------------------------------------------------------------------
/**
    @brief Get timer is active or not

    @param[in]  timerId     the index of timer

    @return     bool        return true when timer is counting down
**/
//----------------------------------------------------------------------------
bool HalTimer_IsTimerActive(TimerId_t timerId);

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of micro-seconds by using HW timer.

    @param[in]  us     Time to delay in micro-seconds unit

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayUsec(uint32_t us);

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of milliseconds by using HW timer.

    @param[in]  ms     Time to delay in milli-seconds unit

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayMsec(uint32_t ms);

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of HW timer tick.\n

    @param[in]  tickToDelay     Tick to delay

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayTick(TimerTick_t tickToDelay);

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in HW timer tick unit.\n

    @param[in]  lastTick        Last tick value from

    @return     TimerTick_t     Elapsed time tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_GetElapsedTick(TimerTick_t lastTick);

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in second unit by using HW timer.
        Example: compute elapsed time from (1) to (2).

            lastTick = HalTimer_ReadTick();                        --- (1)
            ...
            elapsedTime = HalTimer_GetElapsedTimesec(lastTick)    --- (2)

    @param[in]  lastTick    a snap-shot taken before this function is called.

    @return     uint32_t    elapsed time (msec)
**/
//-----------------------------------------------------------------------------
uint32_t HalTimer_GetElapsedTimesec(TimerTick_t lastTick);

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in millisecond unit by using HW timer.
        Example: compute elapsed time from (1) to (2).

            lastTick = HalTimer_ReadTick();                        --- (1)
            ...
            elapsedTime = HalTimer_GetElapsedTimeMsec(lastTick)    --- (2)

    @param[in]  lastTick    a snap-shot taken before this function is called.

    @return     uint32_t    elapsed time (sec)
**/
//-----------------------------------------------------------------------------
uint64_t HalTimer_GetElapsedTimeSec(TimerTick_t lastTick);

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in millisecond unit by using HW timer.
        Example: compute elapsed time from (1) to (2).

            lastTick = HalTimer_ReadTick();                        --- (1)
            ...
            elapsedTime = HalTimer_GetElapsedTimeMsec(lastTick)    --- (2)

    @param[in]  lastTick    a snap-shot taken before this function is called.

    @return     uint64_t    elapsed time (msec)
**/
//-----------------------------------------------------------------------------
uint64_t HalTimer_GetElapsedTimeMsec(TimerTick_t lastTick);

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in micro-second unit by using HW timer.
        Example: compute elapsed time from (1) to (2).

            lastTick = HalTimer_ReadTick();                        --- (1)
            ...
            elapsedTime = HalTimer_GetElapsedTimeUsec(lastTick)    --- (2)

    @param[in]  lastTick    a snap-shot taken before this function is called.

    @return     uint32_t    elapsed time (usec)
**/
//-----------------------------------------------------------------------------
uint64_t HalTimer_GetElapsedTimeUsec(TimerTick_t lastTick);

//-----------------------------------------------------------------------------
/**
    @brief Gets current timestamp from the global timer in microsecond.

    @return Current time in microsecond
**/
//-----------------------------------------------------------------------------
uint64_t HalTimer_GetCurrentGlobalTimeInUs(void);

//-----------------------------------------------------------------------------
/**
    @brief Moves the reference point in ticks to a new value depending on the value in msec.

    @param[in] ticks  reference point in ticks
    @param[in] msec   value in msec. Can be positive or negative.

    @return           updated the reference point in ticks
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_AddTimeMSec(TimerTick_t ticks, uint32_t msec);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
