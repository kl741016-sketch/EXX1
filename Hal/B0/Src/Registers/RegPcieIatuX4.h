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
//! @brief pcie_registers_iatu_x4 Registers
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

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE                        :5;      ///<BIT [4:0] TYPE
        uint32_t TC                          :3;      ///<BIT [7:5] TC
        uint32_t TD                          :1;      ///<BIT [8] TD
        uint32_t ATTR                        :2;      ///<BIT [10:9] ATTR
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t TH                          :1;      ///<BIT [12] TH
        uint32_t INCREASE_REGION_SIZE        :1;      ///<BIT [13] INCREASE_REGION_SIZE
        uint32_t RSVD_14_17                  :4;      ///<BIT [17:14] Reserved
        uint32_t PH                          :2;      ///<BIT [19:18] PH
        uint32_t CTRL_1_FUNC_NUM             :6;      ///<BIT [25:20] CTRL_1_FUNC_NUM
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} PcieIatuX4IatuRegionCtrl1OffOutbound0_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VF_NUMBER                   :5;      ///<BIT [4:0] VF_NUMBER
        uint32_t RSVD_5_30                   :26;     ///<BIT [30:5] RSVDP_VF_NUMBER
        uint32_t VF_ACTIVE                   :1;      ///<BIT [31] VF_ACTIVE
    } b;
} IatuRegionCtrl3OffOutbound0_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TYPE                        :5;      ///<BIT [4:0] TYPE
        uint32_t TC                          :3;      ///<BIT [7:5] TC
        uint32_t TD                          :1;      ///<BIT [8] TD
        uint32_t ATTR                        :2;      ///<BIT [10:9] ATTR
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t TH                          :1;      ///<BIT [12] TH
        uint32_t INCREASE_REGION_SIZE        :1;      ///<BIT [13] INCREASE_REGION_SIZE
        uint32_t RSVD_14_17                  :4;      ///<BIT [17:14] Reserved
        uint32_t PH                          :2;      ///<BIT [19:18] PH
        uint32_t CTRL_1_FUNC_NUM             :6;      ///<BIT [25:20] CTRL_1_FUNC_NUM
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} PcieIatuX4IatuRegionCtrl1OffInbound0_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSG_CODE                    :8;      ///<BIT [7:0] MSG_CODE
        uint32_t BAR_NUM                     :3;      ///<BIT [10:8] BAR_NUM
        uint32_t RSVD_11_12                  :2;      ///<BIT [12:11] Reserved
        uint32_t MSG_TYPE_MATCH_MODE         :1;      ///<BIT [13] MSG_TYPE_MATCH_MODE
        uint32_t TC_MATCH_EN                 :1;      ///<BIT [14] TC_MATCH_EN
        uint32_t TD_MATCH_EN                 :1;      ///<BIT [15] TD_MATCH_EN
        uint32_t ATTR_MATCH_EN               :1;      ///<BIT [16] ATTR_MATCH_EN
        uint32_t TH_MATCH_EN                 :1;      ///<BIT [17] TH_MATCH_EN
        uint32_t RSVD_18                     :1;      ///<BIT [18] Reserved
        uint32_t FUNC_NUM_MATCH_EN           :1;      ///<BIT [19] FUNC_NUM_MATCH_EN
        uint32_t VF_MATCH_EN                 :1;      ///<BIT [20] VF_MATCH_EN
        uint32_t MSG_CODE_MATCH_EN           :1;      ///<BIT [21] MSG_CODE_MATCH_EN
        uint32_t PH_MATCH_EN                 :1;      ///<BIT [22] PH_MATCH_EN
        uint32_t SINGLE_ADDR_LOC_TRANS_EN    :1;      ///<BIT [23] SINGLE_ADDR_LOC_TRANS_EN
        uint32_t RESPONSE_CODE               :2;      ///<BIT [25:24] RESPONSE_CODE
        uint32_t VFBAR_MATCH_MODE_EN         :1;      ///<BIT [26] VFBAR_MATCH_MODE_EN
        uint32_t FUZZY_TYPE_MATCH_CODE       :1;      ///<BIT [27] FUZZY_TYPE_MATCH_CODE
        uint32_t CFG_SHIFT_MODE              :1;      ///<BIT [28] CFG_SHIFT_MODE
        uint32_t INVERT_MODE                 :1;      ///<BIT [29] INVERT_MODE
        uint32_t MATCH_MODE                  :1;      ///<BIT [30] MATCH_MODE
        uint32_t REGION_EN                   :1;      ///<BIT [31] REGION_EN
    } b;
} PcieIatuX4IatuRegionCtrl2OffInbound0_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VF_NUMBER                   :5;      ///<BIT [4:0] VF_NUMBER
        uint32_t RSVD_5_30                   :26;     ///<BIT [30:5] RSVDP_VF_NUMBER
        uint32_t VF_ACTIVE                   :1;      ///<BIT [31] VF_ACTIVE
    } b;
} IatuRegionCtrl3OffInbound0_t;

