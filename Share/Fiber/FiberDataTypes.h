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
//! @brief Fiber Data Types
//!
//=============================================================================

#include "KernelUser.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

struct FiberSchedulerContext_t;  // forward declaration

/// Fiber identifier
typedef uint16_t FiberId_t;

/**
 * Fiber execution function pointer.
 */
typedef void (*FiberFptr_t)(void);

/// Fiber algorithm data.
typedef struct FiberAlgorithm_t
{
    union
    {
        struct
        {
            uint32_t        activeBitmap;               ///< Shadow from the actual active bitmap.
            uint16_t        counter;                    ///< fiber weight counter
        } weightedRoundRobin;
    } data;
} FiberAlgorithm_t;

/// Fiber algorithm parameters
typedef union FiberAlgorithmParams_t
{
    uint16_t                all;                        ///< base
    struct
    {
        uint16_t            weight;                     ///< fiber weight
    } weightedRoundRobin;
} FiberAlgorithmParams_t;

/// Fiber states
typedef enum FiberState_t
{
    cFiberStateDeactivated               = 0,           ///< Fiber is deactivated and will not be scheduled (default)
    cFiberStateActive                                   ///< Fiber is active and will be scheduled
} FiberState_t;

/// Fiber parameters
typedef struct Fiber_t
{
    FiberFptr_t             fiberFptr;                  ///< Fiber execution function pointer
    FiberAlgorithmParams_t  algorithmParams;            ///< Algorithm parameters
} Fiber_t;

/// Fiber scheduler context parameters
typedef struct FiberSchedulerContext_t
{
    int                     numberOfFibers;             ///< number of fibers
    FiberId_t               current;                    ///< fiber currently being executed
    FiberAlgorithm_t        algorithm;                  ///< scheduler algorithm
    uint32_t                activeBitmap;               ///< Bitmap of all active fibers. 1 = active, 0 = deactivated.
    Fiber_t                 fibers[];                   ///< list of fibers. note: must be last struct parameter.
} FiberSchedulerContext_t;

//-----------------------------------------------------------------------------
//  Interface Functions
//-----------------------------------------------------------------------------
