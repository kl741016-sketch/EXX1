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
* @file Timer.c
*
* The Timer module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalCpu.h"
#include "AutoInit.h"
#include "Kernel.h"
#include "Timer.h"
#include "HalTempSensor.h"
#include "HalIrqGic.h"
#include "Debug.h"
#include "Tsensor.h"
#include "SharedVarsSoc.h"
#include "HalApb.h"
#include "HalNvmeBsrm.h"

#if CHK_FW_TYPE(FW_AGING)
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "Aging.h"
#endif
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif
#endif

#if (CO_SUPPORT_LOGPAGE_PERSISTENTLOG && (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN))
#include  "PersistentEventLog.h"
#endif

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "HostMain.h"
#include "SharedVarsApi.h"
#endif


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
#define TIMER_ONE_MINUTE 60
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static IrqHandler_t gTimerIrqHandler[cNumberOfTimers];
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern uint32_t gBufNPDDummy;
uint8_t npdDummySec = 0;
#endif
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) && CO_SUPPORT_LOGPAGE_SMART
uint8_t LutTimeSec = 0;
#endif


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
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern void Lut_SmartAttrOperation(void);
#endif
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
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
DRAM_CODE
void Timer_OneTimeInit(void)
{
    #if (_GENERATION_ == GENERATION_VAIL_B0)
    IrqId_t kernelTimerIrqId[] = {cIrqTimer4,     cIrqTimer3,     cIrqTimer2,      cIrqTimer1Int0,
                                  cIrqTimer1Int1, cIrqTimer1Int2, cIrqB0TimerC1C2, cIrqTimer1Int3};
    #else
    IrqId_t kernelTimerIrqId[] = {cIrqTimer1Int0, cIrqTimer1Int1, cIrqTimer1Int2, cIrqTimer1Int3,
                                  cIrqTimer1Int0, cIrqTimer1Int1, cIrqTimer1Int2, cIrqTimer1Int3};
    #endif

    uint32_t core = HalCpu_GetCoreId();
    uint32_t clusterId = HalCpu_GetClusterId();
    uint32_t cpuId = clusterId * cNumberOfCores + core;

    /// Clear the ISR of the timer.
    // HalIrqGic_RegisterHandler(kernelTimerIrqId[cpuId], NULL, DISABLE);

    /// Tell HAL layer about the frequency of delay timer.
    // HalTimer_SetGlobalTimerFreq(GLOBAL_TIMER_FREQ_HZ);

    /// Set up the interrupt priority and targets for kernel periodic timer.
    HalIrqGic_SetTargetsAndPriority(kernelTimerIrqId[cpuId], BIT(core), cIrqPriorityLevel4);
    HalIrqGic_SetTriggerMode(kernelTimerIrqId[cpuId], cIrqTriggerLevel);
    #if (_GENERATION_ != GENERATION_VAIL_B0)
    if (clusterId == cCluster0)
    #endif
    {
        /// Clear interrupt status
        HalTimer_DisableInterrupt(clusterId, core, KERNEL_TIMER);
        HalTimer_ClearInterruptStatus(clusterId, core, KERNEL_TIMER);
        HalTimer_EnableInterrupt(clusterId, core, KERNEL_TIMER);

        /// Set up the interrupt periodic of kernel timer to 100ms.
        Error_t error = HalTimer_SetupTimer(KERNEL_TIMER, cTimerCycle, GLOBAL_TIMER_FREQ_HZ, GLOBAL_TIMER_FREQ_HZ / 10);
        Debug_Log(cLogMonitor, cLogInfo, ("[Timer1] E(%x)\n", error));
    }

    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    smNvmeTimeStamp.field.time = 0;
    // smTimeStampMs = 0;
    Timer_SetTimer2Clk(1);
    #endif

    #if (NPD_FEATURE_ENABLE)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MEM_CLR(&gLutNpdInfo, sizeof(LutNpdInfo_t));
    gLutNpdInfo.lutPrInfo.timerThr = 0xFFFFFFFF;
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    gNpdTouchReadInfo.timerThreshold = 0xFFFFFFFF;
    #endif
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || ((CO_SUPPORT_OCP_LATENCYMON == TRUE) && ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN))) \
    || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    /// Set EngineCore Timer: 1 ms
    Timer_SetTimer3Clk();
    Debug_Log(cLogMonitor, cLogInfo, ("[Timer3] Clk CPL\n"));
    #endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    /// Set EngineCore Timer: 1 s
    Timer_SetTimer4Clk();
#endif

    /// Register the ISR of the timer.
    HalIrqGic_RegisterHandler(kernelTimerIrqId[cpuId], Timer_IrqHandler, ENABLE);
}

