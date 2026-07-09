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
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//!
//! @file   Tsensor.h
//! @brief  The temperature sensor module routines head file.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
// Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "HalTempSensor.h"
#include "SystemTimers.h"

//-----------------------------------------------------------------------------
// Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public interface functions
//-----------------------------------------------------------------------------
/**
 *  @brief Temperature sensor init.
 */
void Tsensor_OneTimeInit(void);

/**
 *  @brief Temperature degree read.
 *
 *  @return     int32_t    Temperature degree in celsius.
 */
int32_t Tsen_Read(void);


void Tsen_SelectSensor(TsenMode_t mode, TsenChannel_t channel ,ADCsenMonitor_t ADCsensor);
void Tsensor_ClearAllInterrupt(void);
void Tsensor_TriggerTemperatureSample(void);
void Tsensor_IrqHandler(uint32_t irq);

extern bool gThmlFinish;
//-----------------------------------------------------------------------------
// Inline functions
//-----------------------------------------------------------------------------
