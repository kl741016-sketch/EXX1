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
#include "SharedVarsSoc.h"
#include "RegClockPll.h"
#include "RegPmu.h"
#include "SysInfo.h"
#include "HalDram.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#include "HalI2c.h"
#endif
#include "RegDsm.h"
#include "Tsensor.h"
#include "HalCpuSysTickM7.h"
#include "HalTimer.h"
#include "ExtraProcessorIpc.h"
#include "TraceLogRecord.h"
#include "TraceLogMain.h"
#include "DeviceProperty.h"
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "PowerCreditCtrl.h"

#if (NAND_TEMPERATURE_DETECT == TRUE)
#include "FirmwareConfig.h"
#endif
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define THML_DEBUG_LOG              (FALSE)
#define CPU_FREQUENCY_DIV           (FALSE)


#define THML_CHECK_SHUTDOWN_CNT     (2)
#define THML_EOL_TEST               (FALSE)

//Trace Log
#define THML_THROTTLING_STATUS_SIZE (28)
#define THML_SHUTDOWN_TIMEOUT       (60) // 1 minute
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static const uint32_t cTemperatureScale = 65536;
static const int32_t cNandOffset = -7;
static const int32_t cSocCoefficient = 1.9 * cTemperatureScale;
static const int32_t cSocMaxTemp = 111;
static const int32_t cDifferenceFromMax = 26;
static const int32_t cSocNum = 85;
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
static void Temperature_MfgTempCheck          (void);
static void Temperature_PorcThermalStatInfo   (void);
static void Temperature_EnableThermalShutdown (void);
static void Temperature_SaveTraceLog          (void);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
ThermalThrottlingState_t gThermalState       = cThermal_MT_1;
#if(_BOARD_TYPE_ == PD2 || _BOARD_TYPE_ == PD1)
int8_t                   gNandOffset         = 3;
#else
int8_t                   gNandOffset         = 0;
#endif
uint8_t                  gThermalShutdownCnt = 0;
uint8_t                  gThermalMt1Thld     = THERMAL_THROTTLING_THRESHOLD_1;
uint8_t                  gThermalMt2Thld     = THERMAL_THROTTLING_THRESHOLD_2;
uint8_t                  gThermalExitMt1Thld = EXIT_THERMAL_1_THROTTLING;
uint8_t                  gThermalExitMt2Thld = EXIT_THERMAL_2_THROTTLING;
uint8_t                  gShutdownThld       = THERMAL_SHUTDOWN_THRESHOLD;
#if(THERMAL_16T_25W_RESTRICTION) && (_BOARD_TYPE_ == PD2 || _BOARD_TYPE_ == PD1)
uint16_t                 gTHML_MT0_MPC       = 0x20A;
#else
uint16_t                 gTHML_MT0_MPC       = 0x800;
#endif
#if(_NAND_TYPE_ == NAND_3DTLC_4PL)
uint16_t                 gTHML_MT1_MPC       = 0x90;
uint8_t                  gClk_Div_MT_1       = cClk_Div_MT_1;
#else
uint16_t                 gTHML_MT1_MPC       = 0x120;
uint8_t                  gClk_Div_MT_1       = 5;
#endif
uint16_t                 gTHML_MT2_MPC       = 0x0;
uint8_t                  gClk_Div_MT_0       = cClk_Div_MT_0;
uint8_t                  gClk_Div_MT_2       = cClk_Div_MT_2;

#if(_NAND_TYPE_ == NAND_3DTLC_4PL)
uint32_t gSateToPowerCreditTbl[CO_SUPPORT_POWER_STATE] = {0x100, 0xFC,  0xA7,  0x53, 0x2D};
#elif(_BOARD_TYPE_ == PD2 || _BOARD_TYPE_ == PD1)
uint32_t gSateToPowerCreditTbl[CO_SUPPORT_POWER_STATE] = {0x1F6, 0x160, 0xEA,  0x70, 0x3A};
#else
uint32_t gSateToPowerCreditTbl[CO_SUPPORT_POWER_STATE] = {0x200, 0x174, 0x100, 0x7D, 0x3F};
#endif


Thermostat_t             gThermalStatInfo;
ThermalTimeCnt_t         gThermalTimeInfo;
#if (THERMAL_DRAM_DOWNCLOCK_ENABLE)
uint32_t* origPll;
#endif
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
static void HalDram_DdrPhySync(void)
{
    rDfi.dphyDfiCtrl4.b.MC_SYNC_RSTN = 0;  /// assert MC_SYNC_RST
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC_RSTN = 1;  /// de-assert MC_SYNC_RST
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC2_EN = 1;   /// assert MC_SYNC2_EN
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC2_EN = 0;   /// de-assert MC_SYNC2_EN
    HalCpu_DelayUsec(20);
}
static void HalDram_DfiDllLockSequence(void)
{
    rDfi.dphyDllCtrl0.b.DLL_FAST_LOCK = 1;
    rDfi.dphyDllCtrl0.b.DLL_RESET = 1;
    HalCpu_DelayUsec(20);

    rDfi.dphyDllCtrl0.b.DLL_RESET = 0;
    HalCpu_DelayUsec(20);
    while(rDfi.dphyDllCtrl0.b.DLL_LOCK == 0);
    rDfi.dphyDllCtrl0.b.DLL_FAST_LOCK = 0;

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 1;
    HalCpu_DelayUsec(20);

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 0;
    HalCpu_DelayUsec(20);
}

