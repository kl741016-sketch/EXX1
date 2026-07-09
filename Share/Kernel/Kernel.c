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

//=============================================================================
//
//! @file
//! @brief  Very tiny preemptive kernel codes.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include <stddef.h>
#include <string.h>
#include "HalCpu.h"
#include "HalIrqGic.h"
#include "HalTimer.h"
#include "LinkList.h"
#include "MemIo.h"
#include "Debug.h"
#include "Kernel.h"
#include "BuildCommon.h"
#include "AutoInit.h"
#include "FiberScheduler.h"
#include "Timer.h"
#include "Wdt.h"

//-----------------------------------------------------------------------------
//  Compile time options
//-----------------------------------------------------------------------------
/// @name Kernel compile options
/// @{
#define CO_KRNL_TIME_SHARING    (DISABLE)     ///< time sharing scheduling between same priority task
#define CO_KRNL_CHECK_STACK     (ENABLE)      ///< check stack overflow in case of task switching
/// @}

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

/// @name Kernel task state types
/// @{
typedef enum
{
    cKernelTaskStateActive    = 'A',     ///< active(running) state
    cKernelTaskStateReady     = 'R',     ///< ready state
    cKernelTaskStatePreempted = 'P',     ///< ready but preempted
    cKernelTaskStateYielded   = 'Y',     ///< ready but yielded
    cKernelTaskStateTimeout   = 'T',     ///< ready from timeout wakeup
    cKernelTaskStateCreated   = 'C',     ///< created state
    cKernelTaskStateWait      = 'W'      ///< wait state
} KernelState_t;
/// @}

#define cInfiniteCount                  U32_MAX

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define GET_TASK_ID_FROM_TCB(tcb)       ((tcb)->taskId)

#if (KERNEL_TICK_PER_SEC <= 1000)
#define KERNEL_MSEC_PER_TICK            (1000 / KERNEL_TICK_PER_SEC)
#define KERNEL_TICK_TO_MSEC(TICK)       ((TICK) * KERNEL_MSEC_PER_TICK)
#define KERNEL_MSEC_TO_TICK(MSEC)       ((MSEC) / KERNEL_MSEC_PER_TICK)
#define KERNEL_TICK_TO_SEC(TICK)        ((TICK) / KERNEL_TICK_PER_SEC)
#define KERNEL_SEC_TO_TICK(SEC)         ((SEC) * KERNEL_TICK_PER_SEC)
#else
#define KERNEL_TICK_PER_MSEC            (KERNEL_TICK_PER_SEC / 1000)
#define KERNEL_TICK_TO_MSEC(TICK)       ((TICK) / KERNEL_TICK_PER_MSEC)
#define KERNEL_MSEC_TO_TICK(MSEC)       ((MSEC)  * KERNEL_TICK_PER_MSEC)
#define KERNEL_TICK_TO_SEC(TICK)        ((TICK) / KERNEL_TICK_PER_SEC)
#define KERNEL_SEC_TO_TICK(SEC)         ((SEC) * KERNEL_TICK_PER_SEC)
#endif

// stack pre-fill guard data
static const uint32_t cStackGuardPattern = 0xEFEFEFEFUL;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief Task list
typedef struct KernelTaskList_t
{
    LinkHeadTail_t list;   ///< list head and tail pointer
    uint32_t       count;  ///< number of entries in list
} KernelTaskList_t;

/// @brief ARM register context
typedef struct KernelContext_t
{
    uint32_t  cpsr;      ///< current program status register
    uint32_t  pc;        ///< program counter (r15), return address
    uint32_t  r0;        ///< register r0
    uint32_t  r1;        ///< register r1
    uint32_t  r2_12[11]; ///< register r2 .. r12
    uint32_t  sp;        ///< stack pointer (r13)
    uint32_t  lr;        ///< link register (r14)
} KernelContext_t;

/// @brief Task Control block
typedef struct KernelTcb_t
{
    DlinkEntry_t     dlink;            ///< doubly linked list
    Cstr_t           pName;            ///< task Name
    uint8_t*         pStack;           ///< base stack pointer
    uint32_t         stackSize;        ///< stack byte size
    KernelSyncObj_t* pSyncObj;         ///< Synchronization object pointer
    uint32_t         syncValue;        ///< synchronization value
    KernelContext_t  context;          ///< register context
    uint32_t         timerCountTick;   ///< timer count
    uint8_t          timerActive;      ///< timer is activated
    KernelState_t    state;            ///< task state - ready, wait
    uint8_t          priority;         ///< task priority, lower value is higher priority
    uint8_t          reserved;         ///< reserved
    KernelTaskId_t   taskId;           ///< task id
} KernelTcb_t;

