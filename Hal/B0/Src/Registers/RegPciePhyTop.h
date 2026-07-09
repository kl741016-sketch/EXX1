#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.3.3.788f7e5
//
//! @file
//! @brief  Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//COMPHY_32G_PIPE5_X2_1P2V_12FFC_R2p0_RegMidas Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_MCU_INT_LANE0           :1;      ///<BIT [0] SET_MCU_INT_LANE0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} McuCmnControlRegister1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_EQ_16G_FS_LANE_5_0      :6;      ///<BIT [5:0] CFG_EQ_16G_FS_LANE_5_0
        uint32_t CFG_EQ_16G_LF_LANE_5_0      :6;      ///<BIT [11:6] CFG_EQ_16G_LF_LANE_5_0
        uint32_t CFG_PRESET_INDEX_SEL_LANE   :1;      ///<BIT [12] CFG_PRESET_INDEX_SEL_LANE
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} LaneEqualization16gCfg0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t VTH_TXIMPCAL_2_0            :3;      ///<BIT [4:2] VTH_TXIMPCAL_2_0
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} CommonAnalogRegister129_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LOCAL_STATUS_BITS_LANE_15_0 :16;     ///<BIT [15:0] LOCAL_STATUS_BITS_LANE_15_0
        uint32_t LOCAL_CTRL_BITS_LANE_15_0   :16;     ///<BIT [31:16] LOCAL_CTRL_BITS_LANE_15_0
    } b;
} DmeEncoderRegister1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] rsvd_0_12
        uint32_t STATUS_DET_TIMEOUT_ISR_LANE :1;      ///<BIT [13] STATUS_DET_TIMEOUT_ISR_LANE
        uint32_t TRX_TRAIN_TIMEOUT_ISR_LANE  :1;      ///<BIT [14] TRX_TRAIN_TIMEOUT_ISR_LANE
        uint32_t FRAME_DET_TIMEOUT_ISR_LANE  :1;      ///<BIT [15] FRAME_DET_TIMEOUT_ISR_LANE
        uint32_t REMOTE_BALANCE_ERR_ISR_LANE :1;      ///<BIT [16] REMOTE_BALANCE_ERR_ISR_LANE
        uint32_t DME_DEC_ERROR_ISR_LANE      :1;      ///<BIT [17] DME_DEC_ERROR_ISR_LANE
        uint32_t RSVD_18_20                  :3;      ///<BIT [20:18] rsvd_18_20
        uint32_t REMOTE_ERROR_VALID_ISR_LANE :1;      ///<BIT [21] REMOTE_ERROR_VALID_ISR_LANE
        uint32_t REMOTE_TX_INIT_ISR_LANE     :1;      ///<BIT [22] REMOTE_TX_INIT_ISR_LANE
        uint32_t REMOTE_TRAIN_COMP_ISR_LANE  :1;      ///<BIT [23] REMOTE_TRAIN_COMP_ISR_LANE
        uint32_t LOCAL_TX_INIT_ISR_LANE      :1;      ///<BIT [24] LOCAL_TX_INIT_ISR_LANE
        uint32_t LOCAL_TRAIN_COMP_ISR_LANE   :1;      ///<BIT [25] LOCAL_TRAIN_COMP_ISR_LANE
        uint32_t LOCAL_ERROR_VALID_ISR_LANE  :1;      ///<BIT [26] LOCAL_ERROR_VALID_ISR_LANE
        uint32_t LOCAL_STATUS_VALID_ISR_LANE :1;      ///<BIT [27] LOCAL_STATUS_VALID_ISR_LANE
        uint32_t LOCAL_CTRL_VALID_ISR_LANE   :1;      ///<BIT [28] LOCAL_CTRL_VALID_ISR_LANE
        uint32_t LOCAL_FIELD_DONE_ISR_LANE   :1;      ///<BIT [29] LOCAL_FIELD_DONE_ISR_LANE
        uint32_t TX_TRAIN_COMPLETE_ISR_LANE  :1;      ///<BIT [30] TX_TRAIN_COMPLETE_ISR_LANE
        uint32_t RX_TRAIN_COMPLETE_ISR_LANE  :1;      ///<BIT [31] RX_TRAIN_COMPLETE_ISR_LANE
    } b;
} IntrRegister0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F0_D_P_O_SM_LANE_5_0    :6;      ///<BIT [5:0] DFE_F0_D_P_O_SM_LANE_5_0
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} DfeTapSignMagnitudeReadbackOdd0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIG_INT_RSVD0_15_0          :16;     ///<BIT [15:0] DIG_INT_RSVD0_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CommonTest0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F7_O_SM_LANE_4_0        :5;      ///<BIT [4:0] DFE_F7_O_SM_LANE_4_0
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t DFE_F8_O_SM_LANE_4_0        :5;      ///<BIT [12:8] DFE_F8_O_SM_LANE_4_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t DFE_F9_O_SM_LANE_4_0        :5;      ///<BIT [20:16] DFE_F9_O_SM_LANE_4_0
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t DFE_F10_O_SM_LANE_4_0       :5;      ///<BIT [28:24] DFE_F10_O_SM_LANE_4_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DfeTapSignMagnitudeReadbackOdd4_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t SQ_THRESH_LANE_5_0          :6;      ///<BIT [7:2] SQ_THRESH_LANE_5_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AnalogRegister4_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t SLEWCTRL1_LANE_1_0          :2;      ///<BIT [3:2] SLEWCTRL1_LANE_1_0
        uint32_t SLEWCTRL0_LANE_1_0          :2;      ///<BIT [5:4] SLEWCTRL0_LANE_1_0
        uint32_t SLEWRATE_EN_LANE_1_0        :2;      ///<BIT [7:6] SLEWRATE_EN_LANE_1_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AnalogRegister19_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t TX_TXCLK_ALIGN_EN_LANE      :1;      ///<BIT [1] TX_TXCLK_ALIGN_EN_LANE
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} AnalogRegister25_t;

/// @brief 0x208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t PU_LB_DLY_LANE              :1;      ///<BIT [2] PU_LB_DLY_LANE
        uint32_t PU_LB_LANE                  :1;      ///<BIT [3] PU_LB_LANE
        uint32_t FFE_DATA_RATE_LANE_3_0      :4;      ///<BIT [7:4] FFE_DATA_RATE_LANE_3_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AnalogRegister130_t;

/// @brief 0x214
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t SQ_THRESH_CAL_EN_LANE       :1;      ///<BIT [2] SQ_THRESH_CAL_EN_LANE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} AnalogRegister133_t;

/// @brief 0x244
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t LOCAL_ANA_TX2RX_LPBK_EN_LANE :1;      ///<BIT [6] LOCAL_ANA_TX2RX_LPBK_EN_LANE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} AnalogRegister145_t;

/// @brief 0x2000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t BEACON_EN_DELAY_LANE_1_0    :2;      ///<BIT [5:4] BEACON_EN_DELAY_LANE_1_0
        uint32_t RSVD_6_19                   :14;     ///<BIT [19:6] rsvd_6_19
        uint32_t PLL_READY_TX_LANE           :1;      ///<BIT [20] PLL_READY_TX_LANE
        uint32_t RSVD_21_22                  :2;      ///<BIT [22:21] rsvd_21_22
        uint32_t ANA_IDLE_SYNC_EN_LANE       :1;      ///<BIT [23] ANA_IDLE_SYNC_EN_LANE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} PowerControlTxLaneRegister1_t;

/// @brief 0x2004
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_INI_LANE_7_0            :8;      ///<BIT [7:0] CNT_INI_LANE_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} PowerControlTxLaneRegister2_t;

/// @brief 0x2008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PU_TX_FM_REG_LANE           :1;      ///<BIT [0] PU_TX_FM_REG_LANE
        uint32_t PU_TX_LANE                  :1;      ///<BIT [1] PU_TX_LANE
        uint32_t PU_PLL_FM_REG_LANE          :1;      ///<BIT [2] PU_PLL_FM_REG_LANE
        uint32_t PU_PLL_LANE                 :1;      ///<BIT [3] PU_PLL_LANE
        uint32_t RSVD_4_26                   :23;     ///<BIT [26:4] rsvd_4_26
        uint32_t PHY_GEN_TX_FM_REG_LANE      :1;      ///<BIT [27] PHY_GEN_TX_FM_REG_LANE
        uint32_t PHY_GEN_TX_LANE_3_0         :4;      ///<BIT [31:28] PHY_GEN_TX_LANE_3_0
    } b;
} InputInterfaceTxLaneReg0_t;

/// @brief 0x200C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t SSC_EN_FM_REG_LANE          :1;      ///<BIT [1] SSC_EN_FM_REG_LANE
        uint32_t SSC_EN_LANE                 :1;      ///<BIT [2] SSC_EN_LANE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} InputInterfaceTxLaneReg1_t;

/// @brief 0x2010
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_4                    :5;      ///<BIT [4:0] rsvd_0_4
        uint32_t TX_TRAIN_ENABLE_LANE        :1;      ///<BIT [5] TX_TRAIN_ENABLE_LANE
        uint32_t TX_TRAIN_ENABLE_FM_REG_LANE :1;      ///<BIT [6] TX_TRAIN_ENABLE_FM_REG_LANE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} InputInterfaceTxLaneReg2_t;

/// @brief 0x2014
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_17                   :18;     ///<BIT [17:0] rsvd_0_17
        uint32_t TX_IDLE_LANE                :1;      ///<BIT [18] TX_IDLE_LANE
        uint32_t RSVD_19_22                  :4;      ///<BIT [22:19] rsvd_19_22
        uint32_t REPEAT_MODE_EN_LANE         :1;      ///<BIT [23] REPEAT_MODE_EN_LANE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} InputInterfaceTxLaneReg3_t;

/// @brief 0x2020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_27                   :28;     ///<BIT [27:0] rsvd_0_27
        uint32_t REFCLK_ON_DCLK_DIS_LANE     :1;      ///<BIT [28] REFCLK_ON_DCLK_DIS_LANE
        uint32_t RSVD_29                     :1;      ///<BIT [29] rsvd_29
        uint32_t TXDCLK_4X_EN_LANE           :1;      ///<BIT [30] TXDCLK_4X_EN_LANE
        uint32_t TXDCLK_NT_EN_LANE           :1;      ///<BIT [31] TXDCLK_NT_EN_LANE
    } b;
} ClockGenTxLaneReg1_t;

/// @brief 0x2024
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t TXDATA_LATENCY_REDUCE_EN_LANE :1;      ///<BIT [16] TXDATA_LATENCY_REDUCE_EN_LANE
        uint32_t RSVD_17_29                  :13;     ///<BIT [29:17] rsvd_17_29
        uint32_t TXD_INV_LANE                :1;      ///<BIT [30] TXD_INV_LANE
        uint32_t LOCAL_DIG_RX2TX_LPBK_EN_LANE :1;      ///<BIT [31] LOCAL_DIG_RX2TX_LPBK_EN_LANE
    } b;
} TxClockAndDataSpeedConvert_t;

/// @brief 0x2030
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t REF1M_GEN_DIV_LANE_7_0      :8;      ///<BIT [15:8] REF1M_GEN_DIV_LANE_7_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SpeedControlTxLaneRegister1_t;

/// @brief 0x2034
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_30                   :31;     ///<BIT [30:0] rsvd_0_30
        uint32_t TX_SEL_BITS_LANE            :1;      ///<BIT [31] TX_SEL_BITS_LANE
    } b;
} TxSystemLaneReg_t;

/// @brief 0x205C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t TESTBUS_SEL_LO0_LANE_5_0    :6;      ///<BIT [13:8] TESTBUS_SEL_LO0_LANE_5_0
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t TESTBUS_SEL_HI0_LANE_5_0    :6;      ///<BIT [29:24] TESTBUS_SEL_HI0_LANE_5_0
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} TestBusControlRegister_t;

/// @brief 0x2100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_18                   :19;     ///<BIT [18:0] rsvd_0_18
        uint32_t RX_INIT_DONE_LANE           :1;      ///<BIT [19] RX_INIT_DONE_LANE
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t PLL_READY_RX_LANE           :1;      ///<BIT [24] PLL_READY_RX_LANE
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} PowerControlRxLaneRegister1_t;

/// @brief 0x2104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_30                   :31;     ///<BIT [30:0] rsvd_0_30
        uint32_t RX_SEL_BITS_LANE            :1;      ///<BIT [31] RX_SEL_BITS_LANE
    } b;
} RxSystemLane_t;

/// @brief 0x2108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_26                   :27;     ///<BIT [26:0] rsvd_0_26
        uint32_t PHY_GEN_RX_FM_REG_LANE      :1;      ///<BIT [27] PHY_GEN_RX_FM_REG_LANE
        uint32_t PHY_GEN_RX_LANE_3_0         :4;      ///<BIT [31:28] PHY_GEN_RX_LANE_3_0
    } b;
} InputInterfaceRegisterForRxLane0_t;

/// @brief 0x210C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t RX_TRAIN_ENABLE_FM_REG_LANE :1;      ///<BIT [2] RX_TRAIN_ENABLE_FM_REG_LANE
        uint32_t RX_TRAIN_ENABLE_LANE        :1;      ///<BIT [3] RX_TRAIN_ENABLE_LANE
        uint32_t RSVD_4_6                    :3;      ///<BIT [6:4] rsvd_4_6
        uint32_t RX_INIT_LANE                :1;      ///<BIT [7] RX_INIT_LANE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} InputInterfaceRegisterForRxLane1_t;

/// @brief 0x2110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t PU_RX_LANE                  :1;      ///<BIT [8] PU_RX_LANE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} InputInterfaceRegisterForRxLane2_t;

/// @brief 0x211C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RXDCLK_4X_EN_LANE           :1;      ///<BIT [0] RXDCLK_4X_EN_LANE
        uint32_t RXDCLK_NT_EN_LANE           :1;      ///<BIT [1] RXDCLK_NT_EN_LANE
        uint32_t RXDCLK_25M_EN_LANE          :1;      ///<BIT [2] RXDCLK_25M_EN_LANE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} ClockGenRxLaneReg1_t;

/// @brief 0x2120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t FRAME_LOCK_SEL_LANE         :1;      ///<BIT [3] FRAME_LOCK_SEL_LANE
        uint32_t RSVD_4_8                    :5;      ///<BIT [8:4] rsvd_4_8
        uint32_t SYNC_MASK_LANE_9_0          :10;     ///<BIT [18:9] SYNC_MASK_LANE_9_0
        uint32_t SYNC_CHAR_LANE_9_0          :10;     ///<BIT [28:19] SYNC_CHAR_LANE_9_0
        uint32_t SYNC_POL_LANE               :1;      ///<BIT [29] SYNC_POL_LANE
        uint32_t RSVD_30                     :1;      ///<BIT [30] rsvd_30
        uint32_t SYNC_DET_EN_LANE            :1;      ///<BIT [31] SYNC_DET_EN_LANE
    } b;
} FrameSyncDetectionReg0_t;

/// @brief 0x2124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRAIN_PAT_NUM_LANE_9_0      :10;     ///<BIT [9:0] TRAIN_PAT_NUM_LANE_9_0
        uint32_t RSVD_10_18                  :9;      ///<BIT [18:10] rsvd_10_18
        uint32_t FRAME_FOUND_LANE            :1;      ///<BIT [19] FRAME_FOUND_LANE
        uint32_t SYNC_FOUND_LANE             :1;      ///<BIT [20] SYNC_FOUND_LANE
        uint32_t RSVD_21                     :1;      ///<BIT [21] rsvd_21
        uint32_t ALIGN_STAT_RD_REQ_LANE      :1;      ///<BIT [22] ALIGN_STAT_RD_REQ_LANE
        uint32_t FRAME_DET_MODE_LANE         :1;      ///<BIT [23] FRAME_DET_MODE_LANE
        uint32_t FRAME_REALIGN_MODE_LANE     :1;      ///<BIT [24] FRAME_REALIGN_MODE_LANE
        uint32_t RSVD_25                     :1;      ///<BIT [25] rsvd_25
        uint32_t BAD_MARKER_NUM_LANE_2_0     :3;      ///<BIT [28:26] BAD_MARKER_NUM_LANE_2_0
        uint32_t GOOD_MARKER_NUM_LANE_2_0    :3;      ///<BIT [31:29] GOOD_MARKER_NUM_LANE_2_0
    } b;
} FrameSyncDetectionReg1_t;

/// @brief 0x213C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_29                   :30;     ///<BIT [29:0] rsvd_0_29
        uint32_t CDR_LOCK_LANE               :1;      ///<BIT [30] CDR_LOCK_LANE
        uint32_t CDR_LOCK_MODE_LANE          :1;      ///<BIT [31] CDR_LOCK_MODE_LANE
    } b;
} CdrLockDetection_t;

/// @brief 0x2148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_27                   :28;     ///<BIT [27:0] rsvd_0_27
        uint32_t RXDATA_LATENCY_REDUCE_EN_LANE :1;      ///<BIT [28] RXDATA_LATENCY_REDUCE_EN_LANE
        uint32_t RXD_INV_LANE                :1;      ///<BIT [29] RXD_INV_LANE
        uint32_t DET_BYPASS_LANE             :1;      ///<BIT [30] DET_BYPASS_LANE
        uint32_t LOCAL_DIG_TX2RX_LPBK_EN_LANE :1;      ///<BIT [31] LOCAL_DIG_TX2RX_LPBK_EN_LANE
    } b;
} RxDataPathRegiser_t;

/// @brief 0x2160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] rsvd_0_12
        uint32_t DTL_SQ_DET_EN_LANE          :1;      ///<BIT [13] DTL_SQ_DET_EN_LANE
        uint32_t DTL_FLOOP_EN_LANE           :1;      ///<BIT [14] DTL_FLOOP_EN_LANE
        uint32_t SSC_DSPREAD_RX_LANE         :1;      ///<BIT [15] SSC_DSPREAD_RX_LANE
        uint32_t RX_FOFFSET_RD_REQ_LANE      :1;      ///<BIT [16] RX_FOFFSET_RD_REQ_LANE
        uint32_t RSVD_17_20                  :4;      ///<BIT [20:17] rsvd_17_20
        uint32_t DTL_CLAMPING_RATIO_NEG_LANE_1_0 :2;      ///<BIT [22:21] DTL_CLAMPING_RATIO_NEG_LANE_1_0
        uint32_t DTL_CLAMPING_SCALE_LANE     :1;      ///<BIT [23] DTL_CLAMPING_SCALE_LANE
        uint32_t DTL_CLAMPING_SEL_LANE_2_0   :3;      ///<BIT [26:24] DTL_CLAMPING_SEL_LANE_2_0
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} DtlRelatedRegister0_t;

/// @brief 0x2164
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] rsvd_0_9
        uint32_t RX_SELMUFI_LANE_2_0         :3;      ///<BIT [12:10] RX_SELMUFI_LANE_2_0
        uint32_t RX_SELMUFF_LANE_2_0         :3;      ///<BIT [15:13] RX_SELMUFF_LANE_2_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DtlRelatedRegister1_t;

/// @brief 0x2168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_18                   :19;     ///<BIT [18:0] rsvd_0_18
        uint32_t RX_FOFFSET_DISABLE_LANE     :1;      ///<BIT [19] RX_FOFFSET_DISABLE_LANE
        uint32_t DTL_STEP_MODE_LANE          :1;      ///<BIT [20] DTL_STEP_MODE_LANE
        uint32_t RX_FOFFSET_RD_LANE_9_0      :10;     ///<BIT [30:21] RX_FOFFSET_RD_LANE_9_0
        uint32_t RX_FOFFSET_RDY_LANE         :1;      ///<BIT [31] RX_FOFFSET_RDY_LANE
    } b;
} DtlRelatedRegister2_t;

/// @brief 0x2170
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_DEGLITCH_WIDTH_P_LANE_3_0 :4;      ///<BIT [3:0] SQ_DEGLITCH_WIDTH_P_LANE_3_0
        uint32_t SQ_DEGLITCH_WIDTH_N_LANE_3_0 :4;      ///<BIT [7:4] SQ_DEGLITCH_WIDTH_N_LANE_3_0
        uint32_t SQ_DEGLITCH_EN_LANE         :1;      ///<BIT [8] SQ_DEGLITCH_EN_LANE
        uint32_t RSVD_9_10                   :2;      ///<BIT [10:9] rsvd_9_10
        uint32_t INT_SQ_LPF_EN_LANE          :1;      ///<BIT [11] INT_SQ_LPF_EN_LANE
        uint32_t SQ_LPF_EN_LANE              :1;      ///<BIT [12] SQ_LPF_EN_LANE
        uint32_t SQ_GATE_RXDATA_EN_LANE      :1;      ///<BIT [13] SQ_GATE_RXDATA_EN_LANE
        uint32_t PIN_RX_SQ_OUT_LPF_RD_LANE   :1;      ///<BIT [14] PIN_RX_SQ_OUT_LPF_RD_LANE
        uint32_t PIN_RX_SQ_OUT_RD_LANE       :1;      ///<BIT [15] PIN_RX_SQ_OUT_RD_LANE
        uint32_t SQ_LPF_LANE_15_0            :16;     ///<BIT [31:16] SQ_LPF_LANE_15_0
    } b;
} SquelchGlitchFilterControl_t;

/// @brief 0x2200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCU_ID_LANE_7_0             :8;      ///<BIT [7:0] MCU_ID_LANE_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} McuControlRegister_t;

/// @brief 0x2210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SFT_RST_NO_REG_LANE         :1;      ///<BIT [0] SFT_RST_NO_REG_LANE
        uint32_t SFT_RST_NO_REG_FM_REG_LANE  :1;      ///<BIT [1] SFT_RST_NO_REG_FM_REG_LANE
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t INIT_DONE_LANE              :1;      ///<BIT [4] INIT_DONE_LANE
        uint32_t RESET_CORE_FM_PIPE_LANE     :1;      ///<BIT [5] RESET_CORE_FM_PIPE_LANE
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} LaneSystemControl_t;