static void HalDram_DfiInitialSequence(void)
{
    rUmctl2.swctl.b.SW_DONE = 0;
    rDfi.dphyPhyUser0.b.DFI_INIT_ST_RST = 0;           // dfi init st rst = 0
    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);

    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);
    while (rUmctl2.dfistat.b.DFI_INIT_COMPLETE == 0);   // DFISTAT: check if dfi init complete

    HalCpu_DelayUsec(1);
    rUmctl2.swctl.b.SW_DONE = 1;                       // SWCTL
    while (rUmctl2.stat.b.OPERATING_MODE == 0);         // STAT
}
//-----------------------------------------------------------------------------
/**
    @brief Thermal one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Temperature_OneTimeInit (void)
{
    MEM_CLR(&smTempRawData, sizeof(TemperatureRaw_t));

    // Init temperature value
    smTempRawData.socTempRaw.internalTemp   = ERRORTEMP;
    #if (TSENSOR_ONE_TEMPERATURE != true)
    smTempRawData.socTempRaw.clusterTemp    = ERRORTEMP;
    smTempRawData.socTempRaw.nvmeAndfctTemp = ERRORTEMP;
    #endif
    smTempRawData.nandTempRaw       = ERRORTEMP;
    smTempRawData.dramTempRaw       = ERRORTEMP;
    smTempRawData.btmNandTempRaw    = ERRORTEMP;
    smTempRawData.btmTempRaw        = ERRORTEMP;
    smTempRawData.compTempRaw       = ERRORTEMP;

    #if (THERMAL_DRAM_DOWNCLOCK_ENABLE)
    origPll[0] = rClockAndPll.pllaControl1.all;
    origPll[1] = rClockAndPll.pllaControl2.all;
    origPll[2] = rClockAndPll.pllaControl3.all;
    origPll[3] = rClockAndPll.pllaControl4.all;
    #endif
    
    // Init MT1 transition count
    smTempRawData.thmlShutdown    = false;

    // Init Thermal statistics Information
    MEM_CLR(&gThermalStatInfo, sizeof(Thermostat_t));
    MEM_CLR(&gThermalTimeInfo, sizeof(ThermalTimeCnt_t));

    //External
    gThermalStatInfo.comMaxTemp         = SYSINFO->d.MiscData.d.thmlInfo.comMaxTemp;
    gThermalStatInfo.comMaxWllLifeTemp  = SYSINFO->d.MiscData.d.thmlInfo.comMaxWllLifeTemp;
    gThermalStatInfo.comMinWllTemp      = ERRORTEMP;
    if (SYSINFO->d.MiscData.d.thmlInfo.comMinTemp != 0)         gThermalStatInfo.comMinTemp = SYSINFO->d.MiscData.d.thmlInfo.comMinTemp;
    else                                                        gThermalStatInfo.comMinTemp = ERRORTEMP;

    if (SYSINFO->d.MiscData.d.thmlInfo.comMinWllLifeTemp != 0)  gThermalStatInfo.comMinWllLifeTemp = SYSINFO->d.MiscData.d.thmlInfo.comMinWllLifeTemp;
    else                                                        gThermalStatInfo.comMinWllLifeTemp = ERRORTEMP;

    //SoC
    gThermalStatInfo.socMaxTemp         = SYSINFO->d.MiscData.d.thmlInfo.socMaxTemp;
    gThermalStatInfo.socMaxWllLifeTemp  = SYSINFO->d.MiscData.d.thmlInfo.socMaxWllLifeTemp;
    gThermalStatInfo.socMinWllTemp      = ERRORTEMP;
    if (SYSINFO->d.MiscData.d.thmlInfo.socMinTemp != 0)         gThermalStatInfo.socMinTemp = SYSINFO->d.MiscData.d.thmlInfo.socMinTemp;
    else                                                        gThermalStatInfo.socMinTemp = ERRORTEMP;

    if (SYSINFO->d.MiscData.d.thmlInfo.socMinWllLifeTemp != 0)  gThermalStatInfo.socMinWllLifeTemp  = SYSINFO->d.MiscData.d.thmlInfo.socMinWllLifeTemp;
    else                                                        gThermalStatInfo.socMinWllLifeTemp  = ERRORTEMP;

    //Nand
    gThermalStatInfo.nandMaxTemp        = SYSINFO->d.MiscData.d.thmlInfo.nandMaxTemp;
    gThermalStatInfo.nandMaxWllLifeTemp = SYSINFO->d.MiscData.d.thmlInfo.nandMaxWllLifeTemp;
    gThermalStatInfo.nandMinWllTemp     = ERRORTEMP;
    if (SYSINFO->d.MiscData.d.thmlInfo.nandMinTemp != 0)        gThermalStatInfo.nandMinTemp = SYSINFO->d.MiscData.d.thmlInfo.nandMinTemp;
    else                                                        gThermalStatInfo.nandMinTemp = ERRORTEMP;

    if (SYSINFO->d.MiscData.d.thmlInfo.nandMinWllLifeTemp != 0) gThermalStatInfo.nandMinWllLifeTemp = SYSINFO->d.MiscData.d.thmlInfo.nandMinWllLifeTemp;
    else                                                        gThermalStatInfo.nandMinWllLifeTemp = ERRORTEMP;

    gThermalStatInfo.thmlThrottlingTime = SYSINFO->d.MiscData.d.thmlInfo.thmlThrottlingTime;

    HalSysTick_RegisterTimer(cThermostat, 60000, Temperature_InitThermalStat, cSysTickModeContinuous);

    // Init thermal state
    Temperature_ResetState();

    gDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR; // Access fix DeviceProperty M7 DRAM address
}

//-----------------------------------------------------------------------------
/**
    @brief Calculate composite temperature.

    @param[in] none

    @return   int  composite temperature
**/
//-----------------------------------------------------------------------------
int32_t Temperature_CalCompositeTemp (void)
{
    int32_t nandTemp = 0;
    int32_t compositeTemp = 0;
    int32_t socTemp = 0;
    int32_t calSocTemp = 0;

    if (smTempRawData.nandTempRaw != ERRORTEMP)
    {
        // Calculate NAND temperature
        nandTemp = smTempRawData.nandTempRaw + gNandOffset;
    }

    if (smTempRawData.socTempRaw.internalTemp != ERRORTEMP)
    {
        // Calculate SoC temperature
        socTemp = smTempRawData.socTempRaw.internalTemp;
        calSocTemp = (cSocNum*socTemp/cSocMaxTemp);
        smTempRawData.calSocTempRaw = calSocTemp;
    }

    // Calculate composite temperature
    if  (calSocTemp >= nandTemp) compositeTemp = calSocTemp;
    else                         compositeTemp = nandTemp;



    if (compositeTemp == 0)
    {
        return ERRORTEMP;
    }

    return compositeTemp;
}



