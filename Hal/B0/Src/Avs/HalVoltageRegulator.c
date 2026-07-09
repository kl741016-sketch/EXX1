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
* @file HalVoltageRegulator.c
*
* The voltage regulato module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ModuleSectionFast.h"
#include "HalDebug.h"
#include "HalI2C.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static const uint32_t cMinimumMVoltage = 800;
static const uint32_t cMaximumMVoltage = 988;
static const DeviceLocation_t voltRegulatorForCoreAndSoc88PG870xLocation =
{
    cI2cPort1, 0x18
};

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef enum VoltRegulatorRegs_t
{
    cVoltRegulatorReg1_Status         = 0x01,       ///< Register 1 - status register
    cVoltRegulatorReg2_Control        = 0x02,       ///< Register 2 - system control register
    cVoltRegulatorReg3_Sleep_Control  = 0x04,       ///< Register 4 - sleep mode control register
    cVoltRegulatorReg05_Volt_Setting  = 0x05,       ///< Register 0x05 - voltage target setting in active mode.
    cVoltRegulatorReg06_Volt_Setting  = 0x06,       ///< Register 0x06 - voltage target setting in active mode.
    cVoltRegulatorReg07_Volt_Setting  = 0x07,       ///< Register 0x07 - voltage target setting in active mode.
    cVoltRegulatorReg08_Volt_Setting  = 0x08,       ///< Register 0x08 - voltage target setting in active mode.
    cVoltRegulatorReg0D_Volt_Setting  = 0x0d,       ///< Register 0x0d - voltage target setting in sleep mode.
    cVoltRegulatorReg0E_Buck_Control  = 0x0e,       ///< Register 0x0e - Buck control register.
    cVoltRegulatorReg33_Chip_Id       = 0x33        ///< Register 0x33 - chip ID
} VoltRegulatorRegs_t;

typedef enum VoltRegulatorBuck1OutputVoltageInActiveMode_t
{
    cVoltRegulatorBuckActiveSet_minimum = 0x10,     ///< minimum voltage value
    cVoltRegulatorBuckActiveSet_800mV   = 0x10,     ///< b'001_0000 = 0.8V
    cVoltRegulatorBuckActiveSet_8125mV  = 0x11,     ///< b'001_0001 = 0.8125V
    cVoltRegulatorBuckActiveSet_825mV   = 0x12,     ///< b'001_0010 = 0.825V
    cVoltRegulatorBuckActiveSet_8375mV  = 0x13,     ///< b'001_0011 = 0.8375V
    cVoltRegulatorBuckActiveSet_850mV   = 0x14,     ///< b'001_0100 = 0.85V
    cVoltRegulatorBuckActiveSet_8625mV  = 0x15,     ///< b'001_0101 = 0.8625V
    cVoltRegulatorBuckActiveSet_875mV   = 0x16,     ///< b'001_0110 = 0.875V
    cVoltRegulatorBuckActiveSet_8875mV  = 0x17,     ///< b'001_0111 = 0.8875V
    cVoltRegulatorBuckActiveSet_900mV   = 0x18,     ///< b'001_1000 = 0.9V
    cVoltRegulatorBuckActiveSet_9125mV  = 0x19,     ///< b'001_1001 = 0.9125V
    cVoltRegulatorBuckActiveSet_9250mV  = 0x1A,     ///< b'001_1010 = 0.925V
    cVoltRegulatorBuckActiveSet_9375mV  = 0x1B,     ///< b'001_1011 = 0.9375V
    cVoltRegulatorBuckActiveSet_950mV   = 0x1C,     ///< b'001_1100 = 0.95V
    cVoltRegulatorBuckActiveSet_9625mV  = 0x1D,     ///< b'001_1101 = 0.9625V
    cVoltRegulatorBuckActiveSet_975mV   = 0x1E,     ///< b'001_1111 = 0.975V
    cVoltRegulatorBuckActiveSet_9875mV  = 0x1F,     ///< b'001_1111 = 0.9875V
    cVoltRegulatorBuckActiveSet_maximum = 0x1F      ///< maximum voltage value
} VoltRegulatorBuck1OutputVoltageInActiveMode_t;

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
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void SetActiveVoltageOfOutput1(VoltRegulatorBuck1OutputVoltageInActiveMode_t voltage, DeviceLocation_t const * const pDeviceLocation);
static VoltRegulatorBuck1OutputVoltageInActiveMode_t GetVoltRegulatorBuck1OutputVoltageInActiveMode(uint32_t voltageInmV);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
void HalVoltageRegulator_SetVoltageOfCore(uint32_t voltageInmV)
{
    VoltRegulatorBuck1OutputVoltageInActiveMode_t voltageBuck;

    voltageBuck = GetVoltRegulatorBuck1OutputVoltageInActiveMode(voltageInmV);
    SetActiveVoltageOfOutput1(voltageBuck, &voltRegulatorForCoreAndSoc88PG870xLocation);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Set the voltage input to the Core to the given voltage

    @param[in]  voltage             voltage that is requested in microVolts
    @param[in]  pDeviceLocation     I2C device

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetActiveVoltageOfOutput1(VoltRegulatorBuck1OutputVoltageInActiveMode_t voltage, DeviceLocation_t const * const pDeviceLocation)
{
    uint8_t data[2];

    data[0] = (uint8_t)cVoltRegulatorReg08_Volt_Setting;
    data[1] = (uint8_t)voltage;

    if ((voltage < cVoltRegulatorBuckActiveSet_minimum) || (voltage > cVoltRegulatorBuckActiveSet_maximum)) ///< lint !e685 : Always evaluates to false
    {
        /// Need to limit the voltage setting
        Debug_Log(cLogCommon, cLogInfo, ("[ERROR !!!! set_value: data:%x]\n", data[1]));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("[set_regulator_value: port:%x, slave_addr:%X, data:%x, %x]\n", pDeviceLocation->port, pDeviceLocation->slaveAddress, data[0], data[1]));
        HalI2C_Write(pDeviceLocation, data, sizeof(data), true);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get the voltage

    @param[in]  voltageInmV     voltage that is microVolts

    @return     VoltRegulatorBuck1OutputVoltageInActiveMode_t
**/
//-----------------------------------------------------------------------------
static VoltRegulatorBuck1OutputVoltageInActiveMode_t GetVoltRegulatorBuck1OutputVoltageInActiveMode(uint32_t voltageInmV)
{
    VoltRegulatorBuck1OutputVoltageInActiveMode_t result = (VoltRegulatorBuck1OutputVoltageInActiveMode_t)0;

    if ((voltageInmV < cMinimumMVoltage) || (voltageInmV > cMaximumMVoltage)) ///< need to limit the voltage setting
    {
        Debug_Log(cLogCommon, cLogInfo, ("Invalid voltage: %dmV\n", voltageInmV));
    }
    else
    {
        uint32_t offset = voltageInmV - cMinimumMVoltage;
        uint32_t steps  = (offset * 10) / 125;

        result = (VoltRegulatorBuck1OutputVoltageInActiveMode_t)((uint32_t)cVoltRegulatorBuckActiveSet_minimum + steps);
    }

    return result;
}

