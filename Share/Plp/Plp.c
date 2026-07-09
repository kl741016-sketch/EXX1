/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  This is Plp.c
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"

MODULE_SECTION_DRAM

#include "BuildPkg.h"
#include "HalI2c.h"
#include "Plp.h"
#include "Timer.h"
#include "MemIo.h"
#include "HalPmu.h"
#include "HalIrqGic.h"
#include "SharedVarsSoc.h"
#include "TraceLogRecord.h"
#if (CHK_FW_TYPE(FW_MAF))||(CHK_FW_TYPE(FW_AGING))
#include "MstTool.h"
#endif
#if (PLP_SERVICE_TEST)
#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE || _CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
#include "SysInfo.h"
#include "miniReclainUnitManager.h"
#include "SerialFlash.h"
#include "HalSflash.h"
#include "BufMgr.h"
#endif
#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
#include "FtlSpor.h"
#endif
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
#include "SysInfo.h"
#include "SerialFlash.h"
#include "HalSflash.h"
#if (LOADER == DISABLE)
#include "ExtraProcessorIpc.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#endif
#endif
#endif
//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static void             Plp_IrqRegister(void);
static void             Plp_IrqHandler(uint32_t param);
static Error_t          Plp_SetI2cAddress(void);
static Error_t          Plp_SetI2cIrqMask(void);
static Error_t          Plp_SetI2cPlpSysControl(void);
static Error_t          Plp_SetI2cDischargeVoltage(void);
static Error_t          Plp_SetI2cChargePower(void);
static uint32_t         Plp_SetI2cIrqStatus(void);
static void             Plp_FillI2cData(uint8_t data, uint8_t index);
static Error_t          Plp_I2cDataRead(uint8_t i2cRegister);
static Error_t          Plp_I2cDataWrite(uint32_t length);
static bool             Plp_GetI2cWaitDoneCapTest(void);
static uint32_t         Plp_GetI2cCheckCapTest(void);
static uint32_t         Plp_GetI2cCapacitanceVoltage(bool boost, bool dump);
static bool             Plp_WaitBoost(uint32_t specVol);
static void             Plp_BootCapTest(void);
#if 0
static void     Plp_GetI2cDetectDischargeDelay(void);
static uint16_t Plp_GetI2cCapacitanceDebug(void);

static uint32_t Plp_GetIoCapacitance(PlpHwCheckMode_t mode, uint32_t parameter);
static void     Plp_SetIoCapMode(uint8_t mode);

static Error_t  Plp_OneTimeInitInternal(InitBootMode_t initMode);
static Error_t  Plp_OneTimeInitExternal(InitBootMode_t initMode);
#endif

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
// for change
const uint16_t gPlpDisChrgCurrArraySilergy[PlpCapTestCurrSilergy_Cnt] =
{
    2240, 5270, 10000, 20000 //uA
};
const uint16_t gPlpChrgCurrArraySilergy[PlpChrgCurrSilergy_Cnt] =
{
    300, 500, 600, 800, 1000, 1500, 2000, 2500 //mA
};
const uint16_t gPlpDisChrgCurrArray5516[PlpCapTestCurr5516_Cnt] =
{
    2000, 5000, 10000, 20000 //uA
};
const uint16_t gPlpChrgCurrArray5516[PlpChrgCurr5516_Cnt] =
{
    800, 1150, 1500, 1850, 2200, 2550, 2900, 3250 //mA
};

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if (PLP_CAPACITANCE_FROM_I2C == TRUE)
    static uint8_t gCapacitanceI2cDataRead;
    static uint8_t gCapacitanceI2cDataWrite[PLP_I2C_MAX_DATA_BYTE];
#endif

DATA_SECTION_PLP_SET_CHARGE_DONE_BMP ATTR_USED volatile uint32_t smPlpChargeStatus[PLP_INIT_DONE_SIZE / sizeof(uint32_t)] = {0};
TimerTick_t     gPlpTickCapTest;
PlpIc_t         gPlpIc;
uint32_t        gPlpI2cAddr;
#if (_CPU_FUNC_ == PLP_IRQ_SERVICE_CORE)
bool            gPlpIrq = FALSE;
#endif
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)||((CHK_FW_TYPE(FW_AGING))&&(_CPU_FUNC_ == PLP_AGING_SERVICE_CORE))
tMF_RES_PLP_Hdr gFirstCapRes;
bool            gFirstCapTDone;
bool            gPlpPgsNotOK;
bool            gPlpTest;
uint32_t        gPlpCapTestCnt;
#if (!PLP_SERVICE_TEST)
uint32_t        gPlpTickPloss;
#endif
uint32_t        gPlpDelayDisC;
uint32_t        gPlpCheck24Sec;
uint32_t        gPlpDiscLowBdyCap;
uint16_t        gPlpDisChrgCurr;
uint16_t        gPlpChrgCurr;
uint16_t        gPlpDisVol1;
uint16_t        gPlpDisVol2;
uint16_t        gPlpChrgVol;
//uint32_t      gPlpExp[PLP_DETECT_SIZE];
#if (_PLP_ == PLP_EXT)
uint32_t        gExtPlpDone;
#endif
#endif
#if (PLP_SERVICE_TEST)
#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE || _CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
PlpSPORInfo_t   gPlpSPORInfo;
PlpStateInfo_t  gPlpStateInfo;
TimerTick_t     gPlpTickPloss;
#endif
#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
uint64_t        gPlpUncErrCnt = 0;
#endif
#endif

//-----------------------------------------------------------------------------
//  Imported variable
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
#if 0
#include "NormSection.h"
#if (_CPU_NAME_ == CPU_CORE)
#if (PLP_CAPACITANCE_FROM_I2C == TRUE)
//-----------------------------------------------------------------------------
/**
    Plp_SetI2cAddress
**/
//-----------------------------------------------------------------------------
static void Plp_SetI2cAddress(void)
{
    Error_t error = cEcNoError;

    gPlpI2cDevice = cI2cDevicePlpIC;
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cDetectDischargeDelay
**/
//-----------------------------------------------------------------------------
static void Plp_GetI2cDetectDischargeDelay(void)
{
    #if (PLP_IC == SILERGY_SY72025)
    uint32_t max = 0;
    uint16_t idx, delay;

    MEM_CLR(gPlpExp, sizeof(uint32_t) * PLP_DETECT_SIZE);

    Plp_GetI2cIssueCapTest();
    gPlpDelayDisC = 1;
    for (idx = 0; idx < PLP_DETECT_SIZE; idx++)
    {
        HalTimer_DelayMsec(100);
        gPlpExp[idx] = Plp_GetI2cDoneCapTest();
        max = MAX(max, gPlpExp[idx]);
    }

    for (idx = 0; idx < PLP_DETECT_SIZE; idx++)
    {
        if (gPlpExp[idx] >= max) break;
    }

    smHwInfoDdr->d.plpVth.vthH  = PLP_DISC_VOLTAGE_THRE_HIGH;
    smHwInfoDdr->d.plpVth.vthL  = PLP_DISC_VOLTAGE_THRE_LOW;
    smHwInfoDdr->d.plpVth.delay = (idx + 2) * 100;
    HwInfo_Synchorize();

    gPlpDelayDisC = smHwInfoDdr->d.plpVth.delay;
    #endif
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cCapacitanceDebug
**/
//-----------------------------------------------------------------------------
static uint16_t Plp_GetI2cCapacitanceDebug(void)
{
    #if (PLP_IC == SILERGY_SY72025)
    uint16_t capacitance;
    uint16_t capacitanceDischargeTime;
    uint8_t  originState;
    uint8_t  i;

    capacitance              = 0;
    capacitanceDischargeTime = 0;

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.Reg"));
    for (i = 0; i < 7; i++)
    {
        Plp_I2cDataRead(i);
        Debug_Log(cLogPlp, cLogInfo, ("|%2X", gCapacitanceI2cDataRead));
    }
    Debug_Log(cLogPlp, cLogInfo, ("\n"));

    // Step 0: get origin state
    Plp_I2cDataRead(PLP_REGISTER_SILERGY_SWITCH_FREQUENCY);
    //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.B|%2X\n", CapacitanceReadData));
    originState = gCapacitanceI2cDataRead;

    // Step 1: set Capacitance Measurement Enable
    Plp_I2cDataWrite(PLP_REGISTER_SILERGY_SWITCH_FREQUENCY, (originState | PLP_SILERGY_CAP_MEASUREMENT_ENABLE));
    //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.M|%2X\n", CapacitanceWritedata[1]));
    //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.A|%2X\n", CapacitanceReadData));

    HalTimer_DelayMsec(800);

    // Step 2: get tDisCharge byte high
    Plp_I2cDataRead(PLP_REGISTER_SILERGY_STR_CAPR_DISC_TIME_H);
    capacitance |= (gCapacitanceI2cDataRead << 8);
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.H|%2X|%4X\n", gCapacitanceI2cDataRead, capacitance));

    // Step 3: get tDisCharge byte low
    Plp_I2cDataRead(PLP_REGISTER_SILERGY_STR_CAPR_DISC_TIME_L);
    capacitance |= gCapacitanceI2cDataRead;
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.L|%2X|%4X\n", gCapacitanceI2cDataRead, capacitance));

    // Step 4: set Capacitance Measurement Disable
    Plp_I2cDataWrite(PLP_REGISTER_SILERGY_SWITCH_FREQUENCY, originState);
    Plp_I2cDataRead(PLP_REGISTER_SILERGY_SWITCH_FREQUENCY);
    //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap.R|%2X\n", CapacitanceReadData));

    capacitanceDischargeTime = capacitance * 2; // 2ms
    return capacitanceDischargeTime;
    #else
    return 0;
    #endif
}
#else // (PLP_CAPACITANCE_FROM_I2C == TRUE)
//-----------------------------------------------------------------------------
/**
    Plp_GetIoCapacitance
**/
//-----------------------------------------------------------------------------
static uint32_t Plp_GetIoCapacitance(PlpHwCheckMode_t mode, uint32_t parameter)
{
    HwTimerTick_t tick;
    HwTimerTick_t tickTotal;
    CapInfo_t     capInfo;
    uint32_t      dwMaxTimeout    = DWORD_MASK;
    uint32_t      dwChargeTime    = 0;
    uint32_t      dwDisChargeTime = 0;
    uint32_t      dwTotalTime     = 0;
    uint32_t      dwTimeoutFlag   = FALSE;

    MEM_CLR(&capInfo, sizeof(CapInfo_t));

    switch (mode)
    {
    /*
    case PlpHwCheckModeCharge:
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ENCON|%d|%d\n", PLP_GPIO_READ_OUTPUT_ENCON, parameter));
        if (parameter)   PLP_GPIO_WRITE_OUTPUT_ENCON(1); //ENCON OUTPUT HIGH
        else            PLP_GPIO_WRITE_OUTPUT_ENCON(0); //ENCON OUTPUT LOW
        break;
    case PlpHwCheckModeCTest:
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C_TEST|%d|%d\n", PLP_GPIO_READ_OUTPUT_C_TEST, parameter));
        if (parameter)   PLP_GPIO_WRITE_OUTPUT_C_TEST(1); //C_TEST OUTPUT HIGH
        else            PLP_GPIO_WRITE_OUTPUT_C_TEST(0); //C_TEST OUTPUT LOW
        break;
    */
    case PlpHwCheckModeTest:
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] FunctionStart\n"));
        Plp_SetIoCapMode(PLP_CHARGE);

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLoss|%d SPG|%d\n", PLP_GPIO_READ_INTPUT_PLOSS, PLP_GPIO_READ_INTPUT_SPG));
        if ((PLP_GPIO_READ_INTPUT_SPG == 1) && (PLP_GPIO_READ_INTPUT_PLOSS == 1))
        {
            tickTotal = HalTimer_ReadTick();
            Plp_SetIoCapMode(PLP_DISCHARGE);

            // TPS3700DDCR when change C_HEALTH(Discharge) will pulse before discharge so need filter
            //      |--|   |------------------------------|
            // _____|  |___|                              |___________________

            while (dwMaxTimeout--)
            {
                if (PLP_GPIO_READ_INTPUT_C_HEALTH)
                {
                    tick = HalTimer_ReadTick();
                    while (PLP_GPIO_READ_INTPUT_C_HEALTH)
                    {
                        if (dwMaxTimeout)   dwMaxTimeout--;
                        else                break;
                    }
                    if (HalTimer_GetElapsedTimeUsec(tick) > PLP_HWCHECK_FILTER_IC_DISCHARGE_PULSE_TH)
                    {
                        dwDisChargeTime = HalTimer_GetElapsedTimeUsec(tick);
                        break;
                    }
                }
            }

            // Recharge
            M_PRINTF("[PLP ] ReCharge\n");
            HalTimer_DelayMsec(100);
            tick = HalTimer_ReadTick();
            Plp_SetIoCapMode(PLP_CHARGE);
            while (!PLP_GPIO_READ_INTPUT_SPG)
            {
                if (dwMaxTimeout)   dwMaxTimeout--;
                else                break;
            }

            dwChargeTime = HalTimer_GetElapsedTimeUsec(tick);
            dwTotalTime  = HalTimer_GetElapsedTimeUsec(tickTotal);
            capInfo.ChargeTime    = dwChargeTime;
            capInfo.DisChargeTime = dwDisChargeTime;

            if (dwMaxTimeout == 0)  dwTimeoutFlag = TRUE;

            if (dwTimeoutFlag == FALSE)
            {
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] DisCharge|%d.", (dwDisChargeTime/1000)));
                dwDisChargeTime = dwDisChargeTime % 1000;
                if      (dwDisChargeTime<10)    Debug_Log(cLogPlp, cLogInfo, ("00"));
                else if (dwDisChargeTime<100)   Debug_Log(cLogPlp, cLogInfo, ("0"));
                Debug_Printf("%dms\n", dwDisChargeTime);

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Charge|%d.", (dwChargeTime/1000)));
                dwChargeTime = dwChargeTime % 1000;
                if      (dwChargeTime<10)   Debug_Log(cLogPlp, cLogInfo, ("00"));
                else if (dwChargeTime<100)  Debug_Log(cLogPlp, cLogInfo, ("0"));
                Debug_Printf("%dms\n", dwChargeTime);

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Total|%d.", (dwTotalTime/1000)));
                dwTotalTime = dwTotalTime % 1000;
                if      (dwTotalTime<10)   Debug_Log(cLogPlp, cLogInfo, ("00"));
                else if (dwTotalTime<100)  Debug_Log(cLogPlp, cLogInfo, ("0"));
                Debug_Printf("%dms\n", dwTotalTime);
            }
            else
            {
                Debug_Log(cLogPlp, cLogError, ("[PLP ] Timeout\n"));
            }

            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] FunctionEnd\n"));
        }
        break;
    default:
        break;
    }

    return capInfo.DisChargeTime;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetIoCapMode

    @param[in]  mode
**/
//-----------------------------------------------------------------------------
static void Plp_SetIoCapMode(uint8_t mode)
{
    switch (mode)
    {
    case PLP_CHARGE:
        PLP_GPIO_WRITE_OUTPUT_C_TEST(DISABLE);  // C_TEST OUTPUT LOW
        PLP_GPIO_WRITE_OUTPUT_ENCON(ENABLE);    // ENCON OUTPUT HIGH
        break;
    case PLP_DISCHARGE:
        PLP_GPIO_WRITE_OUTPUT_C_TEST(ENABLE);   // C_TEST OUTPUT HIGH
        PLP_GPIO_WRITE_OUTPUT_ENCON(DISABLE);   // ENCON OUTPUT LOW
        break;
    default:
        break;
    }
}
#endif // (PLP_CAPACITANCE_FROM_I2C == FALSE)
#endif // (_CPU_NAME_ == CPU_CORE)

