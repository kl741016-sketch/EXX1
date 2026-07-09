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
//! @brief Header file for RTOS Kernel User Parameter
//!
//=============================================================================
#include "BuildCommon.h"
#include "Cpu.h"
#include "Kernel.h"
#include "LinkList.h"
#include "MemorySection.h"

//-----------------------------------------------------------------------------
//  Compile time options
//-----------------------------------------------------------------------------
/// @name Kernel compile options
/// @{
#define CO_KRNL_IPS             (DISABLE)       ///< Inter Processor Synchronization object support
/// @}

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

///  MONITOR EVENT FLAGS definition
#define EVENT_MONITOR_CMD_IN                 (1 << 0)        ///< bit 0, Monitor command in

///  HOST EVENT FLAGS definition
#define EVENT_SCHEDULER_WAKEUP_MON_CPU0      (1 << 0)        ///< scheduler Monitor wake-up CPU 0  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU1      (1 << 1)        ///< scheduler Monitor wake-up CPU 1  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU2      (1 << 2)        ///< scheduler Monitor wake-up CPU 2  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU3      (1 << 3)        ///< scheduler Monitor wake-up CPU 3  event

#define EVENT_SCHEDULER_WAKEUP_MON_CPU4      (1 << 4)        ///< scheduler Monitor wake-up CPU 4  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU5      (1 << 5)        ///< scheduler Monitor wake-up CPU 5  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU6      (1 << 6)        ///< scheduler Monitor wake-up CPU 6  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU7      (1 << 7)        ///< scheduler Monitor wake-up CPU 7  event

#define EVENT_SCHEDULER_WAKEUP_MON_CPU8      (1 << 8)        ///< scheduler Monitor wake-up CPU 8  event
#define EVENT_SCHEDULER_WAKEUP_MON_CPU9      (1 << 9)        ///< scheduler Monitor wake-up CPU 9  event

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define MUTEX_PRINTF                         (&smMutexPrintf)
#define EVENT_OBJ_MON_MONITOR                (&smEventMonitor)
#define EVENT_OBJ_MON_DATA0                  (&smEventMonData0)
#define EVENT_OBJ_MON_DATA1                  (&smEventMonData1)
#define EVENT_OBJ_MON_FTL                    (&smEventMonFtl)
#if (_CLUSTER_ == 1)
    #if (_CORE_ == 0)
    #define EVENT_OBJ_MON_MEDIA              (&smEventMonMedia0)
    #elif (_CORE_ == 1)
    #define EVENT_OBJ_MON_MEDIA              (&smEventMonMedia1)
    #elif (_CORE_ == 2)
    #define EVENT_OBJ_MON_MEDIA              (&smEventMonMedia2)
    #elif (_CORE_ == 3)
    #define EVENT_OBJ_MON_MEDIA              (&smEventMonMedia3)
    #endif
#endif
#define EVENT_OBJ_MON_BUFFER                 (&smEventMonBuffer)
#define EVENT_OBJ_MON_ADMIN                  (&smEventMonAdmin)
#define EVENT_OBJ_MON_EXTRA                  (&smEventMonExtra)

#if CO_KRNL_IPS
#define SYNC_OBJ_BEGIN_CS(S)                 BEGIN_MULTI_CS((S)->syncObj.spinLockId)
#define SYNC_OBJ_END_CS(S)                   END_MULTI_CS((S)->syncObj.spinLockId)
#define SYNC_OBJ_SPIN_LOCK(S)                HalCpu_SpinLock((S)->syncObj.spinLockId)
#define SYNC_OBJ_SPIN_UNLOCK(S)              HalCpu_SpinUnlock((S)->syncObj.spinLockId)
#else
#define SYNC_OBJ_BEGIN_CS(S)                 BEGIN_CS
#define SYNC_OBJ_END_CS(S)                   END_CS
#define SYNC_OBJ_SPIN_LOCK(S)
#define SYNC_OBJ_SPIN_UNLOCK(S)
#endif

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef uint32_t   KernelEventFlags_t;    ///< event bits

