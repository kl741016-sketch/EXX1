//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalIrq.h
*
* The IRQ module APIs header file.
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
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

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
typedef void (*IrqHandler_t)(uint32_t irq);

/// @brief  IRQ priority level of an interrupt
typedef enum
{
    cIrqPriorityLevel0  = 0,
    cIrqPriorityLevel1,
    cIrqPriorityLevel2,
    cIrqPriorityLevel3,
    cIrqPriorityLevel4,
    cIrqPriorityLevel5,
    cIrqPriorityLevel6,
    cIrqPriorityLevel7,
    cIrqPriorityLevel8,
    cIrqPriorityLevel9,
    cIrqPriorityLevel10,
    cIrqPriorityLevel11,
    cIrqPriorityLevel12,
    cIrqPriorityLevel13,
    cIrqPriorityLevel14,
    cIrqPriorityLevel15
} IrqPriorityLevel_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