/// @brief Kernel variables
typedef struct Kernel_t
{
    bool              reschedule;      ///< Task resheduling is needed.
    bool              started;         ///< Kernel initialized and started
    KernelTimerTick_t timeTick;        ///< time tick
    uint64_t          expiryTimeStamp; ///< Timer expiry timestamp
    OnTimerExpiredPtr pOnTimerExpired; ///< Timer call back that will be called at the expiry timestamp
    KernelTcb_t*      pCurrentTcb;     ///< current TCB pointer
    KernelTaskList_t  taskList;        ///< task list
} Kernel_t;

typedef struct KernelShared_t
{
    KernelTaskId_t nextTaskId;
} KernelShared_t;

#define TCB_REG_PC_OFFSET       (offsetof(KernelContext_t, pc))
#define TCB_REG_RO_OFFSET       (offsetof(KernelContext_t, r0))
#define TCB_REG_R1_OFFSET       (offsetof(KernelContext_t, r1))

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static ATTR_ALWAYS_INLINE Kernel_t *GetCurrentKrnlVar(void);
static void AddToTaskList(DlinkEntry_t* pEntry, KernelTcb_t* pAddedTcb, uint32_t priority);
static void AsmScheduling(void) ATTR_NAKED;
static uint32_t SuspendInSysMode(KernelContext_t* pContext) ATTR_NAKED;
static KernelTcb_t* GetTcbFromTaskId(KernelTaskId_t taskId);
static void DumpTcb(KernelTcb_t* pTcb);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if (_SHARED_ARCH_ == TRUE)
static Kernel_t kernel[SOC_NUM_OF_CPU];
#else
static Kernel_t kernel;
#endif

#if (_CLUSTER_ == 0)
IDS_DATA_ZI KernelShared_t kernelShared;
#else
IDS_DATA_ZI KernelShared_t kernelShared;
#endif


static uint64_t           countDuringPowerDown;
static uint32_t           targetCountToPowerUp;

WdtAutoFeed_t wdtAutoFeed;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Kernel one time initialization.\n
      - initialize kernel global variables.\n
      - initialize task list.\n

    @param[in]  initMode        initialization mode
**/
//-----------------------------------------------------------------------------
void Kernel_OneTimeInit(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->pCurrentTcb = NULL;
    pCurrKrnl->started = FALSE;
    pCurrKrnl->timeTick = 0;
    pCurrKrnl->pOnTimerExpired = NULL;
    pCurrKrnl->expiryTimeStamp = 0;

    DlInit(&pCurrKrnl->taskList.list);

    wdtAutoFeed.wdtFeedValueInMs = 200;    // 200ms by default
    wdtAutoFeed.wdtFeedFreqInMs = 1;      // 1ms by default
    wdtAutoFeed.autoFeedEn = false;
    wdtAutoFeed.feedCnt = 0;

    Timer_ResigsterIsr(KERNEL_TIMER, Kernel_TimerIsr);

    // FiberScheduler_Initialize();
}

//-----------------------------------------------------------------------------
/**
    Start kernel scheduling.
      - set global gKrnlStarted and jump to scheduler
**/
//-----------------------------------------------------------------------------
void Kernel_Start(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->started = TRUE;

    // Never return to here
    AsmScheduling();
}

//-----------------------------------------------------------------------------
/**
    Register Task - Add TCB to task list for future execution.\n

    @param[in]  pTcb       TCB(Task control block) pointer

    @return     assigned task id
**/
//-----------------------------------------------------------------------------
static KernelTaskId_t Kernel_RegisterTask(KernelTcb_t* pTcb)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();
    KernelTaskId_t taskId;

    BEGIN_MULTI_CS(0);
    AddToTaskList(pCurrKrnl->taskList.list.head, pTcb, pTcb->priority + 1);
    pCurrKrnl->taskList.count++;

    // Create a unique task Id
    taskId = kernelShared.nextTaskId;
    kernelShared.nextTaskId++;

    END_MULTI_CS(0);

    return taskId;
}