/// @brief 0x2294
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t XDATA_ECC_1ERR_LANE         :1;      ///<BIT [4] XDATA_ECC_1ERR_LANE
        uint32_t CACHE_ECC_1ERR_LANE         :1;      ///<BIT [5] CACHE_ECC_1ERR_LANE
        uint32_t IRAM_ECC_1ERR_LANE          :1;      ///<BIT [6] IRAM_ECC_1ERR_LANE
        uint32_t XDATA_ECC_2ERR_LANE         :1;      ///<BIT [7] XDATA_ECC_2ERR_LANE
        uint32_t CACHE_ECC_2ERR_LANE         :1;      ///<BIT [8] CACHE_ECC_2ERR_LANE
        uint32_t IRAM_ECC_2ERR_LANE          :1;      ///<BIT [9] IRAM_ECC_2ERR_LANE
        uint32_t XDATA_ECC_1ERR_ENABLE_LANE  :1;      ///<BIT [10] XDATA_ECC_1ERR_ENABLE_LANE
        uint32_t CACHE_ECC_1ERR_ENABLE_LANE  :1;      ///<BIT [11] CACHE_ECC_1ERR_ENABLE_LANE
        uint32_t IRAM_ECC_1ERR_ENABLE_LANE   :1;      ///<BIT [12] IRAM_ECC_1ERR_ENABLE_LANE
        uint32_t XDATA_ECC_2ERR_ENABLE_LANE  :1;      ///<BIT [13] XDATA_ECC_2ERR_ENABLE_LANE
        uint32_t CACHE_ECC_2ERR_ENABLE_LANE  :1;      ///<BIT [14] CACHE_ECC_2ERR_ENABLE_LANE
        uint32_t IRAM_ECC_2ERR_ENABLE_LANE   :1;      ///<BIT [15] IRAM_ECC_2ERR_ENABLE_LANE
        uint32_t XDATA_ECC_1ERR_CLEAR_LANE   :1;      ///<BIT [16] XDATA_ECC_1ERR_CLEAR_LANE
        uint32_t CACHE_ECC_1ERR_CLEAR_LANE   :1;      ///<BIT [17] CACHE_ECC_1ERR_CLEAR_LANE
        uint32_t IRAM_ECC_1ERR_CLEAR_LANE    :1;      ///<BIT [18] IRAM_ECC_1ERR_CLEAR_LANE
        uint32_t XDATA_ECC_2ERR_CLEAR_LANE   :1;      ///<BIT [19] XDATA_ECC_2ERR_CLEAR_LANE
        uint32_t CACHE_ECC_2ERR_CLEAR_LANE   :1;      ///<BIT [20] CACHE_ECC_2ERR_CLEAR_LANE
        uint32_t IRAM_ECC_2ERR_CLEAR_LANE    :1;      ///<BIT [21] IRAM_ECC_2ERR_CLEAR_LANE
        uint32_t XDATA_ECC_1ERR_SET_LANE     :1;      ///<BIT [22] XDATA_ECC_1ERR_SET_LANE
        uint32_t CACHE_ECC_1ERR_SET_LANE     :1;      ///<BIT [23] CACHE_ECC_1ERR_SET_LANE
        uint32_t IRAM_ECC_1ERR_SET_LANE      :1;      ///<BIT [24] IRAM_ECC_1ERR_SET_LANE
        uint32_t XDATA_ECC_2ERR_SET_LANE     :1;      ///<BIT [25] XDATA_ECC_2ERR_SET_LANE
        uint32_t CACHE_ECC_2ERR_SET_LANE     :1;      ///<BIT [26] CACHE_ECC_2ERR_SET_LANE
        uint32_t IRAM_ECC_2ERR_SET_LANE      :1;      ///<BIT [27] IRAM_ECC_2ERR_SET_LANE
        uint32_t XDATA_MEM_CHECKSUM_RESET_LANE :1;      ///<BIT [28] XDATA_MEM_CHECKSUM_RESET_LANE
        uint32_t XDATA_MEM_CHECKSUM_PASS_LANE :1;      ///<BIT [29] XDATA_MEM_CHECKSUM_PASS_LANE
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} LaneMemoryControlRegister1_t;

/// @brief 0x22E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_MCU_REMOTE_REQ_LANE     :1;      ///<BIT [0] PHY_MCU_REMOTE_REQ_LANE
        uint32_t PHY_MCU_REMOTE_ACK_LANE     :1;      ///<BIT [1] PHY_MCU_REMOTE_ACK_LANE
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} McuCommandRegister0_t;

/// @brief 0x22F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XDATA_ECC_ERR_ADDR_LANE_9_0 :10;     ///<BIT [9:0] XDATA_ECC_ERR_ADDR_LANE_9_0
        uint32_t IRAM_ECC_ERR_ADDR_LANE_7_0  :8;      ///<BIT [17:10] IRAM_ECC_ERR_ADDR_LANE_7_0
        uint32_t CACHE_ECC_ERR_ADDR_LANE_7_0 :8;      ///<BIT [25:18] CACHE_ECC_ERR_ADDR_LANE_7_0
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} MemoryLaneEccErrorAddr_t;

/// @brief 0x2300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PT_RST_LANE                 :1;      ///<BIT [0] PT_RST_LANE
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t TX_TRAIN_PAT_SEL_LANE_1_0   :2;      ///<BIT [5:4] TX_TRAIN_PAT_SEL_LANE_1_0
        uint32_t PT_START_RD_LANE            :1;      ///<BIT [6] PT_START_RD_LANE
        uint32_t PT_CNT_RST_LANE             :1;      ///<BIT [7] PT_CNT_RST_LANE
        uint32_t PT_LOCK_CNT_LANE_7_0        :8;      ///<BIT [15:8] PT_LOCK_CNT_LANE_7_0
        uint32_t PT_RX_PATTERN_SEL_LANE_5_0  :6;      ///<BIT [21:16] PT_RX_PATTERN_SEL_LANE_5_0
        uint32_t PT_TX_PATTERN_SEL_LANE_5_0  :6;      ///<BIT [27:22] PT_TX_PATTERN_SEL_LANE_5_0
        uint32_t PT_PHYREADY_FORCE_LANE      :1;      ///<BIT [28] PT_PHYREADY_FORCE_LANE
        uint32_t PT_EN_MODE_LANE_1_0         :2;      ///<BIT [30:29] PT_EN_MODE_LANE_1_0
        uint32_t PT_EN_LANE                  :1;      ///<BIT [31] PT_EN_LANE
    } b;
} Comphy32gPipe5X21p2v12ffcR2p0RegmidasMainControlRegister_t;

/// @brief 0x2304
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_21                   :22;     ///<BIT [21:0] rsvd_0_21
        uint32_t PT_SATA_LONG_LANE           :1;      ///<BIT [22] PT_SATA_LONG_LANE
        uint32_t PT_PRBS_ENC_EN_LANE         :1;      ///<BIT [23] PT_PRBS_ENC_EN_LANE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DetailControlRegister_t;

/// @brief 0x2310
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PT_LOCK_LANE                :1;      ///<BIT [0] PT_LOCK_LANE
        uint32_t PT_PASS_LANE                :1;      ///<BIT [1] PT_PASS_LANE
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] rsvd_2_7
        uint32_t PT_USER_K_CHAR_LANE_7_0     :8;      ///<BIT [15:8] PT_USER_K_CHAR_LANE_7_0
        uint32_t PT_USER_PATTERN_LANE_15_0   :16;     ///<BIT [31:16] PT_USER_PATTERN_LANE_15_0
    } b;
} Comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern2_t;

/// @brief 0x2318
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t PT_CNT_LANE_15_0            :16;     ///<BIT [31:16] PT_CNT_LANE_15_0
    } b;
} PatternCounter1_t;

/// @brief 0x2408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_UPDATE_EN_LANE_15_0     :16;     ///<BIT [15:0] DFE_UPDATE_EN_LANE_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DfeControl2_t;

/// @brief 0x2410
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t DFE_UPDATE_DIS_LANE         :1;      ///<BIT [3] DFE_UPDATE_DIS_LANE
        uint32_t DFE_EN_LANE                 :1;      ///<BIT [4] DFE_EN_LANE
        uint32_t DFE_PAT_DIS_LANE            :1;      ///<BIT [5] DFE_PAT_DIS_LANE
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} DfeAndEomClockResetControl_t;

/// @brief 0x2490
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F7_E_SM_LANE_4_0        :5;      ///<BIT [4:0] DFE_F7_E_SM_LANE_4_0
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t DFE_F8_E_SM_LANE_4_0        :5;      ///<BIT [12:8] DFE_F8_E_SM_LANE_4_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t DFE_F9_E_SM_LANE_4_0        :5;      ///<BIT [20:16] DFE_F9_E_SM_LANE_4_0
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t DFE_F10_E_SM_LANE_4_0       :5;      ///<BIT [28:24] DFE_F10_E_SM_LANE_4_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DfeTapSignMagnitudeReadbackEven4_t;

/// @brief 0x24A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F3_D_P_O_SM_LANE_4_0    :5;      ///<BIT [4:0] DFE_F3_D_P_O_SM_LANE_4_0
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t DFE_F3_S_P_O_SM_LANE_4_0    :5;      ///<BIT [20:16] DFE_F3_S_P_O_SM_LANE_4_0
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DfeTapSignMagnitudeReadbackOdd2_t;

/// @brief 0x24AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F1_O_SM_LANE_5_0        :6;      ///<BIT [5:0] DFE_F1_O_SM_LANE_5_0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t DFE_F4_O_SM_LANE_5_0        :6;      ///<BIT [13:8] DFE_F4_O_SM_LANE_5_0
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DFE_F5_O_SM_LANE_5_0        :6;      ///<BIT [21:16] DFE_F5_O_SM_LANE_5_0
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t DFE_F6_O_SM_LANE_5_0        :6;      ///<BIT [29:24] DFE_F6_O_SM_LANE_5_0
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DfeTapSignMagnitudeReadbackOdd3_t;

/// @brief 0x24B8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_F15_O_SM_LANE_4_0       :5;      ///<BIT [4:0] DFE_F15_O_SM_LANE_4_0
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t DFE_FF0_O_SM_LANE_5_0       :6;      ///<BIT [13:8] DFE_FF0_O_SM_LANE_5_0
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DFE_FF1_O_SM_LANE_5_0       :6;      ///<BIT [21:16] DFE_FF1_O_SM_LANE_5_0
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t DFE_FF2_O_SM_LANE_5_0       :6;      ///<BIT [29:24] DFE_FF2_O_SM_LANE_5_0
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DfeTapSignMagnitudeReadbackOdd6_t;

/// @brief 0x24BC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_FF3_O_SM_LANE_5_0       :6;      ///<BIT [5:0] DFE_FF3_O_SM_LANE_5_0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t DFE_FF4_O_SM_LANE_5_0       :6;      ///<BIT [13:8] DFE_FF4_O_SM_LANE_5_0
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DFE_FF5_O_SM_LANE_5_0       :6;      ///<BIT [21:16] DFE_FF5_O_SM_LANE_5_0
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} DfeTapSignMagnitudeReadbackOdd7_t;

/// @brief 0x2540
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_28                   :29;     ///<BIT [28:0] rsvd_0_28
        uint32_t DFE_SQ_EN_LANE              :1;      ///<BIT [29] DFE_SQ_EN_LANE
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DfeSettlement0_t;

/// @brief 0x2580
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t EOM_CNT_CLR_LANE            :1;      ///<BIT [2] EOM_CNT_CLR_LANE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EomControlReg_t;

/// @brief 0x2600
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t LOCAL_ERR_FIELD_VALID_LANE  :1;      ///<BIT [2] LOCAL_ERR_FIELD_VALID_LANE
        uint32_t LOCAL_TRAIN_COMP_VALID_LANE :1;      ///<BIT [3] LOCAL_TRAIN_COMP_VALID_LANE
        uint32_t LOCAL_TX_INIT_VALID_LANE    :1;      ///<BIT [4] LOCAL_TX_INIT_VALID_LANE
        uint32_t LOCAL_FIELD_VALID_LANE      :1;      ///<BIT [5] LOCAL_FIELD_VALID_LANE
        uint32_t LOCAL_ERROR_EN_LANE         :1;      ///<BIT [6] LOCAL_ERROR_EN_LANE
        uint32_t LOCAL_BALANCE_CAL_EN_LANE   :1;      ///<BIT [7] LOCAL_BALANCE_CAL_EN_LANE
        uint32_t LOCAL_RD_REQ_LANE           :1;      ///<BIT [8] LOCAL_RD_REQ_LANE
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t ETHERNET_MODE_LANE          :1;      ///<BIT [16] ETHERNET_MODE_LANE
        uint32_t DME_ENC_EN_LANE             :1;      ///<BIT [17] DME_ENC_EN_LANE
        uint32_t RSVD_18_20                  :3;      ///<BIT [20:18] rsvd_18_20
        uint32_t LOCAL_CTRL_FIELD_FORCE_LANE :1;      ///<BIT [21] LOCAL_CTRL_FIELD_FORCE_LANE
        uint32_t LOCAL_STATUS_FIELD_FORCE_LANE :1;      ///<BIT [22] LOCAL_STATUS_FIELD_FORCE_LANE
        uint32_t LOCAL_ERR_FIELD_FORCE_LANE  :1;      ///<BIT [23] LOCAL_ERR_FIELD_FORCE_LANE
        uint32_t LOCAL_TRAIN_COMP_FORCE_LANE :1;      ///<BIT [24] LOCAL_TRAIN_COMP_FORCE_LANE
        uint32_t LOCAL_TX_INIT_FORCE_LANE    :1;      ///<BIT [25] LOCAL_TX_INIT_FORCE_LANE
        uint32_t LOCAL_FIELD_FORCE_LANE      :1;      ///<BIT [26] LOCAL_FIELD_FORCE_LANE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} DmeEncoderRegister0_t;

/// @brief 0x260C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_22                   :23;     ///<BIT [22:0] rsvd_0_22
        uint32_t REMOTE_RD_REQ_LANE          :1;      ///<BIT [23] REMOTE_RD_REQ_LANE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DmeDecoderRegister0_t;

/// @brief 0x2610
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REMOTE_STATUS_BITS_LANE_15_0 :16;     ///<BIT [15:0] REMOTE_STATUS_BITS_LANE_15_0
        uint32_t REMOTE_CTRL_BITS_LANE_15_0  :16;     ///<BIT [31:16] REMOTE_CTRL_BITS_LANE_15_0
    } b;
} DmeDecoderRegister1_t;

/// @brief 0x2614
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] rsvd_0_9
        uint32_t TRX_TRAIN_TIMEOUT_EN_LANE   :1;      ///<BIT [10] TRX_TRAIN_TIMEOUT_EN_LANE
        uint32_t TX_TRAIN_START_WAIT_TIME_LANE_1_0 :2;      ///<BIT [12:11] TX_TRAIN_START_WAIT_TIME_LANE_1_0
        uint32_t RSVD_13_19                  :7;      ///<BIT [19:13] rsvd_13_19
        uint32_t FRAME_DET_MAX_TIME_LANE_3_0 :4;      ///<BIT [23:20] FRAME_DET_MAX_TIME_LANE_3_0
        uint32_t PATTERN_LOCK_LOST_TIMEOUT_EN_LANE :1;      ///<BIT [24] PATTERN_LOCK_LOST_TIMEOUT_EN_LANE
        uint32_t TX_TRAIN_CHK_INIT_LANE      :1;      ///<BIT [25] TX_TRAIN_CHK_INIT_LANE
        uint32_t RSVD_26                     :1;      ///<BIT [26] rsvd_26
        uint32_t REMOTE_STATUS_RECHK_EN_LANE :1;      ///<BIT [27] REMOTE_STATUS_RECHK_EN_LANE
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} TxTrainingInterfaceRegister0_t;

/// @brief 0x2618
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_TRAIN_TIMER_LANE_15_0    :16;     ///<BIT [15:0] RX_TRAIN_TIMER_LANE_15_0
        uint32_t TRX_TRAIN_TIMER_LANE_15_0   :16;     ///<BIT [31:16] TRX_TRAIN_TIMER_LANE_15_0
    } b;
} TxTrainingInterfaceRegister1_t;

/// @brief 0x261C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t PIN_TX_TRAIN_ERROR_LANE_1_0 :2;      ///<BIT [8:7] PIN_TX_TRAIN_ERROR_LANE_1_0
        uint32_t RSVD_9_13                   :5;      ///<BIT [13:9] rsvd_9_13
        uint32_t LOCAL_CTRL_FM_REG_EN_LANE   :1;      ///<BIT [14] LOCAL_CTRL_FM_REG_EN_LANE
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} TxTrainingInterfaceRegister2_t;

/// @brief 0x2620
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRX_TRAIN_TIMEOUT_LANE      :1;      ///<BIT [0] TRX_TRAIN_TIMEOUT_LANE
        uint32_t TX_TRAIN_ERROR_RD_LANE_1_0  :2;      ///<BIT [2:1] TX_TRAIN_ERROR_RD_LANE_1_0
        uint32_t RX_TRAIN_FAILED_RD_LANE     :1;      ///<BIT [3] RX_TRAIN_FAILED_RD_LANE
        uint32_t RX_TRAIN_COMPLETE_RD_LANE   :1;      ///<BIT [4] RX_TRAIN_COMPLETE_RD_LANE
        uint32_t TX_TRAIN_FAILED_RD_LANE     :1;      ///<BIT [5] TX_TRAIN_FAILED_RD_LANE
        uint32_t TX_TRAIN_COMPLETE_RD_LANE   :1;      ///<BIT [6] TX_TRAIN_COMPLETE_RD_LANE
        uint32_t LOCAL_TRAIN_COMP_RD_LANE    :1;      ///<BIT [7] LOCAL_TRAIN_COMP_RD_LANE
        uint32_t REMOTE_TRAIN_COMP_RD_LANE   :1;      ///<BIT [8] REMOTE_TRAIN_COMP_RD_LANE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} TxTrainingInterfaceRegister3_t;

/// @brief 0x2624
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] rsvd_0_8
        uint32_t TX_TRAIN_PAT_TOGGLE_LANE    :1;      ///<BIT [9] TX_TRAIN_PAT_TOGGLE_LANE
        uint32_t TX_TRAIN_PAT_MODE_LANE      :1;      ///<BIT [10] TX_TRAIN_PAT_MODE_LANE
        uint32_t TX_TRAIN_PAT_TWO_ZERO_LANE  :1;      ///<BIT [11] TX_TRAIN_PAT_TWO_ZERO_LANE
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} TxTrainingPatternRegister0_t;

/// @brief 0x2628
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_AMP_MAX_LANE_5_0         :6;      ///<BIT [5:0] TX_AMP_MAX_LANE_5_0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t TX_AMP_MIN_LANE_5_0         :6;      ///<BIT [13:8] TX_AMP_MIN_LANE_5_0
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t TX_POWER_MAX_LANE_5_0       :6;      ///<BIT [29:24] TX_POWER_MAX_LANE_5_0
        uint32_t TX_POWER_PROTECT_EN_LANE    :1;      ///<BIT [30] TX_POWER_PROTECT_EN_LANE
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} TxTrainingDriverRegister0_t;

/// @brief 0x262C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] rsvd_0_9
        uint32_t TX_PEAK_PROTECT_EN_LANE     :1;      ///<BIT [10] TX_PEAK_PROTECT_EN_LANE
        uint32_t TX_VMA_PROTECT_EN_LANE      :1;      ///<BIT [11] TX_VMA_PROTECT_EN_LANE
        uint32_t TX_VMA_MIN_LANE_3_0         :4;      ///<BIT [15:12] TX_VMA_MIN_LANE_3_0
        uint32_t TX_EMPH1_MAX_LANE_3_0       :4;      ///<BIT [19:16] TX_EMPH1_MAX_LANE_3_0
        uint32_t TX_EMPH0_MAX_LANE_3_0       :4;      ///<BIT [23:20] TX_EMPH0_MAX_LANE_3_0
        uint32_t TX_EMPH0_MIN_LANE_3_0       :4;      ///<BIT [27:24] TX_EMPH0_MIN_LANE_3_0
        uint32_t TX_EMPH1_MIN_LANE_3_0       :4;      ///<BIT [31:28] TX_EMPH1_MIN_LANE_3_0
    } b;
} TxTrainingDriverRegister1_t;

/// @brief 0x2630
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t TX_COE_FM_PIPE_LANE         :1;      ///<BIT [2] TX_COE_FM_PIPE_LANE
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t LOCAL_TX_PRESET_INDEX_LANE_3_0 :4;      ///<BIT [7:4] LOCAL_TX_PRESET_INDEX_LANE_3_0
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t FM_TRAIN_TX_EMPH1_LANE_3_0  :4;      ///<BIT [19:16] FM_TRAIN_TX_EMPH1_LANE_3_0
        uint32_t FM_TRAIN_TX_EMPH0_LANE_3_0  :4;      ///<BIT [23:20] FM_TRAIN_TX_EMPH0_LANE_3_0
        uint32_t FM_TRAIN_TX_AMP_LANE_5_0    :6;      ///<BIT [29:24] FM_TRAIN_TX_AMP_LANE_5_0
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} TxTrainingDriverRegister2_t;

/// @brief 0x264C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] rsvd_0_9
        uint32_t PCIE_GEN12_SEL_LANE         :1;      ///<BIT [10] PCIE_GEN12_SEL_LANE
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} TxEmphasisControlRegister0_t;

