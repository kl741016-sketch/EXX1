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
* @file IdlePowerDown.h
*
* The IdlePowerDown module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalIrq.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
extern uint32_t gIdleCount;
extern bool     gIdleFlag;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define IDLE_COUNT_TO_POWERDOWN             (5000000)              // enter power down when reach
#define M7_IDLE_COUNT_TO_POWERDOWN          (IDLE_COUNT_TO_POWERDOWN / 20)  // enter power down when reach
#define MAX_IDLE_COUNT                      (0xFFFFFFFF)
#define IDLE_POWERDOWN_TIMEOUT              (M7_IDLE_COUNT_TO_POWERDOWN * 5)            // abort power down when reach (someone is busy)
//#define POWERDOWN_COUNT_TO_WAKE           (500000)            // leave power down when reach

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum IdleInfo_t
{
    cActive = 0,                // determine idle of all cores
    cPwrDwnReady,               // make another check for idle and if so, switch into low power mode
    cIdlePwrDwn                 // detecting if any interrupt is set, leaves by any selected field and back to active
} IdleInfo_t;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void PowerDown_CoreIdleEntry(void);

void PowerDown_FunctionDisable(void);

void PowerDown_FunctionEnable(void);