//-----------------------------------------------------------------------------
/**
    Create Task - Initialize the task's various properties.\n

    @param[in]  taskFunc       task function address to be executed.
    @param[in]  stackPointer   stack pointer
    @param[in]  stackSize      stack size
    @param[in]  priority       task priority
    @param[in]  taskName       name of task

    @return     Created task id
**/
//-----------------------------------------------------------------------------
KernelTaskId_t Kernel_CreateTask(KernelTaskFunc_t taskFunc, void* stackPointer, uint32_t stackSize, uint8_t priority, Cstr_t taskName)
{
    KernelTcb_t *pTcb;

    pTcb = (KernelTcb_t *)stackPointer;

    MEM_CLR(stackPointer, sizeof(KernelTcb_t));
    MEM_SET((uint8_t *)stackPointer + sizeof(KernelTcb_t), (uint8_t)cStackGuardPattern, stackSize - sizeof(KernelTcb_t));

    // Initialize CPU register context
    pTcb->context.sp   = (uint32_t)stackPointer+stackSize-8;
    pTcb->context.cpsr = ((uint32_t)taskFunc & 1) ? MODE_SYS|MODE_THUMB : MODE_SYS;
    pTcb->context.pc   = (uint32_t)taskFunc;

    // Initialize other TCB
    pTcb->priority   = priority;
    pTcb->timerActive= FALSE;
    pTcb->state      = cKernelTaskStateCreated;

    pTcb->syncValue = 0;
    pTcb->pSyncObj  = NULL;

    pTcb->pName = taskName;

    pTcb->pStack     = stackPointer;
    pTcb->stackSize  = stackSize;

    KernelTaskId_t taskId = Kernel_RegisterTask(pTcb);
    Debug_Log(cLogCommon, cLogInfo, ("[Kernel] Task(%s):0x%x\n", taskName, taskId));

    pTcb->taskId = taskId;

    return taskId;
}

//-----------------------------------------------------------------------------
/**
    Get current running task id

    @return     task id
**/
//-----------------------------------------------------------------------------
KernelTaskId_t Kernel_GetCurrentTaskId(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    return GET_TASK_ID_FROM_TCB(pCurrKrnl->pCurrentTcb);
}

//-----------------------------------------------------------------------------
/**
    Wait for synchronization object ready.\n

    @param[in]  pSyncObj       Kernel synchronization object pointer
    @param[in]  syncValue      synchronization value (object specific value)
    @param[in]  timeOutMsec    timeout in milli-second unit

    @return     zero for timed out, else object specific value.

    @remark     Task scheduling is always involved regardless of sync object's state.
**/
//-----------------------------------------------------------------------------
uint32_t Kernel_WaitSyncObj(KernelSyncObj_t* pSyncObj, uint32_t syncValue, uint32_t timeOutMsec)
{
    uint32_t retValue;
    KernelTcb_t* pTcb;
    DlinkEntry_t* pEntry;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // return always zero if Kernel is not started.
    if (!pCurrKrnl->started) return(0);

    BEGIN_CS

    pTcb = pCurrKrnl->pCurrentTcb;

    if (timeOutMsec != KERNEL_NO_TIMEOUT)
    {
        pTcb->timerActive = TRUE;
        pTcb->timerCountTick = KERNEL_MSEC_TO_TICK(timeOutMsec);
    }

    pTcb->pSyncObj  = pSyncObj;
    pTcb->syncValue = syncValue;
    pTcb->state     = cKernelTaskStateWait;

    pEntry = pTcb->dlink.next;

    DlRemove(&pTcb->dlink);
    AddToTaskList(pEntry, pTcb, pTcb->priority+1);

    retValue = SuspendInSysMode(&pTcb->context);

    END_CS

    return retValue;
}

//-----------------------------------------------------------------------------
/**
    Wait for object by polling.\n

    @param[in]  testCallBack   sync object test call back function
    @param[in]  testParam      call back function parameter
    @param[in]  timeOutUsec    timeout in micro-second unit
    @param[in]  yield          task switching with Yield method if true, else sleep

    @return     zero for timed out, else test call back specific value.

    @remark
**/
//-----------------------------------------------------------------------------
uint32_t Kernel_WaitPollObj(KernelPollFunc_t testCallBack, uint32_t testParam, uint32_t yield, uint32_t timeOutUsec)
{
    uint32_t result = 0;
    // HwTimerTick_t tick;

    // tick = HalTimer_ReadTick();

    // while ((result = testCallBack(testParam)) == KERNEL_SYNC_OBJ_NOT_READY)
    // {
    //     if (HalTimer_GetElapsedTimeUsec(tick)>timeOutUsec)
    //     {
    //         return (KERNEL_WAIT_TIMEDOUT);
    //     }

    //     if (yield)
    //     {
    //         Kernel_Yield();
    //     }
    //     else
    //     {
    //         Kernel_SleepMsec(1);
    //     }
    // }

    return(result);
}

