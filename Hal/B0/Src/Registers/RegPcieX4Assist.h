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
//! @brief PCI_Express_x4_Assist_Registers Registers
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
        uint32_t SMLH_LTSSM_STATE            :6;      ///<BIT [5:0] SMLH_LTSSM_STATE
        uint32_t SMLH_LINK_UP                :1;      ///<BIT [6] SMLH_LINK_UP
        uint32_t RDLH_LINK_UP                :1;      ///<BIT [7] RDLH_LINK_UP
        uint32_t PM_XTLH_BLOCK_TLP           :1;      ///<BIT [8] PM_XTLH_BLOCK_TLP
        uint32_t RSVD_9                      :1;      ///<BIT [9] reserved
        uint32_t PM_LINKST_IN_L0S            :1;      ///<BIT [10] PM_LINKST_IN_L0S
        uint32_t PM_CUR_STATE                :3;      ///<BIT [13:11] PM_CUR_STATE
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t LINK_TIMEOUT_FLUSH_NOT      :1;      ///<BIT [15] LINK_TIMEOUT_FLUSH_NOT
        uint32_t RSVD_16                     :1;      ///<BIT [16] Reserved
        uint32_t APP_SRIS_MODE               :1;      ///<BIT [17] APP_SRIS_MODE
        uint32_t APP_REQ_RETRY_EN            :1;      ///<BIT [18] APP_REQ_RETRY_EN
        uint32_t APP_REQ_EXIT_L1             :1;      ///<BIT [19] APP_REQ_EXIT_L1
        uint32_t APP_REQ_ENTR_L1             :1;      ///<BIT [20] APP_REQ_ENTR_L1
        uint32_t APP_READY_ENTR_L23          :1;      ///<BIT [21] APP_READY_ENTR_L23
        uint32_t APP_LTSSM_ENABLE            :1;      ///<BIT [22] APP_LTSSM_ENABLE
        uint32_t APP_LTR_MSG_REQ             :1;      ///<BIT [23] APP_LTR_MSG_REQ
        uint32_t APP_LTR_MSG_GRANT           :1;      ///<BIT [24] APP_LTR_MSG_GRANT
        uint32_t RSVD_25                     :1;      ///<BIT [25] reserved
        uint32_t APP_INIT_RST                :1;      ///<BIT [26] APP_INIT_RST
        uint32_t RSVD_27_28                  :2;      ///<BIT [28:27] reserved
        uint32_t RSVD_29                     :1;      ///<BIT [29] reserved
        uint32_t APP_CLK_PM_EN               :1;      ///<BIT [30] APP_CLK_PM_EN
        uint32_t LTR_EN                      :1;      ///<BIT [31] LTR_EN
    } b;
} PcieX4AssistPcieCoreGlobal0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCE_PREADY_DBI_EN         :1;      ///<BIT [0] FORCE_PREADY_DBI_EN
        uint32_t APP_REQ_FLUSH               :1;      ///<BIT [1] APP_REQ_FLUSH
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] reserved
        uint32_t CFG_VF_EN                   :1;      ///<BIT [4] CFG_VF_EN
        uint32_t RSVD_5                      :1;      ///<BIT [5] reserved
        uint32_t CFG_TPH_REQ_EN              :2;      ///<BIT [7:6] CFG_TPH_REQ_EN
        uint32_t RSVD_8_9                    :2;      ///<BIT [9:8] reserved
        uint32_t CFG_RCB                     :1;      ///<BIT [10] CFG_RCB
        uint32_t CFG_PM_NO_SOFT_RST          :1;      ///<BIT [11] CFG_PM_NO_SOFT_RST
        uint32_t CFG_MEM_SPACE_EN            :1;      ///<BIT [12] CFG_MEM_SPACE_EN
        uint32_t RSVD_13                     :1;      ///<BIT [13] reserved
        uint32_t CFG_MAX_RD_REQ_SIZE         :3;      ///<BIT [16:14] CFG_MAX_RD_REQ_SIZE
        uint32_t RSVD_17                     :1;      ///<BIT [17] reserved
        uint32_t CFG_MAX_PAYLOAD_SIZE        :3;      ///<BIT [20:18] CFG_MAX_PAYLOAD_SIZE
        uint32_t RSVD_21                     :1;      ///<BIT [21] reserved
        uint32_t CFG_LTR_M_EN                :1;      ///<BIT [22] CFG_LTR_M_EN
        uint32_t RSVD_23                     :1;      ///<BIT [23] reserved
        uint32_t CFG_L1SUB_EN                :1;      ///<BIT [24] CFG_L1SUB_EN
        uint32_t RSVD_25_29                  :5;      ///<BIT [29:25] reserved
        uint32_t RSVD_30                     :1;      ///<BIT [30] Reserved
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} PcieX4AssistPcieCoreCfg_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] reserved
        uint32_t CXPL_DEBUG_INFO_EI          :16;     ///<BIT [31:16] CXPL_DEBUG_INFO_EI
    } b;
} CxplDebugInfoRelatedToElectricalIdle_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RADM_TIMEOUT_CPL_TAG        :10;     ///<BIT [9:0] RADM_TIMEOUT_CPL_TAG
        uint32_t RADM_TIMEOUT_VFUNC_NUM      :5;      ///<BIT [14:10] RADM_TIMEOUT_VFUNC_NUM
        uint32_t RADMX_CMPOSER_LOOKUP_ERR    :1;      ///<BIT [15] RADMX_CMPOSER_LOOKUP_ERR
        uint32_t RADM_CPL_TIMEOUT            :1;      ///<BIT [16] RADM_CPL_TIMEOUT
        uint32_t RADM_VENDOR_MSG             :2;      ///<BIT [18:17] RADM_VENDOR_MSG
        uint32_t RADM_TIMEOUT_VFUNC_ACTIVE   :1;      ///<BIT [19] RADM_TIMEOUT_VFUNC_ACTIVE
        uint32_t RSVD_20                     :1;      ///<BIT [20] Reserved
        uint32_t RADM_TIMEOUT_CPL_TC         :3;      ///<BIT [23:21] RADM_TIMEOUT_CPL_TC
        uint32_t RADM_TIMEOUT_FUNC_NUM       :6;      ///<BIT [29:24] RADM_TIMEOUT_FUNC_NUM
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} PcieX4AssistPcieCoreRadmGeneral1_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_13                   :14;     ///<BIT [13:0] reserved
        uint32_t TRGT_LOOKUP_ID              :8;      ///<BIT [21:14] TRGT_LOOKUP_ID
        uint32_t TRGT_TIMEOUT_LOOKUP_ID      :8;      ///<BIT [29:22] TRGT_TIMEOUT_LOOKUP_ID
        uint32_t TRGT_LOOKUP_EMPTY           :1;      ///<BIT [30] TRGT_LOOKUP_EMPTY
        uint32_t TRGT_CPL_TIMEOUT            :1;      ///<BIT [31] TRGT_CPL_TIMEOUT
    } b;
} PcieX4AssistPcieCoreTargetGeneral0_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRGT_TIMEOUT_CPL_FUNC_NUM   :6;      ///<BIT [5:0] TRGT_TIMEOUT_CPL_FUNC_NUM
        uint32_t TRGT_TIMEOUT_CPL_VFUNC_NUM  :5;      ///<BIT [10:6] TRGT_TIMEOUT_CPL_VFUNC_NUM
        uint32_t TRGT_TIMEOUT_CPL_VFUNC_ACTIVE :1;      ///<BIT [11] TRGT_TIMEOUT_CPL_VFUNC_ACTIVE
        uint32_t TRGT_TIMEOUT_CPL_TC         :3;      ///<BIT [14:12] TRGT_TIMEOUT_CPL_TC
        uint32_t TRGT_TIMEOUT_CPL_LEN        :12;     ///<BIT [26:15] TRGT_TIMEOUT_CPL_LEN
        uint32_t RSVD_27                     :1;      ///<BIT [27] reserved
        uint32_t RESERVED                    :1;      ///<BIT [28] Reserved
        uint32_t RSVD_29                     :1;      ///<BIT [29] reserved
        uint32_t TRGT_TIMEOUT_CPL_ATTR       :2;      ///<BIT [31:30] TRGT_TIMEOUT_CPL_ATTR
    } b;
} PcieX4AssistPcieCoreTargetGeneral1_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VEN_MSG_FUNC_NUM            :6;      ///<BIT [5:0] VEN_MSG_FUNC_NUM
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t VEN_MSG_REQ                 :1;      ///<BIT [8] VEN_MSG_REQ
        uint32_t VEN_MSG_LEN                 :10;     ///<BIT [18:9] VEN_MSG_LEN
        uint32_t RSVD_19                     :1;      ///<BIT [19] reserved
        uint32_t RSVD_20                     :1;      ///<BIT [20] Reserved
        uint32_t VEN_MSG_FMT                 :2;      ///<BIT [22:21] VEN_MSG_FMT
        uint32_t VEN_MSG_EP                  :1;      ///<BIT [23] VEN_MSG_EP
        uint32_t VEN_MSG_CODE                :8;      ///<BIT [31:24] VEN_MSG_CODE
    } b;
} PcieX4AssistPcieCoreVendorMessageGeneral0_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VEN_MSG_TAG                 :10;     ///<BIT [9:0] VEN_MSG_TAG
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t VEN_MSG_VFUNC_NUM           :7;      ///<BIT [18:12] VEN_MSG_VFUNC_NUM
        uint32_t VEN_MSG_ATTR                :2;      ///<BIT [20:19] VEN_MSG_ATTR
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t VEN_MSG_VFUNC_ACTIVE        :1;      ///<BIT [22] VEN_MSG_VFUNC_ACTIVE
        uint32_t VEN_MSG_TYPE                :5;      ///<BIT [27:23] VEN_MSG_TYPE
        uint32_t VEN_MSG_TD                  :1;      ///<BIT [28] VEN_MSG_TD
        uint32_t VEN_MSG_TC                  :3;      ///<BIT [31:29] VEN_MSG_TC
    } b;
} PcieX4AssistPcieCoreVendorMessageGeneral1_t;