typedef struct
{
    PcieIatuX4IatuRegionCtrl1OffOutbound0_t pcieIatuX4IatuRegionCtrl1OffOutbound0;// 0x0 : IATU_REGION_CTRL_1_OFF_OUTBOUND_0 / IATU_REGION_CTRL_1_OFF_OUTBOUND_0
    PcieIatuX2IatuRegionCtrl2OffOutbound0_t pcieIatuX4IatuRegionCtrl2OffOutbound0;// 0x4 : IATU_REGION_CTRL_2_OFF_OUTBOUND_0 / IATU_REGION_CTRL_2_OFF_OUTBOUND_0
    PcieIatuX2IatuLwrBaseAddrOffOutbound0_t pcieIatuX4IatuLwrBaseAddrOffOutbound0;// 0x8 : IATU_LWR_BASE_ADDR_OFF_OUTBOUND_0 / IATU_LWR_BASE_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX4IatuUpperBaseAddrOffOutbound0UpperBaseRw;            // 0xC : IATU_UPPER_BASE_ADDR_OFF_OUTBOUND_0 / IATU_UPPER_BASE_ADDR_OFF_OUTBOUND_0
    PcieIatuX2IatuLimitAddrOffOutbound0_t pcieIatuX4IatuLimitAddrOffOutbound0;// 0x10 : IATU_LIMIT_ADDR_OFF_OUTBOUND_0 / IATU_LIMIT_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX4IatuLwrTargetAddrOffOutbound0LwrTargetRwOutbound;    // 0x14 : IATU_LWR_TARGET_ADDR_OFF_OUTBOUND_0 / IATU_LWR_TARGET_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX4IatuUpperTargetAddrOffOutbound0UpperTargetRw;        // 0x18 : IATU_UPPER_TARGET_ADDR_OFF_OUTBOUND_0 / IATU_UPPER_TARGET_ADDR_OFF_OUTBOUND_0
    IatuRegionCtrl3OffOutbound0_t iatuRegionCtrl3OffOutbound0;              // 0x1C : IATU_REGION_CTRL_3_OFF_OUTBOUND_0 / IATU_REGION_CTRL_3_OFF_OUTBOUND_0
    PcieIatuX2IatuUpprLimitAddrOffOutbound0_t pcieIatuX4IatuUpprLimitAddrOffOutbound0;// 0x20 : IATU_UPPR_LIMIT_ADDR_OFF_OUTBOUND_0 / IATU_UPPR_LIMIT_ADDR_OFF_OUTBOUND_0
    uint8_t rsvd24[220];                                                    // 0x24 : rsvd_24 / rsvd_24
    PcieIatuX4IatuRegionCtrl1OffInbound0_t pcieIatuX4IatuRegionCtrl1OffInbound0;// 0x100 : IATU_REGION_CTRL_1_OFF_INBOUND_0 / IATU_REGION_CTRL_1_OFF_INBOUND_0
    PcieIatuX4IatuRegionCtrl2OffInbound0_t pcieIatuX4IatuRegionCtrl2OffInbound0;// 0x104 : IATU_REGION_CTRL_2_OFF_INBOUND_0 / IATU_REGION_CTRL_2_OFF_INBOUND_0
    PcieIatuX2IatuLwrBaseAddrOffInbound0_t pcieIatuX4IatuLwrBaseAddrOffInbound0;// 0x108 : IATU_LWR_BASE_ADDR_OFF_INBOUND_0 / IATU_LWR_BASE_ADDR_OFF_INBOUND_0
    uint32_t pcieIatuX4IatuUpperBaseAddrOffInbound0UpperBaseRw;             // 0x10C : IATU_UPPER_BASE_ADDR_OFF_INBOUND_0 / IATU_UPPER_BASE_ADDR_OFF_INBOUND_0
    PcieIatuX2IatuLimitAddrOffInbound0_t pcieIatuX4IatuLimitAddrOffInbound0;// 0x110 : IATU_LIMIT_ADDR_OFF_INBOUND_0 / IATU_LIMIT_ADDR_OFF_INBOUND_0
    PcieIatuX2IatuLwrTargetAddrOffInbound0_t pcieIatuX4IatuLwrTargetAddrOffInbound0;// 0x114 : IATU_LWR_TARGET_ADDR_OFF_INBOUND_0 / IATU_LWR_TARGET_ADDR_OFF_INBOUND_0
    uint32_t pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw;         // 0x118 : IATU_UPPER_TARGET_ADDR_OFF_INBOUND_0 / IATU_UPPER_TARGET_ADDR_OFF_INBOUND_0
    IatuRegionCtrl3OffInbound0_t iatuRegionCtrl3OffInbound0;                // 0x11C : IATU_REGION_CTRL_3_OFF_INBOUND_0 / IATU_REGION_CTRL_3_OFF_INBOUND_0
    PcieIatuX2IatuUpprLimitAddrOffInbound0_t pcieIatuX4IatuUpprLimitAddrOffInbound0;// 0x120 : IATU_UPPR_LIMIT_ADDR_OFF_INBOUND_0 / IATU_UPPR_LIMIT_ADDR_OFF_INBOUND_0
} PcieIatuX4_t;

COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuRegionCtrl1OffOutbound0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuUpperBaseAddrOffOutbound0UpperBaseRw)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuLwrTargetAddrOffOutbound0LwrTargetRwOutbound)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuUpperTargetAddrOffOutbound0UpperTargetRw)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,iatuRegionCtrl3OffOutbound0)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuRegionCtrl1OffInbound0)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuRegionCtrl2OffInbound0)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuUpperBaseAddrOffInbound0UpperBaseRw)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX4_t,iatuRegionCtrl3OffInbound0)==0x11C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PcieIatuX4_t rPcieIatuX4; ///< 0x1000C000
extern volatile PcieIatuX4_t rUPcieIatuX41; ///< 0x1000C200
extern volatile PcieIatuX4_t rUPcieIatuX42; ///< 0x1000C400
extern volatile PcieIatuX4_t rUPcieIatuX43; ///< 0x1000C600
extern volatile PcieIatuX4_t rUPcieIatuX44; ///< 0x1000C800
extern volatile PcieIatuX4_t rUPcieIatuX45; ///< 0x1000CA00
extern volatile PcieIatuX4_t rUPcieIatuX46; ///< 0x1000CC00
extern volatile PcieIatuX4_t rUPcieIatuX47; ///< 0x1000CE00
extern volatile PcieIatuX4_t rUPcieIatuX48; ///< 0x1000D000
extern volatile PcieIatuX4_t rUPcieIatuX49; ///< 0x1000D200
extern volatile PcieIatuX4_t rUPcieIatuX410; ///< 0x1000D400
extern volatile PcieIatuX4_t rUPcieIatuX411; ///< 0x1000D600
extern volatile PcieIatuX4_t rUPcieIatuX412; ///< 0x1000D800
extern volatile PcieIatuX4_t rUPcieIatuX413; ///< 0x1000DA00
extern volatile PcieIatuX4_t rUPcieIatuX414; ///< 0x1000DC00
extern volatile PcieIatuX4_t rUPcieIatuX415; ///< 0x1000DE00