//-----------------------------------------------------------------------------
/**
    Yield to higher or equal priority task.\n
**/
//-----------------------------------------------------------------------------
void Kernel_Yield(void)
{
    DlinkEntry_t* pEntry;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // return always zero if Kernel is not started.
    if (!pCurrKrnl->started) return;

    BEGIN_CS

    pCurrKrnl->pCurrentTcb->state = cKernelTaskStateYielded;

    pEntry = pCurrKrnl->pCurrentTcb->dlink.next;
    DlRemove(&pCurrKrnl->pCurrentTcb->dlink);
    AddToTaskList(pEntry, pCurrKrnl->pCurrentTcb, pCurrKrnl->pCurrentTcb->priority+1);

    SuspendInSysMode(&pCurrKrnl->pCurrentTcb->context);

    END_CS
}

//-----------------------------------------------------------------------------
/**
    Sync object state is changed, so rescheduling is needed.
**/
//-----------------------------------------------------------------------------
void Kernel_StateChanged(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->reschedule = TRUE;
}

//-----------------------------------------------------------------------------
/**
    Check if task is ready or not.\n

    @param[in]  pTcb   task pointer

    @return     task readiness = TRUE(1) or FALSE(0)
**/
//-----------------------------------------------------------------------------
static bool Kernel_CheckTaskReady(KernelTcb_t* pTcb)
{
    uint32_t retValue;

    if (pTcb->state != cKernelTaskStateWait) return TRUE;
    if (pTcb->pSyncObj == NULL) return FALSE;

    // call Sync Object call back function to check whether task is ready or not

    retValue = pTcb->pSyncObj->vptrCheck(GET_TASK_ID_FROM_TCB(pTcb), pTcb->pSyncObj, pTcb->syncValue);

    if (retValue != KERNEL_SYNC_OBJ_NOT_READY)
    {
        pTcb->context.r0 = retValue;            // return value of Kernel_WaitSyncObj(...)
        pTcb->timerActive = 0;                  // task is ready, so stop timer
        pTcb->state = cKernelTaskStateReady;
    }

    return(retValue);

}

