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
* @file TestMpu.h
*
* The memory protect module test routines head file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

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
    @brief  Mpu module enable/disable test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuEnable(void);

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region configration test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuSetupRegion(void);

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region access permission setting test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuAccessPermission(void);

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Through. No Write-Allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteThrough(void);

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Back. No Write-Allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteBack(void);

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Back. Write and read allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteReadAllocate(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

