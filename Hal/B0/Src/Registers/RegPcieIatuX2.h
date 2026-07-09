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
//! @brief pcie_registers_iatu_x2 Registers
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
        uint32_t CTRL_1_FUNC_NUM             :3;      ///<BIT [22:20] CTRL_1_FUNC_NUM
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] Reserved
    } b;
} PcieIatuX2IatuRegionCtrl1OffOutbound0_t;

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
        uint32_t CTRL_1_FUNC_NUM             :3;      ///<BIT [22:20] CTRL_1_FUNC_NUM
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] Reserved
    } b;
} PcieIatuX2IatuRegionCtrl1OffInbound0_t;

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
        uint32_t RSVD_20                     :1;      ///<BIT [20] Reserved
        uint32_t MSG_CODE_MATCH_EN           :1;      ///<BIT [21] MSG_CODE_MATCH_EN
        uint32_t PH_MATCH_EN                 :1;      ///<BIT [22] PH_MATCH_EN
        uint32_t SINGLE_ADDR_LOC_TRANS_EN    :1;      ///<BIT [23] SINGLE_ADDR_LOC_TRANS_EN
        uint32_t RESPONSE_CODE               :2;      ///<BIT [25:24] RESPONSE_CODE
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t FUZZY_TYPE_MATCH_CODE       :1;      ///<BIT [27] FUZZY_TYPE_MATCH_CODE
        uint32_t CFG_SHIFT_MODE              :1;      ///<BIT [28] CFG_SHIFT_MODE
        uint32_t INVERT_MODE                 :1;      ///<BIT [29] INVERT_MODE
        uint32_t MATCH_MODE                  :1;      ///<BIT [30] MATCH_MODE
        uint32_t REGION_EN                   :1;      ///<BIT [31] REGION_EN
    } b;
} PcieIatuX2IatuRegionCtrl2OffInbound0_t;

typedef struct
{
    PcieIatuX2IatuRegionCtrl1OffOutbound0_t pcieIatuX2IatuRegionCtrl1OffOutbound0;// 0x0 : IATU_REGION_CTRL_1_OFF_OUTBOUND_0 / IATU_REGION_CTRL_1_OFF_OUTBOUND_0
    PcieIatuX2IatuRegionCtrl2OffOutbound0_t pcieIatuX2IatuRegionCtrl2OffOutbound0;// 0x4 : IATU_REGION_CTRL_2_OFF_OUTBOUND_0 / IATU_REGION_CTRL_2_OFF_OUTBOUND_0
    PcieIatuX2IatuLwrBaseAddrOffOutbound0_t pcieIatuX2IatuLwrBaseAddrOffOutbound0;// 0x8 : IATU_LWR_BASE_ADDR_OFF_OUTBOUND_0 / IATU_LWR_BASE_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX2IatuUpperBaseAddrOffOutbound0UpperBaseRw;            // 0xC : IATU_UPPER_BASE_ADDR_OFF_OUTBOUND_0 / IATU_UPPER_BASE_ADDR_OFF_OUTBOUND_0
    PcieIatuX2IatuLimitAddrOffOutbound0_t pcieIatuX2IatuLimitAddrOffOutbound0;// 0x10 : IATU_LIMIT_ADDR_OFF_OUTBOUND_0 / IATU_LIMIT_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX2IatuLwrTargetAddrOffOutbound0LwrTargetRwOutbound;    // 0x14 : IATU_LWR_TARGET_ADDR_OFF_OUTBOUND_0 / IATU_LWR_TARGET_ADDR_OFF_OUTBOUND_0
    uint32_t pcieIatuX2IatuUpperTargetAddrOffOutbound0UpperTargetRw;        // 0x18 : IATU_UPPER_TARGET_ADDR_OFF_OUTBOUND_0 / IATU_UPPER_TARGET_ADDR_OFF_OUTBOUND_0
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    PcieIatuX2IatuUpprLimitAddrOffOutbound0_t pcieIatuX2IatuUpprLimitAddrOffOutbound0;// 0x20 : IATU_UPPR_LIMIT_ADDR_OFF_OUTBOUND_0 / IATU_UPPR_LIMIT_ADDR_OFF_OUTBOUND_0
    uint8_t rsvd24[220];                                                    // 0x24 : rsvd_24 / rsvd_24
    PcieIatuX2IatuRegionCtrl1OffInbound0_t pcieIatuX2IatuRegionCtrl1OffInbound0;// 0x100 : IATU_REGION_CTRL_1_OFF_INBOUND_0 / IATU_REGION_CTRL_1_OFF_INBOUND_0
    PcieIatuX2IatuRegionCtrl2OffInbound0_t pcieIatuX2IatuRegionCtrl2OffInbound0;// 0x104 : IATU_REGION_CTRL_2_OFF_INBOUND_0 / IATU_REGION_CTRL_2_OFF_INBOUND_0
    PcieIatuX2IatuLwrBaseAddrOffInbound0_t pcieIatuX2IatuLwrBaseAddrOffInbound0;// 0x108 : IATU_LWR_BASE_ADDR_OFF_INBOUND_0 / IATU_LWR_BASE_ADDR_OFF_INBOUND_0
    uint32_t pcieIatuX2IatuUpperBaseAddrOffInbound0UpperBaseRw;             // 0x10C : IATU_UPPER_BASE_ADDR_OFF_INBOUND_0 / IATU_UPPER_BASE_ADDR_OFF_INBOUND_0
    PcieIatuX2IatuLimitAddrOffInbound0_t pcieIatuX2IatuLimitAddrOffInbound0;// 0x110 : IATU_LIMIT_ADDR_OFF_INBOUND_0 / IATU_LIMIT_ADDR_OFF_INBOUND_0
    PcieIatuX2IatuLwrTargetAddrOffInbound0_t pcieIatuX2IatuLwrTargetAddrOffInbound0;// 0x114 : IATU_LWR_TARGET_ADDR_OFF_INBOUND_0 / IATU_LWR_TARGET_ADDR_OFF_INBOUND_0
    uint32_t pcieIatuX2IatuUpperTargetAddrOffInbound0UpperTargetRw;         // 0x118 : IATU_UPPER_TARGET_ADDR_OFF_INBOUND_0 / IATU_UPPER_TARGET_ADDR_OFF_INBOUND_0
    uint8_t rsvd11c[4];                                                     // 0x11C : rsvd_11c / rsvd_11c
    PcieIatuX2IatuUpprLimitAddrOffInbound0_t pcieIatuX2IatuUpprLimitAddrOffInbound0;// 0x120 : IATU_UPPR_LIMIT_ADDR_OFF_INBOUND_0 / IATU_UPPR_LIMIT_ADDR_OFF_INBOUND_0
} PcieIatuX2_t;

COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuRegionCtrl1OffOutbound0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuUpperBaseAddrOffOutbound0UpperBaseRw)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuLwrTargetAddrOffOutbound0LwrTargetRwOutbound)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuUpperTargetAddrOffOutbound0UpperTargetRw)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuRegionCtrl1OffInbound0)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuRegionCtrl2OffInbound0)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuUpperBaseAddrOffInbound0UpperBaseRw)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieIatuX2_t,pcieIatuX2IatuUpperTargetAddrOffInbound0UpperTargetRw)==0x118,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PcieIatuX2_t rPcieIatuX2; ///< 0x1200C000
extern volatile PcieIatuX2_t rUPcieIatuX21; ///< 0x1200C200
extern volatile PcieIatuX2_t rUPcieIatuX22; ///< 0x1200C400
extern volatile PcieIatuX2_t rUPcieIatuX23; ///< 0x1200C600
extern volatile PcieIatuX2_t rUPcieIatuX24; ///< 0x1200C800
extern volatile PcieIatuX2_t rUPcieIatuX25; ///< 0x1200CA00
extern volatile PcieIatuX2_t rUPcieIatuX26; ///< 0x1200CC00
extern volatile PcieIatuX2_t rUPcieIatuX27; ///< 0x1200CE00
extern volatile PcieIatuX2_t rUPcieIatuX28; ///< 0x1200D000
extern volatile PcieIatuX2_t rUPcieIatuX29; ///< 0x1200D200
extern volatile PcieIatuX2_t rUPcieIatuX210; ///< 0x1200D400
extern volatile PcieIatuX2_t rUPcieIatuX211; ///< 0x1200D600
extern volatile PcieIatuX2_t rUPcieIatuX212; ///< 0x1200D800
extern volatile PcieIatuX2_t rUPcieIatuX213; ///< 0x1200DA00
extern volatile PcieIatuX2_t rUPcieIatuX214; ///< 0x1200DC00
extern volatile PcieIatuX2_t rUPcieIatuX215; ///< 0x1200DE00