//-----------------------------------------------------------------------------
/**
    @brief Register timer sub-ISR per specific timer.

    @param[in]  timerId     Timer ID
    @param[in]  irqHandler  Timer ISR

    @return     Error_t     Error code
**/
//-----------------------------------------------------------------------------
Error_t Timer_ResigsterIsr(TimerId_t timerId, IrqHandler_t irqHandler)
{
    if (timerId >= cNumberOfTimers)
    {
        return cEcOutOfRange;
    }

    gTimerIrqHandler[timerId] = irqHandler;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Timer interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_IrqHandler(uint32_t irqId)
{
    uint32_t intStatus;

    /// Get interrupt flag.
    intStatus = HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_);
    Debug_Log(cLogCommon, cLogDebug, ("Timer ISR: %02x\n", intStatus));

    /// Interrupt handler.
    if ((intStatus & BIT(KERNEL_TIMER)) && (gTimerIrqHandler[KERNEL_TIMER] != NULL))
    {
        gTimerIrqHandler[KERNEL_TIMER](irqId);
        Debug_Log(cLogCommon, cLogDebug, ("Kernel Timer ISR %02x\n", intStatus));
    }

    #if (_GENERATION_ == GENERATION_VAIL_B0)
    if ((intStatus & BIT(cTimerId2)) && (gTimerIrqHandler[cTimerId2] != NULL))
    {
        gTimerIrqHandler[cTimerId2](irqId);
        Debug_Log(cLogCommon, cLogDebug, ("[Timer2] ISR %02x\n", intStatus));
    }

    if ((intStatus & BIT(cTimerId3)) && (gTimerIrqHandler[cTimerId3] != NULL))
    {
        gTimerIrqHandler[cTimerId3](irqId);
        Debug_Log(cLogCommon, cLogDebug, ("[Timer3] ISR %02x\n", intStatus));
    }

    if ((intStatus & BIT(cTimerId4)) && (gTimerIrqHandler[cTimerId4] != NULL))
    {
        gTimerIrqHandler[cTimerId4](irqId);
        Debug_Log(cLogCommon, cLogDebug, ("[Timer4] ISR %02x\n", intStatus));
    }
    #endif

    for(uint32_t timerId = cTimerId1; timerId <= cTimerId4; timerId++)
    {
        /// Interrupt flag clear.
        if(HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_) & BIT(timerId))
        {
            HalTimer_ClearInterruptStatus(_CLUSTER_, _CORE_, timerId);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setting the timer2 clock.

    @param[in]  clock_time   clock (sec)

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer2Clk(uint32_t timeSec)
{
    uint32_t clock_HZ = (2 * MHZ);
    Error_t error;
    uint32_t core = HalCpu_GetCoreId();
    uint32_t clusterId = HalCpu_GetClusterId();

    #if (_GENERATION_ != GENERATION_VAIL_B0)
    /// Set up the interrupt priority and targets for kernel periodic timer.
    HalIrqGic_SetTargetsAndPriority(cIrqTimer2, BIT(core), cIrqPriorityLevel4);
    HalIrqGic_SetTriggerMode(cIrqTimer2, cIrqTriggerEdge);
    #endif

    /// Clear interrupt status.
    HalTimer_DisableInterrupt(clusterId, core, cTimerId2);
    HalTimer_ClearInterruptStatus(clusterId, core, cTimerId2);
    HalTimer_EnableInterrupt(clusterId, core, cTimerId2);

    /// Set up the interrupt periodic of timer.
    error = HalTimer_SetupTimer(cTimerId2, cTimerCycle, clock_HZ, (clock_HZ * timeSec));

    Debug_Log(cLogMonitor, cLogInfo, ("[Timer2] E(%x)\n", error));

    #if (_GENERATION_ == GENERATION_VAIL_B0)
    Timer_ResigsterIsr(cTimerId2, Timer_TimerHandlerPeriodic1S);
    #else
    HalIrqGic_RegisterHandler(cIrqTimer2, Timer_TimerHandlerPeriodic1S, ENABLE);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Setting the timer3 clock.

    @param[in]  void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer3Clk(void)
{
    Error_t error;
    uint32_t core = HalCpu_GetCoreId();
    uint32_t clusterId = HalCpu_GetClusterId();

    #if (_GENERATION_ != GENERATION_VAIL_B0)
    /// Set up the interrupt priority and targets for kernel periodic timer.
    HalIrqGic_SetTargetsAndPriority(cIrqTimer3, BIT(core), cIrqPriorityLevel4);
    HalIrqGic_SetTriggerMode(cIrqTimer3, cIrqTriggerLevel);
    #endif

    /// Clear interrupt status.
    HalTimer_DisableInterrupt(clusterId, core, cTimerId3);
    HalTimer_ClearInterruptStatus(clusterId, core, cTimerId3);
    HalTimer_EnableInterrupt(clusterId, core, cTimerId3);

    /// Set up the interrupt periodic of timer.
    error = HalTimer_SetupTimer(cTimerId3, cTimerCycle, GLOBAL_TIMER_FREQ_HZ, GLOBAL_TIMER_FREQ_HZ / 1000); // KERNEL_TIMER3 ==> 1ms
    Debug_Log(cLogMonitor, cLogInfo, ("[Timer3] E(%x)\n", error));

    #if (_GENERATION_ == GENERATION_VAIL_B0)
    Timer_ResigsterIsr(cTimerId3, Timer_Timer3IrqHandler);
    #else
    /// Register the ISR of the timer.
    HalIrqGic_RegisterHandler(cIrqTimer3, Timer_Timer3IrqHandler, ENABLE);
    #endif

}

//-----------------------------------------------------------------------------
/**
    @brief Timer3 interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
#if ((CO_SUPPORT_OCP_LATENCYMON == TRUE) && ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)))
extern uint64_t            LatencyMonTimer;
#endif
void Timer_Timer3IrqHandler(uint32_t irqId)
{
    Debug_Log(cLogCommon, cLogDebug, ("[Timer3] ISR\n"));
    #if CHK_FW_TYPE(FW_AGING)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    Aging_TimerHandlerPeriodic();
    #endif
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    #if (NPD_FEATURE_ENABLE)
    Npd_TimerHandlerPeriodic();
    #endif
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        #if (CO_SUPPORT_FEATURE_TIMESTAMP == TRUE)
        smNvmeTimeStamp.field.time += 1;
        #endif
    #endif

    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN ||_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            LatencyMonTimer++;
            #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            {
                if (gNewIOcnt != gCurrIOcnt)
                {
                    if (gHostBlinkPattern != c250ms)
                    {
                        // D_PRINTF("c250ms\n");
                        SharedVarApi_SetLedPattern(c250ms);
                        gHostBlinkPattern = c250ms;
                    }
                    gNewIOcnt = gCurrIOcnt;
                }
                else
                {
                    // #if (_MODEL_TYPE_ != TYPE_E3S) // the singal of E3.S signal is opposite to U.2
                    // if (gHostBlinkPattern != cON)
                    // {
                    //     SharedVarApi_SetLedPattern(cON);
                    //     gHostBlinkPattern = cON;
                    // }
                    // #else
                    if (gHostBlinkPattern != cOFF)
                    {
                        SharedVarApi_SetLedPattern(cOFF);
                        gHostBlinkPattern = cOFF;
                    }
                    // #endif
                }
            }
            #endif
        #endif
    #endif
}

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
//-----------------------------------------------------------------------------
/**
    @brief Setting the timer4 clock.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_SetTimer4Clk(void)
{
    uint32_t clock_HZ = (2 * MHZ);
    Error_t error;
    uint32_t core = HalCpu_GetCoreId();
    uint32_t clusterId = HalCpu_GetClusterId();

    #if (_GENERATION_ != GENERATION_VAIL_B0)
    /// Set up the interrupt priority and targets for kernel periodic timer.
    HalIrqGic_SetTargetsAndPriority(cIrqTimer4, BIT(core), cIrqPriorityLevel4);
    HalIrqGic_SetTriggerMode(cIrqTimer4, cIrqTriggerEdge);
    #endif
    /// Clear interrupt status.
    HalTimer_DisableInterrupt(clusterId, core, cTimerId4);
    HalTimer_ClearInterruptStatus(clusterId, core, cTimerId4);
    HalTimer_EnableInterrupt(clusterId, core, cTimerId4);

    /// Set up the interrupt periodic of timer.
    error = HalTimer_SetupTimer(cTimerId4, cTimerCycle, GLOBAL_TIMER_FREQ_HZ, GLOBAL_TIMER_FREQ_HZ);
    Debug_Log(cLogMonitor, cLogInfo, ("[Timer4] E(%x)\n", error));

    #if (_GENERATION_ == GENERATION_VAIL_B0)
    Timer_ResigsterIsr(cTimerId4, Timer_Timer4IrqHandler);
    #else
    /// Register the ISR of the timer.
    HalIrqGic_RegisterHandler(cIrqTimer4, Timer_Timer4IrqHandler, ENABLE);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Timer4 interrupt service routine.

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_Timer4IrqHandler(uint32_t irqId)
{
    Debug_Log(cLogMonitor, cLogDebug, ("[Timer4] ISR\n"));

    #if CHK_FW_TYPE(FW_AGING)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    Aging_Timer1sIrqHandler();
    #endif
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) && CO_SUPPORT_LOGPAGE_SMART
    if(LutTimeSec++ > TIMER_ONE_MINUTE)
    {
        Lut_SmartAttrOperation();
        LutTimeSec = 0;
    }
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    if (npdDummySec++ >= 4)
    {
        npdDummySec  = 0;
        gBufNPDDummy = TRUE;
    }
    #endif
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Handler for periodic timer (1 Second)

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Timer_TimerHandlerPeriodic1S(uint32_t irqId)
{
    Debug_Log(cLogCommon, cLogDebug, ("[Timer2] ISR\n"));

    #if (CO_SUPPORT_SANITIZE)
    if (gSanitizeMgr.timerActive)
    {
        if(gSanitizeMgr.time == 5)
        {
            gSanitizeMgr.timerActive  = FALSE;
            gSanitizeMgr.timerTrigger = TRUE;
            gSanitizeMgr.time         = 0;
        }
        else
        {
            gSanitizeMgr.time++;
        }
    }
    #endif
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