//-----------------------------------------------------------------------------
/**
    @brief Thermal Throttle Entrance.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_ThermalEntrance (void)
{
    int32_t currTemperature = ERRORTEMP;
    ThermalThrottlingState_t nextState;

    // VUC fake temperature
    if (!smSrsVucInfo.fakeTempStart)
    {
        currTemperature = Temperature_CalCompositeTemp();
    }
    else
    {
        currTemperature = smSrsVucInfo.temperature;
    }

    // MFG
    // Temperature_MfgTempCheck();

    // Thermal Throttling
    if (currTemperature != ERRORTEMP)
    {
        smTempRawData.compTempRaw = currTemperature + CEL2KELVIN_CONVERTION;

        nextState = gThermalState;
        switch ((uint8_t)gThermalState)
        {
            case cThermal_MT_0:
            {
                gThermalShutdownCnt = 0;
                if (currTemperature >= gThermalMt2Thld)
                {
                    nextState = cThermal_MT_2;
                }
                else if (currTemperature >= gThermalMt1Thld)
                {
                    nextState = cThermal_MT_1;
                }
                break;
            }
            case cThermal_MT_1:
            {
                if (currTemperature >= gThermalMt2Thld)
                {
                    nextState = cThermal_MT_2;
                }
                else if (currTemperature <= gThermalExitMt1Thld)
                {
                    nextState = cThermal_MT_0;
                }
                break;
            }
            case cThermal_MT_2:
            {
                if (currTemperature >= gShutdownThld)
                {
                    if (++gThermalShutdownCnt == THML_CHECK_SHUTDOWN_CNT)
                    {
                        nextState = cThermal_Shutdown;
                    }
                }
                else if (currTemperature <= gThermalExitMt1Thld)
                {
                    gThermalShutdownCnt = 0;
                    nextState = cThermal_MT_0;
                }
                else if (currTemperature <= gThermalExitMt2Thld)
                {
                    gThermalShutdownCnt = 0;
                    nextState = cThermal_MT_1;
                }
                else
                {
                    gThermalShutdownCnt = 0;
                }
            }
            default:
                break;
        }

        if (nextState != gThermalState)
        {
            Temperature_SetState(nextState);
        }

        Temperature_PorcThermalStatInfo();
    }
    gThmlFinish = false;

}

//-----------------------------------------------------------------------------
/**
    @brief Thermal Check Shutdown Entrance.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (THERMAL_THROTTLING_CONTROL == true)
void Temperature_ShutdownCheck (void)
{
    Temperature_ResetState();

    #if (THML_EOL_TEST == true)
    int32_t currTemperature = ERRORTEMP;
    currTemperature = Temperature_CalCompositeTemp();

    if (currTemperature != ERRORTEMP)
    {
        if (currTemperature >= THERMAL_SHUTDOWN_THRESHOLD)
        {
            Temperature_SetState(cThermal_Shutdown);
        }
    }
    #endif

}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Thermal Throttle Clock throttling.

    @param[in] state  thermal state

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_SetState (ThermalThrottlingState_t state)
{
    gThermalState = state;

    if (state == cThermal_MT_2)
    {
        SYSINFO->d.MiscData.d.thmlInfo.heavyThrottleStartCnt++;
        // #if (CPU_FREQUENCY_DIV)
        rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = cClk_Div_MT_2;
        rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = cClk_Div_MT_2;
        // #else
        Temperature_PowerCreditCompare();
        // #endif
        // HalDram_SetRefreshRate(cDramRefreshFixed_2x);
        gThermalTimeInfo.thmlThrotTick = (uint64_t)HalTimer_ReadGlobalTimerTick();
        Temperature_DumpI2cDeviceValue();

        #if THERMAL_DRAM_DOWNCLOCK_ENABLE
        BEGIN_MULTI_CS(cSpinLockFwDramMemory)
        HalCpu_DelayUsec(10);
        HalDram_SelfRefresh(cSelfRefreshEnter);

        HalDram_DfiInitialSequence();

        // PLL settings PLLA 3200 MHz => 1600 MHz
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;           // PLLA_BYPASS_EN = 1
        rClockAndPll.pllaControl3.b.PLLA_RST = 1;                 // reset TBGA
        rClockAndPll.pllaControl1.b.PLLA_BW_SEL = 1;              // BW_SEL = 1
        rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL = 2;   // DIVSEL_SE = 5
        rClockAndPll.pllaControl1.b.PLLA_KVCO = 0x0C;             // KVCO  = 0xC
        rClockAndPll.pllaControl1.b.PLLA_FBDIV = 0x28;            // FBDIV = 40 (0x28)
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_EN = 0;      // PLLA_FREQ_OFFSET_EN = 0
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET = 0;
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_VALID = 0;
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_MODE_SEL = 0;
        rClockAndPll.pllaControl3.b.PLLA_PI_EN = 0;               // PLLA_PI_EN = 0
        rClockAndPll.pllaControl3.b.PLLA_PI_LOOP_MD = 0;          // PLLA_PI_LOOP_MD = 0
        rClockAndPll.pllaControl4.b.PLLA_SSC_CLK_EN = 0;          // PLLA_SSC_CLK_EN = 0;
        rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
        rClockAndPll.pllaControl3.b.PLLA_RST = 0;        // PLLA and PLLC bypass disable
        Mrvl_WaitUntil((rClockAndPll.pllaControl1.b.PLLA_LOCK), 20000000, NULL);// check PLLA_LOCK
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;         // PLLA bypass disable
        HalCpu_DelayUsec(1);
        uint8_t i;
        for (i = 0; i < 4; i++)
        {
            rDfi.rsvd74[0] = 0;
        }
        // Exit SR
        HalDram_DdrPhySync();
        HalDram_DfiDllLockSequence();
        HalDram_SelfRefresh(cSelfRefreshExit);
        END_MULTI_CS(cSpinLockFwDramMemory)
        #endif
    }
    else if (state == cThermal_MT_1)
    {
        SYSINFO->d.MiscData.d.thmlInfo.lightThrottleStartCnt++;
        // #if (CPU_FREQUENCY_DIV)
        rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = gClk_Div_MT_1;
        rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = gClk_Div_MT_1;
        // #else
            Temperature_PowerCreditCompare();
        // #endif
        // HalDram_SetRefreshRate(cDramRefreshFixed_2x);
        gThermalTimeInfo.thmlThrotTick = (uint64_t)HalTimer_ReadGlobalTimerTick();
        Temperature_DumpI2cDeviceValue();
        #if(_NAND_TYPE_ == NAND_3DTLC_4PL)
        uint32_t setNum = 0, maxValue = 0x50;

        uint32_t baseAddr =(uint32_t)&rDsm.powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0;
        *((volatile uint32_t*)(baseAddr + setNum * sizeof(uint32_t))) = maxValue;
        #endif
        #if THERMAL_DRAM_DOWNCLOCK_ENABLE
        BEGIN_MULTI_CS(cSpinLockFwDramMemory)

        HalCpu_DelayUsec(10);
        HalDram_SelfRefresh(cSelfRefreshEnter);

        HalDram_DfiInitialSequence();

        // PLL settings PLLA 3200 MHz => 800 MHz
        // 0x011053F5
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;           // PLLA_BYPASS_EN = 1
        rClockAndPll.pllaControl3.b.PLLA_RST = 1;                 // reset TBGA
        rClockAndPll.pllaControl1.b.PLLA_BW_SEL = 1;              // BW_SEL = 1
        rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL = 2;   // DIVSEL_SE = 5
        rClockAndPll.pllaControl1.b.PLLA_KVCO = 0x0C;             // KVCO  = 0xC
        rClockAndPll.pllaControl1.b.PLLA_FBDIV = 0x28;            // FBDIV = 40 (0x28)
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_EN = 0;      // PLLA_FREQ_OFFSET_EN = 0
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET = 0;
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_VALID = 0;
        rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_MODE_SEL = 0;
        rClockAndPll.pllaControl3.b.PLLA_PI_EN = 0;               // PLLA_PI_EN = 0
        rClockAndPll.pllaControl3.b.PLLA_PI_LOOP_MD = 0;          // PLLA_PI_LOOP_MD = 0
        rClockAndPll.pllaControl4.b.PLLA_SSC_CLK_EN = 0;          // PLLA_SSC_CLK_EN = 0;
        rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
        rClockAndPll.pllaControl3.b.PLLA_RST = 0;        // PLLA and PLLC bypass disable
        Mrvl_WaitUntil((rClockAndPll.pllaControl1.b.PLLA_LOCK), 20000000, NULL);// check PLLA_LOCK
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;         // PLLA bypass disable
        HalCpu_DelayUsec(1);
        uint8_t i;
        for (i = 0; i < 4; i++)
        {
            rDfi.rsvd74[0] = 0;
        }
        // Exit SR
        HalDram_DdrPhySync();
        HalDram_DfiDllLockSequence();
        HalDram_SelfRefresh(cSelfRefreshExit);
        END_MULTI_CS(cSpinLockFwDramMemory)
        #endif
    }
    else if (state == cThermal_MT_0)
    {
        // #if (!CPU_FREQUENCY_DIV)
        Temperature_PowerCreditCompare();
        // #else
        rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = gClk_Div_MT_0;
        rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = gClk_Div_MT_0;
        // #endif
        // HalDram_SetRefreshRate(cDramRefreshFixed_1x);
        gThermalStatInfo.thmlThrottlingTime += HalTimer_GetElapsedTimeSec((TimerTick_t)gThermalTimeInfo.thmlThrotTick);
        Temperature_DumpI2cDeviceValue();
        #if(_NAND_TYPE_ == NAND_3DTLC_4PL)
        uint32_t setNum = 0, maxValue = 0x200;

        uint32_t baseAddr =(uint32_t)&rDsm.powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0;
        *((volatile uint32_t*)(baseAddr + setNum * sizeof(uint32_t))) = maxValue;
        #endif
        #if THERMAL_DRAM_DOWNCLOCK_ENABLE
        BEGIN_MULTI_CS(cSpinLockFwDramMemory)

        HalCpu_DelayUsec(10);
        HalDram_SelfRefresh(cSelfRefreshEnter);

        HalDram_DfiInitialSequence();
        // Recover the PLLA freq
        // recover all plla
        rClockAndPll.pllaControl1.all = origPll[0];
        rClockAndPll.pllaControl2.all = origPll[1];
        rClockAndPll.pllaControl3.all = origPll[2];
        rClockAndPll.pllaControl4.all = origPll[3];
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;         // PLLA_BYPASS_EN = 1
        rClockAndPll.pllaControl3.b.PLLA_RST = 1;
                   // reset TBGA
        rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
        rClockAndPll.pllaControl3.b.PLLA_RST = 0;               // release TBGA reset
        // PLLA and PLLC bypass disable
        Mrvl_WaitUntil((rClockAndPll.pllaControl1.b.PLLA_LOCK), 20000000, NULL);// check PLLA_LOCK
        rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;
        HalCpu_DelayUsec(1);

        // Exit SR
        HalDram_DdrPhySync();
        uint8_t i;

        for (i = 0; i < 4; i++)
        {
            rDfi.rsvd74[0] = 0;
        }
        HalDram_DfiDllLockSequence();
        HalDram_SelfRefresh(cSelfRefreshExit);
        END_MULTI_CS(cSpinLockFwDramMemory)
        #endif
    }
    else if (state == cThermal_Shutdown)
    {
        SYSINFO->d.MiscData.d.compositeTemp = smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION;
        gThmlFinish = false;
        Debug_Log(cLogPlp, cLogWarning, ("[THML] PLP shutdown|%d\n", gThermalShutdownCnt));
        Temperature_DumpI2cDeviceValue();
        Temperature_SaveTraceLog();
        Temperature_PlpShutdown();
    }

    Temperature_SaveTraceLog();
    smTempRawData.throttlingLevel = gThermalState;
}

//-----------------------------------------------------------------------------
/**
    @brief Force change thermal state back to MT0.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_ResetState (void)
{
    smTempRawData.throttlingLevel = gThermalState;
    if (gThermalState != cThermal_MT_0)
    {
        gThermalState = cThermal_MT_0;
        Temperature_SetState(cThermal_MT_0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Thermal PLP shutdown Entrance.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_PlpShutdown (void)
{
    #if (_PLP_ != PLP_NONE)
    TimerTick_t tick;
    uint32_t timeOutUsec = 5000000;
    uint8_t reg[2], getData;
    Error_t error = cEcNoError;
    // Do spor
    bool bTimeout = false;
    smTempRawData.thmlShutdown = true;
    smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
    Temperature_ResetState();
    Temperature_EnableThermalShutdown();
    tick = HalTimer_ReadGlobalTimerTick();
    while (!smSporDoneFlag)
    {
        if (HalTimer_GetElapsedTimeUsec(tick) > (timeOutUsec)) break;

        Extra_ProcMonMsg();
        #if (TRACELOG_SLOT0_ENABLE == TRUE) || (TRACELOG_SLOT1_ENABLE == TRUE)
        // Tracelog
        TraceLogMain_Service();
        #endif
    }

    //Disable PMIC
    if (smPlpIC == SILERGY_SY72025)
    {
        reg[0] = 0x01;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x5B, &reg[0], 1, true);
        error |= HalI2c_MasterRead (cI2cPort0, 0x5B, &getData, sizeof(uint8_t), true);
        reg[1] = getData & 0xFE;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x5B, &reg[0], 2, true);
    }
    else if (smPlpIC == MPS_MP5515)
    {
        reg[0] = 0x21;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x33, &reg[0], 1, true);
        error |= HalI2c_MasterRead (cI2cPort0, 0x33, &getData, sizeof(uint8_t), true);
        reg[1] = getData & 0xFE;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x33, &reg[0], 2, true);
    }
    else if (smPlpIC == MPS_MP5516)
    {
        reg[0] = 0x01;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x5B, &reg[0], 1, true);
        error |= HalI2c_MasterRead (cI2cPort0, 0x5B, &getData, sizeof(uint8_t), true);
        reg[1] = getData & 0xFE;
        error |= HalI2c_MasterWrite(cI2cPort0, 0x5B, &reg[0], 2, true);
    }
    #if THML_DEBUG_LOG
    D_PRINTF("PlpIC|%d Err|%x Data|%x %x flag|%d\n", smPlpIC, error, reg[0], reg[1], (uint32_t)smTempRawData.thmlShutdown);
    #endif
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Send ipc to Admin.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_EnableThermalShutdown (void)
{
    Error_t error             = cEcNoError;
    IpcAdminStatusEntry_t msg = {0};
    TimerTick_t lastTick      = HalTimer_ReadGlobalTimerTick();
    msg.opcode    = cAdminOpcThmlShutdown;
    msg.pCallBack = NULL;
    
    do
    {
        // 1 minute
        if (HalTimer_GetElapsedTimeSec(lastTick) > THML_SHUTDOWN_TIMEOUT)
        {
            Debug_Log(cLogPlp, cLogError, ("[THML] Shutdown time out\n"));
            break;
        }
        error = Extra_SendSyncMsg(cExAd_SqAdCmd, &msg, sizeof(IpcAdminStatusEntry_t));
    }while (error != cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump NAND, DRAM and Composite temperature.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_DumpI2cDeviceValue (void)
{
    D_PRINTF("[TEMP]MT:%d|MT1 Cnt:%d|MT2 Cnt:%d|NAND:%d|DRAM:%d|BTM_NAND|:%d|BTM:%d|Soc:%d|CalSoc:%d|ComTemp:%d\n",
        gThermalState,
        SYSINFO->d.MiscData.d.thmlInfo.lightThrottleStartCnt,
        SYSINFO->d.MiscData.d.thmlInfo.heavyThrottleStartCnt,
        smTempRawData.nandTempRaw,
        smTempRawData.dramTempRaw,
        smTempRawData.btmNandTempRaw,
        smTempRawData.btmTempRaw,
        smTempRawData.socTempRaw.internalTemp,
        smTempRawData.calSocTempRaw,
        (smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION));

    #if(NAND_TEMPERATURE_DETECT == TRUE)
    Temperature_NandDetectLog();
    #endif

    D_PRINTF("[TEMP]FailCnt NAND:%d|%d DRAM:%d|%d BTM_NAND:%d|%d BTM:%d|%d\n",
        smTempRawData.wrFailCnt[0], smTempRawData.rdFailCnt[0],
        smTempRawData.wrFailCnt[1], smTempRawData.rdFailCnt[1],
        smTempRawData.wrFailCnt[2], smTempRawData.rdFailCnt[2],
        smTempRawData.wrFailCnt[3], smTempRawData.rdFailCnt[3]);

    #if (THML_DEBUG_LOG)
    D_PRINTF("[TEMP]Com  Max:%d |min:%d |cur:%d\n", gThermalStatInfo.comMaxTemp, gThermalStatInfo.comMinTemp, gThermalStatInfo.compositeTemp);
    D_PRINTF("[TEMP]SoC  Max:%d |min:%d |avg:%d\n", gThermalStatInfo.socMaxTemp, gThermalStatInfo.socMinTemp, gThermalStatInfo.socAvgTemp);
    D_PRINTF("[TEMP]Nand Max:%d |min:%d |avg:%d\n", gThermalStatInfo.nandMaxTemp, gThermalStatInfo.nandMinTemp, gThermalStatInfo.nandAvgTemp);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Process Thermal statistics Information.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
static void Temperature_PorcThermalStatInfo (void)
{
    uint8_t comTemp  = (smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION);
    uint8_t socTemp  = smTempRawData.socTempRaw.internalTemp;
    uint8_t nandTemp = smTempRawData.nandTempRaw;

    //External
    if (comTemp != ERRORTEMP)
    {
        if (comTemp > gThermalStatInfo.comMaxTemp)            gThermalStatInfo.comMaxTemp             = comTemp;
        if (comTemp < gThermalStatInfo.comMinTemp)            gThermalStatInfo.comMinTemp             = comTemp;
        if (comTemp > gThermalStatInfo.comMaxWllTemp)         gThermalStatInfo.comMaxWllTemp          = comTemp;
        if (comTemp < gThermalStatInfo.comMinWllTemp)         gThermalStatInfo.comMinWllTemp          = comTemp;
        if (comTemp > gThermalStatInfo.comMaxWllLifeTemp)     gThermalStatInfo.comMaxWllLifeTemp      = comTemp;
        if (comTemp < gThermalStatInfo.comMinWllLifeTemp)     gThermalStatInfo.comMinWllLifeTemp      = comTemp;
        SYSINFO->d.MiscData.d.thmlInfo.comMaxTemp        = gThermalStatInfo.comMaxTemp;
        SYSINFO->d.MiscData.d.thmlInfo.comMinTemp        = gThermalStatInfo.comMinTemp;
        SYSINFO->d.MiscData.d.thmlInfo.comMaxWllLifeTemp = gThermalStatInfo.comMaxWllLifeTemp;
        SYSINFO->d.MiscData.d.thmlInfo.comMinWllLifeTemp = gThermalStatInfo.comMinWllLifeTemp;
    }

    //SoC
    if (socTemp != ERRORTEMP)
    {
        if (socTemp > gThermalStatInfo.socMaxTemp)            gThermalStatInfo.socMaxTemp             = socTemp;
        if (socTemp < gThermalStatInfo.socMinTemp)            gThermalStatInfo.socMinTemp             = socTemp;
        if (socTemp > gThermalStatInfo.socMaxWllTemp)         gThermalStatInfo.socMaxWllTemp          = socTemp;
        if (socTemp < gThermalStatInfo.socMinWllTemp)         gThermalStatInfo.socMinWllTemp          = socTemp;
        if (socTemp > gThermalStatInfo.socMaxWllLifeTemp)     gThermalStatInfo.socMaxWllLifeTemp      = socTemp;
        if (socTemp < gThermalStatInfo.socMinWllLifeTemp)     gThermalStatInfo.socMinWllLifeTemp      = socTemp;
        gThermalStatInfo.socAvgTemp  = (socTemp + (gThermalTimeInfo.socAvgCnt * gThermalStatInfo.socAvgTemp)) / (gThermalTimeInfo.socAvgCnt + 1);
        gThermalTimeInfo.socAvgCnt++;
        SYSINFO->d.MiscData.d.thmlInfo.socMaxTemp        = gThermalStatInfo.socMaxTemp;
        SYSINFO->d.MiscData.d.thmlInfo.socMinTemp        = gThermalStatInfo.socMinTemp;
        SYSINFO->d.MiscData.d.thmlInfo.socMaxWllLifeTemp = gThermalStatInfo.socMaxWllLifeTemp;
        SYSINFO->d.MiscData.d.thmlInfo.socMinWllLifeTemp = gThermalStatInfo.socMinWllLifeTemp;
    }

    //Nand
    if (nandTemp != ERRORTEMP)
    {
        if (nandTemp > gThermalStatInfo.nandMaxTemp)          gThermalStatInfo.nandMaxTemp            = nandTemp;
        if (nandTemp < gThermalStatInfo.nandMinTemp)          gThermalStatInfo.nandMinTemp            = nandTemp;
        if (nandTemp > gThermalStatInfo.nandMaxWllTemp)       gThermalStatInfo.nandMaxWllTemp         = nandTemp;
        if (nandTemp < gThermalStatInfo.nandMinWllTemp)       gThermalStatInfo.nandMinWllTemp         = nandTemp;
        if (nandTemp > gThermalStatInfo.nandMaxWllLifeTemp)   gThermalStatInfo.nandMaxWllLifeTemp     = nandTemp;
        if (nandTemp < gThermalStatInfo.nandMinWllLifeTemp)   gThermalStatInfo.nandMinWllLifeTemp     = nandTemp;
        gThermalStatInfo.nandAvgTemp = (nandTemp + (gThermalTimeInfo.nandAvgCnt * gThermalStatInfo.nandAvgTemp)) / (gThermalTimeInfo.nandAvgCnt + 1);
        gThermalTimeInfo.nandAvgCnt++;
        SYSINFO->d.MiscData.d.thmlInfo.nandMaxTemp        = gThermalStatInfo.nandMaxTemp;
        SYSINFO->d.MiscData.d.thmlInfo.nandMinTemp        = gThermalStatInfo.nandMinTemp;
        SYSINFO->d.MiscData.d.thmlInfo.nandMaxWllLifeTemp = gThermalStatInfo.nandMaxWllLifeTemp;
        SYSINFO->d.MiscData.d.thmlInfo.nandMinWllLifeTemp = gThermalStatInfo.nandMinWllLifeTemp;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Init Thermal statistics Information.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_InitThermalStat(void)
{
    uint8_t comTemp  = (smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION);
    uint8_t socTemp  = smTempRawData.socTempRaw.internalTemp;
    uint8_t nandTemp = smTempRawData.nandTempRaw;

    gThermalStatInfo.comMaxTemp  = comTemp;
    gThermalStatInfo.comMinTemp  = comTemp;
    gThermalStatInfo.socMaxTemp  = socTemp;
    gThermalStatInfo.socMinTemp  = socTemp;
    gThermalStatInfo.nandMaxTemp = nandTemp;
    gThermalStatInfo.nandMinTemp = nandTemp;

    // one hour
    if (++gThermalTimeInfo.oneHourCnt == 60)
    {
        gThermalStatInfo.comMaxWllTemp      = comTemp;
        gThermalStatInfo.comMinWllTemp      = comTemp;
        gThermalStatInfo.socMaxWllTemp      = socTemp;
        gThermalStatInfo.socMinWllTemp      = socTemp;
        gThermalStatInfo.nandMaxWllTemp     = nandTemp;
        gThermalStatInfo.nandMinWllTemp     = nandTemp;
        gThermalTimeInfo.oneHourCnt         = 0;
    }

    // four hour
    if (++gThermalTimeInfo.fourHourCnt == 240)
    {
        gThermalStatInfo.comMaxWllLifeTemp  = comTemp;
        gThermalStatInfo.comMinWllLifeTemp  = comTemp;
        gThermalStatInfo.socMaxWllLifeTemp  = socTemp;
        gThermalStatInfo.socMinWllLifeTemp  = socTemp;
        gThermalStatInfo.nandMaxWllLifeTemp = nandTemp;
        gThermalStatInfo.nandMinWllLifeTemp = nandTemp;
        gThermalTimeInfo.fourHourCnt        = 0;
    }

    gThermalStatInfo.compositeTemp = 0;
    gThermalStatInfo.socAvgTemp    = 0;
    gThermalStatInfo.nandAvgTemp   = 0;
    gThermalTimeInfo.comAvgCnt     = 0;
    gThermalTimeInfo.socAvgCnt     = 0;
    gThermalTimeInfo.nandAvgCnt    = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Save Thermal trace log Information.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void Temperature_SaveTraceLog (void)
{
    smTempRawData.throttlingLevel = gThermalState;
    TRACELOG_RECORD_INFO(cTrThmlThrottlingState, &smTempRawData.throttlingLevel, THML_THROTTLING_STATUS_SIZE);
}

//-----------------------------------------------------------------------------
/**
    @brief Check SoC, Nand, Dram temperature for MFG.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
static void Temperature_MfgTempCheck (void)
{
    int32_t socTemp = ERRORTEMP, nandTemp = ERRORTEMP, dramTemp = ERRORTEMP;
    uint8_t socTempThld  = gDeviceproperty->thermalManager.socTempThresholdCritical;
    uint8_t nandTempThld = gDeviceproperty->thermalManager.nandTempThresholdCritical;
    uint8_t dramTempThld = gDeviceproperty->thermalManager.dramTempThresholdCritical;

    uint8_t socShutdownTemp  = 0;
    uint8_t nandShutdownTemp = 0;

    if (socTempThld)
    {
        socTemp = smTempRawData.socTempRaw.internalTemp;
        if (socTemp != ERRORTEMP)
        {
            if (socTemp >= socTempThld)
            {
                Debug_Log(cLogPlp, cLogWarning, ("[MFG] SoC shutdown|%d\n", socTemp));
                Temperature_SetState(cThermal_Shutdown);
                return;
            }
        }

        //Cal soc shutdown temp
        if (socTempThld > cSocMaxTemp) socTempThld = cSocMaxTemp;

        socShutdownTemp = socTempThld - cDifferenceFromMax + ((cSocMaxTemp - socTempThld) * (cSocCoefficient - cTemperatureScale) / cSocCoefficient);
    }

    if (nandTempThld)
    {
        nandTemp = smTempRawData.nandTempRaw;
        if (nandTemp != ERRORTEMP)
        {
            if (nandTemp >= nandTempThld)
            {
                Debug_Log(cLogPlp, cLogWarning, ("[MFG] Nand shutdown|%d\n", nandTemp));
                Temperature_SetState(cThermal_Shutdown);
                return;
            }
        }

        nandShutdownTemp = nandTempThld + cNandOffset;
    }

    if (dramTempThld)
    {
        dramTemp = smTempRawData.dramTempRaw;
        if (dramTemp != ERRORTEMP)
        {
            if (dramTemp >= dramTempThld)
            {
                Debug_Log(cLogPlp, cLogWarning, ("[MFG] Dram shutdown|%d\n", dramTemp));
                Temperature_SetState(cThermal_Shutdown);
                return;
            }
        }
    }

    // Cal MFG temperature threshold
    if (socShutdownTemp >= nandShutdownTemp) gShutdownThld = socShutdownTemp;
    else                                     gShutdownThld = nandShutdownTemp;

    gThermalMt1Thld = gDeviceproperty->thermalManager.entryThermalThrottling;

    // Set Threshold
    if (gThermalMt1Thld == 0)
    {
        gThermalMt1Thld     = THERMAL_THROTTLING_THRESHOLD_1;
        gThermalExitMt1Thld = EXIT_THERMAL_1_THROTTLING;
    }
    else
    {
        gThermalExitMt1Thld = gThermalMt1Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
    }
    if (gShutdownThld   == 0)     gShutdownThld       = THERMAL_SHUTDOWN_THRESHOLD;
}

#if (NAND_TEMPERATURE_DETECT == TRUE)
void Temperature_NandDetectLog (void)
{
    #if (_BOARD_TYPE_ == PD1 || _BOARD_TYPE_ == PD2)
    {
        ///< Use For PD board 16TB
        D_PRINTF("[TEMP]NAND201:%d|NAND202:%d|NAND203:%d|NAND204:%d|NAND205:%d|NAND206:%d|NAND207:%d|NAND208:%d\n"
                "NAND209:%d|NAND210:%d|NAND211:%d|NAND212:%d|NAND213:%d|NAND214:%d|NAND215:%d|NAND216:%d\n",
        smSyncNandTemperature2ExtraU201, smSyncNandTemperature2ExtraU202, smSyncNandTemperature2ExtraU203, smSyncNandTemperature2ExtraU204,
        smSyncNandTemperature2ExtraU205, smSyncNandTemperature2ExtraU206, smSyncNandTemperature2ExtraU207, smSyncNandTemperature2ExtraU208,
        smSyncNandTemperature2ExtraU209, smSyncNandTemperature2ExtraU210, smSyncNandTemperature2ExtraU211, smSyncNandTemperature2ExtraU212,
        smSyncNandTemperature2ExtraU213, smSyncNandTemperature2ExtraU214, smSyncNandTemperature2ExtraU215, smSyncNandTemperature2ExtraU216);
    }
    #elif (_BOARD_TYPE_ == PS1 || _BOARD_TYPE_ == PS2)
    {
        ///< Use For Ps1 4TB 8TB
        D_PRINTF("[TEMP]NAND201:%d|NAND202:%d|NAND203:%d|NAND204:%d|NAND205:%d|NAND206:%d|NAND207:%d|NAND208:%d\n",
        smSyncNandTemperature2ExtraU201, smSyncNandTemperature2ExtraU202, smSyncNandTemperature2ExtraU203, smSyncNandTemperature2ExtraU204,
        smSyncNandTemperature2ExtraU205, smSyncNandTemperature2ExtraU206, smSyncNandTemperature2ExtraU207, smSyncNandTemperature2ExtraU208);
    }
    #endif
}
#endif

void Temperature_ThmlSetParam(uint32_t para1, uint32_t para2, uint32_t para3, uint32_t miSign)
{
    switch(para1)
    {
        case 0:
            D_PRINTF("[THML] Dump THML Param\n");
            D_PRINTF("[THML] gThermalExitMt1Thld = %d\n", gThermalExitMt1Thld);
            D_PRINTF("[THML] gThermalMt1Thld = %d\n", gThermalMt1Thld);
            D_PRINTF("[THML] gThermalMt2Thld = %d\n", gThermalMt2Thld);
            D_PRINTF("[THML] gClk_Div_MT_0 = %d\n", gClk_Div_MT_0);
            D_PRINTF("[THML] gClk_Div_MT_1 = %d\n", gClk_Div_MT_1);
            D_PRINTF("[THML] gClk_Div_MT_2 = %d\n", gClk_Div_MT_2);
            D_PRINTF("[THML] gTHML_MT0_MPC : %x\n", gTHML_MT0_MPC);
            D_PRINTF("[THML] gTHML_MT1_MPC : %x\n", gTHML_MT1_MPC);
            D_PRINTF("[THML] gTHML_MT2_MPC : %x\n", gTHML_MT2_MPC);
            D_PRINTF("[THML] gNandOffset = %d\n", gNandOffset);

            break;
        // temp
        case 1:
            if(para2 == 0)
            {
                gThermalExitMt1Thld = para3;
                D_PRINTF("[THML] gThermalExitMt1Thld = %d\n", gThermalExitMt1Thld);
            }
            else if(para2 == 1)
            {
                gThermalMt1Thld = para3;
                gThermalExitMt1Thld = gThermalMt1Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
                D_PRINTF("[THML] gThermalMt1Thld = %d\n", gThermalMt1Thld);
            }
            else
            {
                gThermalMt2Thld = para3;
                gThermalExitMt2Thld = gThermalMt2Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
                D_PRINTF("[THML] gThermalMt2Thld = %d\n", gThermalMt2Thld);
            }
            break;
        // cpu
        case 2:
            if(para2 == 0)
            {
                gClk_Div_MT_0 = para3;
                D_PRINTF("[THML] gClk_Div_MT_0 = %d\n", gClk_Div_MT_0);
            }
            else if(para2 == 1)
            {
                gClk_Div_MT_1 = para3;
                D_PRINTF("[THML] gClk_Div_MT_1 = %d\n", gClk_Div_MT_1);
            }
            else
            {
                gClk_Div_MT_2 = para3;
                D_PRINTF("[THML] gClk_Div_MT_2 = %d\n", gClk_Div_MT_2);
            }
            break;
        // nand
        case 3:
            if(para2 == 0)
            {
                gTHML_MT0_MPC = para3;
                D_PRINTF("[THML] gTHML_MT0_MPC : %x\n", gTHML_MT0_MPC);
            }
            else if(para2 == 1)
            {
                gTHML_MT1_MPC = para3;
                D_PRINTF("[THML] gTHML_MT1_MPC : %x\n", gTHML_MT1_MPC);
            }
            else if(para2 == 2)
            {
                gTHML_MT2_MPC = para3;
                D_PRINTF("[THML] gTHML_MT2_MPC : %x\n", gTHML_MT2_MPC);
            }
            else
            {
                if(miSign == TRUE) gNandOffset = (0 - para3);
                else gNandOffset = para3;
                D_PRINTF("[THML] gNandOffset = %d\n", gNandOffset);
            }
            break;
    }
}

void Temperature_SetHCTM(uint32_t isEnable, uint8_t mt1Temp, uint32_t mt2Temp)
{
    if(isEnable)
    {
        gThermalMt1Thld = mt1Temp;
        gThermalMt2Thld = mt2Temp;
        gThermalExitMt2Thld = gThermalMt2Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
        gThermalExitMt1Thld = gThermalMt1Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
        D_PRINTF("[THML] gThermalMt1Thld : %x\n", gThermalMt1Thld);
        D_PRINTF("[THML] gThermalMt2Thld : %x\n", gThermalMt2Thld);
    }
    else
    {
        gThermalMt1Thld = THERMAL_THROTTLING_THRESHOLD_1;
        gThermalMt2Thld = THERMAL_THROTTLING_THRESHOLD_2;
        gThermalExitMt2Thld = gThermalMt2Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
        gThermalExitMt1Thld = gThermalMt1Thld - EXIT_THERMAL_DEGREE_DIFFERENCE;
        D_PRINTF("[THML] gThermalMt1Thld : %x\n", gThermalMt1Thld);
        D_PRINTF("[THML] gThermalMt2Thld : %x\n", gThermalMt2Thld);
    }
}

void Temperature_SetPowerState(uint32_t stateLevel)
{
   smPowerState = stateLevel;
   Temperature_PowerCreditCompare();
}

void Temperature_PowerCreditCompare()
{
    uint32_t currPowerStateCredit = 0;
    uint32_t currThermalCredit = 0;
    currPowerStateCredit = gSateToPowerCreditTbl[smPowerState];
    if(gThermalState == cThermal_MT_0) currThermalCredit = gTHML_MT0_MPC;
    else if(gThermalState == cThermal_MT_1) currThermalCredit = gTHML_MT1_MPC;
    else if(gThermalState == cThermal_MT_2) currThermalCredit = gTHML_MT2_MPC;

    rDsm.powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb = (currPowerStateCredit < currThermalCredit) ? currPowerStateCredit : currThermalCredit;
    // D_PRINTF("[PwrSt] PwrStCre|%x ThermalCre|%x gPwrCre|%x\n", currPowerStateCredit, currThermalCredit, rDsm.powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb);
}