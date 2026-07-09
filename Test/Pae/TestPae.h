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
* @file TestPae.h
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
#include "ErrorCodes.h"
#include "HalPae.h"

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
    @brief  PAE module mapping page setup.

    @param[in]  pageId        PAE page index
    @param[in]  pageBaseAddr  the base address of a core address range to be remapped a new range space, aligned with 16MB
    @param[in]  pageSize      the PAE page window size, aligned with 16MB
    @param[in]  remapAddr     the 37-bit address is mapped physical address, aligned with 16MB

    @return     Error_t     returns a error code
                            cEcError: setup fail
                            cEcNoError: setup passed
**/
//-----------------------------------------------------------------------------
Error_t Test_PaePageSetup(PaePageId_t pageId, uint32_t pageBaseAddr, uint32_t pageSize, uint64_t remapAddr);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