//-----------------------------------------------------------------------------
/**
    Scan task list to find ready task\n

    return  ready TCB pointer which has the highest priority.\n
**/
//-----------------------------------------------------------------------------
static KernelTcb_t* Kernel_ScanTaskList(void)
{
    KernelTcb_t* pTcb;
    DlinkEntry_t* pEntry;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // scan all TCB in task list
    DL_FOR_EACH(pEntry, &pCurrKrnl->taskList.list)
    {
        pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

        if (Kernel_CheckTaskReady(pTcb)) return pTcb;
    }

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    Select next running task.\n
**/
//-----------------------------------------------------------------------------
void Kernel_Scheduling(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->pCurrentTcb = Kernel_ScanTaskList();

    ASSERT(pCurrKrnl->pCurrentTcb != NULL);
}

//-----------------------------------------------------------------------------
/**
    Check stack guard integrity and overflow

    @param[in]  pTcb   task pointer
    @param[in]  sp     stack pointer
**/
//-----------------------------------------------------------------------------
static void Kernel_CheckStackOverflow(KernelTcb_t* pTcb, uint32_t sp)
{
    // check stack guard
    ASSERT_STACK_CHECK(*REINTERPRET_CAST(uint32_t *, pTcb->pStack + sizeof(KernelTcb_t)) == cStackGuardPattern, pTcb->pName);
    if (sp > (uint32_t)pTcb->pStack + sizeof(KernelTcb_t) + 32)
    {
        return;
    }

    Debug_Log(cLogCommon, cLogError, ("<ERROR:%X> STACK OVERFLOW!, SP=%X, BASE=%X\n", cEcOutOfMemory, sp, (uint32_t)pTcb->pStack + sizeof(KernelTcb_t)));
    DumpTcb(pTcb);
    HALT();
}

//-----------------------------------------------------------------------------
/**
    Get current task context pointer,

    @return     context of the task
**/
//-----------------------------------------------------------------------------
void* Kernel_GetCurrentTaskContext(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // check stack pointer to catch stack overflow.
#if (CO_KRNL_CHECK_STACK == ENABLE)
    Kernel_CheckStackOverflow(pCurrKrnl->pCurrentTcb, pCurrKrnl->pCurrentTcb->context.sp);
#endif

    pCurrKrnl->pCurrentTcb->state = cKernelTaskStateActive;

    Debug_Log(cLogCommon, cLogDebug, ("Kernel_GetCurrentTaskContext: TCB:0x%X PC:0x%X LR:0x%X\n",pCurrKrnl->pCurrentTcb, pCurrKrnl->pCurrentTcb->context.pc, pCurrKrnl->pCurrentTcb->context.lr));

    return (&pCurrKrnl->pCurrentTcb->context);
}

//-----------------------------------------------------------------------------
/**
    Check the need for preemption.\n

    @return     preempted task's context pointer, else NULL
**/
//-----------------------------------------------------------------------------
void* Kernel_CheckPreemption(void)
{
    KernelTcb_t* pTcb;
    KernelContext_t* pContext;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // return NULL if kernel is not started
    if (!pCurrKrnl->started) return NULL;

    // return NULL if any kernel sync objects are not changed.
    if (!pCurrKrnl->reschedule) return NULL;

    pTcb = Kernel_ScanTaskList();
    if (pTcb == NULL)
    {
        return NULL;
    }

#if (CO_KRNL_TIME_SHARING == ENABLE)
    if (pTcb == pCurrKrnl->pCurrentTcb) return NULL;
#else
    if (pTcb->priority>=pCurrKrnl->pCurrentTcb->priority) return NULL;

    BEGIN_CS

    pCurrKrnl->pCurrentTcb->state = cKernelTaskStatePreempted;
    DlRemove(&pCurrKrnl->pCurrentTcb->dlink);
    AddToTaskList(pCurrKrnl->taskList.list.head, pCurrKrnl->pCurrentTcb, pCurrKrnl->pCurrentTcb->priority);

    END_CS
#endif

    pContext = &pCurrKrnl->pCurrentTcb->context;
    pCurrKrnl->pCurrentTcb = pTcb;

    return pContext;
}

//-----------------------------------------------------------------------------
/**
    Wake up task upon time out
**/
//-----------------------------------------------------------------------------
static void Kernel_WakeupTask(void)
{
    KernelTcb_t* pTcb;
    DlinkEntry_t* pEntry;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    DL_FOR_EACH(pEntry, &pCurrKrnl->taskList.list)
    {
        pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

        if (pTcb->timerActive)
        {
            if (pTcb->timerCountTick <= 1)
            {
                pTcb->timerActive = 0;
                // zero return value for timed out task
                if (pTcb->state == cKernelTaskStateWait) pTcb->context.r0 = 0;
                pTcb->state = cKernelTaskStateTimeout;
                KERNEL_RESCHEDULE(TRUE);
            }
            else
            {
                pTcb->timerCountTick--;
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Kernel periodic timer interrupt handler.\n
      Increase Kernel time tick.\n
      Wake up timed out Task.\n
      Call user timer callback function.\n

    @param[in]  interrupt call back parameter
**/
//-----------------------------------------------------------------------------
void Kernel_TimerIsr(uint32_t param)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->timeTick++;

    if (wdtAutoFeed.autoFeedEn && (pCurrKrnl->timeTick % wdtAutoFeed.wdtFeedFreqInMs == 0))
    {
        HalWdt_Feed(wdtAutoFeed.wdtFeedValueInMs);
        wdtAutoFeed.feedCnt++;
    }

    if (pCurrKrnl->pOnTimerExpired != NULL)
    {
        if (pCurrKrnl->expiryTimeStamp == pCurrKrnl->timeTick)
        {
            // Clear pOnTimerExpired to prevent execution when the timer wraps.
            OnTimerExpiredPtr pOnTimerExpiredSaved = pCurrKrnl->pOnTimerExpired;
            pCurrKrnl->pOnTimerExpired = NULL;
            pOnTimerExpiredSaved();
        }
    }

    Kernel_WakeupTask();

#if CO_KRNL_TIME_SHARING == ENABLE
    KERNEL_RESCHEDULE(TRUE);
    DlRemove(&pCurrKrnl->pCurrentTcb->dlink);
    AddToTaskList(pCurrKrnl->taskList.list.head, pCurrKrnl->pCurrentTcb, pCurrKrnl->pCurrentTcb->priority+1);
    pCurrKrnl->pCurrentTcb->state = cKernelTaskStateYielded;
#endif
}

//-----------------------------------------------------------------------------
/**
    Read current kernel software time tick.\n

    @return     kernel time tick value
**/
//-----------------------------------------------------------------------------
KernelTimerTick_t Kernel_ReadTick(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    return pCurrKrnl->timeTick;
}

//-----------------------------------------------------------------------------
/**
    Compute elapsed time in milli-second unit by using Kernel SW time tick.\n

    @param[in]  lastTick    kernel timer tick value before this function is called.

    @return    epalsed time in milli-second unit
**/
//-----------------------------------------------------------------------------
uint64_t Kernel_GetElapsedTimeMsec(KernelTimerTick_t lastTick)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    return KERNEL_TICK_TO_MSEC((uint64_t)pCurrKrnl->timeTick-lastTick);
}

//-----------------------------------------------------------------------------
/**
    Set kernel time in second unit

    @param[in]  second    time to set in second unit
**/
//-----------------------------------------------------------------------------
void  Kernel_SetTimeSec(uint32_t second)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    pCurrKrnl->timeTick = KERNEL_SEC_TO_TICK(second);
}

//-----------------------------------------------------------------------------
/**
    Get kernel time in second unit

    @return    time in second unit
**/
//-----------------------------------------------------------------------------
uint32_t  Kernel_GetTimeSec(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    return KERNEL_TICK_TO_SEC(pCurrKrnl->timeTick);
}

//-----------------------------------------------------------------------------
/**
    Get kernel time in mill-second unit

    @return    time in mill-second unit
**/
//-----------------------------------------------------------------------------
uint64_t  Kernel_GetTimeMsec(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    return KERNEL_TICK_TO_MSEC((uint64_t)pCurrKrnl->timeTick);
}

//-----------------------------------------------------------------------------
/**
    Programs the kernel timer to call the pTimerExpiredFptr function whenever
    the requested timestamp is reached

    @param[in]  timeStamp         the timestamp on which the time should expire
    @param[in]  pTimerExpiredFptr the function that will be called whenever the
                                  timer expires

**/
//-----------------------------------------------------------------------------
void Kernel_ProgramTimer(uint64_t timeStamp, OnTimerExpiredPtr pTimerExpiredFptr)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    BEGIN_CS

    pCurrKrnl->expiryTimeStamp = timeStamp;

    if (pCurrKrnl->expiryTimeStamp <= pCurrKrnl->timeTick)
    {
        pCurrKrnl->expiryTimeStamp = (uint64_t)pCurrKrnl->timeTick + 1;
    }
    pCurrKrnl->pOnTimerExpired = pTimerExpiredFptr;

    END_CS
}

//--- Functions for processing periodic timer in power down mode
bool Kernel_TimerIsrAtPowerDown(void)
{
    bool exitPowerDownMode;

    if (((countDuringPowerDown + 1) < (uint64_t)(targetCountToPowerUp)) || ((uint32_t)(cInfiniteCount) == (targetCountToPowerUp)))     // Add 1 because count will be incremented after power up.
    {
        countDuringPowerDown++;
        exitPowerDownMode = false;
    }
    else
    {
        // Exit from power down mode. Do not count up here since TimerIsr will be called just after power up.
        exitPowerDownMode = true;
    }

    return exitPowerDownMode;
}

void Kernel_PrepareForPowerDown(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    // Determine when to power up again. The drive does not execute power up process by Timer interrupt if no events have occurred.
    targetCountToPowerUp = cInfiniteCount;

    if (pCurrKrnl->pOnTimerExpired != NULL)
    {
        uint64_t deltaToExpiryTimeStamp = pCurrKrnl->expiryTimeStamp - (uint64_t)pCurrKrnl->timeTick;

        ASSERT(deltaToExpiryTimeStamp < (uint64_t)cInfiniteCount);

        if (targetCountToPowerUp > (uint32_t)deltaToExpiryTimeStamp)
        {
            targetCountToPowerUp = (uint32_t)deltaToExpiryTimeStamp;
        }
    }

    {
        KernelTcb_t* pTcb;
        DlinkEntry_t* pEntry;

        DL_FOR_EACH(pEntry, &pCurrKrnl->taskList.list)
        {
            pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

            if (pTcb->timerActive)
            {
                if (targetCountToPowerUp > pTcb->timerCountTick)
                {
                    targetCountToPowerUp = pTcb->timerCountTick;
                }
            }
        }
    }
}

void Kernel_RestoreFromPowerDown(void)
{
    // Process counts that are incremented during power down.
    // Should not wait until TimerIsr is called.

    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    if (countDuringPowerDown > 0)
    {
        // Increment system tick count.
        pCurrKrnl->timeTick += (uint32_t)countDuringPowerDown;

        if (pCurrKrnl->pOnTimerExpired != NULL)
        {
            ASSERT(pCurrKrnl->expiryTimeStamp > pCurrKrnl->timeTick);
        }

        {
            KernelTcb_t* pTcb;
            DlinkEntry_t* pEntry;

            DL_FOR_EACH(pEntry, &pCurrKrnl->taskList.list)
            {
                pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

                if (pTcb->timerActive)
                {
                    ASSERT(pTcb->timerCountTick > (uint32_t)countDuringPowerDown);

                    pTcb->timerCountTick -= (uint32_t)countDuringPowerDown;
                }
            }
        }
    }

    countDuringPowerDown = 0;
}

//-----------------------------------------------------------------------------
/**
    Kernel Interrupt service routine\n
     - Call IRQ handler\n
     - Reschedule task if event state has changed\n
**/
//-----------------------------------------------------------------------------
ATTR_NAKED void Kernel_IrqEntry(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 8                                      \n"
        ".arm                                           \n"

        "SUB     LR,LR,#4                               \n"     // return address

        "STMFD   SP!, {R0-R3, R12, LR}                  \n"     // save the registers that may be corrupted by called function.

#if (_CORE_ != CORE_SHARED)
        ".global    HalIrqGic_Handler                      \n"
        "BLX     HalIrqGic_Handler                         \n"     // Branch to the real IRQ handler.
#endif

    "CheckPreemption:                                   \n"
        ".global    Kernel_CheckPreemption              \n"     //
        "BLX     Kernel_CheckPreemption                 \n"
        "CMP     R0,#0                                  \n"
        "LDMFDEQ SP!, {R0-R3, R12, PC}^                 \n"     // return to interrupted code

    "SuspendTask:                                       \n"
        "MRS     R12, SPSR                              \n"     //
        "STR     R12, [R0], %0                          \n"     // save PSR and move pointer to pCurrentTcb->context.r0

        "LDMFD   SP!, {R2, R3}                          \n"     //
        "STMIA   R0!, {R2, R3}                          \n"     // save R0 and R1

        "LDMFD   SP!, {R2, R3, R12, LR}                 \n"     //
        "STR     LR, [R0, #-3*4]                        \n"     // save return address

        "STMIA   R0, {R2-R14}^                          \n"     // save {R2..R14}

        ".type   ResumeNextTask, function               \n"
        "B       ResumeNextTask                         \n"     // jump to scheduler to select a task to run

        :
        :"i" (TCB_REG_RO_OFFSET)
    );
}

