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
* @file HalAvs.h
*
* Pure HAL API definition for AVS(Adaptive Voltage Scaling) HW control.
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
/// @brief function pointer to print log
typedef void (*AvsPrintf_t)(Cstr_t fmtStr, ...);

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief AVS Reset Type
typedef enum
{
    cAvsRstSignalOnly       = 0,          ///< Reset value for the following signals: max_dro_count, MIN_DRO_COUNT, AVS_MAX_DELTA, and AVS_DELTA_BELOW_THRESH.
    cAvsRstAvsCollector     = 1           ///< Reset AVS and Base Collector.
} AvsResetType_t;

/// @brief AVS Vsense Type
typedef enum
{
    cAvsVsense0             = 0,          ///< AVS_VDD_SENSE0
    cAvsVsense1             = 1           ///< AVS_VDD_SENSE1
} AvsVsenseType_t;

/// @brief AVS Step and Offset range Type
typedef enum
{
    cAvsStep156VsRange200 = 0,            ///< The step is 1.56 mV. The offset range is +/- 200 mV.
    cAvsStep250VsRange300 = 1,            ///< The step is 2.5 mV. The offset range is +/- 300 mV.
    cAvsStepRangeEnd
} AvsStepAndOffsetRangeType_t;

/// @brief Fast Travel Mode
typedef enum
{
    cAvsFtmTargetDelta      = 0,          ///< The TARGET_DELTA (R1011440Ch [15:8]) specifies the new offset/delta to travel.
    cAvsFtmAvsDeltaRiseFall = 1,          ///< The RISE_TARGET_OFFSET or FALL_TARGET_OFFSET are added to the AVS_DELTA value.
    cAvsFtmDeltaValueEnd
} AvsFastTravelModeType_t;

/// @brief DRO Group Type
typedef enum
{
    cAvsGroupType0 = 0,                   ///< Red: ULVT DRO
    cAvsGroupType1 = 1,                   ///< Blue: SVT DRO
    cAvsGroupType2 = 2,                   ///< Yellow: LVT DRO
    cAvsGroupType3 = 3                    ///< Green: SRAM DRO
} AvsGroupType_t;

/// @brief AVS interrupt Type
typedef enum
{
    cAvsIntrFastTrlInd          = B_0,      ///< avs_fast_travel_indication 0-->1
    cAvsIntrBelowLimit          = B_1,      ///< avs_below_limit 0-->1
    cAvsIntrAboveLimit          = B_2,      ///< avs_above_limit 0-->1
    cAvsIntrAvsDeltaBelowThr    = B_3,      ///< avs_delta_below_threshold 0-->1
    cAvsIntrAvsActiveEnable     = B_4,      ///< avs_active 0-->1
    cAvsIntrAvsActiveDisable    = B_5       ///< avs_active 1-->0
} AvsIntrType_t;

/// @brief Measure mode TYPE
typedef enum
{
    cAvsMeasureModeMinimum      = 0,    ///< The minimum DRO count from all enabled DROs
    cAvsMeasureModeMaximum      = 1,    ///< The maximum DRO count from all enabled DROs
    cAvsMeasureModeMinRst       = 2,    ///< Min over time. The minimum DRO count since the last assertion of AVS_MIN_MAX_VAL_RST
    cAvsMeasureModeMaxRst       = 3,    ///< Max over time. The maximum DRO count since the last assertion of AVS_MIN_MAX_VAL_RST
    cAvsMeasureModeTestDro      = 4,    ///< Max over time. the value of the test_dro_count register.
    cAvsMeasureModeSeqShift     = 7,    ///< Sequential Shift – the counts from all DROs are shifted sequentially
    cAvsMeasureModeId                   ///< End of Ipc Index
} AvsMeasureModeType_t;

/// @brief AVS delta and its limit
typedef struct
{
    uint8_t minOfAvsDelta; ///< Minimum AVS Delta
    uint8_t maxOfAvsDelta; ///< Maximum AVS Delta
    uint8_t avsDelta;      ///< The intermediate AVS delta
    uint8_t isBelowThresh; ///< This field is set to 1 when IR drop has exceeded a limit.
} AvsDeltaInfo_t;
COMPILE_ASSERT((1*4) == sizeof(AvsDeltaInfo_t), "sizeof(AvsDeltaInfo_t) shall be (1 * 4) bytes!");

/// @brief Indication of AVS speed target
typedef struct
{
    uint8_t isAboveLimit;           ///< AVS Above Limit
    uint8_t isBelowLimit;           ///< AVS Below Limit
    uint8_t isAboveLimitFromRst;    ///< AVS Above Limit since the last AVS_MIN_MAX_VAL_RST
    uint8_t isBelowLimitFromRst;    ///< AVS Below Limit since the last AVS_MIN_MAX_VAL_RST
} AvsSpeedTargetLimit_t;
COMPILE_ASSERT((1*4) == sizeof(AvsSpeedTargetLimit_t), "sizeof(AvsSpeedTargetLimit_t) shall be (1 * 4) bytes!");

