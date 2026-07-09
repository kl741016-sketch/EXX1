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
//! @brief  Doubly Linked List queue object
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Kernel.h"
#include "KernelUser.h"
#include "LinkList.h"

//-----------------------------------------------------------------------------
//  Compile time options
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define HEAD_OF_QUEUE_OP    0   ///< Get queue from head of queue operation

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
    Check if Doubly Linked Queue is empty.\n

    @param[in]  taskId          Kernel Task Id
    @param[in]  pDlQueue        Kernel Doubly linked queue object pointer
    @param[in]  operation       operation code (0=head of queue, tail of queue)

    @return 0 if empty, else queue entry pointer
**/
//-----------------------------------------------------------------------------
static uint32_t Kernel_CheckDlQueue(KernelTaskId_t taskId, KernelDlQueue_t* pDlQueue, uint32_t operation)
{
    uint32_t result;

    result = KERNEL_SYNC_OBJ_NOT_READY;

    SYNC_OBJ_SPIN_LOCK(pDlQueue);

    // queue is not empty
    if (pDlQueue->count)
    {
        pDlQueue->count--;
        result = (uint32_t)DlPopFromHead(&pDlQueue->list);
    }

    SYNC_OBJ_SPIN_UNLOCK(pDlQueue);

    return(result);
}

//-----------------------------------------------------------------------------
/**
    Initialize Doubly Linked Queue object.\n

    @param[in]  pDlQueue        Kernel Doubly linked queue object pointer
    @param[in]  spinLockId      spin lock Id (KERNEL_NO_SPINLOCK for single CPU DlQueue)
**/
//-----------------------------------------------------------------------------
void Kernel_InitDlQueue(KernelDlQueue_t* pDlQueue, uint32_t spinLockId)
{
    pDlQueue->count = 0;
    DlInit(&pDlQueue->list);
    pDlQueue->syncObj.vptrCheck = (KernelSyncObjVptr_t)Kernel_CheckDlQueue;
    pDlQueue->syncObj.spinLockId = spinLockId;
}

//-----------------------------------------------------------------------------
/**
    Get queue entry form head of queue pointer.

    @param[in]  pDlQueue        Kernel Doubly linked queue object pointer
    @param[in]  timeOutMsec     time out in milli-seconds unit.

    @return     zero if timed out, else queue entry poiner

    @remark     Task scheduling is always involved regardless of queue state.
**/
//-----------------------------------------------------------------------------
DlinkEntry_t* Kernel_GetDlQueue(KernelDlQueue_t* pDlQueue, uint32_t timeOutMsec)
{
    return (DlinkEntry_t*)Kernel_WaitSyncObj((KernelSyncObj_t *)pDlQueue, HEAD_OF_QUEUE_OP, timeOutMsec);
}

//-----------------------------------------------------------------------------
/**
    Push queue entry to head of queue pointer

    @param[in]  pDlQueue        Kernel Doubly linked queue object pointer
    @param[in]  pEntry          queue entry pointer
**/
//-----------------------------------------------------------------------------
void Kernel_PushToHead(KernelDlQueue_t* pDlQueue, DlinkEntry_t* pEntry)
{
    SYNC_OBJ_BEGIN_CS(pDlQueue);

    pDlQueue->count++;
    DlAddToHead(&pDlQueue->list, pEntry);

    KERNEL_RESCHEDULE(TRUE);

    SYNC_OBJ_END_CS(pDlQueue);
}

//-----------------------------------------------------------------------------
/**
    Push queue entry to tail of queue pointer

    @param[in]  pDlQueue        Kernel Doubly linked queue object pointer
    @param[in]  pEntry          queue entry pointer
**/
//-----------------------------------------------------------------------------
void Kernel_PushToTail(KernelDlQueue_t* pDlQueue, DlinkEntry_t* pEntry)
{
    SYNC_OBJ_BEGIN_CS(pDlQueue);

    pDlQueue->count++;
    DlAddToTail(&pDlQueue->list, pEntry);

    KERNEL_RESCHEDULE(TRUE);

    SYNC_OBJ_END_CS(pDlQueue);
}

