// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalTempSensor.h
*
* The Temperature sensor module APIs header file.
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
#include "ErrorCodes.h"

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
/// @brief The calibration mode of temperature sensor
typedef enum
{
    cCalMode0 = 0,        ///< Automatic self-offset calibration skipped, temperature sensor in normal mode.
    cCalMode1,            ///< Automatic self-offset calibration skipped, temperature sensor in ADC gain calibration mode.
    cCalMode2,            ///< Automatic self-offset calibration enforced, temperature sensor in normal mode.
    cCalMode3             ///< Automatic self-offset calibration enforced, temperature sensor in ADC gain calibration mode.
} TsenCalMode_t;

/// @brief The Irq id of temperature sensor
typedef enum
{
    cIrqTsenHot  = 0,           ///< Tsen hot
    cIrqTsenCold,               ///< Tsen cold
    cNumberOfTsenIrq            ///< Number of Tsen irq
} TsenIrqId_t;

/// @brief The interrupt status id of temperature sensor
typedef enum
{
    cIntSampleDone = 26,        ///< Sample done interrupt status
    cIntTooCold,                ///< Too cold interrupt status
    cIntTooHot,                 ///< Too hot interrupt status
} TsenIntType_t;

/// @brief The mode of temperature sensor
typedef enum
{
    cTempMode0 = 0,             ///< Internal Sensor
    cTempMode1,                 ///< On chip remote ADC sensor
    cTempMode2,                 ///< On chip remote sensor
    cTempMode3                  ///< Off chip remote sensor, or external reference input for ADC calibration
} TsenMode_t;

/// @brief The TSEN channel 
typedef enum
{
    cTempChannel0 = 0,          ///< TSEN_INP[0]/TSEN_INN[0]/TSEN_DVBE[0] for off chip remote temperature sensor through pins
    cTempChannel1,              ///< TSEN_INP[1]/TSEN_INN[1]/TSEN_DVBE[1] for on chip remote temperature sensor in the area of Cluster0 and Cluster1
    cTempChannel2,              ///< TSEN_INP[2]/TSEN_INN[2]/TSEN_DVBE[2] for on chip remote temperature sensor in the area of NVMe and FCT
} TsenChannel_t;

// @brief The Voltage Monitor 
typedef enum
{ 
    cDisable = 0,       
    cChipTop,              
    cCPUcluster0,
    cCPUcluster1,
    cUniTop1,
    cUniTop2,
    cDDRtop,
    cFCT = 9,
    cECU,
    cNVME,
    cMAES,
    cPCIEX4,
} ADCsenMonitor_t;

/// @brief The ADC channel 
typedef enum
{
    cADCChannel0 = 0,          ///< TSEN_INP[0]/TSEN_INN[0]/TSEN_DVBE[0] for off chip remote temperature sensor through pins
    cADCChannel1,              ///< TSEN_INP[1]/TSEN_INN[1]/TSEN_DVBE[1] for on chip remote temperature sensor in the area of Cluster0 and Cluster1
} ADCsenChannel_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
   @brief Enable Temperature sensor.

    @param[in]  enable    true: enable, false:disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_Enable(bool enable);

//-----------------------------------------------------------------------------
/**
   @brief Temperature sensor starts a conversion or measurement process.

    @param[in]  start    true: start, false:stop

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_StartProcess(bool start);

//-----------------------------------------------------------------------------
/**
   @brief Reset temperature sensor digital clock divider.

    @param[in]  reset    true: reset, false: no reset

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_Reset(bool reset);

//-----------------------------------------------------------------------------
/**
   @brief Configure temperature sensor calibration mode.

    @param[in]  mode    calibration mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_ConfigCalibrationMode(TsenCalMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Enable temperature sensor measurement result averaging.

    @param[in]  enable    true: average 2 consecutive results, false: no average

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_EnableAvgNum(bool enable);

//-----------------------------------------------------------------------------
/**
   @brief Set hot/cold temperature threshold

   @param[in]   highLimitTemperature    temperature too hot threshold
   @param[in]   lowLimitTemperature     temperature too cold threshold

   @return      Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalTsen_SetHotColdThreshold(int32_t highLimitTemperature, int32_t lowLimitTemperature);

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
uint32_t HalTsen_GetInterruptStatus(void);
uint32_t HalTsen_GetTempSensorModeStatus(void);
uint32_t HalTsen_GetTempSensorChannelStatus(void);
//-----------------------------------------------------------------------------
/**
   @brief Clear temperature sensor interrupt status

   @param[in]   type     temperature sensor interrupt type

   @return      N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_ClearTsenInterruptStatus(TsenIntType_t type);

//-----------------------------------------------------------------------------
/**
    @brief  Check temperature sensor ready.

    @param[in]  None

    @return     bool    true : ready, false: not ready
**/
//-----------------------------------------------------------------------------
bool HalTsen_IsSampleDone(void);

//-----------------------------------------------------------------------------
/**
    @brief  Get temperature sensor result in celsius.

    @param[in]  None

    @return     int32_t    return the value of temperature sensor result in celsius
**/
//-----------------------------------------------------------------------------
int32_t HalTsen_GetTempResultInCelsius(void);

//-----------------------------------------------------------------------------
/**
    @brief Select temperature sensor mode.

    @param[in]  mode    temperature sensor mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectTempSensorMode(TsenMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Select TSEN channel.

    @param[in]  channel    remote temperature sensor channel

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectTempSensorChannel(TsenChannel_t channel);

//-----------------------------------------------------------------------------
/**
   @brief Enable Voltage sensor.

    @param[in]  enable    true: enable, false:disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalADCsen_Enable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Select Voltage sensor to be monitored.

    @param[in]  VolSenor    remote voltage sensor 

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalADCsen_SelectVoltageSensor(ADCsenMonitor_t VolSenor);

//-----------------------------------------------------------------------------
/**
    @brief Select ADC channel.

    @param[in]  channel    remote voltage sensor channel

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalTsen_SelectADCSensorChannel(ADCsenChannel_t channel);

//-----------------------------------------------------------------------------
/**
    @brief Get value of the voltage sensor status.

    @return     N/A
**/
//-----------------------------------------------------------------------------
uint32_t HalTsen_GetADCSensorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief  Get voltage sensor result in millivolts.

    @param[in]  None

    @return     int32_t    return the value of voltage sensor result in millivolts
**/
//-----------------------------------------------------------------------------
int32_t HalADCsen_GetVolResultInMillivolts(void);

#ifdef __cplusplus
}
#endif
