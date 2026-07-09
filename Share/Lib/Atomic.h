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
//! @brief Atomic operations
//!
//=============================================================================

#include "HalCpu.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// Atomic data type
typedef int Atomic_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface Functions
//-----------------------------------------------------------------------------

/**
 * NOTE: These atomic operations use LDREX/STREX instructions.
 *
 *  - SPM and DDR supports LDREX/STREX instructions between the different CPUs.
 *  - B1TCM 'only' supports LDREX/STREX instructions if those instructions were issued
 *    by the same CPU. So, it is only good for inter-processes communication amongst
 *    the same CPU, and not between different CPUs.
 */

/**
 * Performs an atomic addition to a variable.
 *
 * @param[in|out]  pAtomic  target variable
 * @param[in]      value    the value to be added to the target variable
 */
void Atomic_Add(Atomic_t* pAtomic, int value);

/**
 * Performs an atomic subtraction from a variable.
 *
 * @param[in|out]  pAtomic  target variable
 * @param[in]      value    the value to be subtraction from the target variable
 */
void Atomic_Subtract(Atomic_t* pAtomic, int value);

/**
 * Increments an atomic variable.
 *
 * @param[in|out]  pAtomic  target variable
 */
void Atomic_Increment(Atomic_t* pAtomic);

/**
 * Decrements an atomic variable.
 *
 * @param[in|out]  pAtomic  target variable
 */
void Atomic_Decrement(Atomic_t* pAtomic);

//-----------------------------------------------------------------------------
//  Inline Functions
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static void Atomic_Add(Atomic_t* pAtomic, int value)
{
    HalCpu_AtomicAdd(pAtomic, value);
}

ATTR_ALWAYS_INLINE static void Atomic_Subtract(Atomic_t* pAtomic, int value)
{
    HalCpu_AtomicSubtract(pAtomic, value);
}

ATTR_ALWAYS_INLINE static void Atomic_Increment(Atomic_t* pAtomic)
{
    HalCpu_AtomicAdd(pAtomic, 1);
}

ATTR_ALWAYS_INLINE static void Atomic_Decrement(Atomic_t* pAtomic)
{
    HalCpu_AtomicSubtract(pAtomic, 1);
}
