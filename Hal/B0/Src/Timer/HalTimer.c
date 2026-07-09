//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalTimer.c
*
* The Timer module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "RegCounterTimer.h"
#include "HalTimer.h"
#include "HalClock.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define HAL_TIMER_FREQ_HZ   (delayTimerFreqHz)

/// @brief  Delay time to timer tick
#define MSEC2TICK(T)        ((TimerTick_t) (((uint64_t)(T) * HAL_TIMER_FREQ_HZ) / 1000))
#define USEC2TICK(T)        ((TimerTick_t) (((uint64_t)(T) * HAL_TIMER_FREQ_HZ) / 1000000))

/// @brief  Timer tick to delay time
#define TICK2MSEC(T)        ((uint64_t) (((TimerTick_t)(T) * 1000) / HAL_TIMER_FREQ_HZ))
#define TICK2USEC(T)        ((uint64_t) (((TimerTick_t)(T) * 1000000) / HAL_TIMER_FREQ_HZ))
#define TICK2SEC(T)         ((uint64_t) ((TimerTick_t)(T) / HAL_TIMER_FREQ_HZ))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief the register of counter controller
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTR_EN            : 1;         ///<BIT [0] Counter Enable.
        uint32_t CNTR_ACT           : 1;         ///<BIT [1] Counter Active.
        uint32_t CNTR_MODE          : 2;         ///<BIT [3:2] Counter Mode.
        uint32_t CNTR_TRIGR_SRC     : 4;         ///<BIT [7:4] Counter Trigger Source.
        uint32_t CNTR_CLK_PRE       : 8;         ///<BIT [15:8] Counter Clock Prescaler.
        uint32_t RSVD               :16;         ///<BIT [31:16] Reserved.
    } b;
} CntrCtrl_t;