/// @brief 0xA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_12                   :13;     ///<BIT [12:0] reserved
        uint32_t CFG_LINK_EQ_REQ_INT_STATUS  :1;      ///<BIT [13] CFG_LINK_EQ_REQ_INT_STATUS
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t RSVD_16_28                  :13;     ///<BIT [28:16] reserved
        uint32_t CFG_LINK_EQ_REQ_INT         :1;      ///<BIT [29] CFG_LINK_EQ_REQ_INT
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] reserved
    } b;
} PcieX4AssistPcieCoreGlobal2_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXI_REMAP_TRG_SEL           :1;      ///<BIT [0] AXI_REMAP_TRG_SEL
        uint32_t FLR_VF_ACTIVE_SEL           :1;      ///<BIT [1] FLR_VF_ACTIVE_SEL
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] reserved
    } b;
} PcieX4AssistPcieCoreGlobal3_t;

/// @brief 0x138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PWR_BUDGET_SEL              :8;      ///<BIT [7:0] PWR_BUDGET_SEL
        uint32_t PWR_BUDGET_FNUM             :4;      ///<BIT [11:8] PWR_BUDGET_FNUM
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] reserved
    } b;
} PcieX4AssistPowerBudgetControl_t;

/// @brief 0x160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t N1P_RBUF_WTSEL              :2;      ///<BIT [1:0] 1P_RBUF_WTSEL
        uint32_t N1P_RBUF_RTSEL              :2;      ///<BIT [3:2] 1P_RBUF_RTSEL
        uint32_t N2P_SOTBUF_WTSEL            :2;      ///<BIT [5:4] 2P_SOTBUF_WTSEL
        uint32_t N2P_SOTBUF_RTSEL            :2;      ///<BIT [7:6] 2P_SOTBUF_RTSEL
        uint32_t N2P_SOTBUF_MTSEL            :2;      ///<BIT [9:8] 2P_SOTBUF_MTSEL
        uint32_t RADM_QBUFFER_HDR_WTSEL      :2;      ///<BIT [11:10] RADM_QBUFFER_HDR_WTSEL
        uint32_t RADM_QBUFFER_HDR_RTSEL      :2;      ///<BIT [13:12] RADM_QBUFFER_HDR_RTSEL
        uint32_t RADM_QBUFFER_HDR_MTSEL      :2;      ///<BIT [15:14] RADM_QBUFFER_HDR_MTSEL
        uint32_t RSVD_16                     :1;      ///<BIT [16] Reserved
        uint32_t RADM_QBUFFER_DATA_WTSEL     :2;      ///<BIT [18:17] RADM_QBUFFER_DATA_WTSEL
        uint32_t RADM_QBUFFER_DATA_RTSEL     :2;      ///<BIT [20:19] RADM_QBUFFER_DATA_RTSEL
        uint32_t RADM_QBUFFER_DATA_MTSEL     :2;      ///<BIT [22:21] RADM_QBUFFER_DATA_MTSEL
        uint32_t RASDES_EC_WTC               :2;      ///<BIT [24:23] RASDES_EC_WTC
        uint32_t RASDES_EC_RTC               :2;      ///<BIT [26:25] RASDES_EC_RTC
        uint32_t RASDES_EC_KP                :3;      ///<BIT [29:27] RASDES_EC_KP
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] reserved
    } b;
} PcieX4AssistMemoryRtcWtcReg1_t;

/// @brief 0x16C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VFUNC_NUM                   :5;      ///<BIT [4:0] VFUNC_NUM
        uint32_t FUNC_NUM                    :6;      ///<BIT [10:5] FUNC_NUM
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] reserved
    } b;
} FunctionSelection_t;

/// @brief 0x2D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CII_LBC_CPL_STATUS          :3;      ///<BIT [2:0] CII_LBC_CPL_STATUS
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} CiiOverrideCplStatus_t;

