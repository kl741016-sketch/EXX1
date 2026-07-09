// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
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

/***********************************************************************************
*
* @file HalDramTraining.h
*
* The Dram training APIs header file.
*
***********************************************************************************/
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalDram.h"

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
    @brief  DDR write leveling for training DQS-CLOCK.

    @param[in]  pClockByteLanes     data mapping associate with the clock signal
    @param[in]  numClks             number of clocks needs to training
    @param[in]  dqs_perbyte         dqs per byte sequence

    @return     Error_t             return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_WriteLeveling(const uint32_t* pClockByteLanes, uint32_t numClks,const uint32_t* dqs_perbyte, uint32_t caDelay);

//-----------------------------------------------------------------------------
/**
    @brief  Save DQS register.

    @param[in]  pDqs        pointer to the memory to save the register

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDqsReg(uint32_t* pDqs);

//-----------------------------------------------------------------------------
/**
    @brief  Restore DQS register.

    @param[in]  pDqs        pointer to the memory saved the register

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDqsReg(uint32_t const* pDqs);

//-----------------------------------------------------------------------------
/**
    @brief  DQS register dumping.

    @param[in]  print       Call back of debug output

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_WriteLevelingDump(Printf_t print);

uint32_t HalDram_GetPLLAKVCO();
uint32_t HalDram_GetPLLAClkDivSel();


/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
