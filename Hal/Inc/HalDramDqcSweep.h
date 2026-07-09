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
    @brief  Sweep DQC register to get a optimum DQC delay.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
uint16_t HalDram_DqcSweep(void);

//-----------------------------------------------------------------------------
/**
    @brief  Save DQ and DM registers for a specific byte lane.

    @param[in]  byte        byte lane of selected the DQ bus
    @param[in]  dq          pointer of the memory stored DQ register data
    @param[in]  dm          pointer of the memory stored DM regsiter data

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDqcDmReg(uint32_t byte, uint32_t* dq, uint32_t* dm);

//-----------------------------------------------------------------------------
/**
    @brief  Restore DQ and DM register for a specific byte lane.

    @param[in]  byte        byte lane of selected the DQ bus
    @param[in]  dq          pointer of the memory stored DQ register
    @param[in]  dm          DM regsiter data

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDqcDmReg(uint32_t byte, uint32_t const* dq, uint32_t dm);

//-----------------------------------------------------------------------------
/**
    @brief  Dump DQ and DM register.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_DqcDump(Printf_t print);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif

