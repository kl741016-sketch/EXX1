/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HwConfig.h"
#include "Telemetry.h"

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define ERRORTEMP                       (0xFF)

#define THERMAL_THROTTLING_THRESHOLD_1  (78) //DegC
#define THERMAL_THROTTLING_THRESHOLD_2  (80) //DegC
#define THERMAL_MNTMT                   (30) //DegC
#define EXIT_THERMAL_1_THROTTLING       (76) //DegC
#define EXIT_THERMAL_2_THROTTLING       (78) //DegC
#define EXIT_THERMAL_DEGREE_DIFFERENCE  (2)  //DegC
#define THERMAL_SHUTDOWN_THRESHOLD      (85) //DegC
#if (_MODEL_TYPE_ == TYPE_E3S)
#define E3S_SOC_THROTTLING              (70) //DegC
#define E3S_SOC_TEMP_ENABLE             (true)
#endif
#define TSENSOR_ONE_TEMPERATURE         (true)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cInternalSensor = 0,
    cCPUcluster,
    cNVMeAndFCT,
    cNand,
    cDram
} TemperatureLocation_t;

typedef enum
{
    cThermal_MT_0 = 0,
    cThermal_MT_1,
    cThermal_MT_2,
    cThermal_Shutdown,
    cThermal_ModeCnt
} ThermalThrottlingState_t;

typedef enum
{
    cClk_Div_MT_0 = 1,
    cClk_Div_MT_1 = 1,
    cClk_Div_MT_2 = 6
} ThermalClkDiv_t;

typedef struct
{
    int32_t internalTemp;
    #if (TSENSOR_ONE_TEMPERATURE != true)
    int32_t clusterTemp;
    int32_t nvmeAndfctTemp;
    #endif
} TemperatureSoc_t;

typedef struct
{
    uint32_t            throttlingLevel;
    int32_t             nandTempRaw;
    int32_t             dramTempRaw;
    TemperatureSoc_t    socTempRaw;
    int32_t             btmNandTempRaw;
    int32_t             btmTempRaw;
    int32_t             compTempRaw;
    int32_t             calSocTempRaw;
    uint32_t            wrFailCnt[cI2cNumberOfDevice];
    uint32_t            rdFailCnt[cI2cNumberOfDevice];
    bool                thmlShutdown;
} TemperatureRaw_t;


typedef struct
{
    uint64_t    thmlThrotTick;
    uint32_t    oneHourCnt;
    uint32_t    fourHourCnt;
    uint32_t    socAvgCnt;
    uint32_t    comAvgCnt;
    uint32_t    nandAvgCnt;

}ThermalTimeCnt_t;

typedef struct
{
    uint32_t    throttlingLevel;
    int32_t     currentNandTemp;
    int32_t     currentDramTemp;
    int32_t     currentSocTemp;
    int32_t     currentBtmNandTemp;
    int32_t     currentBtmTemp;
    int32_t     currentCompositeTemp;

}ThermalThrottlingStatus_t;


extern Thermostat_t gThermalStatInfo;
extern ThermalThrottlingState_t gThermalState;
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void Temperature_DumpI2cDeviceValue (void);
void Temperature_SetState (ThermalThrottlingState_t state);
void Temperature_ThermalEntrance (void);
void Temperature_ShutdownCheck (void);
void Temperature_OneTimeInit (void);
void Temperature_ResetState (void);
void Temperature_EnablePowerDynamicMode (bool enable);
void Temperature_PowerDynamicLevel (uint8_t level);
void Temperature_PlpShutdown (void);
void Temperature_InitThermalStat(void);
void Temperature_ThmlSetParam(uint32_t para1, uint32_t para2, uint32_t para3, uint32_t para4);
void Temperature_SetHCTM(uint32_t isEnable, uint8_t mt1Temp, uint32_t mt2Temp);
void Temperature_SetPowerState(uint32_t);
void Temperature_PowerCreditCompare(void);
int32_t Temperature_CalCompositeTemp (void);

#if (NAND_TEMPERATURE_DETECT == TRUE)
void Temperature_NandDetectLog (void);
#endif