#if (_PLP_ == PLP_INT)
//-----------------------------------------------------------------------------
/**
    Plp_OneTimeInitInternal

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
static Error_t Plp_OneTimeInitInternal(InitBootMode_t initMode)
{
    PLP_SET_STATUS(_CPU_NAME_, PLP_CHARGE);
    #if (_CPU_NAME_ == CPU_HOST)
        #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
            #if   (PLP_IC == SILERGY_SY72025)
            HalGpio_OutputDisable(BIT(PLP_TESTPIN_SPG) | BIT(PLP_TESTPIN_PLOSS));
            #elif (PLP_IC == MPS_MP5515)
            HalGpio_OutputDisable(BIT(PLP_TESTPIN_INT) | BIT(PLP_TESTPIN_PLOSS));
            #endif
        #else
            HalGpio_OutputEnable(PLP_TESTPIN_OUTPUT);        // Enable ENCON & C_Test pin Ouput
            HalGpio_WritePin(PLP_TESTPIN_C_TEST, DISABLE);   // Disable C_Test
            HalGpio_WritePin(PLP_TESTPIN_ENCON, ENABLE);     // PLP Charge
        #endif
    #elif (_CPU_NAME_ == CPU_CORE)
        uint32_t timeout, plTime = DWORD_MASK;

        #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
        Plp_SetI2cOneTimeInit();
        #endif

        gPlpPgsNotOK        = FALSE;
        gPlpCheck24Sec      = 0;
        gPlpTickCapTest     = DWORD_MASK;
        timeout             = HalTimer_ReadTick();

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Gpio|0x%4X\n", HalGpio_ReadAllPin()));

        do
        {
            if (plTime == DWORD_MASK && HalGpio_ReadPin(PLP_TESTPIN_PLOSS) == PLP_NOPLOSS)
            {
                plTime  = HalTimer_GetElapsedTimeMsec(timeout);
                timeout = HalTimer_ReadTick();

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Gpio|0x%4X ChgPls|%4dms\n", HalGpio_ReadAllPin(), plTime));
            }

            #if   (PLP_IC == SILERGY_SY72025)
            if (HalGpio_ReadPin(PLP_TESTPIN_SPG) == PLP_CHARGE)
            #elif (PLP_IC == MPS_MP5515)
            if (Plp_GetI2cCapacitanceVoltage() == PLP_CHARGE)
            #endif
            {
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Gpio|0x%4X ChgSpg|%4dms\n", HalGpio_ReadAllPin(), HalTimer_GetElapsedTimeMsec(timeout)));

                #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
                if (initMode == cInitBootCold || initMode == cInitBootColdFAMode)
                {
                    Plp_GetI2cIssueCapTest();
                }
                #endif

                break;
            }
        } while (HalTimer_GetElapsedTimeMsec(timeout) <= PLP_CHARGE_TIMEOUT_MS);

        if (plTime > PLP_PLOSS_TIMEOUT_MS)
        {
            AplJournal_Register(JNL_TAG_PLP_PLOSS, HalGpio_ReadAllPin(), 0, 0);
        }

        if (HalTimer_GetElapsedTimeMsec(timeout) > PLP_CHARGE_TIMEOUT_MS)
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ChgTO|%dms\n", HalTimer_GetElapsedTimeMsec(timeout)));
            AplJournal_Register(JNL_TAG_PLP_CHARGE, HalGpio_ReadAllPin(), 0, 0);
        }
    #elif (_CPU_NAME_ == CPU_MEDIA)
        Plp_IrqRegister();
    #endif

    return(cEcNoError);
}

#elif (_PLP_ == PLP_EXT)
//-----------------------------------------------------------------------------
/**
    Plp_OneTimeInitExternal

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
static Error_t Plp_OneTimeInitExternal(InitBootMode_t initMode)
{
    PLP_SET_STATUS(_CPU_NAME_, PLP_CHARGE);
    #if (_CPU_NAME_ == CPU_CORE)
        gExtPlpDone = FALSE;
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] External\n"));
    #endif
    return(cEcNoError);
}
#endif
#endif

//-----------------------------------------------------------------------------
/**
    Plp_IrqRegister
    GPIO/Test pins Irq Enable
**/
//-----------------------------------------------------------------------------
static void Plp_IrqRegister(void)
{
    #if (_CPU_FUNC_ == PLP_IRQ_SERVICE_CORE)
    HalApb_ConfigGpio(PLP_TESTPIN_STRPG, cInput, TRUE);
    HalApb_ConfigGpio(PLP_TESTPIN_PLOSS, cInput, TRUE);

    HalPmu_SetGpioIntrPolarity(PLP_TESTPIN_STRPG, cGpioItrDetectFallEdge);
    HalPmu_SetGpioIntrPolarity(PLP_TESTPIN_PLOSS, cGpioItrDetectFallEdge);

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Enable Plp irq\n"));
    /// Set up the interrupt priority and targets for GPIO.
    HalIrqGic_SetTargetsAndPriority(cIrqGpio, BIT(HalCpu_GetCoreId()), cIrqPriorityLevel0);
    HalIrqGic_SetTriggerMode(cIrqGpio, cIrqTriggerEdge);

    /// Register Plp Irq handler
    HalIrqGic_RegisterHandler(cIrqGpio, Plp_IrqHandler, ENABLE);
    HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_STRPG);
    HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_PLOSS);

    if (PLP_IC_FW == MPS_MP5515)
    {
        HalApb_ConfigGpio(PLP_TESTPIN_INT,   cInput, TRUE);
        HalPmu_SetGpioIntrPolarity(PLP_TESTPIN_INT,   cGpioItrDetectRiseEdge);
        HalPmu_SetGpioIntrPolarity(PLP_TESTPIN_STRPG, cGpioItrDetectRiseEdge);
        HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_INT);
        HalPmu_CtrlGpioIntr(TRUE, PLP_TESTPIN_INT);
    }

    HalPmu_CtrlGpioIntr(TRUE, PLP_TESTPIN_PLOSS);
    HalPmu_CtrlGpioIntr(TRUE, PLP_TESTPIN_STRPG);
    #endif
}

//-----------------------------------------------------------------------------
/**
    PLP interrupt service rotuine.\n
**/
//-----------------------------------------------------------------------------
ITCM_CODE static void Plp_IrqHandler(uint32_t param)
{
    #if(_MODEL_TYPE_ == TYPE_E3S)
    bool isSmbusReset = FALSE;
    isSmbusReset = HalPmu_SmBusIsReset();
    #endif

    //Debug_Log(cLogPlp, cLogInfo, ("[GPIO] Irq PIN = %x\n", HalPmu_GetGpioIntrStatus());
    #if (_CPU_FUNC_ == PLP_IRQ_SERVICE_CORE)
    if (HalPmu_GetGpioIntrStatus() & BIT(PLP_TESTPIN_PLOSS))
    {
        if (smTempRawData.thmlShutdown != true)
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] \033[7;31mIrq PLOSS\033[m\n"));
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n",HalPmu_GetGpioIntrStatus()));
            // #if (PLP_IC == MPS_MP5515)
            // gPlpTickPloss = HalTimer_ReadGlobalTimerTick();

            #if (PLP_SERVICE_TEST)
            smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
            #endif
            PLP_SET_STATUS(HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId(), PLP_DISCHARGE);
            gPlpIrq = TRUE;
        }
        smTrCloseIpcFlag = true;
        HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_PLOSS);
        // #endif
    }
    else if (HalPmu_GetGpioIntrStatus() & BIT(PLP_TESTPIN_STRPG))   //PGS
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Irq STRPG\n"));
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n",HalPmu_GetGpioIntrStatus()));
        HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_STRPG);
        #if ((LOADER == DISABLE) && (!(CHK_FW_TYPE(FW_AGING))))
        // no captest && no PLOSS
        if (!smIssueCapTest && gPlpIrq == FALSE)
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Trigger Emergency captest\n"));
            smEmergencyCapTest = TRUE;
        }
        if (smIssueCapTest) smIssueCapTest = FALSE;
        #endif
        // #if (PLP_IC != MPS_MP5515)
        // gPlpTickPloss = HalTimer_ReadGlobalTimerTick();
        // PLP_SET_STATUS(HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId(), PLP_DISCHARGE);
        // #endif
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        if (HalPmu_GetGpioIntrStatus() & BIT(PLP_TESTPIN_INT))
        {
            // if (gPlpTest != TRUE)
            {Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Irq INT\n"));}
            HalPmu_ClearGpioIntrStatus(PLP_TESTPIN_INT);
            // gPlpPgsNotOK     = TRUE;
            //gPlpCheck24Sec   = (PLP_CKECK24_SEC > PLP_PGS_NOT_OK_CHK_SEC) ? (PLP_CKECK24_SEC - PLP_PGS_NOT_OK_CHK_SEC) : PLP_CKECK24_SEC;
            //smSmartCapHealth = SYSINFO->d.LogInfo.d.LogSmart[0].smartCapHealth = SYSINFO->d.MiscData.d.capHealth = 0;
        }
    }
    #if(_MODEL_TYPE_ == TYPE_E3S)
    else if(isSmbusReset)
    {
        Debug_Log(cLogNvmeMI, cLogInfo, ("[SMBus] SMBUS Reset irq, isSmbusReset 0x%x\n", (uint32_t)isSmbusReset));
        smSMBusRstFlag = TRUE;
        HalI2c_Enable(cI2cPort1, FALSE);
        HalPmu_SmBusClearResetInterrupt();
        TRACELOG_RECORD_INFO(cTrOobSmbusReset, &isSmbusReset, sizeof(isSmbusReset));
    }
    #endif
    else
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n",HalPmu_GetGpioIntrStatus()));
        HalPmu_ClearGpioIntrStatus(cNumberOfPin);
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cAddress
**/
//-----------------------------------------------------------------------------
static Error_t Plp_SetI2cAddress(void)
{
    Error_t error = cEcNoError;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    // TODO : check plp ic flow, temp assume Silergy slave address is 0x59  --> modify to 0x5A
    //                                       Mp5516  slave address is 0x5A
    uint8_t checkReg, retryCnt = 5;

    checkReg = PLP_IC_CHECK_REGISTER;
    gPlpI2cAddr = 0x5B;
    error = Plp_I2cDataRead(checkReg);
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP IC Identify 0xF|%x Error|%x\n", gCapacitanceI2cDataRead, error));

    // Retry 5 times
    if (error != cEcNoError)
    {
        while(retryCnt--)
        {
            error = cEcNoError;
            error = Plp_I2cDataRead(checkReg);
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP IC Retry Identify 0xF|%x Error|%x\n", gCapacitanceI2cDataRead, error));
            if (error == cEcNoError) break;
        }
    }

    if (error == cEcNoError)
    {
        if (GET_BIT(gCapacitanceI2cDataRead,PLP_IC_CHECK_BIT) == TRUE)
        {
            gPlpIc = MPS_MP5516;
        }
        else
        {
            gPlpIc = SILERGY_SY72025;
        }
    }
    else
    {
        gPlpI2cAddr = 0x33;
        gPlpIc      = MPS_MP5515;
        error       = cEcNoError;
        // error = Plp_I2cDataRead(checkReg);
        // Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP IC Identify 0xF|%x Error|%x\n", gCapacitanceI2cDataRead, error));
        // if (error == cEcNoError)
        // {
        //     gPlpIc = MPS_MP5515;
        // }
        // else
        // {
        //     Debug_Log(cLogPlp, cLogError, ("[PLP ] Identify plp ic Fail\n"));
        //     gPlpIc = MPS_MP5515;
        //     // ASSERT(0);
        // }
    }

    // error = Plp_I2cDataRead(PLP_REGISTER_MP5515_IRQ2);
    // Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP IC IRQ2|%x Error|%x\n", gCapacitanceI2cDataRead, error));
    #if (LOADER == DISABLE)
    smPlpIC = gPlpIc;
    #endif
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Identify plp ic Addr|%x error|%x\n", gPlpI2cAddr, error));
    #if ((CHK_FW_TYPE(FW_AGING))&&(LOADER == DISABLE))
    smPlpIC = gPlpIc;
    #endif
#endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cIrqMask
**/
//-----------------------------------------------------------------------------
static Error_t Plp_SetI2cIrqMask(void)
{
    Error_t error = cEcNoError;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    uint8_t index = 0;
    if (PLP_IC_FW == MPS_MP5515)
    {
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1_MASK, index++);
        Plp_FillI2cData(PLP_MP5515_IRQ1_MASK_CONTROL, index++);
        error |= Plp_I2cDataWrite(index);
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ2_MASK, index++);
        Plp_FillI2cData(PLP_MP5515_IRQ2_MASK_CONTROL, index++);
        error |= Plp_I2cDataWrite(index);
    }
#endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cPlpSysControl
**/
//-----------------------------------------------------------------------------
static Error_t Plp_SetI2cPlpSysControl(void)
{
    Error_t error = cEcNoError;
    uint8_t index = 0;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    if (PLP_IC_FW == SILERGY_SY72025)
    {
        #if (PLP_I2C_MTP == ENABLE)
        Plp_I2cDataRead(PLP_REGISTER_SILERGY_MTP_CONTROL);
        if ((gCapacitanceI2cDataRead & BIT(PLP_SILERGY_MTP_WRITE_STS_OFST)) == PlpMtpWriteNotBusySilergy)
        {
            Plp_FillI2cData(PLP_REGISTER_SILERGY_MTP_CONTROL, index++);
            Plp_FillI2cData((ENABLE * BIT(PLP_SILERGY_MTP_WRITE_CTRL_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }
        #endif
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_SWITCH_FREQ, index++);
        //Need to check PLP_SILERGY_SF_MODE_OFST
        Plp_FillI2cData(((PlpSfFreqSilergy_1     * BIT(PLP_SILERGY_SF_FREQ_OFST))           |\
                        (PlpSfEsrThresSilergy_0  * BIT(PLP_SILERGY_SF_ESR_DET_THRE_OFST))   |\
                        (0                       * BIT(PLP_SILERGY_SF_MODE_OFST))           |\
                        (DISABLE                 * BIT(PLP_SILERGY_SF_CAP_TEST_EN_OFST))    |\
                        (0                       * BIT(PLP_SILERGY_SF_REVRSE_BLK_EN_OFST))  |\
                        (0                       * BIT(PLP_SILERGY_SF_CAP_PRE_CHR_EN_OFST))),\
                        index++);
        error |= Plp_I2cDataWrite(index);
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        Plp_FillI2cData(PLP_REGISTER_MP5515_VIN_REC_CTRL, index++);
        Plp_FillI2cData(PLP_MP5515_VIN_REC_MODE, index++);
        error |= Plp_I2cDataWrite(index);
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_SYSCTRL2, index++);
        Plp_FillI2cData(PLP_MP5515_BUCK_FSW, index++);
        error |= Plp_I2cDataWrite(index);
    }
    else if (PLP_IC_FW == MPS_MP5516)
    {
        #if (PLP_I2C_MTP == ENABLE)
        index = 0;
        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_MTP);
        if ((gCapacitanceI2cDataRead & BIT(PLP_MP5516_MTP_WRITE_STS_OFST)) == PlpMtpWriteNotBusy5516)
        {
            Plp_FillI2cData(PLP_REGISTER_MP5516_MTP, index++);
            Plp_FillI2cData((ENABLE * BIT(PLP_MP5516_MTP_WRITE_CTRL_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }
        #endif
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STRG, index++);
        Plp_FillI2cData(((PlpStrgFsw5516_2   * BIT(PLP_MP5516_STRG_FSW_OFST))       |\
                        (PlpStrgEsrTh5516_1  * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    |\
                        (DISABLE             * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    |\
                        (0                   * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))), \
                        index++);
        error |= Plp_I2cDataWrite(index);

        //for Debug
        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n", gCapacitanceI2cDataRead));

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STATUS, index++);
        Plp_FillI2cData(gCapacitanceI2cDataRead,    index++);
        error |= Plp_I2cDataWrite(index);

    }
#endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cDischargeVoltage
**/
//-----------------------------------------------------------------------------
static Error_t Plp_SetI2cDischargeVoltage(void)
{
    Error_t error = cEcNoError;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    uint8_t index = 0;
    if (PLP_IC_FW == SILERGY_SY72025)
    {
        Plp_I2cDataRead(PLP_REGISTER_SILERGY_VDIS1);

        if (PLP_SILERGY_GET_VDIS(gCapacitanceI2cDataRead) != PLP_DEFAULT_DIS_VOL1)
        {
            Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change V1 from %d to|%d mV\n", PLP_SILERGY_GET_VDIS(gCapacitanceI2cDataRead), PLP_DEFAULT_DIS_VOL1));
            index = 0;
            Plp_FillI2cData(PLP_REGISTER_SILERGY_VDIS1, index++);
            Plp_FillI2cData((PLP_SILERGY_SET_VDIS_STEP(PLP_DEFAULT_DIS_VOL1) * BIT(PLP_SILERGY_VDIS1_VDIS_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_VDIS2);

        if (PLP_SILERGY_GET_VDIS(gCapacitanceI2cDataRead) != PLP_DEFAULT_DIS_VOL2)
        {
            Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change V2 from %d to|%d mV\n", PLP_SILERGY_GET_VDIS(gCapacitanceI2cDataRead), PLP_DEFAULT_DIS_VOL2));
            index = 0;
            Plp_FillI2cData(PLP_REGISTER_SILERGY_VDIS2, index++);
            Plp_FillI2cData((PLP_SILERGY_SET_VDIS_STEP(PLP_DEFAULT_DIS_VOL2) * BIT(PLP_SILERGY_VDIS2_VDIS_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        Plp_FillI2cData(PLP_REGISTER_MP5515_CAP_THRE, index++);
        Plp_FillI2cData((PLP_MP5515_ICH << 4 | PLP_MP5515_PGS_THRE), index++);
        error |= Plp_I2cDataWrite(index);

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ICH|%d PGS_THRE|%d\n", PLP_MP5515_ICH,
        //                                        PLP_MP5515_PGS_THRE + PLP_MP5515_PGS_THRE_BASIC));
    }
    else if (PLP_IC_FW == MPS_MP5516)
    {
        Plp_I2cDataRead(PLP_REGISTER_MP5516_VSTRG1);
        if (PLP_MP5516_GET_VSTRG(gCapacitanceI2cDataRead) != PLP_DEFAULT_DIS_VOL1)
        {
            Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change V1 from %d to|%d mV\n", PLP_MP5516_GET_VSTRG(gCapacitanceI2cDataRead), PLP_DEFAULT_DIS_VOL1));
            index = 0;
            Plp_FillI2cData(PLP_REGISTER_MP5516_VSTRG1, index++);
            Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(PLP_DEFAULT_DIS_VOL1) * BIT(PLP_MP5516_VSTRG1_VSTRG_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }
        gPlpDisVol1 = PLP_DEFAULT_DIS_VOL1;

        Plp_I2cDataRead(PLP_REGISTER_MP5516_VSTRG2);
        if (PLP_MP5516_GET_VSTRG(gCapacitanceI2cDataRead) != PLP_DEFAULT_DIS_VOL2)
        {
            Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change V2 from %d to|%d mV\n", PLP_MP5516_GET_VSTRG(gCapacitanceI2cDataRead), PLP_DEFAULT_DIS_VOL2));
            index = 0;
            Plp_FillI2cData(PLP_REGISTER_MP5516_VSTRG2, index++);
            Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(PLP_DEFAULT_DIS_VOL2) * BIT(PLP_MP5516_VSTRG2_VSTRG_OFST)), index++);
            error |= Plp_I2cDataWrite(index);
        }
        gPlpDisVol2 = PLP_DEFAULT_DIS_VOL2;
    }
#endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cChargePower
**/
//-----------------------------------------------------------------------------
static Error_t Plp_SetI2cChargePower(void)
{
    Error_t  error = cEcNoError;
    uint8_t  index = 0, chrgIdx = 0, disChrgIdx = 0;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    if (PLP_IC_FW == SILERGY_SY72025)
    {
        uint16_t buckVol = 0;
        index = 0;

        //Step1. Set boost & disCharge current
        do
        {
            if (gPlpChrgCurr == gPlpChrgCurrArraySilergy[chrgIdx]) break;
        } while(++chrgIdx != PlpChrgCurrSilergy_Cnt);

        do
        {
            if (gPlpDisChrgCurr == gPlpDisChrgCurrArraySilergy[disChrgIdx]) break;
        } while (++disChrgIdx != PlpCapTestCurrSilergy_Cnt);

        ASSERT( ((chrgIdx != PlpChrgCurrSilergy_Cnt) && (disChrgIdx != PlpCapTestCurrSilergy_Cnt)) );

        Plp_FillI2cData(PLP_REGISTER_SILERGY_DC2DC, index++);
        Plp_FillI2cData(((ENABLE     * BIT(PLP_SILERGY_DCP_PLP_EN_OFST))       |\
                        (chrgIdx    * BIT(PLP_SILERGY_DCP_BOOST_CURR_OFST))   |\
                        (disChrgIdx * BIT(PLP_SILERGY_DCP_IDIS_CURR_OFST))),
                        index++);
        error |= Plp_I2cDataWrite(index);

        //Step2. Set buck off voltage
        index = 0;

        buckVol = PLP_SILERGY_OFF_DEFAULT_VOL;
        ASSERT( ((buckVol <= PLP_SILERGY_OFF_MAX_VOL) && (buckVol >= PLP_SILERGY_OFF_MIN_VOL)) );

        Plp_FillI2cData(PLP_REGISTER_SILERGY_BUCK_OFF, index++);
        Plp_FillI2cData((PLP_SILERGY_SET_OFF_VOL_STEP(buckVol) * BIT(PLP_SILERGY_OFF_VOL_OFST)), index++);
        error |= Plp_I2cDataWrite(index);
    }
    else if (PLP_IC_FW == MPS_MP5516)
    {
        Plp_FillI2cData(PLP_REGISTER_MP5516_EFUSE, index++);
        Plp_FillI2cData(((ENABLE             * BIT(PLP_MP5516_EFUSE_EN_OFST))       |\
                        (PlpEfuseCurr5516_7  * BIT(PLP_MP5516_EFUSE_ILIM_OFST))), \
                        index++);
        error |= Plp_I2cDataWrite(index);
        //Set boost & disCharge current
        do
        {
            if (gPlpChrgCurr == gPlpChrgCurrArray5516[chrgIdx]) break;
        } while(++chrgIdx != PlpChrgCurr5516_Cnt);

        do
        {
            if (gPlpDisChrgCurr == gPlpDisChrgCurrArray5516[disChrgIdx]) break;
        } while (++disChrgIdx != PlpCapTestCurr5516_Cnt);

        ASSERT( ((chrgIdx != PlpChrgCurr5516_Cnt) && (disChrgIdx != PlpCapTestCurr5516_Cnt)) );

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_PLP, index++);
        Plp_FillI2cData((ENABLE     * BIT(PLP_MP5516_PLP_ENCH))                 |\
                        (chrgIdx    * BIT(PLP_MP5516_PLP_ICHARGE_OFST))         |\
                        (disChrgIdx * BIT(PLP_MP5516_PLP_IDIS_CAP_TEST_OFST)),
                        index++);
        error |= Plp_I2cDataWrite(index);

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STRG, index++);
        Plp_FillI2cData(((PlpStrgFsw5516_2   * BIT(PLP_MP5516_STRG_FSW_OFST))       |\
                        (PlpStrgEsrTh5516_1  * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    |\
                        (DISABLE             * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    |\
                        (0                   * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))), \
                        index++);
        error |= Plp_I2cDataWrite(index);
    }
#endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cIrqStatus
**/
//-----------------------------------------------------------------------------
static uint32_t Plp_SetI2cIrqStatus(void)
{
    Error_t error = cEcNoError;
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    uint8_t index = 0;
    if (PLP_IC_FW == MPS_MP5515)
    {
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1, index++);
        Plp_FillI2cData((PLP_MP5515_CAP_TEST_DONE | PLP_MP5515_ADC_DONE | PLP_MP5515_PGS_NOT_OK), index++);
        error |= Plp_I2cDataWrite(index);
        if (error != cEcNoError) return (TRUE);

        Plp_I2cDataRead(PLP_REGISTER_MP5515_IRQ1);
        return (gCapacitanceI2cDataRead & PLP_MP5515_PGS_NOT_OK);
    }
    else
    {
        return 0;
    }
#else
    return 0;
#endif
}

//-----------------------------------------------------------------------------
/**
    Plp_I2CInit

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
void Plp_I2CPortInit(InitBootMode_t initMode)
{
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    Error_t error = cEcNoError;
    #if (_PLP_ == PLP_INT)
        #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
        /// Init I2C
        // error |= HalI2c_PortInit(cI2cPort0, cI2cMaster, cI2cAddr7Bits, 0x00, cI2cPortSpeed100k);
        // error |= Plp_SetI2cAddress();
        error |= Plp_SetI2cIrqMask();
        error |= Plp_SetI2cPlpSysControl();
        error |= Plp_SetI2cDischargeVoltage();
        error |= Plp_SetI2cChargePower();
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C%dC%d init i2c|%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId(), error));
        #endif
    #endif

// init for aging
#elif ((CHK_FW_TYPE(FW_AGING))&&(_CPU_FUNC_ == PLP_AGING_SERVICE_CORE))
    Error_t error = cEcNoError;
    #if (_PLP_ == PLP_INT)
        #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
        // wait until main service set PlpIC
        while (smPlpIC == DWORD_MASK)__nop();
        gPlpIc = smPlpIC;
        if(PLP_IC_FW != MPS_MP5515)gPlpI2cAddr = 0x5B;
        else if(PLP_IC_FW == MPS_MP5515)gPlpI2cAddr = 0x33;
        if(gPlpIc!=SILERGY_SY72025 && gPlpIc!=MPS_MP5516 && gPlpIc!=MPS_MP5515) ASSERT(0);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C%dC%d init I2C Addr done|%x\n",HalCpu_GetClusterId(), HalCpu_GetCoreId(),gPlpI2cAddr));
        #endif
    #endif
#endif
}

//-----------------------------------------------------------------------------
/**
    Plp_OneTimeInit

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Plp_OneTimeInit(InitBootMode_t initMode)
{
#if (_PLP_ == PLP_INT)
    PLP_SET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId()), PLP_CHARGE);
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C%dC%d set status\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    #if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)||((CHK_FW_TYPE(FW_AGING))&&(_CPU_FUNC_ == PLP_AGING_SERVICE_CORE))
    CSTR plpIc[3] = {"SILERGY", "MP5515", "MP5516"};
    Error_t error = cEcNoError;

    #if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    // Identify PMIC in the very begining
    error |= HalI2c_PortInit(cI2cPort0, cI2cMaster, cI2cAddr7Bits, 0x00, cI2cPortSpeed100k);
    error |= Plp_SetI2cAddress();
    if (error != cEcNoError)
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] I2C init error|%x\n", error));
        // ASSERT(0);
    }
    #endif

    if (PLP_IC_FW != MPS_MP5515)
    {
        gPlpDisVol1     = PLP_DEFAULT_DIS_VOL1;                    //mV
        gPlpDisVol2     = PLP_DEFAULT_DIS_VOL2;                    //mV
        gPlpChrgVol     = 28000;                                   //mV, need to check

        if(PLP_IC_FW == MPS_MP5516)
            {
                gPlpDisChrgCurr = gPlpDisChrgCurrArray5516[PlpCapTestCurr5516_2];         //uA
                gPlpChrgCurr    = gPlpChrgCurrArray5516[PlpChrgCurr5516_2];               //mA
            }
        else
            {
                gPlpDisChrgCurr = gPlpDisChrgCurrArraySilergy[PlpCapTestCurrSilergy_2];   //uA
                gPlpChrgCurr    = gPlpChrgCurrArraySilergy[PlpChrgCurrSilergy_5];         //mA
            }
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Vdis1|%d mV Vdis2|%d mV, DisC Curr|%d uA, Vol|%dmV, Charg Curr|%d mA, Vol|%dmV\n",
                                        gPlpDisVol1,     gPlpDisVol2,
                                        gPlpDisChrgCurr, PLP_DISCHARGE_VOLTAGE,
                                        gPlpChrgCurr,    gPlpChrgVol));
    }
    Plp_I2CPortInit(0);
    gPlpCapTestCnt      = 0;
    gPlpCheck24Sec      = 0;
    gPlpDiscLowBdyCap   = PLP_DISC_LOW_BDY_CAP;
    gPlpTickCapTest     = QWORD_MASK;
    gFirstCapTDone      = FALSE;
    gPlpTest            = FALSE;

    if (PLP_IC_FW == MPS_MP5515 || PLP_IC_FW == MPS_MP5516)
        {gPlpPgsNotOK    = FALSE;}

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Plp IC|%7s\n", plpIc[gPlpIc]));
    #endif
    #if (LOADER == DISABLE) && (_CPU_FUNC_ == PLP_IRQ_SERVICE_CORE)
    Plp_IrqRegister();
    #endif
#else
    Debug_Log(cLogPlp, cLogError, ("[PLP ] TypeErr\n"));
    ASSERT(FALSE);
#endif
    #if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
    Plp_BootCapTest();
    #endif
    return(cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    Plp_SecTimeInit

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Plp_SecTimeInit(InitBootMode_t initMode)
{
    #if (_PLP_ == PLP_INT)
        #if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
        capTResult_t    capTResult   = {0};
        uint8_t cpuId;

        Plp_GetI2cWaitDoneCapTest();
        // 5515 can't waitboost before getresult -> will change vol1 vol2 register
    if (PLP_IC_FW != MPS_MP5515)
    {
        if(PLP_IC_FW == MPS_MP5516)
        {Plp_WaitBoost(PLP_VOLTAGE_THRE_5516 * 1000);}     // Needed to check appropriate voltage
        else
        {Plp_WaitBoost(PLP_VOLTAGE_THRE_SILERGY * 1000);}  // Needed to check appropriate voltage
        capTResult = Plp_GetI2cDoneCapTest();
    }
    else
    {
        capTResult = Plp_GetI2cDoneCapTest();
        Plp_WaitBoost(PLP_VOLTAGE_THRE_5515 * 1000);
    }

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%dmV DisC|%dms CB|%duF LB|%duF\n",
                                        capTResult.backVol1,
                                        capTResult.backVol2,
                                        capTResult.disChargeTime,
                                        capTResult.capacitance,
                                        gPlpDiscLowBdyCap));

        Error_t error = cEcNoError;
        #if (PLP_TRACELOG)
        Plp_TraceLogRecordPlpInit(&capTResult);
        #endif
        #if (LOADER == DISABLE)
        // Enter Admin mode and send Warning
        if (capTResult.capacitance < PLP_DISC_LOW_BDY_CAP)
        {
            IpcAdminStatusEntry_t adminStsEntry = {0};
            adminStsEntry.opcode    = cPlpTriggerWarn;
            adminStsEntry.plpTest   = TRUE;
            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, (void*)&adminStsEntry, sizeof(MsgSync_t));
            } while (error != cEcNoError);

            #if (PLP_FAIL_FACTOR)
            DebugDump_Trigger(MAIN_STOP_PLP_CAP_FAILED, 0, 0, __FILE__, __LINE__);
            #endif

        }
        else
        {
            smPlpCapWarning = FALSE;
        }
        #endif

        #if ((LOADER == DISABLE) && (!(CHK_FW_TYPE(FW_AGING))))
        if (smIssueCapTest) smIssueCapTest = FALSE;
        #endif
        gFirstCapTDone = TRUE;

        for (cpuId = 0; cpuId < 10; cpuId++)
        {
            if (cpuId != HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())
            {
                while (PLP_GET_STATUS(cpuId) != PLP_CHARGE) __nop();
            }
        }
        #endif
    #endif

    return(cEcNoError);
}
#if (PLP_SERVICE_TEST)
#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
//-----------------------------------------------------------------------------
/**
    Spor_ErasePlpNor

    @param[in]  void
**/
//-----------------------------------------------------------------------------
void Spor_ErasePlpNor(uint8_t shutdownType, InitBootMode_t initMode)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t plpInfoEraseAddr, eraseSDNorSlot, mrkEraseAddr, plpInitEraseAddr;
    Error_t  error   = cEcNoError;
    uint16_t retryCount = 3;
    bool     eraseAll = FALSE;
    // Check PLP Marker Telemetry Buffer
    while (smTeleCtrlBufAddr == NULL){__nop();}

    // Copy PLP Marker to Buffer
    HalSflash_Read(cSfDeviceIndex0, (void*)(smTeleCtrlBufAddr + TELCI_PLP_MARKER_OFFSET), smPlpMrkReadAddr, TELCI_PLP_MARKER_SIZE, SerailFlash_GetDeviceTable());
    Debug_Log(cLogSpor, cLogInfo,("[Tele] Copy PLP Marker Finish\n"));

    // let LUT to do erase, need to do after rebuild end
    Debug_Log(cLogSpor, cLogInfo,("[SPOR] HalSflash_Erase start mode|%d\n", smSrsVucInfo.operationMode));
    if (smSrsVucInfo.operationMode != ADMIN_MODE)
    {
        if ((shutdownType == cPlpShutDownTypeFail) && (initMode != cInitBootFwUpdated)) // very first time
        {
            error |= HalSflash_EraseSector(deviceId, SFH_PLPMRK0_BYTE, SFH_PLPMRK0_COUNT, retryCount, pSfDevices);
            error |= HalSflash_EraseSector(deviceId, SFH_PLPMRK1_BYTE, SFH_PLPMRK1_COUNT, retryCount, pSfDevices);
            error |= HalSflash_EraseSector(deviceId, SFH_PLPMRKA_BYTE, SFH_PLPMRKA_COUNT, retryCount, pSfDevices);
            error |= HalSflash_EraseSector(deviceId, SFH_PLPINFO_BYTE, SFH_PLPINFO_COUNT, retryCount, pSfDevices);
            error |= HalSflash_EraseSector(deviceId, SFH_PLPINIT_BYTE, SFH_PLPINIT_COUNT, retryCount, pSfDevices);
            smSDNorSlot      = 0;
            smSDNorSN        = 0;
            Debug_Log(cLogSpor, cLogInfo,("[SPOR] SPOR Erase All PLP NOR\n"));
            eraseAll = TRUE;
        }
        error |= HalSflash_EraseSector(deviceId, SFH_PLPEXD_BYTE , SFH_PLPEXD_COUNT , retryCount, pSfDevices);
    }
    else
    {
        smPlpMrkWriteAddr = SFH_PLPMRKA_BYTE;
        Debug_Log(cLogSpor, cLogInfo,("[SPOR] AD Mode Erase MRK|%x\n", smPlpMrkWriteAddr));
    }
    // Check plp event
    while (PLP_GET_STATUS(CPU_FUNC_BUFF_MAIN) == PLP_DISCHARGE){__nop();}
    if (eraseAll == FALSE)
    {
        // MARKER
        mrkEraseAddr     = smPlpMrkWriteAddr;
        // PLP INFO
        eraseSDNorSlot   = (smSDNorSlot) ? 0 : 1;
        plpInfoEraseAddr = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * eraseSDNorSlot);
        // PLP INIT
        if (shutdownType == cPlpShutDownTypeSpor)
        {
            plpInitEraseAddr = (smPlpInitRecordNorAddr == SFH_PLPINIT_BYTE) ? (SFH_PLPINIT_BYTE + PLP_HISTORY_SIZE) : SFH_PLPINIT_BYTE;
            ASSERT((smPlpInitRecordNorAddr == SFH_PLPINIT_BYTE) || (smPlpInitRecordNorAddr == (SFH_PLPINIT_BYTE + PLP_HISTORY_SIZE)));
        }
        // Erase
        error |= HalSflash_EraseSector(deviceId, mrkEraseAddr,     SFH_PLPMRK0_COUNT ,      retryCount, pSfDevices);
        error |= HalSflash_EraseSector(deviceId, plpInfoEraseAddr, (SFH_PLPINFO_COUNT / 2), retryCount, pSfDevices);
        if (shutdownType == cPlpShutDownTypeSpor)
        {
            error |= HalSflash_EraseSector(deviceId, plpInitEraseAddr, (SFH_PLPINIT_COUNT / 2), retryCount, pSfDevices);
        }
        smSDNorSlot = eraseSDNorSlot;
    }
    smSDNorEraseDone = TRUE;
}

//-----------------------------------------------------------------------------
/**
    Spor release old plp block

    @param[in]  void
**/
//-----------------------------------------------------------------------------
void Spor_ReleaseOldPlpBlock(InitBootMode_t initMode)
{
    // after finish rebuild, push back to free pool
    if ((initMode != cInitBootFwUpdated))
    {
        ASSERT(MINI_SRU_POOL_CNT(MINIRU_STATE_PLP) != 0);
        ASSERT(MINI_SRU_POOL_CNT(MINIRU_STATE_PLP) <= 2);
        if (MINI_SRU_POOL_CNT(MINIRU_STATE_PLP) > 1) // only release old block
        {
            uint16_t miniSru = MiniRU_PopHead(MINIRU_STATE_PLP);
            MiniRU_PushTail(MINIRU_STATE_FREE, miniSru);
        }
    }
}
#endif
#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)||(_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE)
//-----------------------------------------------------------------------------
/**
    SPOR_OneTimeInit

    @param[in]  void
**/
//-----------------------------------------------------------------------------
void Spor_OneTimeInit(InitBootMode_t initMode)
{
#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
    // wait until Buffer rebuild done
    while(!smBufferRebuildDone){__nop();}

    // Set Bad Block info
    if (smSporBadBlkBmp)
    {
        D_PRINTF("[SPOR] Set Bad Block info %x\n", smSporBadBlkBmp);

        uint32_t sRu, die;
        uint8_t idx;
        sRu = MINIRU_TO_SRU(gPlpStateInfo.miniSru);

        while(smSporBadBlkBmp)
        {
            idx = (__clz(__rbit(smSporBadBlkBmp)));
            die = MINIRU_TO_DIE(gPlpStateInfo.miniSru, idx);
            FTL_SetBadBlock(sRu, die, cReqMediaReadSlc);
            smSporBadBlkBmp &= ~BIT(idx);
            D_PRINTF("[SPOR] Set Bad Block info %x idx|%01x die|%02x sRu%04x\n", smSporBadBlkBmp, idx, die, sRu);
        }
    }

    SYSINFO->d.FtlData.d.SporPbtTag = FALSE;
    MEM_SET(&(SYSINFO->d.MiscData.d.sporPbaInfo[0]), 0xFF, sizeof(PaaL_t) * MAX_PU_STREAM_CNT);
    MEM_SET(&(SYSINFO->d.MiscData.d.hostDataPba[0]), 0xFF, sizeof(U32) * MAX_PU_2WL_CNT);

    if ((initMode != cInitBootFwUpdated))
    {
        MEM_SET(&gPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
    }
    MEM_SET(&gPlpStateInfo, 0xFF, sizeof(PlpStateInfo_t));
    for (uint8_t stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        gPlpStateInfo.areaWriteBuffer[stream].auCnt = 0;
    }
    gPlpStateInfo.areaLBAList.auCnt     = 0;
    for (uint8_t idx = 0; idx < PLP_PLPSI_AREA_CNT; idx++)
    {
        gPlpStateInfo.areaPLPSI[idx].auCnt = 0;
    }
    for(uint8_t stream = 0; stream < (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM); stream++)
    {
        gPlpStateInfo.areaP2LD[stream].auCnt = 0;
        gPlpStateInfo.areaP2LI[stream].auCnt = 0;
        gPlpStateInfo.areaRAID[stream].auCnt = 0;
    }
    for (uint8_t pool = MINIRU_STATE_POR; pool < MINIRU_STATE_MAX; pool++)
    {
        gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt = 0;
    }
    SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.auCnt = 0;
    smLutRebuildDone = TRUE;
    // smBufferRebuildDone = FALSE;
#elif (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE)
    MEM_SET(&gPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
    MEM_SET(&gPlpStateInfo, 0xFF, sizeof(PlpStateInfo_t));
    MEM_CLR((void*)&(smPlpBeCheck[0]), sizeof(uint8_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufFreCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpLutFreCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufParityCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufRRCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    for (uint8_t stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        gPlpStateInfo.areaWriteBuffer[stream].auCnt = 0;
    }
    gPlpStateInfo.areaLBAList.auCnt     = 0;
    for (uint8_t idx = 0; idx < PLP_PLPSI_AREA_CNT; idx++)
    {
        gPlpStateInfo.areaPLPSI[idx].auCnt = 0;
    }
    for(uint8_t stream = 0; stream < (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM); stream++)
    {
        gPlpStateInfo.areaP2LD[stream].auCnt = 0;
        gPlpStateInfo.areaP2LI[stream].auCnt = 0;
        gPlpStateInfo.areaRAID[stream].auCnt = 0;
    }
    for (uint8_t pool = MINIRU_STATE_POR; pool < MINIRU_STATE_MAX; pool++)
    {
        gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt = 0;
    }
    smBufferRebuildDone = TRUE; // Buffer SPOR rebuild and init done
    while(!smLutRebuildDone){__nop();} // wait until LUT rebuild done
#endif
}
#endif
#endif
#if (PLP_CAPACITANCE_FROM_I2C == TRUE)
//-----------------------------------------------------------------------------
/**
    Plp_FillI2cData
**/
//-----------------------------------------------------------------------------
static void Plp_FillI2cData(uint8_t data, uint8_t index)
{
    ASSERT(index < PLP_I2C_MAX_DATA_BYTE);
    gCapacitanceI2cDataWrite[index] = data;
    if (PLP_IC_FW != MPS_MP5515)
    {
        Debug_Log(cLogPlp, cLogDebug, ("[PLP ] Fill data %x to id|%d\n", data, index));
    }
}

//-----------------------------------------------------------------------------
/**
    Plp_I2cDataRead
**/
//-----------------------------------------------------------------------------
static Error_t Plp_I2cDataRead(uint8_t i2cRegister)
{
    Error_t error;

    error = cEcNoError;
    Plp_FillI2cData(i2cRegister, 0);
    gCapacitanceI2cDataRead = 0;

    error |= HalI2c_MasterWrite(cI2cPort0, I2C_PLP_ADDRESS, &gCapacitanceI2cDataWrite[0], 1, true);
    error |= HalI2c_MasterRead (cI2cPort0, I2C_PLP_ADDRESS, (uint8_t *)&gCapacitanceI2cDataRead, sizeof(uint8_t), true);

    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_I2cDataWrite
**/
//-----------------------------------------------------------------------------
static Error_t Plp_I2cDataWrite(uint32_t length)
{
    Error_t error = cEcNoError;
    error = HalI2c_MasterWrite(cI2cPort0, I2C_PLP_ADDRESS, &gCapacitanceI2cDataWrite[0], length, TRUE);
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp check ploss
**/
//-----------------------------------------------------------------------------
bool Plp_Ploss(void)
{
    if(!HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS))
    {
        return (TRUE);
    }
    return (FALSE);
}

#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)||((CHK_FW_TYPE(FW_AGING))&&(_CPU_FUNC_ == PLP_AGING_SERVICE_CORE))
//-----------------------------------------------------------------------------
/**
    Plp_CalculateCapHealth
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t Plp_CalculateCapHealth(uint32_t capacitance)
{
    uint32_t healthPct;
    uint32_t offsetHealPct = (PLP_DISC_HIGH_BDY_CAP *90)/100;

    if (capacitance > gPlpDiscLowBdyCap)
    {
        if (capacitance > offsetHealPct)
        {
            healthPct = 100;
        }
        else
        {
            healthPct = (capacitance - gPlpDiscLowBdyCap) * 100 / (offsetHealPct - gPlpDiscLowBdyCap);
        }
    }
    else
    {
        healthPct = 0;
    }

    return healthPct;
}

//-----------------------------------------------------------------------------
/**
    Plp Vsc command
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint8_t Plp_VscHwCheck(MsgVsc_t* pMsg)
{
    capTResult_t    capTResult  = {0};
    uint16_t        lowCapacity = 0;
    uint16_t        lowDisCTime = (PLP_IC_FW == MPS_MP5515) ? (PLP_DISC_LOW_BDY_MS) : (PLP_DISC_LOW_BDY_MS_5516);
    uint8_t         healthPct   = 0;
    bool            waitDone    = TRUE;

    Plp_ForeceWaitCapTestDone(&capTResult);
    lowCapacity = capTResult.capacitance * 70 / 100;

    if (capTResult.capacitance > gPlpDiscLowBdyCap)
    {
        healthPct = Plp_CalculateCapHealth(capTResult.capacitance);
    }
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%d(mV) DisC|%d(ms)\n", capTResult.backVol1,
                                                     capTResult.backVol2,
                                                     capTResult.disChargeTime));
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C|%duF LC|%duF HLTH|%3d\n", capTResult.capacitance, lowCapacity, healthPct));

    //Update pBuffer
    if ((healthPct) != 0) *((uint8_t*)pMsg->pBuffer) = PLP_HWCHECK_OK;
    else                  *((uint8_t*)pMsg->pBuffer) = PLP_HWCHECK_FAIL;

    *((uint8_t*)pMsg->pBuffer + 1) = ((uint8_t)capTResult.disChargeTime);
    *((uint8_t*)pMsg->pBuffer + 2) = (capTResult.disChargeTime >> 8);
    *((uint8_t*)pMsg->pBuffer + 5) = ((uint8_t)lowDisCTime);
    *((uint8_t*)pMsg->pBuffer + 6) = (lowDisCTime >> 8);
    *((uint8_t*)pMsg->pBuffer + 9) = ((uint8_t)capTResult.capacitance);
    *((uint8_t*)pMsg->pBuffer + 10) = (capTResult.capacitance >> 8);
    *((uint8_t*)pMsg->pBuffer + 11) = ((uint8_t)lowCapacity);
    *((uint8_t*)pMsg->pBuffer + 12) = (lowCapacity >> 8);

    return healthPct;
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cIssueCapTest
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Plp_GetI2cIssueCapTest(void)
{
    Error_t  error = cEcNoError;
    uint16_t disChrgIdx = 0, chrgIdx = 0, disVol1, disVol2;
    uint8_t  index = 0;

    #if ((LOADER == DISABLE) && (!(CHK_FW_TYPE(FW_AGING))))
    smIssueCapTest = TRUE;
    #endif
    if (PLP_IC_FW == SILERGY_SY72025)
    {
        do
        {
            if (gPlpChrgCurr == gPlpChrgCurrArraySilergy[chrgIdx]) break;
        } while(++chrgIdx != PlpChrgCurrSilergy_Cnt);

        do
        {
            if (gPlpDisChrgCurr == gPlpDisChrgCurrArraySilergy[disChrgIdx]) break;
        } while (++disChrgIdx != PlpCapTestCurrSilergy_Cnt);

        ASSERT( ((chrgIdx != PlpChrgCurrSilergy_Cnt) && (disChrgIdx != PlpCapTestCurrSilergy_Cnt)) );

        // Step 0: set Boost Peak Current 300mA to prevent power consume such as erase cmd issuing at the same time
        Plp_FillI2cData(PLP_REGISTER_SILERGY_DC2DC, index++);
        Plp_FillI2cData((ENABLE     * BIT(PLP_SILERGY_DCP_PLP_EN_OFST))     |\
                        (chrgIdx    * BIT(PLP_SILERGY_DCP_BOOST_CURR_OFST)) |\
                        (disChrgIdx * BIT(PLP_SILERGY_DCP_IDIS_CURR_OFST)),  \
                        index++);
        error |= Plp_I2cDataWrite(index);

        // Step 1: Set discharge voltage 1 & 2
        disVol1 = gPlpDisVol1;
        disVol2 = gPlpDisVol2;

        if ( ((PLP_SILERGY_SET_VDIS_STEP(disVol1) < PLP_SILERGY_VDIS_MIN)  ||
              (PLP_SILERGY_SET_VDIS_STEP(disVol1) > PLP_SILERGY_VDIS_MAX)) ||
             ((PLP_SILERGY_SET_VDIS_STEP(disVol2) < PLP_SILERGY_VDIS_MIN)  ||
              (PLP_SILERGY_SET_VDIS_STEP(disVol2) > PLP_SILERGY_VDIS_MAX)) )
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] Dis Vol step Over Max|%d Min|%d Vdis1|%d Vdis2|%d\n",
                                            PLP_SILERGY_SET_VDIS_STEP(PLP_SILERGY_VDIS_MAX),        \
                                            PLP_SILERGY_SET_VDIS_STEP(PLP_SILERGY_VDIS_MIN),        \
                                            PLP_SILERGY_SET_VDIS_STEP(disVol1),                     \
                                            PLP_SILERGY_SET_VDIS_STEP(disVol2)));
            ASSERT(0);
        }

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_VDIS1, index++);
        Plp_FillI2cData((PLP_SILERGY_SET_VDIS_STEP(disVol1) * BIT(PLP_SILERGY_VDIS1_VDIS_OFST)), index++);
        error |= Plp_I2cDataWrite(index);

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_VDIS2, index++);
        Plp_FillI2cData((PLP_SILERGY_SET_VDIS_STEP(disVol2) * BIT(PLP_SILERGY_VDIS2_VDIS_OFST)), index++);
        error |= Plp_I2cDataWrite(index);

        // Step 2: set Capacitance Measurement Disable
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_SWITCH_FREQ, index++);
        Plp_FillI2cData((PlpSfFreqSilergy_1      * BIT(PLP_SILERGY_SF_FREQ_OFST))           |\
                        (PlpSfEsrThresSilergy_0  * BIT(PLP_SILERGY_SF_ESR_DET_THRE_OFST))   |\
                        (0                       * BIT(PLP_SILERGY_SF_MODE_OFST))           |\
                        (DISABLE                 * BIT(PLP_SILERGY_SF_CAP_TEST_EN_OFST))    |\
                        (0                       * BIT(PLP_SILERGY_SF_REVRSE_BLK_EN_OFST))  |\
                        (0                       * BIT(PLP_SILERGY_SF_CAP_PRE_CHR_EN_OFST)) ,\
                         index++);
        error |= Plp_I2cDataWrite(index);

        // Step 3: set Capacitance Measurement Enable
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_SWITCH_FREQ, index++);
        Plp_FillI2cData((PlpSfFreqSilergy_1      * BIT(PLP_SILERGY_SF_FREQ_OFST))           |\
                        (PlpSfEsrThresSilergy_0  * BIT(PLP_SILERGY_SF_ESR_DET_THRE_OFST))   |\
                        (0                       * BIT(PLP_SILERGY_SF_MODE_OFST))           |\
                        (ENABLE                  * BIT(PLP_SILERGY_SF_CAP_TEST_EN_OFST))    |\
                        (0                       * BIT(PLP_SILERGY_SF_REVRSE_BLK_EN_OFST))  |\
                        (0                       * BIT(PLP_SILERGY_SF_CAP_PRE_CHR_EN_OFST)) ,\
                         index++);
        error |= Plp_I2cDataWrite(index);
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        // Step 1: reset IRQ1 status
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1, index++);
        Plp_FillI2cData((PLP_MP5515_CAP_TEST_DONE | PLP_MP5515_ADC_DONE | PLP_MP5515_PGS_NOT_OK), index++);
        error |= Plp_I2cDataWrite(index);
        // Step 2: set IRQ1 mask
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1_MASK, index++);
        Plp_FillI2cData((PLP_MP5515_IRQ1_MASK_CONTROL | PLP_MP5515_PGS_NOT_OK_MASK), index++);
        error |= Plp_I2cDataWrite(index);
        // Step 3: issue CapTest
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_SYSCTRL1, index++);
        Plp_FillI2cData((PLP_MP5515_START_CAP | PLP_MP5515_ENCH), index++);
        error |= Plp_I2cDataWrite(index);
    }
    else if (PLP_IC_FW == MPS_MP5516)
    {
        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_MTP);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] MTP|%x\n", gCapacitanceI2cDataRead));

        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n", gCapacitanceI2cDataRead));

        index = 0;
        if (gCapacitanceI2cDataRead & (1 * BIT(PLP_MP5516_STATUS_CAPTEST_ERR_OFST)))
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Clear cap test error status\n"));
            Plp_FillI2cData(PLP_REGISTER_MP5516_STATUS, index++);
            Plp_FillI2cData(gCapacitanceI2cDataRead, index++);
        }

        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n", gCapacitanceI2cDataRead));

        //step 0: you can set discharge current, or use default value (20mA)
        index = 0;
        do
        {
            if (gPlpChrgCurr == gPlpChrgCurrArray5516[chrgIdx]) break;
        } while(++chrgIdx != PlpChrgCurr5516_Cnt);

        do
        {
            if (gPlpDisChrgCurr == gPlpDisChrgCurrArray5516[disChrgIdx]) break;
        } while (++disChrgIdx != PlpCapTestCurr5516_Cnt);

        ASSERT( ((chrgIdx != PlpChrgCurr5516_Cnt) && (disChrgIdx != PlpCapTestCurr5516_Cnt)) );

        Plp_FillI2cData(PLP_REGISTER_MP5516_PLP, index++);
        Plp_FillI2cData(((ENABLE     * BIT(PLP_MP5516_PLP_ENCH))              | \
                         (chrgIdx    * BIT(PLP_MP5516_PLP_ICHARGE_OFST))      | \
                         (disChrgIdx * BIT(PLP_MP5516_PLP_IDIS_CAP_TEST_OFST))),\
                          index++);
        error |= Plp_I2cDataWrite(index);

        #if 1 // Write Single Register
        // Step 1: Set Vstrg1 & Vstrg2
        disVol1 = gPlpDisVol1;
        disVol2 = gPlpDisVol2;

        if ( ((PLP_MP5516_SET_VSTRG_STEP(disVol1) < PLP_MP5516_MIN_STRG_VOLTAGE_STEP)  ||
              (PLP_MP5516_SET_VSTRG_STEP(disVol1) > PLP_MP5516_MAX_STRG_VOLTAGE_STEP)) ||
             ((PLP_MP5516_SET_VSTRG_STEP(disVol2) < PLP_MP5516_MIN_STRG_VOLTAGE_STEP)  ||
              (PLP_MP5516_SET_VSTRG_STEP(disVol2) > PLP_MP5516_MAX_STRG_VOLTAGE_STEP)) )
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] Vstrg Over Step Max|%d Min|%d Vstrg1|%d Vstrg2|%d\n",
                      PLP_MP5516_MAX_STRG_VOLTAGE_STEP, PLP_MP5516_MIN_STRG_VOLTAGE_STEP,
                      PLP_MP5516_SET_VSTRG_STEP(disVol1), PLP_MP5516_SET_VSTRG_STEP(disVol2)));

            ASSERT(0);
        }

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_VSTRG1, index++);
        Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(disVol1) * BIT(PLP_MP5516_VSTRG1_VSTRG_OFST)), index++);
        error |= Plp_I2cDataWrite(index);

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_VSTRG2, index++);
        Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(disVol2) * BIT(PLP_MP5516_VSTRG2_VSTRG_OFST)), index++);
        error |= Plp_I2cDataWrite(index);

        // Step 2: issue CapTest
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STRG, index++);
        Plp_FillI2cData(((PlpStrgFsw5516_2   * BIT(PLP_MP5516_STRG_FSW_OFST))       | \
                         (PlpStrgEsrTh5516_1 * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    | \
                         (DISABLE            * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    | \
                         (0                  * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))),  \
                          index++);
        error |= Plp_I2cDataWrite(index);

        #else //Need to check : Write Multiple Register

        // Step 1: Set Vstrg1 & Vstrg2
        disVol1 = gPlpDisVol1;
        disVol2 = gPlpDisVol2;

        if ( ((PLP_MP5516_SET_VSTRG_STEP(disVol1) < PLP_MP5516_MIN_STRG_VOLTAGE_STEP)  ||
              (PLP_MP5516_SET_VSTRG_STEP(disVol1) > PLP_MP5516_MAX_STRG_VOLTAGE_STEP)) ||
             ((PLP_MP5516_SET_VSTRG_STEP(disVol2) < PLP_MP5516_MIN_STRG_VOLTAGE_STEP)  ||
              (PLP_MP5516_SET_VSTRG_STEP(disVol2) > PLP_MP5516_MAX_STRG_VOLTAGE_STEP)) )
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] Vstrg Over Step Max|%d Min|%d Vstrg1|%d Vstrg2|%d\n",
                      PLP_MP5516_MAX_STRG_VOLTAGE_STEP, PLP_MP5516_MIN_STRG_VOLTAGE_STEP,
                      PLP_MP5516_SET_VSTRG_STEP(disVol1), PLP_MP5516_SET_VSTRG_STEP(disVol2)));

            ASSERT(0);
        }

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_VSTRG1, index++);
        Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(disVol1) * BIT(PLP_MP5516_VSTRG1_VSTRG_OFST)), index++);
        Plp_FillI2cData((PLP_MP5516_SET_VSTRG_STEP(disVol2) * BIT(PLP_MP5516_VSTRG2_VSTRG_OFST)), index++);

        // Step 2: issue CapTest
        Plp_FillI2cData(((PlpStrgFsw1   * BIT(PLP_MP5516_STRG_FSW_OFST))       | \
                         (PlpStrgEsrTh0 * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    | \
                         (DISABLE       * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    | \
                         (0             * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))),  \
                          index++);

        error |= Plp_I2cDataWrite(index);
        #endif

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STRG, index++);
        Plp_FillI2cData(((PlpStrgFsw5516_2   * BIT(PLP_MP5516_STRG_FSW_OFST))       | \
                         (PlpStrgEsrTh5516_1 * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    | \
                         (ENABLE             * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    | \
                         (0                  * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))),  \
                          index++);
        error |= Plp_I2cDataWrite(index);
    }

    gPlpTickCapTest = HalTimer_ReadGlobalTimerTick();

    return error;
}

Error_t Plp_DeviceSelfTest()
{
    capTResult_t capTResult={0};
    Error_t error = cEcNoError;
    Plp_ForeceWaitCapTestDone(&capTResult);
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%d(mV) DisC|%d(ms), Cap = %d(uF)\n",
                                                    capTResult.backVol1,
                                                    capTResult.backVol2,
                                                    capTResult.disChargeTime,
                                                    capTResult.capacitance));

    if (capTResult.capacitance < PLP_DISC_LOW_BDY_CAP)
    {
        error = cEcError;
    }
    #if (LOADER == DISABLE)
    else
    {
        smPlpCapWarning = FALSE;
    }
    #endif
    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cWaitDoneCapTest
**/
//-----------------------------------------------------------------------------
static bool Plp_GetI2cWaitDoneCapTest(void)
{
    if (PLP_IC_FW != MPS_MP5515) //Need to check
    {
        uint32_t delay = HalTimer_GetElapsedTimeMsec(gPlpTickCapTest);

        if (delay < 800)
        {
            HalTimer_DelayMsec(800 - delay);
        }

        //while ((HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS)) == PLP_DISCHARGE)
        while (HalTimer_GetElapsedTimeMsec(gPlpTickCapTest) < PLP_DISCHARGE_TIMEOUT_MS)
        {
            HalTimer_DelayMsec(100);
        }
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        while (Plp_GetI2cCheckCapTest() == FALSE)
        {
            HalTimer_DelayMsec(100);
        }
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cCheckCapTest
**/
//-----------------------------------------------------------------------------
static uint32_t Plp_GetI2cCheckCapTest(void)
{
    if (PLP_IC_FW == MPS_MP5515)
    {
        Plp_I2cDataRead(PLP_REGISTER_MP5515_IRQ1);

        if (gCapacitanceI2cDataRead & PLP_MP5515_CAP_TEST_DONE) return TRUE;
        else                                                    return FALSE;
    }
    else return 0;
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cDoneCapTest
**/
//-----------------------------------------------------------------------------
capTResult_t Plp_GetI2cDoneCapTest(void)
{
    Error_t      error = cEcNoError;
    capTResult_t capTResult = {0};
    uint16_t     capacitance    = 0;
    uint16_t     capTestTime    = 0;
    uint8_t      capTestTimerH  = 0, capTestTimerL  = 0;
    uint8_t      index = 0, retryCnt = 3;
    if (PLP_IC_FW == SILERGY_SY72025)
    {
        // Step 1: get tDisCharge byte
        do
        {
            error = cEcNoError;
            error |= Plp_I2cDataRead(PLP_REGISTER_SILERGY_TDIS_H);
            capTestTimerH = gCapacitanceI2cDataRead;
            error |= Plp_I2cDataRead(PLP_REGISTER_SILERGY_TDIS_L);
            capTestTimerL = gCapacitanceI2cDataRead;
            if (error) Debug_Log(cLogPlp, cLogInfo, ("[PLP ] I2C error|%x\n", error));
        } while (error && retryCnt--);

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TimeH|%d TimeL|%d error|%x\n", capTestTimerH, capTestTimerL, error));
        // Step 2: SYT664 Capacitance Formula
        capTestTime = (PLP_SILERGY_GET_TIMERH(capTestTimerH) + PLP_SILERGY_GET_TIMERL(capTestTimerL))/1000; // us -> ms
        capacitance = PLP_SILERGY_CAP_TEST_CAL(gPlpDisChrgCurr, capTestTime, gPlpDisVol1, gPlpDisVol2);

        capTResult.backVol1      = gPlpDisVol1;
        capTResult.backVol2      = gPlpDisVol2;
        capTResult.disChargeTime = capTestTime;
        capTResult.capacitance   = capacitance;

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%dmV DisC|%dms LB|%duF\n", capTResult.backVol1,
        //                                                     capTResult.backVol2,
        //                                                     capTestTimer,
        //                                                     gPlpDiscLowBdyCap));
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        uint16_t backupVoltage1 = 0, backupVoltage2 = 0;

        // Step 1: Get Cap Test Timer
        Plp_I2cDataRead(PLP_REGISTER_MP5515_CAP_TIMEH);
        capTestTime    |= (gCapacitanceI2cDataRead << 8);
        Plp_I2cDataRead(PLP_REGISTER_MP5515_CAP_TIMEL);
        capTestTime    |=  gCapacitanceI2cDataRead;

        // Step 2: Get Backup Voltage Data 1
        Plp_I2cDataRead(PLP_REGISTER_MP5515_BU1_VOLH);
        backupVoltage1 |= (gCapacitanceI2cDataRead << 2);
        Plp_I2cDataRead(PLP_REGISTER_MP5515_BU1_VOLL);
        backupVoltage1 |=  gCapacitanceI2cDataRead;

        // Step 3: Get Backup Voltage Data 2
        Plp_I2cDataRead(PLP_REGISTER_MP5515_BU2_VOLH);
        backupVoltage2 |= (gCapacitanceI2cDataRead << 2);
        Plp_I2cDataRead(PLP_REGISTER_MP5515_BU2_VOLL);
        backupVoltage2 |=  gCapacitanceI2cDataRead;

        // Step 4: reset IRQ1 status
        while (Plp_SetI2cIrqStatus())
        {
            if (HalTimer_GetElapsedTimeMsec(gPlpTickCapTest) >= PLP_DISCHARGE_TIMEOUT_MS_5515) return(capTResult);
        }

         // Step 5: set IRQ1 mask
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1_MASK, index++);
        Plp_FillI2cData(PLP_MP5515_IRQ1_MASK_CONTROL, index++);
        Plp_I2cDataWrite(index);

        // Step 6: MP5515 Capacitance Formula
        capacitance       = PLP_MP5515_CAP_TEST_CAL(capTestTime, PLP_MP5515_CAP_TEST_CAL_PARAM(backupVoltage1,backupVoltage2)) - PLP_MP5515_CAP_TEST_TOL;
        gPlpDiscLowBdyCap = ((PLP_DISC_LOW_BDY_ENERGY * 2 * 1000) /
                             (PLP_MP5515_BU_VOLTAGE_CAL((double)backupVoltage1) * PLP_MP5515_BU_VOLTAGE_CAL((double)backupVoltage1))) +
                             PLP_MP5515_CAP_TEST_LOW_BDY_TOL; // C = 2w/V^2 - tol
        gPlpTickCapTest   = DWORD_MASK;

        capTResult.backVol1      = PLP_MP5515_BU_VOLTAGE_CAL(backupVoltage2 * 1000);
        capTResult.backVol2      = PLP_MP5515_BU_VOLTAGE_CAL(backupVoltage1 * 1000);
        capTResult.disChargeTime = capTestTime;
        capTResult.capacitance   = capacitance;

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%dmV DisC|%dms LB|%duF\n", capTResult.backVol1,
        //                                                     capTResult.backVol2,
        //                                                     capTestTimer,
        //                                                     gPlpDiscLowBdyCap));
    }
    else if (PLP_IC_FW == MPS_MP5516)
    {
        error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status|%x\n", gCapacitanceI2cDataRead));

        // Step 1: Get Cap Test Timer
        do
        {
            error = cEcNoError;
            error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_TIMER1);
            capTestTimerH   = gCapacitanceI2cDataRead;
            error |= Plp_I2cDataRead(PLP_REGISTER_MP5516_TIMER2);
            capTestTimerL   = gCapacitanceI2cDataRead;
            if (error) Debug_Log(cLogPlp, cLogInfo, ("[PLP ] I2C error|%x\n", error));
        } while (error && retryCnt--);

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TimeH|%d TimeL|%d error|%x\n", capTestTimerH, capTestTimerL, error));

        capTestTime     = PLP_MP5516_CAL_DIS_TIME(capTestTimerH,capTestTimerL); //mS

        // Step 2: MP5516 Capacitance Formula
        capacitance     = PLP_MP5516_CAP_TEST_CAL(gPlpDisChrgCurr, capTestTime, gPlpDisVol1, gPlpDisVol2);

        capTResult.backVol1      = gPlpDisVol1;
        capTResult.backVol2      = gPlpDisVol2;
        capTResult.disChargeTime = capTestTime;
        capTResult.capacitance   = capacitance;

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%dmV DisC|%dms LB|%duF\n", capTResult.backVol1,
        //                                                     capTResult.backVol2,
        //                                                     capTestTimer,
        //                                                     gPlpDiscLowBdyCap));

        // Step 3: MP5516 Reset CAP_EN
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5516_STRG, index++);
        Plp_FillI2cData(((PlpStrgFsw5516_2   * BIT(PLP_MP5516_STRG_FSW_OFST))       | \
                         (PlpStrgEsrTh5516_1 * BIT(PLP_MP5516_STRG_ESR_TH_OFST))    | \
                         (DISABLE            * BIT(PLP_MP5516_STRG_CAP_EN_OFST))    | \
                         (0                  * BIT(PLP_MP5516_STRG_PGS_MODE_OFST))),  \
                          index++);
        error |= Plp_I2cDataWrite(index);

    }
    Debug_Log(cLogPlp, cLogInfo, ("[PLP] ori capacitance %d \n", capTResult.capacitance));
    capTResult.capacitance = (capTResult.capacitance *90)/100;
    Debug_Log(cLogPlp, cLogInfo, ("[PLP] offset capacitance %d \n", capTResult.capacitance)); // Alan

    #if ((LOADER == DISABLE) && (!(CHK_FW_TYPE(FW_AGING))))
    if (smIssueCapTest) smIssueCapTest = FALSE;
    #endif
    return (capTResult);
}

#if CO_SUPPORT_DEVICE_SELF_TEST
uint32_t Plp_DSTGetCap()
{
#if (_PLP_ != PLP_NONE)
    return Plp_GetI2cCapacitanceVoltage(TRUE, TRUE);
#endif
}
#endif

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cCapacitanceVoltage
**/
//-----------------------------------------------------------------------------
static uint32_t Plp_GetI2cCapacitanceVoltage(bool boost, bool dump)
{
    Error_t  error = cEcNoError;
    uint32_t backupVoltage = 0;
    uint8_t  index = 0;

    if (PLP_IC_FW == SILERGY_SY72025)
    {
        uint8_t  volStep = 0;

        error |= Plp_I2cDataRead(PLP_REGISTER_SILERGY_STR);

        if (error != cEcNoError)
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] Read Voltage from I2C error\n"));
            return DWORD_MASK;
        }

        volStep         = gCapacitanceI2cDataRead;
        backupVoltage   = PLP_SILERGY_GET_STR_VOL(volStep);

        if (backupVoltage > PLP_SILERGY_STR_VOL_MAX) backupVoltage = PLP_SILERGY_STR_VOL_MAX;
        if (dump == TRUE) Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Current Back Voltage = %d(mV)\n", backupVoltage));

        return backupVoltage;
    }
    else if (PLP_IC_FW == MPS_MP5515)
    {
        // reset IRQ1 status
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1, index++);
        Plp_FillI2cData((PLP_MP5515_CAP_TEST_DONE | PLP_MP5515_ADC_DONE | PLP_MP5515_PGS_NOT_OK), index++);
        error |= Plp_I2cDataWrite(index);

        // set IRQ1 mask
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_IRQ1_MASK, index++);
        Plp_FillI2cData(PLP_MP5515_PGS_NOT_OK_MASK, index++);
        error |= Plp_I2cDataWrite(index);

        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_ADC_SEL, index++);
        Plp_FillI2cData(PLP_MP5515_ADC_VBACKUP, index++);
        error |= Plp_I2cDataWrite(index);

        //Plp_I2cDataWrite(PLP_REGISTER_MP5515_SYSCTRL1, (PLP_MP5515_START_ADC | PLP_MP5515_ENCH));
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_SYSCTRL1, index++);
        Plp_FillI2cData((PLP_MP5515_START_ADC | ((boost == TRUE)? PLP_MP5515_ENCH : 0)), index++);
        error |= Plp_I2cDataWrite(index);

        do
        {
            if (Plp_I2cDataRead(PLP_REGISTER_MP5515_IRQ1) != cEcNoError) return DWORD_MASK;
        } while((gCapacitanceI2cDataRead & PLP_MP5515_ADC_DONE) == 0);

        error |= Plp_I2cDataRead(PLP_REGISTER_MP5515_BU1_VOLH);
        backupVoltage |= (gCapacitanceI2cDataRead << 2);
        error |= Plp_I2cDataRead(PLP_REGISTER_MP5515_BU1_VOLL);
        backupVoltage |=  gCapacitanceI2cDataRead;

        if (error != cEcNoError)
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] Read Voltage from I2C error\n"));
            return DWORD_MASK;
        }

        if (dump == TRUE) Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Current Back Voltage = %d(mV)\n", PLP_MP5515_BU_VOLTAGE_CAL(backupVoltage * 1000)));

        return PLP_MP5515_BU_VOLTAGE_CAL(backupVoltage * 1000);
    }
    else
    {
        return DWORD_MASK;
    }
}

//-----------------------------------------------------------------------------
/**
    Plp_GetI2cDetectDischargeDelay
**/
//-----------------------------------------------------------------------------
static void Plp_GetI2cDetectDischargeDelay(void)
{
    #if 0//Need to check this function is necessary or not(PLP_IC == SILERGY_SY72025)
    uint32_t max = 0;
    uint16_t idx, delay;

    MEM_CLR(gPlpExp, sizeof(uint32_t) * PLP_DETECT_SIZE);

    Plp_GetI2cIssueCapTest();
    gPlpDelayDisC = 1;
    for (idx = 0; idx < PLP_DETECT_SIZE; idx++)
    {
        HalTimer_DelayMsec(100);
        gPlpExp[idx] = Plp_GetI2cDoneCapTest();
        max = MAX(max, gPlpExp[idx]);
    }

    for (idx = 0; idx < PLP_DETECT_SIZE; idx++)
    {
        if (gPlpExp[idx] >= max) break;
    }

    smHwInfoDdr->d.plpVth.vthH  = PLP_DISC_VOLTAGE_THRE_HIGH;
    smHwInfoDdr->d.plpVth.vthL  = PLP_DISC_VOLTAGE_THRE_LOW;
    smHwInfoDdr->d.plpVth.delay = (idx + 2) * 100;
    HwInfo_Synchorize();

    gPlpDelayDisC = smHwInfoDdr->d.plpVth.delay;
    #endif
}

//-----------------------------------------------------------------------------
/**
    Plp_SetI2cOVP
**/
//-----------------------------------------------------------------------------
Error_t Plp_SetI2cOVP(uint16_t testVol)
{
    Error_t error = cEcNoError;

    if (PLP_IC_FW == SILERGY_SY72025)
    {
        uint8_t index = 0;

        ASSERT( (testVol >= PLP_SILERGY_STR_OVP_VOL_MIN) && (testVol <= PLP_SILERGY_STR_OVP_VOL_MAX) );
        Plp_FillI2cData(PLP_REGISTER_SILERGY_OVP, index++);
        Plp_FillI2cData((PLP_SILERGY_SET_STR_OVP_VOL_STEP(testVol) * BIT(PLP_SILERGY_STR_OVP_VOL_OFST)), index++);
        error |= Plp_I2cDataWrite(index);
    }

    return error;
}


//-----------------------------------------------------------------------------
/**
    Plp force captest
**/
//-----------------------------------------------------------------------------
void Plp_ForeceWaitCapTestDone(capTResult_t* capTResult)
{
    tMF_RES_PLP_Hdr plpTelemetry = {0};
    TimerTick_t     testTime;
    uint32_t        specVol;

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Start plp cap test\n"));

    specVol = Plp_GetI2cCapacitanceVoltage(TRUE, FALSE);

    if (PLP_IC_FW != MPS_MP5516)
    {
        if (specVol == DWORD_MASK)
        {
            plpTelemetry.status                = cMFCmd_PlpFailCircuit;
            plpTelemetry.capTResult.returnCode = PmicCallFailI2C;
            return;
        }
        else if (specVol < PLP_VOLTAGE_THRE_5515) // workaround, need to check accurate voltage
        {
            plpTelemetry.status                = cMFCmd_PlpFailCompleteCorrectly;
            plpTelemetry.capTResult.returnCode = PmicCallFailInitialCharge;
            return;
        }
    }

    testTime = HalTimer_ReadGlobalTimerTick();
    if (Plp_GetI2cIssueCapTest() != cEcNoError)
    {
        Debug_Log(cLogPlp, cLogError, ("[PLP ] I2C Write Error\n"));
        plpTelemetry.status                = cMFCmd_PlpFailCircuit;
        plpTelemetry.capTResult.returnCode = PmicCallFailI2C;
        return;
    }

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Wait Cap test done\n"));
    if (Plp_GetI2cWaitDoneCapTest() == TRUE)
    {
        if (PLP_IC_FW != MPS_MP5515)
        {
            if (specVol != DWORD_MASK) Plp_WaitBoost(specVol * 995 / 1000);
        }
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Cap test done\n"));
        *capTResult = Plp_GetI2cDoneCapTest();
        plpTelemetry.capTResult.capacitance    = capTResult->capacitance;
        plpTelemetry.capTResult.disChargeTime  = capTResult->disChargeTime * 1000; //uS
        plpTelemetry.capTResult.startVol       = capTResult->backVol1;
        plpTelemetry.capTResult.testVol        = capTResult->backVol2;
        if (plpTelemetry.capTResult.capacitance  == 0)
        {
            plpTelemetry.capTResult.returnCode = PmicCallFailCapacitance;
            return;
        }
    }
    else
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] CAP test Timeout\n"));
        plpTelemetry.status                = cMFCmd_PlpFailCircuit;
        plpTelemetry.capTResult.returnCode = PmicCallFailI2C;
        return;
    }
    if (PLP_IC_FW == MPS_MP5515)
    {
        if (specVol != DWORD_MASK)
        {
            if (Plp_WaitBoost(specVol * 995 / 1000) == FALSE)
            {
                plpTelemetry.capTResult.returnCode = PmicCallFailVoltageBoost;
            }
        }
    }
    plpTelemetry.capTResult.totalTestTime  = HalTimer_GetElapsedTimeMsec(testTime);
    plpTelemetry.capTResult.chargeTime     = plpTelemetry.capTResult.totalTestTime -  \
                                                          plpTelemetry.capTResult.disChargeTime/1000;

    if (PLP_IC_FW == MPS_MP5515)
    {
        plpTelemetry.capTResult.chargeCurr     =                                           \
        PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(plpTelemetry.capTResult.startVol,  \
        plpTelemetry.capTResult.testVol), plpTelemetry.capTResult.capacitance,            \
        (plpTelemetry.capTResult.chargeTime)); //mA

        plpTelemetry.capTResult.dischargeCurr  =                                           \
        PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(plpTelemetry.capTResult.startVol,  \
        plpTelemetry.capTResult.testVol) * 1000, plpTelemetry.capTResult.capacitance,     \
        (plpTelemetry.capTResult.disChargeTime/1000));   //uA
    }
    else
    {
        plpTelemetry.capTResult.chargeCurr     = gPlpChrgCurr;     //mA
        plpTelemetry.capTResult.dischargeCurr  = gPlpDisChrgCurr;  //uA
    }
    #if (PLP_TRACELOG)
    Plp_TraceLogRecordPlpInit(capTResult);
    #endif
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Force cap test done, time|%d(ms)\n", (uint32_t)HalTimer_GetElapsedTimeMsec(testTime)));
}

