/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*
* @file HalTMP112.c
*
* The TMP112 module APIs source file.
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "SharedVarsSoc.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalTMP112.h"
#include "Tsensor.h"
//#include "Temperature.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define ONE_SECOND_MS   1000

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
uint8_t gThermalData[2] = { 0 };
uint8_t gPointReg = TMP112_POINTER_REG_TEMPERATURE;
I2cDevice_t endDevIdx = cI2cNumberOfDevice;
uint32_t gTmp112Debug = false;

static uint16_t gSlaveAddr[] =
{
    I2C_ADDR_TMP_NAND,
    I2C_ADDR_TMP_DRAM,
    I2C_ADDR_TMP_BTM_NAND,
    I2C_ADDR_TMP_BTM
};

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
    @brief One-time initialization of TMP112.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void TMP112_OneTimeInit (void)
{
    #if 0
    ///Set Pointer register
    {
        uint8_t pointRegister = TMP112_POINTER_REG_TEMPERATURE;

        HalI2c_MasterWrite(cI2cPort0, I2C_ADDR_TMP_NAND, &pointRegister, ONE_BYTE, true);
        HalI2c_MasterWrite(cI2cPort0, I2C_ADDR_TMP_DRAM, &pointRegister, ONE_BYTE, true);
    }

    ///Detect temperature
    {
        MEM_CLR(gThermalData, TWO_BYTES);

        HalI2c_MasterRead(cI2cPort0, I2C_ADDR_TMP_NAND, gThermalData, TWO_BYTES, true);
        TMP112_RecordTemperature(cI2cDeviceTMP112_0);

        HalI2c_MasterRead(cI2cPort0, I2C_ADDR_TMP_DRAM, gThermalData, TWO_BYTES, true);
        TMP112_RecordTemperature(cI2cDeviceTMP112_1);
    }
    #endif

    /*
        4TB/8TB has 2 TMP112 sensors
        16TB has 4 TMP112 sensors
        Check third sensor slave address status
    */
    if (HalI2c_MasterRead (cI2cPort0, gSlaveAddr[cI2cDeviceTMP112_2], gThermalData, TWO_BYTES, true) != cEcNoError)
    {
        endDevIdx = cI2cDeviceTMP112_2;
    }

    HalSysTick_RegisterTimer(cTempDetect, ONE_SECOND_MS, TMP112_TempDetect, cSysTickModeContinuous);
}

//-----------------------------------------------------------------------------
/**
    @brief Detect DRAM/NAND temperature

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void TMP112_TempDetect (void)
{
    #if (THERMAL_BLOCKING_MODE != TRUE)
        // NAND thermal
        I2cCmd_PushPool(cI2cDeviceTMP112_0, cI2cMasterTx, NULL, ONE_BYTE, 0, &gPointReg);
        I2cCmd_PushPool(cI2cDeviceTMP112_0, cI2cMasterRx, TMP112_RecordTemperature, 0, TWO_BYTES, gThermalData);

        // DRAM thermal
        I2cCmd_PushPool(cI2cDeviceTMP112_1, cI2cMasterTx, NULL, ONE_BYTE, 0, &gPointReg);
        I2cCmd_PushPool(cI2cDeviceTMP112_1, cI2cMasterRx, TMP112_RecordTemperature, 0, TWO_BYTES, gThermalData);
    #else

        for (I2cDevice_t devIdx = cI2cDeviceTMP112_0; devIdx < endDevIdx; devIdx++)
        {
            Error_t error = cEcNoError;

            error |= HalI2c_MasterWrite(cI2cPort0, gSlaveAddr[devIdx], &gPointReg, ONE_BYTE, true);
            if (error != cEcNoError)
            {
                smTempRawData.wrFailCnt[devIdx]++;
            }

            error |= HalI2c_MasterRead (cI2cPort0, gSlaveAddr[devIdx], gThermalData, TWO_BYTES, true);
            if (error != cEcNoError)
            {
                smTempRawData.rdFailCnt[devIdx]++;
            }

            if (error == cEcNoError) TMP112_RecordTemperature(devIdx);
        }

    #endif

    Tsensor_TriggerTemperatureSample();
}

//-----------------------------------------------------------------------------
/**
    @brief Record NAND/DRAM temperature value

    @param[in] device

    @return   none
**/
//-----------------------------------------------------------------------------
void TMP112_RecordTemperature (I2cDevice_t device)
{
    I2cReadData2Byte_t dataRead;
    int32_t temperature = ERRORTEMP;

    if (gThermalData[0] != 0)
    {
        dataRead.all[0] = gThermalData[0];
        dataRead.all[1] = gThermalData[1];

        if(dataRead.b.bNegativeSign)
            temperature = ~dataRead.b.bHighByte + 1;
        else
            temperature = dataRead.b.bHighByte;
    }
    else
    {
        Debug_Log(cLogCommon, cLogError,("[THML]Dev:%d temp is 0\n", device));
    }

    MEM_CLR(gThermalData, TWO_BYTES);

    // D_PRINTF("[THML] 0x%02X 0x%02X, %d\n", dataRead.all[0], dataRead.all[1], temperature);

    if      (device == cI2cDeviceTMP112_0)   smTempRawData.nandTempRaw = temperature;
    else if (device == cI2cDeviceTMP112_1)   smTempRawData.dramTempRaw = temperature;
    else if (device == cI2cDeviceTMP112_2)   smTempRawData.btmNandTempRaw = temperature;
    else if (device == cI2cDeviceTMP112_3)   smTempRawData.btmTempRaw = temperature;
}

