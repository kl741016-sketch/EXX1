//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @brief Adaptive_Voltage_Scaling_AVS_Registers Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AVS_VSET2_HIGH_VDD_LIMIT    :10;     ///<BIT [9:0] AVS_VSET2_HIGH_VDD_LIMIT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t AVS_VSET2_LOW_VDD_LIMIT     :10;     ///<BIT [25:16] AVS_VSET2_LOW_VDD_LIMIT
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} AvsVset2Limit_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SPEED_TARGET                :16;     ///<BIT [15:0] SPEED_TARGET
        uint32_t AVS_MIN_DELT_A_THRESH       :8;      ///<BIT [23:16] AVS_MIN_DELT A_THRESH
        uint32_t RSVD_24                     :1;      ///<BIT [24] AVS_INC_OFFSET_RANGE
        uint32_t RSVD_25                     :1;      ///<BIT [25] AVS_SKIP_VDDFB_INIT_OFFSET_CAL
        uint32_t RESERVED                    :1;      ///<BIT [26] Reserved
        uint32_t AVS_MIN_MAX_VAL_RST         :1;      ///<BIT [27] AVS_MIN_MAX_VAL_RST
        uint32_t SEL_VSENSE0                 :1;      ///<BIT [28] SEL_VSENSE0
        uint32_t AVS_PAUSE                   :1;      ///<BIT [29] AVS_PAUSE
        uint32_t AVS_ENABLE                  :1;      ///<BIT [30] AVS_ENABLE
        uint32_t AVS_SOFT_RST                :1;      ///<BIT [31] AVS_SOFT_RST
    } b;
} AvsControl0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HIGH_VDD_LIMIT              :10;     ///<BIT [9:0] HIGH_VDD_LIMIT
        uint32_t LOW_VDD_LIMIT               :10;     ///<BIT [19:10] LOW_VDD_LIMIT
        uint32_t RSVD_20_29                  :10;     ///<BIT [29:20] LOW_VDD_MODE_LIMIT
        uint32_t LOW_VDD_MODE_ENABLE         :1;      ///<BIT [30] LOW_VDD_MODE_ENABLE
        uint32_t RVSD                        :1;      ///<BIT [31] RVSD
    } b;
} SpeedTargetControl_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DRO_COUNT_INTERVAL          :16;     ///<BIT [15:0] DRO_COUNT_INTERVAL
        uint32_t RSVD_16                     :1;      ///<BIT [16] FREQ_SETTING
        uint32_t EN_AVDD_DET                 :1;      ///<BIT [17] EN_AVDD_DET
        uint32_t RSVD_18_21                  :4;      ///<BIT [21:18] OFFSET_DISCHARGE_RATE
        uint32_t VOLTAGE_CHANGE_RATE         :10;     ///<BIT [31:22] VOLTAGE_CHANGE_RATE
    } b;
} AvsControl2_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FAST_VOLTAGE_CHANGE_TRIGGER :1;      ///<BIT [0] FAST_VOLTAGE_CHANGE_TRIGGER
        uint32_t RVSD                        :7;      ///<BIT [7:1] RVSD
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] TARGET_DELTA
        uint32_t FALL_TARGET_OFFSET          :7;      ///<BIT [22:16] FALL_TARGET_OFFSET
        uint32_t RSVD_23_29                  :7;      ///<BIT [29:23] RISE_TARGET_OFFSET
        uint32_t FAST_TRAVEL_OFFSET_MODE     :1;      ///<BIT [30] FAST_TRAVEL_OFFSET_MODE
        uint32_t RSVD_31                     :1;      ///<BIT [31] FAST_TRAVEL_EN
    } b;
} AvsControl3_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AVS_VSET1_HIGH_LIMIT        :10;     ///<BIT [9:0] AVS_VSET1_HIGH_LIMIT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t AVS_VSET1_LOW_LIMIT         :10;     ///<BIT [25:16] AVS_VSET1_LOW_LIMIT
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} AvsAlternativeVoltageLimitSet1_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AVS_VSET3_SPEED_TARGET      :16;     ///<BIT [15:0] AVS_VSET3_SPEED_TARGET
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} AvsVset3Target_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MIN_DRO_COUNT               :16;     ///<BIT [15:0] MIN_DRO_COUNT
        uint32_t MAX_DRO_COUNT               :16;     ///<BIT [31:16] MAX_DRO_COUNT
    } b;
} AvsMonitor0_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MIN_AVS_DELTA               :8;      ///<BIT [7:0] MIN_AVS_DELTA
        uint32_t MAX_AVS_DELTA               :8;      ///<BIT [15:8] MAX_AVS_DELTA
        uint32_t AVS_DELTA                   :8;      ///<BIT [23:16] AVS_DELTA
        uint32_t FAST_TRAVEL_INDIC_ATION     :1;      ///<BIT [24] FAST_TRAVEL_INDIC ATION
        uint32_t AVS_BELOW_LIMIT_LATCHED     :1;      ///<BIT [25] AVS_BELOW_LIMIT_LATCHED
        uint32_t AVS_ABOVE_LIMIT_LATCHED     :1;      ///<BIT [26] AVS_ABOVE_LIMIT_LATCHED
        uint32_t AVS_BELOW_LIMIT             :1;      ///<BIT [27] AVS_BELOW_LIMIT
        uint32_t AVS_ABOVE_LIMIT             :1;      ///<BIT [28] AVS_ABOVE_LIMIT
        uint32_t AVS_DELTA_BELOW_THRESH      :1;      ///<BIT [29] AVS_DELTA_BELOW_THRESH
        uint32_t AVS_ACTIVE                  :1;      ///<BIT [30] AVS_ACTIVE
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD
    } b;
} AvsMonitor1_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INTER_DRO_COUNT             :16;     ///<BIT [15:0] INTER_DRO_COUNT
        uint32_t VOLTAGE_READOUT             :10;     ///<BIT [25:16] VOLTAGE_READOUT
        uint32_t AVS_CYCLE_COUNT             :3;      ///<BIT [28:26] avs_cycle_count
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVD
    } b;
} AvsMonitor2_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AVS_INT_STATUS              :6;      ///<BIT [5:0] AVS_INT_STATUS
        uint32_t RSVD                        :2;      ///<BIT [7:6] RSVD
        uint32_t AVS_INT_ENABLE              :6;      ///<BIT [13:8] AVS_INT_ENABLE
        uint32_t RESERVED                    :2;      ///<BIT [15:14] Reserved
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} AvsIntr_t;