//-----------------------------------------------------------------------------
/**
    Plp wait Vstrg to specify voltage, Unit(mV)
**/
//-----------------------------------------------------------------------------
static bool Plp_WaitBoost(uint32_t specVol)
{
    if (PLP_IC_FW != MPS_MP5516)
    {
        uint32_t currVol = 0, cnt = 0, retry = 3, timeOut;

        if (PLP_IC_FW == MPS_MP5515)
        {
            timeOut = PLP_MP5515_BOOST_TIMEOUT;
        }
        else
        {
            timeOut = PLP_SILERGY_BOOST_TIMEOUT;
        }

        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Wait Back Voltage over %d(mV)...\n", specVol));
        do
        {
            currVol = Plp_GetI2cCapacitanceVoltage(TRUE, FALSE);
            HalCpu_DelayUsec(50);
            cnt += 50;
            if (cnt > timeOut || currVol == DWORD_MASK)
            {
                if(retry--)
                {
                    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Retry...\n"));
                    currVol = 0;
                }
                else{break;}
            }
        } while (currVol < specVol);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Current Back Voltage = %d(mV)\n", currVol));
        return ( (currVol == DWORD_MASK || cnt > timeOut)? FALSE : TRUE );
    }
    else
    {return (TRUE);}
}

//-----------------------------------------------------------------------------
/**
    Plp boot do cap test
**/
//-----------------------------------------------------------------------------
static void Plp_BootCapTest(void)
{
#if (CHK_FW_TYPE(FW_MAF))
    plpMfgTest plpMfg     = {0};
    tMF_CMD_PLP_Hdr cmd   = {0};

    MEM_CLR(&gFirstCapRes, sizeof(tMF_RES_PLP_Hdr));

    plpMfg.operate = plpMfg.destStep = PlpCapTest;
    cmd.cmd        = 0x5;
    plpMfg.pCmd    = &cmd;
    plpMfg.pRes    = &gFirstCapRes;

    Plp_MfgTestDump(&plpMfg);
    Plp_MfgTest(&plpMfg);
    plpMfg.testDone = TRUE;
    Plp_MfgTestDump(&plpMfg);

    gFirstCapTDone = TRUE;
#else
    Plp_GetI2cIssueCapTest();
#endif
}