/// @brief Counter register type
typedef struct CounterReg_t
{
    CntrCtrl_t cntrCtr;
    uint32_t cntrInitCurrCntLow;    ///< Counter Initial Count_Current Count Low
    uint32_t cntrInitCurrCntHigh;   ///< Counter 2 Initial Count_Current Count High
    uint8_t rsvd[4];
} CounterReg_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile CounterReg_t* GetRegisterOfCounter(TimerId_t timerId);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief The frequency of delay timer in unit Hz
static uint32_t delayTimerFreqHz = 100 * KHZ;

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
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
DRAM_CODE void HalTimer_OneTimeInit(uint32_t delayTimerFreq)
{
    TimerId_t timer;
    CoreId_t coreId;
    ClusterId_t clusterId;
    Error_t error;

    /// Timer 1-4 reset.
    for(timer = cTimerId1; timer < cNumberOfTimers; timer++)
    {
        HalTimer_EnableTimer(timer, FALSE);                /// Disable timer
        for(clusterId = 0; clusterId < cCluster2; clusterId++)
        {
            for(coreId = 0; coreId < cNumberOfCores; coreId++)             /// there are 10 cores totally.for cluster 0/1
            {
                HalTimer_DisableInterrupt(clusterId, coreId, timer);       /// Mask interrupt
                HalTimer_ClearInterruptStatus(clusterId, coreId, timer);   /// Clear pending status
            }
        }
        for(coreId = 0; coreId < cCore2; coreId++)                        /// there are 10 cores totally.for cluster 2
        {
            HalTimer_DisableInterrupt(cCluster2, coreId, timer);          /// Mask interrupt
            HalTimer_ClearInterruptStatus(cCluster2, coreId, timer);      /// Clear pending status
        }
    }
    /// Setup the delay timer and save the frequency to local.
    error = HalTimer_SetupGlobalTimer(delayTimerFreq);
    if (error == cEcNoError)
    {
        HalTimer_SetGlobalTimerFreq(delayTimerFreq);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Store the freqency of global timer to local.

    @param[in]  timerFreq   the frequency of the global timer counter in Hz

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetGlobalTimerFreq(uint32_t timerFreq)
{
    delayTimerFreqHz = timerFreq;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup global timer to free running that starts counting up from 0 after the timer reset is de-asserted.

    @param[in]  timerFreq   the frequency of the global timer counter in Hz

    @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_SetupGlobalTimer(uint32_t timerFreq)
{
    uint32_t preScaler = 0;
    uint32_t timerClock;

    timerClock = HalClock_GetTimerClock();
    if ((timerClock < timerFreq) || timerFreq == 0)
    {
        return cEcInvalidParameter;
    }

    //< need to decrement 1 when set the prescaler. (SOC register spec)
    preScaler = (timerClock / timerFreq) - 1;
    if (preScaler > 0xFF)
    {
        return cEcInvalidParameter;
    }

    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_EN = 0;

    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_RST = 1;
    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_CLK_PRE = preScaler;

    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_EN = 1;

    return cEcNoError;
}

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
Error_t HalTimer_SetupTimer(TimerId_t timerId, TimerType_t type, uint32_t timerFreq, uint64_t initCnt)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);
    uint32_t preScaler = 0;
    uint32_t timerClock;

    timerClock = HalClock_GetTimerClock();
    if ((timerClock < timerFreq) || timerFreq == 0)
    {
        return cEcInvalidParameter;
    }

    ///< need to decrement 1 when set the prescaler. (SOC register spec)
    preScaler = (timerClock / timerFreq) - 1;
    if (preScaler > 0xFF)
    {
        return cEcInvalidParameter;
    }

    pConter->cntrCtr.b.CNTR_EN = 0;

    pConter->cntrCtr.b.CNTR_TRIGR_SRC = 0;
    pConter->cntrCtr.b.CNTR_CLK_PRE = preScaler;
    pConter->cntrCtr.b.CNTR_MODE = type;

    pConter->cntrInitCurrCntLow = (uint32_t)initCnt;
    pConter->cntrInitCurrCntHigh = (uint32_t)(initCnt >> 32);

    pConter->cntrCtr.b.CNTR_EN = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable timer

    @param[in]  timerId        the index of timer
    @param[in]  enable         enable/disable timer

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_EnableTimer(TimerId_t timerId, bool enable)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    pConter->cntrCtr.b.CNTR_EN = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup timer trigger source

    @param[in]  timerId        the index of timer
    @param[in]  triggerSource  timer trigger source

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetupTriggerSource(TimerId_t timerId, TimerTriggerSource_t triggerSource)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    bool enable = pConter->cntrCtr.b.CNTR_EN;

    pConter->cntrCtr.b.CNTR_EN = 0;
    pConter->cntrCtr.b.CNTR_TRIGR_SRC = triggerSource;
    pConter->cntrCtr.b.CNTR_EN = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Timer type

    @param[in]  timerId       the index of timer
    @param[in]  type          timer type

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_SetupTimerType(TimerId_t timerId, TimerType_t type)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    bool enable = pConter->cntrCtr.b.CNTR_EN;

    pConter->cntrCtr.b.CNTR_EN = 0;
    pConter->cntrCtr.b.CNTR_MODE = type;
    pConter->cntrCtr.b.CNTR_EN = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Timer initial count.

    @param[in]  timerId       the index of timer
    @param[in]  initCnt       Initial count

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalTimer_SetInitialCount(TimerId_t timerId, uint64_t initCnt)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    bool enable = pConter->cntrCtr.b.CNTR_EN;

    pConter->cntrCtr.b.CNTR_EN = 0;
    pConter->cntrInitCurrCntLow = (uint32_t)initCnt;
    pConter->cntrInitCurrCntHigh = (uint32_t)(initCnt >> 32);
    pConter->cntrCtr.b.CNTR_EN = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the frequency of the timer tick clock.

    @param[in]  timerId     the index of timer
    @param[in]  freq        the frequency of the timer tick clock in Hz

    @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_SetTickFreq(TimerId_t timerId, uint32_t freq)
{
    uint32_t timerClock;
    uint32_t preScaler = 0;

    timerClock = HalClock_GetTimerClock();
    if ((timerClock < freq) || freq == 0)
    {
        return cEcInvalidParameter;
    }

    ///< need to decrement 1 when set the prescaler. (SOC register spec)
    preScaler = (timerClock / freq) - 1;
    if (preScaler > 0xFF)
    {
        return cEcInvalidParameter;
    }

    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    bool enable = pConter->cntrCtr.b.CNTR_EN;

    pConter->cntrCtr.b.CNTR_EN = 0;
    pConter->cntrCtr.b.CNTR_CLK_PRE = preScaler;
    pConter->cntrCtr.b.CNTR_EN = enable;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Read global timer counter tick value.

    @param[in]  void

    @return     TimerTick_t     current timer counter tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_ReadGlobalTimerTick(void)
{
    TimerTick_t timerTick;

    timerTick = rCounterTimer.socGlobalCounterCurrentCountHigh;
    timerTick = (timerTick << 32) | (rCounterTimer.socGlobalCounterCurrentCountLow);

    return timerTick;
}

//-----------------------------------------------------------------------------
/**
    @brief Read a current timer counter tick value.

    @param[in]  timerId         the index of timer

    @return     TimerTick_t     current timer counter tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_ReadTimerTick(TimerId_t timerId)
{
    TimerTick_t timerTick;
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    timerTick = pConter->cntrInitCurrCntHigh;
    timerTick = (timerTick << 32) | (pConter->cntrInitCurrCntLow);

    return timerTick;
}

//-----------------------------------------------------------------------------
/**
    @brief Enables the interrupt of the timer

    @param[in]  clusterId        cluster Id, from 0 to 2
    @param[in]  coreId           core Id, from 0 to 4
    @param[in]  timerId          the index of timer

    @return     Error_t          cEcInvalidParameter: Input invalid
                                 cEcNoError: Setup success
**/
//----------------------------------------------------------------------------
Error_t HalTimer_EnableInterrupt(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId)
{
    uint32_t cpuId = clusterId * cNumberOfCores + coreId;
    if(cpuId > 9)
    {
        return cEcInvalidParameter;
    }
    rCounterTimer.clearIntrMaskForCpu0[cpuId].all = BIT(timerId);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Disables the interrupt of the timer

    @param[in]  clusterId        cluster Id, from 0 to 2
    @param[in]  coreId           core Id, from 0 to 4
    @param[in]  timerId          the index of timer

    @return     Error_t          cEcInvalidParameter: Input invalid
                                 cEcNoError: Setup success
**/
//----------------------------------------------------------------------------
Error_t HalTimer_DisableInterrupt(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId)
{
    uint32_t cpuId = clusterId * cNumberOfCores + coreId;
    if(cpuId > 9)
    {
        return cEcInvalidParameter;
    }
    rCounterTimer.setIntrMaskForCpu0[cpuId].all = BIT(timerId);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get value of interrupt pending status of all counters.

    @param[in]  clusterId        cluster Id, from 0 to 2
    @param[in]  coreId           core Id, from 0 to 4

    @return     uint32_t         0xFFFFFFFF:Input invalid parameter
                                 others:return the value of interrupt pending status
**/
//-----------------------------------------------------------------------------
uint32_t HalTimer_GetInterruptStatus(ClusterId_t clusterId, CoreId_t coreId)
{
    uint32_t cpuId = clusterId * cNumberOfCores + coreId;
    if(cpuId > 9)
    {
        return 0xFFFFFFFF;
    }
    return rCounterTimer.intrPendingStatusForCpu0[cpuId].all;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear timer interrupt.

    @param[in]  clusterId        cluster Id, from 0 to 2
    @param[in]  coreId           core Id, from 0 to 4
    @param[in]  timerId         the index of timer

    @return     Error_t          cEcInvalidParameter: Input invalid
                                 cEcNoError: Setup success
**/
//-----------------------------------------------------------------------------
Error_t HalTimer_ClearInterruptStatus(ClusterId_t clusterId, CoreId_t coreId, TimerId_t timerId)
{
    /// Clear timer interrupt pending status.
    uint32_t cpuId = clusterId * cNumberOfCores + coreId;
    if(cpuId > 9)
    {
        return cEcInvalidParameter;
    }
    rCounterTimer.intrPendingStatusForCpu0[cpuId].all = BIT(timerId);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get global timer is active or not

    @param[in]  void

    @return     bool        return true when global timer is running
**/
//----------------------------------------------------------------------------
bool HalTimer_IsGlobalTimerActive(void)
{
    return rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_ACT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get timer is active or not

    @param[in]  timerId     the index of timer

    @return     bool        return true when timer is counting down
**/
//----------------------------------------------------------------------------
bool HalTimer_IsTimerActive(TimerId_t timerId)
{
    volatile CounterReg_t* pConter = GetRegisterOfCounter(timerId);

    return pConter->cntrCtr.b.CNTR_ACT;
}

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of micro-seconds by using HW timer.

    @param[in]  us     Time to delay in micro-seconds unit

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayUsec(uint32_t us)
{
    HalTimer_DelayTick(USEC2TICK(us));
}

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of milliseconds by using HW timer.

    @param[in]  ms     Time to delay in milli-seconds unit

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayMsec(uint32_t ms)
{
    while (ms--)
    {
        HalTimer_DelayTick(MSEC2TICK(1));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Delay for at least the given number of HW timer tick.\n

    @param[in]  tickToDelay     Tick to delay

    @return     void
**/
//-----------------------------------------------------------------------------
void HalTimer_DelayTick(TimerTick_t tickToDelay)
{
    uint64_t lastTick;

    if (tickToDelay)
    {
        lastTick = HalTimer_ReadGlobalTimerTick();
        while (HalTimer_GetElapsedTick(lastTick) < tickToDelay)
        {
            /// do nothing
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in HW timer tick unit.\n

    @param[in]  lastTick        Last tick value from

    @return     TimerTick_t     Elapsed time tick
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_GetElapsedTick(TimerTick_t lastTick)
{
    const TimerTick_t currentTick = HalTimer_ReadGlobalTimerTick();

    if (lastTick > currentTick)
    {
        return (U64_MAX - lastTick + currentTick);
    }

    return (currentTick - lastTick);
}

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
uint64_t HalTimer_GetElapsedTimeSec(TimerTick_t lastTick)
{
    return TICK2SEC(HalTimer_GetElapsedTick(lastTick));
}

//-----------------------------------------------------------------------------
/**
    @brief Compute elapsed time in millisecond unit by using HW timer.
        Example: compute elapsed time from (1) to (2).

            lastTick = HalTimer_ReadTick();                        --- (1)
            ...
            elapsedTime = HalTimer_GetElapsedTimeMsec(lastTick)    --- (2)

    @param[in]  lastTick    a snap-shot taken before this function is called.

    @return     uint32_t    elapsed time (msec)
**/
//-----------------------------------------------------------------------------
uint64_t  HalTimer_GetElapsedTimeMsec(TimerTick_t lastTick)
{
    return TICK2MSEC(HalTimer_GetElapsedTick(lastTick));
}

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
uint64_t  HalTimer_GetElapsedTimeUsec(TimerTick_t lastTick)
{
    return TICK2USEC(HalTimer_GetElapsedTick(lastTick));
}

//-----------------------------------------------------------------------------
/**
 *  @brief Gets current timestamp from the global timer in microsecond.
 *
 *  @return  uint32_t   Current time in us
 */
//-----------------------------------------------------------------------------
uint64_t  HalTimer_GetCurrentGlobalTimeInUs(void)
{
    return TICK2USEC(HalTimer_ReadGlobalTimerTick());
}

//-----------------------------------------------------------------------------
/**
    @brief Moves the reference point in ticks to a new value depending on the value in msec.

    @param[in] ticks  reference point in ticks
    @param[in] msec   value in msec. Can be positive or negative.

    @return           updated the reference point in ticks
**/
//-----------------------------------------------------------------------------
TimerTick_t HalTimer_AddTimeMSec(TimerTick_t ticks, uint32_t msec)
{
    return ticks + MSEC2TICK(msec);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------
/**
    @brief Get counter register address

    @param[in]  timerId         the index of timer

    @return     CounterReg_t    counter register address
**/
//----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile CounterReg_t* GetRegisterOfCounter(TimerId_t timerId)
{
    volatile CounterReg_t* pConter;

    uint32_t addr = (uint32_t)&rCounterTimer;
    pConter = (volatile CounterReg_t*)(addr + timerId * sizeof(CounterReg_t));

    return pConter;
}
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
DRAM_CODE uint32_t HalTimer_GetElapsedTimesec(TimerTick_t lastTick)
{
    return TICK2SEC(HalTimer_GetElapsedTick(lastTick));
}