/// @brief 0x2F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LBC_CII_HDR_VFUNC_ACTIVE    :1;      ///<BIT [0] LBC_CII_HDR_VFUNC_ACTIVE
        uint32_t LBC_CII_HDR_VFUNC_NUM       :5;      ///<BIT [5:1] LBC_CII_HDR_VFUNC_NUM
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserveed
        uint32_t LBC_CII_HDR_FUNC_NUM        :6;      ///<BIT [13:8] LBC_CII_HDR_FUNC_NUM
        uint32_t RSVD_14_20                  :7;      ///<BIT [20:14] Reserved
        uint32_t LBC_CII_DV                  :1;      ///<BIT [21] LBC_CII_DV
        uint32_t LBC_CII_HV                  :1;      ///<BIT [22] LBC_CII_HV
        uint32_t CII_LBC_HALT                :1;      ///<BIT [23] CII_LBC_HALT
        uint32_t ADDR_MATCH                  :8;      ///<BIT [31:24] ADDR_MATCH
    } b;
} PcieX4AssistCiiHeader0_t;

/// @brief 0x2F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LBC_CII_HDR_REQ_ID          :16;     ///<BIT [15:0] LBC_CII_HDR_REQ_ID
        uint32_t LBC_CII_HDR_DEV_NUM         :5;      ///<BIT [20:16] LBC_CII_HDR_DEV_NUM
        uint32_t LBC_CII_BUS_NUM             :8;      ///<BIT [28:21] LBC_CII_BUS_NUM
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} PcieX4AssistCiiHeader1_t;

/// @brief 0x2FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LBC_CII_HDR_POISONED        :1;      ///<BIT [0] LBC_CII_HDR_POISONED
        uint32_t LBC_CII_HDR_TYPE            :5;      ///<BIT [5:1] LBC_CII_HDR_TYPE
        uint32_t LBC_CII_HDR_FBE             :4;      ///<BIT [9:6] LBC_CII_HDR_FBE
        uint32_t LBC_CII_HDR_TAG             :10;     ///<BIT [19:10] LBC_CII_HDR_TAG
        uint32_t LBC_CII_HDR_ADDR            :12;     ///<BIT [31:20] LBC_CII_HDR_ADDR
    } b;
} PcieX4AssistCiiHeader2_t;

/// @brief 0x308
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ASSERT_INTA_GRT_REG_PF0     :1;      ///<BIT [0] assert_inta_grt_reg_pf0
        uint32_t ASSERT_INTB_GRT_REG_PF0     :1;      ///<BIT [1] assert_intb_grt_reg_pf0
        uint32_t ASSERT_INTC_GRT_REG_PF0     :1;      ///<BIT [2] assert_intc_grt_reg_pf0
        uint32_t ASSERT_INTD_GRT_REG_PF0     :1;      ///<BIT [3] assert_intd_grt_reg_pf0
        uint32_t DEASSERT_INTA_GRT_REG_PF0   :1;      ///<BIT [4] deassert_inta_grt_reg_pf0
        uint32_t DEASSERT_INTB_GRT_REG_PF0   :1;      ///<BIT [5] deassert_intb_grt_reg_pf0
        uint32_t DEASSERT_INTC_GRT_REG_PF0   :1;      ///<BIT [6] deassert_intc_grt_reg_pf0
        uint32_t DEASSERT_INTD_GRT_REG_PF0   :1;      ///<BIT [7] deassert_intd_grt_reg_pf0
        uint32_t RSVD_8_9                    :2;      ///<BIT [9:8] Reserved
        uint32_t CFG_MSI_EXT_DATA_EN_PF0     :1;      ///<BIT [10] cfg_msi_ext_data_en_pf0
        uint32_t CFG_VF_MSIX_TABLE_SIZE_PF0  :11;     ///<BIT [21:11] cfg_vf_msix_table_size_pf0
        uint32_t CFG_HP_SLOT_CTRL_ACCESS_PF0 :1;      ///<BIT [22] cfg_hp_slot_ctrl_access_pf0
        uint32_t CFG_DLL_STATE_CHGED_EN_PF0  :1;      ///<BIT [23] cfg_dll_state_chged_en_pf0
        uint32_t CFG_CMD_CPLED_INT_EN_PF0    :1;      ///<BIT [24] cfg_cmd_cpled_int_en_pf0
        uint32_t CFG_HP_INT_EN_PF0           :1;      ///<BIT [25] cfg_hp_int_en_pf0
        uint32_t CFG_PRE_DET_CHGED_EN_PF0    :1;      ///<BIT [26] cfg_pre_det_chged_en_pf0
        uint32_t CFG_MRL_SENSOR_CHGED_EN_PF0 :1;      ///<BIT [27] cfg_mrl_sensor_chged_en_pf0
        uint32_t CFG_PWR_FAULT_DET_EN_PF0    :1;      ///<BIT [28] cfg_pwr_fault_det_en_pf0
        uint32_t CFG_ATTEN_BUTTON_PRESSED_EN_PF0 :1;      ///<BIT [29] cfg_atten_button_pressed_en_pf0
        uint32_t CFG_DISABLE_LTR_CLR_MSG_PF0 :1;      ///<BIT [30] cfg_disable_ltr_clr_msg_pf0
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} PcieCfg1ForPf0_t;

/// @brief 0x310
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IATU_REGION_SEL             :7;      ///<BIT [6:0] IATU_REGION_SEL
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] Reserved
    } b;
} IatuRegionSelection_t;

/// @brief 0x314
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OB_PDCMP_DATA_WTC           :2;      ///<BIT [1:0] OB_PDCMP_DATA_WTC
        uint32_t OB_PDCMP_DATA_RTC           :2;      ///<BIT [3:2] OB_PDCMP_DATA_RTC
        uint32_t OB_PDCMP_DATA_KP            :3;      ///<BIT [6:4] OB_PDCMP_DATA_KP
        uint32_t OB_NPDCMP_WTC               :2;      ///<BIT [8:7] OB_NPDCMP_WTC
        uint32_t OB_NPDCMP_RTC               :2;      ///<BIT [10:9] OB_NPDCMP_RTC
        uint32_t OB_NPDCMP_KP                :3;      ///<BIT [13:11] OB_NPDCMP_KP
        uint32_t OB_CPL_C2A_CDC_WTC          :2;      ///<BIT [15:14] OB_CPL_C2A_CDC_WTC
        uint32_t OB_CPL_C2A_CDC_RTC          :2;      ///<BIT [17:16] OB_CPL_C2A_CDC_RTC
        uint32_t RSVD_18_20                  :3;      ///<BIT [20:18] OB_CPL_C2A_CDC_KP
        uint32_t OB_CCMP_DATA_WTC            :2;      ///<BIT [22:21] OB_CCMP_DATA_WTC
        uint32_t OB_CCMP_DATA_RTC            :2;      ///<BIT [24:23] OB_CCMP_DATA_RTC
        uint32_t RSVD_25_27                  :3;      ///<BIT [27:25] OB_CCMP_DATA_KP
        uint32_t RSVD_28_30                  :3;      ///<BIT [30:28] Reserved
        uint32_t MEM_CG_CTRL_DIS             :1;      ///<BIT [31] mem_cg_ctrl_dis
    } b;
} PcieX4AssistSramControl_t;

/// @brief 0x338
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LTR_MSG_FUNC_NUM            :6;      ///<BIT [5:0] LTR_MSG_FUNC_NUM
        uint32_t RESERVED                    :26;     ///<BIT [31:6] Reserved
    } b;
} LtrMessageFunctionNumber_t;

/// @brief 0x380
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PF_SEL_CFG_RD               :6;      ///<BIT [5:0] PF_SEL_CFG_RD
        uint32_t RESERVED                    :26;     ///<BIT [31:6] Reserved
    } b;
} PfSelForCfgRead_t;

