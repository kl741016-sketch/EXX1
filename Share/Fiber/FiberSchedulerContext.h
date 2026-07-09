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
//! @brief Fiber Scheduler Context
//!
//=============================================================================

#include "FiberDataTypes.h"
#include "FiberWeightedRoundRobinAlgorithm.h"
#include "MemAlloc.h"
#include "MemIo.h"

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
 * Creates an instance of a fiber context.
 *
 * @param[in ]  numberOfFibers  number of supported fibers
 * @param[in ]  threadInfo      information about the thread in which the fiber scheduler is running
 * @return                      the created fiber context instance.
 */
ATTR_ALWAYS_INLINE static FiberSchedulerContext_t* FiberSchedulerContext_CreateInstance(int numberOfFibers);

//-----------------------------------------------------------------------------
//  Inline function(s)
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static FiberSchedulerContext_t* FiberSchedulerContext_CreateInstance(int numberOfFibers)
{
    if (numberOfFibers > 32)
    {
        Debug_Log(cLogFiberScheduler, cLogError, ("FiberSchedulerContext_CreateInstance: Invalid number of fibers (%d). It should be 32 or less\n", numberOfFibers));
        HALT();
    }

    FiberSchedulerContext_t* pContext = (FiberSchedulerContext_t*)MEM_AllocDtcm((sizeof(FiberSchedulerContext_t) + (sizeof(Fiber_t) * (uint32_t)numberOfFibers)), 4);

    MEM_CLR(pContext, (sizeof(FiberSchedulerContext_t) + (sizeof(Fiber_t) * (uint32_t)numberOfFibers)));

    *pContext = (FiberSchedulerContext_t){ .numberOfFibers = numberOfFibers};

    MEM_CLR(pContext->fibers, (sizeof(Fiber_t) * (uint32_t)numberOfFibers));

    FiberWeightedRoundRobinAlgorithm_Initialize(pContext);

    return pContext;
}
