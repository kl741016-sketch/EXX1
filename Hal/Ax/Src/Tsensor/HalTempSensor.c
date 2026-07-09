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
/***********************************************************************************
*
* @file HalTempSensor.c
*
* The temperature sensor from SoC module APIs source file.
*
***********************************************************************************/
#include "RegApb.h"
#include "HalTempSensor.h"

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define cTemperatureScale  65536

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                       *
*                                                                                  *
***********************************************************************************/
static const int32_t cTemperatureGain = 0.394 * cTemperatureScale;
static const int32_t cTemperatureOffset = 128.9 * cTemperatureScale;
static const int32_t cVoltageGain = -2.333 * cTemperatureScale;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
   @brief Enable Temperature sensor.

    @param[in]  enable    true: enable, false:disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_Enable(bool enable)
{
    rApb.temperatureSensorControl0.b.TSEN_ADC_EN = (enable == true) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
   @brief Temperature sensor starts a conversion or measurement process.

    @param[in]  start    true: start, false: stop

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_StartProcess(bool start)
{
    rApb.temperatureSensorControl0.b.TSEN_ADC_START = (start == true) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
   @brief Reset temperature sensor digital clock divider.

    @param[in]  reset    true: reset, false: no reset

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_Reset(bool reset)
{
    rApb.temperatureSensorControl0.b.TSEN_RESET = (reset == true) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure temperature sensor calibration mode.

    @param[in]  mode    calibration mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_ConfigCalibrationMode(TsenCalMode_t mode)
{
    rApb.temperatureSensorControl0.b.TSEN_CAL = mode;
}

//-----------------------------------------------------------------------------
/**
    @brief Select temperature sensor mode.

    @param[in]  mode    temperature sensor mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectTempSensorMode(TsenMode_t mode)
{
    rApb.temperatureSensorControl0.b.TSEN_ADC_MODE = mode;
}

//-----------------------------------------------------------------------------
/**
    @brief Select TSEN channel.

    @param[in]  channel    remote temperature sensor channel

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectTempSensorChannel(TsenChannel_t channel)
{
    rApb.temperatureSensorControl0.b.TSEN_CH_SEL = channel;
}

//-----------------------------------------------------------------------------
/**
   @brief Enable temperature sensor measurement result averaging.

    @param[in]  enable    true: average 2 consecutive results, false: no average

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_EnableAvgNum(bool enable)
{
    rApb.temperatureSensorControl0.b.TSEN_AVG_BYPASS = (enable == true) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
   @brief Set hot/cold temperature threshold
          The thresould can only be set between 125 and -40 (in Celsius)

   @param[in]   highLimitTemperature    temperature too hot threshold (in Celsius)
   @param[in]   lowLimitTemperature     temperature too cold threshold (in Celsius)

   @return      Error_t                 cEcOutOfRange : invalid input parameter
                                        cEcError : error operation, hot threshold lower than cold threshold
                                        cEcNoError : no error
**/
//-----------------------------------------------------------------------------
Error_t HalTsen_SetHotColdThreshold(int32_t highLimitTemperature, int32_t lowLimitTemperature)
{
    int32_t hotTemperatureThreshold;
    int32_t coldTemperatureThreshold;

    if ((highLimitTemperature > 125) || (highLimitTemperature < -40) || (lowLimitTemperature > 125) || (lowLimitTemperature < -40))
    {
        return cEcOutOfRange;
    }

    if (highLimitTemperature < lowLimitTemperature)
    {
        return cEcError;
    }

    hotTemperatureThreshold = ((highLimitTemperature * cTemperatureScale) - cTemperatureOffset) / cTemperatureGain;
    rApb.temperatureSensorControl1.b.TSEN_2_HOT_INT_THR = (uint16_t)hotTemperatureThreshold;

    coldTemperatureThreshold = ((lowLimitTemperature * cTemperatureScale) - cTemperatureOffset) / cTemperatureGain;
    rApb.temperatureSensorControl1.b.TSEN_2_CLD_INT_THR = (uint16_t)coldTemperatureThreshold;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get value of interrupt pending status.
            BIT 13: Too hot interrupt status
            BIT 14: Too cold interrupt status
            BIT 15: Sample done interrupt status

    @param[in]  None

    @return     uint32_t     return the value of interrupt pending status
**/
//-----------------------------------------------------------------------------
uint32_t HalTsen_GetInterruptStatus(void)
{
    return rApb.temperatureSensorStatus1.all;
}
//-----------------------------------------------------------------------------
/**
    @brief  Get value of temperature sensor status.
            BIT 00: Internal sensor
            BIT 01: On chip rempte ADC sensor
            BIT 10: On chip rempte sensor
            BIT 11: Off chip rempte sensor, or external reference input for ADC calibration

    @param[in]  None

    @return     uint32_t     return the value of temperature sensor status
**/
//-----------------------------------------------------------------------------
uint32_t HalTsen_GetTempSensorModeStatus(void)
{
    return rApb.temperatureSensorControl0.b.TSEN_ADC_MODE;
}
//-----------------------------------------------------------------------------
/**
    @brief  Get value of temperature sensor channel status.
            BIT 000: TSEN_INP[0]/TSEN_INN[0]/TSEN_DVBE[0] for off chip remote temperature sensor through pins
            BIT 001: TSEN_INP[1]/TSEN_INN[1]/TSEN_DVBE[1] for on chip remote temperature sensor in the area of Cluster0 and Cluster1
            BIT 010: TSEN_INP[2]/TSEN_INN[2]/TSEN_DVBE[2] for on chip remote temperature sensor in the area of NVMe and FCT
            
    @param[in]  None

    @return     uint32_t     return the value of temperature sensor status
**/
//-----------------------------------------------------------------------------
uint32_t HalTsen_GetTempSensorChannelStatus(void)
{
    return rApb.temperatureSensorControl0.b.TSEN_CH_SEL;
}

//-----------------------------------------------------------------------------
/**
   @brief Clear temperature sensor interrupt status

   @param[in]   type    temperature sensor interrupt type

   @return      N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_ClearTsenInterruptStatus(TsenIntType_t type)
{
    rApb.temperatureSensorControl1.all |= BIT(type);
    rApb.temperatureSensorControl1.all &= (~BIT(type));
}

//-----------------------------------------------------------------------------
/**
    @brief  Check temperature sensor ready.

    @param[in]  None

    @return     bool    true : ready, false: not ready
**/
//-----------------------------------------------------------------------------
bool HalTsen_IsSampleDone(void)
{
    return (rApb.temperatureSensorStatus1.b.TSEN_SAMPL_DONE_PEND == 1) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get temperature sensor result in celsius.

    @param[in]  None

    @return     int32_t    return the value of temperature sensor result in celsius
**/
//-----------------------------------------------------------------------------
int32_t HalTsen_GetTempResultInCelsius(void)
{
    int16_t dout;
    int32_t temperature;

    /// Retrieve data from TSEN_DATA_RDY (RF011518Ch [9:0]).
    dout = (uint16_t)rApb.temperatureSensorStatus1.b.TSEN_DATA_RDY;
    dout <<= 6;
    dout >>= 6;

    
    /// convert the 10-bit temperature reading to temperature in Celsius:
    /// value(in Celsius) = Output data * Gain + Offset
    /// where in default Gain = 0.394; Offset = 128.9
    /// use fixed point operation for (float)dout * gain + offset
    temperature = ((dout * cTemperatureGain) + cTemperatureOffset) / cTemperatureScale;
    //temperature = dout; 
    return temperature;
}

//-----------------------------------------------------------------------------
/**
   @brief Enable Voltage sensor.

    @param[in]  enable    true: enable, false:disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalADCsen_Enable(bool enable)
{
    rApb.temperatureSensorVoltageMonitor.b.VOLTAGE_MONITOR_SELECT_ENABLE = (enable == true) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Select Voltage sensor to be monitored.

    @param[in]  VolSenor    remote voltage sensor 

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalADCsen_SelectVoltageSensor(ADCsenMonitor_t VolSenor)
{
    rApb.temperatureSensorVoltageMonitor.b.VOLTAGE_MONITOR_SELECT = VolSenor;
}

//-----------------------------------------------------------------------------
/**
    @brief Select ADC channel.

    @param[in]  channel    remote voltage sensor channel

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectADCSensorChannel(ADCsenChannel_t channel)
{
    rApb.temperatureSensorControl0.b.TSEN_ADC_CH_SEL = channel;
}

//-----------------------------------------------------------------------------
/**
    @brief Get value of the voltage sensor status.

    @return     N/A
**/
//-----------------------------------------------------------------------------
uint32_t HalTsen_GetADCSensorStatus(void)
{
    return rApb.temperatureSensorVoltageMonitor.b.VOLTAGE_MONITOR_SELECT;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get voltage sensor result in millivolts.

    @param[in]  None

    @return     int32_t    return the value of voltage sensor result in millivolts
**/
//-----------------------------------------------------------------------------
int32_t HalADCsen_GetVolResultInMillivolts(void)
{
    int16_t dout;
    int32_t voltage;

    /// Retrieve data from TSEN_DATA_RDY (RF011518Ch [9:0]).
    dout = (uint16_t)rApb.temperatureSensorStatus1.b.TSEN_DATA_RDY;
    dout <<= 6;
    dout >>= 6;

    
    /// convert the 10-bit voltage reading to voltage in millivolts:
    /// value (in millivolts) = Output data * Gain 
    /// where in default Gain = -2.333; 
    /// use fixed point operation for (float)dout * gain 
    voltage = (dout * cVoltageGain) / cTemperatureScale;
    //voltage = dout; 
    return voltage;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
