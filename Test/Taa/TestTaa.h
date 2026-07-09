// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file TestTaa.h
//! @brief Test TAA Header file.
//!
//=============================================================================
#pragma once
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
/**
 *   @brief The basic unit test cases for TAA part on HW platform
 *
 *   @param[in]  bMode                 TRUE:register mode
 *                                      FALSE: queue mode
 *    @param[in]  taaDumpMask           TRUE:dump the value of the buffer, include TCM and DRAM
 *                                      FALSE: no dump
 *
 *    @return     void
 */
void TaaTest_BasicTaaUt(bool taaDumpMask);