/// @brief EVENT object - KernelSyncObj_t is base class
typedef struct KernelEvent_t
{
    KernelSyncObj_t      syncObj;        ///< synchronization object
    KernelEventFlags_t   flags;          ///< event flags, 32 individual events
} KernelEvent_t;

/// @brief MUTEX object - KernelSyncObj_t is base class
typedef struct KernelMutex_t
{
    KernelSyncObj_t syncObj;             ///< synchronization object
    uint32_t        count;               ///< lock count
    KernelTaskId_t  owner;               ///< mutex owner
} KernelMutex_t;

/// @brief Semaphore object, KernelSyncObj_t is base class
typedef struct KernelSemaphore_t
{
    KernelSyncObj_t syncObj;             ///< synchronization object
    uint32_t        count;               ///< available count
} KernelSemaphore_t;

/// @brief Doubly Linked list queue object, KernelSyncObj_t is base class
typedef struct KernelDlQueue_t
{
    KernelSyncObj_t syncObj;             ///< synchronization object
    LinkHeadTail_t list;                 ///< queue head and tail pointer
    uint32_t count;                      ///< queue fill count
} KernelDlQueue_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern KernelMutex_t  smMutexPrintf;                                          ///< Mutex Object for print
extern KernelEvent_t  smEventMonitor;                                         ///< Kernel Event object for monitor
extern KernelEvent_t  smEventMonData0;                                        ///< Kernel Event object for Xfer
extern KernelEvent_t  smEventMonData1;                                       ///< Kernel Event object for engine
extern KernelEvent_t  smEventMonFtl;                                          ///< Kernel Event object for ftl
extern KernelEvent_t  smEventMonMedia0;                                       ///< Kernel Event object for media0
extern KernelEvent_t  smEventMonMedia1;                                       ///< Kernel Event object for media1
extern KernelEvent_t  smEventMonMedia2;                                       ///< Kernel Event object for media2
extern KernelEvent_t  smEventMonMedia3;                                       ///< Kernel Event object for media3
extern KernelEvent_t  smEventMonAdmin;                                        ///< Kernel Event object for admin
extern KernelEvent_t  smEventMonExtra;                                        ///< Kernel Event object for extra
extern KernelEvent_t  smEventMonBuffer;                                       ///< Kernel Event object for extra

//-----------------------------------------------------------------------------
//  Public interface functions:
//-----------------------------------------------------------------------------
void Kernel_IdleTask(void);

void Kernel_InitEventFlags(KernelEvent_t* pEvent, SpinLockId_t spinLockId);
void Kernel_SetEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags);
void Kernel_ClearEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags);
KernelEventFlags_t Kernel_TestEventFlags(const KernelEvent_t* pEvent, KernelEventFlags_t eventFlags);
KernelEventFlags_t Kernel_WaitEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags, uint32_t timeOutMsec);

void Kernel_InitMutex(KernelMutex_t* pMutex, SpinLockId_t spinLockId);
void Kernel_UnlockMutex(KernelMutex_t* pMutex);
bool Kernel_LockMutex(KernelMutex_t* pMutex, uint32_t timeOutMsec);

void Kernel_InitSemaphore(KernelSemaphore_t* pSemaphore, uint32_t spinLockId, uint32_t count);
void Kernel_ReleaseSemaphore(KernelSemaphore_t* pSemaphore, uint32_t count);
bool Kernel_AcquireSemaphore(KernelSemaphore_t* pSemaphore, uint32_t count, uint32_t timeOutMsec);

void Kernel_InitDlQueue(KernelDlQueue_t* pDlQueue, uint32_t spinLockId);
void Kernel_PushToHead(KernelDlQueue_t* pDlQueue, DlinkEntry_t* pEntry);
void Kernel_PushToTail(KernelDlQueue_t* pDlQueue, DlinkEntry_t* pEntry);
DlinkEntry_t* Kernel_GetDlQueue(KernelDlQueue_t* pDlQueue, uint32_t timeOutMsec);

//-----------------------------------------------------------------------------
//  Inline functions
//-----------------------------------------------------------------------------
