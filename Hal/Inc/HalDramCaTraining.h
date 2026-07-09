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
// #include "HalDram.h"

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
typedef enum DdrTestMode_t
{
    cDdrCpuTest = 0,
    cDdrCbtTest
} DdrTestMode_t;
typedef uint32_t CaBitMapArray_t[2][6];
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  DDR CA bus training.

    @param[in]  ckMap       clock signal mapping
    @param[in]  caBitMap    CA to DQ signal mapping
    @param[in]  numClks     number of clocks needs to training
    @param[in]  type        DDR type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_CaTraining(const uint32_t * ckMap,CaBitMapArray_t *const pCaBitMapArray, uint32_t numClks, DdrTestMode_t type);

//-----------------------------------------------------------------------------
/**
    @brief  Save CA delay configuration register.

    @param[in]  pCa         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCaReg(uint32_t* pCa);

//-----------------------------------------------------------------------------
/**
    @brief  Save CS delay configuration register.

    @param[in]  pCs         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCsReg(uint32_t* pCs);

//-----------------------------------------------------------------------------
/**
    @brief  Save clock signal delay configuration register.

    @param[in]  pCk         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCkReg(uint32_t* pCk);

//-----------------------------------------------------------------------------
/**
    @brief  Resotre CA bus signal delay configuration register.

    @param[in]  pCa         pointer memory saved the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCaReg(uint32_t const* pCa);

//-----------------------------------------------------------------------------
/**
    @brief  Resotre CS signal delay configuration register.

    @param[in]  cs          CS delay vlaue

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCsReg(uint32_t cs);

//-----------------------------------------------------------------------------
/**
    @brief  Resotre clock signal delay configuration register.

    @param[in]  pCk         pointer memory saved the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCkReg(uint32_t const* pCk);

//-----------------------------------------------------------------------------
/**
    @brief  Dump DDR CA training registers.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
// void HalDram_CaRegdump(Printf_t print);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif

