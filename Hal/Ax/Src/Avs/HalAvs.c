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
* @file HalAvs.c
*
* The AVS(Adaptive Voltage Scaling) module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegAdaptiveVoltage.h"
#include "RegPmu.h"
#include "HalAvs.h"
#include "MrvlGen.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define AVS_VSET_CHECK(vset)                    do{                                             \
                                                    if ((vset) < 1 || (vset) > 3)                    \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)

#ifdef UT_DEBUG
#define AVS_POINTER_CHECK_RET_ERR(ptr)          do{                                             \
                                                    if ((ptr) == NULL)                             \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#else
#define AVS_POINTER_CHECK_RET_ERR(ptr)
#endif

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief AVS voltage high/low limit
typedef AvsAlternativeVoltageLimitSet1_t AvsVoltageLimit_t;

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile AvsVoltageLimit_t *GetRegistersOfAvsLimit(uint32_t avsOffset);
ATTR_ALWAYS_INLINE static volatile uint32_t *GetRegistersOfAvsSpeedTarget(uint32_t avsOffset);
ATTR_ALWAYS_INLINE static AvsMeasureModeType_t GetMeasureModeOfAvs(void);
void AvsDumpMemU32(AvsPrintf_t printf, uint32_t address, uint32_t dumpByteSize);

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Reset the AVS module per reset type

    @param[in]  type                      Reset type of AVS module level or signal level
    @param[in]  isReset                   Normal or reset mode
                                          - FALSE: Normal mode
                                          - TRUE : Reset mode

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_Reset(AvsResetType_t type, bool isReset)
{
    if (type == cAvsRstAvsCollector)
    {
        rAvs.avsControl0.b.AVS_SOFT_RST = (isReset == FALSE) ? 0 : 1;
    }
    else //cAvsRstSignalOnly
    {
        rAvs.avsControl0.b.AVS_MIN_MAX_VAL_RST = (isReset == FALSE) ? 0 : 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Adaptive Voltage Scaling

    @param[in]  enable                    Turn off or on AVS
                                          - FALSE: Adaptive voltage scaling is off and VDDFB floats.
                                          - TRUE : Adaptive voltage scaling is on and VDDFB is driven.

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_Enable(bool enable)
{
    rAvs.avsControl0.b.AVS_ENABLE = (enable == FALSE) ? 0 : 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable multi voltage threshold mode

    @param[in]  enable                    Turn off or on Multi-VT Mode
                                          - FALSE: Single Voltage Threshold Mode
                                          - TRUE : Multi Voltage Threshold Mode

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableMvt(bool enable)
{
    if (enable == TRUE)
    {
        // Multi Voltage Threshold Mode
        (*((uint32_t *)&rAvs.rsvd14[4])) |= BIT(31);
    }
    else
    {
        // Single Voltage Threshold Mode
        (*((uint32_t *)&rAvs.rsvd14[4])) &= ~(BIT(31));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable DROs per VT group

    @param[in]  group                     The four DRO groups to be enabled
    @param[in]  value                     Bit mask to enable(1) or disable(0) certain DRO in the group

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableDrobyGroup(AvsGroupType_t group, uint8_t value)
{
    volatile uint32_t *pAvsCollectorCtrl = (uint32_t *)&rAvs.rsvd14[4];
    uint32_t grpMask = MASK(6) << (group * 6); // 6-bit for each DRO group
    uint32_t grpValue = (value & MASK(6)) << (group * 6);

    (*pAvsCollectorCtrl) &= ~(grpMask);
    (*pAvsCollectorCtrl) |= grpValue;
}

//-----------------------------------------------------------------------------
/**
    @brief Select voltage sense input control

    @param[in]  vsen                      The type of AVS_VDD_SENSE

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SelectVsense(AvsVsenseType_t vsen)
{
    rAvs.avsControl0.b.SEL_VSENSE0 = (vsen == cAvsVsense0) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DRO count interval.
    The AVS sampling period can be drived from DRO count interval via the following fomular:
    DRO_COUNT_INTERVAL = (AVS sampling period) × (AVS clock frequency) - 26
    , where avs_clk is 15 MHz to 30 MHz, and a sampling period of 20 μs is recommended.
    The AVS sampling period should be chosen to provide a stable regulator/AVS feedback loop
    with sufficient adaptation speed.

    @param[in]  interval                  The DRO count interval

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetSamplingPeriod(uint16_t interval)
{
    volatile uint32_t *pAvsCtrl2 = (volatile uint32_t *)&rAvs.avsControl2;
    uint32_t droIntMask = MASK(16);
    uint32_t droIntValue = interval & MASK(16);

    //DRO_COUNT_INTERVAL = (AVS sampling period) × (AVS clock frequency) - 26
    (*pAvsCtrl2) &= ~(droIntMask);
    (*pAvsCtrl2) |= droIntValue;
}

//-----------------------------------------------------------------------------
/**
    @brief Set AVS step and offset Range.

    @param[in]  stepValue                 The AVS step and offset range

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetScalingStepAndRange(AvsStepAndOffsetRangeType_t stepValue)
{
    rAvs.avsControl0.b.RSVD_24 = (stepValue == cAvsStep156VsRange200) ? 0 : 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set minimum AVS delta threshold
    The "AVS_DELTA_BELOW_THRESH" will be turned on if AVS delta < this threshold.

    @param[in]  minThr                    The thresold of minimum AVS delta

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetAvsDeltaMinThr(uint8_t minThr)
{
    // "rAvs.avsMonitor1.b.AVS_DELTA_BELOW_THRESH" will be turned on if AVS delta < this threshold.
    rAvs.avsControl0.b.AVS_MIN_DELT_A_THRESH = minThr;
}

//-----------------------------------------------------------------------------
/**
    @brief Get AVS delta information, which includes maximum/minimum AVS Delta since last reset,
    the intermediate AVS delta, and an indication of avs delta below threshold.

    @param[in]  pAvsDelta                 AVS delta information

    @return     Error_t                   - cEcInvalidParameter: the input parameter is NULL pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetAvsDeltaInfo(AvsDeltaInfo_t* pAvsDelta)
{
    AVS_POINTER_CHECK_RET_ERR(pAvsDelta);

    pAvsDelta->avsDelta = (uint8_t)rAvs.avsMonitor1.b.AVS_DELTA;
    pAvsDelta->isBelowThresh = (uint8_t)rAvs.avsMonitor1.b.AVS_DELTA_BELOW_THRESH;
    pAvsDelta->maxOfAvsDelta = (uint8_t)rAvs.avsMonitor1.b.MAX_AVS_DELTA;
    pAvsDelta->minOfAvsDelta = (uint8_t)rAvs.avsMonitor1.b.MIN_AVS_DELTA;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set AVS speed target and the limit of voltage.
    The voltage limit follows the fomular:
    highVddLimit/low_vdd_limit = (VDD upper/lower limit) x 1024 / 1.198V

    @param[in]  highVddLimit              High VDD Limit
    @param[in]  low_vdd_limit             Low VDD Limit
    @param[in]  speed                     The target digital ring oscillator (DRO) readout value

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetVoltageLimitAndTargetSpeed(uint16_t highVddLimit, uint16_t lowVddLimit, uint16_t speed)
{
    rAvs.avsControl0.b.SPEED_TARGET = speed;
    rAvs.speedTargetControl.b.HIGH_VDD_LIMIT = highVddLimit & 0x3FF;    // HIGH_VDD_LIMIT
    rAvs.speedTargetControl.b.LOW_VDD_LIMIT = lowVddLimit & 0x3FF;  // LOW_VDD_LIMIT
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Low VDD Mode.
    In Low VDD mode, the DRO counts are ignored, FAST_VOLTAGE_CHANGE_TRIGGER is disabled, and the AVS
    regulates VDD to the value specified by LOW_VDD_MODE_LIMIT.

    @param[in]  isEnable                  AVS system to enter/exit Low VDD mode
                                          - FALSE: Exit Low VDD mode
                                          - TRUE: Enter Low VDD mode

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableLowVddMode(bool isEnable)
{
    // LOW_VDD_MODE_LIMIT is reserved in current spec.
    // Refer to: LOW_VDD_MODE_LIMIT(R10114404h [29:20])

    //To enable Low VDD Mode for AVS, set this bit,
    //set AVS_VDD2_MODE (R10114408h [13]), and
    //clear AVS_DISABLE_MODE (R10114408h [14]) to 0h.
    if (isEnable)
    {
        rAvs.speedTargetControl.b.LOW_VDD_MODE_ENABLE = 1;    // Enable LOW_VDD_MODE_EN ABLE
        rPmu.powerDownOptions.b.AVS_VDD2_MODE = 1;
        rPmu.powerDownOptions.b.AVS_DISABLE_MODE = 0;
    }
    else
    {
        rAvs.speedTargetControl.b.LOW_VDD_MODE_ENABLE = 0;    // Disable LOW_VDD_MODE_EN ABLE
        rPmu.powerDownOptions.b.AVS_VDD2_MODE = 0;
        rPmu.powerDownOptions.b.AVS_DISABLE_MODE = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Fast Travel mode and latching
    This is firmware-generated fast travel trigger input, which is edge triggered (both sides),
    that tells the hardware to start the travel to the delta voltage defined in TARGET_DELTA (R1011440Ch [15:8]).

    @param[in]  isEnable                  Enable FTM
                                          - FALSE: Disable fast voltage change
                                          - TRUE: Enable fast voltage change

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetFastTravelMode(AvsFastTravelModeType_t mode, bool isEnable)
{
    rAvs.avsControl3.b.FAST_TRAVEL_OFFSET_MODE = mode;
    rAvs.avsControl3.b.FAST_VOLTAGE_CHANGE_TRIGGER = (isEnable) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set AVS speed target and the limit of voltage for vset (1-3)

    @param[in]  vset                      Vset (1-3)
    @param[in]  speed                     Speed_target selected
    @param[in]  lowLimit                  Low VDD limit
    @param[in]  highLimit                 High VDD limit

    @return     Error_t                   - cEcInvalidParameter: the input parameter is invalid
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_SetHighLowSpeedPerVset(uint32_t vset, uint32_t speed, uint32_t lowLimit, uint32_t highLimit)
{
    AVS_VSET_CHECK(vset);
    uint32_t avsOffset = (vset - 1) * 2;
    volatile AvsVoltageLimit_t *pAvsVolLimitReg = GetRegistersOfAvsLimit(avsOffset);
    volatile uint32_t *pAvsSpdTgtReg = GetRegistersOfAvsSpeedTarget(avsOffset);

    pAvsVolLimitReg->b.AVS_VSET1_HIGH_LIMIT = highLimit & BITS(9, 0);
    pAvsVolLimitReg->b.AVS_VSET1_LOW_LIMIT = lowLimit & BITS(9, 0);
    BIT_FW((*pAvsSpdTgtReg), (speed & BITS(15, 0)), BITS(15, 0));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get AVS test DRO count.
    DRO count returned to the AVS from the collector tree when either measure_mode is set to 3'b100 or
    the AVS system is in Low VDD Mode (see low_vdd_mode_enable).

    @param[in]  void                       Void

    @return     uint32_t                   Test DRO count
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetTestDroCount(void)
{
    /*
    DRO count returned to the AVS from the collector tree when
    MEASURE_MODE (R10114418h [26:24]) is 4h.
        4h: (Internal only) Test – the value of the test_dro_count register.
    */
    uint32_t testDroCount = 0xFFFF;
    AvsMeasureModeType_t measMode = GetMeasureModeOfAvs();

    if (measMode == cAvsMeasureModeTestDro)
    {
        testDroCount = GET_BITS(rAvs.avsControl4, 31, 16);
    }
    else
    {
        testDroCount = 0xFFFF;
    }
    return testDroCount;
}

//-----------------------------------------------------------------------------
/**
    @brief Get intermediate DRO count value

    @param[in]  void                       Void

    @return     uint32_t                   Intermediate DRO count
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetInterDroCount(void)
{
    return rAvs.avsMonitor2.b.INTER_DRO_COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get intermediate Volage readout value.
    The value needs to comply with the fomular:
    VDD = (voltage_readout) × 1.189V / 1024

    @param[in]  void                       Void

    @return     uint32_t                   Intermediate voltage readout
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetVddVoltageReadout(void)
{
    /* Internal VDD A2D Voltage Readout. */
    return rAvs.avsMonitor2.b.VOLTAGE_READOUT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Band gap calibration data

    @param[in]  void                       Void

    @return     uint32_t                   Band gap calibration data
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetBandGapCalibrationValue(void)
{
    volatile uint32_t* pReg = (volatile uint32_t*) &rAvs.rsvd48[0];
    return GET_BITS((*pReg), 6, 0); //BG_CAL_VALUE
}

//-----------------------------------------------------------------------------
/**
    @brief Get Max/Min DRO count since last reset

    @param[in]  pMax                      Adaptive voltage scaling maximum DRO count since last reset
    @param[in]  pMin                      Adaptive voltage scaling minimum DRO count since last reset

    @return     Error_t                   - cEcInvalidParameter: The input parameter is null pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetMaxMinDroCount(uint32_t* pMax, uint32_t* pMin)
{
    AVS_POINTER_CHECK_RET_ERR(pMax);
    AVS_POINTER_CHECK_RET_ERR(pMin);

    *pMax = rAvs.avsMonitor0.b.MAX_DRO_COUNT;
    *pMin = rAvs.avsMonitor0.b.MIN_DRO_COUNT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get speed target relation information towards VDD limit

    @param[in]  pSpdTgtLmt                Indications of current speed target

    @return     Error_t                   - cEcInvalidParameter: The input parameter is null pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetAvsSpeedLimit(AvsSpeedTargetLimit_t *pSpdTgtLmt)
{
    AVS_POINTER_CHECK_RET_ERR(pSpdTgtLmt);

    pSpdTgtLmt->isAboveLimit = (uint8_t)rAvs.avsMonitor1.b.AVS_ABOVE_LIMIT;
    pSpdTgtLmt->isBelowLimit = (uint8_t)rAvs.avsMonitor1.b.AVS_BELOW_LIMIT;
    pSpdTgtLmt->isAboveLimitFromRst = (uint8_t)rAvs.avsMonitor1.b.AVS_ABOVE_LIMIT_LATCHED;
    pSpdTgtLmt->isBelowLimitFromRst = (uint8_t)rAvs.avsMonitor1.b.AVS_BELOW_LIMIT_LATCHED;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get indication of performing fast travel operation

    @param[in]  void                      Void

    @return     bool                      AVS is performing fast travel or not
                                          - FALSE: not performing fast travel
                                          - TRUE: performing fast travel
**/
//-----------------------------------------------------------------------------
bool HalAvs_IsFastTravelIndic(void)
{
    return (rAvs.avsMonitor1.b.FAST_TRAVEL_INDIC_ATION == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable AVS interrupts

    @param[in]  avsIntr                   AVS interrupt Type
                                          B_0: avs_fast_travel_indication 0-->1
                                          B_1: avs_below_limit 0-->1
                                          B_2: avs_above_limit 0-->1
                                          B_3: avs_delta_below_threshold 0-->1
                                          B_4: avs_active 0-->1
                                          B_5: avs_active 1-->0

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableIntr(AvsIntrType_t avsIntr)
{
    rAvs.avsIntr.b.AVS_INT_ENABLE = avsIntr;
    HalAvs_ClearIntr(avsIntr);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear AVS interrupt status.

    @param[in]  avsIntr                   AVS interrupt Type
                                          B_0: avs_fast_travel_indication 0-->1
                                          B_1: avs_below_limit 0-->1
                                          B_2: avs_above_limit 0-->1
                                          B_3: avs_delta_below_threshold 0-->1
                                          B_4: avs_active 0-->1
                                          B_5: avs_active 1-->0

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_ClearIntr(AvsIntrType_t avsIntr)
{
    //Interrupt Status bits: Write ‘1’ to clear a bit
    rAvs.avsIntr.b.AVS_INT_STATUS = avsIntr;
}

//-----------------------------------------------------------------------------
/**
    @brief Get AVS interrupt status

    @param[in]  void                      Void

    @return     uint32_t                  Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetIntrStatus(void)
{
    return (rAvs.avsIntr.b.AVS_INT_STATUS);
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the AVS inforamtion.

    @param[in]  printf                 The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
void HalAvs_DumpInfo(AvsPrintf_t printf)
{
    printf("AVS REG:\n");
    AvsDumpMemU32(printf,(uint32_t)&rAvs,sizeof(rAvs));
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get the voltage limit address register per vset ID.

    @param[in]  avsOffset                  AVS offset according to vset (0/2/4)

    @return     AvsVoltageLimit_t*         Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile AvsVoltageLimit_t *GetRegistersOfAvsLimit(uint32_t avsOffset)
{
    return (volatile AvsVoltageLimit_t *)((uint32_t)&rAvs.avsAlternativeVoltageLimitSet1 + sizeof(AvsVoltageLimit_t) * avsOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Get the speed target address register per vset ID.

    @param[in]  avsOffset                  AVS offset according to vset (0/2/4)

    @return     AvsVset1Target_t*          Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile uint32_t *GetRegistersOfAvsSpeedTarget(uint32_t avsOffset)
{
    return (volatile uint32_t *)((uint32_t)&rAvs.avsVset1Target + sizeof(uint32_t) * avsOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Get the current measure mode bit from register "AVS Collector Control" (18h).

    @param[in]  void                       Void

    @return     AvsMeasureModeType_t       AVS measure mode enum type
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE AvsMeasureModeType_t GetMeasureModeOfAvs(void)
{
    return (AvsMeasureModeType_t)(GET_BITS((*((uint32_t *)&rAvs.rsvd14[4])), 26, 24));
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the avs inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void AvsDumpMemU32(AvsPrintf_t printf, uint32_t address, uint32_t dumpByteSize)
{
    uint32_t count = 0;         //number of data to print(Dword)
    uint32_t itemPerLine = 4;   //display dwords per line
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    count = dumpByteSize/sizeof(uint32_t);

    while(count > 0)
    {
        for (i = 0; count > 0 && i < itemPerLine; count--, i++)
        {
            if(i == 0)
            {
                printf("0x%x:\n",address);
            }
            printf("%08x\n",*pData);

            if ((i == itemPerLine - 1) || (count == 1))
            {
                printf("\n");
            }

            pData++;
        }
    }
}