/// @brief 0x400
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] Reserved
        uint32_t CFG_VF_EN_PFX               :1;      ///<BIT [4] CFG_VF_EN_PFx
        uint32_t RSVD_5_9                    :5;      ///<BIT [9:5] Reserved
        uint32_t CFG_RCB_PFX                 :1;      ///<BIT [10] CFG_RCB_PFx
        uint32_t CFG_PM_NO_SOFT_RST_PFX      :1;      ///<BIT [11] CFG_PM_NO_SOFT_RST_PFx
        uint32_t CFG_MEM_SPACE_EN_PFX        :1;      ///<BIT [12] CFG_MEM_SPACE_EN_PFx
        uint32_t RSVD_13                     :1;      ///<BIT [13] Reserved
        uint32_t CFG_MAX_RD_REQ_SIZE_PFX     :3;      ///<BIT [16:14] CFG_MAX_RD_REQ_SIZE_PFx
        uint32_t RSVD_17                     :1;      ///<BIT [17] Reserved
        uint32_t CFG_MAX_PAYLOAD_SIZE_PFX    :3;      ///<BIT [20:18] CFG_MAX_PAYLOAD_SIZE_PFx
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} PcieCoreCfgRegister1ForPfx_t;

/// @brief 0x408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_START_VF_PFX            :7;      ///<BIT [6:0] CFG_START_VF_PFx
        uint32_t RESERVED                    :25;     ///<BIT [31:7] Reserved
    } b;
} StartVfForPfx_t;

/// @brief 0x40C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_VF_MSIX_TABLE_OFFSET_PFX :29;     ///<BIT [28:0] CFG_VF_MSIX_TABLE_OFFSET_PFx
        uint32_t CFG_VF_MSIX_TABLE_BIR_PFX   :3;      ///<BIT [31:29] CFG_VF_MSIX_TABLE_BIR_PFx
    } b;
} VfMsixTableStatusForPfx_t;

/// @brief 0x410
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_VF_MSIX_PBA_OFFSET_PFX  :29;     ///<BIT [28:0] CFG_VF_MSIX_PBA_OFFSET_PFx
        uint32_t CFG_VF_MSIX_PBA_BIR_PFX     :3;      ///<BIT [31:29] CFG_VF_MSIX_PBA_BIR_PFx
    } b;
} VfMsixPbaStatusForPfx_t;

