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

//=============================================================================
//
//! @file
//! @brief  Event Synchronization object code
//!
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "KernelUser.h"

//-----------------------------------------------------------------------------
//  Compile time options
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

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
    check if semaphore can be acquired.\n

    @param[in]  taskId          Kernel Task Id
    @param[in]  pSemaphore      Kernel semaphore object pointer
    @param[in]  count           initial semaphore count

    @return 0 if request semaphore count was not aquired, else acquired.
**/
//-----------------------------------------------------------------------------
static uint32_t Kernel_CheckSemaphore(KernelTaskId_t taskId, KernelSemaphore_t* pSemaphore, uint32_t count)
{
    uint32_t result;

    result = KERNEL_SYNC_OBJ_NOT_READY;

    SYNC_OBJ_SPIN_LOCK(pSemaphore);

    if (pSemaphore->count>=count)
    {
        pSemaphore->count -= count;
        result = 1;
    }

    SYNC_OBJ_SPIN_UNLOCK(pSemaphore);

    return(result);
}

//-----------------------------------------------------------------------------
/**
    Initialize semaphore object.\n
      - set initial semaphore count.\n

    @param[in]  pSemaphore      Kernel semaphore object pointer
    @param[in]  spinLockId      spin lock Id (KERNEL_NO_SPINLOCK for single CPU semaphore)
    @param[in]  count           initial semaphore count
**/
//-----------------------------------------------------------------------------
void Kernel_InitSemaphore(KernelSemaphore_t* pSemaphore, uint32_t spinLockId, uint32_t count)
{
    pSemaphore->count = count;
    pSemaphore->syncObj.vptrCheck = (KernelSyncObjVptr_t)Kernel_CheckSemaphore;
    pSemaphore->syncObj.spinLockId = spinLockId;
}

//-----------------------------------------------------------------------------
/**
    Release semaphore count.\n

    @param[in]  pSemaphore      Kernel semaphore object pointer
    @param[in]  count           semaphore count to release
**/
//-----------------------------------------------------------------------------
void Kernel_ReleaseSemaphore(KernelSemaphore_t* pSemaphore, uint32_t count)
{
    SYNC_OBJ_BEGIN_CS(pSemaphore);

    pSemaphore->count += count;
    KERNEL_RESCHEDULE(TRUE);

    SYNC_OBJ_END_CS(pSemaphore);
}

//-----------------------------------------------------------------------------
/**
    Acquire semaphore count.\n

    @param[in]  pSemaphore      Kernel semaphore object pointer
    @param[in]  count           semaphore count to acquire
    @param[in]  timeOutMsec     wait timeout in milli-second unit

    @return  zero if timed out, else if semaphore count is successfully acquired.

    @remark Task scheduling is always involved regardless of semaphore state.
**/
//-----------------------------------------------------------------------------
bool Kernel_AcquireSemaphore(KernelSemaphore_t* pSemaphore, uint32_t count, uint32_t timeOutMsec)
{
    return Kernel_WaitSyncObj((KernelSyncObj_t *)pSemaphore, count, timeOutMsec);
}