//-----------------------------------------------------------------------------
/**
    Kernel Fast Interrupt service routine\n
     - Call FIQ handler\n
**/
//-----------------------------------------------------------------------------
ATTR_NAKED void Kernel_FiqEntry(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "SUB     LR,LR,#4                               \n"        // return address

        "STMFD   SP!, {R0-R3, R12, LR}                  \n"        // save the registers that may be corrupted by called function.

#if (_CORE_ != CORE_SHARED)
        ".global    HalFiq_Handler                      \n"
        "BLX     HalFiq_Handler                         \n"       // call FIQ handler.
#endif

        "MRS     r0,SPSR                                \n"
        "AND     r0,r0,%1                               \n"
        "CMP     r0,%0                                  \n"
        ".type   CheckPreemption, function              \n"
        "BEQ     CheckPreemption                        \n"       // task switching if interrupted mode is SYS

        "LDMFD   SP!, {R0-R3, R12, PC}^                 \n"

        :
        :"J" (MODE_SYS), "J" (MODE_MASK)
    );
}

const char* Kernel_GetTaskName(KernelTaskId_t taskId)
{
    KernelTcb_t* TcbtaskIdreceive = GetTcbFromTaskId(taskId);
    if (TcbtaskIdreceive != NULL)
    {
        return TcbtaskIdreceive->pName;
    }
    else
    {
        return NULL;
    }
}

