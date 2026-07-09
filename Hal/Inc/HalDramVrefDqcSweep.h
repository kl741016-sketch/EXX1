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
/***********************************************************************************
*
* @file HalDramVrefDqcSweep.h
*
* The Dram Vref-DQC sweeping APIs header file.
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
    @brief  DDR side Vref-DQ training.

    @param[in]  void

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_VrefDqcSweep(void);

//-----------------------------------------------------------------------------
/**
    @brief  Set DDR side Vref value.

    @param[in]  range       Vref range
    @param[in]  vref        Vref value
    @param[in]  ddrType     ddr Type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SetDdrVref(VrefRange_t range, uint32_t vref, DramType_t ddrType);

//-----------------------------------------------------------------------------
/**
    @brief  Save  DDR side Vref value.

    @param[in]  range       pointer of the memory used to save Vref range
    @param[in]  vref        pointer of the memory used to save Vref value

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDdrVref(VrefRange_t *range, uint32_t *vref);

//-----------------------------------------------------------------------------
/**
    @brief  Dump Vref-DQC training result registers.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_VrefDqcDump(Printf_t print);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif

