// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

/***********************************************************************************
*
* @file DramEccTraining.h
*
* The Dram Ecc training APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalDram.h"
#include "HalDramVrefDllSweep.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  DDR Dll-Dq-Dqc training.

    @param[in]  edge        edge of training(positive, negative or both).
    @param[in]  byte        byte lane of selected the DQ bus.

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t Dram_DllDqDqcSweepEcc(DllSweepEdge_t edge, uint32_t byte);

//-----------------------------------------------------------------------------
/**
    @brief  DDR Ecc prefill.

    @param[in]  startAddr   start address to fill.
    @param[in]  endAddr     end address.
    @param[in]  pattn       the data pattern to fill.

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t Dram_EccPreFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattn);
// Error_t Dram_EccZeroFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