/// @brief 0x2650
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t TX_EM_POST_CTRL_LANE_3_0    :4;      ///<BIT [7:4] TX_EM_POST_CTRL_LANE_3_0
        uint32_t TX_EM_PRE_CTRL_LANE_3_0     :4;      ///<BIT [11:8] TX_EM_PRE_CTRL_LANE_3_0
        uint32_t RSVD_12_30                  :19;     ///<BIT [30:12] rsvd_12_30
        uint32_t TX_EM_CTRL_REG_EN_LANE      :1;      ///<BIT [31] TX_EM_CTRL_REG_EN_LANE
    } b;
} LinkTrainMode0_t;

/// @brief 0x2664
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] rsvd_0_12
        uint32_t STATUS_DET_TIMEOUT_ISR_CLEAR_LANE :1;      ///<BIT [13] STATUS_DET_TIMEOUT_ISR_CLEAR_LANE
        uint32_t TRX_TRAIN_TIMEOUT_ISR_CLEAR_LANE :1;      ///<BIT [14] TRX_TRAIN_TIMEOUT_ISR_CLEAR_LANE
        uint32_t FRAME_DET_TIMEOUT_ISR_CLEAR_LANE :1;      ///<BIT [15] FRAME_DET_TIMEOUT_ISR_CLEAR_LANE
        uint32_t REMOTE_BALANCE_ERR_ISR_CLEAR_LANE :1;      ///<BIT [16] REMOTE_BALANCE_ERR_ISR_CLEAR_LANE
        uint32_t RSVD_17_20                  :4;      ///<BIT [20:17] rsvd_17_20
        uint32_t REMOTE_ERROR_VALID_ISR_CLEAR_LANE :1;      ///<BIT [21] REMOTE_ERROR_VALID_ISR_CLEAR_LANE
        uint32_t REMOTE_TX_INIT_ISR_CLEAR_LANE :1;      ///<BIT [22] REMOTE_TX_INIT_ISR_CLEAR_LANE
        uint32_t REMOTE_TRAIN_COMP_ISR_CLEAR_LANE :1;      ///<BIT [23] REMOTE_TRAIN_COMP_ISR_CLEAR_LANE
        uint32_t LOCAL_TX_INIT_ISR_CLEAR_LANE :1;      ///<BIT [24] LOCAL_TX_INIT_ISR_CLEAR_LANE
        uint32_t LOCAL_TRAIN_COMP_ISR_CLEAR_LANE :1;      ///<BIT [25] LOCAL_TRAIN_COMP_ISR_CLEAR_LANE
        uint32_t LOCAL_ERROR_VALID_ISR_CLEAR_LANE :1;      ///<BIT [26] LOCAL_ERROR_VALID_ISR_CLEAR_LANE
        uint32_t LOCAL_STATUS_VALID_ISR_CLEAR_LANE :1;      ///<BIT [27] LOCAL_STATUS_VALID_ISR_CLEAR_LANE
        uint32_t LOCAL_CTRL_VALID_ISR_CLEAR_LANE :1;      ///<BIT [28] LOCAL_CTRL_VALID_ISR_CLEAR_LANE
        uint32_t LOCAL_FIELD_DONE_ISR_CLEAR_LANE :1;      ///<BIT [29] LOCAL_FIELD_DONE_ISR_CLEAR_LANE
        uint32_t TX_TRAIN_COMPLETE_ISR_CLEAR_LANE :1;      ///<BIT [30] TX_TRAIN_COMPLETE_ISR_CLEAR_LANE
        uint32_t RX_TRAIN_COMPLETE_ISR_CLEAR_LANE :1;      ///<BIT [31] RX_TRAIN_COMPLETE_ISR_CLEAR_LANE
    } b;
} IntrRegister2_t;

/// @brief 0x2678
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_10                   :11;     ///<BIT [10:0] rsvd_0_10
        uint32_t TX_TRAIN_MAX_TIMER_FRAME_LOCK_LANE :1;      ///<BIT [11] TX_TRAIN_MAX_TIMER_FRAME_LOCK_LANE
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t PIN_TX_TRAIN_ENABLE_SEL_LANE :1;      ///<BIT [16] PIN_TX_TRAIN_ENABLE_SEL_LANE
        uint32_t RSVD_17_28                  :12;     ///<BIT [28:17] rsvd_17_28
        uint32_t PIN_TRAIN_COMPLETE_TYPE_LANE :1;      ///<BIT [29] PIN_TRAIN_COMPLETE_TYPE_LANE
        uint32_t RSVD_30                     :1;      ///<BIT [30] rsvd_30
        uint32_t LINK_TRAIN_MODE_LANE        :1;      ///<BIT [31] LINK_TRAIN_MODE_LANE
    } b;
} TxTrainControlLane_t;

/// @brief 0x267C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] rsvd_0_23
        uint32_t TX_PEAK_MAX_LANE_3_0        :4;      ///<BIT [27:24] TX_PEAK_MAX_LANE_3_0
        uint32_t TX_PEAK_MIN_LANE_3_0        :4;      ///<BIT [31:28] TX_PEAK_MIN_LANE_3_0
    } b;
} TxTrainingInterfaceRegister8_t;

/// @brief 0x4000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRD_TXDEEMPH0_LANE          :1;      ///<BIT [0] PRD_TXDEEMPH0_LANE
        uint32_t PRD_TXDEEMPH1_LANE          :1;      ///<BIT [1] PRD_TXDEEMPH1_LANE
        uint32_t PRD_TXMARGIN_LANE_2_0       :3;      ///<BIT [4:2] PRD_TXMARGIN_LANE_2_0
        uint32_t PRD_TXSWING_LANE            :1;      ///<BIT [5] PRD_TXSWING_LANE
        uint32_t CFG_TX_ALIGN_POS_LANE_5_0   :6;      ///<BIT [11:6] CFG_TX_ALIGN_POS_LANE_5_0
        uint32_t RSVD_12                     :1;      ///<BIT [12] rsvd_12
        uint32_t CFG_FAST_SYNCH_LANE         :1;      ///<BIT [13] CFG_FAST_SYNCH_LANE
        uint32_t CFG_FORCE_RXPRESENT_LANE_1_0 :2;      ///<BIT [15:14] CFG_FORCE_RXPRESENT_LANE_1_0
        uint32_t CFG_TXELECIDLE_MODE_LANE    :1;      ///<BIT [16] CFG_TXELECIDLE_MODE_LANE
        uint32_t CFG_GEN1_TXDATA_DLY_LANE_1_0 :2;      ///<BIT [18:17] CFG_GEN1_TXDATA_DLY_LANE_1_0
        uint32_t CFG_GEN2_TXDATA_DLY_LANE_1_0 :2;      ///<BIT [20:19] CFG_GEN2_TXDATA_DLY_LANE_1_0
        uint32_t CFG_ALIGN_IDLE_HIZ_LANE     :1;      ///<BIT [21] CFG_ALIGN_IDLE_HIZ_LANE
        uint32_t CFG_TXDETRX_MODE_LANE       :1;      ///<BIT [22] CFG_TXDETRX_MODE_LANE
        uint32_t CFG_DISABLE_TXDETVAL_LANE   :1;      ///<BIT [23] CFG_DISABLE_TXDETVAL_LANE
        uint32_t CFG_SPD_CHANGE_WAIT_LANE    :1;      ///<BIT [24] CFG_SPD_CHANGE_WAIT_LANE
        uint32_t CFG_USE_MAX_PLL_RATE_LANE   :1;      ///<BIT [25] CFG_USE_MAX_PLL_RATE_LANE
        uint32_t CFG_USE_GEN2_PLL_CAL_LANE   :1;      ///<BIT [26] CFG_USE_GEN2_PLL_CAL_LANE
        uint32_t CFG_USE_GEN3_PLL_CAL_LANE   :1;      ///<BIT [27] CFG_USE_GEN3_PLL_CAL_LANE
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} LaneCfg0_t;

/// @brief 0x4004
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PM_RESET_LANE               :1;      ///<BIT [0] PM_RESET_LANE
        uint32_t PM_PU_PLL_LANE              :1;      ///<BIT [1] PM_PU_PLL_LANE
        uint32_t PM_PU_TX_LANE               :1;      ///<BIT [2] PM_PU_TX_LANE
        uint32_t PM_PU_RX_LANE               :1;      ///<BIT [3] PM_PU_RX_LANE
        uint32_t PM_TX_RATE_SEL_LANE_2_0     :3;      ///<BIT [6:4] PM_TX_RATE_SEL_LANE_2_0
        uint32_t PM_RX_RATE_SEL_LANE_2_0     :3;      ///<BIT [9:7] PM_RX_RATE_SEL_LANE_2_0
        uint32_t PM_RX_INIT_LANE             :1;      ///<BIT [10] PM_RX_INIT_LANE
        uint32_t PM_TX_IDLE_LOZ_LANE         :1;      ///<BIT [11] PM_TX_IDLE_LOZ_LANE
        uint32_t PM_TX_IDLE_HIZ_LANE         :1;      ///<BIT [12] PM_TX_IDLE_HIZ_LANE
        uint32_t PM_TXDETECTRX_EN_LANE       :1;      ///<BIT [13] PM_TXDETECTRX_EN_LANE
        uint32_t PM_PU_IVREF_LANE            :1;      ///<BIT [14] PM_PU_IVREF_LANE
        uint32_t PM_BEACON_TX_EN_LANE        :1;      ///<BIT [15] PM_BEACON_TX_EN_LANE
        uint32_t PM_BEACON_RX_EN_LANE        :1;      ///<BIT [16] PM_BEACON_RX_EN_LANE
        uint32_t PM_TX_VCMHOLD_EN_LANE       :1;      ///<BIT [17] PM_TX_VCMHOLD_EN_LANE
        uint32_t PM_TXDCLK_PCLK_EN_LANE      :1;      ///<BIT [18] PM_TXDCLK_PCLK_EN_LANE
        uint32_t PM_PCLK_DPCLK_EN_LANE       :1;      ///<BIT [19] PM_PCLK_DPCLK_EN_LANE
        uint32_t PM_OSCCLK_PCLK_EN_LANE      :1;      ///<BIT [20] PM_OSCCLK_PCLK_EN_LANE
        uint32_t PM_OSCCLK_AUX_CLK_EN_LANE   :1;      ///<BIT [21] PM_OSCCLK_AUX_CLK_EN_LANE
        uint32_t PM_DP_RST_N_LANE            :1;      ///<BIT [22] PM_DP_RST_N_LANE
        uint32_t PM_ASYNC_RST_N_LANE         :1;      ///<BIT [23] PM_ASYNC_RST_N_LANE
        uint32_t PM_PIPE_64B_LANE            :1;      ///<BIT [24] PM_PIPE_64B_LANE
        uint32_t PM_CLK_REQ_N_LANE           :1;      ///<BIT [25] PM_CLK_REQ_N_LANE
        uint32_t PM_STATE_LANE_5_0           :6;      ///<BIT [31:26] PM_STATE_LANE_5_0
    } b;
} LaneStatus0_t;

/// @brief 0x4008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ANA_DPHY_RXPRESENT_LANE     :1;      ///<BIT [0] ANA_DPHY_RXPRESENT_LANE
        uint32_t ANA_DPHY_SQ_DETECTED_LANE   :1;      ///<BIT [1] ANA_DPHY_SQ_DETECTED_LANE
        uint32_t ANA_DPHY_RX_INIT_DONE_LANE  :1;      ///<BIT [2] ANA_DPHY_RX_INIT_DONE_LANE
        uint32_t ANA_DPHY_TXDETRX_VALID_LANE :1;      ///<BIT [3] ANA_DPHY_TXDETRX_VALID_LANE
        uint32_t ANA_DPHY_PLL_READY_RX_LANE  :1;      ///<BIT [4] ANA_DPHY_PLL_READY_RX_LANE
        uint32_t MAC_PHY_RX_TERMINATION_RD_LANE :1;      ///<BIT [5] MAC_PHY_RX_TERMINATION_RD_LANE
        uint32_t ANA_DPHY_PLL_READY_TX_LANE  :1;      ///<BIT [6] ANA_DPHY_PLL_READY_TX_LANE
        uint32_t PHY_MAC_RXELECIDLE_LANE     :1;      ///<BIT [7] PHY_MAC_RXELECIDLE_LANE
        uint32_t PHY_MAC_RXVALID_LANE        :1;      ///<BIT [8] PHY_MAC_RXVALID_LANE
        uint32_t MAC_PHY_RATE_RD_LANE_2_0    :3;      ///<BIT [11:9] MAC_PHY_RATE_RD_LANE_2_0
        uint32_t MAC_PHY_POWERDOWN_RD_LANE_1_0 :2;      ///<BIT [13:12] MAC_PHY_POWERDOWN_RD_LANE_1_0
        uint32_t MAC_PHY_TXELECIDLE_RD_LANE  :1;      ///<BIT [14] MAC_PHY_TXELECIDLE_RD_LANE
        uint32_t MAC_PHY_TXDETECTRX_LOOPBACK_RD_LANE :1;      ///<BIT [15] MAC_PHY_TXDETECTRX_LOOPBACK_RD_LANE
        uint32_t CFG_BEACON_TX_EN_LANE       :1;      ///<BIT [16] CFG_BEACON_TX_EN_LANE
        uint32_t CFG_BEACON_RX_EN_LANE       :1;      ///<BIT [17] CFG_BEACON_RX_EN_LANE
        uint32_t CFG_BEACON_TXLOZ_WAIT_LANE_3_0 :4;      ///<BIT [21:18] CFG_BEACON_TXLOZ_WAIT_LANE_3_0
        uint32_t CFG_BEACON_MODE_LANE        :1;      ///<BIT [22] CFG_BEACON_MODE_LANE
        uint32_t CFG_IVREF_MODE_LANE         :1;      ///<BIT [23] CFG_IVREF_MODE_LANE
        uint32_t CFG_RXEIDETECT_DLY_LANE_5_0 :6;      ///<BIT [29:24] CFG_RXEIDETECT_DLY_LANE_5_0
        uint32_t CFG_POWER_SETTLE_WAIT_LANE  :1;      ///<BIT [30] CFG_POWER_SETTLE_WAIT_LANE
        uint32_t BEACON_DETECTED_LANE        :1;      ///<BIT [31] BEACON_DETECTED_LANE
    } b;
} LaneCfgAndStatus2_t;

/// @brief 0x400C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_USE_FTS_LOCK_LANE       :1;      ///<BIT [0] CFG_USE_FTS_LOCK_LANE
        uint32_t RSVD_1_4                    :4;      ///<BIT [4:1] rsvd_1_4
        uint32_t CFG_GEN3_TXELECIDLE_DLY_LANE_1_0 :2;      ///<BIT [6:5] CFG_GEN3_TXELECIDLE_DLY_LANE_1_0
        uint32_t CFG_GEN3_TXDATA_DLY_LANE_1_0 :2;      ///<BIT [8:7] CFG_GEN3_TXDATA_DLY_LANE_1_0
        uint32_t RSVD_9_10                   :2;      ///<BIT [10:9] rsvd_9_10
        uint32_t CFG_BLK_ALIGN_CTRL_LANE_1_0 :2;      ///<BIT [12:11] CFG_BLK_ALIGN_CTRL_LANE_1_0
        uint32_t CFG_BLK_ALIGN_CTRL_LANE_2   :1;      ///<BIT [13] CFG_BLK_ALIGN_CTRL_LANE_2
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CFG_ELB_THRESHOLD_LANE_4_0  :5;      ///<BIT [20:16] CFG_ELB_THRESHOLD_LANE_4_0
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} LaneCfg2_t;

/// @brief 0x4010
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_DFE_CTRL_LANE_2_0       :3;      ///<BIT [2:0] CFG_DFE_CTRL_LANE_2_0
        uint32_t CFG_DFE_EN_SEL_LANE         :1;      ///<BIT [3] CFG_DFE_EN_SEL_LANE
        uint32_t CFG_DFE_PAT_SEL_LANE        :1;      ///<BIT [4] CFG_DFE_PAT_SEL_LANE
        uint32_t CFG_DFE_UPDATE_SEL_LANE     :1;      ///<BIT [5] CFG_DFE_UPDATE_SEL_LANE
        uint32_t CFG_DFE_OVERRIDE_LANE       :1;      ///<BIT [6] CFG_DFE_OVERRIDE_LANE
        uint32_t CFG_SSC_CTRL_LANE           :1;      ///<BIT [7] CFG_SSC_CTRL_LANE
        uint32_t CFG_REF_FREF_SEL_LANE_4_0   :5;      ///<BIT [12:8] CFG_REF_FREF_SEL_LANE_4_0
        uint32_t CFG_SRIS_CTRL_LANE          :1;      ///<BIT [13] CFG_SRIS_CTRL_LANE
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CFG_RX_INIT_SEL_LANE        :1;      ///<BIT [16] CFG_RX_INIT_SEL_LANE
        uint32_t CFG_SQ_DET_SEL_LANE         :1;      ///<BIT [17] CFG_SQ_DET_SEL_LANE
        uint32_t CFG_RX_EQ_CTRL_LANE         :1;      ///<BIT [18] CFG_RX_EQ_CTRL_LANE
        uint32_t CFG_RXEIDET_DG_EN_LANE      :1;      ///<BIT [19] CFG_RXEIDET_DG_EN_LANE
        uint32_t CFG_RXEI_DG_WEIGHT_LANE     :1;      ///<BIT [20] CFG_RXEI_DG_WEIGHT_LANE
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} LaneCfg4_t;

/// @brief 0x4014
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PM_STATUS_PCLK_LANE_8_0     :9;      ///<BIT [8:0] PM_STATUS_PCLK_LANE_8_0
        uint32_t PM_RX_TRAIN_ENABLE_LANE     :1;      ///<BIT [9] PM_RX_TRAIN_ENABLE_LANE
        uint32_t PM_PU_SQ_LANE               :1;      ///<BIT [10] PM_PU_SQ_LANE
        uint32_t PM_REFCLK_DIS_LANE          :1;      ///<BIT [11] PM_REFCLK_DIS_LANE
        uint32_t ANA_REFCLK_DIS_ACK_LANE     :1;      ///<BIT [12] ANA_REFCLK_DIS_ACK_LANE
        uint32_t PM_REFCLK_VALID_LANE        :1;      ///<BIT [13] PM_REFCLK_VALID_LANE
        uint32_t PM_RX_HIZ_LANE              :1;      ///<BIT [14] PM_RX_HIZ_LANE
        uint32_t MAC_PHY_TXCOMPLIANCE_RD_LANE :1;      ///<BIT [15] MAC_PHY_TXCOMPLIANCE_RD_LANE
        uint32_t CFG_TXCMN_DIS_DLY_LANE_5_0  :6;      ///<BIT [21:16] CFG_TXCMN_DIS_DLY_LANE_5_0
        uint32_t CFG_DELAY_TDR_PHYST_LANE    :1;      ///<BIT [22] CFG_DELAY_TDR_PHYST_LANE
        uint32_t CFG_DELAY_P12_PHYST_LANE    :1;      ///<BIT [23] CFG_DELAY_P12_PHYST_LANE
        uint32_t CFG_HIZ_CAL_WAIT_LANE_3_0   :4;      ///<BIT [27:24] CFG_HIZ_CAL_WAIT_LANE_3_0
        uint32_t CFG_HIZ_CAL_TIMER_EN_LANE   :1;      ///<BIT [28] CFG_HIZ_CAL_TIMER_EN_LANE
        uint32_t CFG_P0S_IDLE_HIZ_DIS_LANE   :1;      ///<BIT [29] CFG_P0S_IDLE_HIZ_DIS_LANE
        uint32_t CFG_P1_WAKEUP_LANE          :1;      ///<BIT [30] CFG_P1_WAKEUP_LANE
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} LaneCfgAndStatus3_t;

/// @brief 0x4018
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t PHY_MAC_PHYSTATUS_LANE      :1;      ///<BIT [8] PHY_MAC_PHYSTATUS_LANE
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t MODE_PIE8_IF_LANE           :1;      ///<BIT [16] MODE_PIE8_IF_LANE
        uint32_t RSVD_17_25                  :9;      ///<BIT [25:17] rsvd_17_25
        uint32_t MODE_PIE8_EQ_LANE           :1;      ///<BIT [26] MODE_PIE8_EQ_LANE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} LanePie8DatapathCfg0_t;

/// @brief 0x4024
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t CFG_EQ_FS_LANE_5_0          :6;      ///<BIT [21:16] CFG_EQ_FS_LANE_5_0
        uint32_t CFG_EQ_LF_LANE_5_0          :6;      ///<BIT [27:22] CFG_EQ_LF_LANE_5_0
        uint32_t CFG_PHY_RC_EP_LANE          :1;      ///<BIT [28] CFG_PHY_RC_EP_LANE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} LaneEqualizationCfg0_t;

/// @brief 0x4028
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t CFG_UPDATE_POLARITY_LANE    :1;      ///<BIT [12] CFG_UPDATE_POLARITY_LANE
        uint32_t RSVD_13_29                  :17;     ///<BIT [29:13] rsvd_13_29
        uint32_t CFG_EQ_BUNDLE_DIS_LANE      :1;      ///<BIT [30] CFG_EQ_BUNDLE_DIS_LANE
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} LaneEqualizationCfg1_t;

/// @brief 0x4050
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t CFG_TX_MARGIN_EN_LANE       :1;      ///<BIT [12] CFG_TX_MARGIN_EN_LANE
        uint32_t CFG_TX_SWING_EN_LANE        :1;      ///<BIT [13] CFG_TX_SWING_EN_LANE
        uint32_t RSVD_14_30                  :17;     ///<BIT [30:14] rsvd_14_30
        uint32_t CFG_LINK_TRAIN_CTRL_LANE    :1;      ///<BIT [31] CFG_LINK_TRAIN_CTRL_LANE
    } b;
} LaneEqualizationCoefficientMaxSetting0_t;