//-----------------------------------------------------------------------------
/**
    Plp Leakage Current Test

    @param[in]  numRCnt         Number of voltage readings to be performed,
                                during the leakage discharge phase.
                                Minimum value: 2. Maximum value: 20.

                                If this parameter is 0,
                                the F/W will use a default value of 20

    @param[in]  readInterVal    The time interval between voltage readings
                                (in hundredths of a seconds).

                                If this parameter is 0,
                                the F/W will use a default value of 100 (=1.05s).

    @param[in]  pLeakCurr       leak current value pointer

    @param[in]  pEsrValue       ESR value pointer

    @param[in]  cap             Cap test result

    @param[in]  result          Read Voltage test result

    @return     Leakage current
**/
//-----------------------------------------------------------------------------
Error_t Plp_leakCurrTest(uint8_t numRCnt, uint16_t readInterVal, uint32_t* pLeakCurr, uint32_t* pEsrValue, uint32_t cap, VoltageReadResult_t* result)
{
    Error_t  error = cEcNoError;
    uint16_t testInt, firstVol, lastVol;
    uint8_t  testCnt, cnt, index = 0;

    if ( (numRCnt < 2 || numRCnt > 20) && numRCnt != 0 ) return cEcError;

    testCnt  = (numRCnt       == 0)?    (PLP_LEAKAGE_TEST_DEFAULT_READ_COUNT) : \
                                        (numRCnt);

    testInt  = (readInterVal  == 0)?    (PLP_LEAKAGE_TEST_COUNT/PLP_LEAKAGE_TEST_COUNT_PER_SEC) : \
                                        (readInterVal/PLP_LEAKAGE_TEST_COUNT_PER_SEC);

    if(testInt == 0) return cEcError;

    if (PLP_IC_FW == SILERGY_SY72025) //Need to check flow
    {
        uint8_t  chrgIdx = 0, disChrgIdx = 0;

        //Step.1 Switch off the capacitor charging current
        do
        {
            if (gPlpChrgCurr == gPlpChrgCurrArraySilergy[chrgIdx]) break;
        } while(++chrgIdx != PlpChrgCurrSilergy_Cnt);

        do
        {
            if (gPlpDisChrgCurr == gPlpDisChrgCurrArraySilergy[disChrgIdx]) break;
        } while (++disChrgIdx != PlpCapTestCurrSilergy_Cnt);

        Plp_FillI2cData(PLP_REGISTER_SILERGY_DC2DC, index++);
        Plp_FillI2cData(((DISABLE    * BIT(PLP_SILERGY_DCP_PLP_EN_OFST))       |\
                        (chrgIdx    * BIT(PLP_SILERGY_DCP_BOOST_CURR_OFST))   |\
                        (disChrgIdx * BIT(PLP_SILERGY_DCP_IDIS_CURR_OFST))),
                        index++);
        error |= Plp_I2cDataWrite(index);

        //Step.2 Periodically measure the capacitor voltage as the stored charge decays due to leakage current
        for (cnt = 0; cnt < testCnt; cnt++)
        {
            if (cnt == 0)   //First Voltage
            {
                firstVol = result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }
            else if (cnt == testCnt - 1)    //Last Voltage
            {
                lastVol  = result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }
            else
            {
                result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }

            if (result[cnt].capacitorVoltage == DWORD_MASK)  //I2C operate error
            {
                return cEcError;
            }
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Leakage Current Test Loop:%2d Vol:%d(mv)\n", (cnt+1), result[cnt].capacitorVoltage));
            HalTimer_DelayMsec(testInt*1000);
            result[cnt].disChargeElapseTime += (testInt*(cnt+1));
        }

        // (total voltage drop during the test) x (Capacitance) / (test time)
        *pLeakCurr = PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(firstVol, lastVol), cap, (testCnt * testInt)) *\
                    1000;  //nA

        // (average voltage during the test) / (Leakage current)
        *pEsrValue = PLP_CAL_RESISTANCE(PLP_LEAKAGE_TEST_AVG_VOL(firstVol, lastVol) * 1000, (*pLeakCurr/1000));

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] LeakCurr Test Done, Leak Current|%d(nA), Leak Resistance|%d(ohms)\n", *pLeakCurr, *pEsrValue);

        //Step.3 Turn on the capacitor charging current
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_SILERGY_DC2DC, index++);
        Plp_FillI2cData(((ENABLE     * BIT(PLP_SILERGY_DCP_PLP_EN_OFST))       |\
                        (chrgIdx    * BIT(PLP_SILERGY_DCP_BOOST_CURR_OFST))   |\
                        (disChrgIdx * BIT(PLP_SILERGY_DCP_IDIS_CURR_OFST))),
                        index++);
        error |= Plp_I2cDataWrite(index);
    }

    else if (PLP_IC_FW == MPS_MP5515)
    {
        //Step.1 Switch off the capacitor charging current
        Plp_FillI2cData(PLP_REGISTER_MP5515_SYSCTRL1, index++);
        Plp_FillI2cData(0, index++);
        error |= Plp_I2cDataWrite(index);

        //Step.2 Periodically measure the capacitor voltage as the stored charge decays due to leakage current
        for (cnt = 0; cnt < testCnt; cnt++)
        {
            if (cnt == 0)   //First Voltage
            {
                firstVol = result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }
            else if (cnt == testCnt - 1)    //Last Voltage
            {
                lastVol  = result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }
            else
            {
                result[cnt].capacitorVoltage = Plp_GetI2cCapacitanceVoltage(FALSE, FALSE);
            }

            if (result[cnt].capacitorVoltage == DWORD_MASK)  //I2C operate error
            {
                return cEcError;
            }
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Leakage Current Test Loop:%2d Vol:%d(mv)\n", (cnt+1), result[cnt].capacitorVoltage));
            HalTimer_DelayMsec(testInt*1000);
            result[cnt].disChargeElapseTime += (testInt*(cnt+1));
        }

        // (total voltage drop during the test) x (Capacitance) / (test time)
        *pLeakCurr = PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(firstVol, lastVol), cap, (testCnt * testInt)) *\
                    1000;  //nA

        // (average voltage during the test) / (Leakage current)
        *pEsrValue = PLP_CAL_RESISTANCE(PLP_LEAKAGE_TEST_AVG_VOL(firstVol, lastVol) * 1000, (*pLeakCurr/1000));

        //Debug_Log(cLogPlp, cLogInfo, ("[PLP ] LeakCurr Test Done, Leak Current|%d(nA), Leak Resistance|%d(ohms)\n", *pLeakCurr, *pEsrValue);

        //Step.3 Turn on the capacitor charging current
        index = 0;
        Plp_FillI2cData(PLP_REGISTER_MP5515_SYSCTRL1, index++);
        Plp_FillI2cData(PLP_MP5515_ENCH, index++);
        error |= Plp_I2cDataWrite(index);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    Plp Mfg test
