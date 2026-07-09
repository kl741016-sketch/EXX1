//-----------------------------------------------------------------------------
//
// Copyright (c) 2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief Fiber Weighted Round Robin Algorithm
//!
//=============================================================================

#include "FiberDataTypes.h"
#include "Mathematics.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface Functions
//-----------------------------------------------------------------------------

/**
 * Installs the scheduler algorithm.
 *
 * @param[in|out]   pContext    scheduler context
 */
ATTR_ALWAYS_INLINE static void FiberWeightedRoundRobinAlgorithm_Initialize(FiberSchedulerContext_t* pContext);

/**
 * Returns the ID of the next fiber to be executed.
 *
 * @param[in|out]   pContext    scheduler context
 * @return                      the next fiber to be executed
 */
ATTR_ALWAYS_INLINE static FiberId_t FiberWeightedRoundRobinAlgorithm_Next(FiberSchedulerContext_t* pContext);

/**
 * Suspends the current fiber.
 *
 * @param[in|out]   pContext    Scheduler context
 */
ATTR_ALWAYS_INLINE static void FiberWeightedRoundRobinAlgorithm_SuspendCurrentFiber(FiberSchedulerContext_t* pContext);

//-----------------------------------------------------------------------------
//  Inline function(s)
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static void FiberWeightedRoundRobinAlgorithm_Initialize(FiberSchedulerContext_t* pContext)
{
    pContext->algorithm.data.weightedRoundRobin.counter = 1;
}

ATTR_ALWAYS_INLINE static FiberId_t FiberWeightedRoundRobinAlgorithm_Next(FiberSchedulerContext_t* pContext)
{
    FiberId_t current       = pContext->current;
    Fiber_t*  pCurrentFiber = &(pContext->fibers[current]);
    FiberId_t next;

    if (pContext->algorithm.data.weightedRoundRobin.counter < pCurrentFiber->algorithmParams.weightedRoundRobin.weight)
    {
        pContext->algorithm.data.weightedRoundRobin.counter++;
        next = current;
    }
    else
    {
        // Deactivate the current fiber in the activeBitmap.
        uint32_t activeBitmap = pContext->algorithm.data.weightedRoundRobin.activeBitmap & (uint32_t)~BIT(current);

        if (activeBitmap == 0)
        {
            activeBitmap = pContext->activeBitmap;
        }

        pContext->algorithm.data.weightedRoundRobin.activeBitmap = activeBitmap;

        // Before the Next() function is called the current fiber will already have been executed,
        // hence the weight counter is initiated to 1 for the newly selected fiber.
        pContext->algorithm.data.weightedRoundRobin.counter = 1;

        next = CountTrailingZeros(activeBitmap) % 32;

        Debug_Log(cLogFiberScheduler, cLogDebug, ("%s(context=0x%X, bitmap:0x%X, shadowBitmap:0x%X next:%d)\n", __FUNCTION__, pContext, pContext->activeBitmap, pContext->algorithm.data.weightedRoundRobin.activeBitmap, next));
    }

    return next;
}

ATTR_ALWAYS_INLINE static void FiberWeightedRoundRobinAlgorithm_SuspendCurrentFiber(FiberSchedulerContext_t* pContext)
{
    pContext->algorithm.data.weightedRoundRobin.counter = UINT16_MAX;
}