/// @brief DRO count and type of a group
typedef struct
{
    uint16_t droCount;                    ///< The DRO count for certain group.
    uint16_t isMax;                       ///< The above value is max if measure mode is cAvsMeasureModeMaxRst;
                                          ///  The above value is min if measure mode is cAvsMeasureModeMinRst;
} AvsGroupDroCount_t;
COMPILE_ASSERT((1*4) == sizeof(AvsGroupDroCount_t), "sizeof(AvsGroupDroCount_t) shall be (1 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
void HalAvs_Reset(AvsResetType_t type, bool isReset);

//-----------------------------------------------------------------------------
/**
    @brief Enable Adaptive Voltage Scaling

    @param[in]  enable                    Turn off or on AVS
                                          - FALSE: Adaptive voltage scaling is off and VDDFB floats.
                                          - TRUE : Adaptive voltage scaling is on and VDDFB is driven.

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_Enable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable multi voltage threshold mode

    @param[in]  enable                    Turn off or on Multi-VT Mode
                                          - FALSE: Single Voltage Threshold Mode
                                          - TRUE : Multi Voltage Threshold Mode

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableMvt(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable DROs per VT group

    @param[in]  group                     The four DRO groups to be enabled
    @param[in]  value                     Bit mask to enable(1) or disable(0) certain DRO in the group

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_EnableDrobyGroup(AvsGroupType_t group, uint8_t value);

//-----------------------------------------------------------------------------
/**
    @brief Select voltage sense input control

    @param[in]  vsen                      The type of AVS_VDD_SENSE

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SelectVsense(AvsVsenseType_t vsen);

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
void HalAvs_SetSamplingPeriod(uint16_t interval);

//-----------------------------------------------------------------------------
/**
    @brief Set AVS step and offset Range.

    @param[in]  stepValue                 The AVS step and offset range

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetScalingStepAndRange(AvsStepAndOffsetRangeType_t stepValue);

//-----------------------------------------------------------------------------
/**
    @brief Set minimum AVS delta threshold
    The "AVS_DELTA_BELOW_THRESH" will be turned on if AVS delta < this threshold.

    @param[in]  minThr                    The thresold of minimum AVS delta

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalAvs_SetAvsDeltaMinThr(uint8_t minThr);

//-----------------------------------------------------------------------------
/**
    @brief Get AVS delta information, which includes maximum/minimum AVS Delta since last reset,
    the intermediate AVS delta, and an indication of avs delta below threshold.

    @param[in]  pAvsDelta                 AVS delta information

    @return     Error_t                   - cEcInvalidParameter: the input parameter is NULL pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetAvsDeltaInfo(AvsDeltaInfo_t* pAvsDelta);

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
void HalAvs_SetVoltageLimitAndTargetSpeed(uint16_t highVddLimit, uint16_t lowVddLimit, uint16_t speed);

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
void HalAvs_EnableLowVddMode(bool isEnable);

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
void HalAvs_SetFastTravelMode(AvsFastTravelModeType_t mode, bool isEnable);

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
Error_t HalAvs_SetHighLowSpeedPerVset(uint32_t vset, uint32_t speed, uint32_t lowLimit, uint32_t highLimit);

//-----------------------------------------------------------------------------
/**
    @brief Get AVS test DRO count.
    DRO count returned to the AVS from the collector tree when either measure_mode is set to 3'b100 or
    the AVS system is in Low VDD Mode (see low_vdd_mode_enable).

    @param[in]  void                       Void

    @return     uint32_t                   Test DRO count
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetTestDroCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get intermediate DRO count value

    @param[in]  void                       Void

    @return     uint32_t                   Intermediate DRO count
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetInterDroCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get intermediate Volage readout value.
    The value needs to comply with the fomular:
    VDD = (voltage_readout) × 1.189V / 1024

    @param[in]  void                       Void

    @return     uint32_t                   Intermediate voltage readout
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetVddVoltageReadout(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Band gap calibration data

    @param[in]  void                       Void

    @return     uint32_t                   Band gap calibration data
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetBandGapCalibrationValue(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Max/Min DRO count since last reset

    @param[in]  pMax                      Adaptive voltage scaling maximum DRO count since last reset
    @param[in]  pMin                      Adaptive voltage scaling minimum DRO count since last reset

    @return     Error_t                   - cEcInvalidParameter: The input parameter is null pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetMaxMinDroCount(uint32_t* pMax, uint32_t* pMin);

//-----------------------------------------------------------------------------
/**
    @brief Get speed target relation information towards VDD limit

    @param[in]  pSpdTgtLmt                Indications of current speed target

    @return     Error_t                   - cEcInvalidParameter: The input parameter is null pointer
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalAvs_GetAvsSpeedLimit(AvsSpeedTargetLimit_t *pSpdTgtLmt);

//-----------------------------------------------------------------------------
/**
    @brief Get indication of performing fast travel operation

    @param[in]  void                      Void

    @return     bool                      AVS is performing fast travel or not
                                          - FALSE: not performing fast travel
                                          - TRUE: performing fast travel
**/
//-----------------------------------------------------------------------------
bool HalAvs_IsFastTravelIndic(void);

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
void HalAvs_EnableIntr(AvsIntrType_t avsIntr);

//-----------------------------------------------------------------------------
/**
    @brief Clear AVS interrupt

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
void HalAvs_ClearIntr(AvsIntrType_t interrupt);

//-----------------------------------------------------------------------------
/**
    @brief Get AVS interrupt status

    @param[in]  void                      Void

    @return     uint32_t                  Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalAvs_GetIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the AVS inforamtion.

    @param[in]  printf                 The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
void HalAvs_DumpInfo(AvsPrintf_t printf);

#ifdef __cplusplus
}
#endif
