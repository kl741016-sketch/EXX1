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
* @file HalDramTrainTest.h
*
* The Dram training test APIs header file.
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
typedef enum TrainTestType_t
{
    cDramTrainTestWrite = 0,
    cDramTrainTestRead  = 1,
} TrainTestType_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  DDR memory 64-bits access testing for a specific byte.

    @param[in]  byte        byte number of 64-bits data
    @param[in]  pTestBase   test base address
    @param[in]  size        test size
    @param[in]  rw          read or write test

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t HalDram_TrainTestByte64(uint32_t byte, uint64_t* pTestBase, uint32_t size, TrainTestType_t rw);

//-----------------------------------------------------------------------------
/**
    @brief  DDR memory 32-bits access testing for a specific byte.

    @param[in]  pTestBase   test base address
    @param[in]  size        test size
    @param[in]  rw          read or write test

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t HalDram_TrainTest(uint32_t* pTestBase, uint32_t size, TrainTestType_t rw);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif

