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
//! @file   Tsensor.c
//! @brief  The temperature sensor module routines.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "Tsensor.h"
#include "MrvlGen.h"
#include "HalIrqNvic.h"
#include "AutoInit.h"
#include "SharedVarsSoc.h"

//-----------------------------------------------------------------------------
// Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Variable Definitions
//-----------------------------------------------------------------------------
bool gThmlFinish = false;
//-----------------------------------------------------------------------------
// Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Function Definitions
//-----------------------------------------------------------------------------

DRAM_CODE void Tsensor_OneTimeInit(void)
{
    HalTsen_ClearTsenInterruptStatus(cIntSampleDone);

    /// 1. Write a 0h to TSEN_ADC_START (RF0115180h [29])
    HalTsen_StartProcess(false);

    /// 2. Reset the temperature sensor by writing 0h to TSEN_ADC_EN (R10115180h [30]) and 1h to TSEN_RESET (R10115180h [12]).
    HalTsen_Enable(false);
    HalTsen_Reset(true);

    /// 3. Program the static control registers to the appropriate settings.
    HalTsen_SetHotColdThreshold(120,-10);
    HalTsen_ConfigCalibrationMode(cCalMode2);

    /// 4. Write 0h to TSEN_RESET (R10115180h [12]).
    HalTsen_Reset(false);

    /// 5. Write 1h to TSEN_ADC_EN (R10115180h [30]).
    HalTsen_Enable(true);
}

int32_t Tsen_Read(void)
{
    bool bTimeout;
    int32_t value = 0;

    /// 6. Write 1h to TSEN_ADC_START (R10115180h [29]).
    HalTsen_StartProcess(true);

    /// 7. Wait for TSEN_SAMPL_DONE_PEND (R1011518Ch [15]) to be asserted, and retrieve data.
    Mrvl_WaitUntil(HalTsen_IsSampleDone(), 150000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("TimeOut!! TSEN_SAMPL_DONE_PEND : %d\n", HalTsen_IsSampleDone()));
    }

    ///Voltage sensor
    if (HalTsen_GetTempSensorModeStatus() == cTempMode1)
    {
        value = HalADCsen_GetVolResultInMillivolts();
    }
    else ///temperature sensor
    {
        value = HalTsen_GetTempResultInCelsius();
    }

    HalTsen_StartProcess(false);
    HalTsen_ClearTsenInterruptStatus(cIntSampleDone);

    return value;
}

//Switching between temperature sensore and voltage sensor
void Tsen_SelectSensor(TsenMode_t mode, TsenChannel_t channel ,ADCsenMonitor_t ADCsensor)
{
    /// Interrupt flag clear.
    HalTsen_ClearTsenInterruptStatus(cIntSampleDone);

    //disable sensor
    HalTsen_StartProcess(false);
    HalADCsen_Enable(false);
    HalTsen_Enable(false);   
    
    ///wait at least 8 us
    HalTimer_DelayUsec(8);
    
    //assert reset
    HalTsen_Reset(true);

    ///hold at least 4 us to release
    HalTimer_DelayUsec(4);
    
    ///Voltage sensor
    if (mode == cTempMode1)
    {   
        HalTsen_SelectTempSensorMode(mode);
        HalTsen_SelectADCSensorChannel(cADCChannel1);
        HalADCsen_SelectVoltageSensor(ADCsensor);
        HalADCsen_Enable(true);
    }
    else ///Temperature sensor
    {
        HalTsen_SelectTempSensorMode(mode);
        HalTsen_SelectTempSensorChannel(channel);
    }

    HalTsen_Reset(false);
    HalTsen_Enable(true);  
}

void Tsensor_ClearAllInterrupt(void)
{
    HalTsen_ClearTsenInterruptStatus(cIntSampleDone);
    HalTsen_ClearTsenInterruptStatus(cIntTooCold);
    HalTsen_ClearTsenInterruptStatus(cIntTooHot);
}

void Tsensor_TriggerTemperatureSample(void)
{
    /// 6. Write 1h to TSEN_ADC_START (R10115180h [29]).
    Tsensor_ClearAllInterrupt();

    # if (TSENSOR_ONE_TEMPERATURE != true)
    /// internal sensor
    Tsen_SelectSensor(cTempMode0, cTempChannel0, cDisable);
    #endif
    gThmlFinish = false;
    HalIrqNvic_Enable(cIrqTsen);
    HalTsen_StartProcess(true);
}

void Tsensor_IrqHandler(uint32_t irq)
{
    HalIrqNvic_Disable(cIrqTsen);
    Tsensor_ClearAllInterrupt();
    HalTsen_StartProcess(false);

    #if (TSENSOR_ONE_TEMPERATURE != true)
    if (HalTsen_GetTempSensorChannelStatus() == cTempChannel0)
    {
        smTempRawData.socTempRaw.internalTemp = HalTsen_GetTempResultInCelsius();
        /// cluster0 and cluster1
        Tsen_SelectSensor(cTempMode2, cTempChannel1, cDisable);
        HalTsen_StartProcess(true);
    }
    else if (HalTsen_GetTempSensorChannelStatus() == cTempChannel1)
    {
        smTempRawData.socTempRaw.clusterTemp = HalTsen_GetTempResultInCelsius();
        /// Nvme and FCT
        Tsen_SelectSensor(cTempMode2, cTempChannel2, cDisable);
        HalTsen_StartProcess(true);
    }
    else
    {
        smTempRawData.socTempRaw.nvmeAndfctTemp = HalTsen_GetTempResultInCelsius();
        gThmlFinish = true;
    }
    #else
    smTempRawData.socTempRaw.internalTemp = HalTsen_GetTempResultInCelsius();
    gThmlFinish = true;
    #endif
}

//-----------------------------------------------------------------------------
// Private Function Definitions
//-----------------------------------------------------------------------------