typedef struct
{
    AvsControl0_t avsControl0;                                              // 0x0 : AVS_CONTROL_0 / AVS Control 0.
    SpeedTargetControl_t speedTargetControl;                                // 0x4 : AVS_CONTROL_1 / Speed Target Control.
    AvsControl2_t avsControl2;                                              // 0x8 : AVS_CONTROL_2 / AVS Control 2.
    AvsControl3_t avsControl3;                                              // 0xC : AVS_CONTROL_3 / AVS Control 3.
    uint32_t avsControl4;                                                   // 0x10 : AVS_CONTROL_4 / AVS Control 4.
    uint8_t rsvd14[16];                                                     // 0x14 : rsvd_14 / rsvd_14
    AvsAlternativeVoltageLimitSet1_t avsAlternativeVoltageLimitSet1;        // 0x24 : AVS_VSET1_LIMIT / AVS Alternative Voltage Limit Set 1.
    uint32_t avsVset1Target;                                                // 0x28 : AVS_VSET1_TARGET / avs_vset1_target.
    AvsVset2Limit_t avsVset2Limit;                                          // 0x2C : AVS_VSET2_LIMIT / avs_vset2_limit.
    uint32_t avsVset2Target;                                                // 0x30 : AVS_VSET2_TARGET / avs_vset2_target.
    AvsVset2Limit_t avsVset3Limit;                                          // 0x34 : AVS_VSET3_LIMIT / avs_vset3_limit.
    AvsVset3Target_t avsVset3Target;                                        // 0x38 : AVS_VSET3_TARGET / avs_vset3_target.
    AvsMonitor0_t avsMonitor0;                                              // 0x3C : AVS_MONITOR_0 / AVS Monitor 0.
    AvsMonitor1_t avsMonitor1;                                              // 0x40 : AVS_MONITOR_1 / AVS Monitor 1.
    AvsMonitor2_t avsMonitor2;                                              // 0x44 : AVS_MONITOR_2 / AVS Monitor 2.
    uint8_t rsvd48[12];                                                     // 0x48 : rsvd_48 / rsvd_48
    AvsIntr_t avsIntr;                                                      // 0x54 : AVS_INTERRUPT / AVS Interrupt.
} AdaptiveVoltageScalingAvs_t;

COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsControl0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,speedTargetControl)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsControl2)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsControl3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsControl4)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsAlternativeVoltageLimitSet1)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsVset1Target)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsVset2Target)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsVset3Target)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsMonitor0)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsMonitor1)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsMonitor2)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(AdaptiveVoltageScalingAvs_t,avsIntr)==0x54,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile AdaptiveVoltageScalingAvs_t rAvs; ///< 0x10115800
