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
    check if event flags are set.\n

    @param[in]  taskId          Task identifier
    @param[in]  pEvent          Kernel event object pointer
    @param[in]  waitFlags       flag bits for waiting

    @return 0 if no matched events, else matched event bit flags.
**/
//-----------------------------------------------------------------------------
static KernelEventFlags_t Kernel_CheckEventFlags(KernelTaskId_t taskId, KernelEvent_t* pEvent, KernelEventFlags_t waitFlags)
{
    KernelEventFlags_t matchedEventFlags;

    matchedEventFlags = (pEvent->flags & waitFlags);

    if (matchedEventFlags != 0)
    {
        pEvent->flags ^= matchedEventFlags; // clear matched event flags
    }

    return(matchedEventFlags);
}

//-----------------------------------------------------------------------------
/**
    Initialize event flag object

    @param[in]  pEvent          Kernel event object pointer
    @param[in]  spinLockId      Kernel Spin lock Id
**/
//-----------------------------------------------------------------------------
void Kernel_InitEventFlags(KernelEvent_t* pEvent, SpinLockId_t spinLockId)
{
    pEvent->flags = 0;
    pEvent->syncObj.vptrCheck = (KernelSyncObjVptr_t)Kernel_CheckEventFlags;
    pEvent->syncObj.spinLockId = REINTERPRET_CAST(uint32_t, spinLockId);
}

//-----------------------------------------------------------------------------
/**
    Test event flags

    @param[in]  pEvent          Kernel event object pointer
    @param[in]  eventFlags      Event flag bits to set

    @return     matched event bits or flags
**/
//-----------------------------------------------------------------------------
KernelEventFlags_t Kernel_TestEventFlags(const KernelEvent_t* pEvent, KernelEventFlags_t eventFlags)
{
    return (pEvent->flags) & eventFlags;
}

//-----------------------------------------------------------------------------
/**
    Set event flags in critical section

    @param[in]  pEvent          Kernel event object pointer
    @param[in]  eventFlags      Event flag bits to set
**/
//-----------------------------------------------------------------------------
void Kernel_SetEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags)
{
    SYNC_OBJ_BEGIN_CS(pEvent);

    KERNEL_RESCHEDULE(TRUE);

    BIT_SET(pEvent->flags, eventFlags);

    SYNC_OBJ_END_CS(pEvent);
}

//-----------------------------------------------------------------------------
/**
    Clear event flags in critical section

    @param[in]  pEvent          Kernel event object pointer
    @param[in]  eventFlags      event bits to clear
**/
//-----------------------------------------------------------------------------
void Kernel_ClearEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags)
{
    SYNC_OBJ_BEGIN_CS(pEvent);

    BIT_CLR(pEvent->flags, eventFlags);

    SYNC_OBJ_END_CS(pEvent);
}

//-----------------------------------------------------------------------------
/**
    Wait for any event flags set\n

    @param[in]  pEvent          Kernel event object pointer
    @param[in]  eventFlags      event flags to wait
    @param[in]  timeOutMsec     timeout in milli-second unit

    @return     zero if timed out, else matched event bit flags.

    @remark Task scheduling is always involved regardless of event state.
**/
//-----------------------------------------------------------------------------
KernelEventFlags_t Kernel_WaitEventFlags(KernelEvent_t* pEvent, KernelEventFlags_t eventFlags, uint32_t timeOutMsec)
{
    return (KernelEventFlags_t) Kernel_WaitSyncObj((KernelSyncObj_t *)pEvent, eventFlags, timeOutMsec);
}
