#pragma once
//-----------------------------------------------------------------------------
// Copyright (c) 2021 Marvell International Ltd. and its affiliates. All rights reserved.
// The following files are subject to the limited use license agreement by and between Marvell and you, your employer or other entity on behalf of whom you act.
//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.4.2.8828bfa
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
//dsm Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_SIZE_AUXD0          :8;      ///<BIT [7:0] DSM_CQP_SIZE_AUXD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqAuxExtractFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_BADDR0              :8;      ///<BIT [7:0] DSM_ARQ_BADDR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueue0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_BADDR_ERRM0         :8;      ///<BIT [7:0] DSM_CQP_BADDR_ERRM0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqErrorFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_RPTR0               :8;      ///<BIT [7:0] DSM_ARQ_RPTR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueue0ReadPointer_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_SIZE0               :8;      ///<BIT [7:0] DSM_ARQ_SIZE0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueue0Size_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_SIZE_FDES0          :8;      ///<BIT [7:0] DSM_SQP_SIZE_FDES0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqDescFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_TRKC0          :1;      ///<BIT [0] DSM_CQP_INTR_TRKC0
        uint32_t DSM_CQP_INTR_TRKC1          :1;      ///<BIT [1] DSM_CQP_INTR_TRKC1
        uint32_t DSM_CQP_INTR_TRKC2          :1;      ///<BIT [2] DSM_CQP_INTR_TRKC2
        uint32_t DSM_CQP_INTR_TRKC3          :1;      ///<BIT [3] DSM_CQP_INTR_TRKC3
        uint32_t DSM_CQP_INTR_TRKC4          :1;      ///<BIT [4] DSM_CQP_INTR_TRKC4
        uint32_t DSM_CQP_INTR_TRKC5          :1;      ///<BIT [5] DSM_CQP_INTR_TRKC5
        uint32_t DSM_CQP_INTR_TRKC6          :1;      ///<BIT [6] DSM_CQP_INTR_TRKC6
        uint32_t DSM_CQP_INTR_TRKC7          :1;      ///<BIT [7] DSM_CQP_INTR_TRKC7
        uint32_t DSM_CQP_INTR_TRKC8          :1;      ///<BIT [8] DSM_CQP_INTR_TRKC8
        uint32_t DSM_CQP_INTR_TRKC9          :1;      ///<BIT [9] DSM_CQP_INTR_TRKC9
        uint32_t DSM_CQP_INTR_TRKC10         :1;      ///<BIT [10] DSM_CQP_INTR_TRKC10
        uint32_t DSM_CQP_INTR_TRKC11         :1;      ///<BIT [11] DSM_CQP_INTR_TRKC11
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DSM_CQP_INTR_ERRM0          :1;      ///<BIT [16] DSM_CQP_INTR_ERRM0
        uint32_t DSM_CQP_INTR_ERRM1          :1;      ///<BIT [17] DSM_CQP_INTR_ERRM1
        uint32_t DSM_CQP_INTR_ERRM2          :1;      ///<BIT [18] DSM_CQP_INTR_ERRM2
        uint32_t DSM_CQP_INTR_ERRM3          :1;      ///<BIT [19] DSM_CQP_INTR_ERRM3
        uint32_t DSM_CQP_INTR_ERRM4          :1;      ///<BIT [20] DSM_CQP_INTR_ERRM4
        uint32_t DSM_CQP_INTR_ERRM5          :1;      ///<BIT [21] DSM_CQP_INTR_ERRM5
        uint32_t DSM_CQP_INTR_ERRM6          :1;      ///<BIT [22] DSM_CQP_INTR_ERRM6
        uint32_t DSM_CQP_INTR_ERRM7          :1;      ///<BIT [23] DSM_CQP_INTR_ERRM7
        uint32_t DSM_CQP_INTR_ERRM8          :1;      ///<BIT [24] DSM_CQP_INTR_ERRM8
        uint32_t DSM_CQP_INTR_ERRM9          :1;      ///<BIT [25] DSM_CQP_INTR_ERRM9
        uint32_t DSM_CQP_INTR_ERRM10         :1;      ///<BIT [26] DSM_CQP_INTR_ERRM10
        uint32_t DSM_CQP_INTR_ERRM11         :1;      ///<BIT [27] DSM_CQP_INTR_ERRM11
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} DsmIntrStatusAndMask1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_BADDR_AUXD0         :8;      ///<BIT [7:0] DSM_SQP_BADDR_AUXD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqAuxFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_SIZE_ECFG0          :8;      ///<BIT [7:0] DSM_SQP_SIZE_ECFG0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqEcCfgFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_BADDR_ADMD0         :8;      ///<BIT [7:0] DSM_CQP_BADDR_ADMD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqAdminDataFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_VCNT_ERRM0          :10;     ///<BIT [9:0] DSM_CQP_VCNT_ERRM0
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} CqErrorFifo0ValidCount_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_BADDR_TRKC0         :8;      ///<BIT [7:0] DSM_CQP_BADDR_TRKC0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqTrackCompleteFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_BADDR0              :8;      ///<BIT [7:0] DSM_ACQ_BADDR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCq0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_BADDR_LBAD0         :8;      ///<BIT [7:0] DSM_SQP_BADDR_LBAD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqHlbaCompareFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_SIZE_LBAD0          :8;      ///<BIT [7:0] DSM_SQP_SIZE_LBAD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqHlbaCompareFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_NOTI0          :1;      ///<BIT [0] DSM_CQP_INTR_NOTI0
        uint32_t DSM_CQP_INTR_NOTI1          :1;      ///<BIT [1] DSM_CQP_INTR_NOTI1
        uint32_t DSM_CQP_INTR_NOTI2          :1;      ///<BIT [2] DSM_CQP_INTR_NOTI2
        uint32_t DSM_CQP_INTR_NOTI3          :1;      ///<BIT [3] DSM_CQP_INTR_NOTI3
        uint32_t DSM_CQP_INTR_NOTI4          :1;      ///<BIT [4] DSM_CQP_INTR_NOTI4
        uint32_t DSM_CQP_INTR_NOTI5          :1;      ///<BIT [5] DSM_CQP_INTR_NOTI5
        uint32_t DSM_CQP_INTR_NOTI6          :1;      ///<BIT [6] DSM_CQP_INTR_NOTI6
        uint32_t DSM_CQP_INTR_NOTI7          :1;      ///<BIT [7] DSM_CQP_INTR_NOTI7
        uint32_t DSM_CQP_INTR_NOTI8          :1;      ///<BIT [8] DSM_CQP_INTR_NOTI8
        uint32_t DSM_CQP_INTR_NOTI9          :1;      ///<BIT [9] DSM_CQP_INTR_NOTI9
        uint32_t DSM_CQP_INTR_NOTI10         :1;      ///<BIT [10] DSM_CQP_INTR_NOTI10
        uint32_t DSM_CQP_INTR_NOTI11         :1;      ///<BIT [11] DSM_CQP_INTR_NOTI11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmIntrStatusAndMask2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_WPTR0               :8;      ///<BIT [7:0] DSM_ARQ_WPTR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueue0WritePointer_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRP_CFG_SEL_DW0         :16;     ///<BIT [15:0] DSM_TRP_CFG_SEL_DW0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DsmTracePortAndElaDw0Select_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_VCNT_NOTI0          :10;     ///<BIT [9:0] DSM_CQP_VCNT_NOTI0
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} CqNotifFifo0ValidCount_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_SIZE0               :8;      ///<BIT [7:0] DSM_ACQ_SIZE0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCq0Size_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_BADDR_AUXD0         :8;      ///<BIT [7:0] DSM_CQP_BADDR_AUXD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqAuxExtractFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_BADDR_FDES0         :8;      ///<BIT [7:0] DSM_SQP_BADDR_FDES0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqDescFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_SIZE_NOTI0          :8;      ///<BIT [7:0] DSM_CQP_SIZE_NOTI0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqNotifFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_NUM_TJE_CH0         :3;      ///<BIT [2:0] DSM_LAC_NUM_TJE_CH0
        uint32_t DSM_LAC_NUM_TJE_CH1         :3;      ///<BIT [5:3] DSM_LAC_NUM_TJE_CH1
        uint32_t DSM_LAC_NUM_TJE_CH2         :3;      ///<BIT [8:6] DSM_LAC_NUM_TJE_CH2
        uint32_t DSM_LAC_NUM_TJE_CH3         :3;      ///<BIT [11:9] DSM_LAC_NUM_TJE_CH3
        uint32_t DSM_LAC_NUM_TJE_CH4         :3;      ///<BIT [14:12] DSM_LAC_NUM_TJE_CH4
        uint32_t DSM_LAC_NUM_TJE_CH5         :3;      ///<BIT [17:15] DSM_LAC_NUM_TJE_CH5
        uint32_t DSM_LAC_NUM_TJE_CH6         :3;      ///<BIT [20:18] DSM_LAC_NUM_TJE_CH6
        uint32_t DSM_LAC_NUM_TJE_CH7         :3;      ///<BIT [23:21] DSM_LAC_NUM_TJE_CH7
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} LunAvailCounterTotalNumberOfJobMemoryEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_BADDR_ECFG0         :8;      ///<BIT [7:0] DSM_SQP_BADDR_ECFG0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqEcCfgFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_SIZE_TRKC0          :8;      ///<BIT [7:0] DSM_CQP_SIZE_TRKC0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqTrackCompleteFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TICK_TIME_THR0          :16;     ///<BIT [15:0] DSM_TICK_TIME_THR0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} TickTimer0Thr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_BADDR_NOTI0         :8;      ///<BIT [7:0] DSM_CQP_BADDR_NOTI0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqNotifFifo0BaseAddressHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_RPTR0               :8;      ///<BIT [7:0] DSM_ACQ_RPTR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCq0ReadPointer_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_SIZE_AUXD0          :8;      ///<BIT [7:0] DSM_SQP_SIZE_AUXD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SqAuxFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_WPTR0               :8;      ///<BIT [7:0] DSM_ACQ_WPTR0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCq0WritePointer_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_SIZE_ADMD0          :8;      ///<BIT [7:0] DSM_CQP_SIZE_ADMD0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqAdminDataFifo0QueueSizeHigh_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_VCNT_TRKC0          :10;     ///<BIT [9:0] DSM_CQP_VCNT_TRKC0
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} CqTrackCompleteFifo0ValidCount_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_SIZE_ERRM0          :8;      ///<BIT [7:0] DSM_CQP_SIZE_ERRM0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CqErrorFifo0QueueSizeHigh_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TOP_CTRL_RST            :1;      ///<BIT [0] DSM_TOP_CTRL_RST
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmTopControl_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TOP_CH_MAP_TBL0         :4;      ///<BIT [3:0] DSM_TOP_CH_MAP_TBL0
        uint32_t DSM_TOP_CH_MAP_TBL1         :4;      ///<BIT [7:4] DSM_TOP_CH_MAP_TBL1
        uint32_t DSM_TOP_CH_MAP_TBL2         :4;      ///<BIT [11:8] DSM_TOP_CH_MAP_TBL2
        uint32_t DSM_TOP_CH_MAP_TBL3         :4;      ///<BIT [15:12] DSM_TOP_CH_MAP_TBL3
        uint32_t DSM_TOP_CH_MAP_TBL4         :4;      ///<BIT [19:16] DSM_TOP_CH_MAP_TBL4
        uint32_t DSM_TOP_CH_MAP_TBL5         :4;      ///<BIT [23:20] DSM_TOP_CH_MAP_TBL5
        uint32_t DSM_TOP_CH_MAP_TBL6         :4;      ///<BIT [27:24] DSM_TOP_CH_MAP_TBL6
        uint32_t DSM_TOP_CH_MAP_TBL7         :4;      ///<BIT [31:28] DSM_TOP_CH_MAP_TBL7
    } b;
} DsmTopChannelMappingTableCh07_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TOP_CH_MAP_TBL8         :4;      ///<BIT [3:0] DSM_TOP_CH_MAP_TBL8
        uint32_t DSM_TOP_CH_MAP_TBL9         :4;      ///<BIT [7:4] DSM_TOP_CH_MAP_TBL9
        uint32_t DSM_TOP_CH_MAP_TBL10        :4;      ///<BIT [11:8] DSM_TOP_CH_MAP_TBL10
        uint32_t DSM_TOP_CH_MAP_TBL11        :4;      ///<BIT [15:12] DSM_TOP_CH_MAP_TBL11
        uint32_t DSM_TOP_CH_MAP_TBL12        :4;      ///<BIT [19:16] DSM_TOP_CH_MAP_TBL12
        uint32_t DSM_TOP_CH_MAP_TBL13        :4;      ///<BIT [23:20] DSM_TOP_CH_MAP_TBL13
        uint32_t DSM_TOP_CH_MAP_TBL14        :4;      ///<BIT [27:24] DSM_TOP_CH_MAP_TBL14
        uint32_t DSM_TOP_CH_MAP_TBL15        :4;      ///<BIT [31:28] DSM_TOP_CH_MAP_TBL15
    } b;
} DsmTopChannelMappingTableCh815_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_FDES_TRK_ID_LEN         :3;      ///<BIT [2:0] DSM_FDES_TRK_ID_LEN
        uint32_t RSVD_3_11                   :9;      ///<BIT [11:3] rsvd_3_11
        uint32_t DSM_FDES_RSS_GEN_CFG_FMT    :2;      ///<BIT [13:12] DSM_FDES_RSS_GEN_CFG_FMT
        uint32_t DSM_FDES_RSS_GEN_CFG_AUSS_IDX_LEN :2;      ///<BIT [15:14] DSM_FDES_RSS_GEN_CFG_AUSS_IDX_LEN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DsmCfg_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_NPJ_THR             :4;      ///<BIT [3:0] DSM_LAC_NPJ_THR
        uint32_t DSM_LAC_NUM_DJE             :3;      ///<BIT [6:4] DSM_LAC_NUM_DJE
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DSM_LAC_FLUSH_DIS           :1;      ///<BIT [8] DSM_LAC_FLUSH_DIS
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} LunAvailableCounterCfg_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_USAGE_CNT           :8;      ///<BIT [7:0] DSM_LAC_USAGE_CNT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} LunAvailableCounterUsageCountMonitor_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_CFG_SKF_EN          :1;      ///<BIT [0] DSM_SDM_CFG_SKF_EN
        uint32_t DSM_SDM_CFG_TICK_TIME_SEL   :4;      ///<BIT [4:1] DSM_SDM_CFG_TICK_TIME_SEL
        uint32_t DSM_SDM_CFG_PRI_DIS         :1;      ///<BIT [5] DSM_SDM_CFG_PRI_DIS
        uint32_t DSM_SDM_STM_NOTI_BEN        :1;      ///<BIT [6] DSM_SDM_STM_NOTI_BEN
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DSM_SDM_SKM_ETRY_SIZE       :5;      ///<BIT [12:8] DSM_SDM_SKM_ETRY_SIZE
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t DSM_SDM_AWT_LOW             :2;      ///<BIT [17:16] DSM_SDM_AWT_LOW
        uint32_t DSM_SDM_AWT_HIG             :2;      ///<BIT [19:18] DSM_SDM_AWT_HIG
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} SkipDescManagerCfg_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_FLS_THR             :8;      ///<BIT [7:0] DSM_SDM_FLS_THR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SkipDescManagerSkipFifoThrCfg_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CH0                         :4;      ///<BIT [3:0] CH0
        uint32_t CH1                         :4;      ///<BIT [7:4] CH1
        uint32_t CH2                         :4;      ///<BIT [11:8] CH2
        uint32_t CH3                         :4;      ///<BIT [15:12] CH3
        uint32_t CH4                         :4;      ///<BIT [19:16] CH4
        uint32_t CH5                         :4;      ///<BIT [23:20] CH5
        uint32_t CH6                         :4;      ///<BIT [27:24] CH6
        uint32_t CH7                         :4;      ///<BIT [31:28] CH7
    } b;
} DsmSdmStmNotiAcq0_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CH8                         :4;      ///<BIT [3:0] CH8
        uint32_t CH9                         :4;      ///<BIT [7:4] CH9
        uint32_t CH10                        :4;      ///<BIT [11:8] CH10
        uint32_t CH11                        :4;      ///<BIT [15:12] CH11
        uint32_t CH12                        :4;      ///<BIT [19:16] CH12
        uint32_t CH13                        :4;      ///<BIT [23:20] CH13
        uint32_t CH14                        :4;      ///<BIT [27:24] CH14
        uint32_t CH15                        :4;      ///<BIT [31:28] CH15
    } b;
} DsmSdmStmNotiAcq1_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_INTR_QERR0          :1;      ///<BIT [0] DSM_SQP_INTR_QERR0
        uint32_t DSM_SQP_INTR_QERR1          :1;      ///<BIT [1] DSM_SQP_INTR_QERR1
        uint32_t DSM_SQP_INTR_QERR2          :1;      ///<BIT [2] DSM_SQP_INTR_QERR2
        uint32_t DSM_SQP_INTR_QERR3          :1;      ///<BIT [3] DSM_SQP_INTR_QERR3
        uint32_t DSM_SQP_INTR_QERR4          :1;      ///<BIT [4] DSM_SQP_INTR_QERR4
        uint32_t DSM_SQP_INTR_QERR5          :1;      ///<BIT [5] DSM_SQP_INTR_QERR5
        uint32_t DSM_SQP_INTR_QERR6          :1;      ///<BIT [6] DSM_SQP_INTR_QERR6
        uint32_t DSM_SQP_INTR_QERR7          :1;      ///<BIT [7] DSM_SQP_INTR_QERR7
        uint32_t DSM_SQP_INTR_QERR8          :1;      ///<BIT [8] DSM_SQP_INTR_QERR8
        uint32_t DSM_SQP_INTR_QERR9          :1;      ///<BIT [9] DSM_SQP_INTR_QERR9
        uint32_t DSM_SQP_INTR_QERR10         :1;      ///<BIT [10] DSM_SQP_INTR_QERR10
        uint32_t DSM_SQP_INTR_QERR11         :1;      ///<BIT [11] DSM_SQP_INTR_QERR11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmSqpIntrStatus_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_INTR_QERR_MSK0      :1;      ///<BIT [0] DSM_SQP_INTR_QERR_MSK0
        uint32_t DSM_SQP_INTR_QERR_MSK1      :1;      ///<BIT [1] DSM_SQP_INTR_QERR_MSK1
        uint32_t DSM_SQP_INTR_QERR_MSK2      :1;      ///<BIT [2] DSM_SQP_INTR_QERR_MSK2
        uint32_t DSM_SQP_INTR_QERR_MSK3      :1;      ///<BIT [3] DSM_SQP_INTR_QERR_MSK3
        uint32_t DSM_SQP_INTR_QERR_MSK4      :1;      ///<BIT [4] DSM_SQP_INTR_QERR_MSK4
        uint32_t DSM_SQP_INTR_QERR_MSK5      :1;      ///<BIT [5] DSM_SQP_INTR_QERR_MSK5
        uint32_t DSM_SQP_INTR_QERR_MSK6      :1;      ///<BIT [6] DSM_SQP_INTR_QERR_MSK6
        uint32_t DSM_SQP_INTR_QERR_MSK7      :1;      ///<BIT [7] DSM_SQP_INTR_QERR_MSK7
        uint32_t DSM_SQP_INTR_QERR_MSK8      :1;      ///<BIT [8] DSM_SQP_INTR_QERR_MSK8
        uint32_t DSM_SQP_INTR_QERR_MSK9      :1;      ///<BIT [9] DSM_SQP_INTR_QERR_MSK9
        uint32_t DSM_SQP_INTR_QERR_MSK10     :1;      ///<BIT [10] DSM_SQP_INTR_QERR_MSK10
        uint32_t DSM_SQP_INTR_QERR_MSK11     :1;      ///<BIT [11] DSM_SQP_INTR_QERR_MSK11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmSqpIntrStatusQueueErrorMask_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_QERR0          :1;      ///<BIT [0] DSM_CQP_INTR_QERR0
        uint32_t DSM_CQP_INTR_QERR1          :1;      ///<BIT [1] DSM_CQP_INTR_QERR1
        uint32_t DSM_CQP_INTR_QERR2          :1;      ///<BIT [2] DSM_CQP_INTR_QERR2
        uint32_t DSM_CQP_INTR_QERR3          :1;      ///<BIT [3] DSM_CQP_INTR_QERR3
        uint32_t DSM_CQP_INTR_QERR4          :1;      ///<BIT [4] DSM_CQP_INTR_QERR4
        uint32_t DSM_CQP_INTR_QERR5          :1;      ///<BIT [5] DSM_CQP_INTR_QERR5
        uint32_t DSM_CQP_INTR_QERR6          :1;      ///<BIT [6] DSM_CQP_INTR_QERR6
        uint32_t DSM_CQP_INTR_QERR7          :1;      ///<BIT [7] DSM_CQP_INTR_QERR7
        uint32_t DSM_CQP_INTR_QERR8          :1;      ///<BIT [8] DSM_CQP_INTR_QERR8
        uint32_t DSM_CQP_INTR_QERR9          :1;      ///<BIT [9] DSM_CQP_INTR_QERR9
        uint32_t DSM_CQP_INTR_QERR10         :1;      ///<BIT [10] DSM_CQP_INTR_QERR10
        uint32_t DSM_CQP_INTR_QERR11         :1;      ///<BIT [11] DSM_CQP_INTR_QERR11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmCqpIntrStatusQueueError_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_QERR_MSK0      :1;      ///<BIT [0] DSM_CQP_INTR_QERR_MSK0
        uint32_t DSM_CQP_INTR_QERR_MSK1      :1;      ///<BIT [1] DSM_CQP_INTR_QERR_MSK1
        uint32_t DSM_CQP_INTR_QERR_MSK2      :1;      ///<BIT [2] DSM_CQP_INTR_QERR_MSK2
        uint32_t DSM_CQP_INTR_QERR_MSK3      :1;      ///<BIT [3] DSM_CQP_INTR_QERR_MSK3
        uint32_t DSM_CQP_INTR_QERR_MSK4      :1;      ///<BIT [4] DSM_CQP_INTR_QERR_MSK4
        uint32_t DSM_CQP_INTR_QERR_MSK5      :1;      ///<BIT [5] DSM_CQP_INTR_QERR_MSK5
        uint32_t DSM_CQP_INTR_QERR_MSK6      :1;      ///<BIT [6] DSM_CQP_INTR_QERR_MSK6
        uint32_t DSM_CQP_INTR_QERR_MSK7      :1;      ///<BIT [7] DSM_CQP_INTR_QERR_MSK7
        uint32_t DSM_CQP_INTR_QERR_MSK8      :1;      ///<BIT [8] DSM_CQP_INTR_QERR_MSK8
        uint32_t DSM_CQP_INTR_QERR_MSK9      :1;      ///<BIT [9] DSM_CQP_INTR_QERR_MSK9
        uint32_t DSM_CQP_INTR_QERR_MSK10     :1;      ///<BIT [10] DSM_CQP_INTR_QERR_MSK10
        uint32_t DSM_CQP_INTR_QERR_MSK11     :1;      ///<BIT [11] DSM_CQP_INTR_QERR_MSK11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmCqpIntrStatusQueueErrorMask_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_DES_MAX_BURST_SIZE      :8;      ///<BIT [7:0] DSM_DES_MAX_BURST_SIZE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} DsmIntfCfg_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_BADDR_CIT_HIGH      :8;      ///<BIT [7:0] DSM_AIM_BADDR_CIT_HIGH
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AuInformationMemoryCitStartAddressHigh_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_BADDR_ATT_HIGH      :8;      ///<BIT [7:0] DSM_AIM_BADDR_ATT_HIGH
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AuInformationMemoryAttStartAddressHigh_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_BADDR_ECT_HIGH      :8;      ///<BIT [7:0] DSM_AIM_BADDR_ECT_HIGH
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AuInformationMemoryEctStartAddressHigh_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ATT_ETRY_SIZE       :4;      ///<BIT [3:0] DSM_AIM_ATT_ETRY_SIZE
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t DSM_AIM_ATT_SET_SIZE        :4;      ///<BIT [11:8] DSM_AIM_ATT_SET_SIZE
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DSM_AIM_ECT_NUM_ETRY        :16;     ///<BIT [31:16] DSM_AIM_ECT_NUM_ETRY
    } b;
} AuInformationMemorySizeCfg_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_QUE_ITA_CFG_RRM_EN      :1;      ///<BIT [0] DSM_QUE_ITA_CFG_RRM_EN
        uint32_t DSM_QUE_ITA_CFG_ITA_MODE    :1;      ///<BIT [1] DSM_QUE_ITA_CFG_ITA_MODE
        uint32_t DSM_QUE_ITA_CFG_SQ_PTRP_EN  :1;      ///<BIT [2] DSM_QUE_ITA_CFG_SQ_PTRP_EN
        uint32_t DSM_QUE_ITA_CFG_CQ_PTRP_EN  :1;      ///<BIT [3] DSM_QUE_ITA_CFG_CQ_PTRP_EN
        uint32_t DSM_QUE_ITA_CFG_AUX_QES     :2;      ///<BIT [5:4] DSM_QUE_ITA_CFG_AUX_QES
        uint32_t DSM_QUE_ITA_CFG_LBA_QES     :2;      ///<BIT [7:6] DSM_QUE_ITA_CFG_LBA_QES
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} InteractionQueueGlobalCfg_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_CFG_QPRS            :12;     ///<BIT [11:0] DSM_SQP_CFG_QPRS
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} SqPackCfg_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_CTRL_RST_Q0         :1;      ///<BIT [0] DSM_SQP_CTRL_RST_Q0
        uint32_t DSM_SQP_CTRL_RST_Q1         :1;      ///<BIT [1] DSM_SQP_CTRL_RST_Q1
        uint32_t DSM_SQP_CTRL_RST_Q2         :1;      ///<BIT [2] DSM_SQP_CTRL_RST_Q2
        uint32_t DSM_SQP_CTRL_RST_Q3         :1;      ///<BIT [3] DSM_SQP_CTRL_RST_Q3
        uint32_t DSM_SQP_CTRL_RST_Q4         :1;      ///<BIT [4] DSM_SQP_CTRL_RST_Q4
        uint32_t DSM_SQP_CTRL_RST_Q5         :1;      ///<BIT [5] DSM_SQP_CTRL_RST_Q5
        uint32_t DSM_SQP_CTRL_RST_Q6         :1;      ///<BIT [6] DSM_SQP_CTRL_RST_Q6
        uint32_t DSM_SQP_CTRL_RST_Q7         :1;      ///<BIT [7] DSM_SQP_CTRL_RST_Q7
        uint32_t DSM_SQP_CTRL_RST_Q8         :1;      ///<BIT [8] DSM_SQP_CTRL_RST_Q8
        uint32_t DSM_SQP_CTRL_RST_Q9         :1;      ///<BIT [9] DSM_SQP_CTRL_RST_Q9
        uint32_t DSM_SQP_CTRL_RST_Q10        :1;      ///<BIT [10] DSM_SQP_CTRL_RST_Q10
        uint32_t DSM_SQP_CTRL_RST_Q11        :1;      ///<BIT [11] DSM_SQP_CTRL_RST_Q11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} SqPackControl_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_ACQ0                :4;      ///<BIT [3:0] DSM_SQP_ACQ0
        uint32_t DSM_SQP_ACQ1                :4;      ///<BIT [7:4] DSM_SQP_ACQ1
        uint32_t DSM_SQP_ACQ2                :4;      ///<BIT [11:8] DSM_SQP_ACQ2
        uint32_t DSM_SQP_ACQ3                :4;      ///<BIT [15:12] DSM_SQP_ACQ3
        uint32_t DSM_SQP_ACQ4                :4;      ///<BIT [19:16] DSM_SQP_ACQ4
        uint32_t DSM_SQP_ACQ5                :4;      ///<BIT [23:20] DSM_SQP_ACQ5
        uint32_t DSM_SQP_ACQ6                :4;      ///<BIT [27:24] DSM_SQP_ACQ6
        uint32_t DSM_SQP_ACQ7                :4;      ///<BIT [31:28] DSM_SQP_ACQ7
    } b;
} SqDescFifo70AssociatedCqId_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_ACQ8                :4;      ///<BIT [3:0] DSM_SQP_ACQ8
        uint32_t DSM_SQP_ACQ9                :4;      ///<BIT [7:4] DSM_SQP_ACQ9
        uint32_t DSM_SQP_ACQ10               :4;      ///<BIT [11:8] DSM_SQP_ACQ10
        uint32_t DSM_SQP_ACQ11               :4;      ///<BIT [15:12] DSM_SQP_ACQ11
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqDescFifo118AssociatedCqId_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_QWT0                :4;      ///<BIT [3:0] DSM_SQP_QWT0
        uint32_t DSM_SQP_QWT1                :4;      ///<BIT [7:4] DSM_SQP_QWT1
        uint32_t DSM_SQP_QWT2                :4;      ///<BIT [11:8] DSM_SQP_QWT2
        uint32_t DSM_SQP_QWT3                :4;      ///<BIT [15:12] DSM_SQP_QWT3
        uint32_t DSM_SQP_QWT4                :4;      ///<BIT [19:16] DSM_SQP_QWT4
        uint32_t DSM_SQP_QWT5                :4;      ///<BIT [23:20] DSM_SQP_QWT5
        uint32_t DSM_SQP_QWT6                :4;      ///<BIT [27:24] DSM_SQP_QWT6
        uint32_t DSM_SQP_QWT7                :4;      ///<BIT [31:28] DSM_SQP_QWT7
    } b;
} SqDescFifo70Weight_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_QWT8                :4;      ///<BIT [3:0] DSM_SQP_QWT8
        uint32_t DSM_SQP_QWT9                :4;      ///<BIT [7:4] DSM_SQP_QWT9
        uint32_t DSM_SQP_QWT10               :4;      ///<BIT [11:8] DSM_SQP_QWT10
        uint32_t DSM_SQP_QWT11               :4;      ///<BIT [15:12] DSM_SQP_QWT11
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqDescFifo118Weight_t;

/// @brief 0x760
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_PTRP_ETRY_THR_FDES  :16;     ///<BIT [15:0] DSM_SQP_PTRP_ETRY_THR_FDES
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqPackThrForTriggeringDescFifoPointerPosting_t;

/// @brief 0x764
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_PTRP_ETRY_THR_AUXD  :16;     ///<BIT [15:0] DSM_SQP_PTRP_ETRY_THR_AUXD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqPackThrForTriggeringAuxliaryDataPointerPosting_t;

/// @brief 0x768
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_PTRP_ETRY_THR_LBAD  :16;     ///<BIT [15:0] DSM_SQP_PTRP_ETRY_THR_LBAD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqPackThrForTriggeringHlbaDataPointerPosting_t;

/// @brief 0x76C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_PTRP_ETRY_THR_ECFG  :16;     ///<BIT [15:0] DSM_SQP_PTRP_ETRY_THR_ECFG
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqPackThrForTriggeringEcCfgPointerPosting_t;

/// @brief 0x770
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SQP_PTRP_TICK_TIME_SEL_FDES :4;      ///<BIT [3:0] DSM_SQP_PTRP_TICK_TIME_SEL_FDES
        uint32_t DSM_SQP_PTRP_TICK_TIME_SEL_AUXD :4;      ///<BIT [7:4] DSM_SQP_PTRP_TICK_TIME_SEL_AUXD
        uint32_t DSM_SQP_PTRP_TICK_TIME_SEL_LBAD :4;      ///<BIT [11:8] DSM_SQP_PTRP_TICK_TIME_SEL_LBAD
        uint32_t DSM_SQP_PTRP_TICK_TIME_SEL_ECFG :4;      ///<BIT [15:12] DSM_SQP_PTRP_TICK_TIME_SEL_ECFG
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SqPackTickTimerSelectForTriggeringPointerPosting_t;

/// @brief 0x7F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_CFG_QPEN            :12;     ///<BIT [11:0] DSM_CQP_CFG_QPEN
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DSM_CQP_CFG_EQEN            :12;     ///<BIT [27:16] DSM_CQP_CFG_EQEN
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} CqPackCfg1_t;

/// @brief 0x7F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_CTRL_RST_Q0         :1;      ///<BIT [0] DSM_CQP_CTRL_RST_Q0
        uint32_t DSM_CQP_CTRL_RST_Q1         :1;      ///<BIT [1] DSM_CQP_CTRL_RST_Q1
        uint32_t DSM_CQP_CTRL_RST_Q2         :1;      ///<BIT [2] DSM_CQP_CTRL_RST_Q2
        uint32_t DSM_CQP_CTRL_RST_Q3         :1;      ///<BIT [3] DSM_CQP_CTRL_RST_Q3
        uint32_t DSM_CQP_CTRL_RST_Q4         :1;      ///<BIT [4] DSM_CQP_CTRL_RST_Q4
        uint32_t DSM_CQP_CTRL_RST_Q5         :1;      ///<BIT [5] DSM_CQP_CTRL_RST_Q5
        uint32_t DSM_CQP_CTRL_RST_Q6         :1;      ///<BIT [6] DSM_CQP_CTRL_RST_Q6
        uint32_t DSM_CQP_CTRL_RST_Q7         :1;      ///<BIT [7] DSM_CQP_CTRL_RST_Q7
        uint32_t DSM_CQP_CTRL_RST_Q8         :1;      ///<BIT [8] DSM_CQP_CTRL_RST_Q8
        uint32_t DSM_CQP_CTRL_RST_Q9         :1;      ///<BIT [9] DSM_CQP_CTRL_RST_Q9
        uint32_t DSM_CQP_CTRL_RST_Q10        :1;      ///<BIT [10] DSM_CQP_CTRL_RST_Q10
        uint32_t DSM_CQP_CTRL_RST_Q11        :1;      ///<BIT [11] DSM_CQP_CTRL_RST_Q11
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} CqPackControl_t;

/// @brief 0x1100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_ETRY_THR_TRKC  :16;     ///<BIT [15:0] DSM_CQP_INTR_ETRY_THR_TRKC
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqTrackCompleteFifoEntryThr_t;

/// @brief 0x1104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_ETRY_THR_ERRM  :16;     ///<BIT [15:0] DSM_CQP_INTR_ETRY_THR_ERRM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqErrorFifoEntryThr_t;

/// @brief 0x1108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_ETRY_THR_NOTI  :16;     ///<BIT [15:0] DSM_CQP_INTR_ETRY_THR_NOTI
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqNotifFifoEntryThr_t;

/// @brief 0x1118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_TICK_TIME_SEL_TRKC :4;      ///<BIT [3:0] DSM_CQP_INTR_TICK_TIME_SEL_TRKC
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} CqTrackCompleteFifoTickTimerSelect_t;

/// @brief 0x111C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_TICK_TIME_SEL_ERRM :4;      ///<BIT [3:0] DSM_CQP_INTR_TICK_TIME_SEL_ERRM
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} CqErrorFifoTickTimerSelect_t;

/// @brief 0x1120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_INTR_TICK_TIME_SEL_NOTI :4;      ///<BIT [3:0] DSM_CQP_INTR_TICK_TIME_SEL_NOTI
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} CqNotifFifoTickTimerSelect_t;

/// @brief 0x1130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_ETRY_THR_TRKC  :16;     ///<BIT [15:0] DSM_CQP_PTRP_ETRY_THR_TRKC
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqPackThrForTriggeringTrackCompleteFifoPointerPosting_t;

/// @brief 0x1134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_ETRY_THR_AUXD  :16;     ///<BIT [15:0] DSM_CQP_PTRP_ETRY_THR_AUXD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqPackThrForTriggeringAuxExtractFifoPointerPosting_t;

/// @brief 0x1138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_ETRY_THR_ADMD  :16;     ///<BIT [15:0] DSM_CQP_PTRP_ETRY_THR_ADMD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqPackThrForTriggeringAdminDataFifoPointerPosting_t;

/// @brief 0x113C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_ETRY_THR_NOTI  :16;     ///<BIT [15:0] DSM_CQP_PTRP_ETRY_THR_NOTI
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqPackThrForTriggeringNotifFifoPointerPosting_t;

/// @brief 0x1140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_ETRY_THR_ERRM  :16;     ///<BIT [15:0] DSM_CQP_PTRP_ETRY_THR_ERRM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CqPackThrForTriggeringErrorFifoPointerPosting_t;

/// @brief 0x1150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_PTRP_TICK_TIME_SEL_TRKC :4;      ///<BIT [3:0] DSM_CQP_PTRP_TICK_TIME_SEL_TRKC
        uint32_t DSM_CQP_PTRP_TICK_TIME_SEL_AUXD :4;      ///<BIT [7:4] DSM_CQP_PTRP_TICK_TIME_SEL_AUXD
        uint32_t DSM_CQP_PTRP_TICK_TIME_SEL_ADMD :4;      ///<BIT [11:8] DSM_CQP_PTRP_TICK_TIME_SEL_ADMD
        uint32_t DSM_CQP_PTRP_TICK_TIME_SEL_NOTI :4;      ///<BIT [15:12] DSM_CQP_PTRP_TICK_TIME_SEL_NOTI
        uint32_t DSM_CQP_PTRP_TICK_TIME_SEL_ERRM :4;      ///<BIT [19:16] DSM_CQP_PTRP_TICK_TIME_SEL_ERRM
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} CqPackTickTimerSelectForTriggeringPointerPosting_t;

/// @brief 0x1160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CQP_QERR_VEC            :5;      ///<BIT [4:0] DSM_CQP_QERR_VEC
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} CqPackQueueErrorVector_t;

/// @brief 0x19FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_MEM_SKIP_MEM_EXT_WRTC_EN :1;      ///<BIT [0] DSM_MEM_SKIP_MEM_EXT_WRTC_EN
        uint32_t DSM_MEM_SKIP_MEM_RTSEL      :2;      ///<BIT [2:1] DSM_MEM_SKIP_MEM_RTSEL
        uint32_t DSM_MEM_SKIP_MEM_WTSEL      :2;      ///<BIT [4:3] DSM_MEM_SKIP_MEM_WTSEL
        uint32_t DSM_MEM_SKIP_MEM_SLP        :1;      ///<BIT [5] DSM_MEM_SKIP_MEM_SLP
        uint32_t DSM_MEM_SKIP_MEM_DSLP       :1;      ///<BIT [6] DSM_MEM_SKIP_MEM_DSLP
        uint32_t DSM_MEM_SKIP_MEM_SD         :1;      ///<BIT [7] DSM_MEM_SKIP_MEM_SD
        uint32_t DSM_MEM_SKIP_MEM_1BEN       :1;      ///<BIT [8] DSM_MEM_SKIP_MEM_1BEN
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} SkipDescMemoryPowerControl_t;

/// @brief 0x1A00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_MEM_SKIP_MEM_CPU_ACC_ADDR :12;     ///<BIT [11:0] DSM_MEM_SKIP_MEM_CPU_ACC_ADDR
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DSM_MEM_SKIP_MEM_CPU_ACC_EN :1;      ///<BIT [16] DSM_MEM_SKIP_MEM_CPU_ACC_EN
        uint32_t DSM_MEM_SKIP_MEM_CPU_WR1_RD0 :1;      ///<BIT [17] DSM_MEM_SKIP_MEM_CPU_WR1_RD0
        uint32_t DSM_MEM_SKIP_MEM_CPU_ADDR_AUTO_INC :1;      ///<BIT [18] DSM_MEM_SKIP_MEM_CPU_ADDR_AUTO_INC
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} SkipDescMemoryControls_t;

/// @brief 0x1A08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_MEM_SKIP_MEM_CPU_ACC_DATA_HIGH :7;      ///<BIT [6:0] DSM_MEM_SKIP_MEM_CPU_ACC_DATA_HIGH
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} SkipDescMemoryDataHigh_t;

/// @brief 0x1A10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_EXT_WRTC_EN :1;      ///<BIT [16] DSM_MEM_RAID_BUF_ID_MEM_EXT_WRTC_EN
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_RTSEL :2;      ///<BIT [18:17] DSM_MEM_RAID_BUF_ID_MEM_RTSEL
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_WTSEL :2;      ///<BIT [20:19] DSM_MEM_RAID_BUF_ID_MEM_WTSEL
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_SLP :1;      ///<BIT [21] DSM_MEM_RAID_BUF_ID_MEM_SLP
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_DSLP :1;      ///<BIT [22] DSM_MEM_RAID_BUF_ID_MEM_DSLP
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_SD  :1;      ///<BIT [23] DSM_MEM_RAID_BUF_ID_MEM_SD
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} RaidBufferIdMemoryControls_t;

/// @brief 0x1A14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIN                         :14;     ///<BIT [13:0] DIN
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} RaidFlowCtrlRaidBlockingCtrlWriteDataToTheTable_t;

/// @brief 0x1A18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DOUT                        :14;     ///<BIT [13:0] DOUT
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} RaidFlowCtrlRaidBlockingCtrlReadDataFromTheTable_t;

/// @brief 0x1A1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIR                         :3;      ///<BIT [2:0] DIR
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t LOCK                        :1;      ///<BIT [8] LOCK
        uint32_t RSVD_9_17                   :9;      ///<BIT [17:9] rsvd_9_17
        uint32_t RAID_MEM_CPU_ACC_ADDR_AUTO_INC :1;      ///<BIT [18] RAID_MEM_CPU_ACC_ADDR_AUTO_INC
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t ADDR                        :11;     ///<BIT [30:20] ADDR
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} RaidFlowCtrlRaidBlockingCtrlCommandRegister_t;

/// @brief 0x1A20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] DONE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} RaidFlowCtrlRaidBlockingCtrlStatusRegister_t;

/// @brief 0x1A40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STC_ARID                :4;      ///<BIT [3:0] DSM_STC_ARID
        uint32_t DSM_STC_ARLOCK              :2;      ///<BIT [5:4] DSM_STC_ARLOCK
        uint32_t DSM_STC_ARBUFFERABLE        :1;      ///<BIT [6] DSM_STC_ARBUFFERABLE
        uint32_t DSM_STC_ARPROT              :3;      ///<BIT [9:7] DSM_STC_ARPROT
        uint32_t DSM_STC_RD_MAXRSP           :5;      ///<BIT [14:10] DSM_STC_RD_MAXRSP
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DSM_STC_MAXARLEN            :8;      ///<BIT [23:16] DSM_STC_MAXARLEN
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DabAxiReadCfg_t;

/// @brief 0x1A44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t DSM_STC_AWLOCK              :2;      ///<BIT [5:4] DSM_STC_AWLOCK
        uint32_t DSM_STC_AWBUFFERABLE        :1;      ///<BIT [6] DSM_STC_AWBUFFERABLE
        uint32_t DSM_STC_AWPROT              :3;      ///<BIT [9:7] DSM_STC_AWPROT
        uint32_t DSM_STC_WR_MAXRSP           :5;      ///<BIT [14:10] DSM_STC_WR_MAXRSP
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DSM_STC_MAXAWLEN            :8;      ///<BIT [23:16] DSM_STC_MAXAWLEN
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DabAxiWriteCfg_t;

/// @brief 0x1A50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STC_DES_FIFO_RDDAT_ERR  :1;      ///<BIT [0] DSM_STC_DES_FIFO_RDDAT_ERR
        uint32_t DSM_STC_AIF_RDDAT_ERR       :1;      ///<BIT [1] DSM_STC_AIF_RDDAT_ERR
        uint32_t DSM_STC_ACF_RDDAT_ERR       :1;      ///<BIT [2] DSM_STC_ACF_RDDAT_ERR
        uint32_t DSM_STC_HCF_RDDAT_ERR       :1;      ///<BIT [3] DSM_STC_HCF_RDDAT_ERR
        uint32_t DSM_STC_ECCF_RDDAT_ERR      :1;      ///<BIT [4] DSM_STC_ECCF_RDDAT_ERR
        uint32_t DSM_STC_DES_FLC_RDDAT_ERR   :1;      ///<BIT [5] DSM_STC_DES_FLC_RDDAT_ERR
        uint32_t DSM_STC_CSM_AIM_RDDAT_ERR   :1;      ///<BIT [6] DSM_STC_CSM_AIM_RDDAT_ERR
        uint32_t DSM_STC_FLC_ENC_AIM_RDDAT_ERR :1;      ///<BIT [7] DSM_STC_FLC_ENC_AIM_RDDAT_ERR
        uint32_t DSM_STC_FLC_DEC_AIM_RDDAT_ERR :1;      ///<BIT [8] DSM_STC_FLC_DEC_AIM_RDDAT_ERR
        uint32_t DSM_STC_FLC_ENC_SSD_RDDAT_ERR :1;      ///<BIT [9] DSM_STC_FLC_ENC_SSD_RDDAT_ERR
        uint32_t DSM_STC_FLC_DEC_SSD_RDDAT_ERR :1;      ///<BIT [10] DSM_STC_FLC_DEC_SSD_RDDAT_ERR
        uint32_t DSM_STC_CSM_AUX_RDDAT_ERR   :1;      ///<BIT [11] DSM_STC_CSM_AUX_RDDAT_ERR
        uint32_t DSM_STC_AIM_DEA_RDDAT_ERR   :1;      ///<BIT [12] DSM_STC_AIM_DEA_RDDAT_ERR
        uint32_t DSM_STC_ARQ_RDDAT_ERR       :1;      ///<BIT [13] DSM_STC_ARQ_RDDAT_ERR
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} AxiReadErrorStatus_t;

/// @brief 0x1A54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STC_STDM_AIM_WRDAT_ERR  :1;      ///<BIT [0] DSM_STC_STDM_AIM_WRDAT_ERR
        uint32_t DSM_STC_CSM_CQP_WRDAT_ERR   :1;      ///<BIT [1] DSM_STC_CSM_CQP_WRDAT_ERR
        uint32_t DSM_STC_CSM_AUX_WRDAT_ERR   :1;      ///<BIT [2] DSM_STC_CSM_AUX_WRDAT_ERR
        uint32_t DSM_STC_CSM_ADM_WRDAT_ERR   :1;      ///<BIT [3] DSM_STC_CSM_ADM_WRDAT_ERR
        uint32_t DSM_STC_CSM_AIM_WRDAT_ERR   :1;      ///<BIT [4] DSM_STC_CSM_AIM_WRDAT_ERR
        uint32_t DSM_STC_FLC_DEC_AIM_WRDAT_ERR :1;      ///<BIT [5] DSM_STC_FLC_DEC_AIM_WRDAT_ERR
        uint32_t DSM_STC_FLC_ENC_AIM_WRDAT_ERR :1;      ///<BIT [6] DSM_STC_FLC_ENC_AIM_WRDAT_ERR
        uint32_t DSM_STC_DES_FLC_WRDAT_ERR   :1;      ///<BIT [7] DSM_STC_DES_FLC_WRDAT_ERR
        uint32_t DSM_STC_ACQ_WRDAT_ERR       :1;      ///<BIT [8] DSM_STC_ACQ_WRDAT_ERR
        uint32_t DSM_SQ_DES_PTRP_WRDAT_ERR   :1;      ///<BIT [9] DSM_SQ_DES_PTRP_WRDAT_ERR
        uint32_t DSM_SQ_AUX_PTRP_WRDAT_ERR   :1;      ///<BIT [10] DSM_SQ_AUX_PTRP_WRDAT_ERR
        uint32_t DSM_SQ_LBA_PTRP_WRDAT_ERR   :1;      ///<BIT [11] DSM_SQ_LBA_PTRP_WRDAT_ERR
        uint32_t DSM_SQ_ECF_PTRP_WRDAT_ERR   :1;      ///<BIT [12] DSM_SQ_ECF_PTRP_WRDAT_ERR
        uint32_t DSM_CQ_TRKC_PTRP_WRDAT_ERR  :1;      ///<BIT [13] DSM_CQ_TRKC_PTRP_WRDAT_ERR
        uint32_t DSM_CQ_ERRM_PTRP_WRDAT_ERR  :1;      ///<BIT [14] DSM_CQ_ERRM_PTRP_WRDAT_ERR
        uint32_t DSM_CQ_NOTI_PTRP_WRDAT_ERR  :1;      ///<BIT [15] DSM_CQ_NOTI_PTRP_WRDAT_ERR
        uint32_t DSM_CQ_AUXE_PTRP_WRDAT_ERR  :1;      ///<BIT [16] DSM_CQ_AUXE_PTRP_WRDAT_ERR
        uint32_t DSM_CQ_ADMD_PTRP_WRDAT_ERR  :1;      ///<BIT [17] DSM_CQ_ADMD_PTRP_WRDAT_ERR
        uint32_t DSM_ARQ_PTRP_WRDAT_ERR      :1;      ///<BIT [18] DSM_ARQ_PTRP_WRDAT_ERR
        uint32_t DSM_ACQ_PTRP_WRDAT_ERR      :1;      ///<BIT [19] DSM_ACQ_PTRP_WRDAT_ERR
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} AxiWriteErrorStatus_t;

/// @brief 0x1A5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_STM_MEM_EXT_WRTC_EN :1;      ///<BIT [0] DSM_SDM_STM_MEM_EXT_WRTC_EN
        uint32_t DSM_SDM_STM_MEM_RTSEL       :2;      ///<BIT [2:1] DSM_SDM_STM_MEM_RTSEL
        uint32_t DSM_SDM_STM_MEM_WTSEL       :2;      ///<BIT [4:3] DSM_SDM_STM_MEM_WTSEL
        uint32_t DSM_SDM_STM_MEM_SLP         :1;      ///<BIT [5] DSM_SDM_STM_MEM_SLP
        uint32_t DSM_SDM_STM_MEM_DSLP        :1;      ///<BIT [6] DSM_SDM_STM_MEM_DSLP
        uint32_t DSM_SDM_STM_MEM_SD          :1;      ///<BIT [7] DSM_SDM_STM_MEM_SD
        uint32_t DSM_SDM_STM_MEM_1BEN        :1;      ///<BIT [8] DSM_SDM_STM_MEM_1BEN
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} SkipStatisticMemoryPowerControl_t;

/// @brief 0x1A60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_STM_MEM_CPU_ACC_ADDR :10;     ///<BIT [9:0] DSM_SDM_STM_MEM_CPU_ACC_ADDR
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t DSM_SDM_STM_MEM_CPU_ACC_EN  :1;      ///<BIT [16] DSM_SDM_STM_MEM_CPU_ACC_EN
        uint32_t DSM_SDM_STM_MEM_CPU_WR1_RD0 :1;      ///<BIT [17] DSM_SDM_STM_MEM_CPU_WR1_RD0
        uint32_t DSM_SDM_STM_MEM_CPU_ADDR_AUTO_INC :1;      ///<BIT [18] DSM_SDM_STM_MEM_CPU_ADDR_AUTO_INC
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} SkipStatisticMemoryControls_t;

/// @brief 0x1A64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_STM_MEM_CPU_ACC_DATA :16;     ///<BIT [15:0] DSM_SDM_STM_MEM_CPU_ACC_DATA
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SkipStatisticMemoryData_t;

/// @brief 0x1A6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRK_MEM_EXT_WRTC_EN     :1;      ///<BIT [0] DSM_TRK_MEM_EXT_WRTC_EN
        uint32_t DSM_TRK_MEM_RTSEL           :2;      ///<BIT [2:1] DSM_TRK_MEM_RTSEL
        uint32_t DSM_TRK_MEM_WTSEL           :2;      ///<BIT [4:3] DSM_TRK_MEM_WTSEL
        uint32_t DSM_TRK_MEM_SLP             :1;      ///<BIT [5] DSM_TRK_MEM_SLP
        uint32_t DSM_TRK_MEM_DSLP            :1;      ///<BIT [6] DSM_TRK_MEM_DSLP
        uint32_t DSM_TRK_MEM_SD              :1;      ///<BIT [7] DSM_TRK_MEM_SD
        uint32_t DSM_TRK_MEM_1BEN            :1;      ///<BIT [8] DSM_TRK_MEM_1BEN
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} TrackAuMemoryPowerControls_t;

/// @brief 0x1A70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRK_MEM_CPU_ACC_ADDR    :12;     ///<BIT [11:0] DSM_TRK_MEM_CPU_ACC_ADDR
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DSM_TRK_MEM_CPU_ACC_EN      :1;      ///<BIT [16] DSM_TRK_MEM_CPU_ACC_EN
        uint32_t DSM_TRK_MEM_CPU_WR1_RD0     :1;      ///<BIT [17] DSM_TRK_MEM_CPU_WR1_RD0
        uint32_t DSM_TRK_MEM_CPU_ADDR_AUTO_INC :1;      ///<BIT [18] DSM_TRK_MEM_CPU_ADDR_AUTO_INC
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} TrackAuMemoryControls_t;

/// @brief 0x1A74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRK_MEM_CPU_ACC_DATA    :28;     ///<BIT [27:0] DSM_TRK_MEM_CPU_ACC_DATA
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} TrackAuMemoryDataLow_t;

/// @brief 0x1AB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR0                :16;     ///<BIT [15:0] DSM_PWM_PCR0
        uint32_t DSM_PWM_PCR1                :16;     ///<BIT [31:16] DSM_PWM_PCR1
    } b;
} PowerManagerPowerCredit0Cfg_t;

/// @brief 0x1AB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR2                :16;     ///<BIT [15:0] DSM_PWM_PCR2
        uint32_t DSM_PWM_PCR3                :16;     ///<BIT [31:16] DSM_PWM_PCR3
    } b;
} PowerManagerPowerCredit1Cfg_t;

/// @brief 0x1AB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR4                :16;     ///<BIT [15:0] DSM_PWM_PCR4
        uint32_t DSM_PWM_PCR5                :16;     ///<BIT [31:16] DSM_PWM_PCR5
    } b;
} PowerManagerPowerCredit2Cfg_t;

/// @brief 0x1ABC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR6                :16;     ///<BIT [15:0] DSM_PWM_PCR6
        uint32_t DSM_PWM_PCR7                :16;     ///<BIT [31:16] DSM_PWM_PCR7
    } b;
} PowerManagerPowerCredit3Cfg_t;

/// @brief 0x1AC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR8                :16;     ///<BIT [15:0] DSM_PWM_PCR8
        uint32_t DSM_PWM_PCR9                :16;     ///<BIT [31:16] DSM_PWM_PCR9
    } b;
} PowerManagerPowerCredit4Cfg_t;

/// @brief 0x1AC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR10               :16;     ///<BIT [15:0] DSM_PWM_PCR10
        uint32_t DSM_PWM_PCR11               :16;     ///<BIT [31:16] DSM_PWM_PCR11
    } b;
} PowerManagerPowerCredit5Cfg_t;

/// @brief 0x1AC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR12               :16;     ///<BIT [15:0] DSM_PWM_PCR12
        uint32_t DSM_PWM_PCR13               :16;     ///<BIT [31:16] DSM_PWM_PCR13
    } b;
} PowerManagerPowerCredit6Cfg_t;

/// @brief 0x1ACC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_PCR14               :16;     ///<BIT [15:0] DSM_PWM_PCR14
        uint32_t DSM_PWM_PCR15               :16;     ///<BIT [31:16] DSM_PWM_PCR15
    } b;
} PowerManagerPowerCredit7Cfg_t;

/// @brief 0x1C1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_CTRL_RST_Q0         :1;      ///<BIT [0] DSM_ARQ_CTRL_RST_Q0
        uint32_t DSM_ARQ_CTRL_RST_Q1         :1;      ///<BIT [1] DSM_ARQ_CTRL_RST_Q1
        uint32_t DSM_ARQ_CTRL_RST_Q2         :1;      ///<BIT [2] DSM_ARQ_CTRL_RST_Q2
        uint32_t DSM_ARQ_CTRL_RST_Q3         :1;      ///<BIT [3] DSM_ARQ_CTRL_RST_Q3
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortRequestQueueControl_t;

/// @brief 0x1C20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_CFG_QEN             :4;      ///<BIT [3:0] DSM_ARQ_CFG_QEN
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortRequestQueueConfig_t;

/// @brief 0x1C54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ0_ACQ                :2;      ///<BIT [1:0] DSM_ARQ0_ACQ
        uint32_t DSM_ARQ1_ACQ                :2;      ///<BIT [3:2] DSM_ARQ1_ACQ
        uint32_t DSM_ARQ2_ACQ                :2;      ///<BIT [5:4] DSM_ARQ2_ACQ
        uint32_t DSM_ARQ3_ACQ                :2;      ///<BIT [7:6] DSM_ARQ3_ACQ
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueueAssociatedCqId_t;

/// @brief 0x1C7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_CTRL_RST_Q0         :1;      ///<BIT [0] DSM_ACQ_CTRL_RST_Q0
        uint32_t DSM_ACQ_CTRL_RST_Q1         :1;      ///<BIT [1] DSM_ACQ_CTRL_RST_Q1
        uint32_t DSM_ACQ_CTRL_RST_Q2         :1;      ///<BIT [2] DSM_ACQ_CTRL_RST_Q2
        uint32_t DSM_ACQ_CTRL_RST_Q3         :1;      ///<BIT [3] DSM_ACQ_CTRL_RST_Q3
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortCqControl_t;

/// @brief 0x1C80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_CFG_QEN             :4;      ///<BIT [3:0] DSM_ACQ_CFG_QEN
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortCqConfig_t;

/// @brief 0x1CD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_VCNT0               :8;      ///<BIT [7:0] DSM_ACQ_VCNT0
        uint32_t DSM_ACQ_VCNT1               :8;      ///<BIT [15:8] DSM_ACQ_VCNT1
        uint32_t DSM_ACQ_VCNT2               :8;      ///<BIT [23:16] DSM_ACQ_VCNT2
        uint32_t DSM_ACQ_VCNT3               :8;      ///<BIT [31:24] DSM_ACQ_VCNT3
    } b;
} AbortCqValidCounter_t;

/// @brief 0x1CD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_PTRP_ETRY_THR       :8;      ///<BIT [7:0] DSM_ACQ_PTRP_ETRY_THR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCqPointerPostingEntryThr_t;

/// @brief 0x1CDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_PTRP_TICK_TIME_SEL  :4;      ///<BIT [3:0] DSM_ACQ_PTRP_TICK_TIME_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortCqPointerPostingTickTimerSelect_t;

/// @brief 0x1CE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_INTR_STT            :4;      ///<BIT [3:0] DSM_ACQ_INTR_STT
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t DSM_ACQ_INTR_QERR           :4;      ///<BIT [11:8] DSM_ACQ_INTR_QERR
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} AbortCqIntr_t;

/// @brief 0x1CE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_INTR_ETRY_THR       :8;      ///<BIT [7:0] DSM_ACQ_INTR_ETRY_THR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortCqIntrEntryThr_t;

/// @brief 0x1CE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_INTR_TICK_TIME_SEL  :4;      ///<BIT [3:0] DSM_ACQ_INTR_TICK_TIME_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortCqIntrTickTimerSelect_t;

/// @brief 0x1CEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ACQ_INTR_MSK            :4;      ///<BIT [3:0] DSM_ACQ_INTR_MSK
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortCqIntrMask_t;

/// @brief 0x1E00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_CFG_TICK_TIME_SEL :4;      ///<BIT [3:0] DSM_ABTM_ABM_CFG_TICK_TIME_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortBitmapConfig_t;

/// @brief 0x1E84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1S_IABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1S_IABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} ImmediateAbortBitmapWriteOneSet_t;

/// @brief 0x1E88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1S_PABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1S_PABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PendingAbortBitmapWriteOneSet_t;

/// @brief 0x1E8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1S_SABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1S_SABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SelectiveAbortBitmapWriteOneSet_t;

/// @brief 0x1F04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1C_IABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1C_IABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} ImmediateAbortBitmapWriteOneClear_t;

/// @brief 0x1F08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1C_PABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1C_PABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} PendingAbortBitmapWriteOneClear_t;

/// @brief 0x1F0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ABM_W1C_SABM       :16;     ///<BIT [15:0] DSM_ABTM_ABM_W1C_SABM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SelectiveAbortBitmapWriteOneClear_t;

/// @brief 0x1F60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_PTRP_ETRY_THR       :8;      ///<BIT [7:0] DSM_ARQ_PTRP_ETRY_THR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} AbortRequestQueuePointerPostingEntryThr_t;

/// @brief 0x1F64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_PTRP_TICK_TIME_SEL  :4;      ///<BIT [3:0] DSM_ARQ_PTRP_TICK_TIME_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortRequestQueuePointerPostingTickTimerSelect_t;

/// @brief 0x1F68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_INTR_QERR           :4;      ///<BIT [3:0] DSM_ARQ_INTR_QERR
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortRequestQueueIntr_t;

/// @brief 0x1F74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ARQ_INTR_MSK            :4;      ///<BIT [3:0] DSM_ARQ_INTR_MSK
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} AbortRequestQueueIntrMask_t;

/// @brief 0x1F84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_ABTM_ARQ_TML            :16;     ///<BIT [15:0] DSM_ABTM_ARQ_TML
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} AbortRequestQueueTimeLimit_t;

/// @brief 0x1FE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_CFG_STM_EN          :1;      ///<BIT [0] DSM_SDM_CFG_STM_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} SkippedFifoStatisticMemoryCfg_t;

/// @brief 0x1FEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_STM_NOTI_LB         :8;      ///<BIT [7:0] DSM_SDM_STM_NOTI_LB
        uint32_t DSM_SDM_STM_NOTI_UB         :8;      ///<BIT [15:8] DSM_SDM_STM_NOTI_UB
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} SkippedFifoStatisticMemoryNotifBound_t;

/// @brief 0x2020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TICK_TIME_CFG0          :1;      ///<BIT [0] DSM_TICK_TIME_CFG0
        uint32_t DSM_TICK_TIME_CFG1          :1;      ///<BIT [1] DSM_TICK_TIME_CFG1
        uint32_t DSM_TICK_TIME_CFG2          :1;      ///<BIT [2] DSM_TICK_TIME_CFG2
        uint32_t DSM_TICK_TIME_CFG3          :1;      ///<BIT [3] DSM_TICK_TIME_CFG3
        uint32_t DSM_TICK_TIME_CFG4          :1;      ///<BIT [4] DSM_TICK_TIME_CFG4
        uint32_t DSM_TICK_TIME_CFG5          :1;      ///<BIT [5] DSM_TICK_TIME_CFG5
        uint32_t DSM_TICK_TIME_CFG6          :1;      ///<BIT [6] DSM_TICK_TIME_CFG6
        uint32_t DSM_TICK_TIME_CFG7          :1;      ///<BIT [7] DSM_TICK_TIME_CFG7
        uint32_t DSM_TICK_TIME_CFG8          :1;      ///<BIT [8] DSM_TICK_TIME_CFG8
        uint32_t DSM_TICK_TIME_CFG9          :1;      ///<BIT [9] DSM_TICK_TIME_CFG9
        uint32_t DSM_TICK_TIME_CFG10         :1;      ///<BIT [10] DSM_TICK_TIME_CFG10
        uint32_t DSM_TICK_TIME_CFG11         :1;      ///<BIT [11] DSM_TICK_TIME_CFG11
        uint32_t DSM_TICK_TIME_CFG12         :1;      ///<BIT [12] DSM_TICK_TIME_CFG12
        uint32_t DSM_TICK_TIME_CFG13         :1;      ///<BIT [13] DSM_TICK_TIME_CFG13
        uint32_t DSM_TICK_TIME_CFG14         :1;      ///<BIT [14] DSM_TICK_TIME_CFG14
        uint32_t DSM_TICK_TIME_CFG15         :1;      ///<BIT [15] DSM_TICK_TIME_CFG15
        uint32_t DSM_RSO_TIME_CFG            :1;      ///<BIT [16] DSM_RSO_TIME_CFG
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} ResolutionTickTimerCfg_t;

/// @brief 0x2024
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TICK_TIME_CTRL0         :1;      ///<BIT [0] DSM_TICK_TIME_CTRL0
        uint32_t DSM_TICK_TIME_CTRL1         :1;      ///<BIT [1] DSM_TICK_TIME_CTRL1
        uint32_t DSM_TICK_TIME_CTRL2         :1;      ///<BIT [2] DSM_TICK_TIME_CTRL2
        uint32_t DSM_TICK_TIME_CTRL3         :1;      ///<BIT [3] DSM_TICK_TIME_CTRL3
        uint32_t DSM_TICK_TIME_CTRL4         :1;      ///<BIT [4] DSM_TICK_TIME_CTRL4
        uint32_t DSM_TICK_TIME_CTRL5         :1;      ///<BIT [5] DSM_TICK_TIME_CTRL5
        uint32_t DSM_TICK_TIME_CTRL6         :1;      ///<BIT [6] DSM_TICK_TIME_CTRL6
        uint32_t DSM_TICK_TIME_CTRL7         :1;      ///<BIT [7] DSM_TICK_TIME_CTRL7
        uint32_t DSM_TICK_TIME_CTRL8         :1;      ///<BIT [8] DSM_TICK_TIME_CTRL8
        uint32_t DSM_TICK_TIME_CTRL9         :1;      ///<BIT [9] DSM_TICK_TIME_CTRL9
        uint32_t DSM_TICK_TIME_CTRL10        :1;      ///<BIT [10] DSM_TICK_TIME_CTRL10
        uint32_t DSM_TICK_TIME_CTRL11        :1;      ///<BIT [11] DSM_TICK_TIME_CTRL11
        uint32_t DSM_TICK_TIME_CTRL12        :1;      ///<BIT [12] DSM_TICK_TIME_CTRL12
        uint32_t DSM_TICK_TIME_CTRL13        :1;      ///<BIT [13] DSM_TICK_TIME_CTRL13
        uint32_t DSM_TICK_TIME_CTRL14        :1;      ///<BIT [14] DSM_TICK_TIME_CTRL14
        uint32_t DSM_TICK_TIME_CTRL15        :1;      ///<BIT [15] DSM_TICK_TIME_CTRL15
        uint32_t DSM_RSO_TIME_CTRL           :1;      ///<BIT [16] DSM_RSO_TIME_CTRL
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} ResolutionTickTimerControl_t;

/// @brief 0x2070
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_DEA_DCMD_ID         :13;     ///<BIT [12:0] DSM_AIM_DEA_DCMD_ID
        uint32_t RSVD_13_23                  :11;     ///<BIT [23:13] rsvd_13_23
        uint32_t DSM_AIM_DEA_FCQID           :4;      ///<BIT [27:24] DSM_AIM_DEA_FCQID
        uint32_t RSVD_28_30                  :3;      ///<BIT [30:28] rsvd_28_30
        uint32_t DSM_AIM_DEA_NE              :1;      ///<BIT [31] DSM_AIM_DEA_NE
    } b;
} DsmAimDeallocationData_t;

/// @brief 0x2074
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_DEA_ACNT            :4;      ///<BIT [3:0] DSM_AIM_DEA_ACNT
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t DSM_AIM_DEA_RPTR            :3;      ///<BIT [10:8] DSM_AIM_DEA_RPTR
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t DSM_AIM_DEA_WPTR            :3;      ///<BIT [18:16] DSM_AIM_DEA_WPTR
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} DsmAimDeallocationFifoPointerCounter_t;

/// @brief 0x2080
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_NUM_ETRY            :12;     ///<BIT [11:0] DSM_AIM_NUM_ETRY
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DsmAimEntryNumber_t;

/// @brief 0x2084
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_NUM_ACT_LJP_CH0     :4;      ///<BIT [3:0] DSM_LAC_NUM_ACT_LJP_CH0
        uint32_t DSM_LAC_NUM_ACT_LJP_CH1     :4;      ///<BIT [7:4] DSM_LAC_NUM_ACT_LJP_CH1
        uint32_t DSM_LAC_NUM_ACT_LJP_CH2     :4;      ///<BIT [11:8] DSM_LAC_NUM_ACT_LJP_CH2
        uint32_t DSM_LAC_NUM_ACT_LJP_CH3     :4;      ///<BIT [15:12] DSM_LAC_NUM_ACT_LJP_CH3
        uint32_t DSM_LAC_NUM_ACT_LJP_CH4     :4;      ///<BIT [19:16] DSM_LAC_NUM_ACT_LJP_CH4
        uint32_t DSM_LAC_NUM_ACT_LJP_CH5     :4;      ///<BIT [23:20] DSM_LAC_NUM_ACT_LJP_CH5
        uint32_t DSM_LAC_NUM_ACT_LJP_CH6     :4;      ///<BIT [27:24] DSM_LAC_NUM_ACT_LJP_CH6
        uint32_t DSM_LAC_NUM_ACT_LJP_CH7     :4;      ///<BIT [31:28] DSM_LAC_NUM_ACT_LJP_CH7
    } b;
} DsmLunAvailCounterNumberOfActiveLunJobProcessor0_t;

/// @brief 0x2088
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_NUM_ACT_LJP_CH8     :4;      ///<BIT [3:0] DSM_LAC_NUM_ACT_LJP_CH8
        uint32_t DSM_LAC_NUM_ACT_LJP_CH9     :4;      ///<BIT [7:4] DSM_LAC_NUM_ACT_LJP_CH9
        uint32_t DSM_LAC_NUM_ACT_LJP_CH10    :4;      ///<BIT [11:8] DSM_LAC_NUM_ACT_LJP_CH10
        uint32_t DSM_LAC_NUM_ACT_LJP_CH11    :4;      ///<BIT [15:12] DSM_LAC_NUM_ACT_LJP_CH11
        uint32_t DSM_LAC_NUM_ACT_LJP_CH12    :4;      ///<BIT [19:16] DSM_LAC_NUM_ACT_LJP_CH12
        uint32_t DSM_LAC_NUM_ACT_LJP_CH13    :4;      ///<BIT [23:20] DSM_LAC_NUM_ACT_LJP_CH13
        uint32_t DSM_LAC_NUM_ACT_LJP_CH14    :4;      ///<BIT [27:24] DSM_LAC_NUM_ACT_LJP_CH14
        uint32_t DSM_LAC_NUM_ACT_LJP_CH15    :4;      ///<BIT [31:28] DSM_LAC_NUM_ACT_LJP_CH15
    } b;
} DsmLunAvailCounterNumberOfActiveLunJobProcessor1_t;

/// @brief 0x208C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AFR_CMD_AFC_CLR         :1;      ///<BIT [0] DSM_AFR_CMD_AFC_CLR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmAuFormatRequestCommand_t;

/// @brief 0x2098
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_LAC_NUM_AJS             :4;      ///<BIT [3:0] DSM_LAC_NUM_AJS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} LunAvailCounterNumberOfAvailableJobSlot_t;

/// @brief 0x23F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_INTF_CTRL_AXI_WR_ABT    :1;      ///<BIT [0] DSM_INTF_CTRL_AXI_WR_ABT
        uint32_t DSM_INTF_CTRL_AXI_RD_ABT    :1;      ///<BIT [1] DSM_INTF_CTRL_AXI_RD_ABT
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} AxiAbortInterfaceControl_t;

/// @brief 0x23F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_INTF_STT_AXI_WR_ABT     :1;      ///<BIT [0] DSM_INTF_STT_AXI_WR_ABT
        uint32_t DSM_INTF_STT_AXI_RD_ABT     :1;      ///<BIT [1] DSM_INTF_STT_AXI_RD_ABT
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} AxiAbortInterfaceStatus_t;

/// @brief 0x2400
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STDM_CTRL_LOCK          :1;      ///<BIT [0] DSM_STDM_CTRL_LOCK
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} StartDescManagerControl_t;

/// @brief 0x2404
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STDM_ASYNC_ERR_CNT      :8;      ///<BIT [7:0] DSM_STDM_ASYNC_ERR_CNT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} StartDescManagerAsyncErrorCount_t;

/// @brief 0x2408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRK_MEM_F1B_ERR_INJ     :1;      ///<BIT [0] DSM_TRK_MEM_F1B_ERR_INJ
        uint32_t DSM_SDM_STM_F1B_ERR_INJ     :1;      ///<BIT [1] DSM_SDM_STM_F1B_ERR_INJ
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_F1B_ERR_INJ :1;      ///<BIT [2] DSM_MEM_RAID_BUF_ID_MEM_F1B_ERR_INJ
        uint32_t DSM_MEM_SKIP_MEM_F1B_ERR_INJ :1;      ///<BIT [3] DSM_MEM_SKIP_MEM_F1B_ERR_INJ
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DsmMemFe1b_t;

/// @brief 0x240C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_TRK_MEM_F2B_ERR_INJ     :1;      ///<BIT [0] DSM_TRK_MEM_F2B_ERR_INJ
        uint32_t DSM_SDM_STM_F2B_ERR_INJ     :1;      ///<BIT [1] DSM_SDM_STM_F2B_ERR_INJ
        uint32_t DSM_MEM_RAID_BUF_ID_MEM_F2B_ERR_INJ :1;      ///<BIT [2] DSM_MEM_RAID_BUF_ID_MEM_F2B_ERR_INJ
        uint32_t DSM_MEM_SKIP_MEM_F2B_ERR_INJ :1;      ///<BIT [3] DSM_MEM_SKIP_MEM_F2B_ERR_INJ
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DsmMemFe2b_t;

/// @brief 0x2420
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_STDM_STT_ACTQ_EMPTY     :1;      ///<BIT [0] DSM_STDM_STT_ACTQ_EMPTY
        uint32_t DSM_STDM_STT_SKDM_FIFO_FULL :1;      ///<BIT [1] DSM_STDM_STT_SKDM_FIFO_FULL
        uint32_t DSM_STDM_STT_AIM_CAM_FULL   :1;      ///<BIT [2] DSM_STDM_STT_AIM_CAM_FULL
        uint32_t DSM_STDM_STT_ECT_CAM_FULL   :1;      ///<BIT [3] DSM_STDM_STT_ECT_CAM_FULL
        uint32_t DSM_STDM_STT_ECU_ENC_FULL   :1;      ///<BIT [4] DSM_STDM_STT_ECU_ENC_FULL
        uint32_t DSM_STDM_STT_ECU_DEC_FULL   :1;      ///<BIT [5] DSM_STDM_STT_ECU_DEC_FULL
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] rsvd_6_15
        uint32_t DSM_STDM_STT_SA_BUSY        :1;      ///<BIT [16] DSM_STDM_STT_SA_BUSY
        uint32_t DSM_STDM_STT_MSM_BUSY       :1;      ///<BIT [17] DSM_STDM_STT_MSM_BUSY
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} DsmStimulateDescManagerStatus_t;

/// @brief 0x2424
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_CSM_STT_ENG_BUSY        :1;      ///<BIT [0] DSM_CSM_STT_ENG_BUSY
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmCompleteStatusManagerStatus_t;

/// @brief 0x2428
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SDM_STT_BUSY            :1;      ///<BIT [0] DSM_SDM_STT_BUSY
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmSkipDescManagerStatus_t;

/// @brief 0x242C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ALT_STT_BUSY        :1;      ///<BIT [0] DSM_AIM_ALT_STT_BUSY
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmAuInformationMemoryLookupTableStatus_t;

/// @brief 0x2490
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ALT_CPU_ACC_CTRL_EN :1;      ///<BIT [0] DSM_AIM_ALT_CPU_ACC_CTRL_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} AuInformationMemoryLookupTableCpuAccessEnable_t;

/// @brief 0x2494
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ALT_CPU_ACC_CTRL_ADDR :12;     ///<BIT [11:0] DSM_AIM_ALT_CPU_ACC_CTRL_ADDR
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} AuInformationMemoryLookupTableCpuAccessAddress_t;

/// @brief 0x249C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ELT_CPU_ACC_CTRL_EN :1;      ///<BIT [0] DSM_AIM_ELT_CPU_ACC_CTRL_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} AuInformationMemoryEctLookupTableCpuAccessEnable_t;

/// @brief 0x24A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_AIM_ELT_CPU_ACC_CTRL_ADDR :7;      ///<BIT [6:0] DSM_AIM_ELT_CPU_ACC_CTRL_ADDR
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} AuInformationMemoryEctLookupTableCpuAccessAddress_t;

/// @brief 0x24B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIR                         :3;      ///<BIT [2:0] DIR
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t LOCK                        :1;      ///<BIT [8] LOCK
        uint32_t RSVD_9_19                   :11;     ///<BIT [19:9] rsvd_9_19
        uint32_t ADDR                        :11;     ///<BIT [30:20] ADDR
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} ActiveDescTrackingTableCommandRegister_t;

/// @brief 0x24B4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] DONE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} ActiveDescTrackingTableStatusRegister_t;

/// @brief 0x24C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIR                         :3;      ///<BIT [2:0] DIR
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t LOCK                        :1;      ///<BIT [8] LOCK
        uint32_t RSVD_9_19                   :11;     ///<BIT [19:9] rsvd_9_19
        uint32_t ADDR                        :8;      ///<BIT [27:20] ADDR
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} SkipDescTrackingTableCommandRegister_t;

/// @brief 0x24C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] DONE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} SkipDescTrackingTableStatusRegister_t;

/// @brief 0x24C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SKIP_FIFO_CAM_CPU_ACC_EN :1;      ///<BIT [0] DSM_SKIP_FIFO_CAM_CPU_ACC_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} SkipFifoCamCpuAccessEnable_t;

/// @brief 0x24CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_SKIP_FIFO_CAM_ADDR      :8;      ///<BIT [7:0] DSM_SKIP_FIFO_CAM_ADDR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SkipFifoCamAccessAddress_t;

/// @brief 0x2800
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSM_PWM_CTRL_RST            :1;      ///<BIT [0] DSM_PWM_CTRL_RST
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DsmPowerCreditControl_t;

typedef struct
{
    DsmTopControl_t dsmTopControl;                                          // 0x0 : dsm_reg_0000 / DSM Top Control
    DsmTopChannelMappingTableCh07_t dsmTopChannelMappingTableCh07[2];       // 0x4 : dsm_reg_0004 / DSM Top Channel Mapping Table CH0_7
    DsmCfg_t dsmCfg;                                                        // 0xC : dsm_reg_000C / DSM Configuration
    uint8_t rsvd10[4];                                                      // 0x10 : rsvd_10 / rsvd_10
    uint32_t rowIncrementDsmFdesRraIncVal;                                  // 0x14 : dsm_reg_0014 / Row Increment
    uint8_t rsvd18[4];                                                      // 0x18 : rsvd_18 / rsvd_18
    LunAvailableCounterCfg_t lunAvailableCounterCfg;                        // 0x1C : dsm_reg_001C / LUN Available Counter Configuration
    LunAvailableCounterUsageCountMonitor_t lunAvailableCounterUsageCountMonitor;// 0x20 : dsm_reg_0020 / LUN Available Counter Usage Count Monitor
    SkipDescManagerCfg_t skipDescManagerCfg;                                // 0x24 : dsm_reg_0024 / Skip Descriptor Manager Configuration
    SkipDescManagerSkipFifoThrCfg_t skipDescManagerSkipFifoThrCfg;          // 0x28 : dsm_reg_0028 / Skip Descriptor Manager Skip FIFO Threshold Configuration
    uint32_t skipDescManagerSkipTimerDsmSdmFlsTml;                          // 0x2C : dsm_reg_002C / Skip Descriptor Manager Skip Timer
    DsmSdmStmNotiAcq0_t dsmSdmStmNotiAcq0[2];                               // 0x30 : DSM_SDM_STM_NOTI_ACQ_0 / DSM_SDM_STM_NOTI_ACQ_0
    DsmSqpIntrStatus_t dsmSqpIntrStatus;                                    // 0x38 : dsm_reg_0038 / DSM SQP Interrupt Status
    DsmSqpIntrStatusQueueErrorMask_t dsmSqpIntrStatusQueueErrorMask;        // 0x3C : dsm_reg_003C / DSM SQP Interrupt Status Queue Error Mask
    DsmCqpIntrStatusQueueError_t dsmCqpIntrStatusQueueError;                // 0x40 : dsm_reg_0040 / DSM CQP Interrupt Status Queue Error
    DsmCqpIntrStatusQueueErrorMask_t dsmCqpIntrStatusQueueErrorMask;        // 0x44 : dsm_reg_0044 / DSM CQP Interrupt Status Queue Error Mask
    DsmIntrStatusAndMask1_t dsmIntrStatusAndMask1;                          // 0x48 : dsm_reg_0048 / DSM Interrupt Status and Mask 1
    DsmIntrStatusAndMask2_t dsmIntrStatusAndMask2;                          // 0x4C : dsm_reg_004C / DSM Interrupt Status and Mask 2
    DsmIntrStatusAndMask1_t dsmIntrStatusAndMask3;                          // 0x50 : dsm_reg_0050 / DSM Interrupt Status and Mask 3
    DsmIntrStatusAndMask2_t dsmIntrStatusAndMask4;                          // 0x54 : dsm_reg_0054 / DSM Interrupt Status and Mask 4
    uint8_t rsvd58[8];                                                      // 0x58 : rsvd_58 / rsvd_58
    DsmIntfCfg_t dsmIntfCfg;                                                // 0x60 : dsm_reg_0060 / DSM_INTF_CFG
    uint8_t rsvd64[12];                                                     // 0x64 : rsvd_64 / rsvd_64
    uint32_t auInformationMemoryCitStartAddressLowDsmAimBaddrCitLow;        // 0x70 : dsm_reg_0070 / AU Information Memory CIT Start Address Low
    AuInformationMemoryCitStartAddressHigh_t auInformationMemoryCitStartAddressHigh;// 0x74 : dsm_reg_0074 / AU Information Memory CIT Start Address High
    uint32_t auInformationMemoryAttStartAddressLowDsmAimBaddrAttLow;        // 0x78 : dsm_reg_0078 / AU Information Memory ATT Start Address Low
    AuInformationMemoryAttStartAddressHigh_t auInformationMemoryAttStartAddressHigh;// 0x7C : dsm_reg_007C / AU Information Memory ATT Start Address High
    uint32_t auInformationMemoryEctStartAddressLowDsmAimBaddrEctLow;        // 0x80 : dsm_reg_0080 / AU Information Memory ECT Start Address Low
    AuInformationMemoryEctStartAddressHigh_t auInformationMemoryEctStartAddressHigh;// 0x84 : dsm_reg_0084 / AU Information Memory ECT Start Address High
    AuInformationMemorySizeCfg_t auInformationMemorySizeCfg;                // 0x88 : dsm_reg_0088 / AU Information Memory Size Configuration
    uint8_t rsvd8c[4];                                                      // 0x8C : rsvd_8c / rsvd_8c
    InteractionQueueGlobalCfg_t interactionQueueGlobalCfg;                  // 0x90 : dsm_reg_0090 / Interaction Queue Global Configuration
    uint8_t rsvd94[108];                                                    // 0x94 : rsvd_94 / rsvd_94
    SqPackCfg_t sqPackCfg;                                                  // 0x100 : dsm_reg_0100 / Submission Queue Pack Configuration
    SqPackControl_t sqPackControl;                                          // 0x104 : dsm_reg_0104 / Submission Queue Pack Control
    uint8_t rsvd108[8];                                                     // 0x108 : rsvd_108 / rsvd_108
    SqDescFifo70AssociatedCqId_t sqDescFifo70AssociatedCqId;                // 0x110 : dsm_reg_0110 / Submission Queue Descriptor FIFO_7_0 associated Completion Queue ID
    SqDescFifo118AssociatedCqId_t sqDescFifo118AssociatedCqId;              // 0x114 : dsm_reg_0114 / Submission Queue Descriptor FIFO_11_8 associated Completion Queue ID
    SqDescFifo70Weight_t sqDescFifo70Weight;                                // 0x118 : dsm_reg_0118 / Submission Queue Descriptor FIFO_7_0 Weight
    SqDescFifo118Weight_t sqDescFifo118Weight;                              // 0x11C : dsm_reg_011c / Submission Queue Descriptor FIFO_11_8 Weight
    uint32_t sqDescFifo0BaseAddressLowDsmSqpBaddrFdes0;                     // 0x120 : dsm_reg_0120 / Submission Queue Descriptor FIFO 0 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo0BaseAddressHigh;                // 0x124 : dsm_reg_0124 / Submission Queue Descriptor FIFO 0 Base Address High
    uint32_t sqDescFifo1BaseAddressLowDsmSqpBaddrFdes1;                     // 0x128 : dsm_reg_0128 / Submission Queue Descriptor FIFO 1 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo1BaseAddressHigh;                // 0x12C : dsm_reg_012c / Submission Queue Descriptor FIFO 1 Base Address High
    uint32_t sqDescFifo2BaseAddressLowDsmSqpBaddrFdes2;                     // 0x130 : dsm_reg_0130 / Submission Queue Descriptor FIFO 2 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo2BaseAddressHigh;                // 0x134 : dsm_reg_0134 / Submission Queue Descriptor FIFO 2 Base Address High
    uint32_t sqDescFifo3BaseAddressLowDsmSqpBaddrFdes3;                     // 0x138 : dsm_reg_0138 / Submission Queue Descriptor FIFO 3 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo3BaseAddressHigh;                // 0x13C : dsm_reg_013c / Submission Queue Descriptor FIFO 3 Base Address High
    uint32_t sqDescFifo4BaseAddressLowDsmSqpBaddrFdes4;                     // 0x140 : dsm_reg_0140 / Submission Queue Descriptor FIFO 4 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo4BaseAddressHigh;                // 0x144 : dsm_reg_0144 / Submission Queue Descriptor FIFO 4 Base Address High
    uint32_t sqDescFifo5BaseAddressLowDsmSqpBaddrFdes5;                     // 0x148 : dsm_reg_0148 / Submission Queue Descriptor FIFO 5 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo5BaseAddressHigh;                // 0x14C : dsm_reg_014c / Submission Queue Descriptor FIFO 5 Base Address High
    uint32_t sqDescFifo6BaseAddressLowDsmSqpBaddrFdes6;                     // 0x150 : dsm_reg_0150 / Submission Queue Descriptor FIFO 6 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo6BaseAddressHigh;                // 0x154 : dsm_reg_0154 / Submission Queue Descriptor FIFO 6 Base Address High
    uint32_t sqDescFifo7BaseAddressLowDsmSqpBaddrFdes7;                     // 0x158 : dsm_reg_0158 / Submission Queue Descriptor FIFO 7 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo7BaseAddressHigh;                // 0x15C : dsm_reg_015c / Submission Queue Descriptor FIFO 7 Base Address High
    uint32_t sqDescFifo8BaseAddressLowDsmSqpBaddrFdes8;                     // 0x160 : dsm_reg_0160 / Submission Queue Descriptor FIFO 8 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo8BaseAddressHigh;                // 0x164 : dsm_reg_0164 / Submission Queue Descriptor FIFO 8 Base Address High
    uint32_t sqDescFifo9BaseAddressLowDsmSqpBaddrFdes9;                     // 0x168 : dsm_reg_0168 / Submission Queue Descriptor FIFO 9 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo9BaseAddressHigh;                // 0x16C : dsm_reg_016c / Submission Queue Descriptor FIFO 9 Base Address High
    uint32_t sqDescFifo10BaseAddressLowDsmSqpBaddrFdes10;                   // 0x170 : dsm_reg_0170 / Submission Queue Descriptor FIFO 10 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo10BaseAddressHigh;               // 0x174 : dsm_reg_0174 / Submission Queue Descriptor FIFO 10 Base Address High
    uint32_t sqDescFifo11BaseAddressLowDsmSqpBaddrFdes11;                   // 0x178 : dsm_reg_0178 / Submission Queue Descriptor FIFO 11 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifo11BaseAddressHigh;               // 0x17C : dsm_reg_017c / Submission Queue Descriptor FIFO 11 Base Address High
    uint32_t sqDescFifo0QueueSizeLowDsmSqpSizeFdes0;                        // 0x180 : dsm_reg_0180 / Submission Queue Descriptor FIFO 0 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo0QueueSizeHigh;                    // 0x184 : dsm_reg_0184 / Submission Queue Descriptor FIFO 0 Queue Size High
    uint32_t sqDescFifo1QueueSizeLowDsmSqpSizeFdes1;                        // 0x188 : dsm_reg_0188 / Submission Queue Descriptor FIFO 1 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo1QueueSizeHigh;                    // 0x18C : dsm_reg_018c / Submission Queue Descriptor FIFO 1 Queue Size High
    uint32_t sqDescFifo2QueueSizeLowDsmSqpSizeFdes2;                        // 0x190 : dsm_reg_0190 / Submission Queue Descriptor FIFO 2 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo2QueueSizeHigh;                    // 0x194 : dsm_reg_0194 / Submission Queue Descriptor FIFO 2 Queue Size High
    uint32_t sqDescFifo3QueueSizeLowDsmSqpSizeFdes3;                        // 0x198 : dsm_reg_0198 / Submission Queue Descriptor FIFO 3 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo3QueueSizeHigh;                    // 0x19C : dsm_reg_019c / Submission Queue Descriptor FIFO 3 Queue Size High
    uint32_t sqDescFifo4QueueSizeLowDsmSqpSizeFdes4;                        // 0x1A0 : dsm_reg_01a0 / Submission Queue Descriptor FIFO 4 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo4QueueSizeHigh;                    // 0x1A4 : dsm_reg_01a4 / Submission Queue Descriptor FIFO 4 Queue Size High
    uint32_t sqDescFifo5QueueSizeLowDsmSqpSizeFdes5;                        // 0x1A8 : dsm_reg_01a8 / Submission Queue Descriptor FIFO 5 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo5QueueSizeHigh;                    // 0x1AC : dsm_reg_01ac / Submission Queue Descriptor FIFO 5 Queue Size High
    uint32_t sqDescFifo6QueueSizeLowDsmSqpSizeFdes6;                        // 0x1B0 : dsm_reg_01b0 / Submission Queue Descriptor FIFO 6 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo6QueueSizeHigh;                    // 0x1B4 : dsm_reg_01b4 / Submission Queue Descriptor FIFO 6 Queue Size High
    uint32_t sqDescFifo7QueueSizeLowDsmSqpSizeFdes7;                        // 0x1B8 : dsm_reg_01b8 / Submission Queue Descriptor FIFO 7 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo7QueueSizeHigh;                    // 0x1BC : dsm_reg_01bc / Submission Queue Descriptor FIFO 7 Queue Size High
    uint32_t sqDescFifo8QueueSizeLowDsmSqpSizeFdes8;                        // 0x1C0 : dsm_reg_01c0 / Submission Queue Descriptor FIFO 8 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo8QueueSizeHigh;                    // 0x1C4 : dsm_reg_01c4 / Submission Queue Descriptor FIFO 8 Queue Size High
    uint32_t sqDescFifo9QueueSizeLowDsmSqpSizeFdes9;                        // 0x1C8 : dsm_reg_01c8 / Submission Queue Descriptor FIFO 9 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo9QueueSizeHigh;                    // 0x1CC : dsm_reg_01cc / Submission Queue Descriptor FIFO 9 Queue Size High
    uint32_t sqDescFifo10QueueSizeLowDsmSqpSizeFdes10;                      // 0x1D0 : dsm_reg_01d0 / Submission Queue Descriptor FIFO 10 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo10QueueSizeHigh;                   // 0x1D4 : dsm_reg_01d4 / Submission Queue Descriptor FIFO 10 Queue Size High
    uint32_t sqDescFifo11QueueSizeLowDsmSqpSizeFdes11;                      // 0x1D8 : dsm_reg_01d8 / Submission Queue Descriptor FIFO 11 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifo11QueueSizeHigh;                   // 0x1DC : dsm_reg_01dc / Submission Queue Descriptor FIFO 11 Queue Size High
    uint32_t sqDescFifo0WritePointerDsmSqpWptrFdes0;                        // 0x1E0 : dsm_reg_01e0 / Submission Queue Descriptor FIFO 0 Write Pointer
    uint32_t sqDescFifo0ReadPointerDsmSqpRptrFdes0;                         // 0x1E4 : dsm_reg_01e4 / Submission Queue Descriptor FIFO 0 Read Pointer
    uint32_t sqDescFifo1WritePointerDsmSqpWptrFdes1;                        // 0x1E8 : dsm_reg_01e8 / Submission Queue Descriptor FIFO 1 Write Pointer
    uint32_t sqDescFifo1ReadPointerDsmSqpRptrFdes1;                         // 0x1EC : dsm_reg_01ec / Submission Queue Descriptor FIFO 1 Read Pointer
    uint32_t sqDescFifo2WritePointerDsmSqpWptrFdes2;                        // 0x1F0 : dsm_reg_01f0 / Submission Queue Descriptor FIFO 2 Write Pointer
    uint32_t sqDescFifo2ReadPointerDsmSqpRptrFdes2;                         // 0x1F4 : dsm_reg_01f4 / Submission Queue Descriptor FIFO 2 Read Pointer
    uint32_t sqDescFifo3WritePointerDsmSqpWptrFdes3;                        // 0x1F8 : dsm_reg_01f8 / Submission Queue Descriptor FIFO 3 Write Pointer
    uint32_t sqDescFifo3ReadPointerDsmSqpRptrFdes3;                         // 0x1FC : dsm_reg_01fc / Submission Queue Descriptor FIFO 3 Read Pointer
    uint32_t sqDescFifo4WritePointerDsmSqpWptrFdes4;                        // 0x200 : dsm_reg_0200 / Submission Queue Descriptor FIFO 4 Write Pointer
    uint32_t sqDescFifo4ReadPointerDsmSqpRptrFdes4;                         // 0x204 : dsm_reg_0204 / Submission Queue Descriptor FIFO 4 Read Pointer
    uint32_t sqDescFifo5WritePointerDsmSqpWptrFdes5;                        // 0x208 : dsm_reg_0208 / Submission Queue Descriptor FIFO 5 Write Pointer
    uint32_t sqDescFifo5ReadPointerDsmSqpRptrFdes5;                         // 0x20C : dsm_reg_020c / Submission Queue Descriptor FIFO 5 Read Pointer
    uint32_t sqDescFifo6WritePointerDsmSqpWptrFdes6;                        // 0x210 : dsm_reg_0210 / Submission Queue Descriptor FIFO 6 Write Pointer
    uint32_t sqDescFifo6ReadPointerDsmSqpRptrFdes6;                         // 0x214 : dsm_reg_0214 / Submission Queue Descriptor FIFO 6 Read Pointer
    uint32_t sqDescFifo7WritePointerDsmSqpWptrFdes7;                        // 0x218 : dsm_reg_0218 / Submission Queue Descriptor FIFO 7 Write Pointer
    uint32_t sqDescFifo7ReadPointerDsmSqpRptrFdes7;                         // 0x21C : dsm_reg_021c / Submission Queue Descriptor FIFO 7 Read Pointer
    uint32_t sqDescFifo8WritePointerDsmSqpWptrFdes8;                        // 0x220 : dsm_reg_0220 / Submission Queue Descriptor FIFO 8 Write Pointer
    uint32_t sqDescFifo8ReadPointerDsmSqpRptrFdes8;                         // 0x224 : dsm_reg_0224 / Submission Queue Descriptor FIFO 8 Read Pointer
    uint32_t sqDescFifo9WritePointerDsmSqpWptrFdes9;                        // 0x228 : dsm_reg_0228 / Submission Queue Descriptor FIFO 9 Write Pointer
    uint32_t sqDescFifo9ReadPointerDsmSqpRptrFdes9;                         // 0x22C : dsm_reg_022c / Submission Queue Descriptor FIFO 9 Read Pointer
    uint32_t sqDescFifo10WritePointerDsmSqpWptrFdes10;                      // 0x230 : dsm_reg_0230 / Submission Queue Descriptor FIFO 10 Write Pointer
    uint32_t sqDescFifo10ReadPointerDsmSqpRptrFdes10;                       // 0x234 : dsm_reg_0234 / Submission Queue Descriptor FIFO 10 Read Pointer
    uint32_t sqDescFifo11WritePointerDsmSqpWptrFdes11;                      // 0x238 : dsm_reg_0238 / Submission Queue Descriptor FIFO 11 Write Pointer
    uint32_t sqDescFifo11ReadPointerDsmSqpRptrFdes11;                       // 0x23C : dsm_reg_023c / Submission Queue Descriptor FIFO 11 Read Pointer
    uint32_t sqDescFifo0EntryNumberCfgDsmSqpVcntFdes0;                      // 0x240 : dsm_reg_0240 / Submission Queue Descriptor FIFO 0 Entry Number Configuration
    uint32_t sqDescFifo1EntryNumberCfgDsmSqpVcntFdes1;                      // 0x244 : dsm_reg_0244 / Submission Queue Descriptor FIFO 1 Entry Number Configuration
    uint32_t sqDescFifo2EntryNumberCfgDsmSqpVcntFdes2;                      // 0x248 : dsm_reg_0248 / Submission Queue Descriptor FIFO 2 Entry Number Configuration
    uint32_t sqDescFifo3EntryNumberCfgDsmSqpVcntFdes3;                      // 0x24C : dsm_reg_024c / Submission Queue Descriptor FIFO 3 Entry Number Configuration
    uint32_t sqDescFifo4EntryNumberCfgDsmSqpVcntFdes4;                      // 0x250 : dsm_reg_0250 / Submission Queue Descriptor FIFO 4 Entry Number Configuration
    uint32_t sqDescFifo5EntryNumberCfgDsmSqpVcntFdes5;                      // 0x254 : dsm_reg_0254 / Submission Queue Descriptor FIFO 5 Entry Number Configuration
    uint32_t sqDescFifo6EntryNumberCfgDsmSqpVcntFdes6;                      // 0x258 : dsm_reg_0258 / Submission Queue Descriptor FIFO 6 Entry Number Configuration
    uint32_t sqDescFifo7EntryNumberCfgDsmSqpVcntFdes7;                      // 0x25C : dsm_reg_025c / Submission Queue Descriptor FIFO 7 Entry Number Configuration
    uint32_t sqDescFifo8EntryNumberCfgDsmSqpVcntFdes8;                      // 0x260 : dsm_reg_0260 / Submission Queue Descriptor FIFO 8 Entry Number Configuration
    uint32_t sqDescFifo9EntryNumberCfgDsmSqpVcntFdes9;                      // 0x264 : dsm_reg_0264 / Submission Queue Descriptor FIFO 9 Entry Number Configuration
    uint32_t sqDescFifo10EntryNumberCfgDsmSqpVcntFdes10;                    // 0x268 : dsm_reg_0268 / Submission Queue Descriptor FIFO 10 Entry Number Configuration
    uint32_t sqDescFifo11EntryNumberCfgDsmSqpVcntFdes11;                    // 0x26C : dsm_reg_026c / Submission Queue Descriptor FIFO 11 Entry Number Configuration
    uint8_t rsvd270[144];                                                   // 0x270 : rsvd_270 / rsvd_270
    uint32_t sqAuxFifo0BaseAddressLowDsmSqpBaddrAuxd0;                      // 0x300 : dsm_reg_0300 / Submission Queue Auxiliary FIFO 0 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo0BaseAddressHigh;                  // 0x304 : dsm_reg_0304 / Submission Queue Auxiliary FIFO 0 Base Address High
    uint32_t sqAuxFifo1BaseAddressLowDsmSqpBaddrAuxd1;                      // 0x308 : dsm_reg_0308 / Submission Queue Auxiliary FIFO 1 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo1BaseAddressHigh;                  // 0x30C : dsm_reg_030c / Submission Queue Auxiliary FIFO 1 Base Address High
    uint32_t sqAuxFifo2BaseAddressLowDsmSqpBaddrAuxd2;                      // 0x310 : dsm_reg_0310 / Submission Queue Auxiliary FIFO 2 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo2BaseAddressHigh;                  // 0x314 : dsm_reg_0314 / Submission Queue Auxiliary FIFO 2 Base Address High
    uint32_t sqAuxFifo3BaseAddressLowDsmSqpBaddrAuxd3;                      // 0x318 : dsm_reg_0318 / Submission Queue Auxiliary FIFO 3 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo3BaseAddressHigh;                  // 0x31C : dsm_reg_031c / Submission Queue Auxiliary FIFO 3 Base Address High
    uint32_t sqAuxFifo4BaseAddressLowDsmSqpBaddrAuxd4;                      // 0x320 : dsm_reg_0320 / Submission Queue Auxiliary FIFO 4 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo4BaseAddressHigh;                  // 0x324 : dsm_reg_0324 / Submission Queue Auxiliary FIFO 4 Base Address High
    uint32_t sqAuxFifo5BaseAddressLowDsmSqpBaddrAuxd5;                      // 0x328 : dsm_reg_0328 / Submission Queue Auxiliary FIFO 5 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo5BaseAddressHigh;                  // 0x32C : dsm_reg_032c / Submission Queue Auxiliary FIFO 5 Base Address High
    uint32_t sqAuxFifo6BaseAddressLowDsmSqpBaddrAuxd6;                      // 0x330 : dsm_reg_0330 / Submission Queue Auxiliary FIFO 6 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo6BaseAddressHigh;                  // 0x334 : dsm_reg_0334 / Submission Queue Auxiliary FIFO 6 Base Address High
    uint32_t sqAuxFifo7BaseAddressLowDsmSqpBaddrAuxd7;                      // 0x338 : dsm_reg_0338 / Submission Queue Auxiliary FIFO 7 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo7BaseAddressHigh;                  // 0x33C : dsm_reg_033c / Submission Queue Auxiliary FIFO 7 Base Address High
    uint32_t sqAuxFifo8BaseAddressLowDsmSqpBaddrAuxd8;                      // 0x340 : dsm_reg_0340 / Submission Queue Auxiliary FIFO 8 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo8BaseAddressHigh;                  // 0x344 : dsm_reg_0344 / Submission Queue Auxiliary FIFO 8 Base Address High
    uint32_t sqAuxFifo9BaseAddressLowDsmSqpBaddrAuxd9;                      // 0x348 : dsm_reg_0348 / Submission Queue Auxiliary FIFO 9 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo9BaseAddressHigh;                  // 0x34C : dsm_reg_034c / Submission Queue Auxiliary FIFO 9 Base Address High
    uint32_t sqAuxFifo10BaseAddressLowDsmSqpBaddrAuxd10;                    // 0x350 : dsm_reg_0350 / Submission Queue Auxiliary FIFO 10 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo10BaseAddressHigh;                 // 0x354 : dsm_reg_0354 / Submission Queue Auxiliary FIFO 10 Base Address High
    uint32_t sqAuxFifo11BaseAddressLowDsmSqpBaddrAuxd11;                    // 0x358 : dsm_reg_0358 / Submission Queue Auxiliary FIFO 11 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifo11BaseAddressHigh;                 // 0x35C : dsm_reg_035c / Submission Queue Auxiliary FIFO 11 Base Address High
    uint32_t sqAuxFifo0QueueSizeLowDsmSqpSizeAuxd0;                         // 0x360 : dsm_reg_0360 / Submission Queue Auxiliary FIFO 0 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo0QueueSizeHigh;                      // 0x364 : dsm_reg_0364 / Submission Queue Auxiliary FIFO 0 Queue Size High
    uint32_t sqAuxFifo1QueueSizeLowDsmSqpSizeAuxd1;                         // 0x368 : dsm_reg_0368 / Submission Queue Auxiliary FIFO 1 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo1QueueSizeHigh;                      // 0x36C : dsm_reg_036c / Submission Queue Auxiliary FIFO 1 Queue Size High
    uint32_t sqAuxFifo2QueueSizeLowDsmSqpSizeAuxd2;                         // 0x370 : dsm_reg_0370 / Submission Queue Auxiliary FIFO 2 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo2QueueSizeHigh;                      // 0x374 : dsm_reg_0374 / Submission Queue Auxiliary FIFO 2 Queue Size High
    uint32_t sqAuxFifo3QueueSizeLowDsmSqpSizeAuxd3;                         // 0x378 : dsm_reg_0378 / Submission Queue Auxiliary FIFO 3 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo3QueueSizeHigh;                      // 0x37C : dsm_reg_037c / Submission Queue Auxiliary FIFO 3 Queue Size High
    uint32_t sqAuxFifo4QueueSizeLowDsmSqpSizeAuxd4;                         // 0x380 : dsm_reg_0380 / Submission Queue Auxiliary FIFO 4 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo4QueueSizeHigh;                      // 0x384 : dsm_reg_0384 / Submission Queue Auxiliary FIFO 4 Queue Size High
    uint32_t sqAuxFifo5QueueSizeLowDsmSqpSizeAuxd5;                         // 0x388 : dsm_reg_0388 / Submission Queue Auxiliary FIFO 5 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo5QueueSizeHigh;                      // 0x38C : dsm_reg_038c / Submission Queue Auxiliary FIFO 5 Queue Size High
    uint32_t sqAuxFifo6QueueSizeLowDsmSqpSizeAuxd6;                         // 0x390 : dsm_reg_0390 / Submission Queue Auxiliary FIFO 6 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo6QueueSizeHigh;                      // 0x394 : dsm_reg_0394 / Submission Queue Auxiliary FIFO 6 Queue Size High
    uint32_t sqAuxFifo7QueueSizeLowDsmSqpSizeAuxd7;                         // 0x398 : dsm_reg_0398 / Submission Queue Auxiliary FIFO 7 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo7QueueSizeHigh;                      // 0x39C : dsm_reg_039c / Submission Queue Auxiliary FIFO 7 Queue Size High
    uint32_t sqAuxFifo8QueueSizeLowDsmSqpSizeAuxd8;                         // 0x3A0 : dsm_reg_03a0 / Submission Queue Auxiliary FIFO 8 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo8QueueSizeHigh;                      // 0x3A4 : dsm_reg_03a4 / Submission Queue Auxiliary FIFO 8 Queue Size High
    uint32_t sqAuxFifo9QueueSizeLowDsmSqpSizeAuxd9;                         // 0x3A8 : dsm_reg_03a8 / Submission Queue Auxiliary FIFO 9 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo9QueueSizeHigh;                      // 0x3AC : dsm_reg_03ac / Submission Queue Auxiliary FIFO 9 Queue Size High
    uint32_t sqAuxFifo10QueueSizeLowDsmSqpSizeAuxd10;                       // 0x3B0 : dsm_reg_03b0 / Submission Queue Auxiliary FIFO 10 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo10QueueSizeHigh;                     // 0x3B4 : dsm_reg_03b4 / Submission Queue Auxiliary FIFO 10 Queue Size High
    uint32_t sqAuxFifo11QueueSizeLowDsmSqpSizeAuxd11;                       // 0x3B8 : dsm_reg_03b8 / Submission Queue Auxiliary FIFO 11 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifo11QueueSizeHigh;                     // 0x3BC : dsm_reg_03bc / Submission Queue Auxiliary FIFO 11 Queue Size High
    uint32_t sqAuxFifo0WritePointerDsmSqpWptrAuxd0;                         // 0x3C0 : dsm_reg_03c0 / Submission Queue Auxiliary FIFO 0 Write Pointer
    uint32_t sqAuxFifo0ReadPointerDsmSqpRptrAuxd0;                          // 0x3C4 : dsm_reg_03c4 / Submission Queue Auxiliary FIFO 0 Read Pointer
    uint32_t sqAuxFifo1WritePointerDsmSqpWptrAuxd1;                         // 0x3C8 : dsm_reg_03c8 / Submission Queue Auxiliary FIFO 1 Write Pointer
    uint32_t sqAuxFifo1ReadPointerDsmSqpRptrAuxd1;                          // 0x3CC : dsm_reg_03cc / Submission Queue Auxiliary FIFO 1 Read Pointer
    uint32_t sqAuxFifo2WritePointerDsmSqpWptrAuxd2;                         // 0x3D0 : dsm_reg_03d0 / Submission Queue Auxiliary FIFO 2 Write Pointer
    uint32_t sqAuxFifo2ReadPointerDsmSqpRptrAuxd2;                          // 0x3D4 : dsm_reg_03d4 / Submission Queue Auxiliary FIFO 2 Read Pointer
    uint32_t sqAuxFifo3WritePointerDsmSqpWptrAuxd3;                         // 0x3D8 : dsm_reg_03d8 / Submission Queue Auxiliary FIFO 3 Write Pointer
    uint32_t sqAuxFifo3ReadPointerDsmSqpRptrAuxd3;                          // 0x3DC : dsm_reg_03dc / Submission Queue Auxiliary FIFO 3 Read Pointer
    uint32_t sqAuxFifo4WritePointerDsmSqpWptrAuxd4;                         // 0x3E0 : dsm_reg_03e0 / Submission Queue Auxiliary FIFO 4 Write Pointer
    uint32_t sqAuxFifo4ReadPointerDsmSqpRptrAuxd4;                          // 0x3E4 : dsm_reg_03e4 / Submission Queue Auxiliary FIFO 4 Read Pointer
    uint32_t sqAuxFifo5WritePointerDsmSqpWptrAuxd5;                         // 0x3E8 : dsm_reg_03e8 / Submission Queue Auxiliary FIFO 5 Write Pointer
    uint32_t sqAuxFifo5ReadPointerDsmSqpRptrAuxd5;                          // 0x3EC : dsm_reg_03ec / Submission Queue Auxiliary FIFO 5 Read Pointer
    uint32_t sqAuxFifo6WritePointerDsmSqpWptrAuxd6;                         // 0x3F0 : dsm_reg_03f0 / Submission Queue Auxiliary FIFO 6 Write Pointer
    uint32_t sqAuxFifo6ReadPointerDsmSqpRptrAuxd6;                          // 0x3F4 : dsm_reg_03f4 / Submission Queue Auxiliary FIFO 6 Read Pointer
    uint32_t sqAuxFifo7WritePointerDsmSqpWptrAuxd7;                         // 0x3F8 : dsm_reg_03f8 / Submission Queue Auxiliary FIFO 7 Write Pointer
    uint32_t sqAuxFifo7ReadPointerDsmSqpRptrAuxd7;                          // 0x3FC : dsm_reg_03fc / Submission Queue Auxiliary FIFO 7 Read Pointer
    uint32_t sqAuxFifo8WritePointerDsmSqpWptrAuxd8;                         // 0x400 : dsm_reg_0400 / Submission Queue Auxiliary FIFO 8 Write Pointer
    uint32_t sqAuxFifo8ReadPointerDsmSqpRptrAuxd8;                          // 0x404 : dsm_reg_0404 / Submission Queue Auxiliary FIFO 8 Read Pointer
    uint32_t sqAuxFifo9WritePointerDsmSqpWptrAuxd9;                         // 0x408 : dsm_reg_0408 / Submission Queue Auxiliary FIFO 9 Write Pointer
    uint32_t sqAuxFifo9ReadPointerDsmSqpRptrAuxd9;                          // 0x40C : dsm_reg_040c / Submission Queue Auxiliary FIFO 9 Read Pointer
    uint32_t sqAuxFifo10WritePointerDsmSqpWptrAuxd10;                       // 0x410 : dsm_reg_0410 / Submission Queue Auxiliary FIFO 10 Write Pointer
    uint32_t sqAuxFifo10ReadPointerDsmSqpRptrAuxd10;                        // 0x414 : dsm_reg_0414 / Submission Queue Auxiliary FIFO 10 Read Pointer
    uint32_t sqAuxFifo11WritePointerDsmSqpWptrAuxd11;                       // 0x418 : dsm_reg_0418 / Submission Queue Auxiliary FIFO 11 Write Pointer
    uint32_t sqAuxFifo11ReadPointerDsmSqpRptrAuxd11;                        // 0x41C : dsm_reg_041c / Submission Queue Auxiliary FIFO 11 Read Pointer
    uint32_t sqAuxDataMask1DsmSqpCmpMaskAuxd1;                              // 0x420 : dsm_reg_0420 / Submission Queue Auxiliary Data Mask 1
    uint32_t sqAuxDataMask2DsmSqpCmpMaskAuxd2;                              // 0x424 : dsm_reg_0424 / Submission Queue Auxiliary Data Mask 2
    uint32_t sqAuxDataMask3DsmSqpCmpMaskAuxd3;                              // 0x428 : dsm_reg_0428 / Submission Queue Auxiliary Data Mask 3
    uint8_t rsvd42c[116];                                                   // 0x42C : rsvd_42c / rsvd_42c
    uint32_t sqHlbaCompareFifo0BaseAddressLowDsmSqpBaddrLbad0;              // 0x4A0 : dsm_reg_04a0 / Submission Queue HLBA Compare FIFO 0 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo0BaseAddressHigh;  // 0x4A4 : dsm_reg_04a4 / Submission Queue HLBA Compare FIFO 0 Base Address High
    uint32_t sqHlbaCompareFifo1BaseAddressLowDsmSqpBaddrLbad1;              // 0x4A8 : dsm_reg_04a8 / Submission Queue HLBA Compare FIFO 1 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo1BaseAddressHigh;  // 0x4AC : dsm_reg_04ac / Submission Queue HLBA Compare FIFO 1 Base Address High
    uint32_t sqHlbaCompareFifo2BaseAddressLowDsmSqpBaddrLbad2;              // 0x4B0 : dsm_reg_04b0 / Submission Queue HLBA Compare FIFO 2 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo2BaseAddressHigh;  // 0x4B4 : dsm_reg_04b4 / Submission Queue HLBA Compare FIFO 2 Base Address High
    uint32_t sqHlbaCompareFifo3BaseAddressLowDsmSqpBaddrLbad3;              // 0x4B8 : dsm_reg_04b8 / Submission Queue HLBA Compare FIFO 3 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo3BaseAddressHigh;  // 0x4BC : dsm_reg_04bc / Submission Queue HLBA Compare FIFO 3 Base Address High
    uint32_t sqHlbaCompareFifo4BaseAddressLowDsmSqpBaddrLbad4;              // 0x4C0 : dsm_reg_04c0 / Submission Queue HLBA Compare FIFO 4 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo4BaseAddressHigh;  // 0x4C4 : dsm_reg_04c4 / Submission Queue HLBA Compare FIFO 4 Base Address High
    uint32_t sqHlbaCompareFifo5BaseAddressLowDsmSqpBaddrLbad5;              // 0x4C8 : dsm_reg_04c8 / Submission Queue HLBA Compare FIFO 5 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo5BaseAddressHigh;  // 0x4CC : dsm_reg_04cc / Submission Queue HLBA Compare FIFO 5 Base Address High
    uint32_t sqHlbaCompareFifo6BaseAddressLowDsmSqpBaddrLbad6;              // 0x4D0 : dsm_reg_04d0 / Submission Queue HLBA Compare FIFO 6 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo6BaseAddressHigh;  // 0x4D4 : dsm_reg_04d4 / Submission Queue HLBA Compare FIFO 6 Base Address High
    uint32_t sqHlbaCompareFifo7BaseAddressLowDsmSqpBaddrLbad7;              // 0x4D8 : dsm_reg_04d8 / Submission Queue HLBA Compare FIFO 7 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo7BaseAddressHigh;  // 0x4DC : dsm_reg_04dc / Submission Queue HLBA Compare FIFO 7 Base Address High
    uint32_t sqHlbaCompareFifo8BaseAddressLowDsmSqpBaddrLbad8;              // 0x4E0 : dsm_reg_04e0 / Submission Queue HLBA Compare FIFO 8 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo8BaseAddressHigh;  // 0x4E4 : dsm_reg_04e4 / Submission Queue HLBA Compare FIFO 8 Base Address High
    uint32_t sqHlbaCompareFifo9BaseAddressLowDsmSqpBaddrLbad9;              // 0x4E8 : dsm_reg_04e8 / Submission Queue HLBA Compare FIFO 9 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo9BaseAddressHigh;  // 0x4EC : dsm_reg_04ec / Submission Queue HLBA Compare FIFO 9 Base Address High
    uint32_t sqHlbaCompareFifo10BaseAddressLowDsmSqpBaddrLbad10;            // 0x4F0 : dsm_reg_04f0 / Submission Queue HLBA Compare FIFO 10 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo10BaseAddressHigh; // 0x4F4 : dsm_reg_04f4 / Submission Queue HLBA Compare FIFO 10 Base Address High
    uint32_t sqHlbaCompareFifo11BaseAddressLowDsmSqpBaddrLbad11;            // 0x4F8 : dsm_reg_04f8 / Submission Queue HLBA Compare FIFO 11 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifo11BaseAddressHigh; // 0x4FC : dsm_reg_04fc / Submission Queue HLBA Compare FIFO 11 Base Address High
    uint32_t sqHlbaCompareFifo0QueueSizeLowDsmSqpSizeLbad0;                 // 0x500 : dsm_reg_0500 / Submission Queue HLBA Compare FIFO 0 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo0QueueSizeHigh;      // 0x504 : dsm_reg_0504 / Submission Queue HLBA Compare FIFO 0 Queue Size High
    uint32_t sqHlbaCompareFifo1QueueSizeLowDsmSqpSizeLbad1;                 // 0x508 : dsm_reg_0508 / Submission Queue HLBA Compare FIFO 1 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo1QueueSizeHigh;      // 0x50C : dsm_reg_050c / Submission Queue HLBA Compare FIFO 1 Queue Size High
    uint32_t sqHlbaCompareFifo2QueueSizeLowDsmSqpSizeLbad2;                 // 0x510 : dsm_reg_0510 / Submission Queue HLBA Compare FIFO 2 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo2QueueSizeHigh;      // 0x514 : dsm_reg_0514 / Submission Queue HLBA Compare FIFO 2 Queue Size High
    uint32_t sqHlbaCompareFifo3QueueSizeLowDsmSqpSizeLbad3;                 // 0x518 : dsm_reg_0518 / Submission Queue HLBA Compare FIFO 3 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo3QueueSizeHigh;      // 0x51C : dsm_reg_051c / Submission Queue HLBA Compare FIFO 3 Queue Size High
    uint32_t sqHlbaCompareFifo4QueueSizeLowDsmSqpSizeLbad4;                 // 0x520 : dsm_reg_0520 / Submission Queue HLBA Compare FIFO 4 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo4QueueSizeHigh;      // 0x524 : dsm_reg_0524 / Submission Queue HLBA Compare FIFO 4 Queue Size High
    uint32_t sqHlbaCompareFifo5QueueSizeLowDsmSqpSizeLbad5;                 // 0x528 : dsm_reg_0528 / Submission Queue HLBA Compare FIFO 5 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo5QueueSizeHigh;      // 0x52C : dsm_reg_052c / Submission Queue HLBA Compare FIFO 5 Queue Size High
    uint32_t sqHlbaCompareFifo6QueueSizeLowDsmSqpSizeLbad6;                 // 0x530 : dsm_reg_0530 / Submission Queue HLBA Compare FIFO 6 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo6QueueSizeHigh;      // 0x534 : dsm_reg_0534 / Submission Queue HLBA Compare FIFO 6 Queue Size High
    uint32_t sqHlbaCompareFifo7QueueSizeLowDsmSqpSizeLbad7;                 // 0x538 : dsm_reg_0538 / Submission Queue HLBA Compare FIFO 7 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo7QueueSizeHigh;      // 0x53C : dsm_reg_053c / Submission Queue HLBA Compare FIFO 7 Queue Size High
    uint32_t sqHlbaCompareFifo8QueueSizeLowDsmSqpSizeLbad8;                 // 0x540 : dsm_reg_0540 / Submission Queue HLBA Compare FIFO 8 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo8QueueSizeHigh;      // 0x544 : dsm_reg_0544 / Submission Queue HLBA Compare FIFO 8 Queue Size High
    uint32_t sqHlbaCompareFifo9QueueSizeLowDsmSqpSizeLbad9;                 // 0x548 : dsm_reg_0548 / Submission Queue HLBA Compare FIFO 9 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo9QueueSizeHigh;      // 0x54C : dsm_reg_054c / Submission Queue HLBA Compare FIFO 9 Queue Size High
    uint32_t sqHlbaCompareFifo10QueueSizeLowDsmSqpSizeLbad10;               // 0x550 : dsm_reg_0550 / Submission Queue HLBA Compare FIFO 10 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo10QueueSizeHigh;     // 0x554 : dsm_reg_0554 / Submission Queue HLBA Compare FIFO 10 Queue Size High
    uint32_t sqHlbaCompareFifo11QueueSizeLowDsmSqpSizeLbad11;               // 0x558 : dsm_reg_0558 / Submission Queue HLBA Compare FIFO 11 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifo11QueueSizeHigh;     // 0x55C : dsm_reg_055c / Submission Queue HLBA Compare FIFO 11 Queue Size High
    uint32_t sqHlbaCompareFifo0WritePointerDsmSqpWptrLbad0;                 // 0x560 : dsm_reg_0560 / Submission Queue HLBA Compare FIFO 0 Write Pointer
    uint32_t sqHlbaCompareFifo0ReadPointerDsmSqpRptrLbad0;                  // 0x564 : dsm_reg_0564 / Submission Queue HLBA Compare FIFO 0 Read Pointer
    uint32_t sqHlbaCompareFifo1WritePointerDsmSqpWptrLbad1;                 // 0x568 : dsm_reg_0568 / Submission Queue HLBA Compare FIFO 1 Write Pointer
    uint32_t sqHlbaCompareFifo1ReadPointerDsmSqpRptrLbad1;                  // 0x56C : dsm_reg_056c / Submission Queue HLBA Compare FIFO 1 Read Pointer
    uint32_t sqHlbaCompareFifo2WritePointerDsmSqpWptrLbad2;                 // 0x570 : dsm_reg_0570 / Submission Queue HLBA Compare FIFO 2 Write Pointer
    uint32_t sqHlbaCompareFifo2ReadPointerDsmSqpRptrLbad2;                  // 0x574 : dsm_reg_0574 / Submission Queue HLBA Compare FIFO 2 Read Pointer
    uint32_t sqHlbaCompareFifo3WritePointerDsmSqpWptrLbad3;                 // 0x578 : dsm_reg_0578 / Submission Queue HLBA Compare FIFO 3 Write Pointer
    uint32_t sqHlbaCompareFifo3ReadPointerDsmSqpRptrLbad3;                  // 0x57C : dsm_reg_057c / Submission Queue HLBA Compare FIFO 3 Read Pointer
    uint32_t sqHlbaCompareFifo4WritePointerDsmSqpWptrLbad4;                 // 0x580 : dsm_reg_0580 / Submission Queue HLBA Compare FIFO 4 Write Pointer
    uint32_t sqHlbaCompareFifo4ReadPointerDsmSqpRptrLbad4;                  // 0x584 : dsm_reg_0584 / Submission Queue HLBA Compare FIFO 4 Read Pointer
    uint32_t sqHlbaCompareFifo5WritePointerDsmSqpWptrLbad5;                 // 0x588 : dsm_reg_0588 / Submission Queue HLBA Compare FIFO 5 Write Pointer
    uint32_t sqHlbaCompareFifo5ReadPointerDsmSqpRptrLbad5;                  // 0x58C : dsm_reg_058c / Submission Queue HLBA Compare FIFO 5 Read Pointer
    uint32_t sqHlbaCompareFifo6WritePointerDsmSqpWptrLbad6;                 // 0x590 : dsm_reg_0590 / Submission Queue HLBA Compare FIFO 6 Write Pointer
    uint32_t sqHlbaCompareFifo6ReadPointerDsmSqpRptrLbad6;                  // 0x594 : dsm_reg_0594 / Submission Queue HLBA Compare FIFO 6 Read Pointer
    uint32_t sqHlbaCompareFifo7WritePointerDsmSqpWptrLbad7;                 // 0x598 : dsm_reg_0598 / Submission Queue HLBA Compare FIFO 7 Write Pointer
    uint32_t sqHlbaCompareFifo7ReadPointerDsmSqpRptrLbad7;                  // 0x59C : dsm_reg_059c / Submission Queue HLBA Compare FIFO 7 Read Pointer
    uint32_t sqHlbaCompareFifo8WritePointerDsmSqpWptrLbad8;                 // 0x5A0 : dsm_reg_05a0 / Submission Queue HLBA Compare FIFO 8 Write Pointer
    uint32_t sqHlbaCompareFifo8ReadPointerDsmSqpRptrLbad8;                  // 0x5A4 : dsm_reg_05a4 / Submission Queue HLBA Compare FIFO 8 Read Pointer
    uint32_t sqHlbaCompareFifo9WritePointerDsmSqpWptrLbad9;                 // 0x5A8 : dsm_reg_05a8 / Submission Queue HLBA Compare FIFO 9 Write Pointer
    uint32_t sqHlbaCompareFifo9ReadPointerDsmSqpRptrLbad9;                  // 0x5AC : dsm_reg_05ac / Submission Queue HLBA Compare FIFO 9 Read Pointer
    uint32_t sqHlbaCompareFifo10WritePointerDsmSqpWptrLbad10;               // 0x5B0 : dsm_reg_05b0 / Submission Queue HLBA Compare FIFO 10 Write Pointer
    uint32_t sqHlbaCompareFifo10ReadPointerDsmSqpRptrLbad10;                // 0x5B4 : dsm_reg_05b4 / Submission Queue HLBA Compare FIFO 10 Read Pointer
    uint32_t sqHlbaCompareFifo11WritePointerDsmSqpWptrLbad11;               // 0x5B8 : dsm_reg_05b8 / Submission Queue HLBA Compare FIFO 11 Write Pointer
    uint32_t sqHlbaCompareFifo11ReadPointerDsmSqpRptrLbad11;                // 0x5BC : dsm_reg_05bc / Submission Queue HLBA Compare FIFO 11 Read Pointer
    uint8_t rsvd5c0[96];                                                    // 0x5C0 : rsvd_5c0 / rsvd_5c0
    uint32_t sqEcCfgFifo0BaseAddressLowDsmSqpBaddrEcfg0;                    // 0x620 : dsm_reg_0620 / Submission Queue EC Configure FIFO 0 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo0BaseAddressHigh;              // 0x624 : dsm_reg_0624 / Submission Queue EC Configure FIFO 0 Base Address High
    uint32_t sqEcCfgFifo1BaseAddressLowDsmSqpBaddrEcfg1;                    // 0x628 : dsm_reg_0628 / Submission Queue EC Configure FIFO 1 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo1BaseAddressHigh;              // 0x62C : dsm_reg_062c / Submission Queue EC Configure FIFO 1 Base Address High
    uint32_t sqEcCfgFifo2BaseAddressLowDsmSqpBaddrEcfg2;                    // 0x630 : dsm_reg_0630 / Submission Queue EC Configure FIFO 2 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo2BaseAddressHigh;              // 0x634 : dsm_reg_0634 / Submission Queue EC Configure FIFO 2 Base Address High
    uint32_t sqEcCfgFifo3BaseAddressLowDsmSqpBaddrEcfg3;                    // 0x638 : dsm_reg_0638 / Submission Queue EC Configure FIFO 3 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo3BaseAddressHigh;              // 0x63C : dsm_reg_063c / Submission Queue EC Configure FIFO 3 Base Address High
    uint32_t sqEcCfgFifo4BaseAddressLowDsmSqpBaddrEcfg4;                    // 0x640 : dsm_reg_0640 / Submission Queue EC Configure FIFO 4 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo4BaseAddressHigh;              // 0x644 : dsm_reg_0644 / Submission Queue EC Configure FIFO 4 Base Address High
    uint32_t sqEcCfgFifo5BaseAddressLowDsmSqpBaddrEcfg5;                    // 0x648 : dsm_reg_0648 / Submission Queue EC Configure FIFO 5 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo5BaseAddressHigh;              // 0x64C : dsm_reg_064c / Submission Queue EC Configure FIFO 5 Base Address High
    uint32_t sqEcCfgFifo6BaseAddressLowDsmSqpBaddrEcfg6;                    // 0x650 : dsm_reg_0650 / Submission Queue EC Configure FIFO 6 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo6BaseAddressHigh;              // 0x654 : dsm_reg_0654 / Submission Queue EC Configure FIFO 6 Base Address High
    uint32_t sqEcCfgFifo7BaseAddressLowDsmSqpBaddrEcfg7;                    // 0x658 : dsm_reg_0658 / Submission Queue EC Configure FIFO 7 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo7BaseAddressHigh;              // 0x65C : dsm_reg_065c / Submission Queue EC Configure FIFO 7 Base Address High
    uint32_t sqEcCfgFifo8BaseAddressLowDsmSqpBaddrEcfg8;                    // 0x660 : dsm_reg_0660 / Submission Queue EC Configure FIFO 8 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo8BaseAddressHigh;              // 0x664 : dsm_reg_0664 / Submission Queue EC Configure FIFO 8 Base Address High
    uint32_t sqEcCfgFifo9BaseAddressLowDsmSqpBaddrEcfg9;                    // 0x668 : dsm_reg_0668 / Submission Queue EC Configure FIFO 9 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo9BaseAddressHigh;              // 0x66C : dsm_reg_066c / Submission Queue EC Configure FIFO 9 Base Address High
    uint32_t sqEcCfgFifo10BaseAddressLowDsmSqpBaddrEcfg10;                  // 0x670 : dsm_reg_0670 / Submission Queue EC Configure FIFO 10 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo10BaseAddressHigh;             // 0x674 : dsm_reg_0674 / Submission Queue EC Configure FIFO 10 Base Address High
    uint32_t sqEcCfgFifo11BaseAddressLowDsmSqpBaddrEcfg11;                  // 0x678 : dsm_reg_0678 / Submission Queue EC Configure FIFO 11 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcCfgFifo11BaseAddressHigh;             // 0x67C : dsm_reg_067c / Submission Queue EC Configure FIFO 11 Base Address High
    uint32_t sqEcCfgFifo0QueueSizeLowDsmSqpSizeEcfg0;                       // 0x680 : dsm_reg_0680 / Submission Queue EC Configure FIFO 0 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo0QueueSizeHigh;                  // 0x684 : dsm_reg_0684 / Submission Queue EC Configure FIFO 0 Queue Size High
    uint32_t sqEcCfgFifo1QueueSizeLowDsmSqpSizeEcfg1;                       // 0x688 : dsm_reg_0688 / Submission Queue EC Configure FIFO 1 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo1QueueSizeHigh;                  // 0x68C : dsm_reg_068c / Submission Queue EC Configure FIFO 1 Queue Size High
    uint32_t sqEcCfgFifo2QueueSizeLowDsmSqpSizeEcfg2;                       // 0x690 : dsm_reg_0690 / Submission Queue EC Configure FIFO 2 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo2QueueSizeHigh;                  // 0x694 : dsm_reg_0694 / Submission Queue EC Configure FIFO 2 Queue Size High
    uint32_t sqEcCfgFifo3QueueSizeLowDsmSqpSizeEcfg3;                       // 0x698 : dsm_reg_0698 / Submission Queue EC Configure FIFO 3 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo3QueueSizeHigh;                  // 0x69C : dsm_reg_069c / Submission Queue EC Configure FIFO 3 Queue Size High
    uint32_t sqEcCfgFifo4QueueSizeLowDsmSqpSizeEcfg4;                       // 0x6A0 : dsm_reg_06a0 / Submission Queue EC Configure FIFO 4 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo4QueueSizeHigh;                  // 0x6A4 : dsm_reg_06a4 / Submission Queue EC Configure FIFO 4 Queue Size High
    uint32_t sqEcCfgFifo5QueueSizeLowDsmSqpSizeEcfg5;                       // 0x6A8 : dsm_reg_06a8 / Submission Queue EC Configure FIFO 5 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo5QueueSizeHigh;                  // 0x6AC : dsm_reg_06ac / Submission Queue EC Configure FIFO 5 Queue Size High
    uint32_t sqEcCfgFifo6QueueSizeLowDsmSqpSizeEcfg6;                       // 0x6B0 : dsm_reg_06b0 / Submission Queue EC Configure FIFO 6 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo6QueueSizeHigh;                  // 0x6B4 : dsm_reg_06b4 / Submission Queue EC Configure FIFO 6 Queue Size High
    uint32_t sqEcCfgFifo7QueueSizeLowDsmSqpSizeEcfg7;                       // 0x6B8 : dsm_reg_06b8 / Submission Queue EC Configure FIFO 7 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo7QueueSizeHigh;                  // 0x6BC : dsm_reg_06bc / Submission Queue EC Configure FIFO 7 Queue Size High
    uint32_t sqEcCfgFifo8QueueSizeLowDsmSqpSizeEcfg8;                       // 0x6C0 : dsm_reg_06c0 / Submission Queue EC Configure FIFO 8 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo8QueueSizeHigh;                  // 0x6C4 : dsm_reg_06c4 / Submission Queue EC Configure FIFO 8 Queue Size High
    uint32_t sqEcCfgFifo9QueueSizeLowDsmSqpSizeEcfg9;                       // 0x6C8 : dsm_reg_06c8 / Submission Queue EC Configure FIFO 9 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo9QueueSizeHigh;                  // 0x6CC : dsm_reg_06cc / Submission Queue EC Configure FIFO 9 Queue Size High
    uint32_t sqEcCfgFifo10QueueSizeLowDsmSqpSizeEcfg10;                     // 0x6D0 : dsm_reg_06d0 / Submission Queue EC Configure FIFO 10 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo10QueueSizeHigh;                 // 0x6D4 : dsm_reg_06d4 / Submission Queue EC Configure FIFO 10 Queue Size High
    uint32_t sqEcCfgFifo11QueueSizeLowDsmSqpSizeEcfg11;                     // 0x6D8 : dsm_reg_06d8 / Submission Queue EC Configure FIFO 11 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcCfgFifo11QueueSizeHigh;                 // 0x6DC : dsm_reg_06dc / Submission Queue EC Configure FIFO 11 Queue Size High
    uint32_t sqEcCfgFifo0WritePointerDsmSqpWptrEcfg0;                       // 0x6E0 : dsm_reg_06e0 / Submission Queue EC Configure FIFO 0 Write Pointer
    uint32_t sqEcCfgFifo0ReadPointerDsmSqpRptrEcfg0;                        // 0x6E4 : dsm_reg_06e4 / Submission Queue EC Configure FIFO 0 Read Pointer
    uint32_t sqEcCfgFifo1WritePointerDsmSqpWptrEcfg1;                       // 0x6E8 : dsm_reg_06e8 / Submission Queue EC Configure FIFO 1 Write Pointer
    uint32_t sqEcCfgFifo1ReadPointerDsmSqpRptrEcfg1;                        // 0x6EC : dsm_reg_06ec / Submission Queue EC Configure FIFO 1 Read Pointer
    uint32_t sqEcCfgFifo2WritePointerDsmSqpWptrEcfg2;                       // 0x6F0 : dsm_reg_06f0 / Submission Queue EC Configure FIFO 2 Write Pointer
    uint32_t sqEcCfgFifo2ReadPointerDsmSqpRptrEcfg2;                        // 0x6F4 : dsm_reg_06f4 / Submission Queue EC Configure FIFO 2 Read Pointer
    uint32_t sqEcCfgFifo3WritePointerDsmSqpWptrEcfg3;                       // 0x6F8 : dsm_reg_06f8 / Submission Queue EC Configure FIFO 3 Write Pointer
    uint32_t sqEcCfgFifo3ReadPointerDsmSqpRptrEcfg3;                        // 0x6FC : dsm_reg_06fc / Submission Queue EC Configure FIFO 3 Read Pointer
    uint32_t sqEcCfgFifo4WritePointerDsmSqpWptrEcfg4;                       // 0x700 : dsm_reg_0700 / Submission Queue EC Configure FIFO 4 Write Pointer
    uint32_t sqEcCfgFifo4ReadPointerDsmSqpRptrEcfg4;                        // 0x704 : dsm_reg_0704 / Submission Queue EC Configure FIFO 4 Read Pointer
    uint32_t sqEcCfgFifo5WritePointerDsmSqpWptrEcfg5;                       // 0x708 : dsm_reg_0708 / Submission Queue EC Configure FIFO 5 Write Pointer
    uint32_t sqEcCfgFifo5ReadPointerDsmSqpRptrEcfg5;                        // 0x70C : dsm_reg_070c / Submission Queue EC Configure FIFO 5 Read Pointer
    uint32_t sqEcCfgFifo6WritePointerDsmSqpWptrEcfg6;                       // 0x710 : dsm_reg_0710 / Submission Queue EC Configure FIFO 6 Write Pointer
    uint32_t sqEcCfgFifo6ReadPointerDsmSqpRptrEcfg6;                        // 0x714 : dsm_reg_0714 / Submission Queue EC Configure FIFO 6 Read Pointer
    uint32_t sqEcCfgFifo7WritePointerDsmSqpWptrEcfg7;                       // 0x718 : dsm_reg_0718 / Submission Queue EC Configure FIFO 7 Write Pointer
    uint32_t sqEcCfgFifo7ReadPointerDsmSqpRptrEcfg7;                        // 0x71C : dsm_reg_071c / Submission Queue EC Configure FIFO 7 Read Pointer
    uint32_t sqEcCfgFifo8WritePointerDsmSqpWptrEcfg8;                       // 0x720 : dsm_reg_0720 / Submission Queue EC Configure FIFO 8 Write Pointer
    uint32_t sqEcCfgFifo8ReadPointerDsmSqpRptrEcfg8;                        // 0x724 : dsm_reg_0724 / Submission Queue EC Configure FIFO 8 Read Pointer
    uint32_t sqEcCfgFifo9WritePointerDsmSqpWptrEcfg9;                       // 0x728 : dsm_reg_0728 / Submission Queue EC Configure FIFO 9 Write Pointer
    uint32_t sqEcCfgFifo9ReadPointerDsmSqpRptrEcfg9;                        // 0x72C : dsm_reg_072c / Submission Queue EC Configure FIFO 9 Read Pointer
    uint32_t sqEcCfgFifo10WritePointerDsmSqpWptrEcfg10;                     // 0x730 : dsm_reg_0730 / Submission Queue EC Configure FIFO 10 Write Pointer
    uint32_t sqEcCfgFifo10ReadPointerDsmSqpRptrEcfg10;                      // 0x734 : dsm_reg_0734 / Submission Queue EC Configure FIFO 10 Read Pointer
    uint32_t sqEcCfgFifo11WritePointerDsmSqpWptrEcfg11;                     // 0x738 : dsm_reg_0738 / Submission Queue EC Configure FIFO 11 Write Pointer
    uint32_t sqEcCfgFifo11ReadPointerDsmSqpRptrEcfg11;                      // 0x73C : dsm_reg_073c / Submission Queue EC Configure FIFO 11 Read Pointer
    uint8_t rsvd740[32];                                                    // 0x740 : rsvd_740 / rsvd_740
    SqPackThrForTriggeringDescFifoPointerPosting_t sqPackThrForTriggeringDescFifoPointerPosting;// 0x760 : dsm_reg_0760 / Submission Queue Pack  Threshold for triggering Descriptor FIFO pointer posting
    SqPackThrForTriggeringAuxliaryDataPointerPosting_t sqPackThrForTriggeringAuxliaryDataPointerPosting;// 0x764 : dsm_reg_0764 / Submission Queue Pack Threshold for triggering Auxliary Data pointer posting
    SqPackThrForTriggeringHlbaDataPointerPosting_t sqPackThrForTriggeringHlbaDataPointerPosting;// 0x768 : dsm_reg_0768 / Submission Queue Pack Threshold for triggering HLBA Data pointer posting
    SqPackThrForTriggeringEcCfgPointerPosting_t sqPackThrForTriggeringEcCfgPointerPosting;// 0x76C : dsm_reg_076C / Submission Queue Pack Threshold for triggering EC Configure pointer posting
    SqPackTickTimerSelectForTriggeringPointerPosting_t sqPackTickTimerSelectForTriggeringPointerPosting;// 0x770 : dsm_reg_0770 / Submission Queue Pack Tick Timer select for triggering pointer posting
    uint8_t rsvd774[124];                                                   // 0x774 : rsvd_774 / rsvd_774
    CqPackCfg1_t cqPackCfg1;                                                // 0x7F0 : dsm_reg_07f0 / Completion Queue Pack Configuration 1
    CqPackControl_t cqPackControl;                                          // 0x7F4 : dsm_reg_07f4 / Completion Queue Pack Control
    uint8_t rsvd7f8[8];                                                     // 0x7F8 : rsvd_7f8 / rsvd_7f8
    uint32_t cqTrackCompleteFifo0BaseAddressLowDsmCqpBaddrTrkc0;            // 0x800 : dsm_reg_0800 / Completion Queue Track Complete FIFO 0 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo0BaseAddressHigh;// 0x804 : dsm_reg_0804 / Completion Queue Track Complete FIFO 0 Base Address High
    uint32_t cqTrackCompleteFifo1BaseAddressLowDsmCqpBaddrTrkc1;            // 0x808 : dsm_reg_0808 / Completion Queue Track Complete FIFO 1 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo1BaseAddressHigh;// 0x80C : dsm_reg_080c / Completion Queue Track Complete FIFO 1 Base Address High
    uint32_t cqTrackCompleteFifo2BaseAddressLowDsmCqpBaddrTrkc2;            // 0x810 : dsm_reg_0810 / Completion Queue Track Complete FIFO 2 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo2BaseAddressHigh;// 0x814 : dsm_reg_0814 / Completion Queue Track Complete FIFO 2 Base Address High
    uint32_t cqTrackCompleteFifo3BaseAddressLowDsmCqpBaddrTrkc3;            // 0x818 : dsm_reg_0818 / Completion Queue Track Complete FIFO 3 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo3BaseAddressHigh;// 0x81C : dsm_reg_081c / Completion Queue Track Complete FIFO 3 Base Address High
    uint32_t cqTrackCompleteFifo4BaseAddressLowDsmCqpBaddrTrkc4;            // 0x820 : dsm_reg_0820 / Completion Queue Track Complete FIFO 4 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo4BaseAddressHigh;// 0x824 : dsm_reg_0824 / Completion Queue Track Complete FIFO 4 Base Address High
    uint32_t cqTrackCompleteFifo5BaseAddressLowDsmCqpBaddrTrkc5;            // 0x828 : dsm_reg_0828 / Completion Queue Track Complete FIFO 5 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo5BaseAddressHigh;// 0x82C : dsm_reg_082c / Completion Queue Track Complete FIFO 5 Base Address High
    uint32_t cqTrackCompleteFifo6BaseAddressLowDsmCqpBaddrTrkc6;            // 0x830 : dsm_reg_0830 / Completion Queue Track Complete FIFO 6 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo6BaseAddressHigh;// 0x834 : dsm_reg_0834 / Completion Queue Track Complete FIFO 6 Base Address High
    uint32_t cqTrackCompleteFifo7BaseAddressLowDsmCqpBaddrTrkc7;            // 0x838 : dsm_reg_0838 / Completion Queue Track Complete FIFO 7 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo7BaseAddressHigh;// 0x83C : dsm_reg_083c / Completion Queue Track Complete FIFO 7 Base Address High
    uint32_t cqTrackCompleteFifo8BaseAddressLowDsmCqpBaddrTrkc8;            // 0x840 : dsm_reg_0840 / Completion Queue Track Complete FIFO 8 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo8BaseAddressHigh;// 0x844 : dsm_reg_0844 / Completion Queue Track Complete FIFO 8 Base Address High
    uint32_t cqTrackCompleteFifo9BaseAddressLowDsmCqpBaddrTrkc9;            // 0x848 : dsm_reg_0848 / Completion Queue Track Complete FIFO 9 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo9BaseAddressHigh;// 0x84C : dsm_reg_084c / Completion Queue Track Complete FIFO 9 Base Address High
    uint32_t cqTrackCompleteFifo10BaseAddressLowDsmCqpBaddrTrkc10;          // 0x850 : dsm_reg_0850 / Completion Queue Track Complete FIFO 10 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo10BaseAddressHigh;// 0x854 : dsm_reg_0854 / Completion Queue Track Complete FIFO 10 Base Address High
    uint32_t cqTrackCompleteFifo11BaseAddressLowDsmCqpBaddrTrkc11;          // 0x858 : dsm_reg_0858 / Completion Queue Track Complete FIFO 11 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrackCompleteFifo11BaseAddressHigh;// 0x85C : dsm_reg_085c / Completion Queue Track Complete FIFO 11 Base Address High
    uint32_t cqTrackCompleteFifo0QueueSizeLowDsmCqpSizeTrkc0;               // 0x860 : dsm_reg_0860 / Completion Queue Track Complete FIFO 0 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo0QueueSizeHigh;  // 0x864 : dsm_reg_0864 / Completion Queue Track Complete FIFO 0 Queue Size High
    uint32_t cqTrackCompleteFifo1QueueSizeLowDsmCqpSizeTrkc1;               // 0x868 : dsm_reg_0868 / Completion Queue Track Complete FIFO 1 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo1QueueSizeHigh;  // 0x86C : dsm_reg_086c / Completion Queue Track Complete FIFO 1 Queue Size High
    uint32_t cqTrackCompleteFifo2QueueSizeLowDsmCqpSizeTrkc2;               // 0x870 : dsm_reg_0870 / Completion Queue Track Complete FIFO 2 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo2QueueSizeHigh;  // 0x874 : dsm_reg_0874 / Completion Queue Track Complete FIFO 2 Queue Size High
    uint32_t cqTrackCompleteFifo3QueueSizeLowDsmCqpSizeTrkc3;               // 0x878 : dsm_reg_0878 / Completion Queue Track Complete FIFO 3 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo3QueueSizeHigh;  // 0x87C : dsm_reg_087c / Completion Queue Track Complete FIFO 3 Queue Size High
    uint32_t cqTrackCompleteFifo4QueueSizeLowDsmCqpSizeTrkc4;               // 0x880 : dsm_reg_0880 / Completion Queue Track Complete FIFO 4 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo4QueueSizeHigh;  // 0x884 : dsm_reg_0884 / Completion Queue Track Complete FIFO 4 Queue Size High
    uint32_t cqTrackCompleteFifo5QueueSizeLowDsmCqpSizeTrkc5;               // 0x888 : dsm_reg_0888 / Completion Queue Track Complete FIFO 5 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo5QueueSizeHigh;  // 0x88C : dsm_reg_088c / Completion Queue Track Complete FIFO 5 Queue Size High
    uint32_t cqTrackCompleteFifo6QueueSizeLowDsmCqpSizeTrkc6;               // 0x890 : dsm_reg_0890 / Completion Queue Track Complete FIFO 6 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo6QueueSizeHigh;  // 0x894 : dsm_reg_0894 / Completion Queue Track Complete FIFO 6 Queue Size High
    uint32_t cqTrackCompleteFifo7QueueSizeLowDsmCqpSizeTrkc7;               // 0x898 : dsm_reg_0898 / Completion Queue Track Complete FIFO 7 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo7QueueSizeHigh;  // 0x89C : dsm_reg_089c / Completion Queue Track Complete FIFO 7 Queue Size High
    uint32_t cqTrackCompleteFifo8QueueSizeLowDsmCqpSizeTrkc8;               // 0x8A0 : dsm_reg_08a0 / Completion Queue Track Complete FIFO 8 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo8QueueSizeHigh;  // 0x8A4 : dsm_reg_08a4 / Completion Queue Track Complete FIFO 8 Queue Size High
    uint32_t cqTrackCompleteFifo9QueueSizeLowDsmCqpSizeTrkc9;               // 0x8A8 : dsm_reg_08a8 / Completion Queue Track Complete FIFO 9 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo9QueueSizeHigh;  // 0x8AC : dsm_reg_08ac / Completion Queue Track Complete FIFO 9 Queue Size High
    uint32_t cqTrackCompleteFifo10QueueSizeLowDsmCqpSizeTrkc10;             // 0x8B0 : dsm_reg_08b0 / Completion Queue Track Complete FIFO 10 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo10QueueSizeHigh; // 0x8B4 : dsm_reg_08b4 / Completion Queue Track Complete FIFO 10 Queue Size High
    uint32_t cqTrackCompleteFifo11QueueSizeLowDsmCqpSizeTrkc11;             // 0x8B8 : dsm_reg_08b8 / Completion Queue Track Complete FIFO 11 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrackCompleteFifo11QueueSizeHigh; // 0x8BC : dsm_reg_08bc / Completion Queue Track Complete FIFO 11 Queue Size High
    CqTrackCompleteFifo0ValidCount_t cqTrackCompleteFifo0ValidCount[12];    // 0x8C0 : dsm_reg_08c0 / Completion Queue Track Complete FIFO 0 Valid Count
    uint8_t rsvd8f0[48];                                                    // 0x8F0 : rsvd_8f0 / rsvd_8f0
    uint32_t cqTrackCompleteFifo0WritePointerDsmCqpWptrTrkc0;               // 0x920 : dsm_reg_0920 / Completion Queue Track Complete FIFO 0 Write Pointer
    uint32_t cqTrackCompleteFifo0ReadPointerDsmCqpRptrTrkc0;                // 0x924 : dsm_reg_0924 / Completion Queue Track Complete FIFO 0 Read Pointer
    uint32_t cqTrackCompleteFifo1WritePointerDsmCqpWptrTrkc1;               // 0x928 : dsm_reg_0928 / Completion Queue Track Complete FIFO 1 Write Pointer
    uint32_t cqTrackCompleteFifo1ReadPointerDsmCqpRptrTrkc1;                // 0x92C : dsm_reg_092c / Completion Queue Track Complete FIFO 1 Read Pointer
    uint32_t cqTrackCompleteFifo2WritePointerDsmCqpWptrTrkc2;               // 0x930 : dsm_reg_0930 / Completion Queue Track Complete FIFO 2 Write Pointer
    uint32_t cqTrackCompleteFifo2ReadPointerDsmCqpRptrTrkc2;                // 0x934 : dsm_reg_0934 / Completion Queue Track Complete FIFO 2 Read Pointer
    uint32_t cqTrackCompleteFifo3WritePointerDsmCqpWptrTrkc3;               // 0x938 : dsm_reg_0938 / Completion Queue Track Complete FIFO 3 Write Pointer
    uint32_t cqTrackCompleteFifo3ReadPointerDsmCqpRptrTrkc3;                // 0x93C : dsm_reg_093c / Completion Queue Track Complete FIFO 3 Read Pointer
    uint32_t cqTrackCompleteFifo4WritePointerDsmCqpWptrTrkc4;               // 0x940 : dsm_reg_0940 / Completion Queue Track Complete FIFO 4 Write Pointer
    uint32_t cqTrackCompleteFifo4ReadPointerDsmCqpRptrTrkc4;                // 0x944 : dsm_reg_0944 / Completion Queue Track Complete FIFO 4 Read Pointer
    uint32_t cqTrackCompleteFifo5WritePointerDsmCqpWptrTrkc5;               // 0x948 : dsm_reg_0948 / Completion Queue Track Complete FIFO 5 Write Pointer
    uint32_t cqTrackCompleteFifo5ReadPointerDsmCqpRptrTrkc5;                // 0x94C : dsm_reg_094c / Completion Queue Track Complete FIFO 5 Read Pointer
    uint32_t cqTrackCompleteFifo6WritePointerDsmCqpWptrTrkc6;               // 0x950 : dsm_reg_0950 / Completion Queue Track Complete FIFO 6 Write Pointer
    uint32_t cqTrackCompleteFifo6ReadPointerDsmCqpRptrTrkc6;                // 0x954 : dsm_reg_0954 / Completion Queue Track Complete FIFO 6 Read Pointer
    uint32_t cqTrackCompleteFifo7WritePointerDsmCqpWptrTrkc7;               // 0x958 : dsm_reg_0958 / Completion Queue Track Complete FIFO 7 Write Pointer
    uint32_t cqTrackCompleteFifo7ReadPointerDsmCqpRptrTrkc7;                // 0x95C : dsm_reg_095c / Completion Queue Track Complete FIFO 7 Read Pointer
    uint32_t cqTrackCompleteFifo8WritePointerDsmCqpWptrTrkc8;               // 0x960 : dsm_reg_0960 / Completion Queue Track Complete FIFO 8 Write Pointer
    uint32_t cqTrackCompleteFifo8ReadPointerDsmCqpRptrTrkc8;                // 0x964 : dsm_reg_0964 / Completion Queue Track Complete FIFO 8 Read Pointer
    uint32_t cqTrackCompleteFifo9WritePointerDsmCqpWptrTrkc9;               // 0x968 : dsm_reg_0968 / Completion Queue Track Complete FIFO 9 Write Pointer
    uint32_t cqTrackCompleteFifo9ReadPointerDsmCqpRptrTrkc9;                // 0x96C : dsm_reg_096c / Completion Queue Track Complete FIFO 9 Read Pointer
    uint32_t cqTrackCompleteFifo10WritePointerDsmCqpWptrTrkc10;             // 0x970 : dsm_reg_0970 / Completion Queue Track Complete FIFO 10 Write Pointer
    uint32_t cqTrackCompleteFifo10ReadPointerDsmCqpRptrTrkc10;              // 0x974 : dsm_reg_0974 / Completion Queue Track Complete FIFO 10 Read Pointer
    uint32_t cqTrackCompleteFifo11WritePointerDsmCqpWptrTrkc11;             // 0x978 : dsm_reg_0978 / Completion Queue Track Complete FIFO 11 Write Pointer
    uint32_t cqTrackCompleteFifo11ReadPointerDsmCqpRptrTrkc11;              // 0x97C : dsm_reg_097c / Completion Queue Track Complete FIFO 11 Read Pointer
    uint8_t rsvd980[128];                                                   // 0x980 : rsvd_980 / rsvd_980
    uint32_t cqErrorFifo0BaseAddressLowDsmCqpBaddrErrm0;                    // 0xA00 : dsm_reg_0a00 / Completion Queue Error FIFO 0 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo0BaseAddressHigh;              // 0xA04 : dsm_reg_0a04 / Completion Queue Error FIFO 0 Base Address High
    uint32_t cqErrorFifo1BaseAddressLowDsmCqpBaddrErrm1;                    // 0xA08 : dsm_reg_0a08 / Completion Queue Error FIFO 1 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo1BaseAddressHigh;              // 0xA0C : dsm_reg_0a0c / Completion Queue Error FIFO 1 Base Address High
    uint32_t cqErrorFifo2BaseAddressLowDsmCqpBaddrErrm2;                    // 0xA10 : dsm_reg_0a10 / Completion Queue Error FIFO 2 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo2BaseAddressHigh;              // 0xA14 : dsm_reg_0a14 / Completion Queue Error FIFO 2 Base Address High
    uint32_t cqErrorFifo3BaseAddressLowDsmCqpBaddrErrm3;                    // 0xA18 : dsm_reg_0a18 / Completion Queue Error FIFO 3 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo3BaseAddressHigh;              // 0xA1C : dsm_reg_0a1c / Completion Queue Error FIFO 3 Base Address High
    uint32_t cqErrorFifo4BaseAddressLowDsmCqpBaddrErrm4;                    // 0xA20 : dsm_reg_0a20 / Completion Queue Error FIFO 4 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo4BaseAddressHigh;              // 0xA24 : dsm_reg_0a24 / Completion Queue Error FIFO 4 Base Address High
    uint32_t cqErrorFifo5BaseAddressLowDsmCqpBaddrErrm5;                    // 0xA28 : dsm_reg_0a28 / Completion Queue Error FIFO 5 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo5BaseAddressHigh;              // 0xA2C : dsm_reg_0a2c / Completion Queue Error FIFO 5 Base Address High
    uint32_t cqErrorFifo6BaseAddressLowDsmCqpBaddrErrm6;                    // 0xA30 : dsm_reg_0a30 / Completion Queue Error FIFO 6 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo6BaseAddressHigh;              // 0xA34 : dsm_reg_0a34 / Completion Queue Error FIFO 6 Base Address High
    uint32_t cqErrorFifo7BaseAddressLowDsmCqpBaddrErrm7;                    // 0xA38 : dsm_reg_0a38 / Completion Queue Error FIFO 7 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo7BaseAddressHigh;              // 0xA3C : dsm_reg_0a3c / Completion Queue Error FIFO 7 Base Address High
    uint32_t cqErrorFifo8BaseAddressLowDsmCqpBaddrErrm8;                    // 0xA40 : dsm_reg_0a40 / Completion Queue Error FIFO 8 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo8BaseAddressHigh;              // 0xA44 : dsm_reg_0a44 / Completion Queue Error FIFO 8 Base Address High
    uint32_t cqErrorFifo9BaseAddressLowDsmCqpBaddrErrm9;                    // 0xA48 : dsm_reg_0a48 / Completion Queue Error FIFO 9 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo9BaseAddressHigh;              // 0xA4C : dsm_reg_0a4c / Completion Queue Error FIFO 9 Base Address High
    uint32_t cqErrorFifo10BaseAddressLowDsmCqpBaddrErrm10;                  // 0xA50 : dsm_reg_0a50 / Completion Queue Error FIFO 10 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo10BaseAddressHigh;             // 0xA54 : dsm_reg_0a54 / Completion Queue Error FIFO 10 Base Address High
    uint32_t cqErrorFifo11BaseAddressLowDsmCqpBaddrErrm11;                  // 0xA58 : dsm_reg_0a58 / Completion Queue Error FIFO 11 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrorFifo11BaseAddressHigh;             // 0xA5C : dsm_reg_0a5c / Completion Queue Error FIFO 11 Base Address High
    uint32_t cqErrorFifo0QueueSizeLowDsmCqpSizeErrm0;                       // 0xA60 : dsm_reg_0a60 / Completion Queue Error FIFO 0 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo0QueueSizeHigh;                  // 0xA64 : dsm_reg_0a64 / Completion Queue Error FIFO 0 Queue Size High
    uint32_t cqErrorFifo1QueueSizeLowDsmCqpSizeErrm1;                       // 0xA68 : dsm_reg_0a68 / Completion Queue Error FIFO 1 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo1QueueSizeHigh;                  // 0xA6C : dsm_reg_0a6c / Completion Queue Error FIFO 1 Queue Size High
    uint32_t cqErrorFifo2QueueSizeLowDsmCqpSizeErrm2;                       // 0xA70 : dsm_reg_0a70 / Completion Queue Error FIFO 2 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo2QueueSizeHigh;                  // 0xA74 : dsm_reg_0a74 / Completion Queue Error FIFO 2 Queue Size High
    uint32_t cqErrorFifo3QueueSizeLowDsmCqpSizeErrm3;                       // 0xA78 : dsm_reg_0a78 / Completion Queue Error FIFO 3 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo3QueueSizeHigh;                  // 0xA7C : dsm_reg_0a7c / Completion Queue Error FIFO 3 Queue Size High
    uint32_t cqErrorFifo4QueueSizeLowDsmCqpSizeErrm4;                       // 0xA80 : dsm_reg_0a80 / Completion Queue Error FIFO 4 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo4QueueSizeHigh;                  // 0xA84 : dsm_reg_0a84 / Completion Queue Error FIFO 4 Queue Size High
    uint32_t cqErrorFifo5QueueSizeLowDsmCqpSizeErrm5;                       // 0xA88 : dsm_reg_0a88 / Completion Queue Error FIFO 5 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo5QueueSizeHigh;                  // 0xA8C : dsm_reg_0a8c / Completion Queue Error FIFO 5 Queue Size High
    uint32_t cqErrorFifo6QueueSizeLowDsmCqpSizeErrm6;                       // 0xA90 : dsm_reg_0a90 / Completion Queue Error FIFO 6 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo6QueueSizeHigh;                  // 0xA94 : dsm_reg_0a94 / Completion Queue Error FIFO 6 Queue Size High
    uint32_t cqErrorFifo7QueueSizeLowDsmCqpSizeErrm7;                       // 0xA98 : dsm_reg_0a98 / Completion Queue Error FIFO 7 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo7QueueSizeHigh;                  // 0xA9C : dsm_reg_0a9c / Completion Queue Error FIFO 7 Queue Size High
    uint32_t cqErrorFifo8QueueSizeLowDsmCqpSizeErrm8;                       // 0xAA0 : dsm_reg_0aa0 / Completion Queue Error FIFO 8 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo8QueueSizeHigh;                  // 0xAA4 : dsm_reg_0aa4 / Completion Queue Error FIFO 8 Queue Size High
    uint32_t cqErrorFifo9QueueSizeLowDsmCqpSizeErrm9;                       // 0xAA8 : dsm_reg_0aa8 / Completion Queue Error FIFO 9 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo9QueueSizeHigh;                  // 0xAAC : dsm_reg_0aac / Completion Queue Error FIFO 9 Queue Size High
    uint32_t cqErrorFifo10QueueSizeLowDsmCqpSizeErrm10;                     // 0xAB0 : dsm_reg_0ab0 / Completion Queue Error FIFO 10 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo10QueueSizeHigh;                 // 0xAB4 : dsm_reg_0ab4 / Completion Queue Error FIFO 10 Queue Size High
    uint32_t cqErrorFifo11QueueSizeLowDsmCqpSizeErrm11;                     // 0xAB8 : dsm_reg_0ab8 / Completion Queue Error FIFO 11 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrorFifo11QueueSizeHigh;                 // 0xABC : dsm_reg_0abc / Completion Queue Error FIFO 11 Queue Size High
    CqErrorFifo0ValidCount_t cqErrorFifo0ValidCount[12];                    // 0xAC0 : dsm_reg_0ac0 / Completion Queue Error FIFO 0 Valid Count
    uint8_t rsvdAf0[48];                                                    // 0xAF0 : rsvd_af0 / rsvd_af0
    uint32_t cqErrorFifo0WritePointerDsmCqpWptrErrm0;                       // 0xB20 : dsm_reg_0b20 / Completion Queue Error FIFO 0 Write Pointer
    uint32_t cqErrorFifo0ReadPointerDsmCqpRptrErrm0;                        // 0xB24 : dsm_reg_0b24 / Completion Queue Error FIFO 0 Read Pointer
    uint32_t cqErrorFifo1WritePointerDsmCqpWptrErrm1;                       // 0xB28 : dsm_reg_0b28 / Completion Queue Error FIFO 1 Write Pointer
    uint32_t cqErrorFifo1ReadPointerDsmCqpRptrErrm1;                        // 0xB2C : dsm_reg_0b2c / Completion Queue Error FIFO 1 Read Pointer
    uint32_t cqErrorFifo2WritePointerDsmCqpWptrErrm2;                       // 0xB30 : dsm_reg_0b30 / Completion Queue Error FIFO 2 Write Pointer
    uint32_t cqErrorFifo2ReadPointerDsmCqpRptrErrm2;                        // 0xB34 : dsm_reg_0b34 / Completion Queue Error FIFO 2 Read Pointer
    uint32_t cqErrorFifo3WritePointerDsmCqpWptrErrm3;                       // 0xB38 : dsm_reg_0b38 / Completion Queue Error FIFO 3 Write Pointer
    uint32_t cqErrorFifo3ReadPointerDsmCqpRptrErrm3;                        // 0xB3C : dsm_reg_0b3c / Completion Queue Error FIFO 3 Read Pointer
    uint32_t cqErrorFifo4WritePointerDsmCqpWptrErrm4;                       // 0xB40 : dsm_reg_0b40 / Completion Queue Error FIFO 4 Write Pointer
    uint32_t cqErrorFifo4ReadPointerDsmCqpRptrErrm4;                        // 0xB44 : dsm_reg_0b44 / Completion Queue Error FIFO 4 Read Pointer
    uint32_t cqErrorFifo5WritePointerDsmCqpWptrErrm5;                       // 0xB48 : dsm_reg_0b48 / Completion Queue Error FIFO 5 Write Pointer
    uint32_t cqErrorFifo5ReadPointerDsmCqpRptrErrm5;                        // 0xB4C : dsm_reg_0b4c / Completion Queue Error FIFO 5 Read Pointer
    uint32_t cqErrorFifo6WritePointerDsmCqpWptrErrm6;                       // 0xB50 : dsm_reg_0b50 / Completion Queue Error FIFO 6 Write Pointer
    uint32_t cqErrorFifo6ReadPointerDsmCqpRptrErrm6;                        // 0xB54 : dsm_reg_0b54 / Completion Queue Error FIFO 6 Read Pointer
    uint32_t cqErrorFifo7WritePointerDsmCqpWptrErrm7;                       // 0xB58 : dsm_reg_0b58 / Completion Queue Error FIFO 7 Write Pointer
    uint32_t cqErrorFifo7ReadPointerDsmCqpRptrErrm7;                        // 0xB5C : dsm_reg_0b5c / Completion Queue Error FIFO 7 Read Pointer
    uint32_t cqErrorFifo8WritePointerDsmCqpWptrErrm8;                       // 0xB60 : dsm_reg_0b60 / Completion Queue Error FIFO 8 Write Pointer
    uint32_t cqErrorFifo8ReadPointerDsmCqpRptrErrm8;                        // 0xB64 : dsm_reg_0b64 / Completion Queue Error FIFO 8 Read Pointer
    uint32_t cqErrorFifo9WritePointerDsmCqpWptrErrm9;                       // 0xB68 : dsm_reg_0b68 / Completion Queue Error FIFO 9 Write Pointer
    uint32_t cqErrorFifo9ReadPointerDsmCqpRptrErrm9;                        // 0xB6C : dsm_reg_0b6c / Completion Queue Error FIFO 9 Read Pointer
    uint32_t cqErrorFifo10WritePointerDsmCqpWptrErrm10;                     // 0xB70 : dsm_reg_0b70 / Completion Queue Error FIFO 10 Write Pointer
    uint32_t cqErrorFifo10ReadPointerDsmCqpRptrErrm10;                      // 0xB74 : dsm_reg_0b74 / Completion Queue Error FIFO 10 Read Pointer
    uint32_t cqErrorFifo11WritePointerDsmCqpWptrErrm11;                     // 0xB78 : dsm_reg_0b78 / Completion Queue Error FIFO 11 Write Pointer
    uint32_t cqErrorFifo11ReadPointerDsmCqpRptrErrm11;                      // 0xB7C : dsm_reg_0b7c / Completion Queue Error FIFO 11 Read Pointer
    uint8_t rsvdB80[128];                                                   // 0xB80 : rsvd_b80 / rsvd_b80
    uint32_t cqNotifFifo0BaseAddressLowDsmCqpBaddrNoti0;                    // 0xC00 : dsm_reg_0c00 / Completion Queue Notification FIFO 0 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo0BaseAddressHigh;              // 0xC04 : dsm_reg_0c04 / Completion Queue Notification FIFO 0 Base Address High
    uint32_t cqNotifFifo1BaseAddressLowDsmCqpBaddrNoti1;                    // 0xC08 : dsm_reg_0c08 / Completion Queue Notification FIFO 1 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo1BaseAddressHigh;              // 0xC0C : dsm_reg_0c0c / Completion Queue Notification FIFO 1 Base Address High
    uint32_t cqNotifFifo2BaseAddressLowDsmCqpBaddrNoti2;                    // 0xC10 : dsm_reg_0c10 / Completion Queue Notification FIFO 2 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo2BaseAddressHigh;              // 0xC14 : dsm_reg_0c14 / Completion Queue Notification FIFO 2 Base Address High
    uint32_t cqNotifFifo3BaseAddressLowDsmCqpBaddrNoti3;                    // 0xC18 : dsm_reg_0c18 / Completion Queue Notification FIFO 3 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo3BaseAddressHigh;              // 0xC1C : dsm_reg_0c1c / Completion Queue Notification FIFO 3 Base Address High
    uint32_t cqNotifFifo4BaseAddressLowDsmCqpBaddrNoti4;                    // 0xC20 : dsm_reg_0c20 / Completion Queue Notification FIFO 4 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo4BaseAddressHigh;              // 0xC24 : dsm_reg_0c24 / Completion Queue Notification FIFO 4 Base Address High
    uint32_t cqNotifFifo5BaseAddressLowDsmCqpBaddrNoti5;                    // 0xC28 : dsm_reg_0c28 / Completion Queue Notification FIFO 5 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo5BaseAddressHigh;              // 0xC2C : dsm_reg_0c2c / Completion Queue Notification FIFO 5 Base Address High
    uint32_t cqNotifFifo6BaseAddressLowDsmCqpBaddrNoti6;                    // 0xC30 : dsm_reg_0c30 / Completion Queue Notification FIFO 6 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo6BaseAddressHigh;              // 0xC34 : dsm_reg_0c34 / Completion Queue Notification FIFO 6 Base Address High
    uint32_t cqNotifFifo7BaseAddressLowDsmCqpBaddrNoti7;                    // 0xC38 : dsm_reg_0c38 / Completion Queue Notification FIFO 7 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo7BaseAddressHigh;              // 0xC3C : dsm_reg_0c3c / Completion Queue Notification FIFO 7 Base Address High
    uint32_t cqNotifFifo8BaseAddressLowDsmCqpBaddrNoti8;                    // 0xC40 : dsm_reg_0c40 / Completion Queue Notification FIFO 8 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo8BaseAddressHigh;              // 0xC44 : dsm_reg_0c44 / Completion Queue Notification FIFO 8 Base Address High
    uint32_t cqNotifFifo9BaseAddressLowDsmCqpBaddrNoti9;                    // 0xC48 : dsm_reg_0c48 / Completion Queue Notification FIFO 9 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo9BaseAddressHigh;              // 0xC4C : dsm_reg_0c4c / Completion Queue Notification FIFO 9 Base Address High
    uint32_t cqNotifFifo10BaseAddressLowDsmCqpBaddrNoti10;                  // 0xC50 : dsm_reg_0c50 / Completion Queue Notification FIFO 10 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo10BaseAddressHigh;             // 0xC54 : dsm_reg_0c54 / Completion Queue Notification FIFO 10 Base Address High
    uint32_t cqNotifFifo11BaseAddressLowDsmCqpBaddrNoti11;                  // 0xC58 : dsm_reg_0c58 / Completion Queue Notification FIFO 11 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifo11BaseAddressHigh;             // 0xC5C : dsm_reg_0c5c / Completion Queue Notification FIFO 11 Base Address High
    uint32_t cqNotifFifo0QueueSizeLowDsmCqpSizeNoti0;                       // 0xC60 : dsm_reg_0c60 / Completion Queue Notification FIFO 0 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo0QueueSizeHigh;                  // 0xC64 : dsm_reg_0c64 / Completion Queue Notification FIFO 0 Queue Size High
    uint32_t cqNotifFifo1QueueSizeLowDsmCqpSizeNoti1;                       // 0xC68 : dsm_reg_0c68 / Completion Queue Notification FIFO 1 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo1QueueSizeHigh;                  // 0xC6C : dsm_reg_0c6c / Completion Queue Notification FIFO 1 Queue Size High
    uint32_t cqNotifFifo2QueueSizeLowDsmCqpSizeNoti2;                       // 0xC70 : dsm_reg_0c70 / Completion Queue Notification FIFO 2 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo2QueueSizeHigh;                  // 0xC74 : dsm_reg_0c74 / Completion Queue Notification FIFO 2 Queue Size High
    uint32_t cqNotifFifo3QueueSizeLowDsmCqpSizeNoti3;                       // 0xC78 : dsm_reg_0c78 / Completion Queue Notification FIFO 3 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo3QueueSizeHigh;                  // 0xC7C : dsm_reg_0c7c / Completion Queue Notification FIFO 3 Queue Size High
    uint32_t cqNotifFifo4QueueSizeLowDsmCqpSizeNoti4;                       // 0xC80 : dsm_reg_0c80 / Completion Queue Notification FIFO 4 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo4QueueSizeHigh;                  // 0xC84 : dsm_reg_0c84 / Completion Queue Notification FIFO 4 Queue Size High
    uint32_t cqNotifFifo5QueueSizeLowDsmCqpSizeNoti5;                       // 0xC88 : dsm_reg_0c88 / Completion Queue Notification FIFO 5 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo5QueueSizeHigh;                  // 0xC8C : dsm_reg_0c8c / Completion Queue Notification FIFO 5 Queue Size High
    uint32_t cqNotifFifo6QueueSizeLowDsmCqpSizeNoti6;                       // 0xC90 : dsm_reg_0c90 / Completion Queue Notification FIFO 6 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo6QueueSizeHigh;                  // 0xC94 : dsm_reg_0c94 / Completion Queue Notification FIFO 6 Queue Size High
    uint32_t cqNotifFifo7QueueSizeLowDsmCqpSizeNoti7;                       // 0xC98 : dsm_reg_0c98 / Completion Queue Notification FIFO 7 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo7QueueSizeHigh;                  // 0xC9C : dsm_reg_0c9c / Completion Queue Notification FIFO 7 Queue Size High
    uint32_t cqNotifFifo8QueueSizeLowDsmCqpSizeNoti8;                       // 0xCA0 : dsm_reg_0ca0 / Completion Queue Notification FIFO 8 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo8QueueSizeHigh;                  // 0xCA4 : dsm_reg_0ca4 / Completion Queue Notification FIFO 8 Queue Size High
    uint32_t cqNotifFifo9QueueSizeLowDsmCqpSizeNoti9;                       // 0xCA8 : dsm_reg_0ca8 / Completion Queue Notification FIFO 9 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo9QueueSizeHigh;                  // 0xCAC : dsm_reg_0cac / Completion Queue Notification FIFO 9 Queue Size High
    uint32_t cqNotifFifo10QueueSizeLowDsmCqpSizeNoti10;                     // 0xCB0 : dsm_reg_0cb0 / Completion Queue Notification FIFO 10 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo10QueueSizeHigh;                 // 0xCB4 : dsm_reg_0cb4 / Completion Queue Notification FIFO 10 Queue Size High
    uint32_t cqNotifFifo11QueueSizeLowDsmCqpSizeNoti11;                     // 0xCB8 : dsm_reg_0cb8 / Completion Queue Notification FIFO 11 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifo11QueueSizeHigh;                 // 0xCBC : dsm_reg_0cbc / Completion Queue Notification FIFO 11 Queue Size High
    CqNotifFifo0ValidCount_t cqNotifFifo0ValidCount[12];                    // 0xCC0 : dsm_reg_0cc0 / Completion Queue Notification FIFO 0 Valid Count
    uint8_t rsvdCf0[48];                                                    // 0xCF0 : rsvd_cf0 / rsvd_cf0
    uint32_t cqNotifFifo0WritePointerDsmCqpWptrNoti0;                       // 0xD20 : dsm_reg_0d20 / Completion Queue Notification FIFO 0 Write Pointer
    uint32_t cqNotifFifo0ReadPointerDsmCqpRptrNoti0;                        // 0xD24 : dsm_reg_0d24 / Completion Queue Notification FIFO 0 Read Pointer
    uint32_t cqNotifFifo1WritePointerDsmCqpWptrNoti1;                       // 0xD28 : dsm_reg_0d28 / Completion Queue Notification FIFO 1 Write Pointer
    uint32_t cqNotifFifo1ReadPointerDsmCqpRptrNoti1;                        // 0xD2C : dsm_reg_0d2c / Completion Queue Notification FIFO 1 Read Pointer
    uint32_t cqNotifFifo2WritePointerDsmCqpWptrNoti2;                       // 0xD30 : dsm_reg_0d30 / Completion Queue Notification FIFO 2 Write Pointer
    uint32_t cqNotifFifo2ReadPointerDsmCqpRptrNoti2;                        // 0xD34 : dsm_reg_0d34 / Completion Queue Notification FIFO 2 Read Pointer
    uint32_t cqNotifFifo3WritePointerDsmCqpWptrNoti3;                       // 0xD38 : dsm_reg_0d38 / Completion Queue Notification FIFO 3 Write Pointer
    uint32_t cqNotifFifo3ReadPointerDsmCqpRptrNoti3;                        // 0xD3C : dsm_reg_0d3c / Completion Queue Notification FIFO 3 Read Pointer
    uint32_t cqNotifFifo4WritePointerDsmCqpWptrNoti4;                       // 0xD40 : dsm_reg_0d40 / Completion Queue Notification FIFO 4 Write Pointer
    uint32_t cqNotifFifo4ReadPointerDsmCqpRptrNoti4;                        // 0xD44 : dsm_reg_0d44 / Completion Queue Notification FIFO 4 Read Pointer
    uint32_t cqNotifFifo5WritePointerDsmCqpWptrNoti5;                       // 0xD48 : dsm_reg_0d48 / Completion Queue Notification FIFO 5 Write Pointer
    uint32_t cqNotifFifo5ReadPointerDsmCqpRptrNoti5;                        // 0xD4C : dsm_reg_0d4c / Completion Queue Notification FIFO 5 Read Pointer
    uint32_t cqNotifFifo6WritePointerDsmCqpWptrNoti6;                       // 0xD50 : dsm_reg_0d50 / Completion Queue Notification FIFO 6 Write Pointer
    uint32_t cqNotifFifo6ReadPointerDsmCqpRptrNoti6;                        // 0xD54 : dsm_reg_0d54 / Completion Queue Notification FIFO 6 Read Pointer
    uint32_t cqNotifFifo7WritePointerDsmCqpWptrNoti7;                       // 0xD58 : dsm_reg_0d58 / Completion Queue Notification FIFO 7 Write Pointer
    uint32_t cqNotifFifo7ReadPointerDsmCqpRptrNoti7;                        // 0xD5C : dsm_reg_0d5c / Completion Queue Notification FIFO 7 Read Pointer
    uint32_t cqNotifFifo8WritePointerDsmCqpWptrNoti8;                       // 0xD60 : dsm_reg_0d60 / Completion Queue Notification FIFO 8 Write Pointer
    uint32_t cqNotifFifo8ReadPointerDsmCqpRptrNoti8;                        // 0xD64 : dsm_reg_0d64 / Completion Queue Notification FIFO 8 Read Pointer
    uint32_t cqNotifFifo9WritePointerDsmCqpWptrNoti9;                       // 0xD68 : dsm_reg_0d68 / Completion Queue Notification FIFO 9 Write Pointer
    uint32_t cqNotifFifo9ReadPointerDsmCqpRptrNoti9;                        // 0xD6C : dsm_reg_0d6c / Completion Queue Notification FIFO 9 Read Pointer
    uint32_t cqNotifFifo10WritePointerDsmCqpWptrNoti10;                     // 0xD70 : dsm_reg_0d70 / Completion Queue Notification FIFO 10 Write Pointer
    uint32_t cqNotifFifo10ReadPointerDsmCqpRptrNoti10;                      // 0xD74 : dsm_reg_0d74 / Completion Queue Notification FIFO 10 Read Pointer
    uint32_t cqNotifFifo11WritePointerDsmCqpWptrNoti11;                     // 0xD78 : dsm_reg_0d78 / Completion Queue Notification FIFO 11 Write Pointer
    uint32_t cqNotifFifo11ReadPointerDsmCqpRptrNoti11;                      // 0xD7C : dsm_reg_0d7c / Completion Queue Notification FIFO 11 Read Pointer
    uint8_t rsvdD80[128];                                                   // 0xD80 : rsvd_d80 / rsvd_d80
    uint32_t cqAdminDataFifo0BaseAddressLowDsmCqpBaddrAdmd0;                // 0xE00 : dsm_reg_0e00 / Completion Queue Admin Data FIFO 0 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo0BaseAddressHigh;      // 0xE04 : dsm_reg_0e04 / Completion Queue Admin Data FIFO 0 Base Address High
    uint32_t cqAdminDataFifo1BaseAddressLowDsmCqpBaddrAdmd1;                // 0xE08 : dsm_reg_0e08 / Completion Queue Admin Data FIFO 1 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo1BaseAddressHigh;      // 0xE0C : dsm_reg_0e0c / Completion Queue Admin Data FIFO 1 Base Address High
    uint32_t cqAdminDataFifo2BaseAddressLowDsmCqpBaddrAdmd2;                // 0xE10 : dsm_reg_0e10 / Completion Queue Admin Data FIFO 2 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo2BaseAddressHigh;      // 0xE14 : dsm_reg_0e14 / Completion Queue Admin Data FIFO 2 Base Address High
    uint32_t cqAdminDataFifo3BaseAddressLowDsmCqpBaddrAdmd3;                // 0xE18 : dsm_reg_0e18 / Completion Queue Admin Data FIFO 3 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo3BaseAddressHigh;      // 0xE1C : dsm_reg_0e1c / Completion Queue Admin Data FIFO 3 Base Address High
    uint32_t cqAdminDataFifo4BaseAddressLowDsmCqpBaddrAdmd4;                // 0xE20 : dsm_reg_0e20 / Completion Queue Admin Data FIFO 4 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo4BaseAddressHigh;      // 0xE24 : dsm_reg_0e24 / Completion Queue Admin Data FIFO 4 Base Address High
    uint32_t cqAdminDataFifo5BaseAddressLowDsmCqpBaddrAdmd5;                // 0xE28 : dsm_reg_0e28 / Completion Queue Admin Data FIFO 5 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo5BaseAddressHigh;      // 0xE2C : dsm_reg_0e2c / Completion Queue Admin Data FIFO 5 Base Address High
    uint32_t cqAdminDataFifo6BaseAddressLowDsmCqpBaddrAdmd6;                // 0xE30 : dsm_reg_0e30 / Completion Queue Admin Data FIFO 6 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo6BaseAddressHigh;      // 0xE34 : dsm_reg_0e34 / Completion Queue Admin Data FIFO 6 Base Address High
    uint32_t cqAdminDataFifo7BaseAddressLowDsmCqpBaddrAdmd7;                // 0xE38 : dsm_reg_0e38 / Completion Queue Admin Data FIFO 7 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo7BaseAddressHigh;      // 0xE3C : dsm_reg_0e3c / Completion Queue Admin Data FIFO 7 Base Address High
    uint32_t cqAdminDataFifo8BaseAddressLowDsmCqpBaddrAdmd8;                // 0xE40 : dsm_reg_0e40 / Completion Queue Admin Data FIFO 8 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo8BaseAddressHigh;      // 0xE44 : dsm_reg_0e44 / Completion Queue Admin Data FIFO 8 Base Address High
    uint32_t cqAdminDataFifo9BaseAddressLowDsmCqpBaddrAdmd9;                // 0xE48 : dsm_reg_0e48 / Completion Queue Admin Data FIFO 9 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo9BaseAddressHigh;      // 0xE4C : dsm_reg_0e4c / Completion Queue Admin Data FIFO 9 Base Address High
    uint32_t cqAdminDataFifo10BaseAddressLowDsmCqpBaddrAdmd10;              // 0xE50 : dsm_reg_0e50 / Completion Queue Admin Data FIFO 10 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo10BaseAddressHigh;     // 0xE54 : dsm_reg_0e54 / Completion Queue Admin Data FIFO 10 Base Address High
    uint32_t cqAdminDataFifo11BaseAddressLowDsmCqpBaddrAdmd11;              // 0xE58 : dsm_reg_0e58 / Completion Queue Admin Data FIFO 11 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifo11BaseAddressHigh;     // 0xE5C : dsm_reg_0e5c / Completion Queue Admin Data FIFO 11 Base Address High
    uint32_t cqAdminDataFifo0QueueSizeLowDsmCqpSizeAdmd0;                   // 0xE60 : dsm_reg_0e60 / Completion Queue Admin Data FIFO 0 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo0QueueSizeHigh;          // 0xE64 : dsm_reg_0e64 / Completion Queue Admin Data FIFO 0 Queue Size High
    uint32_t cqAdminDataFifo1QueueSizeLowDsmCqpSizeAdmd1;                   // 0xE68 : dsm_reg_0e68 / Completion Queue Admin Data FIFO 1 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo1QueueSizeHigh;          // 0xE6C : dsm_reg_0e6c / Completion Queue Admin Data FIFO 1 Queue Size High
    uint32_t cqAdminDataFifo2QueueSizeLowDsmCqpSizeAdmd2;                   // 0xE70 : dsm_reg_0e70 / Completion Queue Admin Data FIFO 2 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo2QueueSizeHigh;          // 0xE74 : dsm_reg_0e74 / Completion Queue Admin Data FIFO 2 Queue Size High
    uint32_t cqAdminDataFifo3QueueSizeLowDsmCqpSizeAdmd3;                   // 0xE78 : dsm_reg_0e78 / Completion Queue Admin Data FIFO 3 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo3QueueSizeHigh;          // 0xE7C : dsm_reg_0e7c / Completion Queue Admin Data FIFO 3 Queue Size High
    uint32_t cqAdminDataFifo4QueueSizeLowDsmCqpSizeAdmd4;                   // 0xE80 : dsm_reg_0e80 / Completion Queue Admin Data FIFO 4 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo4QueueSizeHigh;          // 0xE84 : dsm_reg_0e84 / Completion Queue Admin Data FIFO 4 Queue Size High
    uint32_t cqAdminDataFifo5QueueSizeLowDsmCqpSizeAdmd5;                   // 0xE88 : dsm_reg_0e88 / Completion Queue Admin Data FIFO 5 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo5QueueSizeHigh;          // 0xE8C : dsm_reg_0e8c / Completion Queue Admin Data FIFO 5 Queue Size High
    uint32_t cqAdminDataFifo6QueueSizeLowDsmCqpSizeAdmd6;                   // 0xE90 : dsm_reg_0e90 / Completion Queue Admin Data FIFO 6 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo6QueueSizeHigh;          // 0xE94 : dsm_reg_0e94 / Completion Queue Admin Data FIFO 6 Queue Size High
    uint32_t cqAdminDataFifo7QueueSizeLowDsmCqpSizeAdmd7;                   // 0xE98 : dsm_reg_0e98 / Completion Queue Admin Data FIFO 7 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo7QueueSizeHigh;          // 0xE9C : dsm_reg_0e9c / Completion Queue Admin Data FIFO 7 Queue Size High
    uint32_t cqAdminDataFifo8QueueSizeLowDsmCqpSizeAdmd8;                   // 0xEA0 : dsm_reg_0ea0 / Completion Queue Admin Data FIFO 8 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo8QueueSizeHigh;          // 0xEA4 : dsm_reg_0ea4 / Completion Queue Admin Data FIFO 8 Queue Size High
    uint32_t cqAdminDataFifo9QueueSizeLowDsmCqpSizeAdmd9;                   // 0xEA8 : dsm_reg_0ea8 / Completion Queue Admin Data FIFO 9 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo9QueueSizeHigh;          // 0xEAC : dsm_reg_0eac / Completion Queue Admin Data FIFO 9 Queue Size High
    uint32_t cqAdminDataFifo10QueueSizeLowDsmCqpSizeAdmd10;                 // 0xEB0 : dsm_reg_0eb0 / Completion Queue Admin Data FIFO 10 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo10QueueSizeHigh;         // 0xEB4 : dsm_reg_0eb4 / Completion Queue Admin Data FIFO 10 Queue Size High
    uint32_t cqAdminDataFifo11QueueSizeLowDsmCqpSizeAdmd11;                 // 0xEB8 : dsm_reg_0eb8 / Completion Queue Admin Data FIFO 11 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifo11QueueSizeHigh;         // 0xEBC : dsm_reg_0ebc / Completion Queue Admin Data FIFO 11 Queue Size High
    uint32_t cqAdminDataFifo0WritePointerDsmCqpWptrAdmd0;                   // 0xEC0 : dsm_reg_0ec0 / Completion Queue Admin Data FIFO 0 Write Pointer
    uint32_t cqAdminDataFifo0ReadPointerDsmCqpRptrAdmd0;                    // 0xEC4 : dsm_reg_0ec4 / Completion Queue Admin Data FIFO 0 Read Pointer
    uint32_t cqAdminDataFifo1WritePointerDsmCqpWptrAdmd1;                   // 0xEC8 : dsm_reg_0ec8 / Completion Queue Admin Data FIFO 1 Write Pointer
    uint32_t cqAdminDataFifo1ReadPointerDsmCqpRptrAdmd1;                    // 0xECC : dsm_reg_0ecc / Completion Queue Admin Data FIFO 1 Read Pointer
    uint32_t cqAdminDataFifo2WritePointerDsmCqpWptrAdmd2;                   // 0xED0 : dsm_reg_0ed0 / Completion Queue Admin Data FIFO 2 Write Pointer
    uint32_t cqAdminDataFifo2ReadPointerDsmCqpRptrAdmd2;                    // 0xED4 : dsm_reg_0ed4 / Completion Queue Admin Data FIFO 2 Read Pointer
    uint32_t cqAdminDataFifo3WritePointerDsmCqpWptrAdmd3;                   // 0xED8 : dsm_reg_0ed8 / Completion Queue Admin Data FIFO 3 Write Pointer
    uint32_t cqAdminDataFifo3ReadPointerDsmCqpRptrAdmd3;                    // 0xEDC : dsm_reg_0edc / Completion Queue Admin Data FIFO 3 Read Pointer
    uint32_t cqAdminDataFifo4WritePointerDsmCqpWptrAdmd4;                   // 0xEE0 : dsm_reg_0ee0 / Completion Queue Admin Data FIFO 4 Write Pointer
    uint32_t cqAdminDataFifo4ReadPointerDsmCqpRptrAdmd4;                    // 0xEE4 : dsm_reg_0ee4 / Completion Queue Admin Data FIFO 4 Read Pointer
    uint32_t cqAdminDataFifo5WritePointerDsmCqpWptrAdmd5;                   // 0xEE8 : dsm_reg_0ee8 / Completion Queue Admin Data FIFO 5 Write Pointer
    uint32_t cqAdminDataFifo5ReadPointerDsmCqpRptrAdmd5;                    // 0xEEC : dsm_reg_0eec / Completion Queue Admin Data FIFO 5 Read Pointer
    uint32_t cqAdminDataFifo6WritePointerDsmCqpWptrAdmd6;                   // 0xEF0 : dsm_reg_0ef0 / Completion Queue Admin Data FIFO 6 Write Pointer
    uint32_t cqAdminDataFifo6ReadPointerDsmCqpRptrAdmd6;                    // 0xEF4 : dsm_reg_0ef4 / Completion Queue Admin Data FIFO 6 Read Pointer
    uint32_t cqAdminDataFifo7WritePointerDsmCqpWptrAdmd7;                   // 0xEF8 : dsm_reg_0ef8 / Completion Queue Admin Data FIFO 7 Write Pointer
    uint32_t cqAdminDataFifo7ReadPointerDsmCqpRptrAdmd7;                    // 0xEFC : dsm_reg_0efc / Completion Queue Admin Data FIFO 7 Read Pointer
    uint32_t cqAdminDataFifo8WritePointerDsmCqpWptrAdmd8;                   // 0xF00 : dsm_reg_0f00 / Completion Queue Admin Data FIFO 8 Write Pointer
    uint32_t cqAdminDataFifo8ReadPointerDsmCqpRptrAdmd8;                    // 0xF04 : dsm_reg_0f04 / Completion Queue Admin Data FIFO 8 Read Pointer
    uint32_t cqAdminDataFifo9WritePointerDsmCqpWptrAdmd9;                   // 0xF08 : dsm_reg_0f08 / Completion Queue Admin Data FIFO 9 Write Pointer
    uint32_t cqAdminDataFifo9ReadPointerDsmCqpRptrAdmd9;                    // 0xF0C : dsm_reg_0f0c / Completion Queue Admin Data FIFO 9 Read Pointer
    uint32_t cqAdminDataFifo10WritePointerDsmCqpWptrAdmd10;                 // 0xF10 : dsm_reg_0f10 / Completion Queue Admin Data FIFO 10 Write Pointer
    uint32_t cqAdminDataFifo10ReadPointerDsmCqpRptrAdmd10;                  // 0xF14 : dsm_reg_0f14 / Completion Queue Admin Data FIFO 10 Read Pointer
    uint32_t cqAdminDataFifo11WritePointerDsmCqpWptrAdmd11;                 // 0xF18 : dsm_reg_0f18 / Completion Queue Admin Data FIFO 11 Write Pointer
    uint32_t cqAdminDataFifo11ReadPointerDsmCqpRptrAdmd11;                  // 0xF1C : dsm_reg_0f1c / Completion Queue Admin Data FIFO 11 Read Pointer
    uint32_t cqAuxExtractFifo0BaseAddressLowDsmCqpBaddrAuxd0;               // 0xF20 : dsm_reg_0f20 / Completion Queue Auxiliary Extract FIFO 0 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo0BaseAddressHigh;    // 0xF24 : dsm_reg_0f24 / Completion Queue Auxiliary Extract FIFO 0 Base Address High
    uint32_t cqAuxExtractFifo1BaseAddressLowDsmCqpBaddrAuxd1;               // 0xF28 : dsm_reg_0f28 / Completion Queue Auxiliary Extract FIFO 1 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo1BaseAddressHigh;    // 0xF2C : dsm_reg_0f2c / Completion Queue Auxiliary Extract FIFO 1 Base Address High
    uint32_t cqAuxExtractFifo2BaseAddressLowDsmCqpBaddrAuxd2;               // 0xF30 : dsm_reg_0f30 / Completion Queue Auxiliary Extract FIFO 2 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo2BaseAddressHigh;    // 0xF34 : dsm_reg_0f34 / Completion Queue Auxiliary Extract FIFO 2 Base Address High
    uint32_t cqAuxExtractFifo3BaseAddressLowDsmCqpBaddrAuxd3;               // 0xF38 : dsm_reg_0f38 / Completion Queue Auxiliary Extract FIFO 3 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo3BaseAddressHigh;    // 0xF3C : dsm_reg_0f3c / Completion Queue Auxiliary Extract FIFO 3 Base Address High
    uint32_t cqAuxExtractFifo4BaseAddressLowDsmCqpBaddrAuxd4;               // 0xF40 : dsm_reg_0f40 / Completion Queue Auxiliary Extract FIFO 4 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo4BaseAddressHigh;    // 0xF44 : dsm_reg_0f44 / Completion Queue Auxiliary Extract FIFO 4 Base Address High
    uint32_t cqAuxExtractFifo5BaseAddressLowDsmCqpBaddrAuxd5;               // 0xF48 : dsm_reg_0f48 / Completion Queue Auxiliary Extract FIFO 5 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo5BaseAddressHigh;    // 0xF4C : dsm_reg_0f4c / Completion Queue Auxiliary Extract FIFO 5 Base Address High
    uint32_t cqAuxExtractFifo6BaseAddressLowDsmCqpBaddrAuxd6;               // 0xF50 : dsm_reg_0f50 / Completion Queue Auxiliary Extract FIFO 6 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo6BaseAddressHigh;    // 0xF54 : dsm_reg_0f54 / Completion Queue Auxiliary Extract FIFO 6 Base Address High
    uint32_t cqAuxExtractFifo7BaseAddressLowDsmCqpBaddrAuxd7;               // 0xF58 : dsm_reg_0f58 / Completion Queue Auxiliary Extract FIFO 7 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo7BaseAddressHigh;    // 0xF5C : dsm_reg_0f5c / Completion Queue Auxiliary Extract FIFO 7 Base Address High
    uint32_t cqAuxExtractFifo8BaseAddressLowDsmCqpBaddrAuxd8;               // 0xF60 : dsm_reg_0f60 / Completion Queue Auxiliary Extract FIFO 8 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo8BaseAddressHigh;    // 0xF64 : dsm_reg_0f64 / Completion Queue Auxiliary Extract FIFO 8 Base Address High
    uint32_t cqAuxExtractFifo9BaseAddressLowDsmCqpBaddrAuxd9;               // 0xF68 : dsm_reg_0f68 / Completion Queue Auxiliary Extract FIFO 9 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo9BaseAddressHigh;    // 0xF6C : dsm_reg_0f6c / Completion Queue Auxiliary Extract FIFO 9 Base Address High
    uint32_t cqAuxExtractFifo10BaseAddressLowDsmCqpBaddrAuxd10;             // 0xF70 : dsm_reg_0f70 / Completion Queue Auxiliary Extract FIFO 10 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo10BaseAddressHigh;   // 0xF74 : dsm_reg_0f74 / Completion Queue Auxiliary Extract FIFO 10 Base Address High
    uint32_t cqAuxExtractFifo11BaseAddressLowDsmCqpBaddrAuxd11;             // 0xF78 : dsm_reg_0f78 / Completion Queue Auxiliary Extract FIFO 11 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifo11BaseAddressHigh;   // 0xF7C : dsm_reg_0f7c / Completion Queue Auxiliary Extract FIFO 11 Base Address High
    uint32_t cqAuxExtractFifo0QueueSizeLowDsmCqpSizeAuxd0;                  // 0xF80 : dsm_reg_0f80 / Completion Queue Auxiliary Extract FIFO 0 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo0QueueSizeHigh;        // 0xF84 : dsm_reg_0f84 / Completion Queue Auxiliary Extract FIFO 0 Queue Size High
    uint32_t cqAuxExtractFifo1QueueSizeLowDsmCqpSizeAuxd1;                  // 0xF88 : dsm_reg_0f88 / Completion Queue Auxiliary Extract FIFO 1 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo1QueueSizeHigh;        // 0xF8C : dsm_reg_0f8c / Completion Queue Auxiliary Extract FIFO 1 Queue Size High
    uint32_t cqAuxExtractFifo2QueueSizeLowDsmCqpSizeAuxd2;                  // 0xF90 : dsm_reg_0f90 / Completion Queue Auxiliary Extract FIFO 2 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo2QueueSizeHigh;        // 0xF94 : dsm_reg_0f94 / Completion Queue Auxiliary Extract FIFO 2 Queue Size High
    uint32_t cqAuxExtractFifo3QueueSizeLowDsmCqpSizeAuxd3;                  // 0xF98 : dsm_reg_0f98 / Completion Queue Auxiliary Extract FIFO 3 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo3QueueSizeHigh;        // 0xF9C : dsm_reg_0f9c / Completion Queue Auxiliary Extract FIFO 3 Queue Size High
    uint32_t cqAuxExtractFifo4QueueSizeLowDsmCqpSizeAuxd4;                  // 0xFA0 : dsm_reg_0fa0 / Completion Queue Auxiliary Extract FIFO 4 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo4QueueSizeHigh;        // 0xFA4 : dsm_reg_0fa4 / Completion Queue Auxiliary Extract FIFO 4 Queue Size High
    uint32_t cqAuxExtractFifo5QueueSizeLowDsmCqpSizeAuxd5;                  // 0xFA8 : dsm_reg_0fa8 / Completion Queue Auxiliary Extract FIFO 5 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo5QueueSizeHigh;        // 0xFAC : dsm_reg_0fac / Completion Queue Auxiliary Extract FIFO 5 Queue Size High
    uint32_t cqAuxExtractFifo6QueueSizeLowDsmCqpSizeAuxd6;                  // 0xFB0 : dsm_reg_0fb0 / Completion Queue Auxiliary Extract FIFO 6 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo6QueueSizeHigh;        // 0xFB4 : dsm_reg_0fb4 / Completion Queue Auxiliary Extract FIFO 6 Queue Size High
    uint32_t cqAuxExtractFifo7QueueSizeLowDsmCqpSizeAuxd7;                  // 0xFB8 : dsm_reg_0fb8 / Completion Queue Auxiliary Extract FIFO 7 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo7QueueSizeHigh;        // 0xFBC : dsm_reg_0fbc / Completion Queue Auxiliary Extract FIFO 7 Queue Size High
    uint32_t cqAuxExtractFifo8QueueSizeLowDsmCqpSizeAuxd8;                  // 0xFC0 : dsm_reg_0fc0 / Completion Queue Auxiliary Extract FIFO 8 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo8QueueSizeHigh;        // 0xFC4 : dsm_reg_0fc4 / Completion Queue Auxiliary Extract FIFO 8 Queue Size High
    uint32_t cqAuxExtractFifo9QueueSizeLowDsmCqpSizeAuxd9;                  // 0xFC8 : dsm_reg_0fc8 / Completion Queue Auxiliary Extract FIFO 9 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo9QueueSizeHigh;        // 0xFCC : dsm_reg_0fcc / Completion Queue Auxiliary Extract FIFO 9 Queue Size High
    uint32_t cqAuxExtractFifo10QueueSizeLowDsmCqpSizeAuxd10;                // 0xFD0 : dsm_reg_0fd0 / Completion Queue Auxiliary Extract FIFO 10 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo10QueueSizeHigh;       // 0xFD4 : dsm_reg_0fd4 / Completion Queue Auxiliary Extract FIFO 10 Queue Size High
    uint32_t cqAuxExtractFifo11QueueSizeLowDsmCqpSizeAuxd11;                // 0xFD8 : dsm_reg_0fd8 / Completion Queue Auxiliary Extract FIFO 11 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifo11QueueSizeHigh;       // 0xFDC : dsm_reg_0fdc / Completion Queue Auxiliary Extract FIFO 11 Queue Size High
    uint32_t cqAuxExtractFifo0WritePointerDsmCqpWptrAuxd0;                  // 0xFE0 : dsm_reg_0fe0 / Completion Queue Auxiliary Extract FIFO 0 Write Pointer
    uint32_t cqAuxExtractFifo0ReadPointerDsmCqpRptrAuxd0;                   // 0xFE4 : dsm_reg_0fe4 / Completion Queue Auxiliary Extract FIFO 0 Read Pointer
    uint32_t cqAuxExtractFifo1WritePointerDsmCqpWptrAuxd1;                  // 0xFE8 : dsm_reg_0fe8 / Completion Queue Auxiliary Extract FIFO 1 Write Pointer
    uint32_t cqAuxExtractFifo1ReadPointerDsmCqpRptrAuxd1;                   // 0xFEC : dsm_reg_0fec / Completion Queue Auxiliary Extract FIFO 1 Read Pointer
    uint32_t cqAuxExtractFifo2WritePointerDsmCqpWptrAuxd2;                  // 0xFF0 : dsm_reg_0ff0 / Completion Queue Auxiliary Extract FIFO 2 Write Pointer
    uint32_t cqAuxExtractFifo2ReadPointerDsmCqpRptrAuxd2;                   // 0xFF4 : dsm_reg_0ff4 / Completion Queue Auxiliary Extract FIFO 2 Read Pointer
    uint32_t cqAuxExtractFifo3WritePointerDsmCqpWptrAuxd3;                  // 0xFF8 : dsm_reg_0ff8 / Completion Queue Auxiliary Extract FIFO 3 Write Pointer
    uint32_t cqAuxExtractFifo3ReadPointerDsmCqpRptrAuxd3;                   // 0xFFC : dsm_reg_0ffc / Completion Queue Auxiliary Extract FIFO 3 Read Pointer
    uint32_t cqAuxExtractFifo4WritePointerDsmCqpWptrAuxd4;                  // 0x1000 : dsm_reg_1000 / Completion Queue Auxiliary Extract FIFO 4 Write Pointer
    uint32_t cqAuxExtractFifo4ReadPointerDsmCqpRptrAuxd4;                   // 0x1004 : dsm_reg_1004 / Completion Queue Auxiliary Extract FIFO 4 Read Pointer
    uint32_t cqAuxExtractFifo5WritePointerDsmCqpWptrAuxd5;                  // 0x1008 : dsm_reg_1008 / Completion Queue Auxiliary Extract FIFO 5 Write Pointer
    uint32_t cqAuxExtractFifo5ReadPointerDsmCqpRptrAuxd5;                   // 0x100C : dsm_reg_100c / Completion Queue Auxiliary Extract FIFO 5 Read Pointer
    uint32_t cqAuxExtractFifo6WritePointerDsmCqpWptrAuxd6;                  // 0x1010 : dsm_reg_1010 / Completion Queue Auxiliary Extract FIFO 6 Write Pointer
    uint32_t cqAuxExtractFifo6ReadPointerDsmCqpRptrAuxd6;                   // 0x1014 : dsm_reg_1014 / Completion Queue Auxiliary Extract FIFO 6 Read Pointer
    uint32_t cqAuxExtractFifo7WritePointerDsmCqpWptrAuxd7;                  // 0x1018 : dsm_reg_1018 / Completion Queue Auxiliary Extract FIFO 7 Write Pointer
    uint32_t cqAuxExtractFifo7ReadPointerDsmCqpRptrAuxd7;                   // 0x101C : dsm_reg_101c / Completion Queue Auxiliary Extract FIFO 7 Read Pointer
    uint32_t cqAuxExtractFifo8WritePointerDsmCqpWptrAuxd8;                  // 0x1020 : dsm_reg_1020 / Completion Queue Auxiliary Extract FIFO 8 Write Pointer
    uint32_t cqAuxExtractFifo8ReadPointerDsmCqpRptrAuxd8;                   // 0x1024 : dsm_reg_1024 / Completion Queue Auxiliary Extract FIFO 8 Read Pointer
    uint32_t cqAuxExtractFifo9WritePointerDsmCqpWptrAuxd9;                  // 0x1028 : dsm_reg_1028 / Completion Queue Auxiliary Extract FIFO 9 Write Pointer
    uint32_t cqAuxExtractFifo9ReadPointerDsmCqpRptrAuxd9;                   // 0x102C : dsm_reg_102c / Completion Queue Auxiliary Extract FIFO 9 Read Pointer
    uint32_t cqAuxExtractFifo10WritePointerDsmCqpWptrAuxd10;                // 0x1030 : dsm_reg_1030 / Completion Queue Auxiliary Extract FIFO 10 Write Pointer
    uint32_t cqAuxExtractFifo10ReadPointerDsmCqpRptrAuxd10;                 // 0x1034 : dsm_reg_1034 / Completion Queue Auxiliary Extract FIFO 10 Read Pointer
    uint32_t cqAuxExtractFifo11WritePointerDsmCqpWptrAuxd11;                // 0x1038 : dsm_reg_1038 / Completion Queue Auxiliary Extract FIFO 11 Write Pointer
    uint32_t cqAuxExtractFifo11ReadPointerDsmCqpRptrAuxd11;                 // 0x103C : dsm_reg_103c / Completion Queue Auxiliary Extract FIFO 11 Read Pointer
    uint8_t rsvd1040[192];                                                  // 0x1040 : rsvd_1040 / rsvd_1040
    CqTrackCompleteFifoEntryThr_t cqTrackCompleteFifoEntryThr;              // 0x1100 : dsm_reg_1100 / Completion Queue Track Complete FIFO Entry Threshold
    CqErrorFifoEntryThr_t cqErrorFifoEntryThr;                              // 0x1104 : dsm_reg_1104 / Completion Queue Error FIFO Entry Threshold
    CqNotifFifoEntryThr_t cqNotifFifoEntryThr;                              // 0x1108 : dsm_reg_1108 / Completion Queue Notification FIFO Entry Threshold
    uint8_t rsvd110c[12];                                                   // 0x110C : rsvd_110c / rsvd_110c
    CqTrackCompleteFifoTickTimerSelect_t cqTrackCompleteFifoTickTimerSelect;// 0x1118 : dsm_reg_1118 / Completion Queue Track Complete FIFO Tick Timer Select
    CqErrorFifoTickTimerSelect_t cqErrorFifoTickTimerSelect;                // 0x111C : dsm_reg_111c / Completion Queue Error FIFO Tick Timer Select
    CqNotifFifoTickTimerSelect_t cqNotifFifoTickTimerSelect;                // 0x1120 : dsm_reg_1120 / Completion Queue Notification FIFO Tick Timer Select
    uint8_t rsvd1124[12];                                                   // 0x1124 : rsvd_1124 / rsvd_1124
    CqPackThrForTriggeringTrackCompleteFifoPointerPosting_t cqPackThrForTriggeringTrackCompleteFifoPointerPosting;// 0x1130 : dsm_reg_1130 / Completion Queue Pack  Threshold for triggering Track Complete FIFO pointer posting
    CqPackThrForTriggeringAuxExtractFifoPointerPosting_t cqPackThrForTriggeringAuxExtractFifoPointerPosting;// 0x1134 : dsm_reg_1134 / Completion Queue Pack  Threshold for triggering Auxiliary Extract FIFO pointer posting
    CqPackThrForTriggeringAdminDataFifoPointerPosting_t cqPackThrForTriggeringAdminDataFifoPointerPosting;// 0x1138 : dsm_reg_1138 / Completion Queue Pack  Threshold for triggering Admin Data FIFO pointer posting
    CqPackThrForTriggeringNotifFifoPointerPosting_t cqPackThrForTriggeringNotifFifoPointerPosting;// 0x113C : dsm_reg_113C / Completion Queue Pack  Threshold for triggering Notification FIFO pointer posting
    CqPackThrForTriggeringErrorFifoPointerPosting_t cqPackThrForTriggeringErrorFifoPointerPosting;// 0x1140 : dsm_reg_1140 / Completion Queue Pack  Threshold for triggering Error FIFO pointer posting
    uint8_t rsvd1144[12];                                                   // 0x1144 : rsvd_1144 / rsvd_1144
    CqPackTickTimerSelectForTriggeringPointerPosting_t cqPackTickTimerSelectForTriggeringPointerPosting;// 0x1150 : dsm_reg_1150 / Completion Queue Pack Tick Timer select for triggering pointer posting
    uint8_t rsvd1154[12];                                                   // 0x1154 : rsvd_1154 / rsvd_1154
    CqPackQueueErrorVector_t cqPackQueueErrorVector;                        // 0x1160 : dsm_reg_1160 / Completion Queue Pack Queue Error Vector
    uint8_t rsvd1164[668];                                                  // 0x1164 : rsvd_1164 / rsvd_1164
    uint32_t trackCqDataRegisterReportingDsmCqpRrmDataTrkcData;             // 0x1400 : dsm_reg_1400 / Track Completion Queue Data Register Reporting
    uint32_t errorQueueDataRegisterReportingRow0DsmCqpRrmDataErrm0;         // 0x1404 : dsm_reg_1404 / Error Queue Data Register Reporting Row0
    uint32_t errorQueueDataRegisterReportingRow1DsmCqpRrmDataErrm1;         // 0x1408 : dsm_reg_1408 / Error Queue Data Register Reporting Row1
    uint32_t errorQueueDataRegisterReportingRow2DsmCqpRrmDataErrm2;         // 0x140C : dsm_reg_140C / Error Queue Data Register Reporting Row2
    uint32_t errorQueueDataRegisterReportingRow3DsmCqpRrmDataErrm3;         // 0x1410 : dsm_reg_1410 / Error Queue Data Register Reporting Row3
    uint32_t errorQueueDataRegisterReportingRow4DsmCqpRrmDataErrm4;         // 0x1414 : dsm_reg_1414 / Error Queue Data Register Reporting Row4
    uint32_t errorQueueDataRegisterReportingRow5DsmCqpRrmDataErrm5;         // 0x1418 : dsm_reg_1418 / Error Queue Data Register Reporting Row5
    uint8_t rsvd141c[1504];                                                 // 0x141C : rsvd_141c / rsvd_141c
    SkipDescMemoryPowerControl_t skipDescMemoryPowerControl;                // 0x19FC : dsm_reg_19FC / Skip Descriptor Memory Power Control
    SkipDescMemoryControls_t skipDescMemoryControls;                        // 0x1A00 : dsm_reg_1A00 / Skip Descriptor Memory Controls
    uint32_t skipDescMemoryDataLowDsmMemSkipMemCpuAccDataLow;               // 0x1A04 : dsm_reg_1A04 / Skip Descriptor Memory Data low
    SkipDescMemoryDataHigh_t skipDescMemoryDataHigh;                        // 0x1A08 : dsm_reg_1A08 / Skip Descriptor Memory Data high
    uint8_t rsvd1a0c[4];                                                    // 0x1A0C : rsvd_1a0c / rsvd_1a0c
    RaidBufferIdMemoryControls_t raidBufferIdMemoryControls;                // 0x1A10 : dsm_reg_1A10 / Raid Buffer ID Memory Controls
    RaidFlowCtrlRaidBlockingCtrlWriteDataToTheTable_t raidFlowCtrlRaidBlockingCtrlWriteDataToTheTable;// 0x1A14 : DSM_RFC_RBCT_CPU_ACC_DIN / RAID_Flow Ctrl RAID Blocking Ctrl Write Data to the table
    RaidFlowCtrlRaidBlockingCtrlReadDataFromTheTable_t raidFlowCtrlRaidBlockingCtrlReadDataFromTheTable;// 0x1A18 : DSM_RFC_RBCT_CPU_ACC_DOUT / RAID_Flow Ctrl RAID Blocking Ctrl Read Data from the table
    RaidFlowCtrlRaidBlockingCtrlCommandRegister_t raidFlowCtrlRaidBlockingCtrlCommandRegister;// 0x1A1C : DSM_RFC_RBCT_CPU_ACC_CTRL / RAID_Flow Ctrl RAID Blocking Ctrl Command Register
    RaidFlowCtrlRaidBlockingCtrlStatusRegister_t raidFlowCtrlRaidBlockingCtrlStatusRegister;// 0x1A20 : DSM_RFC_RBCT_CPU_ACC_STT / RAID_Flow Ctrl RAID Blocking Ctrl Status Register
    uint8_t rsvd1a24[28];                                                   // 0x1A24 : rsvd_1a24 / rsvd_1a24
    DabAxiReadCfg_t dabAxiReadCfg;                                          // 0x1A40 : dsm_reg_1A40 / DAB AXI Read Configuration
    DabAxiWriteCfg_t dabAxiWriteCfg;                                        // 0x1A44 : dsm_reg_1A44 / DAB AXI Write Configuration
    uint8_t rsvd1a48[8];                                                    // 0x1A48 : rsvd_1a48 / rsvd_1a48
    AxiReadErrorStatus_t axiReadErrorStatus;                                // 0x1A50 : dsm_reg_1A50 / AXI Read Error Status
    AxiWriteErrorStatus_t axiWriteErrorStatus;                              // 0x1A54 : dsm_reg_1A54 / AXI Write Error Status
    uint8_t rsvd1a58[4];                                                    // 0x1A58 : rsvd_1a58 / rsvd_1a58
    SkipStatisticMemoryPowerControl_t skipStatisticMemoryPowerControl;      // 0x1A5C : dsm_reg_1A5C / Skip Statistic Memory Power Control
    SkipStatisticMemoryControls_t skipStatisticMemoryControls;              // 0x1A60 : dsm_reg_1A60 / Skip Statistic Memory Controls
    SkipStatisticMemoryData_t skipStatisticMemoryData;                      // 0x1A64 : dsm_reg_1A64 / Skip Statistic Memory Data
    uint8_t rsvd1a68[4];                                                    // 0x1A68 : rsvd_1a68 / rsvd_1a68
    TrackAuMemoryPowerControls_t trackAuMemoryPowerControls;                // 0x1A6C : dsm_reg_1A6c / Track AU Memory Power Controls
    TrackAuMemoryControls_t trackAuMemoryControls;                          // 0x1A70 : dsm_reg_1A70 / Track AU Memory Controls
    TrackAuMemoryDataLow_t trackAuMemoryDataLow;                            // 0x1A74 : dsm_reg_1A74 / Track AU Memory Data low
    uint8_t rsvd1a78[56];                                                   // 0x1A78 : rsvd_1a78 / rsvd_1a78
    PowerManagerPowerCredit0Cfg_t powerManagerPowerCredit0Cfg[8];           // 0x1AB0 : dsm_reg_1ab0 / Power Manager _ Power Credit 0 Configuration
    uint32_t powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb;        // 0x1AD0 : dsm_reg_1ad0 / Power Manager _ Maximum Power Credit Global Configuration
    uint32_t powerManagerMaximumPowerCreditChannel0CfgDsmPwmMaxPcrCh0;      // 0x1AD4 : dsm_reg_1ad4 / Power Manager _ Maximum Power Credit Channel 0 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel1CfgDsmPwmMaxPcrCh1;      // 0x1AD8 : dsm_reg_1ad8 / Power Manager _ Maximum Power Credit Channel 1 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel2CfgDsmPwmMaxPcrCh2;      // 0x1ADC : dsm_reg_1adc / Power Manager _ Maximum Power Credit Channel 2 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel3CfgDsmPwmMaxPcrCh3;      // 0x1AE0 : dsm_reg_1ae0 / Power Manager _ Maximum Power Credit Channel 3 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel4CfgDsmPwmMaxPcrCh4;      // 0x1AE4 : dsm_reg_1ae4 / Power Manager _ Maximum Power Credit Channel 4 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel5CfgDsmPwmMaxPcrCh5;      // 0x1AE8 : dsm_reg_1ae8 / Power Manager _ Maximum Power Credit Channel 5 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel6CfgDsmPwmMaxPcrCh6;      // 0x1AEC : dsm_reg_1aec / Power Manager _ Maximum Power Credit Channel 6 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel7CfgDsmPwmMaxPcrCh7;      // 0x1AF0 : dsm_reg_1af0 / Power Manager _ Maximum Power Credit Channel 7 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel8CfgDsmPwmMaxPcrCh8;      // 0x1AF4 : dsm_reg_1af4 / Power Manager _ Maximum Power Credit Channel 8 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel9CfgDsmPwmMaxPcrCh9;      // 0x1AF8 : dsm_reg_1af8 / Power Manager _ Maximum Power Credit Channel 9 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel10CfgDsmPwmMaxPcrCh10;    // 0x1AFC : dsm_reg_1afc / Power Manager _ Maximum Power Credit Channel 10 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel11CfgDsmPwmMaxPcrCh11;    // 0x1B00 : dsm_reg_1b00 / Power Manager _ Maximum Power Credit Channel 11 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel12CfgDsmPwmMaxPcrCh12;    // 0x1B04 : dsm_reg_1b04 / Power Manager _ Maximum Power Credit Channel 12 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel13CfgDsmPwmMaxPcrCh13;    // 0x1B08 : dsm_reg_1b08 / Power Manager _ Maximum Power Credit Channel 13 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel14CfgDsmPwmMaxPcrCh14;    // 0x1B0C : dsm_reg_1b0c / Power Manager _ Maximum Power Credit Channel 14 Configuration
    uint32_t powerManagerMaximumPowerCreditChannel15CfgDsmPwmMaxPcrCh15;    // 0x1B10 : dsm_reg_1b10 / Power Manager _ Maximum Power Credit Channel 15 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0;// 0x1B14 : dsm_reg_1b14 / Power Manager _ Maximum Power Credit Isolation Set 0 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet1CfgDsmPwmMaxPcrSet1;// 0x1B18 : dsm_reg_1b18 / Power Manager _ Maximum Power Credit Isolation Set 1 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet2CfgDsmPwmMaxPcrSet2;// 0x1B1C : dsm_reg_1b1c / Power Manager _ Maximum Power Credit Isolation Set 2 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet3CfgDsmPwmMaxPcrSet3;// 0x1B20 : dsm_reg_1b20 / Power Manager _ Maximum Power Credit Isolation Set 3 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet4CfgDsmPwmMaxPcrSet4;// 0x1B24 : dsm_reg_1b24 / Power Manager _ Maximum Power Credit Isolation Set 4 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet5CfgDsmPwmMaxPcrSet5;// 0x1B28 : dsm_reg_1b28 / Power Manager _ Maximum Power Credit Isolation Set 5 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet6CfgDsmPwmMaxPcrSet6;// 0x1B2C : dsm_reg_1b2c / Power Manager _ Maximum Power Credit Isolation Set 6 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet7CfgDsmPwmMaxPcrSet7;// 0x1B30 : dsm_reg_1b30 / Power Manager _ Maximum Power Credit Isolation Set 7 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet8CfgDsmPwmMaxPcrSet8;// 0x1B34 : dsm_reg_1b34 / Power Manager _ Maximum Power Credit Isolation Set 8 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet9CfgDsmPwmMaxPcrSet9;// 0x1B38 : dsm_reg_1b38 / Power Manager _ Maximum Power Credit Isolation Set 9 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet10CfgDsmPwmMaxPcrSet10;// 0x1B3C : dsm_reg_1b3c / Power Manager _ Maximum Power Credit Isolation Set 10 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet11CfgDsmPwmMaxPcrSet11;// 0x1B40 : dsm_reg_1b40 / Power Manager _ Maximum Power Credit Isolation Set 11 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet12CfgDsmPwmMaxPcrSet12;// 0x1B44 : dsm_reg_1b44 / Power Manager _ Maximum Power Credit Isolation Set 12 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet13CfgDsmPwmMaxPcrSet13;// 0x1B48 : dsm_reg_1b48 / Power Manager _ Maximum Power Credit Isolation Set 13 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet14CfgDsmPwmMaxPcrSet14;// 0x1B4C : dsm_reg_1b4c / Power Manager _ Maximum Power Credit Isolation Set 14 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet15CfgDsmPwmMaxPcrSet15;// 0x1B50 : dsm_reg_1b50 / Power Manager _ Maximum Power Credit Isolation Set 15 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet16CfgDsmPwmMaxPcrSet16;// 0x1B54 : dsm_reg_1b54 / Power Manager _ Maximum Power Credit Isolation Set 16 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet17CfgDsmPwmMaxPcrSet17;// 0x1B58 : dsm_reg_1b58 / Power Manager _ Maximum Power Credit Isolation Set 17 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet18CfgDsmPwmMaxPcrSet18;// 0x1B5C : dsm_reg_1b5c / Power Manager _ Maximum Power Credit Isolation Set 18 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet19CfgDsmPwmMaxPcrSet19;// 0x1B60 : dsm_reg_1b60 / Power Manager _ Maximum Power Credit Isolation Set 19 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet20CfgDsmPwmMaxPcrSet20;// 0x1B64 : dsm_reg_1b64 / Power Manager _ Maximum Power Credit Isolation Set 20 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet21CfgDsmPwmMaxPcrSet21;// 0x1B68 : dsm_reg_1b68 / Power Manager _ Maximum Power Credit Isolation Set 21 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet22CfgDsmPwmMaxPcrSet22;// 0x1B6C : dsm_reg_1b6c / Power Manager _ Maximum Power Credit Isolation Set 22 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet23CfgDsmPwmMaxPcrSet23;// 0x1B70 : dsm_reg_1b70 / Power Manager _ Maximum Power Credit Isolation Set 23 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet24CfgDsmPwmMaxPcrSet24;// 0x1B74 : dsm_reg_1b74 / Power Manager _ Maximum Power Credit Isolation Set 24 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet25CfgDsmPwmMaxPcrSet25;// 0x1B78 : dsm_reg_1b78 / Power Manager _ Maximum Power Credit Isolation Set 25 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet26CfgDsmPwmMaxPcrSet26;// 0x1B7C : dsm_reg_1b7c / Power Manager _ Maximum Power Credit Isolation Set 26 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet27CfgDsmPwmMaxPcrSet27;// 0x1B80 : dsm_reg_1b80 / Power Manager _ Maximum Power Credit Isolation Set 27 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet28CfgDsmPwmMaxPcrSet28;// 0x1B84 : dsm_reg_1b84 / Power Manager _ Maximum Power Credit Isolation Set 28 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet29CfgDsmPwmMaxPcrSet29;// 0x1B88 : dsm_reg_1b88 / Power Manager _ Maximum Power Credit Isolation Set 29 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet30CfgDsmPwmMaxPcrSet30;// 0x1B8C : dsm_reg_1b8c / Power Manager _ Maximum Power Credit Isolation Set 30 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet31CfgDsmPwmMaxPcrSet31;// 0x1B90 : dsm_reg_1b90 / Power Manager _ Maximum Power Credit Isolation Set 31 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet32CfgDsmPwmMaxPcrSet32;// 0x1B94 : dsm_reg_1b94 / Power Manager _ Maximum Power Credit Isolation Set 32 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet33CfgDsmPwmMaxPcrSet33;// 0x1B98 : dsm_reg_1b98 / Power Manager _ Maximum Power Credit Isolation Set 33 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet34CfgDsmPwmMaxPcrSet34;// 0x1B9C : dsm_reg_1b9c / Power Manager _ Maximum Power Credit Isolation Set 34 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet35CfgDsmPwmMaxPcrSet35;// 0x1BA0 : dsm_reg_1ba0 / Power Manager _ Maximum Power Credit Isolation Set 35 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet36CfgDsmPwmMaxPcrSet36;// 0x1BA4 : dsm_reg_1ba4 / Power Manager _ Maximum Power Credit Isolation Set 36 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet37CfgDsmPwmMaxPcrSet37;// 0x1BA8 : dsm_reg_1ba8 / Power Manager _ Maximum Power Credit Isolation Set 37 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet38CfgDsmPwmMaxPcrSet38;// 0x1BAC : dsm_reg_1bac / Power Manager _ Maximum Power Credit Isolation Set 38 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet39CfgDsmPwmMaxPcrSet39;// 0x1BB0 : dsm_reg_1bb0 / Power Manager _ Maximum Power Credit Isolation Set 39 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet40CfgDsmPwmMaxPcrSet40;// 0x1BB4 : dsm_reg_1bb4 / Power Manager _ Maximum Power Credit Isolation Set 40 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet41CfgDsmPwmMaxPcrSet41;// 0x1BB8 : dsm_reg_1bb8 / Power Manager _ Maximum Power Credit Isolation Set 41 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet42CfgDsmPwmMaxPcrSet42;// 0x1BBC : dsm_reg_1bbc / Power Manager _ Maximum Power Credit Isolation Set 42 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet43CfgDsmPwmMaxPcrSet43;// 0x1BC0 : dsm_reg_1bc0 / Power Manager _ Maximum Power Credit Isolation Set 43 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet44CfgDsmPwmMaxPcrSet44;// 0x1BC4 : dsm_reg_1bc4 / Power Manager _ Maximum Power Credit Isolation Set 44 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet45CfgDsmPwmMaxPcrSet45;// 0x1BC8 : dsm_reg_1bc8 / Power Manager _ Maximum Power Credit Isolation Set 45 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet46CfgDsmPwmMaxPcrSet46;// 0x1BCC : dsm_reg_1bcc / Power Manager _ Maximum Power Credit Isolation Set 46 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet47CfgDsmPwmMaxPcrSet47;// 0x1BD0 : dsm_reg_1bd0 / Power Manager _ Maximum Power Credit Isolation Set 47 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet48CfgDsmPwmMaxPcrSet48;// 0x1BD4 : dsm_reg_1bd4 / Power Manager _ Maximum Power Credit Isolation Set 48 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet49CfgDsmPwmMaxPcrSet49;// 0x1BD8 : dsm_reg_1bd8 / Power Manager _ Maximum Power Credit Isolation Set 49 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet50CfgDsmPwmMaxPcrSet50;// 0x1BDC : dsm_reg_1bdc / Power Manager _ Maximum Power Credit Isolation Set 50 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet51CfgDsmPwmMaxPcrSet51;// 0x1BE0 : dsm_reg_1be0 / Power Manager _ Maximum Power Credit Isolation Set 51 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet52CfgDsmPwmMaxPcrSet52;// 0x1BE4 : dsm_reg_1be4 / Power Manager _ Maximum Power Credit Isolation Set 52 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet53CfgDsmPwmMaxPcrSet53;// 0x1BE8 : dsm_reg_1be8 / Power Manager _ Maximum Power Credit Isolation Set 53 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet54CfgDsmPwmMaxPcrSet54;// 0x1BEC : dsm_reg_1bec / Power Manager _ Maximum Power Credit Isolation Set 54 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet55CfgDsmPwmMaxPcrSet55;// 0x1BF0 : dsm_reg_1bf0 / Power Manager _ Maximum Power Credit Isolation Set 55 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet56CfgDsmPwmMaxPcrSet56;// 0x1BF4 : dsm_reg_1bf4 / Power Manager _ Maximum Power Credit Isolation Set 56 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet57CfgDsmPwmMaxPcrSet57;// 0x1BF8 : dsm_reg_1bf8 / Power Manager _ Maximum Power Credit Isolation Set 57 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet58CfgDsmPwmMaxPcrSet58;// 0x1BFC : dsm_reg_1bfc / Power Manager _ Maximum Power Credit Isolation Set 58 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet59CfgDsmPwmMaxPcrSet59;// 0x1C00 : dsm_reg_1c00 / Power Manager _ Maximum Power Credit Isolation Set 59 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet60CfgDsmPwmMaxPcrSet60;// 0x1C04 : dsm_reg_1c04 / Power Manager _ Maximum Power Credit Isolation Set 60 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet61CfgDsmPwmMaxPcrSet61;// 0x1C08 : dsm_reg_1c08 / Power Manager _ Maximum Power Credit Isolation Set 61 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet62CfgDsmPwmMaxPcrSet62;// 0x1C0C : dsm_reg_1c0c / Power Manager _ Maximum Power Credit Isolation Set 62 Configuration
    uint32_t powerManagerMaximumPowerCreditIsolationSet63CfgDsmPwmMaxPcrSet63;// 0x1C10 : dsm_reg_1c10 / Power Manager _ Maximum Power Credit Isolation Set 63 Configuration
    uint8_t rsvd1c14[8];                                                    // 0x1C14 : rsvd_1c14 / rsvd_1c14
    AbortRequestQueueControl_t abortRequestQueueControl;                    // 0x1C1C : dsm_reg_1C1C / Abort Request Queue Control
    AbortRequestQueueConfig_t abortRequestQueueConfig;                      // 0x1C20 : dsm_reg_1c20 / Abort Request Queue Config
    uint32_t abortRequestQueue0BaseAddressLowDsmArqBaddr0;                  // 0x1C24 : dsm_reg_1c24 / Abort Request Queue 0 Base Address Low
    AbortRequestQueue0BaseAddressHigh_t abortRequestQueue0BaseAddressHigh;  // 0x1C28 : dsm_reg_1c28 / Abort Request Queue 0 Base Address High
    uint32_t abortRequestQueue1BaseAddressLowDsmArqBaddr1;                  // 0x1C2C : dsm_reg_1c2c / Abort Request Queue 1 Base Address Low
    AbortRequestQueue0BaseAddressHigh_t abortRequestQueue1BaseAddressHigh;  // 0x1C30 : dsm_reg_1c30 / Abort Request Queue 1 Base Address High
    uint32_t abortRequestQueue2BaseAddressLowDsmArqBaddr2;                  // 0x1C34 : dsm_reg_1c34 / Abort Request Queue 2 Base Address Low
    AbortRequestQueue0BaseAddressHigh_t abortRequestQueue2BaseAddressHigh;  // 0x1C38 : dsm_reg_1c38 / Abort Request Queue 2 Base Address High
    uint32_t abortRequestQueue3BaseAddressLowDsmArqBaddr3;                  // 0x1C3C : dsm_reg_1c3c / Abort Request Queue 3 Base Address Low
    AbortRequestQueue0BaseAddressHigh_t abortRequestQueue3BaseAddressHigh;  // 0x1C40 : dsm_reg_1c40 / Abort Request Queue 3 Base Address High
    AbortRequestQueue0Size_t abortRequestQueue0Size[4];                     // 0x1C44 : dsm_reg_1c44 / Abort Request Queue 0 Size
    AbortRequestQueueAssociatedCqId_t abortRequestQueueAssociatedCqId;      // 0x1C54 : dsm_reg_1c54 / Abort Request Queue Associated CQ ID
    AbortRequestQueue0WritePointer_t abortRequestQueue0WritePointer;        // 0x1C58 : dsm_reg_1c58 / Abort Request Queue 0 Write Pointer
    AbortRequestQueue0ReadPointer_t abortRequestQueue0ReadPointer;          // 0x1C5C : dsm_reg_1c5c / Abort Request Queue 0 Read Pointer
    AbortRequestQueue0WritePointer_t abortRequestQueue1WritePointer;        // 0x1C60 : dsm_reg_1c60 / Abort Request Queue 1 Write Pointer
    AbortRequestQueue0ReadPointer_t abortRequestQueue1ReadPointer;          // 0x1C64 : dsm_reg_1c64 / Abort Request Queue 1 Read Pointer
    AbortRequestQueue0WritePointer_t abortRequestQueue2WritePointer;        // 0x1C68 : dsm_reg_1c68 / Abort Request Queue 2 Write Pointer
    AbortRequestQueue0ReadPointer_t abortRequestQueue2ReadPointer;          // 0x1C6C : dsm_reg_1c6c / Abort Request Queue 2 Read Pointer
    AbortRequestQueue0WritePointer_t abortRequestQueue3WritePointer;        // 0x1C70 : dsm_reg_1c70 / Abort Request Queue 3 Write Pointer
    AbortRequestQueue0ReadPointer_t abortRequestQueue3ReadPointer;          // 0x1C74 : dsm_reg_1c74 / Abort Request Queue 3 Read Pointer
    uint8_t rsvd1c78[4];                                                    // 0x1C78 : rsvd_1c78 / rsvd_1c78
    AbortCqControl_t abortCqControl;                                        // 0x1C7C : dsm_reg_1C7C / Abort Completion Queue Control
    AbortCqConfig_t abortCqConfig;                                          // 0x1C80 : dsm_reg_1c80 / Abort Completion Queue Config
    uint32_t abortCq0BaseAddressLowDsmAcqBaddr0;                            // 0x1C84 : dsm_reg_1c84 / Abort Completion Queue 0 Base Address Low
    AbortCq0BaseAddressHigh_t abortCq0BaseAddressHigh;                      // 0x1C88 : dsm_reg_1c88 / Abort Completion Queue 0 Base Address High
    uint32_t abortCq1BaseAddressLowDsmAcqBaddr1;                            // 0x1C8C : dsm_reg_1c8c / Abort Completion Queue 1 Base Address Low
    AbortCq0BaseAddressHigh_t abortCq1BaseAddressHigh;                      // 0x1C90 : dsm_reg_1c90 / Abort Completion Queue 1 Base Address High
    uint32_t abortCq2BaseAddressLowDsmAcqBaddr2;                            // 0x1C94 : dsm_reg_1c94 / Abort Completion Queue 2 Base Address Low
    AbortCq0BaseAddressHigh_t abortCq2BaseAddressHigh;                      // 0x1C98 : dsm_reg_1c98 / Abort Completion Queue 2 Base Address High
    uint32_t abortCq3BaseAddressLowDsmAcqBaddr3;                            // 0x1C9C : dsm_reg_1c9c / Abort Completion Queue 3 Base Address Low
    AbortCq0BaseAddressHigh_t abortCq3BaseAddressHigh;                      // 0x1CA0 : dsm_reg_1ca0 / Abort Completion Queue 3 Base Address High
    AbortCq0Size_t abortCq0Size[4];                                         // 0x1CA4 : dsm_reg_1ca4 / Abort Completion Queue 0 Size
    AbortCq0WritePointer_t abortCq0WritePointer;                            // 0x1CB4 : dsm_reg_1cb4 / Abort Completion Queue 0 Write Pointer
    AbortCq0ReadPointer_t abortCq0ReadPointer;                              // 0x1CB8 : dsm_reg_1cb8 / Abort Completion Queue 0 Read Pointer
    AbortCq0WritePointer_t abortCq1WritePointer;                            // 0x1CBC : dsm_reg_1cbc / Abort Completion Queue 1 Write Pointer
    AbortCq0ReadPointer_t abortCq1ReadPointer;                              // 0x1CC0 : dsm_reg_1cc0 / Abort Completion Queue 1 Read Pointer
    AbortCq0WritePointer_t abortCq2WritePointer;                            // 0x1CC4 : dsm_reg_1cc4 / Abort Completion Queue 2 Write Pointer
    AbortCq0ReadPointer_t abortCq2ReadPointer;                              // 0x1CC8 : dsm_reg_1cc8 / Abort Completion Queue 2 Read Pointer
    AbortCq0WritePointer_t abortCq3WritePointer;                            // 0x1CCC : dsm_reg_1ccc / Abort Completion Queue 3 Write Pointer
    AbortCq0ReadPointer_t abortCq3ReadPointer;                              // 0x1CD0 : dsm_reg_1cd0 / Abort Completion Queue 3 Read Pointer
    AbortCqValidCounter_t abortCqValidCounter;                              // 0x1CD4 : dsm_reg_1cd4 / Abort Completion Queue Valid Counter
    AbortCqPointerPostingEntryThr_t abortCqPointerPostingEntryThr;          // 0x1CD8 : dsm_reg_1cd8 / Abort Completion Queue Pointer Posting Entry Threshold
    AbortCqPointerPostingTickTimerSelect_t abortCqPointerPostingTickTimerSelect;// 0x1CDC : dsm_reg_1cdc / Abort Completion Queue Pointer Posting Tick Timer Select
    AbortCqIntr_t abortCqIntr;                                              // 0x1CE0 : dsm_reg_1ce0 / Abort Completion Queue Interrupt
    AbortCqIntrEntryThr_t abortCqIntrEntryThr;                              // 0x1CE4 : dsm_reg_1ce4 / Abort Completion Queue Interrupt Entry Threshold
    AbortCqIntrTickTimerSelect_t abortCqIntrTickTimerSelect;                // 0x1CE8 : dsm_reg_1ce8 / Abort Completion Queue Interrupt Tick Timer Select
    AbortCqIntrMask_t abortCqIntrMask;                                      // 0x1CEC : dsm_reg_1cec / Abort Completion Queue Interrupt Mask
    uint8_t rsvd1cf0[272];                                                  // 0x1CF0 : rsvd_1cf0 / rsvd_1cf0
    AbortBitmapConfig_t abortBitmapConfig;                                  // 0x1E00 : dsm_reg_1e00 / Abort Bitmap Config
    uint8_t rsvd1e04[128];                                                  // 0x1E04 : rsvd_1e04 / rsvd_1e04
    ImmediateAbortBitmapWriteOneSet_t immediateAbortBitmapWriteOneSet;      // 0x1E84 : dsm_reg_1e84 / Immediate Abort Bitmap Write One Set
    PendingAbortBitmapWriteOneSet_t pendingAbortBitmapWriteOneSet;          // 0x1E88 : dsm_reg_1e88 / Pending Abort Bitmap Write One Set
    SelectiveAbortBitmapWriteOneSet_t selectiveAbortBitmapWriteOneSet;      // 0x1E8C : dsm_reg_1e8c / Selective Abort Bitmap Write One Set
    uint8_t rsvd1e90[116];                                                  // 0x1E90 : rsvd_1e90 / rsvd_1e90
    ImmediateAbortBitmapWriteOneClear_t immediateAbortBitmapWriteOneClear;  // 0x1F04 : dsm_reg_1f04 / Immediate Abort Bitmap Write One Clear
    PendingAbortBitmapWriteOneClear_t pendingAbortBitmapWriteOneClear;      // 0x1F08 : dsm_reg_1f08 / Pending Abort Bitmap Write One Clear
    SelectiveAbortBitmapWriteOneClear_t selectiveAbortBitmapWriteOneClear;  // 0x1F0C : dsm_reg_1f0c / Selective Abort Bitmap Write One Clear
    uint8_t rsvd1f10[80];                                                   // 0x1F10 : rsvd_1f10 / rsvd_1f10
    AbortRequestQueuePointerPostingEntryThr_t abortRequestQueuePointerPostingEntryThr;// 0x1F60 : dsm_reg_1f60 / Abort Request Queue Pointer Posting Entry Threshold
    AbortRequestQueuePointerPostingTickTimerSelect_t abortRequestQueuePointerPostingTickTimerSelect;// 0x1F64 : dsm_reg_1f64 / Abort Request Queue Pointer Posting Tick Timer Select
    AbortRequestQueueIntr_t abortRequestQueueIntr;                          // 0x1F68 : dsm_reg_1f68 / Abort Request Queue Interrupt
    uint8_t rsvd1f6c[8];                                                    // 0x1F6C : rsvd_1f6c / rsvd_1f6c
    AbortRequestQueueIntrMask_t abortRequestQueueIntrMask;                  // 0x1F74 : dsm_reg_1f74 / Abort Request Queue Interrupt Mask
    uint8_t rsvd1f78[12];                                                   // 0x1F78 : rsvd_1f78 / rsvd_1f78
    AbortRequestQueueTimeLimit_t abortRequestQueueTimeLimit;                // 0x1F84 : dsm_reg_1f84 / Abort Request Queue Time Limit
    uint32_t abortRequestQueueTable0DsmAbtmArqTbl0;                         // 0x1F88 : dsm_reg_1f88 / Abort Request Queue Table 0
    uint32_t abortRequestQueueTable1DsmAbtmArqTbl1;                         // 0x1F8C : dsm_reg_1f8c / Abort Request Queue Table 1
    uint32_t abortRequestQueueTable2DsmAbtmArqTbl2;                         // 0x1F90 : dsm_reg_1f90 / Abort Request Queue Table 2
    uint32_t abortRequestQueueTable3DsmAbtmArqTbl3;                         // 0x1F94 : dsm_reg_1f94 / Abort Request Queue Table 3
    uint32_t abortRequestQueueTable4DsmAbtmArqTbl4;                         // 0x1F98 : dsm_reg_1f98 / Abort Request Queue Table 4
    uint32_t abortRequestQueueTable5DsmAbtmArqTbl5;                         // 0x1F9C : dsm_reg_1f9c / Abort Request Queue Table 5
    uint32_t abortRequestQueueTable6DsmAbtmArqTbl6;                         // 0x1FA0 : dsm_reg_1fa0 / Abort Request Queue Table 6
    uint32_t abortRequestQueueTable7DsmAbtmArqTbl7;                         // 0x1FA4 : dsm_reg_1fa4 / Abort Request Queue Table 7
    uint32_t abortRequestQueueTable8DsmAbtmArqTbl8;                         // 0x1FA8 : dsm_reg_1fa8 / Abort Request Queue Table 8
    uint32_t abortRequestQueueTable9DsmAbtmArqTbl9;                         // 0x1FAC : dsm_reg_1fac / Abort Request Queue Table 9
    uint32_t abortRequestQueueTable10DsmAbtmArqTbl10;                       // 0x1FB0 : dsm_reg_1fb0 / Abort Request Queue Table 10
    uint32_t abortRequestQueueTable11DsmAbtmArqTbl11;                       // 0x1FB4 : dsm_reg_1fb4 / Abort Request Queue Table 11
    uint32_t abortRequestQueueTable12DsmAbtmArqTbl12;                       // 0x1FB8 : dsm_reg_1fb8 / Abort Request Queue Table 12
    uint32_t abortRequestQueueTable13DsmAbtmArqTbl13;                       // 0x1FBC : dsm_reg_1fbc / Abort Request Queue Table 13
    uint32_t abortRequestQueueTable14DsmAbtmArqTbl14;                       // 0x1FC0 : dsm_reg_1fc0 / Abort Request Queue Table 14
    uint32_t abortRequestQueueTable15DsmAbtmArqTbl15;                       // 0x1FC4 : dsm_reg_1fc4 / Abort Request Queue Table 15
    uint8_t rsvd1fc8[32];                                                   // 0x1FC8 : rsvd_1fc8 / rsvd_1fc8
    SkippedFifoStatisticMemoryCfg_t skippedFifoStatisticMemoryCfg;          // 0x1FE8 : dsm_reg_1fe8 / Skipped FIFO Statistic Memory Configuration
    SkippedFifoStatisticMemoryNotifBound_t skippedFifoStatisticMemoryNotifBound;// 0x1FEC : dsm_reg_1fec / Skipped FIFO Statistic Memory Notification Bound
    uint8_t rsvd1ff0[48];                                                   // 0x1FF0 : rsvd_1ff0 / rsvd_1ff0
    ResolutionTickTimerCfg_t resolutionTickTimerCfg;                        // 0x2020 : dsm_reg_2020 / Resolution_Tick Timer Configuration
    ResolutionTickTimerControl_t resolutionTickTimerControl;                // 0x2024 : dsm_reg_2024 / Resolution_Tick Timer Control
    uint32_t resolutionTimerThrDsmRsoTimeThr;                               // 0x2028 : dsm_reg_2028 / Resolution Timer Threshold
    TickTimer0Thr_t tickTimer0Thr[16];                                      // 0x202C : dsm_reg_202c / Tick Timer 0 Threshold
    uint8_t rsvd206c[4];                                                    // 0x206C : rsvd_206c / rsvd_206c
    DsmAimDeallocationData_t dsmAimDeallocationData;                        // 0x2070 : dsm_reg_2070 / DSM AIM Deallocation Data
    DsmAimDeallocationFifoPointerCounter_t dsmAimDeallocationFifoPointerCounter;// 0x2074 : dsm_reg_2074 / DSM AIM Deallocation FIFO Pointer_Counter
    uint8_t rsvd2078[8];                                                    // 0x2078 : rsvd_2078 / rsvd_2078
    DsmAimEntryNumber_t dsmAimEntryNumber;                                  // 0x2080 : dsm_reg_2080 / DSM AIM Entry Number
    DsmLunAvailCounterNumberOfActiveLunJobProcessor0_t dsmLunAvailCounterNumberOfActiveLunJobProcessor0[2];// 0x2084 : dsm_reg_2084 / DSM Lun Avail Counter Number of Active Lun Job Processor 0
    DsmAuFormatRequestCommand_t dsmAuFormatRequestCommand;                  // 0x208C : dsm_reg_208c / DSM AU Format Request Command
    LunAvailCounterTotalNumberOfJobMemoryEntry0_t lunAvailCounterTotalNumberOfJobMemoryEntry0[2];// 0x2090 : dsm_reg_2090 / LUN Avail Counter Total Number of Job Memory Entry 0
    LunAvailCounterNumberOfAvailableJobSlot_t lunAvailCounterNumberOfAvailableJobSlot;// 0x2098 : dsm_reg_2098 / LUN Avail Counter Number of Available Job Slot
    uint8_t rsvd209c[132];                                                  // 0x209C : rsvd_209c / rsvd_209c
    uint32_t lunAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sLabmCh0;           // 0x2120 : dsm_reg_2120 / LUN Abort Bitmap Write One Set CH0 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh06332DsmAbtmAbmW1sLabmCh0;          // 0x2124 : dsm_reg_2124 / LUN Abort Bitmap Write One Set CH0 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh1310DsmAbtmAbmW1sLabmCh1;           // 0x2128 : dsm_reg_2128 / LUN Abort Bitmap Write One Set CH1 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh16332DsmAbtmAbmW1sLabmCh1;          // 0x212C : dsm_reg_212c / LUN Abort Bitmap Write One Set CH1 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh2310DsmAbtmAbmW1sLabmCh2;           // 0x2130 : dsm_reg_2130 / LUN Abort Bitmap Write One Set CH2 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh26332DsmAbtmAbmW1sLabmCh2;          // 0x2134 : dsm_reg_2134 / LUN Abort Bitmap Write One Set CH2 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh3310DsmAbtmAbmW1sLabmCh3;           // 0x2138 : dsm_reg_2138 / LUN Abort Bitmap Write One Set CH3 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh36332DsmAbtmAbmW1sLabmCh3;          // 0x213C : dsm_reg_213c / LUN Abort Bitmap Write One Set CH3 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh4310DsmAbtmAbmW1sLabmCh4;           // 0x2140 : dsm_reg_2140 / LUN Abort Bitmap Write One Set CH4 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh46332DsmAbtmAbmW1sLabmCh4;          // 0x2144 : dsm_reg_2144 / LUN Abort Bitmap Write One Set CH4 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh5310DsmAbtmAbmW1sLabmCh5;           // 0x2148 : dsm_reg_2148 / LUN Abort Bitmap Write One Set CH5 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh56332DsmAbtmAbmW1sLabmCh5;          // 0x214C : dsm_reg_214c / LUN Abort Bitmap Write One Set CH5 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh6310DsmAbtmAbmW1sLabmCh6;           // 0x2150 : dsm_reg_2150 / LUN Abort Bitmap Write One Set CH6 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh66332DsmAbtmAbmW1sLabmCh6;          // 0x2154 : dsm_reg_2154 / LUN Abort Bitmap Write One Set CH6 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh7310DsmAbtmAbmW1sLabmCh7;           // 0x2158 : dsm_reg_2158 / LUN Abort Bitmap Write One Set CH7 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh76332DsmAbtmAbmW1sLabmCh7;          // 0x215C : dsm_reg_215c / LUN Abort Bitmap Write One Set CH7 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh8310DsmAbtmAbmW1sLabmCh8;           // 0x2160 : dsm_reg_2160 / LUN Abort Bitmap Write One Set CH8 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh86332DsmAbtmAbmW1sLabmCh8;          // 0x2164 : dsm_reg_2164 / LUN Abort Bitmap Write One Set CH8 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh9310DsmAbtmAbmW1sLabmCh9;           // 0x2168 : dsm_reg_2168 / LUN Abort Bitmap Write One Set CH9 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh96332DsmAbtmAbmW1sLabmCh9;          // 0x216C : dsm_reg_216c / LUN Abort Bitmap Write One Set CH9 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh10310DsmAbtmAbmW1sLabmCh10;         // 0x2170 : dsm_reg_2170 / LUN Abort Bitmap Write One Set CH10 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh106332DsmAbtmAbmW1sLabmCh10;        // 0x2174 : dsm_reg_2174 / LUN Abort Bitmap Write One Set CH10 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh11310DsmAbtmAbmW1sLabmCh11;         // 0x2178 : dsm_reg_2178 / LUN Abort Bitmap Write One Set CH11 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh116332DsmAbtmAbmW1sLabmCh11;        // 0x217C : dsm_reg_217c / LUN Abort Bitmap Write One Set CH11 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh12310DsmAbtmAbmW1sLabmCh12;         // 0x2180 : dsm_reg_2180 / LUN Abort Bitmap Write One Set CH12 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh126332DsmAbtmAbmW1sLabmCh12;        // 0x2184 : dsm_reg_2184 / LUN Abort Bitmap Write One Set CH12 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh13310DsmAbtmAbmW1sLabmCh13;         // 0x2188 : dsm_reg_2188 / LUN Abort Bitmap Write One Set CH13 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh136332DsmAbtmAbmW1sLabmCh13;        // 0x218C : dsm_reg_218c / LUN Abort Bitmap Write One Set CH13 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh14310DsmAbtmAbmW1sLabmCh14;         // 0x2190 : dsm_reg_2190 / LUN Abort Bitmap Write One Set CH14 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh146332DsmAbtmAbmW1sLabmCh14;        // 0x2194 : dsm_reg_2194 / LUN Abort Bitmap Write One Set CH14 _63_32
    uint32_t lunAbortBitmapWriteOneSetCh15310DsmAbtmAbmW1sLabmCh15;         // 0x2198 : dsm_reg_2198 / LUN Abort Bitmap Write One Set CH15 _31_0
    uint32_t lunAbortBitmapWriteOneSetCh156332DsmAbtmAbmW1sLabmCh15;        // 0x219C : dsm_reg_219c / LUN Abort Bitmap Write One Set CH15 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cLabmCh0;         // 0x21A0 : dsm_reg_21a0 / LUN Abort Bitmap Write One Clear CH0 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh06332DsmAbtmAbmW1cLabmCh0;        // 0x21A4 : dsm_reg_21a4 / LUN Abort Bitmap Write One Clear CH0 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh1310DsmAbtmAbmW1cLabmCh1;         // 0x21A8 : dsm_reg_21a8 / LUN Abort Bitmap Write One Clear CH1 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh16332DsmAbtmAbmW1cLabmCh1;        // 0x21AC : dsm_reg_21ac / LUN Abort Bitmap Write One Clear CH1 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh2310DsmAbtmAbmW1cLabmCh2;         // 0x21B0 : dsm_reg_21b0 / LUN Abort Bitmap Write One Clear CH2 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh26332DsmAbtmAbmW1cLabmCh2;        // 0x21B4 : dsm_reg_21b4 / LUN Abort Bitmap Write One Clear CH2 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh3310DsmAbtmAbmW1cLabmCh3;         // 0x21B8 : dsm_reg_21b8 / LUN Abort Bitmap Write One Clear CH3 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh36332DsmAbtmAbmW1cLabmCh3;        // 0x21BC : dsm_reg_21bc / LUN Abort Bitmap Write One Clear CH3 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh4310DsmAbtmAbmW1cLabmCh4;         // 0x21C0 : dsm_reg_21c0 / LUN Abort Bitmap Write One Clear CH4 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh46332DsmAbtmAbmW1cLabmCh4;        // 0x21C4 : dsm_reg_21c4 / LUN Abort Bitmap Write One Clear CH4 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh5310DsmAbtmAbmW1cLabmCh5;         // 0x21C8 : dsm_reg_21c8 / LUN Abort Bitmap Write One Clear CH5 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh56332DsmAbtmAbmW1cLabmCh5;        // 0x21CC : dsm_reg_21cc / LUN Abort Bitmap Write One Clear CH5 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh6310DsmAbtmAbmW1cLabmCh6;         // 0x21D0 : dsm_reg_21d0 / LUN Abort Bitmap Write One Clear CH6 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh66332DsmAbtmAbmW1cLabmCh6;        // 0x21D4 : dsm_reg_21d4 / LUN Abort Bitmap Write One Clear CH6 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh7310DsmAbtmAbmW1cLabmCh7;         // 0x21D8 : dsm_reg_21d8 / LUN Abort Bitmap Write One Clear CH7 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh76332DsmAbtmAbmW1cLabmCh7;        // 0x21DC : dsm_reg_21dc / LUN Abort Bitmap Write One Clear CH7 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh8310DsmAbtmAbmW1cLabmCh8;         // 0x21E0 : dsm_reg_21e0 / LUN Abort Bitmap Write One Clear CH8 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh86332DsmAbtmAbmW1cLabmCh8;        // 0x21E4 : dsm_reg_21e4 / LUN Abort Bitmap Write One Clear CH8 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh9310DsmAbtmAbmW1cLabmCh9;         // 0x21E8 : dsm_reg_21e8 / LUN Abort Bitmap Write One Clear CH9 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh96332DsmAbtmAbmW1cLabmCh9;        // 0x21EC : dsm_reg_21ec / LUN Abort Bitmap Write One Clear CH9 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh10310DsmAbtmAbmW1cLabmCh10;       // 0x21F0 : dsm_reg_21f0 / LUN Abort Bitmap Write One Clear CH10 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh106332DsmAbtmAbmW1cLabmCh10;      // 0x21F4 : dsm_reg_21f4 / LUN Abort Bitmap Write One Clear CH10 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh11310DsmAbtmAbmW1cLabmCh11;       // 0x21F8 : dsm_reg_21f8 / LUN Abort Bitmap Write One Clear CH11 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh116332DsmAbtmAbmW1cLabmCh11;      // 0x21FC : dsm_reg_21fc / LUN Abort Bitmap Write One Clear CH11 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh12310DsmAbtmAbmW1cLabmCh12;       // 0x2200 : dsm_reg_2200 / LUN Abort Bitmap Write One Clear CH12 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh126332DsmAbtmAbmW1cLabmCh12;      // 0x2204 : dsm_reg_2204 / LUN Abort Bitmap Write One Clear CH12 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh13310DsmAbtmAbmW1cLabmCh13;       // 0x2208 : dsm_reg_2208 / LUN Abort Bitmap Write One Clear CH13 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh136332DsmAbtmAbmW1cLabmCh13;      // 0x220C : dsm_reg_220c / LUN Abort Bitmap Write One Clear CH13 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh14310DsmAbtmAbmW1cLabmCh14;       // 0x2210 : dsm_reg_2210 / LUN Abort Bitmap Write One Clear CH14 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh146332DsmAbtmAbmW1cLabmCh14;      // 0x2214 : dsm_reg_2214 / LUN Abort Bitmap Write One Clear CH14 _63_32
    uint32_t lunAbortBitmapWriteOneClearCh15310DsmAbtmAbmW1cLabmCh15;       // 0x2218 : dsm_reg_2218 / LUN Abort Bitmap Write One Clear CH15 _31_0
    uint32_t lunAbortBitmapWriteOneClearCh156332DsmAbtmAbmW1cLabmCh15;      // 0x221C : dsm_reg_221c / LUN Abort Bitmap Write One Clear CH15 _63_32
    uint8_t rsvd2220[192];                                                  // 0x2220 : rsvd_2220 / rsvd_2220
    uint32_t programAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sPabmCh0;       // 0x22E0 : dsm_reg_22e0 / Program Abort Bitmap Write One Set CH0 _31_0
    uint32_t programAbortBitmapWriteOneSetCh06332DsmAbtmAbmW1sPabmCh0;      // 0x22E4 : dsm_reg_22e4 / Program Abort Bitmap Write One Set CH0 _63_32
    uint32_t programAbortBitmapWriteOneSetCh1310DsmAbtmAbmW1sPabmCh1;       // 0x22E8 : dsm_reg_22e8 / Program Abort Bitmap Write One Set CH1 _31_0
    uint32_t programAbortBitmapWriteOneSetCh16332DsmAbtmAbmW1sPabmCh1;      // 0x22EC : dsm_reg_22ec / Program Abort Bitmap Write One Set CH1 _63_32
    uint32_t programAbortBitmapWriteOneSetCh2310DsmAbtmAbmW1sPabmCh2;       // 0x22F0 : dsm_reg_22f0 / Program Abort Bitmap Write One Set CH2 _31_0
    uint32_t programAbortBitmapWriteOneSetCh26332DsmAbtmAbmW1sPabmCh2;      // 0x22F4 : dsm_reg_22f4 / Program Abort Bitmap Write One Set CH2 _63_32
    uint32_t programAbortBitmapWriteOneSetCh3310DsmAbtmAbmW1sPabmCh3;       // 0x22F8 : dsm_reg_22f8 / Program Abort Bitmap Write One Set CH3 _31_0
    uint32_t programAbortBitmapWriteOneSetCh36332DsmAbtmAbmW1sPabmCh3;      // 0x22FC : dsm_reg_22fc / Program Abort Bitmap Write One Set CH3 _63_32
    uint32_t programAbortBitmapWriteOneSetCh4310DsmAbtmAbmW1sPabmCh4;       // 0x2300 : dsm_reg_2300 / Program Abort Bitmap Write One Set CH4 _31_0
    uint32_t programAbortBitmapWriteOneSetCh46332DsmAbtmAbmW1sPabmCh4;      // 0x2304 : dsm_reg_2304 / Program Abort Bitmap Write One Set CH4 _63_32
    uint32_t programAbortBitmapWriteOneSetCh5310DsmAbtmAbmW1sPabmCh5;       // 0x2308 : dsm_reg_2308 / Program Abort Bitmap Write One Set CH5 _31_0
    uint32_t programAbortBitmapWriteOneSetCh56332DsmAbtmAbmW1sPabmCh5;      // 0x230C : dsm_reg_230c / Program Abort Bitmap Write One Set CH5 _63_32
    uint32_t programAbortBitmapWriteOneSetCh6310DsmAbtmAbmW1sPabmCh6;       // 0x2310 : dsm_reg_2310 / Program Abort Bitmap Write One Set CH6 _31_0
    uint32_t programAbortBitmapWriteOneSetCh66332DsmAbtmAbmW1sPabmCh6;      // 0x2314 : dsm_reg_2314 / Program Abort Bitmap Write One Set CH6 _63_32
    uint32_t programAbortBitmapWriteOneSetCh7310DsmAbtmAbmW1sPabmCh7;       // 0x2318 : dsm_reg_2318 / Program Abort Bitmap Write One Set CH7 _31_0
    uint32_t programAbortBitmapWriteOneSetCh76332DsmAbtmAbmW1sPabmCh7;      // 0x231C : dsm_reg_231c / Program Abort Bitmap Write One Set CH7 _63_32
    uint32_t programAbortBitmapWriteOneSetCh8310DsmAbtmAbmW1sPabmCh8;       // 0x2320 : dsm_reg_2320 / Program Abort Bitmap Write One Set CH8 _31_0
    uint32_t programAbortBitmapWriteOneSetCh86332DsmAbtmAbmW1sPabmCh8;      // 0x2324 : dsm_reg_2324 / Program Abort Bitmap Write One Set CH8 _63_32
    uint32_t programAbortBitmapWriteOneSetCh9310DsmAbtmAbmW1sPabmCh9;       // 0x2328 : dsm_reg_2328 / Program Abort Bitmap Write One Set CH9 _31_0
    uint32_t programAbortBitmapWriteOneSetCh96332DsmAbtmAbmW1sPabmCh9;      // 0x232C : dsm_reg_232c / Program Abort Bitmap Write One Set CH9 _63_32
    uint32_t programAbortBitmapWriteOneSetCh10310DsmAbtmAbmW1sPabmCh10;     // 0x2330 : dsm_reg_2330 / Program Abort Bitmap Write One Set CH10 _31_0
    uint32_t programAbortBitmapWriteOneSetCh106332DsmAbtmAbmW1sPabmCh10;    // 0x2334 : dsm_reg_2334 / Program Abort Bitmap Write One Set CH10 _63_32
    uint32_t programAbortBitmapWriteOneSetCh11310DsmAbtmAbmW1sPabmCh11;     // 0x2338 : dsm_reg_2338 / Program Abort Bitmap Write One Set CH11 _31_0
    uint32_t programAbortBitmapWriteOneSetCh116332DsmAbtmAbmW1sPabmCh11;    // 0x233C : dsm_reg_233c / Program Abort Bitmap Write One Set CH11 _63_32
    uint32_t programAbortBitmapWriteOneSetCh12310DsmAbtmAbmW1sPabmCh12;     // 0x2340 : dsm_reg_2340 / Program Abort Bitmap Write One Set CH12 _31_0
    uint32_t programAbortBitmapWriteOneSetCh126332DsmAbtmAbmW1sPabmCh12;    // 0x2344 : dsm_reg_2344 / Program Abort Bitmap Write One Set CH12 _63_32
    uint32_t programAbortBitmapWriteOneSetCh13310DsmAbtmAbmW1sPabmCh13;     // 0x2348 : dsm_reg_2348 / Program Abort Bitmap Write One Set CH13 _31_0
    uint32_t programAbortBitmapWriteOneSetCh136332DsmAbtmAbmW1sPabmCh13;    // 0x234C : dsm_reg_234c / Program Abort Bitmap Write One Set CH13 _63_32
    uint32_t programAbortBitmapWriteOneSetCh14310DsmAbtmAbmW1sPabmCh14;     // 0x2350 : dsm_reg_2350 / Program Abort Bitmap Write One Set CH14 _31_0
    uint32_t programAbortBitmapWriteOneSetCh146332DsmAbtmAbmW1sPabmCh14;    // 0x2354 : dsm_reg_2354 / Program Abort Bitmap Write One Set CH14 _63_32
    uint32_t programAbortBitmapWriteOneSetCh15310DsmAbtmAbmW1sPabmCh15;     // 0x2358 : dsm_reg_2358 / Program Abort Bitmap Write One Set CH15 _31_0
    uint32_t programAbortBitmapWriteOneSetCh156332DsmAbtmAbmW1sPabmCh15;    // 0x235C : dsm_reg_235c / Program Abort Bitmap Write One Set CH15 _63_32
    uint32_t programAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cPabmCh0;     // 0x2360 : dsm_reg_2360 / Program Abort Bitmap Write One Clear CH0 _31_0
    uint32_t programAbortBitmapWriteOneClearCh06332DsmAbtmAbmW1cLabmCh0;    // 0x2364 : dsm_reg_2364 / Program Abort Bitmap Write One Clear CH0 _63_32
    uint32_t programAbortBitmapWriteOneClearCh1310DsmAbtmAbmW1cPabmCh1;     // 0x2368 : dsm_reg_2368 / Program Abort Bitmap Write One Clear CH1 _31_0
    uint32_t programAbortBitmapWriteOneClearCh16332DsmAbtmAbmW1cLabmCh1;    // 0x236C : dsm_reg_236c / Program Abort Bitmap Write One Clear CH1 _63_32
    uint32_t programAbortBitmapWriteOneClearCh2310DsmAbtmAbmW1cPabmCh2;     // 0x2370 : dsm_reg_2370 / Program Abort Bitmap Write One Clear CH2 _31_0
    uint32_t programAbortBitmapWriteOneClearCh26332DsmAbtmAbmW1cLabmCh2;    // 0x2374 : dsm_reg_2374 / Program Abort Bitmap Write One Clear CH2 _63_32
    uint32_t programAbortBitmapWriteOneClearCh3310DsmAbtmAbmW1cPabmCh3;     // 0x2378 : dsm_reg_2378 / Program Abort Bitmap Write One Clear CH3 _31_0
    uint32_t programAbortBitmapWriteOneClearCh36332DsmAbtmAbmW1cLabmCh3;    // 0x237C : dsm_reg_237c / Program Abort Bitmap Write One Clear CH3 _63_32
    uint32_t programAbortBitmapWriteOneClearCh4310DsmAbtmAbmW1cPabmCh4;     // 0x2380 : dsm_reg_2380 / Program Abort Bitmap Write One Clear CH4 _31_0
    uint32_t programAbortBitmapWriteOneClearCh46332DsmAbtmAbmW1cLabmCh4;    // 0x2384 : dsm_reg_2384 / Program Abort Bitmap Write One Clear CH4 _63_32
    uint32_t programAbortBitmapWriteOneClearCh5310DsmAbtmAbmW1cPabmCh5;     // 0x2388 : dsm_reg_2388 / Program Abort Bitmap Write One Clear CH5 _31_0
    uint32_t programAbortBitmapWriteOneClearCh56332DsmAbtmAbmW1cLabmCh5;    // 0x238C : dsm_reg_238c / Program Abort Bitmap Write One Clear CH5 _63_32
    uint32_t programAbortBitmapWriteOneClearCh6310DsmAbtmAbmW1cPabmCh6;     // 0x2390 : dsm_reg_2390 / Program Abort Bitmap Write One Clear CH6 _31_0
    uint32_t programAbortBitmapWriteOneClearCh66332DsmAbtmAbmW1cLabmCh6;    // 0x2394 : dsm_reg_2394 / Program Abort Bitmap Write One Clear CH6 _63_32
    uint32_t programAbortBitmapWriteOneClearCh7310DsmAbtmAbmW1cPabmCh7;     // 0x2398 : dsm_reg_2398 / Program Abort Bitmap Write One Clear CH7 _31_0
    uint32_t programAbortBitmapWriteOneClearCh76332DsmAbtmAbmW1cLabmCh7;    // 0x239C : dsm_reg_239c / Program Abort Bitmap Write One Clear CH7 _63_32
    uint32_t programAbortBitmapWriteOneClearCh8310DsmAbtmAbmW1cPabmCh8;     // 0x23A0 : dsm_reg_23a0 / Program Abort Bitmap Write One Clear CH8 _31_0
    uint32_t programAbortBitmapWriteOneClearCh86332DsmAbtmAbmW1cLabmCh8;    // 0x23A4 : dsm_reg_23a4 / Program Abort Bitmap Write One Clear CH8 _63_32
    uint32_t programAbortBitmapWriteOneClearCh9310DsmAbtmAbmW1cPabmCh9;     // 0x23A8 : dsm_reg_23a8 / Program Abort Bitmap Write One Clear CH9 _31_0
    uint32_t programAbortBitmapWriteOneClearCh96332DsmAbtmAbmW1cLabmCh9;    // 0x23AC : dsm_reg_23ac / Program Abort Bitmap Write One Clear CH9 _63_32
    uint32_t programAbortBitmapWriteOneClearCh10310DsmAbtmAbmW1cPabmCh10;   // 0x23B0 : dsm_reg_23b0 / Program Abort Bitmap Write One Clear CH10 _31_0
    uint32_t programAbortBitmapWriteOneClearCh106332DsmAbtmAbmW1cLabmCh10;  // 0x23B4 : dsm_reg_23b4 / Program Abort Bitmap Write One Clear CH10 _63_32
    uint32_t programAbortBitmapWriteOneClearCh11310DsmAbtmAbmW1cPabmCh11;   // 0x23B8 : dsm_reg_23b8 / Program Abort Bitmap Write One Clear CH11 _31_0
    uint32_t programAbortBitmapWriteOneClearCh116332DsmAbtmAbmW1cLabmCh11;  // 0x23BC : dsm_reg_23bc / Program Abort Bitmap Write One Clear CH11 _63_32
    uint32_t programAbortBitmapWriteOneClearCh12310DsmAbtmAbmW1cPabmCh12;   // 0x23C0 : dsm_reg_23c0 / Program Abort Bitmap Write One Clear CH12 _31_0
    uint32_t programAbortBitmapWriteOneClearCh126332DsmAbtmAbmW1cLabmCh12;  // 0x23C4 : dsm_reg_23c4 / Program Abort Bitmap Write One Clear CH12 _63_32
    uint32_t programAbortBitmapWriteOneClearCh13310DsmAbtmAbmW1cPabmCh13;   // 0x23C8 : dsm_reg_23c8 / Program Abort Bitmap Write One Clear CH13 _31_0
    uint32_t programAbortBitmapWriteOneClearCh136332DsmAbtmAbmW1cLabmCh13;  // 0x23CC : dsm_reg_23cc / Program Abort Bitmap Write One Clear CH13 _63_32
    uint32_t programAbortBitmapWriteOneClearCh14310DsmAbtmAbmW1cPabmCh14;   // 0x23D0 : dsm_reg_23d0 / Program Abort Bitmap Write One Clear CH14 _31_0
    uint32_t programAbortBitmapWriteOneClearCh146332DsmAbtmAbmW1cLabmCh14;  // 0x23D4 : dsm_reg_23d4 / Program Abort Bitmap Write One Clear CH14 _63_32
    uint32_t programAbortBitmapWriteOneClearCh15310DsmAbtmAbmW1cPabmCh15;   // 0x23D8 : dsm_reg_23d8 / Program Abort Bitmap Write One Clear CH15 _31_0
    uint32_t programAbortBitmapWriteOneClearCh156332DsmAbtmAbmW1cLabmCh15;  // 0x23DC : dsm_reg_23dc / Program Abort Bitmap Write One Clear CH15 _63_32
    uint8_t rsvd23e0[16];                                                   // 0x23E0 : rsvd_23e0 / rsvd_23e0
    AxiAbortInterfaceControl_t axiAbortInterfaceControl;                    // 0x23F0 : dsm_reg_23f0 / AXI Abort Interface Control
    AxiAbortInterfaceStatus_t axiAbortInterfaceStatus;                      // 0x23F4 : dsm_reg_23f4 / AXI Abort Interface Status
    uint8_t rsvd23f8[8];                                                    // 0x23F8 : rsvd_23f8 / rsvd_23f8
    StartDescManagerControl_t startDescManagerControl;                      // 0x2400 : dsm_reg_2400 / Start Descriptor Manager Control
    StartDescManagerAsyncErrorCount_t startDescManagerAsyncErrorCount;      // 0x2404 : dsm_reg_2404 / Start Descriptor Manager Async Error Count
    DsmMemFe1b_t dsmMemFe1b[2];                                             // 0x2408 : dsm_mem_fe1b / dsm_mem_fe1b
    uint8_t rsvd2410[16];                                                   // 0x2410 : rsvd_2410 / rsvd_2410
    DsmStimulateDescManagerStatus_t dsmStimulateDescManagerStatus;          // 0x2420 : dsm_reg_2420 / DSM Stimulate Descriptor Manager Status
    DsmCompleteStatusManagerStatus_t dsmCompleteStatusManagerStatus;        // 0x2424 : dsm_reg_2424 / DSM Complete Status Manager Status
    DsmSkipDescManagerStatus_t dsmSkipDescManagerStatus;                    // 0x2428 : dsm_reg_2428 / DSM Skip Descriptor Manager Status
    DsmAuInformationMemoryLookupTableStatus_t dsmAuInformationMemoryLookupTableStatus;// 0x242C : dsm_reg_242c / DSM AU Information Memory Lookup Table Status
    uint8_t rsvd2430[96];                                                   // 0x2430 : rsvd_2430 / rsvd_2430
    AuInformationMemoryLookupTableCpuAccessEnable_t auInformationMemoryLookupTableCpuAccessEnable;// 0x2490 : dsm_reg_2490 / AU Information Memory Lookup Table _ CPU Access Enable
    AuInformationMemoryLookupTableCpuAccessAddress_t auInformationMemoryLookupTableCpuAccessAddress;// 0x2494 : dsm_reg_2494 / AU Information Memory Lookup Table _ CPU Access Address
    uint32_t auInformationMemoryLookupTableCpuAccessDataDsmAimAltCpuAccData;// 0x2498 : dsm_reg_2498 / AU Information Memory Lookup Table _ CPU Access Data
    AuInformationMemoryEctLookupTableCpuAccessEnable_t auInformationMemoryEctLookupTableCpuAccessEnable;// 0x249C : dsm_reg_249c / AU Information Memory ECT Lookup Table _ CPU Access Enable
    AuInformationMemoryEctLookupTableCpuAccessAddress_t auInformationMemoryEctLookupTableCpuAccessAddress;// 0x24A0 : dsm_reg_24a0 / AU Information Memory ECT Lookup Table _ CPU Access Address
    uint32_t auInformationMemoryEctLookupTableCpuAccessDataDsmAimEltCpuAccData;// 0x24A4 : dsm_reg_24a4 / AU Information Memory ECT Lookup Table _ CPU Access Data
    uint32_t activeDescTrackingTableWriteDataToTheTableDin;                 // 0x24A8 : DSM_CSM_ADTT_CPU_ACC_DIN / Active Descriptor Tracking Table Write Data to the table
    uint32_t activeDescTrackingTableReadDataFromTheTableDout;               // 0x24AC : DSM_CSM_ADTT_CPU_ACC_DOUT / Active Descriptor Tracking Table Read Data from the table
    ActiveDescTrackingTableCommandRegister_t activeDescTrackingTableCommandRegister;// 0x24B0 : DSM_CSM_ADTT_CPU_ACC_CTRL / Active Descriptor Tracking Table Command Register
    ActiveDescTrackingTableStatusRegister_t activeDescTrackingTableStatusRegister;// 0x24B4 : DSM_CSM_ADTT_CPU_ACC_STT / Active Descriptor Tracking Table Status Register
    uint32_t skipDescTrackingTableWriteDataToTheTableDin;                   // 0x24B8 : DSM_CSM_SDTT_CPU_ACC_DIN / Skip Descriptor Tracking Table Write Data to the table
    uint32_t skipDescTrackingTableReadDataFromTheTableDout;                 // 0x24BC : DSM_CSM_SDTT_CPU_ACC_DOUT / Skip Descriptor Tracking Table Read Data from the table
    SkipDescTrackingTableCommandRegister_t skipDescTrackingTableCommandRegister;// 0x24C0 : DSM_CSM_SDTT_CPU_ACC_CTRL / Skip Descriptor Tracking Table Command Register
    SkipDescTrackingTableStatusRegister_t skipDescTrackingTableStatusRegister;// 0x24C4 : DSM_CSM_SDTT_CPU_ACC_STT / Skip Descriptor Tracking Table Status Register
    SkipFifoCamCpuAccessEnable_t skipFifoCamCpuAccessEnable;                // 0x24C8 : dsm_reg_24c8 / Skip FIFO CAM CPU Access Enable
    SkipFifoCamAccessAddress_t skipFifoCamAccessAddress;                    // 0x24CC : dsm_reg_24cc / Skip FIFO CAM Access Address
    uint32_t skipFifoCamDataLowDsmSkipFifoCamData0;                         // 0x24D0 : dsm_reg_24d0 / Skip FIFO CAM Data Low
    uint32_t skipFifoCamDataHighDsmSkipFifoCamData1;                        // 0x24D4 : dsm_reg_24d4 / Skip FIFO CAM Data High
    uint8_t rsvd24d8[40];                                                   // 0x24D8 : rsvd_24d8 / rsvd_24d8
    DsmTracePortAndElaDw0Select_t dsmTracePortAndElaDw0Select[4];           // 0x2500 : dsm_reg_2500 / DSM Trace Port and ELA DW0 Select
    uint8_t rsvd2510[16];                                                   // 0x2510 : rsvd_2510 / rsvd_2510
    uint32_t dsmTracePortDataDw0DsmTrpDataDw0;                              // 0x2520 : dsm_reg_2520 / DSM Trace Port Data DW0
    uint32_t dsmTracePortDataDw1DsmTrpDataDw1;                              // 0x2524 : dsm_reg_2524 / DSM Trace Port Data DW1
    uint32_t dsmTracePortDataDw2DsmTrpDataDw2;                              // 0x2528 : dsm_reg_2528 / DSM Trace Port Data DW2
    uint32_t dsmTracePortDataDw3DsmTrpDataDw3;                              // 0x252C : dsm_reg_252c / DSM Trace Port Data DW3
    uint8_t rsvd2530[208];                                                  // 0x2530 : rsvd_2530 / rsvd_2530
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap0DsmCsmAdttEvbm0; // 0x2600 : dsm_reg_2600 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 0
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap1DsmCsmAdttEvbm1; // 0x2604 : dsm_reg_2604 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 1
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap2DsmCsmAdttEvbm2; // 0x2608 : dsm_reg_2608 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 2
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap3DsmCsmAdttEvbm3; // 0x260C : dsm_reg_260c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 3
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap4DsmCsmAdttEvbm4; // 0x2610 : dsm_reg_2610 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 4
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap5DsmCsmAdttEvbm5; // 0x2614 : dsm_reg_2614 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 5
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap6DsmCsmAdttEvbm6; // 0x2618 : dsm_reg_2618 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 6
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap7DsmCsmAdttEvbm7; // 0x261C : dsm_reg_261c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 7
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap8DsmCsmAdttEvbm8; // 0x2620 : dsm_reg_2620 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 8
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap9DsmCsmAdttEvbm9; // 0x2624 : dsm_reg_2624 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 9
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap10DsmCsmAdttEvbm10;// 0x2628 : dsm_reg_2628 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 10
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap11DsmCsmAdttEvbm11;// 0x262C : dsm_reg_262c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 11
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap12DsmCsmAdttEvbm12;// 0x2630 : dsm_reg_2630 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 12
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap13DsmCsmAdttEvbm13;// 0x2634 : dsm_reg_2634 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 13
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap14DsmCsmAdttEvbm14;// 0x2638 : dsm_reg_2638 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 14
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap15DsmCsmAdttEvbm15;// 0x263C : dsm_reg_263c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 15
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap16DsmCsmAdttEvbm16;// 0x2640 : dsm_reg_2640 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 16
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap17DsmCsmAdttEvbm17;// 0x2644 : dsm_reg_2644 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 17
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap18DsmCsmAdttEvbm18;// 0x2648 : dsm_reg_2648 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 18
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap19DsmCsmAdttEvbm19;// 0x264C : dsm_reg_264c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 19
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap20DsmCsmAdttEvbm20;// 0x2650 : dsm_reg_2650 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 20
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap21DsmCsmAdttEvbm21;// 0x2654 : dsm_reg_2654 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 21
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap22DsmCsmAdttEvbm22;// 0x2658 : dsm_reg_2658 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 22
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap23DsmCsmAdttEvbm23;// 0x265C : dsm_reg_265c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 23
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap24DsmCsmAdttEvbm24;// 0x2660 : dsm_reg_2660 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 24
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap25DsmCsmAdttEvbm25;// 0x2664 : dsm_reg_2664 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 25
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap26DsmCsmAdttEvbm26;// 0x2668 : dsm_reg_2668 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 26
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap27DsmCsmAdttEvbm27;// 0x266C : dsm_reg_266c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 27
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap28DsmCsmAdttEvbm28;// 0x2670 : dsm_reg_2670 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 28
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap29DsmCsmAdttEvbm29;// 0x2674 : dsm_reg_2674 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 29
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap30DsmCsmAdttEvbm30;// 0x2678 : dsm_reg_2678 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 30
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap31DsmCsmAdttEvbm31;// 0x267C : dsm_reg_267c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 31
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap32DsmCsmAdttEvbm32;// 0x2680 : dsm_reg_2680 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 32
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap33DsmCsmAdttEvbm33;// 0x2684 : dsm_reg_2684 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 33
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap34DsmCsmAdttEvbm34;// 0x2688 : dsm_reg_2688 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 34
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap35DsmCsmAdttEvbm35;// 0x268C : dsm_reg_268c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 35
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap36DsmCsmAdttEvbm36;// 0x2690 : dsm_reg_2690 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 36
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap37DsmCsmAdttEvbm37;// 0x2694 : dsm_reg_2694 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 37
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap38DsmCsmAdttEvbm38;// 0x2698 : dsm_reg_2698 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 38
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap39DsmCsmAdttEvbm39;// 0x269C : dsm_reg_269c / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 39
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap40DsmCsmAdttEvbm40;// 0x26A0 : dsm_reg_26a0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 40
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap41DsmCsmAdttEvbm41;// 0x26A4 : dsm_reg_26a4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 41
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap42DsmCsmAdttEvbm42;// 0x26A8 : dsm_reg_26a8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 42
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap43DsmCsmAdttEvbm43;// 0x26AC : dsm_reg_26ac / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 43
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap44DsmCsmAdttEvbm44;// 0x26B0 : dsm_reg_26b0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 44
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap45DsmCsmAdttEvbm45;// 0x26B4 : dsm_reg_26b4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 45
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap46DsmCsmAdttEvbm46;// 0x26B8 : dsm_reg_26b8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 46
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap47DsmCsmAdttEvbm47;// 0x26BC : dsm_reg_26bc / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 47
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap48DsmCsmAdttEvbm48;// 0x26C0 : dsm_reg_26c0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 48
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap49DsmCsmAdttEvbm49;// 0x26C4 : dsm_reg_26c4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 49
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap50DsmCsmAdttEvbm50;// 0x26C8 : dsm_reg_26c8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 50
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap51DsmCsmAdttEvbm51;// 0x26CC : dsm_reg_26cc / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 51
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap52DsmCsmAdttEvbm52;// 0x26D0 : dsm_reg_26d0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 52
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap53DsmCsmAdttEvbm53;// 0x26D4 : dsm_reg_26d4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 53
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap54DsmCsmAdttEvbm54;// 0x26D8 : dsm_reg_26d8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 54
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap55DsmCsmAdttEvbm55;// 0x26DC : dsm_reg_26dc / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 55
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap56DsmCsmAdttEvbm56;// 0x26E0 : dsm_reg_26e0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 56
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap57DsmCsmAdttEvbm57;// 0x26E4 : dsm_reg_26e4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 57
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap58DsmCsmAdttEvbm58;// 0x26E8 : dsm_reg_26e8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 58
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap59DsmCsmAdttEvbm59;// 0x26EC : dsm_reg_26ec / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 59
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap60DsmCsmAdttEvbm60;// 0x26F0 : dsm_reg_26f0 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 60
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap61DsmCsmAdttEvbm61;// 0x26F4 : dsm_reg_26f4 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 61
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap62DsmCsmAdttEvbm62;// 0x26F8 : dsm_reg_26f8 / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 62
    uint32_t csmActivatedDescTrackingTableValidEntryBitmap63DsmCsmAdttEvbm63;// 0x26FC : dsm_reg_26fc / CSM Activated Descriptor Tracking Table Valid Entry Bitmap 63
    uint32_t csmSkippedDescTrackingTableValidEntryBitmap0DsmCsmSdttEvbm0;   // 0x2700 : dsm_reg_2700 / CSM Skipped Descriptor Tracking Table Valid Entry Bitmap 0
    uint32_t csmSkippedDescTrackingTableValidEntryBitmap1DsmCsmSdttEvbm1;   // 0x2704 : dsm_reg_2704 / CSM Skipped Descriptor Tracking Table Valid Entry Bitmap 1
    uint32_t csmSkippedDescTrackingTableValidEntryBitmap2DsmCsmSdttEvbm2;   // 0x2708 : dsm_reg_2708 / CSM Skipped Descriptor Tracking Table Valid Entry Bitmap 2
    uint32_t csmSkippedDescTrackingTableValidEntryBitmap3DsmCsmSdttEvbm3;   // 0x270C : dsm_reg_270c / CSM Skipped Descriptor Tracking Table Valid Entry Bitmap 3
    uint32_t csmSkippedDescTrackingTableValidEntryBitmap4DsmCsmSdttEvbm4;   // 0x2710 : dsm_reg_2710 / CSM Skipped Descriptor Tracking Table Valid Entry Bitmap 4
    uint8_t rsvd2714[236];                                                  // 0x2714 : rsvd_2714 / rsvd_2714
    DsmPowerCreditControl_t dsmPowerCreditControl;                          // 0x2800 : dsm_reg_2800 / DSM Power Credit Control
    uint32_t powerManagerPowerCreditGlobalCountDsmPwmPcrGlbCnt;             // 0x2804 : dsm_reg_2804 / Power Manager _ Power Credit Global Count
    uint8_t rsvd2808[8];                                                    // 0x2808 : rsvd_2808 / rsvd_2808
    uint32_t powerManagerPowerCreditChannel0CountDsmPwmPcrCntCh0;           // 0x2810 : dsm_reg_2810 / Power Manager _ Power Credit Channel 0 Count
    uint32_t powerManagerPowerCreditChannel1CountDsmPwmPcrCntCh1;           // 0x2814 : dsm_reg_2814 / Power Manager _ Power Credit Channel 1 Count
    uint32_t powerManagerPowerCreditChannel2CountDsmPwmPcrCntCh2;           // 0x2818 : dsm_reg_2818 / Power Manager _ Power Credit Channel 2 Count
    uint32_t powerManagerPowerCreditChannel3CountDsmPwmPcrCntCh3;           // 0x281C : dsm_reg_281c / Power Manager _ Power Credit Channel 3 Count
    uint32_t powerManagerPowerCreditChannel4CountDsmPwmPcrCntCh4;           // 0x2820 : dsm_reg_2820 / Power Manager _ Power Credit Channel 4 Count
    uint32_t powerManagerPowerCreditChannel5CountDsmPwmPcrCntCh5;           // 0x2824 : dsm_reg_2824 / Power Manager _ Power Credit Channel 5 Count
    uint32_t powerManagerPowerCreditChannel6CountDsmPwmPcrCntCh6;           // 0x2828 : dsm_reg_2828 / Power Manager _ Power Credit Channel 6 Count
    uint32_t powerManagerPowerCreditChannel7CountDsmPwmPcrCntCh7;           // 0x282C : dsm_reg_282c / Power Manager _ Power Credit Channel 7 Count
    uint32_t powerManagerPowerCreditChannel8CountDsmPwmPcrCntCh8;           // 0x2830 : dsm_reg_2830 / Power Manager _ Power Credit Channel 8 Count
    uint32_t powerManagerPowerCreditChannel9CountDsmPwmPcrCntCh9;           // 0x2834 : dsm_reg_2834 / Power Manager _ Power Credit Channel 9 Count
    uint32_t powerManagerPowerCreditChannel10CountDsmPwmPcrCntCh10;         // 0x2838 : dsm_reg_2838 / Power Manager _ Power Credit Channel 10 Count
    uint32_t powerManagerPowerCreditChannel11CountDsmPwmPcrCntCh11;         // 0x283C : dsm_reg_283c / Power Manager _ Power Credit Channel 11 Count
    uint32_t powerManagerPowerCreditChannel12CountDsmPwmPcrCntCh12;         // 0x2840 : dsm_reg_2840 / Power Manager _ Power Credit Channel 12 Count
    uint32_t powerManagerPowerCreditChannel13CountDsmPwmPcrCntCh13;         // 0x2844 : dsm_reg_2844 / Power Manager _ Power Credit Channel 13 Count
    uint32_t powerManagerPowerCreditChannel14CountDsmPwmPcrCntCh14;         // 0x2848 : dsm_reg_2848 / Power Manager _ Power Credit Channel 14 Count
    uint32_t powerManagerPowerCreditChannel15CountDsmPwmPcrCntCh15;         // 0x284C : dsm_reg_284c / Power Manager _ Power Credit Channel 15 Count
    uint32_t powerManagerPowerCreditIsolationSet0CountDsmPwmPcrCntSet0;     // 0x2850 : dsm_reg_2850 / Power Manager _ Power Credit Isolation Set 0 Count
    uint32_t powerManagerPowerCreditIsolationSet1CountDsmPwmPcrCntSet1;     // 0x2854 : dsm_reg_2854 / Power Manager _ Power Credit Isolation Set 1 Count
    uint32_t powerManagerPowerCreditIsolationSet2CountDsmPwmPcrCntSet2;     // 0x2858 : dsm_reg_2858 / Power Manager _ Power Credit Isolation Set 2 Count
    uint32_t powerManagerPowerCreditIsolationSet3CountDsmPwmPcrCntSet3;     // 0x285C : dsm_reg_285c / Power Manager _ Power Credit Isolation Set 3 Count
    uint32_t powerManagerPowerCreditIsolationSet4CountDsmPwmPcrCntSet4;     // 0x2860 : dsm_reg_2860 / Power Manager _ Power Credit Isolation Set 4 Count
    uint32_t powerManagerPowerCreditIsolationSet5CountDsmPwmPcrCntSet5;     // 0x2864 : dsm_reg_2864 / Power Manager _ Power Credit Isolation Set 5 Count
    uint32_t powerManagerPowerCreditIsolationSet6CountDsmPwmPcrCntSet6;     // 0x2868 : dsm_reg_2868 / Power Manager _ Power Credit Isolation Set 6 Count
    uint32_t powerManagerPowerCreditIsolationSet7CountDsmPwmPcrCntSet7;     // 0x286C : dsm_reg_286c / Power Manager _ Power Credit Isolation Set 7 Count
    uint32_t powerManagerPowerCreditIsolationSet8CountDsmPwmPcrCntSet8;     // 0x2870 : dsm_reg_2870 / Power Manager _ Power Credit Isolation Set 8 Count
    uint32_t powerManagerPowerCreditIsolationSet9CountDsmPwmPcrCntSet9;     // 0x2874 : dsm_reg_2874 / Power Manager _ Power Credit Isolation Set 9 Count
    uint32_t powerManagerPowerCreditIsolationSet10CountDsmPwmPcrCntSet10;   // 0x2878 : dsm_reg_2878 / Power Manager _ Power Credit Isolation Set 10 Count
    uint32_t powerManagerPowerCreditIsolationSet11CountDsmPwmPcrCntSet11;   // 0x287C : dsm_reg_287c / Power Manager _ Power Credit Isolation Set 11 Count
    uint32_t powerManagerPowerCreditIsolationSet12CountDsmPwmPcrCntSet12;   // 0x2880 : dsm_reg_2880 / Power Manager _ Power Credit Isolation Set 12 Count
    uint32_t powerManagerPowerCreditIsolationSet13CountDsmPwmPcrCntSet13;   // 0x2884 : dsm_reg_2884 / Power Manager _ Power Credit Isolation Set 13 Count
    uint32_t powerManagerPowerCreditIsolationSet14CountDsmPwmPcrCntSet14;   // 0x2888 : dsm_reg_2888 / Power Manager _ Power Credit Isolation Set 14 Count
    uint32_t powerManagerPowerCreditIsolationSet15CountDsmPwmPcrCntSet15;   // 0x288C : dsm_reg_288c / Power Manager _ Power Credit Isolation Set 15 Count
    uint32_t powerManagerPowerCreditIsolationSet16CountDsmPwmPcrCntSet16;   // 0x2890 : dsm_reg_2890 / Power Manager _ Power Credit Isolation Set 16 Count
    uint32_t powerManagerPowerCreditIsolationSet17CountDsmPwmPcrCntSet17;   // 0x2894 : dsm_reg_2894 / Power Manager _ Power Credit Isolation Set 17 Count
    uint32_t powerManagerPowerCreditIsolationSet18CountDsmPwmPcrCntSet18;   // 0x2898 : dsm_reg_2898 / Power Manager _ Power Credit Isolation Set 18 Count
    uint32_t powerManagerPowerCreditIsolationSet19CountDsmPwmPcrCntSet19;   // 0x289C : dsm_reg_289c / Power Manager _ Power Credit Isolation Set 19 Count
    uint32_t powerManagerPowerCreditIsolationSet20CountDsmPwmPcrCntSet20;   // 0x28A0 : dsm_reg_28a0 / Power Manager _ Power Credit Isolation Set 20 Count
    uint32_t powerManagerPowerCreditIsolationSet21CountDsmPwmPcrCntSet21;   // 0x28A4 : dsm_reg_28a4 / Power Manager _ Power Credit Isolation Set 21 Count
    uint32_t powerManagerPowerCreditIsolationSet22CountDsmPwmPcrCntSet22;   // 0x28A8 : dsm_reg_28a8 / Power Manager _ Power Credit Isolation Set 22 Count
    uint32_t powerManagerPowerCreditIsolationSet23CountDsmPwmPcrCntSet23;   // 0x28AC : dsm_reg_28ac / Power Manager _ Power Credit Isolation Set 23 Count
    uint32_t powerManagerPowerCreditIsolationSet24CountDsmPwmPcrCntSet24;   // 0x28B0 : dsm_reg_28b0 / Power Manager _ Power Credit Isolation Set 24 Count
    uint32_t powerManagerPowerCreditIsolationSet25CountDsmPwmPcrCntSet25;   // 0x28B4 : dsm_reg_28b4 / Power Manager _ Power Credit Isolation Set 25 Count
    uint32_t powerManagerPowerCreditIsolationSet26CountDsmPwmPcrCntSet26;   // 0x28B8 : dsm_reg_28b8 / Power Manager _ Power Credit Isolation Set 26 Count
    uint32_t powerManagerPowerCreditIsolationSet27CountDsmPwmPcrCntSet27;   // 0x28BC : dsm_reg_28bc / Power Manager _ Power Credit Isolation Set 27 Count
    uint32_t powerManagerPowerCreditIsolationSet28CountDsmPwmPcrCntSet28;   // 0x28C0 : dsm_reg_28c0 / Power Manager _ Power Credit Isolation Set 28 Count
    uint32_t powerManagerPowerCreditIsolationSet29CountDsmPwmPcrCntSet29;   // 0x28C4 : dsm_reg_28c4 / Power Manager _ Power Credit Isolation Set 29 Count
    uint32_t powerManagerPowerCreditIsolationSet30CountDsmPwmPcrCntSet30;   // 0x28C8 : dsm_reg_28c8 / Power Manager _ Power Credit Isolation Set 30 Count
    uint32_t powerManagerPowerCreditIsolationSet31CountDsmPwmPcrCntSet31;   // 0x28CC : dsm_reg_28cc / Power Manager _ Power Credit Isolation Set 31 Count
    uint32_t powerManagerPowerCreditIsolationSet32CountDsmPwmPcrCntSet32;   // 0x28D0 : dsm_reg_28d0 / Power Manager _ Power Credit Isolation Set 32 Count
    uint32_t powerManagerPowerCreditIsolationSet33CountDsmPwmPcrCntSet33;   // 0x28D4 : dsm_reg_28d4 / Power Manager _ Power Credit Isolation Set 33 Count
    uint32_t powerManagerPowerCreditIsolationSet34CountDsmPwmPcrCntSet34;   // 0x28D8 : dsm_reg_28d8 / Power Manager _ Power Credit Isolation Set 34 Count
    uint32_t powerManagerPowerCreditIsolationSet35CountDsmPwmPcrCntSet35;   // 0x28DC : dsm_reg_28dc / Power Manager _ Power Credit Isolation Set 35 Count
    uint32_t powerManagerPowerCreditIsolationSet36CountDsmPwmPcrCntSet36;   // 0x28E0 : dsm_reg_28e0 / Power Manager _ Power Credit Isolation Set 36 Count
    uint32_t powerManagerPowerCreditIsolationSet37CountDsmPwmPcrCntSet37;   // 0x28E4 : dsm_reg_28e4 / Power Manager _ Power Credit Isolation Set 37 Count
    uint32_t powerManagerPowerCreditIsolationSet38CountDsmPwmPcrCntSet38;   // 0x28E8 : dsm_reg_28e8 / Power Manager _ Power Credit Isolation Set 38 Count
    uint32_t powerManagerPowerCreditIsolationSet39CountDsmPwmPcrCntSet39;   // 0x28EC : dsm_reg_28ec / Power Manager _ Power Credit Isolation Set 39 Count
    uint32_t powerManagerPowerCreditIsolationSet40CountDsmPwmPcrCntSet40;   // 0x28F0 : dsm_reg_28f0 / Power Manager _ Power Credit Isolation Set 40 Count
    uint32_t powerManagerPowerCreditIsolationSet41CountDsmPwmPcrCntSet41;   // 0x28F4 : dsm_reg_28f4 / Power Manager _ Power Credit Isolation Set 41 Count
    uint32_t powerManagerPowerCreditIsolationSet42CountDsmPwmPcrCntSet42;   // 0x28F8 : dsm_reg_28f8 / Power Manager _ Power Credit Isolation Set 42 Count
    uint32_t powerManagerPowerCreditIsolationSet43CountDsmPwmPcrCntSet43;   // 0x28FC : dsm_reg_28fc / Power Manager _ Power Credit Isolation Set 43 Count
    uint32_t powerManagerPowerCreditIsolationSet44CountDsmPwmPcrCntSet44;   // 0x2900 : dsm_reg_2900 / Power Manager _ Power Credit Isolation Set 44 Count
    uint32_t powerManagerPowerCreditIsolationSet45CountDsmPwmPcrCntSet45;   // 0x2904 : dsm_reg_2904 / Power Manager _ Power Credit Isolation Set 45 Count
    uint32_t powerManagerPowerCreditIsolationSet46CountDsmPwmPcrCntSet46;   // 0x2908 : dsm_reg_2908 / Power Manager _ Power Credit Isolation Set 46 Count
    uint32_t powerManagerPowerCreditIsolationSet47CountDsmPwmPcrCntSet47;   // 0x290C : dsm_reg_290c / Power Manager _ Power Credit Isolation Set 47 Count
    uint32_t powerManagerPowerCreditIsolationSet48CountDsmPwmPcrCntSet48;   // 0x2910 : dsm_reg_2910 / Power Manager _ Power Credit Isolation Set 48 Count
    uint32_t powerManagerPowerCreditIsolationSet49CountDsmPwmPcrCntSet49;   // 0x2914 : dsm_reg_2914 / Power Manager _ Power Credit Isolation Set 49 Count
    uint32_t powerManagerPowerCreditIsolationSet50CountDsmPwmPcrCntSet50;   // 0x2918 : dsm_reg_2918 / Power Manager _ Power Credit Isolation Set 50 Count
    uint32_t powerManagerPowerCreditIsolationSet51CountDsmPwmPcrCntSet51;   // 0x291C : dsm_reg_291c / Power Manager _ Power Credit Isolation Set 51 Count
    uint32_t powerManagerPowerCreditIsolationSet52CountDsmPwmPcrCntSet52;   // 0x2920 : dsm_reg_2920 / Power Manager _ Power Credit Isolation Set 52 Count
    uint32_t powerManagerPowerCreditIsolationSet53CountDsmPwmPcrCntSet53;   // 0x2924 : dsm_reg_2924 / Power Manager _ Power Credit Isolation Set 53 Count
    uint32_t powerManagerPowerCreditIsolationSet54CountDsmPwmPcrCntSet54;   // 0x2928 : dsm_reg_2928 / Power Manager _ Power Credit Isolation Set 54 Count
    uint32_t powerManagerPowerCreditIsolationSet55CountDsmPwmPcrCntSet55;   // 0x292C : dsm_reg_292c / Power Manager _ Power Credit Isolation Set 55 Count
    uint32_t powerManagerPowerCreditIsolationSet56CountDsmPwmPcrCntSet56;   // 0x2930 : dsm_reg_2930 / Power Manager _ Power Credit Isolation Set 56 Count
    uint32_t powerManagerPowerCreditIsolationSet57CountDsmPwmPcrCntSet57;   // 0x2934 : dsm_reg_2934 / Power Manager _ Power Credit Isolation Set 57 Count
    uint32_t powerManagerPowerCreditIsolationSet58CountDsmPwmPcrCntSet58;   // 0x2938 : dsm_reg_2938 / Power Manager _ Power Credit Isolation Set 58 Count
    uint32_t powerManagerPowerCreditIsolationSet59CountDsmPwmPcrCntSet59;   // 0x293C : dsm_reg_293c / Power Manager _ Power Credit Isolation Set 59 Count
    uint32_t powerManagerPowerCreditIsolationSet60CountDsmPwmPcrCntSet60;   // 0x2940 : dsm_reg_2940 / Power Manager _ Power Credit Isolation Set 60 Count
    uint32_t powerManagerPowerCreditIsolationSet61CountDsmPwmPcrCntSet61;   // 0x2944 : dsm_reg_2944 / Power Manager _ Power Credit Isolation Set 61 Count
    uint32_t powerManagerPowerCreditIsolationSet62CountDsmPwmPcrCntSet62;   // 0x2948 : dsm_reg_2948 / Power Manager _ Power Credit Isolation Set 62 Count
    uint32_t powerManagerPowerCreditIsolationSet63CountDsmPwmPcrCntSet63;   // 0x294C : dsm_reg_294c / Power Manager _ Power Credit Isolation Set 63 Count
} Dsm_t;

COMPILE_ASSERT(offsetof(Dsm_t,dsmTopControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmCfg)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,rowIncrementDsmFdesRraIncVal)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAvailableCounterCfg)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAvailableCounterUsageCountMonitor)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescManagerCfg)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescManagerSkipFifoThrCfg)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescManagerSkipTimerDsmSdmFlsTml)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmSqpIntrStatus)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmSqpIntrStatusQueueErrorMask)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmCqpIntrStatusQueueError)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmCqpIntrStatusQueueErrorMask)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmIntfCfg)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryCitStartAddressLowDsmAimBaddrCitLow)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryCitStartAddressHigh)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryAttStartAddressLowDsmAimBaddrAttLow)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryAttStartAddressHigh)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryEctStartAddressLowDsmAimBaddrEctLow)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryEctStartAddressHigh)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemorySizeCfg)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,interactionQueueGlobalCfg)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackCfg)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackControl)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo70AssociatedCqId)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo118AssociatedCqId)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo70Weight)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo118Weight)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo0BaseAddressLowDsmSqpBaddrFdes0)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo1BaseAddressLowDsmSqpBaddrFdes1)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo2BaseAddressLowDsmSqpBaddrFdes2)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo3BaseAddressLowDsmSqpBaddrFdes3)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo4BaseAddressLowDsmSqpBaddrFdes4)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo5BaseAddressLowDsmSqpBaddrFdes5)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo6BaseAddressLowDsmSqpBaddrFdes6)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo7BaseAddressLowDsmSqpBaddrFdes7)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo8BaseAddressLowDsmSqpBaddrFdes8)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo9BaseAddressLowDsmSqpBaddrFdes9)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo10BaseAddressLowDsmSqpBaddrFdes10)==0x170,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo11BaseAddressLowDsmSqpBaddrFdes11)==0x178,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo0QueueSizeLowDsmSqpSizeFdes0)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo1QueueSizeLowDsmSqpSizeFdes1)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo2QueueSizeLowDsmSqpSizeFdes2)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo3QueueSizeLowDsmSqpSizeFdes3)==0x198,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo4QueueSizeLowDsmSqpSizeFdes4)==0x1A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo5QueueSizeLowDsmSqpSizeFdes5)==0x1A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo6QueueSizeLowDsmSqpSizeFdes6)==0x1B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo7QueueSizeLowDsmSqpSizeFdes7)==0x1B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo8QueueSizeLowDsmSqpSizeFdes8)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo9QueueSizeLowDsmSqpSizeFdes9)==0x1C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo10QueueSizeLowDsmSqpSizeFdes10)==0x1D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo11QueueSizeLowDsmSqpSizeFdes11)==0x1D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo0WritePointerDsmSqpWptrFdes0)==0x1E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo0ReadPointerDsmSqpRptrFdes0)==0x1E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo1WritePointerDsmSqpWptrFdes1)==0x1E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo1ReadPointerDsmSqpRptrFdes1)==0x1EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo2WritePointerDsmSqpWptrFdes2)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo2ReadPointerDsmSqpRptrFdes2)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo3WritePointerDsmSqpWptrFdes3)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo3ReadPointerDsmSqpRptrFdes3)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo4WritePointerDsmSqpWptrFdes4)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo4ReadPointerDsmSqpRptrFdes4)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo5WritePointerDsmSqpWptrFdes5)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo5ReadPointerDsmSqpRptrFdes5)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo6WritePointerDsmSqpWptrFdes6)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo6ReadPointerDsmSqpRptrFdes6)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo7WritePointerDsmSqpWptrFdes7)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo7ReadPointerDsmSqpRptrFdes7)==0x21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo8WritePointerDsmSqpWptrFdes8)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo8ReadPointerDsmSqpRptrFdes8)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo9WritePointerDsmSqpWptrFdes9)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo9ReadPointerDsmSqpRptrFdes9)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo10WritePointerDsmSqpWptrFdes10)==0x230,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo10ReadPointerDsmSqpRptrFdes10)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo11WritePointerDsmSqpWptrFdes11)==0x238,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo11ReadPointerDsmSqpRptrFdes11)==0x23C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo0EntryNumberCfgDsmSqpVcntFdes0)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo1EntryNumberCfgDsmSqpVcntFdes1)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo2EntryNumberCfgDsmSqpVcntFdes2)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo3EntryNumberCfgDsmSqpVcntFdes3)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo4EntryNumberCfgDsmSqpVcntFdes4)==0x250,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo5EntryNumberCfgDsmSqpVcntFdes5)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo6EntryNumberCfgDsmSqpVcntFdes6)==0x258,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo7EntryNumberCfgDsmSqpVcntFdes7)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo8EntryNumberCfgDsmSqpVcntFdes8)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo9EntryNumberCfgDsmSqpVcntFdes9)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo10EntryNumberCfgDsmSqpVcntFdes10)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqDescFifo11EntryNumberCfgDsmSqpVcntFdes11)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo0BaseAddressLowDsmSqpBaddrAuxd0)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo1BaseAddressLowDsmSqpBaddrAuxd1)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo2BaseAddressLowDsmSqpBaddrAuxd2)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo3BaseAddressLowDsmSqpBaddrAuxd3)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo4BaseAddressLowDsmSqpBaddrAuxd4)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo5BaseAddressLowDsmSqpBaddrAuxd5)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo6BaseAddressLowDsmSqpBaddrAuxd6)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo7BaseAddressLowDsmSqpBaddrAuxd7)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo8BaseAddressLowDsmSqpBaddrAuxd8)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo9BaseAddressLowDsmSqpBaddrAuxd9)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo10BaseAddressLowDsmSqpBaddrAuxd10)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo11BaseAddressLowDsmSqpBaddrAuxd11)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo0QueueSizeLowDsmSqpSizeAuxd0)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo1QueueSizeLowDsmSqpSizeAuxd1)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo2QueueSizeLowDsmSqpSizeAuxd2)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo3QueueSizeLowDsmSqpSizeAuxd3)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo4QueueSizeLowDsmSqpSizeAuxd4)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo5QueueSizeLowDsmSqpSizeAuxd5)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo6QueueSizeLowDsmSqpSizeAuxd6)==0x390,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo7QueueSizeLowDsmSqpSizeAuxd7)==0x398,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo8QueueSizeLowDsmSqpSizeAuxd8)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo9QueueSizeLowDsmSqpSizeAuxd9)==0x3A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo10QueueSizeLowDsmSqpSizeAuxd10)==0x3B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo11QueueSizeLowDsmSqpSizeAuxd11)==0x3B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo0WritePointerDsmSqpWptrAuxd0)==0x3C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo0ReadPointerDsmSqpRptrAuxd0)==0x3C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo1WritePointerDsmSqpWptrAuxd1)==0x3C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo1ReadPointerDsmSqpRptrAuxd1)==0x3CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo2WritePointerDsmSqpWptrAuxd2)==0x3D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo2ReadPointerDsmSqpRptrAuxd2)==0x3D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo3WritePointerDsmSqpWptrAuxd3)==0x3D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo3ReadPointerDsmSqpRptrAuxd3)==0x3DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo4WritePointerDsmSqpWptrAuxd4)==0x3E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo4ReadPointerDsmSqpRptrAuxd4)==0x3E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo5WritePointerDsmSqpWptrAuxd5)==0x3E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo5ReadPointerDsmSqpRptrAuxd5)==0x3EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo6WritePointerDsmSqpWptrAuxd6)==0x3F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo6ReadPointerDsmSqpRptrAuxd6)==0x3F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo7WritePointerDsmSqpWptrAuxd7)==0x3F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo7ReadPointerDsmSqpRptrAuxd7)==0x3FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo8WritePointerDsmSqpWptrAuxd8)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo8ReadPointerDsmSqpRptrAuxd8)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo9WritePointerDsmSqpWptrAuxd9)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo9ReadPointerDsmSqpRptrAuxd9)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo10WritePointerDsmSqpWptrAuxd10)==0x410,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo10ReadPointerDsmSqpRptrAuxd10)==0x414,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo11WritePointerDsmSqpWptrAuxd11)==0x418,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxFifo11ReadPointerDsmSqpRptrAuxd11)==0x41C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxDataMask1DsmSqpCmpMaskAuxd1)==0x420,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxDataMask2DsmSqpCmpMaskAuxd2)==0x424,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqAuxDataMask3DsmSqpCmpMaskAuxd3)==0x428,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo0BaseAddressLowDsmSqpBaddrLbad0)==0x4A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo1BaseAddressLowDsmSqpBaddrLbad1)==0x4A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo2BaseAddressLowDsmSqpBaddrLbad2)==0x4B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo3BaseAddressLowDsmSqpBaddrLbad3)==0x4B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo4BaseAddressLowDsmSqpBaddrLbad4)==0x4C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo5BaseAddressLowDsmSqpBaddrLbad5)==0x4C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo6BaseAddressLowDsmSqpBaddrLbad6)==0x4D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo7BaseAddressLowDsmSqpBaddrLbad7)==0x4D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo8BaseAddressLowDsmSqpBaddrLbad8)==0x4E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo9BaseAddressLowDsmSqpBaddrLbad9)==0x4E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo10BaseAddressLowDsmSqpBaddrLbad10)==0x4F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo11BaseAddressLowDsmSqpBaddrLbad11)==0x4F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo0QueueSizeLowDsmSqpSizeLbad0)==0x500,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo1QueueSizeLowDsmSqpSizeLbad1)==0x508,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo2QueueSizeLowDsmSqpSizeLbad2)==0x510,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo3QueueSizeLowDsmSqpSizeLbad3)==0x518,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo4QueueSizeLowDsmSqpSizeLbad4)==0x520,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo5QueueSizeLowDsmSqpSizeLbad5)==0x528,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo6QueueSizeLowDsmSqpSizeLbad6)==0x530,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo7QueueSizeLowDsmSqpSizeLbad7)==0x538,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo8QueueSizeLowDsmSqpSizeLbad8)==0x540,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo9QueueSizeLowDsmSqpSizeLbad9)==0x548,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo10QueueSizeLowDsmSqpSizeLbad10)==0x550,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo11QueueSizeLowDsmSqpSizeLbad11)==0x558,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo0WritePointerDsmSqpWptrLbad0)==0x560,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo0ReadPointerDsmSqpRptrLbad0)==0x564,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo1WritePointerDsmSqpWptrLbad1)==0x568,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo1ReadPointerDsmSqpRptrLbad1)==0x56C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo2WritePointerDsmSqpWptrLbad2)==0x570,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo2ReadPointerDsmSqpRptrLbad2)==0x574,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo3WritePointerDsmSqpWptrLbad3)==0x578,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo3ReadPointerDsmSqpRptrLbad3)==0x57C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo4WritePointerDsmSqpWptrLbad4)==0x580,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo4ReadPointerDsmSqpRptrLbad4)==0x584,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo5WritePointerDsmSqpWptrLbad5)==0x588,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo5ReadPointerDsmSqpRptrLbad5)==0x58C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo6WritePointerDsmSqpWptrLbad6)==0x590,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo6ReadPointerDsmSqpRptrLbad6)==0x594,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo7WritePointerDsmSqpWptrLbad7)==0x598,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo7ReadPointerDsmSqpRptrLbad7)==0x59C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo8WritePointerDsmSqpWptrLbad8)==0x5A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo8ReadPointerDsmSqpRptrLbad8)==0x5A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo9WritePointerDsmSqpWptrLbad9)==0x5A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo9ReadPointerDsmSqpRptrLbad9)==0x5AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo10WritePointerDsmSqpWptrLbad10)==0x5B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo10ReadPointerDsmSqpRptrLbad10)==0x5B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo11WritePointerDsmSqpWptrLbad11)==0x5B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqHlbaCompareFifo11ReadPointerDsmSqpRptrLbad11)==0x5BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo0BaseAddressLowDsmSqpBaddrEcfg0)==0x620,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo1BaseAddressLowDsmSqpBaddrEcfg1)==0x628,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo2BaseAddressLowDsmSqpBaddrEcfg2)==0x630,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo3BaseAddressLowDsmSqpBaddrEcfg3)==0x638,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo4BaseAddressLowDsmSqpBaddrEcfg4)==0x640,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo5BaseAddressLowDsmSqpBaddrEcfg5)==0x648,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo6BaseAddressLowDsmSqpBaddrEcfg6)==0x650,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo7BaseAddressLowDsmSqpBaddrEcfg7)==0x658,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo8BaseAddressLowDsmSqpBaddrEcfg8)==0x660,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo9BaseAddressLowDsmSqpBaddrEcfg9)==0x668,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo10BaseAddressLowDsmSqpBaddrEcfg10)==0x670,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo11BaseAddressLowDsmSqpBaddrEcfg11)==0x678,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo0QueueSizeLowDsmSqpSizeEcfg0)==0x680,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo1QueueSizeLowDsmSqpSizeEcfg1)==0x688,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo2QueueSizeLowDsmSqpSizeEcfg2)==0x690,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo3QueueSizeLowDsmSqpSizeEcfg3)==0x698,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo4QueueSizeLowDsmSqpSizeEcfg4)==0x6A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo5QueueSizeLowDsmSqpSizeEcfg5)==0x6A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo6QueueSizeLowDsmSqpSizeEcfg6)==0x6B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo7QueueSizeLowDsmSqpSizeEcfg7)==0x6B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo8QueueSizeLowDsmSqpSizeEcfg8)==0x6C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo9QueueSizeLowDsmSqpSizeEcfg9)==0x6C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo10QueueSizeLowDsmSqpSizeEcfg10)==0x6D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo11QueueSizeLowDsmSqpSizeEcfg11)==0x6D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo0WritePointerDsmSqpWptrEcfg0)==0x6E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo0ReadPointerDsmSqpRptrEcfg0)==0x6E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo1WritePointerDsmSqpWptrEcfg1)==0x6E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo1ReadPointerDsmSqpRptrEcfg1)==0x6EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo2WritePointerDsmSqpWptrEcfg2)==0x6F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo2ReadPointerDsmSqpRptrEcfg2)==0x6F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo3WritePointerDsmSqpWptrEcfg3)==0x6F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo3ReadPointerDsmSqpRptrEcfg3)==0x6FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo4WritePointerDsmSqpWptrEcfg4)==0x700,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo4ReadPointerDsmSqpRptrEcfg4)==0x704,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo5WritePointerDsmSqpWptrEcfg5)==0x708,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo5ReadPointerDsmSqpRptrEcfg5)==0x70C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo6WritePointerDsmSqpWptrEcfg6)==0x710,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo6ReadPointerDsmSqpRptrEcfg6)==0x714,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo7WritePointerDsmSqpWptrEcfg7)==0x718,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo7ReadPointerDsmSqpRptrEcfg7)==0x71C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo8WritePointerDsmSqpWptrEcfg8)==0x720,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo8ReadPointerDsmSqpRptrEcfg8)==0x724,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo9WritePointerDsmSqpWptrEcfg9)==0x728,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo9ReadPointerDsmSqpRptrEcfg9)==0x72C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo10WritePointerDsmSqpWptrEcfg10)==0x730,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo10ReadPointerDsmSqpRptrEcfg10)==0x734,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo11WritePointerDsmSqpWptrEcfg11)==0x738,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqEcCfgFifo11ReadPointerDsmSqpRptrEcfg11)==0x73C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackThrForTriggeringDescFifoPointerPosting)==0x760,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackThrForTriggeringAuxliaryDataPointerPosting)==0x764,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackThrForTriggeringHlbaDataPointerPosting)==0x768,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackThrForTriggeringEcCfgPointerPosting)==0x76C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,sqPackTickTimerSelectForTriggeringPointerPosting)==0x770,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackCfg1)==0x7F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackControl)==0x7F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo0BaseAddressLowDsmCqpBaddrTrkc0)==0x800,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo1BaseAddressLowDsmCqpBaddrTrkc1)==0x808,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo2BaseAddressLowDsmCqpBaddrTrkc2)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo3BaseAddressLowDsmCqpBaddrTrkc3)==0x818,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo4BaseAddressLowDsmCqpBaddrTrkc4)==0x820,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo5BaseAddressLowDsmCqpBaddrTrkc5)==0x828,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo6BaseAddressLowDsmCqpBaddrTrkc6)==0x830,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo7BaseAddressLowDsmCqpBaddrTrkc7)==0x838,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo8BaseAddressLowDsmCqpBaddrTrkc8)==0x840,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo9BaseAddressLowDsmCqpBaddrTrkc9)==0x848,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo10BaseAddressLowDsmCqpBaddrTrkc10)==0x850,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo11BaseAddressLowDsmCqpBaddrTrkc11)==0x858,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo0QueueSizeLowDsmCqpSizeTrkc0)==0x860,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo1QueueSizeLowDsmCqpSizeTrkc1)==0x868,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo2QueueSizeLowDsmCqpSizeTrkc2)==0x870,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo3QueueSizeLowDsmCqpSizeTrkc3)==0x878,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo4QueueSizeLowDsmCqpSizeTrkc4)==0x880,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo5QueueSizeLowDsmCqpSizeTrkc5)==0x888,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo6QueueSizeLowDsmCqpSizeTrkc6)==0x890,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo7QueueSizeLowDsmCqpSizeTrkc7)==0x898,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo8QueueSizeLowDsmCqpSizeTrkc8)==0x8A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo9QueueSizeLowDsmCqpSizeTrkc9)==0x8A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo10QueueSizeLowDsmCqpSizeTrkc10)==0x8B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo11QueueSizeLowDsmCqpSizeTrkc11)==0x8B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo0WritePointerDsmCqpWptrTrkc0)==0x920,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo0ReadPointerDsmCqpRptrTrkc0)==0x924,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo1WritePointerDsmCqpWptrTrkc1)==0x928,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo1ReadPointerDsmCqpRptrTrkc1)==0x92C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo2WritePointerDsmCqpWptrTrkc2)==0x930,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo2ReadPointerDsmCqpRptrTrkc2)==0x934,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo3WritePointerDsmCqpWptrTrkc3)==0x938,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo3ReadPointerDsmCqpRptrTrkc3)==0x93C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo4WritePointerDsmCqpWptrTrkc4)==0x940,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo4ReadPointerDsmCqpRptrTrkc4)==0x944,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo5WritePointerDsmCqpWptrTrkc5)==0x948,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo5ReadPointerDsmCqpRptrTrkc5)==0x94C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo6WritePointerDsmCqpWptrTrkc6)==0x950,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo6ReadPointerDsmCqpRptrTrkc6)==0x954,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo7WritePointerDsmCqpWptrTrkc7)==0x958,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo7ReadPointerDsmCqpRptrTrkc7)==0x95C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo8WritePointerDsmCqpWptrTrkc8)==0x960,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo8ReadPointerDsmCqpRptrTrkc8)==0x964,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo9WritePointerDsmCqpWptrTrkc9)==0x968,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo9ReadPointerDsmCqpRptrTrkc9)==0x96C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo10WritePointerDsmCqpWptrTrkc10)==0x970,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo10ReadPointerDsmCqpRptrTrkc10)==0x974,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo11WritePointerDsmCqpWptrTrkc11)==0x978,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifo11ReadPointerDsmCqpRptrTrkc11)==0x97C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo0BaseAddressLowDsmCqpBaddrErrm0)==0xA00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo1BaseAddressLowDsmCqpBaddrErrm1)==0xA08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo2BaseAddressLowDsmCqpBaddrErrm2)==0xA10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo3BaseAddressLowDsmCqpBaddrErrm3)==0xA18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo4BaseAddressLowDsmCqpBaddrErrm4)==0xA20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo5BaseAddressLowDsmCqpBaddrErrm5)==0xA28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo6BaseAddressLowDsmCqpBaddrErrm6)==0xA30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo7BaseAddressLowDsmCqpBaddrErrm7)==0xA38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo8BaseAddressLowDsmCqpBaddrErrm8)==0xA40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo9BaseAddressLowDsmCqpBaddrErrm9)==0xA48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo10BaseAddressLowDsmCqpBaddrErrm10)==0xA50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo11BaseAddressLowDsmCqpBaddrErrm11)==0xA58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo0QueueSizeLowDsmCqpSizeErrm0)==0xA60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo1QueueSizeLowDsmCqpSizeErrm1)==0xA68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo2QueueSizeLowDsmCqpSizeErrm2)==0xA70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo3QueueSizeLowDsmCqpSizeErrm3)==0xA78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo4QueueSizeLowDsmCqpSizeErrm4)==0xA80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo5QueueSizeLowDsmCqpSizeErrm5)==0xA88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo6QueueSizeLowDsmCqpSizeErrm6)==0xA90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo7QueueSizeLowDsmCqpSizeErrm7)==0xA98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo8QueueSizeLowDsmCqpSizeErrm8)==0xAA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo9QueueSizeLowDsmCqpSizeErrm9)==0xAA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo10QueueSizeLowDsmCqpSizeErrm10)==0xAB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo11QueueSizeLowDsmCqpSizeErrm11)==0xAB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo0WritePointerDsmCqpWptrErrm0)==0xB20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo0ReadPointerDsmCqpRptrErrm0)==0xB24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo1WritePointerDsmCqpWptrErrm1)==0xB28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo1ReadPointerDsmCqpRptrErrm1)==0xB2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo2WritePointerDsmCqpWptrErrm2)==0xB30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo2ReadPointerDsmCqpRptrErrm2)==0xB34,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo3WritePointerDsmCqpWptrErrm3)==0xB38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo3ReadPointerDsmCqpRptrErrm3)==0xB3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo4WritePointerDsmCqpWptrErrm4)==0xB40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo4ReadPointerDsmCqpRptrErrm4)==0xB44,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo5WritePointerDsmCqpWptrErrm5)==0xB48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo5ReadPointerDsmCqpRptrErrm5)==0xB4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo6WritePointerDsmCqpWptrErrm6)==0xB50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo6ReadPointerDsmCqpRptrErrm6)==0xB54,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo7WritePointerDsmCqpWptrErrm7)==0xB58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo7ReadPointerDsmCqpRptrErrm7)==0xB5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo8WritePointerDsmCqpWptrErrm8)==0xB60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo8ReadPointerDsmCqpRptrErrm8)==0xB64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo9WritePointerDsmCqpWptrErrm9)==0xB68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo9ReadPointerDsmCqpRptrErrm9)==0xB6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo10WritePointerDsmCqpWptrErrm10)==0xB70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo10ReadPointerDsmCqpRptrErrm10)==0xB74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo11WritePointerDsmCqpWptrErrm11)==0xB78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifo11ReadPointerDsmCqpRptrErrm11)==0xB7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo0BaseAddressLowDsmCqpBaddrNoti0)==0xC00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo1BaseAddressLowDsmCqpBaddrNoti1)==0xC08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo2BaseAddressLowDsmCqpBaddrNoti2)==0xC10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo3BaseAddressLowDsmCqpBaddrNoti3)==0xC18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo4BaseAddressLowDsmCqpBaddrNoti4)==0xC20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo5BaseAddressLowDsmCqpBaddrNoti5)==0xC28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo6BaseAddressLowDsmCqpBaddrNoti6)==0xC30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo7BaseAddressLowDsmCqpBaddrNoti7)==0xC38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo8BaseAddressLowDsmCqpBaddrNoti8)==0xC40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo9BaseAddressLowDsmCqpBaddrNoti9)==0xC48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo10BaseAddressLowDsmCqpBaddrNoti10)==0xC50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo11BaseAddressLowDsmCqpBaddrNoti11)==0xC58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo0QueueSizeLowDsmCqpSizeNoti0)==0xC60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo1QueueSizeLowDsmCqpSizeNoti1)==0xC68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo2QueueSizeLowDsmCqpSizeNoti2)==0xC70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo3QueueSizeLowDsmCqpSizeNoti3)==0xC78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo4QueueSizeLowDsmCqpSizeNoti4)==0xC80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo5QueueSizeLowDsmCqpSizeNoti5)==0xC88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo6QueueSizeLowDsmCqpSizeNoti6)==0xC90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo7QueueSizeLowDsmCqpSizeNoti7)==0xC98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo8QueueSizeLowDsmCqpSizeNoti8)==0xCA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo9QueueSizeLowDsmCqpSizeNoti9)==0xCA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo10QueueSizeLowDsmCqpSizeNoti10)==0xCB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo11QueueSizeLowDsmCqpSizeNoti11)==0xCB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo0WritePointerDsmCqpWptrNoti0)==0xD20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo0ReadPointerDsmCqpRptrNoti0)==0xD24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo1WritePointerDsmCqpWptrNoti1)==0xD28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo1ReadPointerDsmCqpRptrNoti1)==0xD2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo2WritePointerDsmCqpWptrNoti2)==0xD30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo2ReadPointerDsmCqpRptrNoti2)==0xD34,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo3WritePointerDsmCqpWptrNoti3)==0xD38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo3ReadPointerDsmCqpRptrNoti3)==0xD3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo4WritePointerDsmCqpWptrNoti4)==0xD40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo4ReadPointerDsmCqpRptrNoti4)==0xD44,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo5WritePointerDsmCqpWptrNoti5)==0xD48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo5ReadPointerDsmCqpRptrNoti5)==0xD4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo6WritePointerDsmCqpWptrNoti6)==0xD50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo6ReadPointerDsmCqpRptrNoti6)==0xD54,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo7WritePointerDsmCqpWptrNoti7)==0xD58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo7ReadPointerDsmCqpRptrNoti7)==0xD5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo8WritePointerDsmCqpWptrNoti8)==0xD60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo8ReadPointerDsmCqpRptrNoti8)==0xD64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo9WritePointerDsmCqpWptrNoti9)==0xD68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo9ReadPointerDsmCqpRptrNoti9)==0xD6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo10WritePointerDsmCqpWptrNoti10)==0xD70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo10ReadPointerDsmCqpRptrNoti10)==0xD74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo11WritePointerDsmCqpWptrNoti11)==0xD78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifo11ReadPointerDsmCqpRptrNoti11)==0xD7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo0BaseAddressLowDsmCqpBaddrAdmd0)==0xE00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo1BaseAddressLowDsmCqpBaddrAdmd1)==0xE08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo2BaseAddressLowDsmCqpBaddrAdmd2)==0xE10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo3BaseAddressLowDsmCqpBaddrAdmd3)==0xE18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo4BaseAddressLowDsmCqpBaddrAdmd4)==0xE20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo5BaseAddressLowDsmCqpBaddrAdmd5)==0xE28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo6BaseAddressLowDsmCqpBaddrAdmd6)==0xE30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo7BaseAddressLowDsmCqpBaddrAdmd7)==0xE38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo8BaseAddressLowDsmCqpBaddrAdmd8)==0xE40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo9BaseAddressLowDsmCqpBaddrAdmd9)==0xE48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo10BaseAddressLowDsmCqpBaddrAdmd10)==0xE50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo11BaseAddressLowDsmCqpBaddrAdmd11)==0xE58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo0QueueSizeLowDsmCqpSizeAdmd0)==0xE60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo1QueueSizeLowDsmCqpSizeAdmd1)==0xE68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo2QueueSizeLowDsmCqpSizeAdmd2)==0xE70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo3QueueSizeLowDsmCqpSizeAdmd3)==0xE78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo4QueueSizeLowDsmCqpSizeAdmd4)==0xE80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo5QueueSizeLowDsmCqpSizeAdmd5)==0xE88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo6QueueSizeLowDsmCqpSizeAdmd6)==0xE90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo7QueueSizeLowDsmCqpSizeAdmd7)==0xE98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo8QueueSizeLowDsmCqpSizeAdmd8)==0xEA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo9QueueSizeLowDsmCqpSizeAdmd9)==0xEA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo10QueueSizeLowDsmCqpSizeAdmd10)==0xEB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo11QueueSizeLowDsmCqpSizeAdmd11)==0xEB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo0WritePointerDsmCqpWptrAdmd0)==0xEC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo0ReadPointerDsmCqpRptrAdmd0)==0xEC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo1WritePointerDsmCqpWptrAdmd1)==0xEC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo1ReadPointerDsmCqpRptrAdmd1)==0xECC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo2WritePointerDsmCqpWptrAdmd2)==0xED0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo2ReadPointerDsmCqpRptrAdmd2)==0xED4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo3WritePointerDsmCqpWptrAdmd3)==0xED8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo3ReadPointerDsmCqpRptrAdmd3)==0xEDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo4WritePointerDsmCqpWptrAdmd4)==0xEE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo4ReadPointerDsmCqpRptrAdmd4)==0xEE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo5WritePointerDsmCqpWptrAdmd5)==0xEE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo5ReadPointerDsmCqpRptrAdmd5)==0xEEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo6WritePointerDsmCqpWptrAdmd6)==0xEF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo6ReadPointerDsmCqpRptrAdmd6)==0xEF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo7WritePointerDsmCqpWptrAdmd7)==0xEF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo7ReadPointerDsmCqpRptrAdmd7)==0xEFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo8WritePointerDsmCqpWptrAdmd8)==0xF00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo8ReadPointerDsmCqpRptrAdmd8)==0xF04,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo9WritePointerDsmCqpWptrAdmd9)==0xF08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo9ReadPointerDsmCqpRptrAdmd9)==0xF0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo10WritePointerDsmCqpWptrAdmd10)==0xF10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo10ReadPointerDsmCqpRptrAdmd10)==0xF14,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo11WritePointerDsmCqpWptrAdmd11)==0xF18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAdminDataFifo11ReadPointerDsmCqpRptrAdmd11)==0xF1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo0BaseAddressLowDsmCqpBaddrAuxd0)==0xF20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo1BaseAddressLowDsmCqpBaddrAuxd1)==0xF28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo2BaseAddressLowDsmCqpBaddrAuxd2)==0xF30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo3BaseAddressLowDsmCqpBaddrAuxd3)==0xF38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo4BaseAddressLowDsmCqpBaddrAuxd4)==0xF40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo5BaseAddressLowDsmCqpBaddrAuxd5)==0xF48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo6BaseAddressLowDsmCqpBaddrAuxd6)==0xF50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo7BaseAddressLowDsmCqpBaddrAuxd7)==0xF58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo8BaseAddressLowDsmCqpBaddrAuxd8)==0xF60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo9BaseAddressLowDsmCqpBaddrAuxd9)==0xF68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo10BaseAddressLowDsmCqpBaddrAuxd10)==0xF70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo11BaseAddressLowDsmCqpBaddrAuxd11)==0xF78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo0QueueSizeLowDsmCqpSizeAuxd0)==0xF80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo1QueueSizeLowDsmCqpSizeAuxd1)==0xF88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo2QueueSizeLowDsmCqpSizeAuxd2)==0xF90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo3QueueSizeLowDsmCqpSizeAuxd3)==0xF98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo4QueueSizeLowDsmCqpSizeAuxd4)==0xFA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo5QueueSizeLowDsmCqpSizeAuxd5)==0xFA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo6QueueSizeLowDsmCqpSizeAuxd6)==0xFB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo7QueueSizeLowDsmCqpSizeAuxd7)==0xFB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo8QueueSizeLowDsmCqpSizeAuxd8)==0xFC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo9QueueSizeLowDsmCqpSizeAuxd9)==0xFC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo10QueueSizeLowDsmCqpSizeAuxd10)==0xFD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo11QueueSizeLowDsmCqpSizeAuxd11)==0xFD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo0WritePointerDsmCqpWptrAuxd0)==0xFE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo0ReadPointerDsmCqpRptrAuxd0)==0xFE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo1WritePointerDsmCqpWptrAuxd1)==0xFE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo1ReadPointerDsmCqpRptrAuxd1)==0xFEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo2WritePointerDsmCqpWptrAuxd2)==0xFF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo2ReadPointerDsmCqpRptrAuxd2)==0xFF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo3WritePointerDsmCqpWptrAuxd3)==0xFF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo3ReadPointerDsmCqpRptrAuxd3)==0xFFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo4WritePointerDsmCqpWptrAuxd4)==0x1000,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo4ReadPointerDsmCqpRptrAuxd4)==0x1004,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo5WritePointerDsmCqpWptrAuxd5)==0x1008,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo5ReadPointerDsmCqpRptrAuxd5)==0x100C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo6WritePointerDsmCqpWptrAuxd6)==0x1010,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo6ReadPointerDsmCqpRptrAuxd6)==0x1014,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo7WritePointerDsmCqpWptrAuxd7)==0x1018,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo7ReadPointerDsmCqpRptrAuxd7)==0x101C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo8WritePointerDsmCqpWptrAuxd8)==0x1020,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo8ReadPointerDsmCqpRptrAuxd8)==0x1024,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo9WritePointerDsmCqpWptrAuxd9)==0x1028,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo9ReadPointerDsmCqpRptrAuxd9)==0x102C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo10WritePointerDsmCqpWptrAuxd10)==0x1030,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo10ReadPointerDsmCqpRptrAuxd10)==0x1034,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo11WritePointerDsmCqpWptrAuxd11)==0x1038,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqAuxExtractFifo11ReadPointerDsmCqpRptrAuxd11)==0x103C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifoEntryThr)==0x1100,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifoEntryThr)==0x1104,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifoEntryThr)==0x1108,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqTrackCompleteFifoTickTimerSelect)==0x1118,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqErrorFifoTickTimerSelect)==0x111C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqNotifFifoTickTimerSelect)==0x1120,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackThrForTriggeringTrackCompleteFifoPointerPosting)==0x1130,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackThrForTriggeringAuxExtractFifoPointerPosting)==0x1134,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackThrForTriggeringAdminDataFifoPointerPosting)==0x1138,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackThrForTriggeringNotifFifoPointerPosting)==0x113C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackThrForTriggeringErrorFifoPointerPosting)==0x1140,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackTickTimerSelectForTriggeringPointerPosting)==0x1150,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,cqPackQueueErrorVector)==0x1160,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,trackCqDataRegisterReportingDsmCqpRrmDataTrkcData)==0x1400,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow0DsmCqpRrmDataErrm0)==0x1404,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow1DsmCqpRrmDataErrm1)==0x1408,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow2DsmCqpRrmDataErrm2)==0x140C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow3DsmCqpRrmDataErrm3)==0x1410,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow4DsmCqpRrmDataErrm4)==0x1414,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,errorQueueDataRegisterReportingRow5DsmCqpRrmDataErrm5)==0x1418,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescMemoryPowerControl)==0x19FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescMemoryControls)==0x1A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescMemoryDataLowDsmMemSkipMemCpuAccDataLow)==0x1A04,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescMemoryDataHigh)==0x1A08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,raidBufferIdMemoryControls)==0x1A10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,raidFlowCtrlRaidBlockingCtrlWriteDataToTheTable)==0x1A14,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,raidFlowCtrlRaidBlockingCtrlReadDataFromTheTable)==0x1A18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,raidFlowCtrlRaidBlockingCtrlCommandRegister)==0x1A1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,raidFlowCtrlRaidBlockingCtrlStatusRegister)==0x1A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dabAxiReadCfg)==0x1A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dabAxiWriteCfg)==0x1A44,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,axiReadErrorStatus)==0x1A50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,axiWriteErrorStatus)==0x1A54,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipStatisticMemoryPowerControl)==0x1A5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipStatisticMemoryControls)==0x1A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipStatisticMemoryData)==0x1A64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,trackAuMemoryPowerControls)==0x1A6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,trackAuMemoryControls)==0x1A70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,trackAuMemoryDataLow)==0x1A74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb)==0x1AD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel0CfgDsmPwmMaxPcrCh0)==0x1AD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel1CfgDsmPwmMaxPcrCh1)==0x1AD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel2CfgDsmPwmMaxPcrCh2)==0x1ADC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel3CfgDsmPwmMaxPcrCh3)==0x1AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel4CfgDsmPwmMaxPcrCh4)==0x1AE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel5CfgDsmPwmMaxPcrCh5)==0x1AE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel6CfgDsmPwmMaxPcrCh6)==0x1AEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel7CfgDsmPwmMaxPcrCh7)==0x1AF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel8CfgDsmPwmMaxPcrCh8)==0x1AF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel9CfgDsmPwmMaxPcrCh9)==0x1AF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel10CfgDsmPwmMaxPcrCh10)==0x1AFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel11CfgDsmPwmMaxPcrCh11)==0x1B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel12CfgDsmPwmMaxPcrCh12)==0x1B04,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel13CfgDsmPwmMaxPcrCh13)==0x1B08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel14CfgDsmPwmMaxPcrCh14)==0x1B0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditChannel15CfgDsmPwmMaxPcrCh15)==0x1B10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0)==0x1B14,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet1CfgDsmPwmMaxPcrSet1)==0x1B18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet2CfgDsmPwmMaxPcrSet2)==0x1B1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet3CfgDsmPwmMaxPcrSet3)==0x1B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet4CfgDsmPwmMaxPcrSet4)==0x1B24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet5CfgDsmPwmMaxPcrSet5)==0x1B28,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet6CfgDsmPwmMaxPcrSet6)==0x1B2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet7CfgDsmPwmMaxPcrSet7)==0x1B30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet8CfgDsmPwmMaxPcrSet8)==0x1B34,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet9CfgDsmPwmMaxPcrSet9)==0x1B38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet10CfgDsmPwmMaxPcrSet10)==0x1B3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet11CfgDsmPwmMaxPcrSet11)==0x1B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet12CfgDsmPwmMaxPcrSet12)==0x1B44,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet13CfgDsmPwmMaxPcrSet13)==0x1B48,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet14CfgDsmPwmMaxPcrSet14)==0x1B4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet15CfgDsmPwmMaxPcrSet15)==0x1B50,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet16CfgDsmPwmMaxPcrSet16)==0x1B54,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet17CfgDsmPwmMaxPcrSet17)==0x1B58,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet18CfgDsmPwmMaxPcrSet18)==0x1B5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet19CfgDsmPwmMaxPcrSet19)==0x1B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet20CfgDsmPwmMaxPcrSet20)==0x1B64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet21CfgDsmPwmMaxPcrSet21)==0x1B68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet22CfgDsmPwmMaxPcrSet22)==0x1B6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet23CfgDsmPwmMaxPcrSet23)==0x1B70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet24CfgDsmPwmMaxPcrSet24)==0x1B74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet25CfgDsmPwmMaxPcrSet25)==0x1B78,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet26CfgDsmPwmMaxPcrSet26)==0x1B7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet27CfgDsmPwmMaxPcrSet27)==0x1B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet28CfgDsmPwmMaxPcrSet28)==0x1B84,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet29CfgDsmPwmMaxPcrSet29)==0x1B88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet30CfgDsmPwmMaxPcrSet30)==0x1B8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet31CfgDsmPwmMaxPcrSet31)==0x1B90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet32CfgDsmPwmMaxPcrSet32)==0x1B94,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet33CfgDsmPwmMaxPcrSet33)==0x1B98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet34CfgDsmPwmMaxPcrSet34)==0x1B9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet35CfgDsmPwmMaxPcrSet35)==0x1BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet36CfgDsmPwmMaxPcrSet36)==0x1BA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet37CfgDsmPwmMaxPcrSet37)==0x1BA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet38CfgDsmPwmMaxPcrSet38)==0x1BAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet39CfgDsmPwmMaxPcrSet39)==0x1BB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet40CfgDsmPwmMaxPcrSet40)==0x1BB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet41CfgDsmPwmMaxPcrSet41)==0x1BB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet42CfgDsmPwmMaxPcrSet42)==0x1BBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet43CfgDsmPwmMaxPcrSet43)==0x1BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet44CfgDsmPwmMaxPcrSet44)==0x1BC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet45CfgDsmPwmMaxPcrSet45)==0x1BC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet46CfgDsmPwmMaxPcrSet46)==0x1BCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet47CfgDsmPwmMaxPcrSet47)==0x1BD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet48CfgDsmPwmMaxPcrSet48)==0x1BD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet49CfgDsmPwmMaxPcrSet49)==0x1BD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet50CfgDsmPwmMaxPcrSet50)==0x1BDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet51CfgDsmPwmMaxPcrSet51)==0x1BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet52CfgDsmPwmMaxPcrSet52)==0x1BE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet53CfgDsmPwmMaxPcrSet53)==0x1BE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet54CfgDsmPwmMaxPcrSet54)==0x1BEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet55CfgDsmPwmMaxPcrSet55)==0x1BF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet56CfgDsmPwmMaxPcrSet56)==0x1BF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet57CfgDsmPwmMaxPcrSet57)==0x1BF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet58CfgDsmPwmMaxPcrSet58)==0x1BFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet59CfgDsmPwmMaxPcrSet59)==0x1C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet60CfgDsmPwmMaxPcrSet60)==0x1C04,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet61CfgDsmPwmMaxPcrSet61)==0x1C08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet62CfgDsmPwmMaxPcrSet62)==0x1C0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerMaximumPowerCreditIsolationSet63CfgDsmPwmMaxPcrSet63)==0x1C10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueControl)==0x1C1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueConfig)==0x1C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueue0BaseAddressLowDsmArqBaddr0)==0x1C24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueue1BaseAddressLowDsmArqBaddr1)==0x1C2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueue2BaseAddressLowDsmArqBaddr2)==0x1C34,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueue3BaseAddressLowDsmArqBaddr3)==0x1C3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueAssociatedCqId)==0x1C54,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqControl)==0x1C7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqConfig)==0x1C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCq0BaseAddressLowDsmAcqBaddr0)==0x1C84,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCq1BaseAddressLowDsmAcqBaddr1)==0x1C8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCq2BaseAddressLowDsmAcqBaddr2)==0x1C94,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCq3BaseAddressLowDsmAcqBaddr3)==0x1C9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqValidCounter)==0x1CD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqPointerPostingEntryThr)==0x1CD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqPointerPostingTickTimerSelect)==0x1CDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqIntr)==0x1CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqIntrEntryThr)==0x1CE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqIntrTickTimerSelect)==0x1CE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortCqIntrMask)==0x1CEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortBitmapConfig)==0x1E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,immediateAbortBitmapWriteOneSet)==0x1E84,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,pendingAbortBitmapWriteOneSet)==0x1E88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,selectiveAbortBitmapWriteOneSet)==0x1E8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,immediateAbortBitmapWriteOneClear)==0x1F04,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,pendingAbortBitmapWriteOneClear)==0x1F08,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,selectiveAbortBitmapWriteOneClear)==0x1F0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueuePointerPostingEntryThr)==0x1F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueuePointerPostingTickTimerSelect)==0x1F64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueIntr)==0x1F68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueIntrMask)==0x1F74,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTimeLimit)==0x1F84,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable0DsmAbtmArqTbl0)==0x1F88,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable1DsmAbtmArqTbl1)==0x1F8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable2DsmAbtmArqTbl2)==0x1F90,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable3DsmAbtmArqTbl3)==0x1F94,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable4DsmAbtmArqTbl4)==0x1F98,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable5DsmAbtmArqTbl5)==0x1F9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable6DsmAbtmArqTbl6)==0x1FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable7DsmAbtmArqTbl7)==0x1FA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable8DsmAbtmArqTbl8)==0x1FA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable9DsmAbtmArqTbl9)==0x1FAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable10DsmAbtmArqTbl10)==0x1FB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable11DsmAbtmArqTbl11)==0x1FB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable12DsmAbtmArqTbl12)==0x1FB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable13DsmAbtmArqTbl13)==0x1FBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable14DsmAbtmArqTbl14)==0x1FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,abortRequestQueueTable15DsmAbtmArqTbl15)==0x1FC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skippedFifoStatisticMemoryCfg)==0x1FE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skippedFifoStatisticMemoryNotifBound)==0x1FEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,resolutionTickTimerCfg)==0x2020,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,resolutionTickTimerControl)==0x2024,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,resolutionTimerThrDsmRsoTimeThr)==0x2028,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmAimDeallocationData)==0x2070,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmAimDeallocationFifoPointerCounter)==0x2074,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmAimEntryNumber)==0x2080,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmAuFormatRequestCommand)==0x208C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAvailCounterNumberOfAvailableJobSlot)==0x2098,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sLabmCh0)==0x2120,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh06332DsmAbtmAbmW1sLabmCh0)==0x2124,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh1310DsmAbtmAbmW1sLabmCh1)==0x2128,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh16332DsmAbtmAbmW1sLabmCh1)==0x212C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh2310DsmAbtmAbmW1sLabmCh2)==0x2130,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh26332DsmAbtmAbmW1sLabmCh2)==0x2134,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh3310DsmAbtmAbmW1sLabmCh3)==0x2138,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh36332DsmAbtmAbmW1sLabmCh3)==0x213C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh4310DsmAbtmAbmW1sLabmCh4)==0x2140,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh46332DsmAbtmAbmW1sLabmCh4)==0x2144,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh5310DsmAbtmAbmW1sLabmCh5)==0x2148,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh56332DsmAbtmAbmW1sLabmCh5)==0x214C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh6310DsmAbtmAbmW1sLabmCh6)==0x2150,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh66332DsmAbtmAbmW1sLabmCh6)==0x2154,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh7310DsmAbtmAbmW1sLabmCh7)==0x2158,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh76332DsmAbtmAbmW1sLabmCh7)==0x215C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh8310DsmAbtmAbmW1sLabmCh8)==0x2160,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh86332DsmAbtmAbmW1sLabmCh8)==0x2164,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh9310DsmAbtmAbmW1sLabmCh9)==0x2168,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh96332DsmAbtmAbmW1sLabmCh9)==0x216C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh10310DsmAbtmAbmW1sLabmCh10)==0x2170,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh106332DsmAbtmAbmW1sLabmCh10)==0x2174,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh11310DsmAbtmAbmW1sLabmCh11)==0x2178,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh116332DsmAbtmAbmW1sLabmCh11)==0x217C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh12310DsmAbtmAbmW1sLabmCh12)==0x2180,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh126332DsmAbtmAbmW1sLabmCh12)==0x2184,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh13310DsmAbtmAbmW1sLabmCh13)==0x2188,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh136332DsmAbtmAbmW1sLabmCh13)==0x218C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh14310DsmAbtmAbmW1sLabmCh14)==0x2190,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh146332DsmAbtmAbmW1sLabmCh14)==0x2194,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh15310DsmAbtmAbmW1sLabmCh15)==0x2198,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneSetCh156332DsmAbtmAbmW1sLabmCh15)==0x219C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cLabmCh0)==0x21A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh06332DsmAbtmAbmW1cLabmCh0)==0x21A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh1310DsmAbtmAbmW1cLabmCh1)==0x21A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh16332DsmAbtmAbmW1cLabmCh1)==0x21AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh2310DsmAbtmAbmW1cLabmCh2)==0x21B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh26332DsmAbtmAbmW1cLabmCh2)==0x21B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh3310DsmAbtmAbmW1cLabmCh3)==0x21B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh36332DsmAbtmAbmW1cLabmCh3)==0x21BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh4310DsmAbtmAbmW1cLabmCh4)==0x21C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh46332DsmAbtmAbmW1cLabmCh4)==0x21C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh5310DsmAbtmAbmW1cLabmCh5)==0x21C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh56332DsmAbtmAbmW1cLabmCh5)==0x21CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh6310DsmAbtmAbmW1cLabmCh6)==0x21D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh66332DsmAbtmAbmW1cLabmCh6)==0x21D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh7310DsmAbtmAbmW1cLabmCh7)==0x21D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh76332DsmAbtmAbmW1cLabmCh7)==0x21DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh8310DsmAbtmAbmW1cLabmCh8)==0x21E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh86332DsmAbtmAbmW1cLabmCh8)==0x21E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh9310DsmAbtmAbmW1cLabmCh9)==0x21E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh96332DsmAbtmAbmW1cLabmCh9)==0x21EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh10310DsmAbtmAbmW1cLabmCh10)==0x21F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh106332DsmAbtmAbmW1cLabmCh10)==0x21F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh11310DsmAbtmAbmW1cLabmCh11)==0x21F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh116332DsmAbtmAbmW1cLabmCh11)==0x21FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh12310DsmAbtmAbmW1cLabmCh12)==0x2200,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh126332DsmAbtmAbmW1cLabmCh12)==0x2204,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh13310DsmAbtmAbmW1cLabmCh13)==0x2208,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh136332DsmAbtmAbmW1cLabmCh13)==0x220C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh14310DsmAbtmAbmW1cLabmCh14)==0x2210,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh146332DsmAbtmAbmW1cLabmCh14)==0x2214,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh15310DsmAbtmAbmW1cLabmCh15)==0x2218,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,lunAbortBitmapWriteOneClearCh156332DsmAbtmAbmW1cLabmCh15)==0x221C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sPabmCh0)==0x22E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh06332DsmAbtmAbmW1sPabmCh0)==0x22E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh1310DsmAbtmAbmW1sPabmCh1)==0x22E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh16332DsmAbtmAbmW1sPabmCh1)==0x22EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh2310DsmAbtmAbmW1sPabmCh2)==0x22F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh26332DsmAbtmAbmW1sPabmCh2)==0x22F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh3310DsmAbtmAbmW1sPabmCh3)==0x22F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh36332DsmAbtmAbmW1sPabmCh3)==0x22FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh4310DsmAbtmAbmW1sPabmCh4)==0x2300,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh46332DsmAbtmAbmW1sPabmCh4)==0x2304,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh5310DsmAbtmAbmW1sPabmCh5)==0x2308,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh56332DsmAbtmAbmW1sPabmCh5)==0x230C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh6310DsmAbtmAbmW1sPabmCh6)==0x2310,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh66332DsmAbtmAbmW1sPabmCh6)==0x2314,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh7310DsmAbtmAbmW1sPabmCh7)==0x2318,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh76332DsmAbtmAbmW1sPabmCh7)==0x231C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh8310DsmAbtmAbmW1sPabmCh8)==0x2320,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh86332DsmAbtmAbmW1sPabmCh8)==0x2324,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh9310DsmAbtmAbmW1sPabmCh9)==0x2328,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh96332DsmAbtmAbmW1sPabmCh9)==0x232C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh10310DsmAbtmAbmW1sPabmCh10)==0x2330,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh106332DsmAbtmAbmW1sPabmCh10)==0x2334,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh11310DsmAbtmAbmW1sPabmCh11)==0x2338,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh116332DsmAbtmAbmW1sPabmCh11)==0x233C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh12310DsmAbtmAbmW1sPabmCh12)==0x2340,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh126332DsmAbtmAbmW1sPabmCh12)==0x2344,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh13310DsmAbtmAbmW1sPabmCh13)==0x2348,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh136332DsmAbtmAbmW1sPabmCh13)==0x234C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh14310DsmAbtmAbmW1sPabmCh14)==0x2350,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh146332DsmAbtmAbmW1sPabmCh14)==0x2354,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh15310DsmAbtmAbmW1sPabmCh15)==0x2358,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneSetCh156332DsmAbtmAbmW1sPabmCh15)==0x235C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cPabmCh0)==0x2360,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh06332DsmAbtmAbmW1cLabmCh0)==0x2364,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh1310DsmAbtmAbmW1cPabmCh1)==0x2368,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh16332DsmAbtmAbmW1cLabmCh1)==0x236C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh2310DsmAbtmAbmW1cPabmCh2)==0x2370,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh26332DsmAbtmAbmW1cLabmCh2)==0x2374,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh3310DsmAbtmAbmW1cPabmCh3)==0x2378,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh36332DsmAbtmAbmW1cLabmCh3)==0x237C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh4310DsmAbtmAbmW1cPabmCh4)==0x2380,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh46332DsmAbtmAbmW1cLabmCh4)==0x2384,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh5310DsmAbtmAbmW1cPabmCh5)==0x2388,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh56332DsmAbtmAbmW1cLabmCh5)==0x238C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh6310DsmAbtmAbmW1cPabmCh6)==0x2390,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh66332DsmAbtmAbmW1cLabmCh6)==0x2394,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh7310DsmAbtmAbmW1cPabmCh7)==0x2398,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh76332DsmAbtmAbmW1cLabmCh7)==0x239C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh8310DsmAbtmAbmW1cPabmCh8)==0x23A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh86332DsmAbtmAbmW1cLabmCh8)==0x23A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh9310DsmAbtmAbmW1cPabmCh9)==0x23A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh96332DsmAbtmAbmW1cLabmCh9)==0x23AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh10310DsmAbtmAbmW1cPabmCh10)==0x23B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh106332DsmAbtmAbmW1cLabmCh10)==0x23B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh11310DsmAbtmAbmW1cPabmCh11)==0x23B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh116332DsmAbtmAbmW1cLabmCh11)==0x23BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh12310DsmAbtmAbmW1cPabmCh12)==0x23C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh126332DsmAbtmAbmW1cLabmCh12)==0x23C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh13310DsmAbtmAbmW1cPabmCh13)==0x23C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh136332DsmAbtmAbmW1cLabmCh13)==0x23CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh14310DsmAbtmAbmW1cPabmCh14)==0x23D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh146332DsmAbtmAbmW1cLabmCh14)==0x23D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh15310DsmAbtmAbmW1cPabmCh15)==0x23D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,programAbortBitmapWriteOneClearCh156332DsmAbtmAbmW1cLabmCh15)==0x23DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,axiAbortInterfaceControl)==0x23F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,axiAbortInterfaceStatus)==0x23F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,startDescManagerControl)==0x2400,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,startDescManagerAsyncErrorCount)==0x2404,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmStimulateDescManagerStatus)==0x2420,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmCompleteStatusManagerStatus)==0x2424,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmSkipDescManagerStatus)==0x2428,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmAuInformationMemoryLookupTableStatus)==0x242C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryLookupTableCpuAccessEnable)==0x2490,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryLookupTableCpuAccessAddress)==0x2494,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryLookupTableCpuAccessDataDsmAimAltCpuAccData)==0x2498,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryEctLookupTableCpuAccessEnable)==0x249C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryEctLookupTableCpuAccessAddress)==0x24A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,auInformationMemoryEctLookupTableCpuAccessDataDsmAimEltCpuAccData)==0x24A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,activeDescTrackingTableWriteDataToTheTableDin)==0x24A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,activeDescTrackingTableReadDataFromTheTableDout)==0x24AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,activeDescTrackingTableCommandRegister)==0x24B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,activeDescTrackingTableStatusRegister)==0x24B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescTrackingTableWriteDataToTheTableDin)==0x24B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescTrackingTableReadDataFromTheTableDout)==0x24BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescTrackingTableCommandRegister)==0x24C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipDescTrackingTableStatusRegister)==0x24C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipFifoCamCpuAccessEnable)==0x24C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipFifoCamAccessAddress)==0x24CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipFifoCamDataLowDsmSkipFifoCamData0)==0x24D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,skipFifoCamDataHighDsmSkipFifoCamData1)==0x24D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmTracePortDataDw0DsmTrpDataDw0)==0x2520,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmTracePortDataDw1DsmTrpDataDw1)==0x2524,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmTracePortDataDw2DsmTrpDataDw2)==0x2528,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmTracePortDataDw3DsmTrpDataDw3)==0x252C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap0DsmCsmAdttEvbm0)==0x2600,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap1DsmCsmAdttEvbm1)==0x2604,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap2DsmCsmAdttEvbm2)==0x2608,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap3DsmCsmAdttEvbm3)==0x260C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap4DsmCsmAdttEvbm4)==0x2610,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap5DsmCsmAdttEvbm5)==0x2614,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap6DsmCsmAdttEvbm6)==0x2618,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap7DsmCsmAdttEvbm7)==0x261C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap8DsmCsmAdttEvbm8)==0x2620,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap9DsmCsmAdttEvbm9)==0x2624,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap10DsmCsmAdttEvbm10)==0x2628,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap11DsmCsmAdttEvbm11)==0x262C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap12DsmCsmAdttEvbm12)==0x2630,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap13DsmCsmAdttEvbm13)==0x2634,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap14DsmCsmAdttEvbm14)==0x2638,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap15DsmCsmAdttEvbm15)==0x263C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap16DsmCsmAdttEvbm16)==0x2640,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap17DsmCsmAdttEvbm17)==0x2644,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap18DsmCsmAdttEvbm18)==0x2648,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap19DsmCsmAdttEvbm19)==0x264C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap20DsmCsmAdttEvbm20)==0x2650,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap21DsmCsmAdttEvbm21)==0x2654,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap22DsmCsmAdttEvbm22)==0x2658,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap23DsmCsmAdttEvbm23)==0x265C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap24DsmCsmAdttEvbm24)==0x2660,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap25DsmCsmAdttEvbm25)==0x2664,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap26DsmCsmAdttEvbm26)==0x2668,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap27DsmCsmAdttEvbm27)==0x266C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap28DsmCsmAdttEvbm28)==0x2670,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap29DsmCsmAdttEvbm29)==0x2674,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap30DsmCsmAdttEvbm30)==0x2678,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap31DsmCsmAdttEvbm31)==0x267C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap32DsmCsmAdttEvbm32)==0x2680,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap33DsmCsmAdttEvbm33)==0x2684,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap34DsmCsmAdttEvbm34)==0x2688,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap35DsmCsmAdttEvbm35)==0x268C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap36DsmCsmAdttEvbm36)==0x2690,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap37DsmCsmAdttEvbm37)==0x2694,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap38DsmCsmAdttEvbm38)==0x2698,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap39DsmCsmAdttEvbm39)==0x269C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap40DsmCsmAdttEvbm40)==0x26A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap41DsmCsmAdttEvbm41)==0x26A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap42DsmCsmAdttEvbm42)==0x26A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap43DsmCsmAdttEvbm43)==0x26AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap44DsmCsmAdttEvbm44)==0x26B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap45DsmCsmAdttEvbm45)==0x26B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap46DsmCsmAdttEvbm46)==0x26B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap47DsmCsmAdttEvbm47)==0x26BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap48DsmCsmAdttEvbm48)==0x26C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap49DsmCsmAdttEvbm49)==0x26C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap50DsmCsmAdttEvbm50)==0x26C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap51DsmCsmAdttEvbm51)==0x26CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap52DsmCsmAdttEvbm52)==0x26D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap53DsmCsmAdttEvbm53)==0x26D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap54DsmCsmAdttEvbm54)==0x26D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap55DsmCsmAdttEvbm55)==0x26DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap56DsmCsmAdttEvbm56)==0x26E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap57DsmCsmAdttEvbm57)==0x26E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap58DsmCsmAdttEvbm58)==0x26E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap59DsmCsmAdttEvbm59)==0x26EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap60DsmCsmAdttEvbm60)==0x26F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap61DsmCsmAdttEvbm61)==0x26F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap62DsmCsmAdttEvbm62)==0x26F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmActivatedDescTrackingTableValidEntryBitmap63DsmCsmAdttEvbm63)==0x26FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmSkippedDescTrackingTableValidEntryBitmap0DsmCsmSdttEvbm0)==0x2700,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmSkippedDescTrackingTableValidEntryBitmap1DsmCsmSdttEvbm1)==0x2704,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmSkippedDescTrackingTableValidEntryBitmap2DsmCsmSdttEvbm2)==0x2708,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmSkippedDescTrackingTableValidEntryBitmap3DsmCsmSdttEvbm3)==0x270C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,csmSkippedDescTrackingTableValidEntryBitmap4DsmCsmSdttEvbm4)==0x2710,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,dsmPowerCreditControl)==0x2800,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditGlobalCountDsmPwmPcrGlbCnt)==0x2804,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel0CountDsmPwmPcrCntCh0)==0x2810,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel1CountDsmPwmPcrCntCh1)==0x2814,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel2CountDsmPwmPcrCntCh2)==0x2818,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel3CountDsmPwmPcrCntCh3)==0x281C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel4CountDsmPwmPcrCntCh4)==0x2820,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel5CountDsmPwmPcrCntCh5)==0x2824,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel6CountDsmPwmPcrCntCh6)==0x2828,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel7CountDsmPwmPcrCntCh7)==0x282C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel8CountDsmPwmPcrCntCh8)==0x2830,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel9CountDsmPwmPcrCntCh9)==0x2834,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel10CountDsmPwmPcrCntCh10)==0x2838,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel11CountDsmPwmPcrCntCh11)==0x283C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel12CountDsmPwmPcrCntCh12)==0x2840,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel13CountDsmPwmPcrCntCh13)==0x2844,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel14CountDsmPwmPcrCntCh14)==0x2848,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditChannel15CountDsmPwmPcrCntCh15)==0x284C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet0CountDsmPwmPcrCntSet0)==0x2850,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet1CountDsmPwmPcrCntSet1)==0x2854,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet2CountDsmPwmPcrCntSet2)==0x2858,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet3CountDsmPwmPcrCntSet3)==0x285C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet4CountDsmPwmPcrCntSet4)==0x2860,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet5CountDsmPwmPcrCntSet5)==0x2864,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet6CountDsmPwmPcrCntSet6)==0x2868,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet7CountDsmPwmPcrCntSet7)==0x286C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet8CountDsmPwmPcrCntSet8)==0x2870,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet9CountDsmPwmPcrCntSet9)==0x2874,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet10CountDsmPwmPcrCntSet10)==0x2878,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet11CountDsmPwmPcrCntSet11)==0x287C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet12CountDsmPwmPcrCntSet12)==0x2880,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet13CountDsmPwmPcrCntSet13)==0x2884,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet14CountDsmPwmPcrCntSet14)==0x2888,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet15CountDsmPwmPcrCntSet15)==0x288C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet16CountDsmPwmPcrCntSet16)==0x2890,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet17CountDsmPwmPcrCntSet17)==0x2894,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet18CountDsmPwmPcrCntSet18)==0x2898,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet19CountDsmPwmPcrCntSet19)==0x289C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet20CountDsmPwmPcrCntSet20)==0x28A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet21CountDsmPwmPcrCntSet21)==0x28A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet22CountDsmPwmPcrCntSet22)==0x28A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet23CountDsmPwmPcrCntSet23)==0x28AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet24CountDsmPwmPcrCntSet24)==0x28B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet25CountDsmPwmPcrCntSet25)==0x28B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet26CountDsmPwmPcrCntSet26)==0x28B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet27CountDsmPwmPcrCntSet27)==0x28BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet28CountDsmPwmPcrCntSet28)==0x28C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet29CountDsmPwmPcrCntSet29)==0x28C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet30CountDsmPwmPcrCntSet30)==0x28C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet31CountDsmPwmPcrCntSet31)==0x28CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet32CountDsmPwmPcrCntSet32)==0x28D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet33CountDsmPwmPcrCntSet33)==0x28D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet34CountDsmPwmPcrCntSet34)==0x28D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet35CountDsmPwmPcrCntSet35)==0x28DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet36CountDsmPwmPcrCntSet36)==0x28E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet37CountDsmPwmPcrCntSet37)==0x28E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet38CountDsmPwmPcrCntSet38)==0x28E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet39CountDsmPwmPcrCntSet39)==0x28EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet40CountDsmPwmPcrCntSet40)==0x28F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet41CountDsmPwmPcrCntSet41)==0x28F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet42CountDsmPwmPcrCntSet42)==0x28F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet43CountDsmPwmPcrCntSet43)==0x28FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet44CountDsmPwmPcrCntSet44)==0x2900,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet45CountDsmPwmPcrCntSet45)==0x2904,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet46CountDsmPwmPcrCntSet46)==0x2908,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet47CountDsmPwmPcrCntSet47)==0x290C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet48CountDsmPwmPcrCntSet48)==0x2910,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet49CountDsmPwmPcrCntSet49)==0x2914,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet50CountDsmPwmPcrCntSet50)==0x2918,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet51CountDsmPwmPcrCntSet51)==0x291C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet52CountDsmPwmPcrCntSet52)==0x2920,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet53CountDsmPwmPcrCntSet53)==0x2924,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet54CountDsmPwmPcrCntSet54)==0x2928,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet55CountDsmPwmPcrCntSet55)==0x292C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet56CountDsmPwmPcrCntSet56)==0x2930,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet57CountDsmPwmPcrCntSet57)==0x2934,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet58CountDsmPwmPcrCntSet58)==0x2938,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet59CountDsmPwmPcrCntSet59)==0x293C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet60CountDsmPwmPcrCntSet60)==0x2940,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet61CountDsmPwmPcrCntSet61)==0x2944,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet62CountDsmPwmPcrCntSet62)==0x2948,"check register structure offset");
COMPILE_ASSERT(offsetof(Dsm_t,powerManagerPowerCreditIsolationSet63CountDsmPwmPcrCntSet63)==0x294C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Dsm_t rDsm; ///< 0x17100000
extern volatile Dsm_t rDsmFpp; ///< 0xF7100000
