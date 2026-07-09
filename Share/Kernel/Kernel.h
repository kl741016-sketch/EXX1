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

#pragma once

//=============================================================================
//
//! @file
//! @brief Header file for RTOS Kernel API
//!
//=============================================================================
#include <stdint.h>
#include <stdbool.h>
#include "SysTypes.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Constant definitions:
//-----------------------------------------------------------------------------
#define KERNEL_TICK_PER_SEC         1000            ///< Kernel time tick resolution

#define KERNEL_NO_TIMEOUT           (0xFFFFFFFF)    ///< no time out
#define KERNEL_NO_SPINLOCK          (0xFFFFFFFF)    ///< no spinlock (for single CPU sync object)

#define KERNEL_SYNC_OBJ_NOT_READY   0               ///< synchronization object not ready
#define KERNEL_WAIT_TIMEDOUT        0               ///< synchronization object wait timed out

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define KERNEL_RESCHEDULE(X)        (Kernel_StateChanged())

#define Kernel_SleepMsec(T)         (Kernel_WaitSyncObj(NULL, 0, (T)))

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef uint32_t KernelTaskId_t;            ///< task identifier
typedef uint32_t KernelTimerTick_t;         ///< time tick

typedef void (*KernelTaskFunc_t)(void);     ///< kernel task function
typedef uint32_t (*KernelPollFunc_t)(uint32_t param);                       ///< wait for call back function (polling)
typedef uint32_t  (*KernelSyncObjVptr_t)(KernelTaskId_t, void*, uint32_t);  ///< Kernel Synchronazation object handler

/// @brief Kernel Synchronization object sturcture - to emulate C++ abstract class
typedef struct KernelSyncObj_t
{
    KernelSyncObjVptr_t vptrCheck;   ///< virtual function pointer to check Sync Object
    uint32_t spinLockId;             ///< For multi-processor synchronization
} KernelSyncObj_t;

typedef void (*OnTimerExpiredPtr)( void ); ///< data type for function that needs to be called when the timer expires

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void Kernel_OneTimeInit(void);
void Kernel_Start(void);
void Kernel_IrqEntry(void);
void Kernel_FiqEntry(void);
void Kernel_TimerIsr(uint32_t param);

KernelTaskId_t Kernel_CreateTask(KernelTaskFunc_t taskFunc, void* stackPointer, uint32_t stackSize, uint8_t priority, Cstr_t taskName);
KernelTaskId_t Kernel_GetCurrentTaskId(void);

uint32_t Kernel_WaitSyncObj(KernelSyncObj_t* pSyncObj, uint32_t value, uint32_t timeOutMsec);
uint32_t Kernel_WaitPollObj(KernelPollFunc_t testCallBack, uint32_t testParam, uint32_t yield, uint32_t timeOutUsec);

void Kernel_Yield(void);
void Kernel_StateChanged(void);

KernelTimerTick_t Kernel_ReadTick(void);
uint64_t Kernel_GetElapsedTimeMsec(KernelTimerTick_t lastTick);

void Kernel_SetTimeSec(uint32_t second);
uint32_t  Kernel_GetTimeSec(void);
uint64_t  Kernel_GetTimeMsec(void);
void Kernel_ProgramTimer(uint64_t timeStamp, OnTimerExpiredPtr pTimerExpiredFptr);

/**
 *  Timer Isr during power down.
 *  This routine is called at power down mode.
 *
 *  @return     true if power up is necessary
 */
bool Kernel_TimerIsrAtPowerDown(void);

/**
 *  Preparation for processing kernel function in power down.
 *  This routine should be called just before enter power down.
 *
 *  @return     Nothing
 */
void Kernel_PrepareForPowerDown(void);

/**
 *  Restore process at the transition from power down to power up.
 *  This routine should be called just after power up before enabling Irq.
 *
 *  @return     Nothing
 */
void Kernel_RestoreFromPowerDown(void);

void Kernel_DumpInfo(void);
const char* Kernel_GetTaskName(KernelTaskId_t taskId);
