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
//! @brief Fiber Scheduler
//!
//=============================================================================

#include "Debug.h"
#include "FiberDataTypes.h"
#include "FiberWeightedRoundRobinAlgorithm.h"
#include "HalCpu.h"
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
typedef void (*OnFiberSchedulerInitializedFptr_t)(void);

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface Functions
//-----------------------------------------------------------------------------

/**
 * Checks if a fiber has been registered.
 *
 * @param[in ]      fiberId     ID of the fiber to be checked
 * @return                      true when the fiber has been registered, false otherwise
 */
bool FiberScheduler_IsFiberRegistered(FiberId_t fiberId);

/**
 * Checks if the fiber is active.

 * @param[in ]      fiberId     ID of the fiber to be checked
 * @return                      True if the fiber is active. False otherwise.
 */
bool FiberScheduler_IsFiberActive(FiberId_t fiberId);

/**
 * Activates a fiber.
 * After activation the fiber scheduler will start scheduling the fiber.

 * @param[in ]      fiberId     ID of the fiber to be activated
 */
void FiberScheduler_ActivateFiber(FiberId_t fiberId);

/**
 * Deactivates a fiber.
 * The fiber will not longer be called by the fiber scheduler.
 * @param[in ]      fiberId     ID of the fiber to be deactivated
 */
void FiberScheduler_DeactivateFiber(FiberId_t fiberId);

/**
 * Schedules registered fibers.
 * This function exits when all registered fibers are deactivated.
 *
 */
void FiberScheduler_Run(void);

/**
 * Returns the current fiber.
 *
 * @return                      the current fiber.
 */
FiberId_t FiberScheduler_GetCurrent(void);

/**
 * Dumps the fiber scheduler context.
 *
 */
void FiberScheduler_DebugDump(void);

/**
 * Registers a fiber.
 *
 * @param[in ]  partition   partition
 * @param[in ]  fiberId     fiber ID
 * @param[in ]  fiberFptr   fiber execution function pointer
 * @param[in ]  activate    activate immediately or keep fiber dormant until activated
 * @param[in ]  weight      weight of the fiber
 */
void FiberScheduler_RegisterFiber(FiberId_t fiberId, FiberFptr_t fiberFptr, bool activate, uint16_t weight);

/**
 * Sets the state of the fiber.
 *
 * @param[in ]  fiberId     fiber ID
 * @param[in ]  state       the new fiber state
 */
void FiberScheduler_SetState(FiberId_t fiberId, FiberState_t state);

/**
 * Sets the weight of the fiber.
 *
 * @param[in ]  fiberId     fiber ID
 * @param[in ]  weight      weight of the fiber
 */
void FiberScheduler_SetWeight(FiberId_t fiberId, uint16_t weight);

/**
 * Initialize partition's fiber.
 */
void FiberScheduler_Initialize(void);

//-----------------------------------------------------------------------------
//  Inline function(s)
//-----------------------------------------------------------------------------