//-----------------------------------------------------------------------------
/**
    Dump Kernel Information.\n
      - Dump all TCB information.\n
**/
//-----------------------------------------------------------------------------
void Kernel_DumpInfo(void)
{
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    Debug_Log(cLogCommon, cLogInfo, ("[TASKs][CPU%1X][TICK:%X]\n", HalCpu_GetCoreId(), Kernel_ReadTick()));

    if (pCurrKrnl->started)
    {
        DlForEachCallBack(&pCurrKrnl->taskList.list, (LlCallBack_t)DumpTcb, offsetof(KernelTcb_t, dlink));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("kernel not started\n"));
    }
    Debug_DumpAssertInfo();
}

//-----------------------------------------------------------------------------
/**
    Get Current CPU's kernel variable pointer
**/
//-----------------------------------------------------------------------------
static Kernel_t* GetCurrentKrnlVar(void)
{
    return &kernel;
}

//-----------------------------------------------------------------------------
/**
    Add TCB to Task list.\n
      - Task is sorted by priority level. (higher to lower)\n

    @param[in]  pEntry          List entry pointer
    @param[in]  pAddedTcb       Added TCB pointer
    @param[in]  priority        priority level

    @return  none
**/
//-----------------------------------------------------------------------------
static void AddToTaskList(DlinkEntry_t* pEntry, KernelTcb_t* pAddedTcb, uint32_t priority)
{
    KernelTcb_t* pTcb;
    Kernel_t* pCurrKrnl = GetCurrentKrnlVar();

    DL_FOR_EACH_FROM(pEntry, &pCurrKrnl->taskList.list)
    {
        pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

        if (pTcb->priority >= priority)
        {
            DlAddToPrev(&pAddedTcb->dlink, &pTcb->dlink);
            return;
        }
    }

    DlAddToTail(&pCurrKrnl->taskList.list, &pAddedTcb->dlink);
}