**/
//-----------------------------------------------------------------------------
void Plp_MfgTest(plpMfgTest* plpMfg)
{
    capTResult_t    capTResult   = {0};
    uint32_t        currVol, specVol;
    Error_t         error        = cEcNoError;

    gPlpTest = TRUE;
    plpMfg->pRes->length = (plpMfg->operate == PlpCapTest)? 0x30 : 0x64;

    #if (CHK_FW_TYPE(FW_MAF))
    if (gPlpCapTestCnt == 0 && gFirstCapTDone && plpMfg->operate == PlpCapTest)
    {
        if (gFirstCapRes.status != cMFCmd_Sucess)
        {
            MEM_COPY(plpMfg->pRes, &gFirstCapRes, sizeof(tMF_RES_PLP_Hdr));
            return;
        }
    }
    #endif

    if (plpMfg->operate == PlpCapTest && gFirstCapTDone) plpMfg->pRes->capTResult.testRunCount = ++gPlpCapTestCnt;

    if (plpMfg->pRes->status != cMFCmd_Sucess) return;

    //BOOST CHARGE
    if (PLP_IC_FW == SILERGY_SY72025) //Need to check
    {
        uint16_t testVol = 0;

        if (plpMfg->pCmd->capTestCmd.testVol1 == 0 || \
            plpMfg->pCmd->capTestCmd.testVol1 == 1 || \
            plpMfg->operate == PlpleakCurrTest)
        {
            testVol = PLP_CAP_TEST_DEFAULT_TEST_VOLTAGE_SILERGY / 1000;
        }
        else if (plpMfg->pCmd->capTestCmd.testVol1 == 2)
        {
            testVol = PLP_CAP_TEST_SET_TEST_VOLTAGE_SILERGY / 1000;
        }

        Plp_SetI2cOVP(testVol);
    }

    // set test vol1 vol2
    if (PLP_IC_FW != MPS_MP5515)
    {
        if(plpMfg->operate == PlpCapTest)
        {
            gPlpDisVol1 = PLP_DEFAULT_DIS_VOL1;
            gPlpDisVol2 = PLP_DEFAULT_DIS_VOL2;
            if (plpMfg->pCmd->capTestCmd.testVol1 != 0) gPlpDisVol1 = plpMfg->pCmd->capTestCmd.testVol1;
            if (plpMfg->pCmd->capTestCmd.testVol2 != 0) gPlpDisVol2 = plpMfg->pCmd->capTestCmd.testVol2;
        }
    }

    currVol = specVol = Plp_GetI2cCapacitanceVoltage(TRUE, TRUE);

    if (PLP_IC_FW != MPS_MP5516)
    {
        if (currVol == DWORD_MASK)
        {
            if (plpMfg->operate == PlpCapTest)
            {
                plpMfg->pRes->status                 = cMFCmd_PlpFailCircuit;
                plpMfg->pRes->capTResult.returnCode  = PmicCallFailI2C;
            }
            else
            {
                plpMfg->pRes->status                 = cMFCmd_PlpFailCompleteCorrectly;
                plpMfg->pRes->leakTResult.returnCode = PmicCallFailI2C;
            }
            return;
        }
        else if (currVol < PLP_VOLTAGE_THRE_5515) // workaround, need to check accurate voltage
        {
            plpMfg->pRes->status                     = cMFCmd_PlpFailCompleteCorrectly;
            if (plpMfg->operate == PlpCapTest)
            {
                plpMfg->pRes->capTResult.returnCode  = PmicCallFailInitialCharge;
            }
            else
            {
                plpMfg->pRes->leakTResult.returnCode = PmicCallFailInitialCharge;
            }
            return;
        }
    }

    if(PLP_IC_FW == MPS_MP5516 && plpMfg->destStep == PlpleakCurrTest)
    {
        plpMfg->pRes->status                    = cMFCmd_PlpNoSupport;
        plpMfg->pRes->leakTResult.returnCode    = PmicCallFailI2C;
        return;
    }

    do
    {
        switch (plpMfg->currStep)
        {
            case PlpCapTest:
            {
                TimerTick_t testTime = HalTimer_ReadGlobalTimerTick();

                //DISCHARGE
                if (Plp_GetI2cIssueCapTest() != cEcNoError)
                {
                    plpMfg->pRes->status                = cMFCmd_PlpFailCircuit;
                    plpMfg->pRes->capTResult.returnCode = PmicCallFailI2C;
                    return;
                }

                if (!Plp_GetI2cWaitDoneCapTest())
                {
                    plpMfg->pRes->status                = cMFCmd_PlpFailCircuit;
                    plpMfg->pRes->capTResult.returnCode = PmicCallFailI2C;
                    return;
                }

                if (PLP_IC_FW != MPS_MP5515)
                {
                    //RESTORE NORMAL SETTINGS
                    if (Plp_WaitBoost(specVol * 995 / 1000) == FALSE)
                    {
                        plpMfg->pRes->capTResult.returnCode = PmicCallFailVoltageBoost;
                    }
                }
                capTResult = Plp_GetI2cDoneCapTest();
                plpMfg->pRes->capTResult.capacitance    = capTResult.capacitance;
                plpMfg->pRes->capTResult.disChargeTime  = capTResult.disChargeTime * 1000; //uS
                plpMfg->pRes->capTResult.startVol       = capTResult.backVol1;
                plpMfg->pRes->capTResult.testVol        = capTResult.backVol2;

                if (plpMfg->pRes->capTResult.capacitance  == 0)
                {
                    plpMfg->pRes->capTResult.returnCode = PmicCallFailCapacitance;
                    return;
                }
                if (PLP_IC_FW == MPS_MP5515)
                {
                    //RESTORE NORMAL SETTINGS
                    if (Plp_WaitBoost(specVol * 995 / 1000) == FALSE)
                    {
                        plpMfg->pRes->capTResult.returnCode = PmicCallFailVoltageBoost;
                    }
                }
                plpMfg->pRes->capTResult.totalTestTime  = HalTimer_GetElapsedTimeMsec(testTime);
                plpMfg->pRes->capTResult.chargeTime     = plpMfg->pRes->capTResult.totalTestTime -  \
                                                          plpMfg->pRes->capTResult.disChargeTime/1000;

                if (PLP_IC_FW == MPS_MP5515)
                {
                    plpMfg->pRes->capTResult.chargeCurr     =                                           \
                    PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(plpMfg->pRes->capTResult.startVol,  \
                    plpMfg->pRes->capTResult.testVol), plpMfg->pRes->capTResult.capacitance,            \
                    (plpMfg->pRes->capTResult.chargeTime)); //mA

                    plpMfg->pRes->capTResult.dischargeCurr  =                                           \
                    PLP_CAL_CURRENT(PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(plpMfg->pRes->capTResult.startVol,  \
                    plpMfg->pRes->capTResult.testVol) * 1000, plpMfg->pRes->capTResult.capacitance,     \
                    (plpMfg->pRes->capTResult.disChargeTime/1000));   //uA
                }
                else
                {
                    plpMfg->pRes->capTResult.chargeCurr     = gPlpChrgCurr;     //mA
                    plpMfg->pRes->capTResult.dischargeCurr  = gPlpDisChrgCurr;  //uA
                }

                plpMfg->currStep++;
                break;
            }
            case PlpleakCurrTest:
            {
                uint32_t maxCurr, maxReSis, cap;

                if (plpMfg->pRes->status != cMFCmd_Sucess)
                {
                    PmicReturnCode_t returnCode = plpMfg->pRes->capTResult.returnCode;
                    plpMfg->pRes->status                    = cMFCmd_PlpFailCompleteCorrectly;
                    plpMfg->pRes->leakTResult.returnCode    = returnCode;
                    return;
                }

                cap = plpMfg->pRes->capTResult.capacitance;
                MEM_CLR(&plpMfg->pRes->all[0], sizeof(uint32_t) * 23);
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Capacitance |%x(uF)\n",cap));

                error = Plp_leakCurrTest(plpMfg->pCmd->leakCurrCmd.numOfReading,       \
                                         plpMfg->pCmd->leakCurrCmd.readingInterval,    \
                                         &plpMfg->pRes->leakTResult.leakCurr,          \
                                         &plpMfg->pRes->leakTResult.equResis,          \
                                         cap,                                          \
                                         &plpMfg->pRes->leakTResult.result[0]);

                if (error != cEcNoError)
                {
                    plpMfg->pRes->status                    = cMFCmd_PlpFailCompleteCorrectly;
                    plpMfg->pRes->leakTResult.returnCode    = PmicCallFailI2C;
                    Debug_Log(cLogPlp, cLogError, ("[PLP ] Leak test error \n"));
                    return;
                }

                if (PLP_IC_FW == MPS_MP5515)
                {
                    maxCurr  = (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr == 0)? \
                               (PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_5515) :               \
                               (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr);

                    maxReSis = (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR == 0)?  \
                               (PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_5515) :             \
                               (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR);
                }
                else
                {
                    maxCurr  = (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr == 0)? \
                               (PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_TBD) :               \
                               (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr);

                    maxReSis = (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR == 0)?  \
                               (PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_TBD) :             \
                               (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR);
                }

                if (maxCurr  < plpMfg->pRes->leakTResult.leakCurr  || \
                    maxReSis > plpMfg->pRes->leakTResult.equResis   )
                {
                    plpMfg->pRes->status                    = cMFCmd_PlpFailLeakTest;
                }

                plpMfg->currStep++;
                break;
            }
            default:
            {
                ASSERT(0);
            }
        }
    } while (plpMfg->currStep <= plpMfg->destStep);
    gPlpTest = FALSE;
}
//-----------------------------------------------------------------------------
/**
    Plp Aging flow
**/
//-----------------------------------------------------------------------------
void Plp_Aging(plpAging* plpAg)
{
    capTResult_t capTResult = {0};
    uint32_t     specVol;
    //check testVol1 testVol2
    uint16_t testVol1 = plpAg->pCmd->plpCharaParam.testVol1, testVol2 = plpAg->pCmd->plpCharaParam.testVol2;
    // D_PRINTF("testv1|%x testv2|%x\n",testVol1, testVol2);
    if (PLP_IC_FW != MPS_MP5515)
    {
        if (testVol1 == 0) gPlpDisVol1 = PLP_DEFAULT_DIS_VOL1;
        else gPlpDisVol1 = testVol1;
        if (testVol2 == 0) gPlpDisVol2 = PLP_DEFAULT_DIS_VOL2;
        else gPlpDisVol2 = testVol2;
    }

    // start cap test
    TimerTick_t testTime = HalTimer_ReadGlobalTimerTick();
    specVol = Plp_GetI2cCapacitanceVoltage(TRUE, TRUE);
    if (PLP_IC_FW != MPS_MP5516)
    {
        if (specVol == DWORD_MASK)
        {
            plpAg->pRes->status = cMFCmd_PlpFailCircuit;
            return;
        }
        else if (specVol < PLP_VOLTAGE_THRE_5515) // workaround, need to check accurate voltage)
        {
            plpAg->pRes->status = cMFCmd_PlpFailCompleteCorrectly;
            return;
        }
    }

    //DISCHARGE
    if (Plp_GetI2cIssueCapTest() != cEcNoError)
    {
        plpAg->pRes->status = cMFCmd_PlpFailCircuit;
        return;
    }

    if (!Plp_GetI2cWaitDoneCapTest())
    {
        plpAg->pRes->status = cMFCmd_PlpFailCircuit;
        return;
    }
    if (PLP_IC_FW != MPS_MP5515)
    {
        //RESTORE NORMAL SETTINGS
        if (Plp_WaitBoost(specVol * 995 / 1000) == FALSE)
        {
            plpAg->pRes->status = cMFCmd_PlpFailTimeOut;
            return;
        }
    }

    capTResult = Plp_GetI2cDoneCapTest();
    if (PLP_IC_FW == MPS_MP5515)
    {
        //RESTORE NORMAL SETTINGS
        if (Plp_WaitBoost(specVol * 995 / 1000) == FALSE)
        {
            plpAg->pRes->status = cMFCmd_PlpFailTimeOut;
        }
    }
    plpAg->pRes->chargeTime   = HalTimer_GetElapsedTimeMsec(testTime) -  \
                                capTResult.disChargeTime/1000;
    #if (_MODEL_TYPE_ == TYPE_E3S)
    plpAg->pRes->staticCap    = (capTResult.capacitance);            // For E3S new capacitor
    #else
    plpAg->pRes->staticCap    = ((capTResult.capacitance) * 9) / 10; // test accuracy 90%
    #endif
    plpAg->pRes->testVol1     = capTResult.backVol1;
    plpAg->pRes->status       = cMFCmd_Sucess;


}
//-----------------------------------------------------------------------------
/**
    Plp Set Reg Value (all values are index number)
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Plp_SetRegVal(uint8_t disChrgIdx, uint8_t chrgIdx, uint8_t disChrgVol1Step, uint8_t disChrgVol2Step)
{
    if (PLP_IC_FW != MPS_MP5515)
    {
        if (PLP_IC_FW == SILERGY_SY72025)
        {
            ASSERT(((chrgIdx < PlpChrgCurrSilergy_Cnt) && (disChrgIdx < PlpCapTestCurrSilergy_Cnt)));
            Debug_Log(cLogPlp, cLogInfo, ("\n"));
            if (gPlpDisChrgCurr != gPlpDisChrgCurrArraySilergy[disChrgIdx])
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisChrgCurr from %5d to|%5d uA\n",
                                                gPlpDisChrgCurr, gPlpDisChrgCurrArraySilergy[disChrgIdx]));
                gPlpDisChrgCurr  = gPlpDisChrgCurrArraySilergy[disChrgIdx];
            }

            if (gPlpChrgCurr != gPlpChrgCurrArraySilergy[chrgIdx])
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change ChrgCurr    from %5d to|%5d mA\n",
                                                gPlpChrgCurr, gPlpChrgCurrArraySilergy[chrgIdx]));
                gPlpChrgCurr  = gPlpChrgCurrArraySilergy[chrgIdx];
            }

            if (gPlpDisVol1 != PLP_SILERGY_GET_VDIS(disChrgVol1Step))
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisVol1     from %5d to|%5d mV\n",
                                                gPlpDisVol1, PLP_SILERGY_GET_VDIS(disChrgVol1Step)));
                gPlpDisVol1  = PLP_SILERGY_GET_VDIS(disChrgVol1Step);
            }
            if (gPlpDisVol2 != PLP_SILERGY_GET_VDIS(disChrgVol2Step))
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisVol2     from %5d to|%5d mV\n",
                                                gPlpDisVol2, PLP_SILERGY_GET_VDIS(disChrgVol2Step)));
                gPlpDisVol2  = PLP_SILERGY_GET_VDIS(disChrgVol2Step);
            }
        }
        else if (PLP_IC_FW == MPS_MP5516)
        {
            ASSERT(((chrgIdx < PlpChrgCurr5516_Cnt) && (disChrgIdx < PlpCapTestCurr5516_Cnt)));
            Debug_Log(cLogPlp, cLogInfo, ("\n"));
            if (gPlpDisChrgCurr != gPlpDisChrgCurrArray5516[disChrgIdx])
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisChrgCurr from %5d to|%5d uA\n",
                                                gPlpDisChrgCurr, gPlpDisChrgCurrArray5516[disChrgIdx]));
                gPlpDisChrgCurr  = gPlpDisChrgCurrArray5516[disChrgIdx];
            }

            if (gPlpChrgCurr != gPlpChrgCurrArray5516[chrgIdx])
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change ChrgCurr    from %5d to|%5d mA\n",
                                                gPlpChrgCurr, gPlpChrgCurrArray5516[chrgIdx]));
                gPlpChrgCurr  = gPlpChrgCurrArray5516[chrgIdx];
            }

            if (gPlpDisVol1 != PLP_MP5516_GET_VSTRG(disChrgVol1Step))
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisVol1     from %5d to|%5d mV\n",
                                                gPlpDisVol1, PLP_MP5516_GET_VSTRG(disChrgVol1Step)));
                gPlpDisVol1  = PLP_MP5516_GET_VSTRG(disChrgVol1Step);
            }
            if (gPlpDisVol2 != PLP_MP5516_GET_VSTRG(disChrgVol2Step))
            {
                Debug_Log(cLogPlp, cLogWarning, ("[PLP ] Change DisVol2     from %5d to|%5d mV\n",
                                                gPlpDisVol2, PLP_MP5516_GET_VSTRG(disChrgVol2Step)));
                gPlpDisVol2  = PLP_MP5516_GET_VSTRG(disChrgVol2Step);
            }
        }
    }
    Debug_Log(cLogPlp, cLogInfo, ("\n"));
}

//-----------------------------------------------------------------------------
/**
    Plp Dump Info
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Plp_DumpInfo(void)
{
    CSTR plpIc[3] = {"SILERGY", "MP5515", "MP5516"};

    Debug_Log(cLogPlp, cLogInfo, ("\n"));
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Plp IC|%7s\n", plpIc[gPlpIc]));

    if (PLP_IC_FW != MPS_MP5515)
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] DisCharge Curr|%5d uA, Vol|%5dmV, TimeOut|%d ms\n", gPlpDisChrgCurr, PLP_DISCHARGE_VOLTAGE, PLP_DISCHARGE_TIMEOUT_MS));
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Charge    Curr|%5d mA, Vol|%5dmV, TimeOut|%d ms\n", gPlpChrgCurr,    gPlpChrgVol,    PLP_CHARGE_TIMEOUT_MS));
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Vdis1|%d mV, Vdis2|%d mV\n", gPlpDisVol1, gPlpDisVol2));
    }

    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Charge Status :\n"));
    Debug_DumpMemU32((uint32_t)smPlpChargeStatus, PLP_INIT_DONE_SIZE);

    Debug_Log(cLogPlp, cLogInfo, ("\n"));

    if (PLP_IC_FW == MPS_MP5516)
    {
        Plp_I2cDataRead(PLP_REGISTER_MP5516_MTP);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] MTP|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_EFUSE);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] EFUSE|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_PLP);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_VSTRG1);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VSTRG1|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_VSTRG2);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VSTRG2|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_STRG);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] STRG|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_TIMER1);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TIMER1|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_TIMER2);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TIMER2|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] STATUS|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_VIN_ADC);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VIN|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_IIN_ADC);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] IIN|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_EFUSE_CTRL1);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] EFUSE_CTRL|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_PLP_CTRL3);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP_CTRL3|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_PLP_CTRL4);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] PLP_CTRL4|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_MP5516_STATUS);

        uint8_t index = 0;
        if (gCapacitanceI2cDataRead)
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Clear error status\n"));
            Plp_FillI2cData(PLP_REGISTER_MP5516_STATUS, index++);
            Plp_FillI2cData(gCapacitanceI2cDataRead, index++);
        }
    }

    if (PLP_IC_FW == SILERGY_SY72025)
    {
        Plp_I2cDataRead(PLP_REGISTER_SILERGY_MTP_CONTROL);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] MTP|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_LSW);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] LSW|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_DC2DC);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] DC2DC|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_BUCK_OFF);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BUCK OFF|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_VDIS1);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VDIS1|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_VDIS2);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VDIS2|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_SWITCH_FREQ);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] SF|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_TDIS_H);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] DIS_H|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_TDIS_L);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] DIS_L|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_LSC);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] LSC|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_BUS);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BUS|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_OVP);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] OVP|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_IN);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VIN|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_STR);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] VSTR|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_TIMF);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TIMF|%x\n", gCapacitanceI2cDataRead));

        Plp_I2cDataRead(PLP_REGISTER_SILERGY_TSTEP);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TSTEP|%x\n", gCapacitanceI2cDataRead));
    }
}

//-----------------------------------------------------------------------------
/**
    Plp Mst Result Dump
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Plp_MfgTestDump(plpMfgTest* plpMfg)
{
    Debug_Log(cLogPlp, cLogInfo, ("\n"));
    switch (plpMfg->operate)
    {
        case PlpCapTest:
        {
            if (plpMfg->testDone == FALSE)
            {
                uint16_t testVol1 = WORD_MASK, testVol2 = WORD_MASK;

                if (PLP_IC_FW == MPS_MP5516)
                {
                    if (plpMfg->pCmd->capTestCmd.testVol1 == 0)testVol1 = PLP_DEFAULT_DIS_VOL1;
                    else
                    {
                        if((PLP_MP5516_INVALID_STRG_VOLTAGE(plpMfg->pCmd->capTestCmd.testVol1))||\
                        (plpMfg->pCmd->capTestCmd.testVol1 < PLP_MP5516_MIN_STRG_VOLTAGE_STEP*PLP_MP5516_STEP_VOLTAGE)||\
                        (plpMfg->pCmd->capTestCmd.testVol1 > PLP_MP5516_MAX_STRG_VOLTAGE_STEP*PLP_MP5516_STEP_VOLTAGE))
                        {
                            plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                            plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                            return;
                        }
                        else testVol1 = plpMfg->pCmd->capTestCmd.testVol1;
                    }
                    if (plpMfg->pCmd->capTestCmd.testVol2 == 0)testVol2 = PLP_DEFAULT_DIS_VOL2;
                    else
                    {
                        if((PLP_MP5516_INVALID_STRG_VOLTAGE(plpMfg->pCmd->capTestCmd.testVol2))||\
                        (plpMfg->pCmd->capTestCmd.testVol2<PLP_MP5516_MIN_STRG_VOLTAGE_STEP*PLP_MP5516_STEP_VOLTAGE)||\
                        (plpMfg->pCmd->capTestCmd.testVol2>PLP_MP5516_MAX_STRG_VOLTAGE_STEP*PLP_MP5516_STEP_VOLTAGE))
                        {
                            plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                            plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                            return;
                        }
                        else testVol2 = plpMfg->pCmd->capTestCmd.testVol2;
                    }
                    if(testVol1 < testVol2){
                        plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                        plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                        return;
                    }
                }
                else if(PLP_IC_FW == SILERGY_SY72025)
                {
                    if (plpMfg->pCmd->capTestCmd.testVol1 == 0)testVol1 = PLP_DEFAULT_DIS_VOL1;
                    else
                    {
                        if((PLP_SILERGY_INVALID_VDIS(plpMfg->pCmd->capTestCmd.testVol1))||\
                        (plpMfg->pCmd->capTestCmd.testVol1<PLP_SILERGY_VDIS_MIN*PLP_SILERGY_VDIS_STEP)||\
                        (plpMfg->pCmd->capTestCmd.testVol1>PLP_SILERGY_VDIS_MAX*PLP_SILERGY_VDIS_STEP))
                        {
                            plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                            plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                            return;
                        }
                        else testVol1 = plpMfg->pCmd->capTestCmd.testVol1;
                    }
                    if (plpMfg->pCmd->capTestCmd.testVol2 == 0)testVol2 = PLP_DEFAULT_DIS_VOL2;
                    else
                    {
                        if((PLP_SILERGY_INVALID_VDIS(plpMfg->pCmd->capTestCmd.testVol2))||\
                        (plpMfg->pCmd->capTestCmd.testVol2<PLP_SILERGY_VDIS_MIN*PLP_SILERGY_VDIS_STEP)||\
                        (plpMfg->pCmd->capTestCmd.testVol2>PLP_SILERGY_VDIS_MAX*PLP_SILERGY_VDIS_STEP))
                        {
                            plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                            plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                            return;
                        }
                        else testVol2 = plpMfg->pCmd->capTestCmd.testVol2;
                    }
                    if(testVol1 < testVol2){
                        plpMfg->pRes->status                = cMFCmd_PlpFailCompleteCorrectly;
                        plpMfg->pRes->capTResult.returnCode = PmicCallFailParams;
                        return;
                    }
                }

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ********** Dump PLP CAPACITANCE TEST INPUT **********\n"));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Command                    |%2x\n"   ,  plpMfg->pCmd->cmd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Sub Command                |%2x\n"   ,  plpMfg->pCmd->subCmd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Length                     |%x\n"    ,  plpMfg->pCmd->length));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Reserved                   |%4x\n"   ,  plpMfg->pCmd->rsvd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Test Voltage 1             |%4x(mV)\n", testVol1));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Test Voltage 2             |%4x(mV)\n", testVol2));
            }
            else
            {
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ********** Dump PLP CAPACITANCE TEST OUTPUT *********\n"));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status                     |%2x\n"   ,  plpMfg->pRes->status));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Sub Status                 |%2x\n"   ,  plpMfg->pRes->subStatus));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Length                     |%x\n"    ,  plpMfg->pRes->length));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Reserved                   |%4x\n"   ,  plpMfg->pRes->rsvd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Capacitance                |%x(uF)\n",  plpMfg->pRes->capTResult.capacitance));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Test Voltage 1             |%x(mV)\n",  plpMfg->pRes->capTResult.startVol));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Test Voltage 2             |%x(mV)\n",  plpMfg->pRes->capTResult.testVol));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Charge Time                |%x(mS)\n",  plpMfg->pRes->capTResult.chargeTime));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Charge Current             |%x(mA)\n",  plpMfg->pRes->capTResult.chargeCurr));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Discharge Time             |%x(uS)\n",  plpMfg->pRes->capTResult.disChargeTime));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Total test Time            |%x(mS)\n",  plpMfg->pRes->capTResult.totalTestTime));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Discharge Current          |%x(uA)\n",  plpMfg->pRes->capTResult.dischargeCurr));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Total Cap test count       |%x\n"    ,  plpMfg->pRes->capTResult.testRunCount));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Return code                |%x\n"    ,  plpMfg->pRes->capTResult.returnCode));
            }
            break;
        }
        case PlpleakCurrTest:
        {
            uint8_t testCnt = 0;

            testCnt  = (plpMfg->pCmd->leakCurrCmd.numOfReading == 0)? (PLP_LEAKAGE_TEST_DEFAULT_READ_COUNT)  : \
                                                                      (plpMfg->pCmd->leakCurrCmd.numOfReading);

            if (plpMfg->testDone == FALSE)
            {
                uint32_t maxCurr, maxReSis;
                uint16_t testInt;

                if (PLP_IC_FW == MPS_MP5515)
                {
                    maxCurr  = (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr == 0)? \
                           (PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_5515)               : \
                           (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr);

                    maxReSis = (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR == 0)?  \
                            (PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_5515) :             \
                            (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR);
                }
                else
                {
                    maxCurr  = (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr == 0)? \
                           (PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_TBD)               : \
                           (plpMfg->pCmd->leakCurrCmd.maxPermisleakCurr);

                    maxReSis = (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR == 0)?  \
                            (PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_TBD) :             \
                            (plpMfg->pCmd->leakCurrCmd.maxPermisLeakESR);
                }

                testInt  = (plpMfg->pCmd->leakCurrCmd.readingInterval == 0)?    \
                           (PLP_LEAKAGE_TEST_COUNT/PLP_LEAKAGE_TEST_COUNT_PER_SEC) :\
                           (plpMfg->pCmd->leakCurrCmd.readingInterval/PLP_LEAKAGE_TEST_COUNT_PER_SEC);

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ******** Dump PLP LEAKAGE CURRENT TEST INPUT ********\n"));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Command                    |%2x\n"   ,  plpMfg->pCmd->cmd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Sub Command                |%2x\n"   ,  plpMfg->pCmd->subCmd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Length                     |%x\n"    ,  plpMfg->pCmd->length));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Reserved                   |%4x\n"   ,  plpMfg->pCmd->rsvd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Number of Readings         |%4x\n"   ,  testCnt));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] UnUsed                     |%2x\n"   ,  plpMfg->pCmd->rsvd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Reading interval           |%2x(s)\n",  testInt));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Max permis leakage curr    |%x(nA)\n",  maxCurr));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Max permis resistance      |%x(ohms)\n",maxReSis));
            }
            else
            {
                uint32_t ii;

                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ******** Dump PLP LEAKAGE CURRENT TEST OUTPUT *******\n"));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Status                     |%2x\n"   ,  plpMfg->pRes->status));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Sub Status                 |%2x\n"   ,  plpMfg->pRes->subStatus));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Length                     |%x\n"    ,  plpMfg->pRes->length));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Reserved                   |%4x\n"   ,  plpMfg->pRes->rsvd));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Leakage Current            |%x(nA)\n",  plpMfg->pRes->leakTResult.leakCurr));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Equivalent Resistance      |%x(ohms)\n",plpMfg->pRes->leakTResult.equResis));
                Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Return code                |%x\n"    ,  plpMfg->pRes->leakTResult.returnCode));

                for (ii = 0; ii < testCnt; ii++)
                {
                    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] %02d: Discharge elapsed Time |%4x(sec)\n", (ii+1), plpMfg->pRes->leakTResult.result[ii].disChargeElapseTime));
                    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] %02d: Capacitor Voltage      |%4x(mV)\n",  (ii+1), plpMfg->pRes->leakTResult.result[ii].capacitorVoltage));
                }
            }
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] ********************* End Dump **********************\n"));
    Debug_Log(cLogPlp, cLogInfo, ("\n"));
}

//-----------------------------------------------------------------------------
/**
    Plp Mon Handler
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Plp_MonHandler(PlpMonCmd_t plpMonCmdOp, uint8_t param0, uint32_t param1, uint32_t param2, uint32_t param3)
{
    gPlpTest = TRUE;
    switch(plpMonCmdOp)
    {
        case PlpMonDumpInfo:
        {
            Plp_DumpInfo();
            break;
        }
        case PlpMonReadVoltage:
        {
            Plp_GetI2cCapacitanceVoltage( ((param0 == 0) ? TRUE : FALSE) , TRUE);
            break;
        }
        case PlpMonCapTest:
        {
            capTResult_t capTResult = {0};

            Plp_ForeceWaitCapTestDone(&capTResult);
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%d(mV) DisC|%d(ms), Cap = %d(uF)\n",
                                                    capTResult.backVol1,
                                                    capTResult.backVol2,
                                                    capTResult.disChargeTime,
                                                    capTResult.capacitance));
            break;
        }
        case PlpMonMfgTest:
        {
            plpMfgTest plpMfg     = {0};
            tMF_CMD_PLP_Hdr cmd   = {0};
            tMF_RES_PLP_Hdr resp  = {0};

            plpMfg.operate = plpMfg.destStep = param0;
            cmd.cmd = 0x5;

            switch (plpMfg.operate)
            {
                case PlpCapTest:
                {
                    cmd.subCmd = 0;
                    cmd.length = 0xC;
                    break;
                }
                case PlpleakCurrTest:
                {
                    cmd.subCmd = 1;
                    cmd.length = 0x14;
                    cmd.leakCurrCmd.numOfReading     = param1;
                    cmd.leakCurrCmd.readingInterval  = param2;
                    cmd.leakCurrCmd.maxPermisLeakESR = param3;
                    break;
                }
                default:
                {
                    ASSERT(0);
                }
            }

            plpMfg.pCmd    = &cmd;
            plpMfg.pRes    = &resp;

            Plp_MfgTestDump(&plpMfg);
            Plp_MfgTest(&plpMfg);
            plpMfg.testDone = TRUE;
            Plp_MfgTestDump(&plpMfg);
            break;
        }
        case PlpMonSetRegVal:
        {
            Plp_SetRegVal((uint8_t)param0, (uint8_t)param1, (uint8_t)param2, (uint8_t)param3);
            break;
        }
        #if (PLP_SERVICE_TEST && LOADER == DISABLE)
        case PlpMonPowerLoss:
        {
            #if (PLP_MAIN_SERVICE_CORE == PLP_MAIN_SERVICE_CORE)
            Debug_Log(cLogPlp, cLogDebug, ("[PLP ] Start Power Loss Test\n"));
            ASSERT((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId()) == 9); // CPUID == 9 (EXTRA)
            smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
            smPlpSporState = param0; // ToDo: Need to be replaced by flag of HDM NM
            PLP_SET_STATUS(PLP_SPOR_FLUSH_SERVICE_CORE, PLP_DISCHARGE);
            #endif
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Plz use \"plptest 5\" to test fake plp\n"));
            break;
        }
        case PlpMonDeletSpi:
        {
            #if (PLP_MAIN_SERVICE_CORE == PLP_MAIN_SERVICE_CORE)
            SfDeviceIndex_t deviceId = cSfDeviceIndex0;
            SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
            uint32_t addr    = SFH_PLPINFO_BYTE;
            Error_t  error   = cEcNoError;
            uint16_t retryCount = 3;

            error = HalSflash_EraseSector(deviceId, addr, SFH_PLPINFO_COUNT, retryCount, pSfDevices);
            Debug_Log(cLogSpor, cLogInfo,("[SPOR] HalSflash_Erase address=0x%X error=%X\n", addr, error));
            #endif
            break;
        }
        case PlpMonStat:
        {
            Debug_Log(cLogSpor, cLogInfo,("[PLP] Not support Telemetry\n"));
            break;
        }
        #endif
        default:
        {
            break;
        }
    }
    gPlpTest = FALSE;
}
#endif
#endif
#endif

#if 0//(_CPU_NAME_ == CPU_CORE)
//-----------------------------------------------------------------------------
/**
    AplPlp_SecTimeInit

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
Error_t AplPlp_SecTimeInit(InitBootMode_t initMode)
{
    #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
    if (initMode == cInitBootCold || initMode == cInitBootColdFAMode)
    {
        uint32_t waitDone, capacitance = 0, healthPct = 0;
        uint32_t waitTime = HalTimer_ReadTick();

        waitDone = Plp_GetI2cWaitDoneCapTest();

        if (waitDone)
        {
            capacitance = Plp_GetI2cDoneCapTest();
            healthPct   = Plp_CalculateCapHealth(capacitance);
            if (healthPct > 0)
            {
                Plp_IrqRegister();
                VIC_ENABLE(2, BIT(PLP_IRQ_SOURCE));
            }

            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C|%duF HLTH|%3d T|%dms\n", capacitance, healthPct, HalTimer_GetElapsedTimeMsec(waitTime)));
        }
        else
        {
            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] TimeOut|%dms\n", HalTimer_GetElapsedTimeMsec(waitTime)));
        }

        AplJournal_Register((healthPct) ? JNL_TAG_PLP_WORK : JNL_TAG_PLP_DISCHARGE, HalGpio_ReadAllPin(), capacitance, 0);

        smSmartCapHealth = SYSINFO->d.LogInfo.d.LogSmart[0].smartCapHealth = SYSINFO->d.MiscData.d.capHealth = healthPct;
    }
    else
    {
        if (SYSINFO->d.MiscData.d.capHealth)
        {
            Plp_IrqRegister();
            VIC_ENABLE(2, BIT(PLP_IRQ_SOURCE));
        }
    }
    #endif
    return(cEcNoError);
}

#if (PLP_CHECK24 == TRUE)
//-----------------------------------------------------------------------------
/**
    AplPlp_PlpCheck24
**/
//-----------------------------------------------------------------------------
void AplPlp_PlpCheck24(void)
{
    gPlpCheck24Sec++;

    if (gPlpCheck24Sec >= PLP_CKECK24_SEC)
    {
        if (gPlpPgsNotOK)
        {
            #if   (PLP_IC == SILERGY_SY72025)
            if (HalGpio_ReadPin(PLP_TESTPIN_SPG) == PLP_CHARGE)
            #elif (PLP_IC == MPS_MP5515)
            if (Plp_GetI2cCapacitanceVoltage() == PLP_CHARGE)
            #endif
            {
                gPlpCheck24Sec  = PLP_CKECK24_SEC;
                gPlpPgsNotOK    = FALSE;
            }
            else
            {
                gPlpCheck24Sec  = (PLP_CKECK24_SEC > PLP_PGS_NOT_OK_CHK_SEC) ? (PLP_CKECK24_SEC - PLP_PGS_NOT_OK_CHK_SEC) : PLP_CKECK24_SEC;
            }

            return;
        }

        if (gCorePlpCkOn == FALSE)
        {
            Plp_GetI2cIssueCapTest();
            gCorePlpCkOn = TRUE;
            return;
        }

        #if   (PLP_IC == SILERGY_SY72025)
        if (HalGpio_ReadPin(PLP_TESTPIN_SPG) == PLP_CHARGE)
        #elif (PLP_IC == MPS_MP5515)
        if (Plp_GetI2cCheckCapTest() == TRUE)
        #endif
        {
            uint32_t capacitance = 0, healthPct = 0;

            capacitance = Plp_GetI2cDoneCapTest();
            healthPct   = Plp_CalculateCapHealth(capacitance);

            smSmartCapHealth = SYSINFO->d.LogInfo.d.LogSmart[0].smartCapHealth = SYSINFO->d.MiscData.d.capHealth = healthPct;

            Debug_Log(cLogPlp, cLogInfo, ("[PLP ] C|%duF HLTH|%3d, 24HR Check %s\n", capacitance, healthPct, (healthPct) ? "PASS" : "FAIL"));

            gCorePlpCkOn     = FALSE;
            gPlpCheck24Sec   = 0;
        }
        else if (HalTimer_GetElapsedTimeMsec(gPlpTickCapTest) >= PLP_DISCHARGE_TIMEOUT_MS)
        {
            Debug_Log(cLogPlp, cLogError, ("[PLP ] 24H Chk TO\n"));

            smSmartCapHealth = SYSINFO->d.LogInfo.d.LogSmart[0].smartCapHealth = SYSINFO->d.MiscData.d.capHealth = 0;

            gPlpTickCapTest  = DWORD_MASK;
            gCorePlpCkOn     = FALSE;
            gPlpCheck24Sec   = (PLP_CKECK24_SEC > PLP_PGS_NOT_OK_CHK_SEC) ? (PLP_CKECK24_SEC - PLP_PGS_NOT_OK_CHK_SEC) : PLP_CKECK24_SEC;
        }

    }
}
#endif

