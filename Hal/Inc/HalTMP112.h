/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*
* @file HalTMP112.h
*
* The TMP112 module APIs header file.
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
#include "HalCpuSysTickM7.h"
#include "I2cCmd.h"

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
#define TMP112_POINTER_REG_TEMPERATURE      (0x00)
#define TMP112_POINTER_REG_CONFIG           (0x01)
#define TMP112_POINTER_REG_T_LOW            (0x02)
#define TMP112_POINTER_REG_T_HIGH           (0x03)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef union
{
    uint8_t all[2];
    struct{
        uint8_t bHighByte     :7;    ///< HighByte
        uint8_t bNegativeSign :1;
        uint8_t bPadding      :4;
        uint8_t bLowByte      :4;    ///< LowByte
    }b;
} I2cReadData2Byte_t;

typedef struct
{
    uint32_t rdWrFailCnt[8];
    Error_t error;
    uint32_t rawIrqSts;
    uint32_t abrtSrc;
} ThmlReadErrTraceLog;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void    TMP112_TempDetect (void);
void    TMP112_OneTimeInit (void);
void    TMP112_RecordTemperature (I2cDevice_t device);
int32_t TMP112_GetTempResultInCelsius (I2cReadData2Byte_t data);