//-----------------------------------------------------------------------------
/**
    Task scheduling, resume selected task (pKrnlNextTcb)
**/
//-----------------------------------------------------------------------------
void AsmScheduling(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MSR     CPSR_c, %0 | %c2 | %c3                 \n"     // enter irq mode for scheduling

        ".global  Kernel_Scheduling                     \n"
        "BLX     Kernel_Scheduling                      \n"

    "ResumeNextTask:                                    \n"
        ".global  Kernel_GetCurrentTaskContext          \n"
        "BLX     Kernel_GetCurrentTaskContext           \n"

        "LDMIA   R0!, {R12, R14}                        \n"    // Get "READY" task's CPSR and return address in SPSR_irq and lr_irq.

        "ANDS    R1, R14, #1                            \n"    // Returning from Thumb mode?
        "ORRNE   R12, R12, %1                           \n"    // Set Thumb mode bit for returning CPSR
        "MSR     SPSR_fsxc, R12                         \n"    //
        "LDMIA   R0, {R0-R14}^                          \n"    // Load ready task's r0 - r14
        "NOP                                            \n"    // Cannot use banked registers immediately after user mode LDM.

        "MOVS    PC, R14                                \n"    // Return to address in r14_irq.

        :
        :"J" (MODE_IRQ), "J" (MODE_THUMB), "J" (I_BIT), "J" (F_BIT)
    );
}

//-----------------------------------------------------------------------------
/**
    Suspend and reschedule task in system mode\n
     - Save context\n
     - Rescheduling task.\n

    @param[in]  pContext    CPU register context pointer

    @return     zero for timed out, else object specific value.

    @remark     IRQ must be disabled.
**/
//-----------------------------------------------------------------------------
uint32_t SuspendInSysMode(KernelContext_t* pContext)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 8                                      \n"
        ".arm                                           \n"

        "STMFD   SP!, {R0-R1}           \n"

        "MRS     R1, CPSR               \n"
        "STR     R1, [R0], %0           \n"     // save CPSR

        "LDMFD   SP!, {R1}              \n"     //
        "STMIA   R0!, {R1}              \n"     // save R0

        "LDMFD   SP!, {R1}              \n"     //
        "STR     R14, [R0, %1 - %c2]    \n"     // save PC
        "STMIA   R0, {R1-R14}           \n"

        "B       AsmScheduling          \n"

        :
        :"i" (TCB_REG_RO_OFFSET), "i" (TCB_REG_PC_OFFSET), "i" (TCB_REG_R1_OFFSET)
    );
}

/**
 * Get the TCB of a task Id
 *
 * @param[in]  taskId  Task Id
 * @return             TCB pointer
 */
KernelTcb_t* GetTcbFromTaskId(KernelTaskId_t taskId)
{
    KernelTcb_t*  pTcb = NULL;
    DlinkEntry_t* pEntry;
    Kernel_t*     pCurrKrnl = GetCurrentKrnlVar();

    DL_FOR_EACH(pEntry, &pCurrKrnl->taskList.list)
    {
        pTcb = STR_PTR_FROM_MEMBER(pEntry, KernelTcb_t, dlink);

        if (pTcb->taskId == taskId)
        {
            break;
        }
    }

    return pTcb;
}

//-----------------------------------------------------------------------------
/**
    Dump TCB information to serial monitor.

    @param[in]  pTcb        TCB pointer to dump

**/
//-----------------------------------------------------------------------------
void DumpTcb(KernelTcb_t* pTcb)
{
    // tcb ptr, name, sync value, priority, state, PC, SP, stack base
    Debug_Log(cLogCommon, cLogInfo, ("TCB:%X %10s SV:%X ST:%c PR:%1X PC=%X SP=%X.%X\n", pTcb, pTcb->pName,
              pTcb->syncValue, pTcb->state, pTcb->priority, pTcb->context.pc, pTcb->context.sp,pTcb->pStack));

    //Debug_DumpMemU32((uint32_t)pTcb, pTcb->stackSize);
}
