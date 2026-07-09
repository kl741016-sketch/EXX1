//-----------------------------------------------------------------------------
//
// Copyright (c) 2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief Fiber Scheduler Common code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "FiberScheduler.h"
#include "FiberSchedulerContext.h"
#include "MemAlloc.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define MAX_FIBRE_NUMBER_PER_CORE                   16
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
FiberSchedulerContext_t*    _pFiberSchedulerContext;    ///< fiber scheduler context

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public functions:
//-----------------------------------------------------------------------------
void FiberScheduler_Initialize(void)
{
    _pFiberSchedulerContext = FiberSchedulerContext_CreateInstance(MAX_FIBRE_NUMBER_PER_CORE);
}

void FiberScheduler_RegisterFiber(FiberId_t fiberId, FiberFptr_t fiberFptr, bool activate, uint16_t weight)
{
    _pFiberSchedulerContext->fibers[fiberId] = (Fiber_t) {
                                                    .fiberFptr          = fiberFptr,
                                                    .algorithmParams    = (FiberAlgorithmParams_t) { .weightedRoundRobin = { .weight = weight } }
                                                };

    if (activate)
    {
        FiberScheduler_ActivateFiber(fiberId);
    }
    else
    {
        FiberScheduler_DeactivateFiber(fiberId);
    }

}

void FiberScheduler_SetWeight(FiberId_t fiberId, uint16_t weight)
{
    Debug_Log(cLogFiberScheduler, cLogInfo, ("%s(context=0x%X, fiberId=%d, weight=%d)\n", __FUNCTION__, _pFiberSchedulerContext, fiberId, weight));

    BEGIN_CS
    _pFiberSchedulerContext->fibers[fiberId].algorithmParams.weightedRoundRobin.weight = weight;
    END_CS
}

void FiberScheduler_SetState(FiberId_t fiberId, FiberState_t state)
{
    switch (state)
    {
        case cFiberStateActive:
            FiberScheduler_ActivateFiber(fiberId);
            break;

        case cFiberStateDeactivated:
            FiberScheduler_DeactivateFiber(fiberId);
            break;

        default:
            HALT();
            break;
    }
}

bool FiberScheduler_IsActive(FiberId_t fiberId)
{
    return FiberScheduler_IsFiberActive(fiberId);
}

bool FiberScheduler_IsFiberRegistered(FiberId_t fiberId)
{
    return (_pFiberSchedulerContext->fibers[fiberId].fiberFptr != NULL);
}

bool FiberScheduler_IsFiberActive(FiberId_t fiberId)
{
    return (_pFiberSchedulerContext->activeBitmap & BIT(fiberId)) != 0;
}

void FiberScheduler_ActivateFiber(FiberId_t fiberId)
{
    Debug_Log(cLogFiberScheduler, cLogDebug, ("%s(context=0x%X, fiberId=%d)\n", __FUNCTION__, _pFiberSchedulerContext, fiberId));

    if (_pFiberSchedulerContext->activeBitmap == 0)
    {
        Debug_Log(cLogFiberScheduler, cLogDebug, ("%s(context=0x%X): Wake Up!\n", __FUNCTION__, _pFiberSchedulerContext));
    }

    BEGIN_CS

    _pFiberSchedulerContext->activeBitmap |= BIT(fiberId);

    END_CS
}

void FiberScheduler_DeactivateFiber(FiberId_t fiberId)
{
    Debug_Log(cLogFiberScheduler, cLogDebug, ("%s(context=0x%X, fiberId=%d)\n", __FUNCTION__, _pFiberSchedulerContext, fiberId));

    BEGIN_CS

    _pFiberSchedulerContext->activeBitmap &= ~BIT(fiberId);

    END_CS
}

void FiberScheduler_Run(void)
{
    do
    {
        Debug_Log(cLogFiberScheduler, cLogDebug, ("%s(context=0x%X) : bitmap=0x%X, current=%d [active=%d, fptr=0x%X]\n",
                  __FUNCTION__, _pFiberSchedulerContext, _pFiberSchedulerContext->activeBitmap, _pFiberSchedulerContext->current,
                  FiberScheduler_IsFiberActive(_pFiberSchedulerContext->current), _pFiberSchedulerContext->fibers[_pFiberSchedulerContext->current].fiberFptr));

        if (FiberScheduler_IsFiberActive(_pFiberSchedulerContext->current))
        {
            _pFiberSchedulerContext->fibers[_pFiberSchedulerContext->current].fiberFptr();
        }

        _pFiberSchedulerContext->current = FiberWeightedRoundRobinAlgorithm_Next(_pFiberSchedulerContext);
    }
    while (_pFiberSchedulerContext->activeBitmap != 0);
}

FiberId_t FiberScheduler_GetCurrent(void)
{
    return _pFiberSchedulerContext->current;
}

void FiberScheduler_DebugDump(void)
{
    extern FiberSchedulerContext_t*     _pFiberSchedulerContext;
    FiberSchedulerContext_t*    pContext = _pFiberSchedulerContext;
    Debug_Log(cLogFiberScheduler, cLogInfo, ("FiberScheduler_DebugDump (context=0x%X) numberOfFibers:%d current:%d statusBitmap:0x%X currentStatusBitmap:0x%X\n",
            pContext, pContext->numberOfFibers, pContext->current, pContext->activeBitmap, pContext->algorithm.data.weightedRoundRobin.activeBitmap));
}

//-----------------------------------------------------------------------------
//  Private functions:
//-----------------------------------------------------------------------------

