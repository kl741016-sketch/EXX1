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
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
*
* @file HalDramDqcSweep.h
*
* The Dram DQC sweeping APIs header file.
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
#define MAX_BYTES (8)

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
typedef enum DllSweepEdge_t
{
    cDllSweepPositive = 0,
    cDllSweepNegative = 1,
    cDllSweepDiagonal = 2
} DllSweepEdge_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  DDR Vref-DLL training.

    @param[in]  edge        edge of training(positive, negative or both).

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_VrefDllSweep(DllSweepEdge_t edge, Dram_DllResult_t *dllResult);

//-----------------------------------------------------------------------------
/**
    @brief  Sets the Vref of SoC size.

    @param[in]  range       Vref range
    @param[in]  vref        Vref value
    @param[in]  ddrType     ddr Type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SetSocVrefDac(VrefRange_t range, uint32_t vref, DramType_t ddrType);

//-----------------------------------------------------------------------------
/**
    @brief  Restore the Vref setting of SoC size.

    @param[in]  range       pointer to Vref range
    @param[in]  vref        pointer to Vref value

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveSocVref(VrefRange_t* range, uint32_t* vref);

//-----------------------------------------------------------------------------
/**
    @brief  Save DLL registers.

    @param[in]  pDll        pointer to the memory to store DLL register date

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDllReg(uint32_t const* pDll);

//-----------------------------------------------------------------------------
/**
    @brief  Restore DLL registers.

    @param[in]  pDll        pointer to the memory to restore DLL register date

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDllReg(uint32_t* pDll);

//-----------------------------------------------------------------------------
/**
    @brief  Dump the registers releated to Vref-DLL training.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_VrefDllDump(Printf_t print);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

void ClearDllPhselWindow(void);

#ifdef __cplusplus
}
#endif

