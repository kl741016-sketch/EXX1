// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file PerfMonitor.h
*
* <Define interface for CPU performance monitor>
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
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
// CPU performance counter
#define CPU_PERF_TUNE_ENABLE                                                (DISABLE)
#if (CPU_PERF_TUNE_ENABLE)
    #define READ_CPU_PERF_COUNTER                                           HalCpu_ReadPerformanceCounter();
    #define STAGE_CPU_PERF_COUNTER(cycles)                                  cycles = HalCpu_ReadPerformanceCounter();
    #define BEGIN_CPU_PERF_COUNTER(pStart, index, maxCount)                 {                                                                       \
                                                                                if (index >= maxCount)                                              \
                                                                                {                                                                   \
                                                                                    index = 0;                                                      \
                                                                                }                                                                   \
                                                                                *((uint32_t*)pStart + index) = HalCpu_ReadPerformanceCounter();    \
                                                                            }
    #define END_CPU_PERF_COUNTER(pEnd, index, divider, maxCount, str, pStart) {                                                                       \
                                                                                *((uint32_t*)(pEnd) + (index)) = ((uint64_t)HalCpu_ReadPerformanceCounter() + (U32_MAX - *((uint32_t*)pStart + index))) % U32_MAX;   \
                                                                                *((uint32_t*)(pEnd) + (index)) /= (divider);                              \
                                                                                (index)++;                                                            \
                                                                                if ((index) >= (maxCount))                                              \
                                                                                {                                                                   \
                                                                                    DUMP_PERF_COUNTER_INTERVAL(str, pStart, pEnd, index)            \
                                                                                }                                                                   \
                                                                            }
    #define SAVE_CPU_PERF_COUNTER(dest, sCycles)                            dest = sCycles;
    #define SAVE_CPU_PERF_COUNTER_INTERVAL(dest, start)                     {                                                       \
                                                                                uint32_t endCycle = HalCpu_ReadPerformanceCounter();   \
                                                                                if (endCycle > (start))                                \
                                                                                {                                                   \
                                                                                    dest = endCycle - (start);                         \
                                                                                }                                                   \
                                                                                else                                                \
                                                                                {                                                   \
                                                                                    dest = endCycle + (U32_MAX - (start));             \
                                                                                }                                                   \
                                                                            }
    #define DUMP_PERF_COUNTER(hostCmdId, str, startCycles, endCycles)       do\
                                                                            {\
                                                                                uint32_t marginCycles = (uint32_t)(((uint64_t)endCycles + U32_MAX - startCycles) % U32_MAX); \
                                                                                Debug_Log(cLogMedia, PERF_FE_DUMP, ("PerfCounter: HostCmd=0x%x %s cycles=%d(d)\n", hostCmdId, str, marginCycles));\
                                                                            } while(false);
    #define DUMP_PERF_COUNTER_INTERVAL(str, pStart, pEnd, count)            {                                       \
                                                                                uint32_t avarageLatency = 0;        \
                                                                                uint32_t tempCount = 0;             \
                                                                                while (tempCount < count)           \
                                                                                {                                   \
                                                                                    avarageLatency += pEnd[tempCount]; \
                                                                                    tempCount++;                    \
                                                                                }                                   \
                                                                                avarageLatency /= count;            \
                                                                                Debug_Log(cLogCommon, cLogDebug, ("PerfCounter: %s latency=%d(d)cycles\n", str, avarageLatency));    \
                                                                            }
    #define BEGIN_CPU_PERF_COUNTER_EX                                       {uint32_t cntStartEx = HalCpu_ReadPerformanceCounter();
    #define END_CPU_PERF_COUNTER_EX                                         uint32_t exCycles = (HalCpu_ReadPerformanceCounter() - cntStartEx);\
                                                                            Debug_Log(cLogMedia, cLogInfo, ("ExPerfCounter: func=%s, cycles=%d(d)\n", __FUNCTION__, exCycles));}
    #define BEGIN_CPU_PERF_COUNTER_HAL                                      uint32_t cntStartHal = HalCpu_ReadPerformanceCounter();
    #define END_CPU_PERF_COUNTER_HAL(str)                                   uint32_t halCycles = (HalCpu_ReadPerformanceCounter() - cntStartHal);\
                                                                            Debug_Log(cLogMedia, cLogInfo, ("HalPerfCounter: func=%s, cycles=%d(d)\n", str, halCycles));
    #define PERF_FE_DUMP                                                    (cLogDebug)
    #define PERF_BE_DUMP                                                    (cLogDebug)
#else
    #define READ_CPU_PERF_COUNTER
    #define STAGE_CPU_PERF_COUNTER(cycles)
    #define BEGIN_CPU_PERF_COUNTER(pStart, index, maxCount)
    #define END_CPU_PERF_COUNTER(pEnd, index, divider, maxCount, str, pStart)
    #define SAVE_CPU_PERF_COUNTER(dest, sCycles)
    #define SAVE_CPU_PERF_COUNTER_INTERVAL(dest, start)
    #define DUMP_PERF_COUNTER(hostCmdId, str, startCycles, endCycles)
    #define BEGIN_CPU_PERF_COUNTER_EX
    #define END_CPU_PERF_COUNTER_EX
    #define BEGIN_CPU_PERF_COUNTER_HAL
    #define END_CPU_PERF_COUNTER_HAL(str)
    #define PERF_FE_DUMP                                                    (cLogDebug)
    #define PERF_BE_DUMP                                                    (cLogDebug)
#endif

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