/// @brief 0x4054
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t CFG_INVALID_REQ_SEL_LANE    :1;      ///<BIT [8] CFG_INVALID_REQ_SEL_LANE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} LaneEqualizationRemoteSetting_t;

/// @brief 0x4200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUB_REVISION_LANE_7_0       :8;      ///<BIT [7:0] SUB_REVISION_LANE_7_0
        uint32_t MAIN_REVISION_LANE_7_0      :8;      ///<BIT [15:8] MAIN_REVISION_LANE_7_0
        uint32_t PIPE_SFT_RESET_LANE         :1;      ///<BIT [16] PIPE_SFT_RESET_LANE
        uint32_t REG_RESET_LANE              :1;      ///<BIT [17] REG_RESET_LANE
        uint32_t MODE_MIXED_DW_DF_LANE       :1;      ///<BIT [18] MODE_MIXED_DW_DF_LANE
        uint32_t MODE_PIPE_WIDTH_32_LANE     :1;      ///<BIT [19] MODE_PIPE_WIDTH_32_LANE
        uint32_t MODE_REFDIV_LANE_1_0        :2;      ///<BIT [21:20] MODE_REFDIV_LANE_1_0
        uint32_t MODE_CORE_CLK_CTRL_LANE     :1;      ///<BIT [22] MODE_CORE_CLK_CTRL_LANE
        uint32_t MODE_MULTICAST_LANE         :1;      ///<BIT [23] MODE_MULTICAST_LANE
        uint32_t PHY_RESET_LANE              :1;      ///<BIT [24] PHY_RESET_LANE
        uint32_t MODE_CORE_CLK_FREQ_SEL_LANE :1;      ///<BIT [25] MODE_CORE_CLK_FREQ_SEL_LANE
        uint32_t MODE_P3_OSC_PCLK_EN_LANE    :1;      ///<BIT [26] MODE_P3_OSC_PCLK_EN_LANE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} ResetAndClockControl_t;

/// @brief 0x4204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MODE_BIST_LANE              :1;      ///<BIT [0] MODE_BIST_LANE
        uint32_t MODE_PM_OVERRIDE_LANE       :1;      ///<BIT [1] MODE_PM_OVERRIDE_LANE
        uint32_t MODE_MARGIN_OVERRIDE_LANE   :1;      ///<BIT [2] MODE_MARGIN_OVERRIDE_LANE
        uint32_t RSVD_3_9                    :7;      ///<BIT [9:3] rsvd_3_9
        uint32_t MODE_LB_SHALLOW_LANE        :1;      ///<BIT [10] MODE_LB_SHALLOW_LANE
        uint32_t MODE_LB_DEEP_LANE           :1;      ///<BIT [11] MODE_LB_DEEP_LANE
        uint32_t MODE_LB_SERDES_LANE         :1;      ///<BIT [12] MODE_LB_SERDES_LANE
        uint32_t MODE_RST_OVERRIDE_LANE      :1;      ///<BIT [13] MODE_RST_OVERRIDE_LANE
        uint32_t MODE_STATE_OVERRIDE_LANE    :1;      ///<BIT [14] MODE_STATE_OVERRIDE_LANE
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t MODE_CLK_SRC_LANE_3_0       :4;      ///<BIT [19:16] MODE_CLK_SRC_LANE_3_0
        uint32_t BUNDLE_SAMPLE_CTRL_LANE     :1;      ///<BIT [20] BUNDLE_SAMPLE_CTRL_LANE
        uint32_t PLL_READY_DLY_LANE_2_0      :3;      ///<BIT [23:21] PLL_READY_DLY_LANE_2_0
        uint32_t BUNDLE_PLL_RDY_LANE         :1;      ///<BIT [24] BUNDLE_PLL_RDY_LANE
        uint32_t CFG_USE_ALIGN_CLK_LANE      :1;      ///<BIT [25] CFG_USE_ALIGN_CLK_LANE
        uint32_t MODE_P2_OFF_LANE            :1;      ///<BIT [26] MODE_P2_OFF_LANE
        uint32_t CFG_FORCE_OCLK_EN_LANE      :1;      ///<BIT [27] CFG_FORCE_OCLK_EN_LANE
        uint32_t CFG_SLOW_LANE_ALIGN_LANE    :1;      ///<BIT [28] CFG_SLOW_LANE_ALIGN_LANE
        uint32_t CFG_USE_LANE_ALIGN_RDY_LANE :1;      ///<BIT [29] CFG_USE_LANE_ALIGN_RDY_LANE
        uint32_t CFG_CLK_SRC_MASK_LANE       :1;      ///<BIT [30] CFG_CLK_SRC_MASK_LANE
        uint32_t CFG_USE_ASYNC_CLKREQN_LANE  :1;      ///<BIT [31] CFG_USE_ASYNC_CLKREQN_LANE
    } b;
} ClockSourceLow_t;

/// @brief 0x4208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LANE_START_LANE             :1;      ///<BIT [0] LANE_START_LANE
        uint32_t LANE_BREAK_LANE             :1;      ///<BIT [1] LANE_BREAK_LANE
        uint32_t LANE_MASTER_LANE            :1;      ///<BIT [2] LANE_MASTER_LANE
        uint32_t BIFURCATION_SEL_LANE_1_0    :2;      ///<BIT [4:3] BIFURCATION_SEL_LANE_1_0
        uint32_t BUNDLE_PERIOD_SCALE_LANE_1_0 :2;      ///<BIT [6:5] BUNDLE_PERIOD_SCALE_LANE_1_0
        uint32_t MODE_PIPE4_IF_LANE          :1;      ///<BIT [7] MODE_PIPE4_IF_LANE
        uint32_t CFG_LANE_TURN_OFF_DIS_LANE  :1;      ///<BIT [8] CFG_LANE_TURN_OFF_DIS_LANE
        uint32_t CFG_OSC_WIN_LENGTH_LANE_1_0 :2;      ///<BIT [10:9] CFG_OSC_WIN_LENGTH_LANE_1_0
        uint32_t CFG_REFCLK_VALID_POL_LANE   :1;      ///<BIT [11] CFG_REFCLK_VALID_POL_LANE
        uint32_t BUNDLE_PERIOD_SEL_LANE      :1;      ///<BIT [12] BUNDLE_PERIOD_SEL_LANE
        uint32_t RSVD_13                     :1;      ///<BIT [13] rsvd_13
        uint32_t CFG_RXTERM_ENABLE_LANE      :1;      ///<BIT [14] CFG_RXTERM_ENABLE_LANE
        uint32_t CFG_SEL_20_BITS_LANE        :1;      ///<BIT [15] CFG_SEL_20_BITS_LANE
        uint32_t PULSE_LENGTH_LANE_4_0       :5;      ///<BIT [20:16] PULSE_LENGTH_LANE_4_0
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t CFG_UPDATE_LANE             :1;      ///<BIT [24] CFG_UPDATE_LANE
        uint32_t RSVD_25_27                  :3;      ///<BIT [27:25] rsvd_25_27
        uint32_t PMO_POWER_VALID_LANE        :1;      ///<BIT [28] PMO_POWER_VALID_LANE
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] rsvd_29_30
        uint32_t PULSE_DONE_LANE             :1;      ///<BIT [31] PULSE_DONE_LANE
    } b;
} ClockSourceHigh_t;

/// @brief 0x420C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MODE_P1_CLK_REQ_N_LANE      :1;      ///<BIT [0] MODE_P1_CLK_REQ_N_LANE
        uint32_t MODE_P2_PHYSTATUS_LANE      :1;      ///<BIT [1] MODE_P2_PHYSTATUS_LANE
        uint32_t MODE_PCLK_CTRL_LANE         :1;      ///<BIT [2] MODE_PCLK_CTRL_LANE
        uint32_t SQ_DETECT_SRC_LANE          :1;      ///<BIT [3] SQ_DETECT_SRC_LANE
        uint32_t SQ_DETECT_OVERRIDE_LANE     :1;      ///<BIT [4] SQ_DETECT_OVERRIDE_LANE
        uint32_t CFG_RX_HIZ_SRC_LANE         :1;      ///<BIT [5] CFG_RX_HIZ_SRC_LANE
        uint32_t MODE_P1_SNOOZ_LANE          :1;      ///<BIT [6] MODE_P1_SNOOZ_LANE
        uint32_t MODE_P1_OFF_LANE            :1;      ///<BIT [7] MODE_P1_OFF_LANE
        uint32_t OSC_COUNT_SCALE_LANE_2_0    :3;      ///<BIT [10:8] OSC_COUNT_SCALE_LANE_2_0
        uint32_t RCB_RXEN_SRC_LANE           :1;      ///<BIT [11] RCB_RXEN_SRC_LANE
        uint32_t CFG_FREE_OSC_SEL_LANE       :1;      ///<BIT [12] CFG_FREE_OSC_SEL_LANE
        uint32_t MODE_REFCLK_DIS_LANE        :1;      ///<BIT [13] MODE_REFCLK_DIS_LANE
        uint32_t CFG_REFCLK_DET_TYPE_LANE    :1;      ///<BIT [14] CFG_REFCLK_DET_TYPE_LANE
        uint32_t CFG_CLK_ACK_TIMER_EN_LANE   :1;      ///<BIT [15] CFG_CLK_ACK_TIMER_EN_LANE
        uint32_t CLKREQ_N_SRC_LANE           :1;      ///<BIT [16] CLKREQ_N_SRC_LANE
        uint32_t CLKREQ_N_OVERRIDE_LANE      :1;      ///<BIT [17] CLKREQ_N_OVERRIDE_LANE
        uint32_t REFCLK_RESTORE_DLY_LANE_5_0 :6;      ///<BIT [23:18] REFCLK_RESTORE_DLY_LANE_5_0
        uint32_t REFCLK_SHUTOFF_DLY_LANE_1_0 :2;      ///<BIT [25:24] REFCLK_SHUTOFF_DLY_LANE_1_0
        uint32_t REFCLK_DISABLE_DLY_LANE_3_0 :4;      ///<BIT [29:26] REFCLK_DISABLE_DLY_LANE_3_0
        uint32_t REFCLK_DISABLE_DLY_LANE_5_4 :2;      ///<BIT [31:30] REFCLK_DISABLE_DLY_LANE_5_4
    } b;
} Comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl_t;

/// @brief 0x4210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_IGNORE_PHY_RDY_LANE     :1;      ///<BIT [0] CFG_IGNORE_PHY_RDY_LANE
        uint32_t CFG_GEN1_TXELECIDLE_DLY_LANE_1_0 :2;      ///<BIT [2:1] CFG_GEN1_TXELECIDLE_DLY_LANE_1_0
        uint32_t CFG_PASS_RXINFO_LANE        :1;      ///<BIT [3] CFG_PASS_RXINFO_LANE
        uint32_t CFG_NO_DISPERROR_LANE       :1;      ///<BIT [4] CFG_NO_DISPERROR_LANE
        uint32_t CFG_DISABLE_EDB_LANE        :1;      ///<BIT [5] CFG_DISABLE_EDB_LANE
        uint32_t CFG_MASK_ERRORS_LANE        :1;      ///<BIT [6] CFG_MASK_ERRORS_LANE
        uint32_t CFG_DISABLE_SKP_LANE        :1;      ///<BIT [7] CFG_DISABLE_SKP_LANE
        uint32_t CFG_ALWAYS_ALIGN_LANE       :1;      ///<BIT [8] CFG_ALWAYS_ALIGN_LANE
        uint32_t CFG_SAL_FREEZE_LANE         :1;      ///<BIT [9] CFG_SAL_FREEZE_LANE
        uint32_t CFG_GEN2_TXELECIDLE_DLY_LANE_1_0 :2;      ///<BIT [11:10] CFG_GEN2_TXELECIDLE_DLY_LANE_1_0
        uint32_t CFG_TXELECIDLE_ASSERT_LANE  :1;      ///<BIT [12] CFG_TXELECIDLE_ASSERT_LANE
        uint32_t CFG_SAL_IGNORE_SQ_LANE      :1;      ///<BIT [13] CFG_SAL_IGNORE_SQ_LANE
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CFG_SAL_LANE_4_0            :5;      ///<BIT [20:16] CFG_SAL_LANE_4_0
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t CFG_SAL_LANE_24_20          :5;      ///<BIT [28:24] CFG_SAL_LANE_24_20
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DatapathAndSymbolAlignmentCfg_t;

/// @brief 0x4214
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_SAL_LANE_9_5            :5;      ///<BIT [4:0] CFG_SAL_LANE_9_5
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t CFG_SAL_LANE_29_25          :5;      ///<BIT [12:8] CFG_SAL_LANE_29_25
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t CFG_SAL_LANE_14_10          :5;      ///<BIT [20:16] CFG_SAL_LANE_14_10
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t CFG_SAL_LANE_34_30          :5;      ///<BIT [28:24] CFG_SAL_LANE_34_30
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} SymbolAlignmentAlignedComWeight_t;

/// @brief 0x4218
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_SAL_LANE_19_15          :5;      ///<BIT [4:0] CFG_SAL_LANE_19_15
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t CFG_SAL_LANE_39_35          :5;      ///<BIT [12:8] CFG_SAL_LANE_39_35
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t CFG_SAL_LANE_42_40          :3;      ///<BIT [18:16] CFG_SAL_LANE_42_40
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] rsvd_19_23
        uint32_t CFG_SAL_LANE_45_43          :3;      ///<BIT [26:24] CFG_SAL_LANE_45_43
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} SymbolAlignmentMisalignedComWeight_t;

/// @brief 0x421C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_16                   :17;     ///<BIT [16:0] rsvd_0_16
        uint32_t CFG_PIPE_MSG_BUS_PROTOCOL_SEL_LANE :1;      ///<BIT [17] CFG_PIPE_MSG_BUS_PROTOCOL_SEL_LANE
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} ProtocolCfg0_t;

/// @brief 0x4220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_PM_RXDLOZ_WAIT_LANE_7_0 :8;      ///<BIT [7:0] CFG_PM_RXDLOZ_WAIT_LANE_7_0
        uint32_t CFG_PM_RXDEN_WAIT_LANE_3_0  :4;      ///<BIT [11:8] CFG_PM_RXDEN_WAIT_LANE_3_0
        uint32_t CFG_PM_OSCCLK_WAIT_LANE_3_0 :4;      ///<BIT [15:12] CFG_PM_OSCCLK_WAIT_LANE_3_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PowerManagementTimingParameter1_t;

/// @brief 0x4224
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t COUNTER_SAMPLE_LANE         :1;      ///<BIT [6] COUNTER_SAMPLE_LANE
        uint32_t COUNTER_SAMPLE_CLEAR_LANE   :1;      ///<BIT [7] COUNTER_SAMPLE_CLEAR_LANE
        uint32_t COUNTER_TYPE_LANE_5_0       :6;      ///<BIT [13:8] COUNTER_TYPE_LANE_5_0
        uint32_t PMO_PU_SQ_LANE              :1;      ///<BIT [14] PMO_PU_SQ_LANE
        uint32_t PMO_REFCLK_DIS_LANE         :1;      ///<BIT [15] PMO_REFCLK_DIS_LANE
        uint32_t COUNTER_SAMPLED_LANE_15_0   :16;     ///<BIT [31:16] COUNTER_SAMPLED_LANE_15_0
    } b;
} CounterLaneAndTypeRegister_t;

/// @brief 0x4228
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER_SAMPLED_LANE_31_16  :16;     ///<BIT [15:0] COUNTER_SAMPLED_LANE_31_16
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CounterHighRegister_t;

/// @brief 0x422C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t LOW_FREQ_PERIOD_MIN_LANE_6_0 :7;      ///<BIT [22:16] LOW_FREQ_PERIOD_MIN_LANE_6_0
        uint32_t LOW_FREQ_PERIOD_MAX_LANE_6_0 :7;      ///<BIT [29:23] LOW_FREQ_PERIOD_MAX_LANE_6_0
        uint32_t LOW_FREQ_CNT_SCALE_LANE_1_0 :2;      ///<BIT [31:30] LOW_FREQ_CNT_SCALE_LANE_1_0
    } b;
} PmAndDatapathClockControlOverride_t;

/// @brief 0x4230
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_BAL_WEIGHT_LANE_5_0     :6;      ///<BIT [5:0] CFG_BAL_WEIGHT_LANE_5_0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t CFG_BAL_WEIGHT_LANE_29_24   :6;      ///<BIT [13:8] CFG_BAL_WEIGHT_LANE_29_24
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CFG_BAL_WEIGHT_LANE_11_6    :6;      ///<BIT [21:16] CFG_BAL_WEIGHT_LANE_11_6
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t CFG_BAL_WEIGHT_LANE_35_30   :6;      ///<BIT [29:24] CFG_BAL_WEIGHT_LANE_35_30
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} BlockAlignmentGoodBlockWeight_t;

/// @brief 0x4234
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_BAL_WEIGHT_LANE_17_12   :6;      ///<BIT [5:0] CFG_BAL_WEIGHT_LANE_17_12
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t CFG_BAL_WEIGHT_LANE_41_36   :6;      ///<BIT [13:8] CFG_BAL_WEIGHT_LANE_41_36
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CFG_BAL_WEIGHT_LANE_23_18   :6;      ///<BIT [21:16] CFG_BAL_WEIGHT_LANE_23_18
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t CFG_BAL_WEIGHT_LANE_47_42   :6;      ///<BIT [29:24] CFG_BAL_WEIGHT_LANE_47_42
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} BlockAlignmentBadBlockWeight_t;

/// @brief 0x4238
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_BAL_WEIGHT_LANE_50_48   :3;      ///<BIT [2:0] CFG_BAL_WEIGHT_LANE_50_48
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t CFG_BAL_WEIGHT_LANE_53_51   :3;      ///<BIT [10:8] CFG_BAL_WEIGHT_LANE_53_51
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} BlockAlignmentSquelchDetect_t;

/// @brief 0x423C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_POWERDOWN_LANE_1_0     :2;      ///<BIT [1:0] BIST_POWERDOWN_LANE_1_0
        uint32_t BIST_RATE_LANE_2_0          :3;      ///<BIT [4:2] BIST_RATE_LANE_2_0
        uint32_t BIST_TXDETECTRX_LOOPBACK_LANE :1;      ///<BIT [5] BIST_TXDETECTRX_LOOPBACK_LANE
        uint32_t BIST_TXELECIDLE_LANE        :1;      ///<BIT [6] BIST_TXELECIDLE_LANE
        uint32_t BIST_TXCOMPLIANCE_LANE      :1;      ///<BIT [7] BIST_TXCOMPLIANCE_LANE
        uint32_t BIST_RXPOLARITY_LANE        :1;      ///<BIT [8] BIST_RXPOLARITY_LANE
        uint32_t BIST_RXEIDETECT_DIS_LANE    :1;      ///<BIT [9] BIST_RXEIDETECT_DIS_LANE
        uint32_t BIST_TXCMN_MODE_DIS_LANE    :1;      ///<BIT [10] BIST_TXCMN_MODE_DIS_LANE
        uint32_t BIST_CLK_REQ_N_LANE         :1;      ///<BIT [11] BIST_CLK_REQ_N_LANE
        uint32_t BIST_TXDATAK_LANE_3_0       :4;      ///<BIT [15:12] BIST_TXDATAK_LANE_3_0
        uint32_t BIST_TX_ALIGN_POS_LANE_5_0  :6;      ///<BIT [21:16] BIST_TX_ALIGN_POS_LANE_5_0
        uint32_t BIST_ELB_THRESHOLD_LANE_3_0 :4;      ///<BIT [25:22] BIST_ELB_THRESHOLD_LANE_3_0
        uint32_t BIST_RXEQTRAINING_LANE      :1;      ///<BIT [26] BIST_RXEQTRAINING_LANE
        uint32_t RSVD_27_29                  :3;      ///<BIT [29:27] rsvd_27_29
        uint32_t BIST_UPDATE_LANE            :1;      ///<BIT [30] BIST_UPDATE_LANE
        uint32_t BIST_START_LANE             :1;      ///<BIT [31] BIST_START_LANE
    } b;
} BistControlInput_t;

/// @brief 0x4240
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_TXDATA_LANE_15_0       :16;     ///<BIT [15:0] BIST_TXDATA_LANE_15_0
        uint32_t BIST_SELF_CHECK_LANE        :1;      ///<BIT [16] BIST_SELF_CHECK_LANE
        uint32_t BIST_TYPE_LANE_1_0          :2;      ///<BIT [18:17] BIST_TYPE_LANE_1_0
        uint32_t RSVD_19_22                  :4;      ///<BIT [22:19] rsvd_19_22
        uint32_t BIST_PATTERN_SEL_LANE       :1;      ///<BIT [23] BIST_PATTERN_SEL_LANE
        uint32_t BIST_SKPOS_SEL_LANE         :1;      ///<BIT [24] BIST_SKPOS_SEL_LANE
        uint32_t BIST_SKPOS_NUM_LANE_2_0     :3;      ///<BIT [27:25] BIST_SKPOS_NUM_LANE_2_0
        uint32_t BIST_SKPOS_NUM_LANE_4_3     :2;      ///<BIT [29:28] BIST_SKPOS_NUM_LANE_4_3
        uint32_t BIST_PASS_LANE              :1;      ///<BIT [30] BIST_PASS_LANE
        uint32_t BIST_DONE_LANE              :1;      ///<BIT [31] BIST_DONE_LANE
    } b;
} BistLaneAndType_t;