//-----------------------------------------------------------------------------
/**
    AplPlp_HwCheck

    @param[in]  mode     parameter
**/
//-----------------------------------------------------------------------------
uint32_t AplPlp_HwCheck(uint32_t mode, uint32_t parameter)
{
    uint16_t result;

    switch (mode)
    {
        #if CHK_FW_TYPE(FW_AGING)
        #if (PLP_IC == SILERGY_SY72025)
        case PlpHwCheckModeCharge:
            result = Plp_GetI2cLeakageTest(parameter);
            break;
        #endif
        #endif
        case PlpHwCheckModeTest:
            #if (PLP_CAPACITANCE_FROM_I2C == TRUE)
            result = Plp_GetI2cForceCapTest();
            #else
            result = Plp_GetIoCapacitance((PlpHwCheckMode_t)mode, parameter) / 1000;    // us to ms
            #endif
            break;
        default:
            result = 0;
            break;
    }

    return result;
}
#endif // (_CPU_NAME_ == CPU_CORE)

// Trace Log related code
#if (PLP_TRACELOG)
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
//-----------------------------------------------------------------------------
/**
    TraceLog PLP Extra Init
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Plp_TraceLogRecordPlpInit(capTResult_t* capTResult)
{
    TracelogPlpInit_t plpInit = {0};

    plpInit.backVol1      = capTResult->backVol1;
    plpInit.backVol2      = capTResult->backVol2;
    plpInit.disChargeTime = capTResult->disChargeTime;
    plpInit.capacitance   = capTResult->capacitance;
    plpInit.disChargeCurr = gPlpDisChrgCurr;
    plpInit.chargeCurr    = gPlpChrgCurr;
    plpInit.plpIc         = gPlpIc;

    TRACELOG_RECORD_INFO(cTrPlpCapTestLog, &plpInit, sizeof(TracelogPlpInit_t));
}
#endif

#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE)
DRAM_CODE void Plp_TraceLogRecordPlpState(void)
{
    TracelogPlpState_t plpState = {0};

    plpState.stateTag       = gPlpStateInfo.stateTag;
    plpState.miniSru        = gPlpStateInfo.miniSru;
    plpState.plpType        = gPlpStateInfo.plpType;
    plpState.plpLastRaidDie = gPlpStateInfo.plpLastRaidDie;
    plpState.plpLastRaidWl  = gPlpStateInfo.plpLastRaidWl;

    TRACELOG_RECORD_INFO(cTrPlpStateInfo, &plpState, sizeof(TracelogPlpState_t));
}

DRAM_CODE void Plp_TraceLogRecordPlpArea(uint32_t idx, PlpAreaInfo_t* areaInfo)
{
    TracelogPlpArea_t plpArea = {0};

    plpArea.idx          = idx;
    plpArea.startPaa.all = areaInfo->startPaa.all;
    plpArea.auCnt        = areaInfo->auCnt;
    plpArea.tag          = areaInfo->tag;

    TRACELOG_RECORD_INFO(cTrPlpArea, &plpArea, sizeof(TracelogPlpArea_t));
}

DRAM_CODE void Plp_TraceLogRecordPlpP2L(uint32_t stream, uint32_t updateIdx, uint32_t lastTblDie, uint32_t flushCnt, uint32_t totalFlushCnt)
{
    TracelogPlpP2L_t plpP2L = {0};

    plpP2L.stream        = stream;
    plpP2L.updateIdx     = updateIdx;
    plpP2L.lastTblDie    = lastTblDie;
    plpP2L.flushCnt      = flushCnt;
    plpP2L.totalFlushCnt = totalFlushCnt;

    TRACELOG_RECORD_INFO(cTrPlpP2L, &plpP2L, sizeof(TracelogPlpP2L_t));
}

DRAM_CODE void Plp_TraceLogRecordPlpRaid(uint32_t raidGroup, uint32_t doneCnt, uint32_t wl, uint32_t sRu)
{
    TracelogPlpRaid_t plpRaid = {0};

    plpRaid.raidGroup = raidGroup;
    plpRaid.doneCnt   = doneCnt;
    plpRaid.wl        = wl;
    plpRaid.sRu       = sRu;

    TRACELOG_RECORD_INFO(cTrPlpRaid, &plpRaid, sizeof(TracelogPlpRaid_t));
}

DRAM_CODE void Plp_TraceLogRecordPlpPlmt(uint32_t stream, uint32_t puIdx, uint32_t ofst, uint32_t sru, uint32_t page, uint32_t flushCnt)
{
    TracelogPlpPlmt_t plpPlmt = {0};

    plpPlmt.stream   = stream;
    plpPlmt.puIdx    = puIdx;
    plpPlmt.ofst     = ofst;
    plpPlmt.sru      = sru;
    plpPlmt.page     = page;
    plpPlmt.flushCnt = flushCnt;

    TRACELOG_RECORD_INFO(cTrPlpPlmtLog, &plpPlmt, sizeof(TracelogPlpPlmt_t));
}

DRAM_CODE void Plp_TraceLogRecordPlpMrk(uint32_t id, uint32_t time)
{
    TracelogPlpMrk_t plpMrk = {0};

    plpMrk.id   = id;
    plpMrk.time = time;

    TRACELOG_RECORD_INFO(cTrPlpMrkLog, &plpMrk, sizeof(TracelogPlpMrk_t));
}
#endif

#if (_CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
#endif
#endif
/* End of File */
