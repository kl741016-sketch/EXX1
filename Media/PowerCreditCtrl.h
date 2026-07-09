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
* @file PowerCreditCtrl.h
*
* The Power Credit Control APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/// @brief Power Credit Control Performance level
#define PCC_CREDIT_LOW_PERF                 (0)
#define PCC_CREDIT_MID_LOW_PERF             (1)
#define PCC_CREDIT_MID_PERF                 (2)
#define PCC_CREDIT_MID_HIGH_PERF            (3)
#define PCC_CREDIT_HIGH_PERF                (4)

#define PCC_MAX_ISOLATLION_SET_NUM          (64) // According the FCT Spec, there are 64 max isolated power credit count
#define PCC_POWER_CREDIT_REG_NUM            (16) // According the FCT Spec, there are 16 power credit register for firmware to define the power credit
#define PCC_MAX_DSM_CHN_NUM                 (16) // Max DSM Channel number

#define PCC_CREDIT_GRANULARITY              (1) // Default PCC granulity(For read, suppose read consume 1 unit)
#define PCC_CREDIT_WRITE_OP                 (4) // Default write op credit
#define PCC_CREDIT_ERASE_OP                 (4) // Default erase op credit
#define PCC_CREDIT_DISABLE_PCR              (0) // Zero, means PCC disabled

#define PCC_DEFAULT_CHANNEL_POWER_CREDIT    (0x10000)   // Give enough credit on channels
#define PCC_DEFAULT_ISOLATION_POWER_CREDIT  (0x10000)   // Give enough credit on isolate sets
#define PCC_DEFAULT_GLOBAL_MAX_CREDIT       (PCC_MAX_DSM_CHN_NUM * PCC_DEFAULT_CHANNEL_POWER_CREDIT)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Power Credit Control Param .
typedef union
{
    uint32_t dw[6];
    struct
    {
        uint32_t funcId;
        uint32_t param1;
        uint32_t param2;
        uint32_t param3;
        uint32_t param4;
        uint32_t param5;
    } field;
} FctPowerCreditParam_t;

/// @brief Power Credit Control configure Function ID
typedef enum
{
    cPccUseDefaultLevel = 0, // Set the Build in Power credit level
    cPccSetGloCredit    = 1, // Manual set global  credit
    cPccSetChCredit     = 2, // Manual set channel credit
    cPccSetIsoCredit    = 3, // Manual set iolates credit
    cPccSetPcr          = 4, // Manual set pcr value
    cPccSetLjpAccTime   = 5, // The Ljp Accumalation Time
    cPccDumpPowerCredit = 6, // Dump Power Credit
    cPccMaxFunId,            // Keep this at last line please!
} FctPccFuncId_t;

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
/**
 *  @brief Config Power Credit number.
    @param[in]  pPccConfig  parameters.

    @return     void
 */
DRAM_CODE void FctPcc_Configure(FctPowerCreditParam_t *pPccConfig);