/// @brief 0x4244
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_WIN_DELAY_LANE_15_0    :16;     ///<BIT [15:0] BIST_WIN_DELAY_LANE_15_0
        uint32_t BIST_WIN_LENGTH_LANE_15_0   :16;     ///<BIT [31:16] BIST_WIN_LENGTH_LANE_15_0
    } b;
} BistLoginWindowStartCycle_t;

/// @brief 0x4248
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_MASK_LANE_15_0         :16;     ///<BIT [15:0] BIST_MASK_LANE_15_0
        uint32_t BIST_MASK_LANE_31_16        :16;     ///<BIT [31:16] BIST_MASK_LANE_31_16
    } b;
} BistResultMask_t;

/// @brief 0x424C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_CRC32_RESULT_LANE_15_0 :16;     ///<BIT [15:0] BIST_CRC32_RESULT_LANE_15_0
        uint32_t BIST_CRC32_RESULT_LANE_31_16 :16;     ///<BIT [31:16] BIST_CRC32_RESULT_LANE_31_16
    } b;
} BistCrcResult_t;

/// @brief 0x4250
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_SEQ_N_DATA_LANE_7_0    :8;      ///<BIT [7:0] BIST_SEQ_N_DATA_LANE_7_0
        uint32_t BIST_SEQ_N_FTS_LANE_7_0     :8;      ///<BIT [15:8] BIST_SEQ_N_FTS_LANE_7_0
        uint32_t BIST_LFSR_SEED_LANE_15_0    :16;     ///<BIT [31:16] BIST_LFSR_SEED_LANE_15_0
    } b;
} BistSequencerCfg_t;

/// @brief 0x4254
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIST_TXDATA_LANE_31_16      :16;     ///<BIT [15:0] BIST_TXDATA_LANE_31_16
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} BistDataHighInput_t;

/// @brief 0x4260
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIPE_REVISION_LANE_7_0      :8;      ///<BIT [7:0] PIPE_REVISION_LANE_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} PipeRevisionId_t;

/// @brief 0x4264
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_PIPE43_P1CPM_ENC_LANE_3_0 :4;      ///<BIT [3:0] CFG_PIPE43_P1CPM_ENC_LANE_3_0
        uint32_t CFG_PIPE43_P1_1_ENC_LANE_3_0 :4;      ///<BIT [7:4] CFG_PIPE43_P1_1_ENC_LANE_3_0
        uint32_t CFG_PIPE43_P1_2_ENC_LANE_3_0 :4;      ///<BIT [11:8] CFG_PIPE43_P1_2_ENC_LANE_3_0
        uint32_t MODE_PIPE4X_L1SUB_LANE      :1;      ///<BIT [12] MODE_PIPE4X_L1SUB_LANE
        uint32_t CFG_USE_SIDE_BAND_LANE      :1;      ///<BIT [13] CFG_USE_SIDE_BAND_LANE
        uint32_t CFG_PIPE43_ASYNC_HS_BYPASS_LANE :1;      ///<BIT [14] CFG_PIPE43_ASYNC_HS_BYPASS_LANE
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} L1SubstatesCfg_t;

/// @brief 0x5920
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_21                   :22;     ///<BIT [21:0] rsvd_0_21
        uint32_t MAC_PHY_TXCOMPLIANCE_LANE   :1;      ///<BIT [22] MAC_PHY_TXCOMPLIANCE_LANE
        uint32_t RSVD_23_27                  :5;      ///<BIT [27:23] rsvd_23_27
        uint32_t MAC_PHY_RATE_LANE_2_0       :3;      ///<BIT [30:28] MAC_PHY_RATE_LANE_2_0
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} PhyIsolationDebugRegister8_t;

/// @brief 0x5928
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAC_PHY_TXDETECTRX_LOOPBACK_LANE :1;      ///<BIT [0] MAC_PHY_TXDETECTRX_LOOPBACK_LANE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} PhyIsolationDebugRegister10_t;

/// @brief 0x592C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_29                   :30;     ///<BIT [29:0] rsvd_0_29
        uint32_t MAC_PHY_TXELECIDLE_LANE     :1;      ///<BIT [30] MAC_PHY_TXELECIDLE_LANE
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} PhyIsolationDebugRegister11_t;

/// @brief 0x5930
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_21                   :22;     ///<BIT [21:0] rsvd_0_21
        uint32_t MAC_PHY_RX_TERMINATION_LANE :1;      ///<BIT [22] MAC_PHY_RX_TERMINATION_LANE
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} PhyIsolationDebugRegister12_t;

/// @brief 0x6000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_19                   :20;     ///<BIT [19:0] rsvd_0_19
        uint32_t TXDCLK_NT_SEL_LANE_1_0      :2;      ///<BIT [21:20] TXDCLK_NT_SEL_LANE_1_0
        uint32_t RXDCLK_NT_SEL_LANE_1_0      :2;      ///<BIT [23:22] RXDCLK_NT_SEL_LANE_1_0
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} CalibrationControlLane1_t;

/// @brief 0x6008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t APTA_TERMINATE_REASON_LANE_7_0 :8;      ///<BIT [15:8] APTA_TERMINATE_REASON_LANE_7_0
        uint32_t ERROR_RESPONSE_TTIU_DETECTED_LANE :1;      ///<BIT [16] ERROR_RESPONSE_TTIU_DETECTED_LANE
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} CalibrationControlLane3_t;

/// @brief 0x600C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t TX_EM_PEAK_MAX_LANE_3_0     :4;      ///<BIT [19:16] TX_EM_PEAK_MAX_LANE_3_0
        uint32_t TX_EM_PEAK_MIN_LANE_3_0     :4;      ///<BIT [23:20] TX_EM_PEAK_MIN_LANE_3_0
        uint32_t TX_EM_PO_MAX_LANE_3_0       :4;      ///<BIT [27:24] TX_EM_PO_MAX_LANE_3_0
        uint32_t TX_EM_PRE_MAX_LANE_3_0      :4;      ///<BIT [31:28] TX_EM_PRE_MAX_LANE_3_0
    } b;
} CalibrationControlLane4_t;

/// @brief 0x6014
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] rsvd_0_23
        uint32_t TX_EM_PRE_MIN_LANE_3_0      :4;      ///<BIT [27:24] TX_EM_PRE_MIN_LANE_3_0
        uint32_t TX_EM_PO_MIN_LANE_3_0       :4;      ///<BIT [31:28] TX_EM_PO_MIN_LANE_3_0
    } b;
} CalibrationResult4_t;

/// @brief 0x601C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_REMOTE_CTRL_COMMAND_CODE_LANE_15_0 :16;     ///<BIT [15:0] PHY_REMOTE_CTRL_COMMAND_CODE_LANE_15_0
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] rsvd_16_23
        uint32_t PHY_REMOTE_CTRL_COMMAND_TYPE_LANE_7_0 :8;      ///<BIT [31:24] PHY_REMOTE_CTRL_COMMAND_TYPE_LANE_7_0
    } b;
} PhyRemoteControlCommandLane_t;

/// @brief 0x6028
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t TX_TRAIN_FRAME_DET_TIMER_LANE_7_0 :8;      ///<BIT [23:16] TX_TRAIN_FRAME_DET_TIMER_LANE_7_0
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} TrxTrainInterfaceTimerLane1_t;

/// @brief 0x602C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t PHY_LOCAL_STATUS_LANE_7_0   :8;      ///<BIT [23:16] PHY_LOCAL_STATUS_LANE_7_0
        uint32_t DFE_RES_F0A_HIGH_THRES_INIT_LANE_7_0 :8;      ///<BIT [31:24] DFE_RES_F0A_HIGH_THRES_INIT_LANE_7_0
    } b;
} TrxTrainInterfaceTimerLane2_t;

/// @brief 0x6030
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRAIN_GN1_LANE_7_0          :8;      ///<BIT [7:0] TRAIN_GN1_LANE_7_0
        uint32_t TRAIN_G1_LANE_7_0           :8;      ///<BIT [15:8] TRAIN_G1_LANE_7_0
        uint32_t TRAIN_G0_LANE_7_0           :8;      ///<BIT [23:16] TRAIN_G0_LANE_7_0
        uint32_t PHY_MCU_LOCAL_ACK_LANE      :1;      ///<BIT [24] PHY_MCU_LOCAL_ACK_LANE
        uint32_t TX_G1_MIDPOINT_EN_LANE      :1;      ///<BIT [25] TX_G1_MIDPOINT_EN_LANE
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] rsvd_26_27
        uint32_t TX_TRAIN_FRAME_DET_TIMER_ENABLE_LANE :1;      ///<BIT [28] TX_TRAIN_FRAME_DET_TIMER_ENABLE_LANE
        uint32_t TX_TRAIN_TIMER_ENABLE_LANE  :1;      ///<BIT [29] TX_TRAIN_TIMER_ENABLE_LANE
        uint32_t RX_TRAIN_TIMER_ENABLE_LANE  :1;      ///<BIT [30] RX_TRAIN_TIMER_ENABLE_LANE
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} TrxTrainInterfaceTimerEnableLane_t;

/// @brief 0x6038
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CDR_MIDPOINT_EN_LANE        :1;      ///<BIT [0] CDR_MIDPOINT_EN_LANE
        uint32_t RSVD_1_2                    :2;      ///<BIT [2:1] rsvd_1_2
        uint32_t EOM_READY_LANE              :1;      ///<BIT [3] EOM_READY_LANE
        uint32_t EOM_DFE_CALL_LANE           :1;      ///<BIT [4] EOM_DFE_CALL_LANE
        uint32_t TX_GN1_MIDPOINT_EN_LANE     :1;      ///<BIT [5] TX_GN1_MIDPOINT_EN_LANE
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t ESM_VOLTAGE_LANE_7_0        :8;      ///<BIT [15:8] ESM_VOLTAGE_LANE_7_0
        uint32_t GAIN_TRAIN_WITH_C_LANE      :1;      ///<BIT [16] GAIN_TRAIN_WITH_C_LANE
        uint32_t GAIN_TRAIN_END_EN_LANE      :1;      ///<BIT [17] GAIN_TRAIN_END_EN_LANE
        uint32_t GAIN_TRAIN_INIT_EN_LANE     :1;      ///<BIT [18] GAIN_TRAIN_INIT_EN_LANE
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} FirmwareDfeControl1_t;

/// @brief 0x6044
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t TX_TRAIN_P2P_HOLD_LANE      :1;      ///<BIT [3] TX_TRAIN_P2P_HOLD_LANE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} FirmwareDfeControl3_t;

/// @brief 0x604C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t RX_NO_INIT_LANE             :1;      ///<BIT [1] RX_NO_INIT_LANE
        uint32_t TX_NO_INIT_LANE             :1;      ///<BIT [2] TX_NO_INIT_LANE
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t THRE_GOOD_LANE_4_0          :5;      ///<BIT [12:8] THRE_GOOD_LANE_4_0
        uint32_t RSVD_13                     :1;      ///<BIT [13] rsvd_13
        uint32_t SATURATE_DISABLE_LANE       :1;      ///<BIT [14] SATURATE_DISABLE_LANE
        uint32_t CDRPHASE_OPT_EN_LANE        :1;      ///<BIT [15] CDRPHASE_OPT_EN_LANE
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] rsvd_16_30
        uint32_t FAST_DFE_TIMER_EN_LANE      :1;      ///<BIT [31] FAST_DFE_TIMER_EN_LANE
    } b;
} FirmwareDfeControl5_t;

/// @brief 0x6058
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ESM_PHASE_LANE_9_0          :10;     ///<BIT [9:0] ESM_PHASE_LANE_9_0
        uint32_t RSVD_10_17                  :8;      ///<BIT [17:10] rsvd_10_17
        uint32_t ESM_EN_LANE                 :1;      ///<BIT [18] ESM_EN_LANE
        uint32_t RSVD_19_20                  :2;      ///<BIT [20:19] rsvd_19_20
        uint32_t TX_ADAPT_G1_EN_LANE         :1;      ///<BIT [21] TX_ADAPT_G1_EN_LANE
        uint32_t TX_ADAPT_GN1_EN_LANE        :1;      ///<BIT [22] TX_ADAPT_GN1_EN_LANE
        uint32_t TX_ADAPT_G0_EN_LANE         :1;      ///<BIT [23] TX_ADAPT_G0_EN_LANE
        uint32_t RSVD_24_27                  :4;      ///<BIT [27:24] rsvd_24_27
        uint32_t RX_RXFFE_R_INI_LANE_3_0     :4;      ///<BIT [31:28] RX_RXFFE_R_INI_LANE_3_0
    } b;
} FirmwareTrainControl2_t;

/// @brief 0x6064
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] rsvd_0_23
        uint32_t DFE_F0_SAT_THRES_LANE_7_0   :8;      ///<BIT [31:24] DFE_F0_SAT_THRES_LANE_7_0
    } b;
} DllCalibration_t;

/// @brief 0x606C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_RES_F0A_HIGH_THRES_END_LANE_7_0 :8;      ///<BIT [7:0] DFE_RES_F0A_HIGH_THRES_END_LANE_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} TrainParameters1_t;

/// @brief 0x6070
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_FFE_OVERBOOST_THRES_LANE_3_0 :4;      ///<BIT [3:0] RX_FFE_OVERBOOST_THRES_LANE_3_0
        uint32_t SUMF_BOOST_TARGET_C_FORCE_EN_LANE :1;      ///<BIT [4] SUMF_BOOST_TARGET_C_FORCE_EN_LANE
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} TrainParameters2_t;

/// @brief 0x6074
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_RES_F0A_LOW_THRES_2_END_LANE_7_0 :8;      ///<BIT [7:0] DFE_RES_F0A_LOW_THRES_2_END_LANE_7_0
        uint32_t DFE_RES_F0A_LOW_THRES_3_END_LANE_7_0 :8;      ///<BIT [15:8] DFE_RES_F0A_LOW_THRES_3_END_LANE_7_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TrainParameters3_t;

/// @brief 0x6078
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFE_RES_F0A_LOW_THRES_01_INIT_LANE_7_0 :8;      ///<BIT [7:0] DFE_RES_F0A_LOW_THRES_01_INIT_LANE_7_0
        uint32_t DFE_RES_F0A_LOW_THRES_2_INIT_LANE_7_0 :8;      ///<BIT [15:8] DFE_RES_F0A_LOW_THRES_2_INIT_LANE_7_0
        uint32_t DFE_RES_F0A_LOW_THRES_3_INIT_LANE_7_0 :8;      ///<BIT [23:16] DFE_RES_F0A_LOW_THRES_3_INIT_LANE_7_0
        uint32_t DFE_RES_F0A_LOW_THRES_01_END_LANE_7_0 :8;      ///<BIT [31:24] DFE_RES_F0A_LOW_THRES_01_END_LANE_7_0
    } b;
} FirmwareDfeControl6_t;

/// @brief 0x6080
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] rsvd_0_23
        uint32_t RX_TRAIN_TIMEOUT_LANE       :1;      ///<BIT [24] RX_TRAIN_TIMEOUT_LANE
        uint32_t TX_TRAIN_TIMEOUT_LANE       :1;      ///<BIT [25] TX_TRAIN_TIMEOUT_LANE
        uint32_t TRX_TRAIN_DONE_INT_LANE     :1;      ///<BIT [26] TRX_TRAIN_DONE_INT_LANE
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t RX_TRAIN_COMPLETE_INT_LANE  :1;      ///<BIT [28] RX_TRAIN_COMPLETE_INT_LANE
        uint32_t RX_TRAIN_FAIL_INT_LANE      :1;      ///<BIT [29] RX_TRAIN_FAIL_INT_LANE
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} FirmwareDfeTest1_t;

/// @brief 0x608C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t TX_G1_STEP_NUM_LANE_4_0     :5;      ///<BIT [7:3] TX_G1_STEP_NUM_LANE_4_0
        uint32_t RSVD_8_27                   :20;     ///<BIT [27:8] rsvd_8_27
        uint32_t RX_RXFFE_C_INI_LANE_3_0     :4;      ///<BIT [31:28] RX_RXFFE_C_INI_LANE_3_0
    } b;
} FirmwareDfeControl7_t;

/// @brief 0x60A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t CDR_MAXF0P_EN_LANE          :1;      ///<BIT [6] CDR_MAXF0P_EN_LANE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} FirmwareCdsControl0_t;

/// @brief 0x60A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t TX_GN1_MAXF0T_EN_LANE       :1;      ///<BIT [6] TX_GN1_MAXF0T_EN_LANE
        uint32_t TX_G1_MAXF0T_EN_LANE        :1;      ///<BIT [7] TX_G1_MAXF0T_EN_LANE
        uint32_t EOM_BER_LANE_3_0            :4;      ///<BIT [11:8] EOM_BER_LANE_3_0
        uint32_t CDR_STEP_NUM_LANE_3_0       :4;      ///<BIT [15:12] CDR_STEP_NUM_LANE_3_0
        uint32_t TX_G0_STEP_NUM_LANE_3_0     :4;      ///<BIT [19:16] TX_G0_STEP_NUM_LANE_3_0
        uint32_t TX_GN1_STEP_SIZE_LANE_1_0   :2;      ///<BIT [21:20] TX_GN1_STEP_SIZE_LANE_1_0
        uint32_t TX_G0_STEP_SIZE_LANE_1_0    :2;      ///<BIT [23:22] TX_G0_STEP_SIZE_LANE_1_0
        uint32_t TX_G1_STEP_SIZE_LANE_1_0    :2;      ///<BIT [25:24] TX_G1_STEP_SIZE_LANE_1_0
        uint32_t TX_GN1_STEP_NUM_LANE_4_0    :5;      ///<BIT [30:26] TX_GN1_STEP_NUM_LANE_4_0
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} FirmwareCdsControl1_t;

/// @brief 0x60B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EOM_ERR_P_CNT_LANE_39_32    :8;      ///<BIT [7:0] EOM_ERR_P_CNT_LANE_39_32
        uint32_t EOM_ERR_N_CNT_LANE_39_32    :8;      ///<BIT [15:8] EOM_ERR_N_CNT_LANE_39_32
        uint32_t EOM_POP_P_CNT_LANE_39_32    :8;      ///<BIT [23:16] EOM_POP_P_CNT_LANE_39_32
        uint32_t EOM_POP_N_CNT_LANE_39_32    :8;      ///<BIT [31:24] EOM_POP_N_CNT_LANE_39_32
    } b;
} FirmwareEsmCounterHigh_t;

/// @brief 0xA008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INIT_TXFOFFS_9_0            :10;     ///<BIT [9:0] INIT_TXFOFFS_9_0
        uint32_t RSVD_10_29                  :20;     ///<BIT [29:10] rsvd_10_29
        uint32_t SSC_DSPREAD_TX              :1;      ///<BIT [30] SSC_DSPREAD_TX
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DtxRegister0_t;

/// @brief 0xA010
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INIT_TXFOFFS_RING_9_0       :10;     ///<BIT [9:0] INIT_TXFOFFS_RING_9_0
        uint32_t RSVD_10                     :1;      ///<BIT [10] rsvd_10
        uint32_t DTX_CLAMPING_TRIGGER        :1;      ///<BIT [11] DTX_CLAMPING_TRIGGER
        uint32_t DTX_CLAMPING_TRIGGER_CLEAR  :1;      ///<BIT [12] DTX_CLAMPING_TRIGGER_CLEAR
        uint32_t DTX_CLAMPING_EN             :1;      ///<BIT [13] DTX_CLAMPING_EN
        uint32_t DTX_CLAMPING_SEL_1_0        :2;      ///<BIT [15:14] DTX_CLAMPING_SEL_1_0
        uint32_t RSVD_16_29                  :14;     ///<BIT [29:16] rsvd_16_29
        uint32_t SSC_DSPREAD_TX_RING         :1;      ///<BIT [30] SSC_DSPREAD_TX_RING
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DtxRegister2_t;

/// @brief 0xA018
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t DTX_FLOOP_EN                :1;      ///<BIT [16] DTX_FLOOP_EN
        uint32_t DTX_FLOOP_EN_RING           :1;      ///<BIT [17] DTX_FLOOP_EN_RING
        uint32_t DTX_FOFFSET_SEL             :1;      ///<BIT [18] DTX_FOFFSET_SEL
        uint32_t DTX_FOFFSET_SEL_RING        :1;      ///<BIT [19] DTX_FOFFSET_SEL_RING
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} DtxRegister4_t;

/// @brief 0xA028
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SSC_AMP_10_0                :11;     ///<BIT [10:0] SSC_AMP_10_0
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t SSC_AMP_RING_10_0           :11;     ///<BIT [26:16] SSC_AMP_RING_10_0
        uint32_t RSVD_27_30                  :4;      ///<BIT [30:27] rsvd_27_30
        uint32_t SSC_AMP_UNIT_SEL            :1;      ///<BIT [31] SSC_AMP_UNIT_SEL
    } b;
} DtxRegister5_t;

/// @brief 0xA02C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_13                   :14;     ///<BIT [13:0] rsvd_0_13
        uint32_t SRIS_DIS                    :1;      ///<BIT [14] SRIS_DIS
        uint32_t SRIS_DIS_FORCE              :1;      ///<BIT [15] SRIS_DIS_FORCE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} Sris0_t;

/// @brief 0xA030
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_10                   :11;     ///<BIT [10:0] rsvd_0_10
        uint32_t SRIS_SSC_CYCLE_DISABLE      :1;      ///<BIT [11] SRIS_SSC_CYCLE_DISABLE
        uint32_t RSVD_12_18                  :7;      ///<BIT [18:12] rsvd_12_18
        uint32_t INIT_TXFOFFS_EN             :1;      ///<BIT [19] INIT_TXFOFFS_EN
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} Sris1_t;