typedef struct
{
    PcieX4AssistPcieCoreGlobal0_t pcieX4AssistPcieCoreGlobal0;              // 0x0 : PCIe_Core_Global_0 / PCIe Core Global 0.
    PcieX2AssistPcieCoreGlobal1_t pcieX4AssistPcieCoreGlobal1;              // 0x4 : PCIe_Core_Global_1 / PCIe Core Global 1.
    uint32_t pcieX4AssistApplicationLtrLatency;                             // 0x8 : APP_LTR_LATENCY / Application LTR Latency.
    uint32_t pcieX4AssistApplicationLtrMessageLatency;                      // 0xC : APP_LTR_MSG_LATENCY / Application LTR Message Latency.
    PcieX4AssistPcieCoreCfg_t pcieX4AssistPcieCoreCfg;                      // 0x10 : PCI_Express_Core_Configure / PCI Express Core Configure.
    uint8_t rsvd14[80];                                                     // 0x14 : rsvd_14 / rsvd_14
    uint32_t pcieX4AssistCfgLtrMaximumLatency;                              // 0x64 : CFG_LTR_MAX_LATENCY / Configure LTR Maximum Latency.
    PcieX2AssistPcieCoreGeneralCfg_t pcieX4AssistPcieCoreGeneralCfg;        // 0x68 : PCIe_Core_General_Configuration / PCIe Core General Configuration.
    uint32_t pcieX4AssistCxplDebugInfo[2];                                  // 0x6C : CXPL_DEBUG_INFO[63:32] / CXPL Debug Info [63:32].
    CxplDebugInfoRelatedToElectricalIdle_t cxplDebugInfoRelatedToElectricalIdle;// 0x74 : CXPL_DEBUG_INFO_EI / CXPL debug info related to electrical idle.
    uint32_t pcieX4AssistRadmMessagePayload[2];                             // 0x78 : RADM_MSG_PAYLOAD[63:32] / RADM Message Payload [63:32].
    PcieX2AssistPcieCoreRadmGeneral0_t pcieX4AssistPcieCoreRadmGeneral0;    // 0x80 : PCIe_Core_RADM_General_0 / PCIe Core RADM General 0.
    PcieX4AssistPcieCoreRadmGeneral1_t pcieX4AssistPcieCoreRadmGeneral1;    // 0x84 : PCIe_Core_RADM_General_1 / PCIe Core RADM General 1.
    PcieX4AssistPcieCoreTargetGeneral0_t pcieX4AssistPcieCoreTargetGeneral0;// 0x88 : PCIe_Core_Target_General_0 / PCIe Core Target General 0.
    PcieX4AssistPcieCoreTargetGeneral1_t pcieX4AssistPcieCoreTargetGeneral1;// 0x8C : PCIe_Core_Target_General_1 / PCIe Core Target General 1.
    uint32_t pcieX4AssistVendorDefinedMessageData6332;                      // 0x90 : VEN_MSG_DATA[63:32] / Vendor Defined Message Data [63:32].
    uint8_t rsvd94[8];                                                      // 0x94 : rsvd_94 / rsvd_94
    uint32_t pcieX4AssistVendorDefinedMessageData310;                       // 0x9C : VEN_MSG_DATA[31:0] / Vendor Defined Message Data [31:0].
    PcieX4AssistPcieCoreVendorMessageGeneral0_t pcieX4AssistPcieCoreVendorMessageGeneral0;// 0xA0 : PCIe_Core_Vendor_Message_General_0 / PCIe Core Vendor Message General 0.
    PcieX4AssistPcieCoreVendorMessageGeneral1_t pcieX4AssistPcieCoreVendorMessageGeneral1;// 0xA4 : PCIe_Core_Vendor_Message_General_1 / PCIe Core Vendor Message General 1.
    PcieX4AssistPcieCoreGlobal2_t pcieX4AssistPcieCoreGlobal2;              // 0xA8 : PCI_Express_Core_Global_2 / PCI Express Core Global 2.
    PcieX4AssistPcieCoreGlobal3_t pcieX4AssistPcieCoreGlobal3;              // 0xAC : PCI_Express_Core_Global_3 / PCI Express Core Global 3.
    uint8_t rsvdB0[4];                                                      // 0xB0 : rsvd_b0 / rsvd_b0
    uint32_t flrVfActiveStatusIntrEnable310;                                // 0xB4 : FLR_VF_INT_EN_1 / FLR_VF_ACTIVE_STATUS Interrupt Enable [31:0].
    uint32_t flrVfDoneFromPcieCore;                                         // 0xB8 : FLR_VF_DONE_1 / FLR_VF_DONE from PCie Core.
    uint32_t flrVfActiveStatusFromPcieCore310;                              // 0xBC : FLR_VF_ACTIVE_STATUS_1 / FLR_VF_ACTIVE_STATUS from PCIe Core [31:0].
    PcieX2AssistPcieCoreReferenceClockRx_t pcieX4AssistPcieCoreReferenceClockRx;// 0xC0 : PCI_Express_Core_Reference_Clock_RX / PCI Express Core Reference Clock RX.
    PcieX2AssistPcieCoreFom_t pcieX4AssistPcieCoreFom;                      // 0xC4 : PCI_Express_Core_FOM / PCI Express Core FOM.
    uint8_t rsvdC8[12];                                                     // 0xC8 : rsvd_c8 / rsvd_c8
    PcieX2AssistPcieCoreIntrStatus_t pcieX4AssistPcieCoreIntrStatus;        // 0xD4 : PCIe_Core_Int_Status / PCIe Core Interrupt Status.
    PcieX2AssistPcieCoreIntrEnable_t pcieX4AssistPcieCoreIntrEnable;        // 0xD8 : PCIe_Core_Int_Enable / PCIe Core Interrupt Enable.
    PcieX2AssistPcieCoreLtrMessageControl_t pcieX4AssistPcieCoreLtrMessageControl;// 0xDC : PCIe_Core_LTR_Message_Control / PCIe Core LTR Message Control.
    uint32_t pcieX4AssistLtrEnableValue;                                    // 0xE0 : LTR_EN_VAL / LTR Enable Value.
    uint32_t pcieX4AssistLtrMessageL12Value;                                // 0xE4 : LTR_MSG_L1_2 / LTR Message L1.2 Value.
    uint32_t pcieX4AssistLtrFirmware0Value;                                 // 0xE8 : LTR_FW0_VAL / LTR Firmware 0 Value.
    uint32_t pcieX4AssistLtrFirmware1Value;                                 // 0xEC : LTR_FW1_VAL / LTR Firmware 1 Value.
    uint32_t pcieX4AssistLtrFirmware2Value;                                 // 0xF0 : LTR_FW2_VAL / LTR Firmware 2 Value.
    uint32_t pcieX4AssistLtrFirmware3Value;                                 // 0xF4 : LTR_FW3_VAL / LTR Firmware 3 Value.
    PcieX2AssistPcieCoreErrorCount0_t pcieX4AssistPcieCoreErrorCount0[3];   // 0xF8 : PCIe_Core_Error_Count_0 / PCIe Core Error Count 0.
    uint8_t rsvd104[12];                                                    // 0x104 : rsvd_104 / rsvd_104
    PcieX2AssistPcieCoreDrsFrsReady_t pcieX4AssistPcieCoreDrsFrsReady;      // 0x110 : PCIe_Core_DRS_FRS_Ready / PCIe Core DRS FRS Ready.
    uint32_t flrVfIntr310;                                                  // 0x114 : FLR_VF_INT_1 / FLR VF Interrupt [31:0].
    PcieX2AssistPcieCoreErrorCount3_t pcieX4AssistPcieCoreErrorCount3;      // 0x118 : PCIe_Core_Error_Count_3 / PCIe Core Error Count 3.
    uint8_t rsvd11c[12];                                                    // 0x11C : rsvd_11c / rsvd_11c
    uint32_t functionReadyStatusSet310;                                     // 0x128 : FRS_VF_READY_1 / Function Ready Status Set [31:0].
    uint8_t rsvd12c[12];                                                    // 0x12C : rsvd_12c / rsvd_12c
    PcieX4AssistPowerBudgetControl_t pcieX4AssistPowerBudgetControl;        // 0x138 : Power_Budget_Control / Power Budget Control.
    uint32_t pcieX4AssistPowerBudgetData[8];                                // 0x13C : PWR_BUDGET_DATA_0 / Power Budget Data 0.
    uint32_t pcieX4AssistPowerBudgetDataFirmware;                           // 0x15C : PWR_BUDGET_DATA_FW / Power Budget Data Firmware.
    PcieX4AssistMemoryRtcWtcReg1_t pcieX4AssistMemoryRtcWtcReg1;            // 0x160 : Memory_RTC_/_WTC_Reg_1 / Memory RTC / WTC Reg 1.
    PcieX2AssistMemoryRtcWtcReg2_t pcieX4AssistMemoryRtcWtcReg2;            // 0x164 : Memory_RTC_/_WTC_Reg_2 / Memory RTC / WTC Reg 2.
    PcieX2AssistMemoryRtcWtcReg3_t pcieX4AssistMemoryRtcWtcReg3;            // 0x168 : Memory_RTC_/_WTC_Reg_3 / Memory RTC / WTC Reg 3.
    FunctionSelection_t functionSelection;                                  // 0x16C : Function_Selection / Function Selection.
    uint8_t rsvd170[144];                                                   // 0x170 : rsvd_170 / rsvd_170
    PcieX2AssistErrorStatus_t pcieX4AssistErrorStatus;                      // 0x200 : Error_Status / Error Status.
    PcieX2AssistErrorStatusIntrEnable_t pcieX4AssistErrorStatusIntrEnable;  // 0x204 : Error_Status_Int_En / Error status interrupt enable.
    uint8_t rsvd208[48];                                                    // 0x208 : rsvd_208 / rsvd_208
    uint32_t requestRetryEnableForPf031;                                    // 0x238 : APP_PF_REQ_RETRY_EN_PF0_31 / Request Retry Enable for PF0_31.
    uint32_t requestRetryEnableForPf6332;                                   // 0x23C : APP_PF_REQ_RETRY_EN_PF63_32 / Request Retry Enable for PF63_32.
    uint32_t requestRetryEnableForVf;                                       // 0x240 : APP_VF_REQ_RETRY_EN / Request Retry Enable for VF.
    uint8_t rsvd244[4];                                                     // 0x244 : rsvd_244 / rsvd_244
    PcieX2AssistAxiMasterPedingRequestCount_t pcieX4AssistAxiMasterPedingRequestCount;// 0x248 : AXI Master Peding Request Count / AXI Master Peding Request Count
    PcieX2AssistAxiSlavePedingRequestCount_t pcieX4AssistAxiSlavePedingRequestCount;// 0x24C : AXI Slave Peding Request Count / AXI Slave Peding Request Count
    PcieX2AssistSramCtrl1_t pcieX4AssistSramCtrl1;                          // 0x250 : SRAM_CTRL1 / SRAM_CTRL1.
    uint32_t flrPfActiveStatusForPf3263FlrPfActivePf3263;                   // 0x254 : FLR_PF_ACTIVE_PF32_63 / FLR PF active status for PF32_63.
    uint32_t flrPfActiveIntrStatusForPf3263FlrPfActiveIntStatusPf3263;      // 0x258 : FLR_PF_ACTIVE_INT_STATUS_PF32_63 / FLR PF active interrupt status for PF32_63.
    uint32_t flrPfActiveIntrEnableForPf3263FlrPfActiveIntEnPf3263;          // 0x25C : FLR_PF_ACTIVE_INT_EN_PF32_63 / FLR PF active interrupt enable for PF32_63.
    uint32_t flrPfDoneForPf3263FlrPfDonePf3263;                             // 0x260 : FLR_PF_DONE_PF32_63. / FLR PF done for PF32_63.
    uint32_t pmXmtPmeForPf3263PmXmtPmePf3263;                               // 0x264 : PM_XMT_PME_PF32_63 / PM_XMT_PME for PF32_63.
    uint32_t outboundPowerupCommandForPf3263OutbandPwrupCmdPf3263;          // 0x268 : OUTBAND_PWRUP_CMD_PF32_63 / Outbound powerup command for PF32_63.
    uint32_t pmeStatusForPf3263PmStatusPf3263;                              // 0x26C : PM_STATUS_PF32_63 / PME status for PF32_63.
    uint32_t systemIntrStatusForPf3263SysIntStatusPf3263;                   // 0x270 : SYS_INT_STATUS_PF32_63 / System interrupt status for PF32_63.
    uint32_t dpaSubstateUpdateIntrStatusForPf3263DpaSubstateUpdateIntStatusPf3263;// 0x274 : DPA_SUBSTATE_UPDATE_INT_STATUS_PF32_63 / DPA substate update interrupt status for PF32_63.
    uint32_t dpaSubstateUpdateIntrEnableForPf3263DpaSubstateUpdateIntEnPf3263;// 0x278 : DPA_SUBSTATE_UPDATE_INT_EN_PF32_63 / DPA substate update interrupt enable for PF32_63.
    uint32_t pfFrsReadyForPf3263PfFrsReadyPf3263;                           // 0x27C : PF_FRS_READY_PF32_63 / PF FRS ready for PF32_63.
    uint32_t pfFrsGrantForPf3263PfFrsGrantPf3263;                           // 0x280 : PF_FRS_GRANT_PF32_63 / PF FRS grant for PF32_63.
    uint32_t cfgPowerBudgetSelIntrStatusForPf3263CfgPwrBudgetSelIntStatusPf3263;// 0x284 : CFG_PWR_BUDGET_SEL_INT_STATUS_PF32_63 / CFG power budget sel interrupt status for PF32_63.
    uint32_t cfgPowerBudgetSelIntrEnableForPf3263CfgPwrBudgetSelIntEnPf3263;// 0x288 : CFG_PWR_BUDGET_SEL_INT_EN_PF32_63 / CFG power budget sel interrupt enable for PF32_63.
    uint32_t vpdIntrStatusForPf3263CfgVpdIntStatusPf3263;                   // 0x28C : CFG_VPD_INT_STATUS_PF32_63 / VPD interrupt status for PF32_63.
    uint32_t vpdIntrEnableForPf3263CfgVpdIntEnPf3263;                       // 0x290 : CFG_VPD_INT_EN_PF32_63 / VPD interrupt enable for PF32_63.
    uint32_t cfgBusterMasterEnableStatusForPf3263CfgBusMasterEnPf3263;      // 0x294 : CFG_BUS_MASTER_EN_PF32_63 / CFG buster master enable status for PF32_63.
    uint32_t cfgBusterMasterEnableIntrStatusForPf3263CfgBusMasterEnIntStatusPf3263;// 0x298 : CFG_BUS_MASTER_EN_INT_STATUS_PF32_63 / CFG buster master enable interrupt status for PF32_63.
    uint32_t cfgBusterMasterEnableIntrEnableForPf3263CfgBusMasterEnIntEnPf3263;// 0x29C : CFG_BUS_MASTER_EN_INT_EN_PF32_63 / CFG buster master enable interrupt enable for PF32_63.
    uint32_t d3HotEnterIntrStatusForPf3263D3HotEnterIntStatusPf3263;        // 0x2A0 : D3_HOT_ENTER_INT_STATUS_PF32_63 / D3 hot enter interrupt status for PF32_63.
    uint32_t d3HotEnterIntrEnableForPf3263D3HotEnterIntEnPf3263;            // 0x2A4 : D3_HOT_ENTER_INT_EN_PF32_63 / D3 hot enter interrupt enable for PF32_63.
    uint32_t d3HotExitIntrStatusForPf3263D3HotExitIntStatusPf3263;          // 0x2A8 : D3_HOT_EXIT_INT_STATUS_PF32_63 / D3 hot exit interrupt status for PF32_63.
    uint32_t d3HotExitIntrEnableForPf3263D3HotExitIntEnPf3263;              // 0x2AC : D3_HOT_EXIT_INT_EN_PF32_63 / D3 hot exit interrupt enable for PF32_63
    PcieX2AssistCiiRegisterAddress0_t pcieX4AssistCiiRegisterAddress0[8];   // 0x2B0 : CII_REG_ADDR0 / CII register address 0~7.
    uint32_t ciiOverrideData;                                               // 0x2D0 : CII_LBC_OVERRIDE_DATA / CII override data
    CiiOverrideCplStatus_t ciiOverrideCplStatus;                            // 0x2D4 : CII_LBC_CPL_STATUS / CII override CPL status
    uint32_t cfgAccessData;                                                 // 0x2D8 : LBC_CII_DATA / CFG access data
    uint8_t rsvd2dc[20];                                                    // 0x2DC : rsvd_2dc / rsvd_2dc
    PcieX2AssistCiiRegisterControl_t pcieX4AssistCiiRegisterControl;        // 0x2F0 : CII_REG_CONTROL / CII register control.
    PcieX4AssistCiiHeader0_t pcieX4AssistCiiHeader0;                        // 0x2F4 : CII_HDR_0 / CII header 0.
    PcieX4AssistCiiHeader1_t pcieX4AssistCiiHeader1;                        // 0x2F8 : CII_HDR_1 / CII header 1.
    PcieX4AssistCiiHeader2_t pcieX4AssistCiiHeader2;                        // 0x2FC : CII_HDR_2 / CII header 2.
    uint8_t rsvd300[8];                                                     // 0x300 : rsvd_300 / rsvd_300
    PcieCfg1ForPf0_t pcieCfg1ForPf0;                                        // 0x308 : PCIE_CFG_1_PF0 / PCIe configuration 1 for PF0.
    PcieX2AssistMiscellaneousStatus2_t pcieX4AssistMiscellaneousStatus2;    // 0x30C : MISC_STATUS_2 / Miscellaneous status 2.
    IatuRegionSelection_t iatuRegionSelection;                              // 0x310 : IATU_REGION_SEL / iATU region selection
    PcieX4AssistSramControl_t pcieX4AssistSramControl;                      // 0x314 : SRAM_CTRL / SRAM control.
    uint8_t rsvd318[8];                                                     // 0x318 : rsvd_318 / rsvd_318
    uint32_t flrPfActiveStatusForPf031FlrPfActivePf031;                     // 0x320 : FLR_PF_ACTIVE_PF0_31 / FLR PF active status for PF0_31.
    uint32_t flrPfActiveIntrStatusForPf031FlrPfActiveIntStatusPf031;        // 0x324 : FLR_PF_ACTIVE_INT_STATUS_PF0_31 / FLR PF active interrupt status for PF0_31.
    uint32_t flrPfActiveIntrEnableForPf031FlrPfActiveIntEnPf031;            // 0x328 : FLR_PF_ACTIVE_INT_EN_PF0_31 / FLR PF active interrupt enable for PF0_31.
    uint32_t flrPfDoneForPf031FlrPfDonePf031;                               // 0x32C : FLR_PF_DONE_PF0_31 / FLR PF done for PF0_31.
    uint32_t pmXmtPmeForPf031PmXmtPmePf031;                                 // 0x330 : PM_XMT_PME_PF0_31 / PM_XMT_PME for PF0_31.
    uint32_t outboundPowerupCommandForPf031OutbandPwrupCmdPf031;            // 0x334 : OUTBAND_PWRUP_CMD_PF0_31 / Outbound powerup command for PF0_31.
    LtrMessageFunctionNumber_t ltrMessageFunctionNumber;                    // 0x338 : LTR_MSG_FUNC_NUM / LTR message function number.
    uint32_t pmeStatusForPf031PmStatusPf031;                                // 0x33C : PM_STATUS_PF0_31 / PME status for PF0_31.
    uint32_t systemIntrStatusForPf031SysIntStatusPf031;                     // 0x340 : SYS_INT_STATUS_PF0_31 / System interrupt status for PF0_31.
    uint32_t dpaSubstateUpdateIntrStatusForPf031DpaSubstateUpdateIntStatusPf031;// 0x344 : DPA_SUBSTATE_UPDATE_INT_STATUS_PF0_31 / DPA substate update interrupt status for PF0_31.
    uint32_t dpaSubstateUpdateIntrEnableForPf031DpaSubstateUpdateIntEnPf031;// 0x348 : DPA_SUBSTATE_UPDATE_INT_EN_PF0_31 / DPA substate update interrupt enable for PF0_31.
    uint32_t pfFrsReadyForPf031PfFrsReadyPf031;                             // 0x34C : PF_FRS_READY_PF0_31 / PF FRS ready for PF0_31.
    uint32_t pfFrsGrantForPf031PfFrsGrantPf031;                             // 0x350 : PF_FRS_GRANT_PF0_31 / PF FRS grant for PF0_31.
    uint32_t cfgPowerBudgetSelIntrStatusForPf031CfgPwrBudgetSelIntStatusPf031;// 0x354 : CFG_PWR_BUDGET_SEL_INT_STATUS_PF0_31 / CFG power budget sel interrupt status for PF0_31.
    uint32_t cfgPowerBudgetSelIntrEnableForPf031CfgPwrBudgetSelIntEnPf031;  // 0x358 : CFG_PWR_BUDGET_SEL_INT_EN_PF0_31 / CFG power budget sel interrupt enable for PF0_31.
    uint32_t vpdIntrStatusForPf031CfgVpdIntStatusPf031;                     // 0x35C : CFG_VPD_INT_STATUS_PF0_31 / VPD interrupt status for PF0_31.
    uint32_t vpdIntrEnableForPf031CfgVpdIntEnPf031;                         // 0x360 : CFG_VPD_INT_EN_PF0_31 / VPD interrupt enable for PF0_31.
    uint32_t cfgBusterMasterEnableStatusForPf031CfgBusMasterEnPf031;        // 0x364 : CFG_BUS_MASTER_EN_PF0_31 / CFG buster master enable status for PF0_31.
    uint32_t cfgBusterMasterEnableIntrStatusForPf031CfgBusMasterEnIntStatusPf031;// 0x368 : CFG_BUS_MASTER_EN_INT_STATUS_PF0_31 / CFG buster master enable interrupt status for PF0_31.
    uint32_t cfgBusterMasterEnableIntrEnableForPf031CfgBusMasterEnIntEnPf031;// 0x36C : CFG_BUS_MASTER_EN_INT_EN_PF0_31 / CFG buster master enable interrupt enable for PF0_31.
    uint32_t d3HotEnterIntrStatusForPf031D3HotEnterIntStatusPf031;          // 0x370 : D3_HOT_ENTER_INT_STATUS_PF0_31 / D3 hot enter interrupt status for PF0_31.
    uint32_t d3HotEnterIntrEnableForPf031D3HotEnterIntEnPf031;              // 0x374 : D3_HOT_ENTER_INT_EN_PF0_31 / D3 hot enter interrupt enable for PF0_31.
    uint32_t d3HotExitIntrStatusForPf031D3HotExitIntStatusPf031;            // 0x378 : D3_HOT_EXIT_INT_STATUS_PF0_31 / D3 hot exit interrupt status for PF0_31.
    uint32_t d3HotExitIntrEnableForPf031D3HotExitIntEnPf031;                // 0x37C : D3_HOT_EXIT_INT_EN_PF0_31 / D3 hot exit interrupt enable for PF0_31
    PfSelForCfgRead_t pfSelForCfgRead;                                      // 0x380 : PF_SEL_CFG_RD / PF sel for configuration read.
    uint8_t rsvd384[124];                                                   // 0x384 : rsvd_384 / rsvd_384
    PcieCoreCfgRegister1ForPfx_t pcieCoreCfgRegister1ForPfx;                // 0x400 : PCIE_CORE_CFG_1_PFx / PCIe core configuration register 1 for PFx.
    uint32_t ltrMaxLatencyForPfx;                                           // 0x404 : CFG_LTR_MAX_LATENCY_PFx / LTR max latency for PFx.
    StartVfForPfx_t startVfForPfx;                                          // 0x408 : CFG_START_VF_PFx / Start VF for PFx.
    VfMsixTableStatusForPfx_t vfMsixTableStatusForPfx;                      // 0x40C : CFG_VF_MSIX_TBL_STATUS_PFx / VF MSIX table status for PFx.
    VfMsixPbaStatusForPfx_t vfMsixPbaStatusForPfx;                          // 0x410 : CFG_VF_MSIX_PBA_STATUS_PFx / VF MSIX PBA status for PFx.
    uint8_t rsvd414[12];                                                    // 0x414 : rsvd_414 / rsvd_414
    uint32_t pcieX4AssistCfgBar0Limit[2];                                   // 0x420 : CFG_BAR0_LIMIT[31:0] / Configure BAR 0 Limit [31:0].
    uint32_t pcieX4AssistCfgBar0Start[2];                                   // 0x428 : CFG_BAR0_START[31:0] / Configure BAR 0 Start [31:0].
    uint32_t pcieX4AssistCfgBar1Limit;                                      // 0x430 : CFG_BAR1_LIMIT / Configuration BAR 1 Limit.
    uint32_t pcieX4AssistCfgBar1Start;                                      // 0x434 : CFG_BAR1_START / Configure BAR 1 Start.
    uint32_t pcieX4AssistCfgBar2Limit310;                                   // 0x438 : CFG_BAR2_LIMIT[31:0] / Configure BAR 2 Limit [31:0].
    uint32_t pcieX4AssistCfgBar2Limit6332;                                  // 0x43C : CFG_BAR2_LIMIT[63:32] / Configuration BAR2 Limit [63:32].
    uint32_t pcieX4AssistCfgBar2Start[2];                                   // 0x440 : CFG_BAR2_START[31:0] / Configure BAR 2 Start [31:0].
    uint32_t pcieX4AssistCfgBar3Limit;                                      // 0x448 : CFG_BAR3_LIMIT / Configure BAR3 Limit.
    uint32_t pcieX4AssistCfgBar3Start;                                      // 0x44C : CFG_BAR3_START / Configure BAR 3 Start.
    uint32_t pcieX4AssistCfgBar4Limit;                                      // 0x450 : CFG_BAR4_LIMIT[31:0] / Configure BAR 4 Limit.
    uint32_t pcieX4AssistCfgBar4Limit0;                                     // 0x454 : CFG_BAR4_LIMIT[63:32] / Configure BAR 4 Limit 0.
    uint32_t pcieX4AssistCfgBar4Start[2];                                   // 0x458 : CFG_BAR4_START[31:0] / Configure BAR 4 Start [31:0].
    uint32_t pcieX4AssistCfgBar5Limit;                                      // 0x460 : CFG_BAR5_LIMIT / Configure BAR 5 Limit.
    uint32_t pcieX4AssistCfgBar5Start;                                      // 0x464 : CFG_BAR5_START / Configure BAR 5 Start.
    uint32_t pcieX4AssistCfgExpansionRomLimit;                              // 0x468 : CFG_EXP_ROM_LIMIT / Configure Expansion ROM Limit.
    uint32_t pcieX4AssistCfgExpansionRomStart;                              // 0x46C : CFG_EXP_ROM_START / Configure Expansion ROM Start.
} PcieX4Assist_t;

COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreGlobal0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistApplicationLtrLatency)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistApplicationLtrMessageLatency)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreCfg)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgLtrMaximumLatency)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCxplDebugInfo)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cxplDebugInfoRelatedToElectricalIdle)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistRadmMessagePayload)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreRadmGeneral1)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreTargetGeneral0)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreTargetGeneral1)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistVendorDefinedMessageData6332)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistVendorDefinedMessageData310)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreVendorMessageGeneral0)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreVendorMessageGeneral1)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreGlobal2)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPcieCoreGlobal3)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrVfActiveStatusIntrEnable310)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrVfDoneFromPcieCore)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrVfActiveStatusFromPcieCore310)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrEnableValue)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrMessageL12Value)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrFirmware0Value)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrFirmware1Value)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrFirmware2Value)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistLtrFirmware3Value)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrVfIntr310)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,functionReadyStatusSet310)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPowerBudgetControl)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPowerBudgetData)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistPowerBudgetDataFirmware)==0x15C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistMemoryRtcWtcReg1)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,functionSelection)==0x16C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,requestRetryEnableForPf031)==0x238,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,requestRetryEnableForPf6332)==0x23C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,requestRetryEnableForVf)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveStatusForPf3263FlrPfActivePf3263)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveIntrStatusForPf3263FlrPfActiveIntStatusPf3263)==0x258,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveIntrEnableForPf3263FlrPfActiveIntEnPf3263)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfDoneForPf3263FlrPfDonePf3263)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pmXmtPmeForPf3263PmXmtPmePf3263)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,outboundPowerupCommandForPf3263OutbandPwrupCmdPf3263)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pmeStatusForPf3263PmStatusPf3263)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,systemIntrStatusForPf3263SysIntStatusPf3263)==0x270,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,dpaSubstateUpdateIntrStatusForPf3263DpaSubstateUpdateIntStatusPf3263)==0x274,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,dpaSubstateUpdateIntrEnableForPf3263DpaSubstateUpdateIntEnPf3263)==0x278,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pfFrsReadyForPf3263PfFrsReadyPf3263)==0x27C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pfFrsGrantForPf3263PfFrsGrantPf3263)==0x280,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgPowerBudgetSelIntrStatusForPf3263CfgPwrBudgetSelIntStatusPf3263)==0x284,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgPowerBudgetSelIntrEnableForPf3263CfgPwrBudgetSelIntEnPf3263)==0x288,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vpdIntrStatusForPf3263CfgVpdIntStatusPf3263)==0x28C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vpdIntrEnableForPf3263CfgVpdIntEnPf3263)==0x290,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableStatusForPf3263CfgBusMasterEnPf3263)==0x294,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableIntrStatusForPf3263CfgBusMasterEnIntStatusPf3263)==0x298,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableIntrEnableForPf3263CfgBusMasterEnIntEnPf3263)==0x29C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotEnterIntrStatusForPf3263D3HotEnterIntStatusPf3263)==0x2A0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotEnterIntrEnableForPf3263D3HotEnterIntEnPf3263)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotExitIntrStatusForPf3263D3HotExitIntStatusPf3263)==0x2A8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotExitIntrEnableForPf3263D3HotExitIntEnPf3263)==0x2AC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,ciiOverrideData)==0x2D0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,ciiOverrideCplStatus)==0x2D4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgAccessData)==0x2D8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCiiHeader0)==0x2F4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCiiHeader1)==0x2F8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCiiHeader2)==0x2FC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieCfg1ForPf0)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,iatuRegionSelection)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistSramControl)==0x314,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveStatusForPf031FlrPfActivePf031)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveIntrStatusForPf031FlrPfActiveIntStatusPf031)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfActiveIntrEnableForPf031FlrPfActiveIntEnPf031)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,flrPfDoneForPf031FlrPfDonePf031)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pmXmtPmeForPf031PmXmtPmePf031)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,outboundPowerupCommandForPf031OutbandPwrupCmdPf031)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,ltrMessageFunctionNumber)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pmeStatusForPf031PmStatusPf031)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,systemIntrStatusForPf031SysIntStatusPf031)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,dpaSubstateUpdateIntrStatusForPf031DpaSubstateUpdateIntStatusPf031)==0x344,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,dpaSubstateUpdateIntrEnableForPf031DpaSubstateUpdateIntEnPf031)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pfFrsReadyForPf031PfFrsReadyPf031)==0x34C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pfFrsGrantForPf031PfFrsGrantPf031)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgPowerBudgetSelIntrStatusForPf031CfgPwrBudgetSelIntStatusPf031)==0x354,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgPowerBudgetSelIntrEnableForPf031CfgPwrBudgetSelIntEnPf031)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vpdIntrStatusForPf031CfgVpdIntStatusPf031)==0x35C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vpdIntrEnableForPf031CfgVpdIntEnPf031)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableStatusForPf031CfgBusMasterEnPf031)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableIntrStatusForPf031CfgBusMasterEnIntStatusPf031)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,cfgBusterMasterEnableIntrEnableForPf031CfgBusMasterEnIntEnPf031)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotEnterIntrStatusForPf031D3HotEnterIntStatusPf031)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotEnterIntrEnableForPf031D3HotEnterIntEnPf031)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotExitIntrStatusForPf031D3HotExitIntStatusPf031)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,d3HotExitIntrEnableForPf031D3HotExitIntEnPf031)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pfSelForCfgRead)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieCoreCfgRegister1ForPfx)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,ltrMaxLatencyForPfx)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,startVfForPfx)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vfMsixTableStatusForPfx)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,vfMsixPbaStatusForPfx)==0x410,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar0Limit)==0x420,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar0Start)==0x428,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar1Limit)==0x430,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar1Start)==0x434,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar2Limit310)==0x438,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar2Limit6332)==0x43C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar2Start)==0x440,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar3Limit)==0x448,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar3Start)==0x44C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar4Limit)==0x450,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar4Limit0)==0x454,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar4Start)==0x458,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar5Limit)==0x460,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgBar5Start)==0x464,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgExpansionRomLimit)==0x468,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX4Assist_t,pcieX4AssistCfgExpansionRomStart)==0x46C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PcieX4Assist_t rPcieAssistX4; ///< 0x10080000