/// @brief 0xA200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCU_EN_LANE0                :1;      ///<BIT [0] MCU_EN_LANE0
        uint32_t MCU_EN_LANE1                :1;      ///<BIT [1] MCU_EN_LANE1
        uint32_t MCU_EN_LANE2                :1;      ///<BIT [2] MCU_EN_LANE2
        uint32_t MCU_EN_LANE3                :1;      ///<BIT [3] MCU_EN_LANE3
        uint32_t MCU_EN_CMN                  :1;      ///<BIT [4] MCU_EN_CMN
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t INIT_DONE_CMN               :1;      ///<BIT [8] INIT_DONE_CMN
        uint32_t INIT_XDATA_FROM_PMEM        :1;      ///<BIT [9] INIT_XDATA_FROM_PMEM
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} McuCmnControlRegister0_t;

/// @brief 0xA21C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROM_PARITY_ERR_SET          :1;      ///<BIT [0] ROM_PARITY_ERR_SET
        uint32_t ROM_PARITY_ERR_ENABLE       :1;      ///<BIT [1] ROM_PARITY_ERR_ENABLE
        uint32_t ROM_PARITY_ERR_CLEAR        :1;      ///<BIT [2] ROM_PARITY_ERR_CLEAR
        uint32_t PROG_RAM_SEL_1_0            :2;      ///<BIT [4:3] PROG_RAM_SEL_1_0
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t PRAM_ECC_2ERR_SET           :1;      ///<BIT [16] PRAM_ECC_2ERR_SET
        uint32_t PRAM_ECC_2ERR_ENABLE        :1;      ///<BIT [17] PRAM_ECC_2ERR_ENABLE
        uint32_t PRAM_ECC_2ERR_CLEAR         :1;      ///<BIT [18] PRAM_ECC_2ERR_CLEAR
        uint32_t PRAM_ECC_1ERR_SET           :1;      ///<BIT [19] PRAM_ECC_1ERR_SET
        uint32_t PRAM_ECC_1ERR_ENABLE        :1;      ///<BIT [20] PRAM_ECC_1ERR_ENABLE
        uint32_t PRAM_ECC_1ERR_CLEAR         :1;      ///<BIT [21] PRAM_ECC_1ERR_CLEAR
        uint32_t ROM_PARITY_ERR              :1;      ///<BIT [22] ROM_PARITY_ERR
        uint32_t PRAM_ECC_2ERR               :1;      ///<BIT [23] PRAM_ECC_2ERR
        uint32_t PRAM_ECC_1ERR               :1;      ///<BIT [24] PRAM_ECC_1ERR
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} MemoryControlRegister0_t;

/// @brief 0xA22C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PMEM_CHECKSUM_RESET         :1;      ///<BIT [0] PMEM_CHECKSUM_RESET
        uint32_t PMEM_CHECKSUM_PASS          :1;      ///<BIT [1] PMEM_CHECKSUM_PASS
        uint32_t ECC_ENABLE                  :1;      ///<BIT [2] ECC_ENABLE
        uint32_t RSVD_3_4                    :2;      ///<BIT [4:3] rsvd_3_4
        uint32_t XDATA_ECC_1ERR_CMN          :1;      ///<BIT [5] XDATA_ECC_1ERR_CMN
        uint32_t CACHE_ECC_1ERR_CMN          :1;      ///<BIT [6] CACHE_ECC_1ERR_CMN
        uint32_t IRAM_ECC_1ERR_CMN           :1;      ///<BIT [7] IRAM_ECC_1ERR_CMN
        uint32_t XDATA_ECC_2ERR_CMN          :1;      ///<BIT [8] XDATA_ECC_2ERR_CMN
        uint32_t CACHE_ECC_2ERR_CMN          :1;      ///<BIT [9] CACHE_ECC_2ERR_CMN
        uint32_t IRAM_ECC_2ERR_CMN           :1;      ///<BIT [10] IRAM_ECC_2ERR_CMN
        uint32_t XDATA_ECC_1ERR_ENABLE_CMN   :1;      ///<BIT [11] XDATA_ECC_1ERR_ENABLE_CMN
        uint32_t CACHE_ECC_1ERR_ENABLE_CMN   :1;      ///<BIT [12] CACHE_ECC_1ERR_ENABLE_CMN
        uint32_t IRAM_ECC_1ERR_ENABLE_CMN    :1;      ///<BIT [13] IRAM_ECC_1ERR_ENABLE_CMN
        uint32_t XDATA_ECC_2ERR_ENABLE_CMN   :1;      ///<BIT [14] XDATA_ECC_2ERR_ENABLE_CMN
        uint32_t CACHE_ECC_2ERR_ENABLE_CMN   :1;      ///<BIT [15] CACHE_ECC_2ERR_ENABLE_CMN
        uint32_t IRAM_ECC_2ERR_ENABLE_CMN    :1;      ///<BIT [16] IRAM_ECC_2ERR_ENABLE_CMN
        uint32_t XDATA_ECC_1ERR_CLEAR_CMN    :1;      ///<BIT [17] XDATA_ECC_1ERR_CLEAR_CMN
        uint32_t CACHE_ECC_1ERR_CLEAR_CMN    :1;      ///<BIT [18] CACHE_ECC_1ERR_CLEAR_CMN
        uint32_t IRAM_ECC_1ERR_CLEAR_CMN     :1;      ///<BIT [19] IRAM_ECC_1ERR_CLEAR_CMN
        uint32_t XDATA_ECC_2ERR_CLEAR_CMN    :1;      ///<BIT [20] XDATA_ECC_2ERR_CLEAR_CMN
        uint32_t CACHE_ECC_2ERR_CLEAR_CMN    :1;      ///<BIT [21] CACHE_ECC_2ERR_CLEAR_CMN
        uint32_t IRAM_ECC_2ERR_CLEAR_CMN     :1;      ///<BIT [22] IRAM_ECC_2ERR_CLEAR_CMN
        uint32_t XDATA_ECC_1ERR_SET_CMN      :1;      ///<BIT [23] XDATA_ECC_1ERR_SET_CMN
        uint32_t CACHE_ECC_1ERR_SET_CMN      :1;      ///<BIT [24] CACHE_ECC_1ERR_SET_CMN
        uint32_t IRAM_ECC_1ERR_SET_CMN       :1;      ///<BIT [25] IRAM_ECC_1ERR_SET_CMN
        uint32_t XDATA_ECC_2ERR_SET_CMN      :1;      ///<BIT [26] XDATA_ECC_2ERR_SET_CMN
        uint32_t CACHE_ECC_2ERR_SET_CMN      :1;      ///<BIT [27] CACHE_ECC_2ERR_SET_CMN
        uint32_t IRAM_ECC_2ERR_SET_CMN       :1;      ///<BIT [28] IRAM_ECC_2ERR_SET_CMN
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} MemoryControlRegister4_t;

/// @brief 0xA244
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XDATA_ECC_ERR_ADDR_CMN_8_0  :9;      ///<BIT [8:0] XDATA_ECC_ERR_ADDR_CMN_8_0
        uint32_t IRAM_ECC_ERR_ADDR_CMN_7_0   :8;      ///<BIT [16:9] IRAM_ECC_ERR_ADDR_CMN_7_0
        uint32_t CACHE_ECC_ERR_ADDR_CMN_7_0  :8;      ///<BIT [24:17] CACHE_ECC_ERR_ADDR_CMN_7_0
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} MemoryCmnEccErrorAddr_t;

/// @brief 0xA2F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APB_BURST_EN                :1;      ///<BIT [0] APB_BURST_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} ApbBusControlRegister_t;

/// @brief 0xA308
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] rsvd_0_23
        uint32_t TESTBUS_SEL_LO0_CMN_5_0     :6;      ///<BIT [29:24] TESTBUS_SEL_LO0_CMN_5_0
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} CommonTest2_t;

/// @brief 0xA30C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] rsvd_0_12
        uint32_t TESTBUS_HI8BSEL_8BMODE      :1;      ///<BIT [13] TESTBUS_HI8BSEL_8BMODE
        uint32_t RSVD_14_22                  :9;      ///<BIT [22:14] rsvd_14_22
        uint32_t TESTBUS_SEL_HI0_CMN_5_0     :6;      ///<BIT [28:23] TESTBUS_SEL_HI0_CMN_5_0
        uint32_t TESTBUS_LANE_SEL0_2_0       :3;      ///<BIT [31:29] TESTBUS_LANE_SEL0_2_0
    } b;
} CommonTest3_t;

/// @brief 0xA314
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t PHY_ALIGN_OFF               :1;      ///<BIT [2] PHY_ALIGN_OFF
        uint32_t MASTER_PHY_EN               :1;      ///<BIT [3] MASTER_PHY_EN
        uint32_t RSVD_4                      :1;      ///<BIT [4] rsvd_4
        uint32_t SLAVE_ALIGN_REFCLK_FM_SIDE_A :1;      ///<BIT [5] SLAVE_ALIGN_REFCLK_FM_SIDE_A
        uint32_t PHY_CONFIG_1_0              :2;      ///<BIT [7:6] PHY_CONFIG_1_0
        uint32_t ANA_CMN_PHY_X2_MASTER_EN_1_0 :2;      ///<BIT [9:8] ANA_CMN_PHY_X2_MASTER_EN_1_0
        uint32_t RSVD_10_18                  :9;      ///<BIT [18:10] rsvd_10_18
        uint32_t PHY_MODE_FM_REG             :1;      ///<BIT [19] PHY_MODE_FM_REG
        uint32_t SFT_RST_ONLY_REG            :1;      ///<BIT [20] SFT_RST_ONLY_REG
        uint32_t SFT_RST_NO_REG_CMN          :1;      ///<BIT [21] SFT_RST_NO_REG_CMN
        uint32_t RSVD_22                     :1;      ///<BIT [22] rsvd_22
        uint32_t PHY_ISOLATE_MODE            :1;      ///<BIT [23] PHY_ISOLATE_MODE
        uint32_t PHY_MODE_2_0                :3;      ///<BIT [26:24] PHY_MODE_2_0
        uint32_t BROADCAST                   :1;      ///<BIT [27] BROADCAST
        uint32_t RSVD_28                     :1;      ///<BIT [28] rsvd_28
        uint32_t LANE_SEL_2_0                :3;      ///<BIT [31:29] LANE_SEL_2_0
    } b;
} CommonSystem_t;

/// @brief 0xA318
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t ANA_FBCK_SEL_RING           :1;      ///<BIT [2] ANA_FBCK_SEL_RING
        uint32_t RSVD_3_8                    :6;      ///<BIT [8:3] rsvd_3_8
        uint32_t ANA_FBCK_SEL                :1;      ///<BIT [9] ANA_FBCK_SEL
        uint32_t RSVD_10_12                  :3;      ///<BIT [12:10] rsvd_10_12
        uint32_t REFCLK_SEL                  :1;      ///<BIT [13] REFCLK_SEL
        uint32_t ANA_PLL_LOCK_RD             :1;      ///<BIT [14] ANA_PLL_LOCK_RD
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} PowerControlCommonRegister1_t;

/// @brief 0xA31C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t PU_IVREF                    :1;      ///<BIT [1] PU_IVREF
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t BG_RDY_FM_REG               :1;      ///<BIT [4] BG_RDY_FM_REG
        uint32_t BG_RDY                      :1;      ///<BIT [5] BG_RDY
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} InputInterfaceRegister0_t;

/// @brief 0xA320
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REF_FREF_SEL_4_0            :5;      ///<BIT [4:0] REF_FREF_SEL_4_0
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} InputInterfaceRegister1_t;

/// @brief 0xA324
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t IDDQ                        :1;      ///<BIT [8] IDDQ
        uint32_t RSVD_9_27                   :19;     ///<BIT [27:9] rsvd_9_27
        uint32_t RESERVED_3_0                :4;      ///<BIT [31:28] RESERVED_3_0
    } b;
} InputInterfaceRegister2_t;

/// @brief 0xA330
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t ANA_PROCESS_VALUE_3_0       :4;      ///<BIT [7:4] ANA_PROCESS_VALUE_3_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} PllCalibrationRelatedRegister1_t;

/// @brief 0xA334
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_LANE0                    :1;      ///<BIT [0] EN_LANE0
        uint32_t EN_LANE1                    :1;      ///<BIT [1] EN_LANE1
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t EN_CMN                      :1;      ///<BIT [4] EN_CMN
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} ClockGenCmnReg1_t;

/// @brief 0xA338
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t BEACON_DIVIDER_1_0          :2;      ///<BIT [9:8] BEACON_DIVIDER_1_0
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} SpeedControlCommonRegister1_t;

/// @brief 0xA33C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t ANA_CLK100M_125M_EN         :1;      ///<BIT [1] ANA_CLK100M_125M_EN
        uint32_t ANA_CLK100M_125M_SEL        :1;      ///<BIT [2] ANA_CLK100M_125M_SEL
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} OutputInterfaceCommonRegister0_t;

/// @brief 0xA360
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XDATA_MEM_CHECKSUM_RESET_CMN :1;      ///<BIT [0] XDATA_MEM_CHECKSUM_RESET_CMN
        uint32_t XDATA_MEM_CHECKSUM_PASS_CMN :1;      ///<BIT [1] XDATA_MEM_CHECKSUM_PASS_CMN
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} XdataMemoryCmnChecksum2_t;

/// @brief 0xA364
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t ROM_ERR_ADDR_15_0           :16;     ///<BIT [31:16] ROM_ERR_ADDR_15_0
    } b;
} CmnMcuWatchDongTimerControlRegister1_t;

/// @brief 0xA3B4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SET_INT_ISR_LANE0           :1;      ///<BIT [0] SET_INT_ISR_LANE0
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t SET_INT_ISR_LANE1           :1;      ///<BIT [8] SET_INT_ISR_LANE1
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} McuIntRegister1_t;

/// @brief 0xA3F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_MCU_REMOTE_REQ          :1;      ///<BIT [0] PHY_MCU_REMOTE_REQ
        uint32_t PHY_MCU_REMOTE_ACK          :1;      ///<BIT [1] PHY_MCU_REMOTE_ACK
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] rsvd_2_15
        uint32_t PRAM_ECC_ERR_ADDR_15_0      :16;     ///<BIT [31:16] PRAM_ECC_ERR_ADDR_15_0
    } b;
} CommonRegister_t;

/// @brief 0xA3F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t CID1_7_0                    :8;      ///<BIT [23:16] CID1_7_0
        uint32_t CID0_3_0                    :4;      ///<BIT [27:24] CID0_3_0
        uint32_t CID0_7_4                    :4;      ///<BIT [31:28] CID0_7_4
    } b;
} ChipId_t;

/// @brief 0xA3FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_28                   :29;     ///<BIT [28:0] rsvd_0_28
        uint32_t PHY_LANE_NUM_2_0            :3;      ///<BIT [31:29] PHY_LANE_NUM_2_0
    } b;
} ChipIdRegister1_t;

/// @brief 0xE600
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FW_BUILD_VER_7_0            :8;      ///<BIT [7:0] FW_BUILD_VER_7_0
        uint32_t FW_PATCH_VER_7_0            :8;      ///<BIT [15:8] FW_PATCH_VER_7_0
        uint32_t FW_MINOR_VER_7_0            :8;      ///<BIT [23:16] FW_MINOR_VER_7_0
        uint32_t FW_MAJOR_VER_7_0            :8;      ///<BIT [31:24] FW_MAJOR_VER_7_0
    } b;
} FirmwareRevision_t;

/// @brief 0xE604
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ETHERNET_CFG_1_0            :2;      ///<BIT [1:0] ETHERNET_CFG_1_0
        uint32_t LCPLL_LANE_SEL              :1;      ///<BIT [2] LCPLL_LANE_SEL
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t TX_LANE_ALIGN_OFF           :1;      ///<BIT [4] TX_LANE_ALIGN_OFF
        uint32_t RSVD_5_6                    :2;      ///<BIT [6:5] rsvd_5_6
        uint32_t FORCE_PARTIAL_PU_RX_ON      :1;      ///<BIT [7] FORCE_PARTIAL_PU_RX_ON
        uint32_t CAL_DONE                    :1;      ///<BIT [8] CAL_DONE
        uint32_t MCU_INIT_DONE               :1;      ///<BIT [9] MCU_INIT_DONE
        uint32_t RSVD_10_16                  :7;      ///<BIT [16:10] rsvd_10_16
        uint32_t EXT_FORCE_CAL_DONE          :1;      ///<BIT [17] EXT_FORCE_CAL_DONE
        uint32_t BYPASS_DELAY_2_0            :3;      ///<BIT [20:18] BYPASS_DELAY_2_0
        uint32_t BYPASS_POWER_ON_DELAY       :1;      ///<BIT [21] BYPASS_POWER_ON_DELAY
        uint32_t BYPASS_XDAT_INIT            :1;      ///<BIT [22] BYPASS_XDAT_INIT
        uint32_t BYPASS_SPEED_TABLE_LOAD     :1;      ///<BIT [23] BYPASS_SPEED_TABLE_LOAD
        uint32_t FORCE_CONT_CAL_SKIP         :1;      ///<BIT [24] FORCE_CONT_CAL_SKIP
        uint32_t RSVD_25                     :1;      ///<BIT [25] rsvd_25
        uint32_t TRAIN_SIM_EN                :1;      ///<BIT [26] TRAIN_SIM_EN
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t FAST_POWER_ON_EN            :1;      ///<BIT [28] FAST_POWER_ON_EN
        uint32_t APTA_TRAIN_SIM_EN           :1;      ///<BIT [29] APTA_TRAIN_SIM_EN
        uint32_t APTA_TRAIN_CMD_IF_EN        :1;      ///<BIT [30] APTA_TRAIN_CMD_IF_EN
        uint32_t VIRTUAL_TDR_SIM_EN          :1;      ///<BIT [31] VIRTUAL_TDR_SIM_EN
    } b;
} CalibrationEnableControl_t;

/// @brief 0xE620
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAL_PROC_TT2FF_7_0          :8;      ///<BIT [7:0] CAL_PROC_TT2FF_7_0
        uint32_t CAL_PROC_SS2TT_7_0          :8;      ///<BIT [15:8] CAL_PROC_SS2TT_7_0
        uint32_t CAL_PROC_SUBSS_7_0          :8;      ///<BIT [23:16] CAL_PROC_SUBSS_7_0
        uint32_t CAL_SQ_THRESH_IN_7_0        :8;      ///<BIT [31:24] CAL_SQ_THRESH_IN_7_0
    } b;
} CalibrationCfg7_t;

/// @brief 0xE624
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t CAL_TEMPC_DAC_SEL_7_0       :8;      ///<BIT [15:8] CAL_TEMPC_DAC_SEL_7_0
        uint32_t CAL_TEMPC_MUX_SEL_7_0       :8;      ///<BIT [23:16] CAL_TEMPC_MUX_SEL_7_0
        uint32_t CAL_TEMPC_MUX_HOLD_SEL_7_0  :8;      ///<BIT [31:24] CAL_TEMPC_MUX_HOLD_SEL_7_0
    } b;
} CalibrationResult0_t;

/// @brief 0xE628
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIPE4_EN                    :1;      ///<BIT [0] PIPE4_EN
        uint32_t TX_TRAIN_MODE               :1;      ///<BIT [1] TX_TRAIN_MODE
        uint32_t RSVD_2_23                   :22;     ///<BIT [23:2] rsvd_2_23
        uint32_t LOCAL_TX_PRESET_INDEX_3_0   :4;      ///<BIT [27:24] LOCAL_TX_PRESET_INDEX_3_0
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} TrainInterfaceConfig_t;

/// @brief 0xE62C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PHY_GEN_MAX_3_0             :4;      ///<BIT [3:0] PHY_GEN_MAX_3_0
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] rsvd_4_15
        uint32_t AUTO_RX_INIT_EN             :1;      ///<BIT [16] AUTO_RX_INIT_EN
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} CalibrationCfg8_t;

/// @brief 0xE650
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MASTER_MCU_SEL_7_0          :8;      ///<BIT [7:0] MASTER_MCU_SEL_7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} McuCfg0_t;

/// @brief 0xE65C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCU_FREQ_15_0               :16;     ///<BIT [15:0] MCU_FREQ_15_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} McuCfg1_t;

typedef struct
{
    uint8_t rsvd100c0000[16];                                               // 0x0 :  / 
    AnalogRegister4_t analogRegister4;                                      // 0x10 : uphy14_trx_anareg_bot_4 / Analog Register 4
    uint8_t rsvd14[56];                                                     // 0x14 : rsvd_14 / rsvd_14
    AnalogRegister19_t analogRegister19;                                    // 0x4C : uphy14_trx_anareg_bot_19 / Analog Register 19
    uint8_t rsvd50[20];                                                     // 0x50 : rsvd_50 / rsvd_50
    AnalogRegister25_t analogRegister25;                                    // 0x64 : uphy14_trx_anareg_bot_25 / Analog Register 25
    uint8_t rsvd68[416];                                                    // 0x68 : rsvd_68 / rsvd_68
    AnalogRegister130_t analogRegister130;                                  // 0x208 : uphy14_trx_anareg_top_130 / Analog Register 130
    uint8_t rsvd20c[8];                                                     // 0x20C : rsvd_20c / rsvd_20c
    AnalogRegister133_t analogRegister133;                                  // 0x214 : uphy14_trx_anareg_top_133 / Analog Register 133
    uint8_t rsvd218[44];                                                    // 0x218 : rsvd_218 / rsvd_218
    AnalogRegister145_t analogRegister145;                                  // 0x244 : uphy14_trx_anareg_top_145 / Analog Register 145
    uint8_t rsvd248[7608];                                                  // 0x248 : rsvd_248 / rsvd_248
    PowerControlTxLaneRegister1_t powerControlTxLaneRegister1;              // 0x2000 : pm_ctrl_tx_lane_reg1_lane / Power Control Tx Lane Register 1
    PowerControlTxLaneRegister2_t powerControlTxLaneRegister2;              // 0x2004 : pm_ctrl_tx_lane_reg2_lane / Power Control Tx Lane Register 2
    InputInterfaceTxLaneReg0_t inputInterfaceTxLaneReg0;                    // 0x2008 : input_tx_pin_reg0_lane / Input Interface Tx Lane Reg0
    InputInterfaceTxLaneReg1_t inputInterfaceTxLaneReg1;                    // 0x200C : input_tx_pin_reg1_lane / Input Interface Tx Lane Reg1
    InputInterfaceTxLaneReg2_t inputInterfaceTxLaneReg2;                    // 0x2010 : input_tx_pin_reg2_lane / Input Interface Tx Lane Reg2
    InputInterfaceTxLaneReg3_t inputInterfaceTxLaneReg3;                    // 0x2014 : input_tx_pin_reg3_lane / Input Interface Tx Lane Reg3
    uint8_t rsvd2018[8];                                                    // 0x2018 : rsvd_2018 / rsvd_2018
    ClockGenTxLaneReg1_t clockGenTxLaneReg1;                                // 0x2020 : clkgen_tx_lane_reg1_lane / Clock Gen Tx Lane Reg1
    TxClockAndDataSpeedConvert_t txClockAndDataSpeedConvert;                // 0x2024 : tx_speed_convert_lane / Tx Clock and Data Speed Convert
    uint8_t rsvd2028[8];                                                    // 0x2028 : rsvd_2028 / rsvd_2028
    SpeedControlTxLaneRegister1_t speedControlTxLaneRegister1;              // 0x2030 : spd_ctrl_tx_lane_reg1_lane / Speed Control Tx Lane Register 1
    TxSystemLaneReg_t txSystemLaneReg;                                      // 0x2034 : tx_system_lane / Tx System Lane Reg
    uint8_t rsvd2038[36];                                                   // 0x2038 : rsvd_2038 / rsvd_2038
    TestBusControlRegister_t testBusControlRegister;                        // 0x205C : mon_top / Test Bus Control Register
    uint8_t rsvd2060[160];                                                  // 0x2060 : rsvd_2060 / rsvd_2060
    PowerControlRxLaneRegister1_t powerControlRxLaneRegister1;              // 0x2100 : pm_ctrl_rx_lane_reg1_lane / Power Control Rx Lane Register1
    RxSystemLane_t rxSystemLane;                                            // 0x2104 : rx_system_lane / Rx System Lane
    InputInterfaceRegisterForRxLane0_t inputInterfaceRegisterForRxLane0;    // 0x2108 : input_rx_pin_reg0_lane / Input Interface Register For Rx Lane0
    InputInterfaceRegisterForRxLane1_t inputInterfaceRegisterForRxLane1;    // 0x210C : input_rx_pin_reg1_lane / Input Interface Register For Rx Lane1
    InputInterfaceRegisterForRxLane2_t inputInterfaceRegisterForRxLane2;    // 0x2110 : input_rx_pin_reg2_lane / Input Interface Register For Rx Lane2
    uint8_t rsvd2114[8];                                                    // 0x2114 : rsvd_2114 / rsvd_2114
    ClockGenRxLaneReg1_t clockGenRxLaneReg1;                                // 0x211C : clkgen_rx_lane_reg1_lane / Clock Gen Rx Lane Reg1
    FrameSyncDetectionReg0_t frameSyncDetectionReg0;                        // 0x2120 : frame_sync_det_reg0 / Frame Sync Detection Reg0
    FrameSyncDetectionReg1_t frameSyncDetectionReg1;                        // 0x2124 : frame_sync_det_reg1 / Frame Sync Detection Reg1
    uint8_t rsvd2128[20];                                                   // 0x2128 : rsvd_2128 / rsvd_2128
    CdrLockDetection_t cdrLockDetection;                                    // 0x213C : cdr_lock_reg / CDR Lock Detection
    uint8_t rsvd2140[8];                                                    // 0x2140 : rsvd_2140 / rsvd_2140
    RxDataPathRegiser_t rxDataPathRegiser;                                  // 0x2148 : rx_data_path_reg / Rx Data Path Regiser
    uint8_t rsvd214c[20];                                                   // 0x214C : rsvd_214c / rsvd_214c
    DtlRelatedRegister0_t dtlRelatedRegister0;                              // 0x2160 : dtl_reg0 / DTL Related Register 0
    DtlRelatedRegister1_t dtlRelatedRegister1;                              // 0x2164 : dtl_reg1 / DTL Related Register 1
    DtlRelatedRegister2_t dtlRelatedRegister2;                              // 0x2168 : dtl_reg2 / DTL Related Register 2
    uint8_t rsvd216c[4];                                                    // 0x216C : rsvd_216c / rsvd_216c
    SquelchGlitchFilterControl_t squelchGlitchFilterControl;                // 0x2170 : sq_reg0 / Squelch Glitch Filter Control
    uint8_t rsvd2174[140];                                                  // 0x2174 : rsvd_2174 / rsvd_2174
    McuControlRegister_t mcuControlRegister;                                // 0x2200 : mcu_control_lane / MCU Control Register
    uint8_t rsvd2204[12];                                                   // 0x2204 : rsvd_2204 / rsvd_2204
    LaneSystemControl_t laneSystemControl;                                  // 0x2210 : lane_system0 / Lane System Control
    uint8_t rsvd2214[128];                                                  // 0x2214 : rsvd_2214 / rsvd_2214
    LaneMemoryControlRegister1_t laneMemoryControlRegister1;                // 0x2294 : mcu_mem_reg2_lane / Lane Memory Control Register 1
    uint8_t rsvd2298[76];                                                   // 0x2298 : rsvd_2298 / rsvd_2298
    McuCommandRegister0_t mcuCommandRegister0;                              // 0x22E4 : mcu_command0 / MCU Command Register 0
    uint8_t rsvd22e8[12];                                                   // 0x22E8 : rsvd_22e8 / rsvd_22e8
    MemoryLaneEccErrorAddr_t memoryLaneEccErrorAddr;                        // 0x22F4 : mem_ecc_err_address0 / MEMORY LANE ECC ERROR ADDR
    uint32_t xdataMemoryLaneChecksum0XdataMemChecksumExpLane310;            // 0x22F8 : xdata_mem_checksum_lane0 / XDATA MEMORY LANE CHECKSUM Registers 0
    uint32_t xdataMemoryLaneChecksum1XdataMemChecksumLane310;               // 0x22FC : xdata_mem_checksum_lane1 / XDATA MEMORY LANE CHECKSUM Registers 1
    Comphy32gPipe5X21p2v12ffcR2p0RegmidasMainControlRegister_t comphy32gPipe5X21p2v12ffcR2p0RegmidasMainControlRegister;// 0x2300 : pt_control0 / Main Control Register
    DetailControlRegister_t detailControlRegister;                          // 0x2304 : pt_control1 / Detail Control Register
    uint32_t comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern0PtUserPatternLane7948;// 0x2308 : pt_user_pattern0 / User Defined Pattern0
    uint32_t comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern1PtUserPatternLane4716;// 0x230C : pt_user_pattern1 / User Defined Pattern1
    Comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern2_t comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern2;// 0x2310 : pt_user_pattern2 / User Defined Pattern2
    uint32_t patternCounter0PtCntLane4716;                                  // 0x2314 : pt_counter0 / Pattern Counter0
    PatternCounter1_t patternCounter1;                                      // 0x2318 : pt_counter1 / Pattern Counter1
    uint32_t patternCounter2PtErrCntLane310;                                // 0x231C : pt_counter2 / Pattern Counter2
    uint8_t rsvd2320[232];                                                  // 0x2320 : rsvd_2320 / rsvd_2320
    DfeControl2_t dfeControl2;                                              // 0x2408 : dfe_ctrl_reg2 / DFE Control 2
    uint8_t rsvd240c[4];                                                    // 0x240C : rsvd_240c / rsvd_240c
    DfeAndEomClockResetControl_t dfeAndEomClockResetControl;                // 0x2410 : rx_eq_clk_ctrl / Dfe And Eom Clock Reset Control
    uint8_t rsvd2414[124];                                                  // 0x2414 : rsvd_2414 / rsvd_2414
    DfeTapSignMagnitudeReadbackEven4_t dfeTapSignMagnitudeReadbackEven4;    // 0x2490 : dfe_read_even_sm_reg4 / DFE TAP SIGN_MAGNITUDE READBACK EVEN 4
    uint8_t rsvd2494[12];                                                   // 0x2494 : rsvd_2494 / rsvd_2494
    DfeTapSignMagnitudeReadbackOdd0_t dfeTapSignMagnitudeReadbackOdd0[2];   // 0x24A0 : dfe_read_odd_sm_reg0 / DFE TAP SIGN_MAGNITUDE READBACK ODD 0
    DfeTapSignMagnitudeReadbackOdd2_t dfeTapSignMagnitudeReadbackOdd2;      // 0x24A8 : dfe_read_odd_sm_reg2 / DFE TAP SIGN_MAGNITUDE READBACK ODD 2
    DfeTapSignMagnitudeReadbackOdd3_t dfeTapSignMagnitudeReadbackOdd3;      // 0x24AC : dfe_read_odd_sm_reg3 / DFE TAP SIGN_MAGNITUDE READBACK ODD 3
    DfeTapSignMagnitudeReadbackOdd4_t dfeTapSignMagnitudeReadbackOdd4[2];   // 0x24B0 : dfe_read_odd_sm_reg4 / DFE TAP SIGN_MAGNITUDE READBACK ODD 4
    DfeTapSignMagnitudeReadbackOdd6_t dfeTapSignMagnitudeReadbackOdd6;      // 0x24B8 : dfe_read_odd_sm_reg6 / DFE TAP SIGN_MAGNITUDE READBACK ODD 6
    DfeTapSignMagnitudeReadbackOdd7_t dfeTapSignMagnitudeReadbackOdd7;      // 0x24BC : dfe_read_odd_sm_reg7 / DFE TAP SIGN_MAGNITUDE READBACK ODD 7
    uint8_t rsvd24c0[128];                                                  // 0x24C0 : rsvd_24c0 / rsvd_24c0
    DfeSettlement0_t dfeSettlement0;                                        // 0x2540 : dfe_static_lane_reg0 / DFE SETTLEMENT 0
    uint8_t rsvd2544[60];                                                   // 0x2544 : rsvd_2544 / rsvd_2544
    EomControlReg_t eomControlReg;                                          // 0x2580 : eom_reg0 / EOM CONTROL REG
    uint8_t rsvd2584[124];                                                  // 0x2584 : rsvd_2584 / rsvd_2584
    DmeEncoderRegister0_t dmeEncoderRegister0;                              // 0x2600 : dme_enc_reg0 / DME Encoder Register 0
    DmeEncoderRegister1_t dmeEncoderRegister1[2];                           // 0x2604 : dme_enc_reg1 / DME Encoder Register 1
    DmeDecoderRegister0_t dmeDecoderRegister0;                              // 0x260C : dme_dec_reg0 / DME Decoder Register 0
    DmeDecoderRegister1_t dmeDecoderRegister1;                              // 0x2610 : dme_dec_reg1 / DME Decoder Register 1
    TxTrainingInterfaceRegister0_t txTrainingInterfaceRegister0;            // 0x2614 : tx_train_if_reg0 / Tx Training Interface Register 0
    TxTrainingInterfaceRegister1_t txTrainingInterfaceRegister1;            // 0x2618 : tx_train_if_reg1 / Tx Training Interface Register 1
    TxTrainingInterfaceRegister2_t txTrainingInterfaceRegister2;            // 0x261C : tx_train_if_reg2 / Tx Training Interface Register 2
    TxTrainingInterfaceRegister3_t txTrainingInterfaceRegister3;            // 0x2620 : tx_train_if_reg3 / Tx Training Interface Register 3
    TxTrainingPatternRegister0_t txTrainingPatternRegister0;                // 0x2624 : tx_train_patttern_reg0 / Tx Training Pattern Register 0
    TxTrainingDriverRegister0_t txTrainingDriverRegister0;                  // 0x2628 : tx_train_driver_reg0 / Tx Training Driver Register 0
    TxTrainingDriverRegister1_t txTrainingDriverRegister1;                  // 0x262C : tx_train_driver_reg1 / Tx Training Driver Register 1
    TxTrainingDriverRegister2_t txTrainingDriverRegister2;                  // 0x2630 : tx_train_driver_reg2 / Tx Training Driver Register 2
    uint8_t rsvd2634[24];                                                   // 0x2634 : rsvd_2634 / rsvd_2634
    TxEmphasisControlRegister0_t txEmphasisControlRegister0;                // 0x264C : tx_emph_ctrl_reg0 / Tx Emphasis Control Register 0
    LinkTrainMode0_t linkTrainMode0;                                        // 0x2650 : link_train_mode0 / Link Train Mode 0
    uint8_t rsvd2654[8];                                                    // 0x2654 : rsvd_2654 / rsvd_2654
    IntrRegister0_t intrRegister0[2];                                       // 0x265C : trx_train_if_interrupt_lane / Interrupt Register 0
    IntrRegister2_t intrRegister2;                                          // 0x2664 : trx_train_if_interrupt_clear_lane / Interrupt Register 2
    uint8_t rsvd2668[16];                                                   // 0x2668 : rsvd_2668 / rsvd_2668
    TxTrainControlLane_t txTrainControlLane;                                // 0x2678 : tx_train_ctrl_lane / Tx Train Control Lane
    TxTrainingInterfaceRegister8_t txTrainingInterfaceRegister8;            // 0x267C : tx_train_if_reg8 / Tx Training Interface Register 8
    uint8_t rsvd2680[6528];                                                 // 0x2680 : rsvd_2680 / rsvd_2680
    LaneCfg0_t laneCfg0;                                                    // 0x4000 : LANE_CFG0 / Lane Configuration 0
    LaneStatus0_t laneStatus0;                                              // 0x4004 : LANE_STATUS0 / Lane Status 0
    LaneCfgAndStatus2_t laneCfgAndStatus2;                                  // 0x4008 : LANE_CFG_STATUS2_LANE / Lane Configuration and Status 2
    LaneCfg2_t laneCfg2;                                                    // 0x400C : LANE_CFG2_LANE / Lane Configuration 2
    LaneCfg4_t laneCfg4;                                                    // 0x4010 : LANE_CFG4 / Lane Configuration 4
    LaneCfgAndStatus3_t laneCfgAndStatus3;                                  // 0x4014 : LANE_CFG_STATUS3_LANE / Lane Configuration and Status 3
    LanePie8DatapathCfg0_t lanePie8DatapathCfg0;                            // 0x4018 : LANE_DP_PIE8_CFG0_LANE / Lane PIE8 Datapath Configuration 0
    uint8_t rsvd401c[8];                                                    // 0x401C : rsvd_401c / rsvd_401c
    LaneEqualizationCfg0_t laneEqualizationCfg0;                            // 0x4024 : LANE_EQ_CFG0_LANE / Lane Equalization Configuration 0
    LaneEqualizationCfg1_t laneEqualizationCfg1;                            // 0x4028 : lane_eq_cfg1_lane / Lane Equalization Configuration 1
    uint8_t rsvd402c[36];                                                   // 0x402C : rsvd_402c / rsvd_402c
    LaneEqualizationCoefficientMaxSetting0_t laneEqualizationCoefficientMaxSetting0;// 0x4050 : lane_coeff_max0_lane / Lane Equalization Coefficient Max Setting 0
    LaneEqualizationRemoteSetting_t laneEqualizationRemoteSetting;          // 0x4054 : lane_remote_set_lane / Lane Equalization Remote Setting
    LaneEqualization16gCfg0_t laneEqualization16gCfg0;                      // 0x4058 : LANE_EQ_16G_CFG0_LANE / Lane Equalization 16G Configuration 0
    uint8_t rsvd405c[36];                                                   // 0x405C : rsvd_405c / rsvd_405c
    LaneEqualization16gCfg0_t laneEqualization32gCfg0;                      // 0x4080 : LANE_EQ_32G_CFG0_LANE / Lane Equalization 32G Configuration 0
    uint8_t rsvd4084[380];                                                  // 0x4084 : rsvd_4084 / rsvd_4084
    ResetAndClockControl_t resetAndClockControl;                            // 0x4200 : GLOB_RST_CLK_CTRL / Reset and Clock Control
    ClockSourceLow_t clockSourceLow;                                        // 0x4204 : GLOB_CLK_SRC_LO / Clock Source Low
    ClockSourceHigh_t clockSourceHigh;                                      // 0x4208 : GLOB_CLK_SRC_HI / Clock Source High
    Comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl_t comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl;// 0x420C : GLOB_MISC_CTRL / Miscellaneous Control
    DatapathAndSymbolAlignmentCfg_t datapathAndSymbolAlignmentCfg;          // 0x4210 : GLOB_DP_SAL_CFG / Datapath and Symbol Alignment Configuration
    SymbolAlignmentAlignedComWeight_t symbolAlignmentAlignedComWeight;      // 0x4214 : glob_dp_sal_cfg1 / Symbol Alignment Aligned COM Weight
    SymbolAlignmentMisalignedComWeight_t symbolAlignmentMisalignedComWeight;// 0x4218 : glob_dp_sal_cfg3 / Symbol Alignment Misaligned COM Weight
    ProtocolCfg0_t protocolCfg0;                                            // 0x421C : glob_protocol_cfg0 / Protocol Configuration 0
    PowerManagementTimingParameter1_t powerManagementTimingParameter1;      // 0x4220 : glob_pm_cfg0 / Power Management Timing Parameter 1
    CounterLaneAndTypeRegister_t counterLaneAndTypeRegister;                // 0x4224 : GLOB_COUNTER_CTRL / Counter Lane and Type Register
    CounterHighRegister_t counterHighRegister;                              // 0x4228 : GLOB_COUNTER_HI / Counter High Register
    PmAndDatapathClockControlOverride_t pmAndDatapathClockControlOverride;  // 0x422C : glob_pm_dp_ctrl / PM and Datapath Clock Control Override
    BlockAlignmentGoodBlockWeight_t blockAlignmentGoodBlockWeight;          // 0x4230 : glob_dp_bal_cfg0 / Block Alignment Good Block Weight
    BlockAlignmentBadBlockWeight_t blockAlignmentBadBlockWeight;            // 0x4234 : glob_dp_bal_cfg2 / Block Alignment Bad Block Weight
    BlockAlignmentSquelchDetect_t blockAlignmentSquelchDetect;              // 0x4238 : glob_dp_bal_cfg4 / Block Alignment Squelch Detect
    BistControlInput_t bistControlInput;                                    // 0x423C : GLOB_BIST_CTRL / BIST Control Input
    BistLaneAndType_t bistLaneAndType;                                      // 0x4240 : GLOB_BIST_LANE_TYPE / BIST Lane and Type
    BistLoginWindowStartCycle_t bistLoginWindowStartCycle;                  // 0x4244 : GLOB_BIST_START / BIST Login Window Start Cycle
    BistResultMask_t bistResultMask;                                        // 0x4248 : GLOB_BIST_Mask / BIST Result Mask
    BistCrcResult_t bistCrcResult;                                          // 0x424C : GLOB_BIST_RESULT / BIST CRC Result
    BistSequencerCfg_t bistSequencerCfg;                                    // 0x4250 : GLOB_BIST_SEQR_CFG / BIST Sequencer Configuration
    BistDataHighInput_t bistDataHighInput;                                  // 0x4254 : GLOB_BIST_DATA_HI / BIST Data High Input
    uint8_t rsvd4258[8];                                                    // 0x4258 : rsvd_4258 / rsvd_4258
    PipeRevisionId_t pipeRevisionId;                                        // 0x4260 : glob_pipe_revision / PIPE Revision ID
    L1SubstatesCfg_t l1SubstatesCfg;                                        // 0x4264 : GLOB_L1_SUBSTATES_CFG / L1 Substates Configuration
    uint8_t rsvd4268[5816];                                                 // 0x4268 : rsvd_4268 / rsvd_4268
    PhyIsolationDebugRegister8_t phyIsolationDebugRegister8;                // 0x5920 : input_pin_debug_pipe_reg8 / PHY Isolation Debug Register8
    uint8_t rsvd5924[4];                                                    // 0x5924 : rsvd_5924 / rsvd_5924
    PhyIsolationDebugRegister10_t phyIsolationDebugRegister10;              // 0x5928 : input_pin_debug_pipe_reg10 / PHY Isolation Debug Register10
    PhyIsolationDebugRegister11_t phyIsolationDebugRegister11;              // 0x592C : input_pin_debug_pipe_reg11 / PHY Isolation Debug Register11
    PhyIsolationDebugRegister12_t phyIsolationDebugRegister12;              // 0x5930 : input_pin_debug_pipe_reg12 / PHY Isolation Debug Register12
    uint8_t rsvd5934[1740];                                                 // 0x5934 : rsvd_5934 / rsvd_5934
    CalibrationControlLane1_t calibrationControlLane1;                      // 0x6000 : cal_ctrl1_lane / Calibration Control Lane 1
    uint8_t rsvd6004[4];                                                    // 0x6004 : rsvd_6004 / rsvd_6004
    CalibrationControlLane3_t calibrationControlLane3;                      // 0x6008 : cal_ctrl3_lane / Calibration Control Lane 3
    CalibrationControlLane4_t calibrationControlLane4;                      // 0x600C : cal_ctrl4_lane / Calibration Control Lane 4
    uint8_t rsvd6010[4];                                                    // 0x6010 : rsvd_6010 / rsvd_6010
    CalibrationResult4_t calibrationResult4;                                // 0x6014 : cal_save_data2_lane / Calibration Result 4
    uint8_t rsvd6018[4];                                                    // 0x6018 : rsvd_6018 / rsvd_6018
    PhyRemoteControlCommandLane_t phyRemoteControlCommandLane;              // 0x601C : PHY_REMOTE_CTRL_COMMAND_LANE / PHY Remote Control Command Lane
    uint32_t phyRemoteControlValueLanePhyRemoteCtrlValueLane310;            // 0x6020 : PHY_REMOTE_CTRL_VALUE_LANE / PHY Remote Control Value Lane
    uint32_t phyLocalValueLanePhyLocalValueLane310;                         // 0x6024 : PHY_LOCAL_VALUE_LANE / PHY Local Value Lane
    TrxTrainInterfaceTimerLane1_t trxTrainInterfaceTimerLane1;              // 0x6028 : trx_train_if_timers1_lane / TRX Train Interface Timer Lane 1
    TrxTrainInterfaceTimerLane2_t trxTrainInterfaceTimerLane2;              // 0x602C : trx_train_if_timers2_lane / TRX Train Interface Timer Lane 2
    TrxTrainInterfaceTimerEnableLane_t trxTrainInterfaceTimerEnableLane;    // 0x6030 : trx_train_if_timers_enable_lane / TRX Train Interface Timer Enable Lane
    uint8_t rsvd6034[4];                                                    // 0x6034 : rsvd_6034 / rsvd_6034
    FirmwareDfeControl1_t firmwareDfeControl1;                              // 0x6038 : dfe_control_1 / Firmware DFE Control 1
    uint8_t rsvd603c[8];                                                    // 0x603C : rsvd_603c / rsvd_603c
    FirmwareDfeControl3_t firmwareDfeControl3;                              // 0x6044 : dfe_control_3 / Firmware DFE Control 3
    uint8_t rsvd6048[4];                                                    // 0x6048 : rsvd_6048 / rsvd_6048
    FirmwareDfeControl5_t firmwareDfeControl5;                              // 0x604C : dfe_control_5 / Firmware DFE Control 5
    uint8_t rsvd6050[8];                                                    // 0x6050 : rsvd_6050 / rsvd_6050
    FirmwareTrainControl2_t firmwareTrainControl2;                          // 0x6058 : train_control_2 / Firmware Train Control 2
    uint8_t rsvd605c[8];                                                    // 0x605C : rsvd_605c / rsvd_605c
    DllCalibration_t dllCalibration;                                        // 0x6064 : dll_cal / DLL Calibration
    uint8_t rsvd6068[4];                                                    // 0x6068 : rsvd_6068 / rsvd_6068
    TrainParameters1_t trainParameters1;                                    // 0x606C : train_para_1 / Train Parameters 1
    TrainParameters2_t trainParameters2;                                    // 0x6070 : train_para_2 / Train Parameters 2
    TrainParameters3_t trainParameters3;                                    // 0x6074 : train_para_3 / Train Parameters 3
    FirmwareDfeControl6_t firmwareDfeControl6;                              // 0x6078 : dfe_control_6 / Firmware DFE Control 6
    uint8_t rsvd607c[4];                                                    // 0x607C : rsvd_607c / rsvd_607c
    FirmwareDfeTest1_t firmwareDfeTest1;                                    // 0x6080 : dfe_test_1 / Firmware DFE Test 1
    uint8_t rsvd6084[8];                                                    // 0x6084 : rsvd_6084 / rsvd_6084
    FirmwareDfeControl7_t firmwareDfeControl7;                              // 0x608C : dfe_control_7 / Firmware DFE Control 7
    uint8_t rsvd6090[16];                                                   // 0x6090 : rsvd_6090 / rsvd_6090
    FirmwareCdsControl0_t firmwareCdsControl0;                              // 0x60A0 : cds_ctrl_reg0 / Firmware CDS Control 0
    FirmwareCdsControl1_t firmwareCdsControl1;                              // 0x60A4 : cds_ctrl_reg1 / Firmware CDS Control 1
    uint32_t firmwareEsmPopPCounterLowEomPopPCntLane310;                    // 0x60A8 : esm_pop_p_cnt_low_lane / Firmware ESM Pop_p Counter Low
    uint32_t firmwareEsmErrPCounterLowEomErrPCntLane310;                    // 0x60AC : esm_err_p_cnt_low_lane / Firmware ESM Err_p Counter Low
    FirmwareEsmCounterHigh_t firmwareEsmCounterHigh;                        // 0x60B0 : esm_err_pop_cnt_high_lane / Firmware ESM Counter High
    uint32_t rsvd60b4[10];                                                  // 0x60B4 : rsvd_60b4 / rsvd_60b4
    uint32_t firmwareEsmPopNCounterLowEomPopNCntLane310;                    // 0x60DC : esm_pop_n_cnt_low_lane / Firmware ESM Pop_n Counter Low
    uint32_t firmwareEsmErrNCounterLowEomErrNCntLane310;                    // 0x60E0 : esm_err_n_cnt_low_lane / Firmware ESM Err_n Counter Low
    uint8_t rsvd60e4[8480];                                                 // 0x60E4 : rsvd_60e4 / rsvd_60e4
    CommonAnalogRegister129_t commonAnalogRegister129;                      // 0x8204 : uphy14_cmn_anareg_top_129 / Common Analog Register 129
    uint8_t rsvd8208[32];                                                   // 0x8208 : rsvd_8208 / rsvd_8208
    CommonAnalogRegister129_t commonAnalogRegister138;                      // 0x8228 : uphy14_cmn_anareg_top_138 / Common Analog Register 138
    uint8_t rsvd822c[7644];                                                 // 0x822C : rsvd_822c / rsvd_822c
    DtxRegister0_t dtxRegister0;                                            // 0xA008 : dtx_reg0 / DTX Register 0
    uint8_t rsvdA00c[4];                                                    // 0xA00C : rsvd_a00c / rsvd_a00c
    DtxRegister2_t dtxRegister2;                                            // 0xA010 : dtx_reg2 / DTX Register 2
    uint8_t rsvdA014[4];                                                    // 0xA014 : rsvd_a014 / rsvd_a014
    DtxRegister4_t dtxRegister4;                                            // 0xA018 : dtx_reg4 / DTX Register 4
    uint8_t rsvdA01c[12];                                                   // 0xA01C : rsvd_a01c / rsvd_a01c
    DtxRegister5_t dtxRegister5;                                            // 0xA028 : dtx_reg5 / DTX Register 5
    Sris0_t sris0;                                                          // 0xA02C : sris_reg0 / SRIS 0
    Sris1_t sris1;                                                          // 0xA030 : sris_reg1 / SRIS 1
    uint8_t rsvdA034[460];                                                  // 0xA034 : rsvd_a034 / rsvd_a034
    McuCmnControlRegister0_t mcuCmnControlRegister0;                        // 0xA200 : mcu_control_0 / MCU CMN Control Register 0
    McuCmnControlRegister1_t mcuCmnControlRegister1[2];                     // 0xA204 : mcu_control_1 / MCU CMN Control Register 1
    uint8_t rsvdA20c[16];                                                   // 0xA20C : rsvd_a20c / rsvd_a20c
    MemoryControlRegister0_t memoryControlRegister0;                        // 0xA21C : memory_control_0 / Memory Control Register 0
    uint8_t rsvdA220[4];                                                    // 0xA220 : rsvd_a220 / rsvd_a220
    uint32_t memoryControlRegister2PmemChecksumExp310;                      // 0xA224 : memory_control_2 / Memory Control Register 2
    uint32_t memoryControlRegister3PmemChecksum310;                         // 0xA228 : memory_control_3 / Memory Control Register 3
    MemoryControlRegister4_t memoryControlRegister4;                        // 0xA22C : memory_control_4 / Memory Control Register 4
    uint8_t rsvdA230[20];                                                   // 0xA230 : rsvd_a230 / rsvd_a230
    MemoryCmnEccErrorAddr_t memoryCmnEccErrorAddr;                          // 0xA244 : mem_cmn_ecc_err_address0 / MEMORY CMN ECC ERROR ADDR
    uint8_t rsvdA248[168];                                                  // 0xA248 : rsvd_a248 / rsvd_a248
    ApbBusControlRegister_t apbBusControlRegister;                          // 0xA2F0 : apb_control_reg / APB Bus Control Register
    uint8_t rsvdA2f4[12];                                                   // 0xA2F4 : rsvd_a2f4 / rsvd_a2f4
    CommonTest0_t commonTest0;                                              // 0xA300 : test0 / Common Test Registers 0
    uint8_t rsvdA304[4];                                                    // 0xA304 : rsvd_a304 / rsvd_a304
    CommonTest2_t commonTest2;                                              // 0xA308 : test2 / Common Test Registers 2
    CommonTest3_t commonTest3;                                              // 0xA30C : test3 / Common Test Registers 3
    CommonTest0_t commonTest4;                                              // 0xA310 : test4 / Common Test Registers 4
    CommonSystem_t commonSystem;                                            // 0xA314 : system / Common System Registers
    PowerControlCommonRegister1_t powerControlCommonRegister1;              // 0xA318 : pm_cmn_reg1 / Power Control Common Register 1
    InputInterfaceRegister0_t inputInterfaceRegister0;                      // 0xA31C : input_cmn_pin_reg0 / Input Interface Register0
    InputInterfaceRegister1_t inputInterfaceRegister1;                      // 0xA320 : input_cmn_pin_reg1 / Input Interface Register1
    InputInterfaceRegister2_t inputInterfaceRegister2;                      // 0xA324 : input_cmn_pin_reg2 / Input Interface Register2
    uint8_t rsvdA328[8];                                                    // 0xA328 : rsvd_a328 / rsvd_a328
    PllCalibrationRelatedRegister1_t pllCalibrationRelatedRegister1;        // 0xA330 : pllcal_reg1 / PLL Calibration Related Register 1
    ClockGenCmnReg1_t clockGenCmnReg1;                                      // 0xA334 : clkgen_cmn_reg1 / Clock Gen Cmn Reg1
    SpeedControlCommonRegister1_t speedControlCommonRegister1;              // 0xA338 : spd_cmn_reg1 / Speed Control Common Register 1
    OutputInterfaceCommonRegister0_t outputInterfaceCommonRegister0;        // 0xA33C : output_cmn_pin_reg0 / Output Interface Common Register0
    uint8_t rsvdA340[24];                                                   // 0xA340 : rsvd_a340 / rsvd_a340
    uint32_t xdataMemoryCmnChecksum0XdataMemChecksumExpCmn310;              // 0xA358 : xdata_mem_checksum_cmn_0 / XDATA MEMORY CMN CHECKSUM Registers 0
    uint32_t xdataMemoryCmnChecksum1XdataMemChecksumCmn310;                 // 0xA35C : xdata_mem_checksum_cmn_1 / XDATA MEMORY CMN CHECKSUM Registers 1
    XdataMemoryCmnChecksum2_t xdataMemoryCmnChecksum2;                      // 0xA360 : xdata_mem_checksum_cmn_2 / XDATA MEMORY CMN CHECKSUM Registers 2
    CmnMcuWatchDongTimerControlRegister1_t cmnMcuWatchDongTimerControlRegister1;// 0xA364 : mcu_sdt_cmn / CMN MCU Watch Dong Timer Control Register 1
    uint8_t rsvdA368[76];                                                   // 0xA368 : rsvd_a368 / rsvd_a368
    McuIntRegister1_t mcuIntRegister1;                                      // 0xA3B4 : set_lane_isr / MCU  INT Register 1
    uint8_t rsvdA3b8[60];                                                   // 0xA3B8 : rsvd_a3b8 / rsvd_a3b8
    CommonRegister_t commonRegister;                                        // 0xA3F4 : cmn_mcu_reg / Common Register
    ChipId_t chipId;                                                        // 0xA3F8 : cid_reg0 / Chip ID
    ChipIdRegister1_t chipIdRegister1;                                      // 0xA3FC : cid_reg1 / Chip ID Register 1
    uint8_t rsvdA400[16896];                                                // 0xA400 : rsvd_a400 / rsvd_a400
    FirmwareRevision_t firmwareRevision;                                    // 0xE600 : FW_Rev / Firmware Revision
    CalibrationEnableControl_t calibrationEnableControl;                    // 0xE604 : control_config0 / Calibration Enable Control
    uint8_t rsvdE608[24];                                                   // 0xE608 : rsvd_e608 / rsvd_e608
    CalibrationCfg7_t calibrationCfg7;                                      // 0xE620 : control_config7 / Calibration Configuration 7
    CalibrationResult0_t calibrationResult0;                                // 0xE624 : cal_data0 / Calibration Result 0
    TrainInterfaceConfig_t trainInterfaceConfig;                            // 0xE628 : train_if_config / Train Interface Config
    CalibrationCfg8_t calibrationCfg8;                                      // 0xE62C : control_config8 / Calibration Configuration 8
    uint8_t rsvdE630[32];                                                   // 0xE630 : rsvd_e630 / rsvd_e630
    McuCfg0_t mcuCfg0;                                                      // 0xE650 : mcu_config / MCU Configuration 0
    uint8_t rsvdE654[8];                                                    // 0xE654 : rsvd_e654 / rsvd_e654
    McuCfg1_t mcuCfg1;                                                      // 0xE65C : mcu_config1 / MCU Configuration 1
    uint8_t endPadding[72096];                                              //  :  / 
} Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t;

COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister4)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister19)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister25)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister130)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister133)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,analogRegister145)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,powerControlTxLaneRegister1)==0x2000,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,powerControlTxLaneRegister2)==0x2004,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceTxLaneReg0)==0x2008,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceTxLaneReg1)==0x200C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceTxLaneReg2)==0x2010,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceTxLaneReg3)==0x2014,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,clockGenTxLaneReg1)==0x2020,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txClockAndDataSpeedConvert)==0x2024,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,speedControlTxLaneRegister1)==0x2030,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txSystemLaneReg)==0x2034,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,testBusControlRegister)==0x205C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,powerControlRxLaneRegister1)==0x2100,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,rxSystemLane)==0x2104,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegisterForRxLane0)==0x2108,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegisterForRxLane1)==0x210C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegisterForRxLane2)==0x2110,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,clockGenRxLaneReg1)==0x211C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,frameSyncDetectionReg0)==0x2120,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,frameSyncDetectionReg1)==0x2124,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,cdrLockDetection)==0x213C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,rxDataPathRegiser)==0x2148,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtlRelatedRegister0)==0x2160,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtlRelatedRegister1)==0x2164,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtlRelatedRegister2)==0x2168,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,squelchGlitchFilterControl)==0x2170,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuControlRegister)==0x2200,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneSystemControl)==0x2210,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneMemoryControlRegister1)==0x2294,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuCommandRegister0)==0x22E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryLaneEccErrorAddr)==0x22F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,xdataMemoryLaneChecksum0XdataMemChecksumExpLane310)==0x22F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,xdataMemoryLaneChecksum1XdataMemChecksumLane310)==0x22FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,comphy32gPipe5X21p2v12ffcR2p0RegmidasMainControlRegister)==0x2300,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,detailControlRegister)==0x2304,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern0PtUserPatternLane7948)==0x2308,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern1PtUserPatternLane4716)==0x230C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,comphy32gPipe5X21p2v12ffcR2p0RegmidasUserDefinedPattern2)==0x2310,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,patternCounter0PtCntLane4716)==0x2314,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,patternCounter1)==0x2318,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,patternCounter2PtErrCntLane310)==0x231C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeControl2)==0x2408,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeAndEomClockResetControl)==0x2410,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeTapSignMagnitudeReadbackEven4)==0x2490,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeTapSignMagnitudeReadbackOdd2)==0x24A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeTapSignMagnitudeReadbackOdd3)==0x24AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeTapSignMagnitudeReadbackOdd6)==0x24B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeTapSignMagnitudeReadbackOdd7)==0x24BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dfeSettlement0)==0x2540,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,eomControlReg)==0x2580,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dmeEncoderRegister0)==0x2600,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dmeDecoderRegister0)==0x260C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dmeDecoderRegister1)==0x2610,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingInterfaceRegister0)==0x2614,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingInterfaceRegister1)==0x2618,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingInterfaceRegister2)==0x261C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingInterfaceRegister3)==0x2620,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingPatternRegister0)==0x2624,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingDriverRegister0)==0x2628,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingDriverRegister1)==0x262C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingDriverRegister2)==0x2630,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txEmphasisControlRegister0)==0x264C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,linkTrainMode0)==0x2650,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,intrRegister2)==0x2664,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainControlLane)==0x2678,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,txTrainingInterfaceRegister8)==0x267C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneCfg0)==0x4000,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneStatus0)==0x4004,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneCfgAndStatus2)==0x4008,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneCfg2)==0x400C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneCfg4)==0x4010,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneCfgAndStatus3)==0x4014,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,lanePie8DatapathCfg0)==0x4018,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneEqualizationCfg0)==0x4024,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneEqualizationCfg1)==0x4028,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneEqualizationCoefficientMaxSetting0)==0x4050,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,laneEqualizationRemoteSetting)==0x4054,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,resetAndClockControl)==0x4200,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,clockSourceLow)==0x4204,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,clockSourceHigh)==0x4208,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl)==0x420C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,datapathAndSymbolAlignmentCfg)==0x4210,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,symbolAlignmentAlignedComWeight)==0x4214,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,symbolAlignmentMisalignedComWeight)==0x4218,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,protocolCfg0)==0x421C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,powerManagementTimingParameter1)==0x4220,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,counterLaneAndTypeRegister)==0x4224,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,counterHighRegister)==0x4228,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,pmAndDatapathClockControlOverride)==0x422C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,blockAlignmentGoodBlockWeight)==0x4230,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,blockAlignmentBadBlockWeight)==0x4234,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,blockAlignmentSquelchDetect)==0x4238,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistControlInput)==0x423C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistLaneAndType)==0x4240,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistLoginWindowStartCycle)==0x4244,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistResultMask)==0x4248,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistCrcResult)==0x424C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistSequencerCfg)==0x4250,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,bistDataHighInput)==0x4254,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,pipeRevisionId)==0x4260,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,l1SubstatesCfg)==0x4264,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyIsolationDebugRegister8)==0x5920,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyIsolationDebugRegister10)==0x5928,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyIsolationDebugRegister11)==0x592C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyIsolationDebugRegister12)==0x5930,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationControlLane1)==0x6000,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationControlLane3)==0x6008,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationControlLane4)==0x600C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationResult4)==0x6014,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyRemoteControlCommandLane)==0x601C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyRemoteControlValueLanePhyRemoteCtrlValueLane310)==0x6020,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,phyLocalValueLanePhyLocalValueLane310)==0x6024,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trxTrainInterfaceTimerLane1)==0x6028,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trxTrainInterfaceTimerLane2)==0x602C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trxTrainInterfaceTimerEnableLane)==0x6030,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeControl1)==0x6038,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeControl3)==0x6044,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeControl5)==0x604C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareTrainControl2)==0x6058,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dllCalibration)==0x6064,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trainParameters1)==0x606C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trainParameters2)==0x6070,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trainParameters3)==0x6074,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeControl6)==0x6078,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeTest1)==0x6080,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareDfeControl7)==0x608C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareCdsControl0)==0x60A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareCdsControl1)==0x60A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareEsmPopPCounterLowEomPopPCntLane310)==0x60A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareEsmErrPCounterLowEomErrPCntLane310)==0x60AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareEsmCounterHigh)==0x60B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareEsmPopNCounterLowEomPopNCntLane310)==0x60DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareEsmErrNCounterLowEomErrNCntLane310)==0x60E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtxRegister0)==0xA008,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtxRegister2)==0xA010,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtxRegister4)==0xA018,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,dtxRegister5)==0xA028,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,sris0)==0xA02C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,sris1)==0xA030,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuCmnControlRegister0)==0xA200,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryControlRegister0)==0xA21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryControlRegister2PmemChecksumExp310)==0xA224,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryControlRegister3PmemChecksum310)==0xA228,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryControlRegister4)==0xA22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,memoryCmnEccErrorAddr)==0xA244,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,apbBusControlRegister)==0xA2F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,commonTest2)==0xA308,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,commonTest3)==0xA30C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,commonSystem)==0xA314,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,powerControlCommonRegister1)==0xA318,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegister0)==0xA31C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegister1)==0xA320,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,inputInterfaceRegister2)==0xA324,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,pllCalibrationRelatedRegister1)==0xA330,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,clockGenCmnReg1)==0xA334,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,speedControlCommonRegister1)==0xA338,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,outputInterfaceCommonRegister0)==0xA33C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,xdataMemoryCmnChecksum0XdataMemChecksumExpCmn310)==0xA358,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,xdataMemoryCmnChecksum1XdataMemChecksumCmn310)==0xA35C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,xdataMemoryCmnChecksum2)==0xA360,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,cmnMcuWatchDongTimerControlRegister1)==0xA364,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuIntRegister1)==0xA3B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,commonRegister)==0xA3F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,chipId)==0xA3F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,chipIdRegister1)==0xA3FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,firmwareRevision)==0xE600,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationEnableControl)==0xE604,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationCfg7)==0xE620,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationResult0)==0xE624,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,trainInterfaceConfig)==0xE628,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,calibrationCfg8)==0xE62C,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuCfg0)==0xE650,"check register structure offset");
COMPILE_ASSERT(offsetof(Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t,mcuCfg1)==0xE65C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t rPciePhyTop[2]; ///< 0x100C0000
