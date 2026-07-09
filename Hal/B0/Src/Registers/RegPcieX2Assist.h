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
//! @brief PCI_Express_x2_Assist_Registers Registers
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
        uint32_t PM_STATUS                   :1;      ///<BIT [9] PM_STATUS
        uint32_t PM_LINKST_IN_L0S            :1;      ///<BIT [10] PM_LINKST_IN_L0S
        uint32_t PM_CUR_STATE                :3;      ///<BIT [13:11] PM_CUR_STATE
        uint32_t OUTBAND_PWRUP_CMD           :1;      ///<BIT [14] OUTBAND_PWRUP_CMD
        uint32_t LINK_TIMEOUT_FLUSH_NOT      :1;      ///<BIT [15] LINK_TIMEOUT_FLUSH_NOT
        uint32_t APPS_PM_XMT_PME             :1;      ///<BIT [16] APPS_PM_XMT_PME
        uint32_t APP_SRIS_MODE               :1;      ///<BIT [17] APP_SRIS_MODE
        uint32_t APP_REQ_RETRY_EN            :1;      ///<BIT [18] APP_REQ_RETRY_EN
        uint32_t APP_REQ_EXIT_L1             :1;      ///<BIT [19] APP_REQ_EXIT_L1
        uint32_t APP_REQ_ENTR_L1             :1;      ///<BIT [20] APP_REQ_ENTR_L1
        uint32_t APP_READY_ENTR_L23          :1;      ///<BIT [21] APP_READY_ENTR_L23
        uint32_t APP_LTSSM_ENABLE            :1;      ///<BIT [22] APP_LTSSM_ENABLE
        uint32_t APP_LTR_MSG_REQ             :1;      ///<BIT [23] APP_LTR_MSG_REQ
        uint32_t APP_LTR_MSG_GRANT           :1;      ///<BIT [24] APP_LTR_MSG_GRANT
        uint32_t APP_LTR_MSG_FUNC_NUM        :1;      ///<BIT [25] APP_LTR_MSG_FUNC_NUM
        uint32_t APP_INIT_RST                :1;      ///<BIT [26] APP_INIT_RST
        uint32_t RSVD_27_28                  :2;      ///<BIT [28:27] reserved
        uint32_t APP_FLR_PF_DONE             :1;      ///<BIT [29] APP_FLR_PF_DONE
        uint32_t APP_CLK_PM_EN               :1;      ///<BIT [30] APP_CLK_PM_EN
        uint32_t LTR_EN                      :1;      ///<BIT [31] LTR_EN
    } b;
} PcieX2AssistPcieCoreGlobal0_t;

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
        uint32_t FLR_PF_ACTIVE_STATUS        :1;      ///<BIT [30] FLR_PF_ACTIVE_STATUS
        uint32_t CFG_BUS_MASTER_EN           :1;      ///<BIT [31] CFG_BUS_MASTER_EN
    } b;
} PcieX2AssistPcieCoreCfg_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] reserved
        uint32_t CXPL_DEBUG_INFO_EI          :16;     ///<BIT [31:16] CXPL_DEBUG_INFO_EI
    } b;
} PcieCoreCxplDebug2_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_14                   :15;     ///<BIT [14:0] reserved
        uint32_t RADMX_CMPOSER_LOOKUP_ERR    :1;      ///<BIT [15] RADMX_CMPOSER_LOOKUP_ERR
        uint32_t RADM_CPL_TIMEOUT            :1;      ///<BIT [16] RADM_CPL_TIMEOUT
        uint32_t RADM_VENDOR_MSG             :1;      ///<BIT [17] RADM_VENDOR_MSG
        uint32_t RADM_TIMEOUT_VFUNC_NUM      :1;      ///<BIT [18] RADM_TIMEOUT_VFUNC_NUM
        uint32_t RADM_TIMEOUT_VFUNC_ACTIVE   :1;      ///<BIT [19] RADM_TIMEOUT_VFUNC_ACTIVE
        uint32_t RADM_TIMEOUT_FUNC_NUM       :1;      ///<BIT [20] RADM_TIMEOUT_FUNC_NUM
        uint32_t RADM_TIMEOUT_CPL_TC         :3;      ///<BIT [23:21] RADM_TIMEOUT_CPL_TC
        uint32_t RADM_TIMEOUT_CPL_TAG        :8;      ///<BIT [31:24] RADM_TIMEOUT_CPL_TAG
    } b;
} PcieX2AssistPcieCoreRadmGeneral1_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_9                    :10;     ///<BIT [9:0] reserved
        uint32_t TRGT_LOOKUP_ID              :10;     ///<BIT [19:10] TRGT_LOOKUP_ID
        uint32_t TRGT_TIMEOUT_LOOKUP_ID      :10;     ///<BIT [29:20] TRGT_TIMEOUT_LOOKUP_ID
        uint32_t TRGT_LOOKUP_EMPTY           :1;      ///<BIT [30] TRGT_LOOKUP_EMPTY
        uint32_t TRGT_CPL_TIMEOUT            :1;      ///<BIT [31] TRGT_CPL_TIMEOUT
    } b;
} PcieX2AssistPcieCoreTargetGeneral0_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] reserved
        uint32_t TRGT_TIMEOUT_CPL_VFUNC_NUM  :1;      ///<BIT [8] TRGT_TIMEOUT_CPL_VFUNC_NUM
        uint32_t TRGT_TIMEOUT_CPL_VFUNC_ACTIVE :1;      ///<BIT [9] TRGT_TIMEOUT_CPL_VFUNC_ACTIVE
        uint32_t RSVD_10                     :1;      ///<BIT [10] reserved
        uint32_t TRGT_TIMEOUT_CPL_TC         :3;      ///<BIT [13:11] TRGT_TIMEOUT_CPL_TC
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t TRGT_TIMEOUT_CPL_LEN        :12;     ///<BIT [26:15] TRGT_TIMEOUT_CPL_LEN
        uint32_t RSVD_27                     :1;      ///<BIT [27] reserved
        uint32_t TRGT_TIMEOUT_CPL_FUNC_NUM   :1;      ///<BIT [28] TRGT_TIMEOUT_CPL_FUNC_NUM
        uint32_t RSVD_29                     :1;      ///<BIT [29] reserved
        uint32_t TRGT_TIMEOUT_CPL_ATTR       :2;      ///<BIT [31:30] TRGT_TIMEOUT_CPL_ATTR
    } b;
} PcieX2AssistPcieCoreTargetGeneral1_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VEN_MSG_TAG                 :8;      ///<BIT [7:0] VEN_MSG_TAG
        uint32_t VEN_MSG_REQ                 :1;      ///<BIT [8] VEN_MSG_REQ
        uint32_t VEN_MSG_LEN                 :10;     ///<BIT [18:9] VEN_MSG_LEN
        uint32_t RSVD_19                     :1;      ///<BIT [19] reserved
        uint32_t VEN_MSG_FUNC_NUM            :1;      ///<BIT [20] VEN_MSG_FUNC_NUM
        uint32_t VEN_MSG_FMT                 :2;      ///<BIT [22:21] VEN_MSG_FMT
        uint32_t VEN_MSG_EP                  :1;      ///<BIT [23] VEN_MSG_EP
        uint32_t VEN_MSG_CODE                :8;      ///<BIT [31:24] VEN_MSG_CODE
    } b;
} PcieX2AssistPcieCoreVendorMessageGeneral0_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_18                   :19;     ///<BIT [18:0] reserved
        uint32_t VEN_MSG_ATTR                :2;      ///<BIT [20:19] VEN_MSG_ATTR
        uint32_t VEN_MSG_VFUNC_NUM           :1;      ///<BIT [21] VEN_MSG_VFUNC_NUM
        uint32_t VEN_MSG_VFUNC_ACTIVE        :1;      ///<BIT [22] VEN_MSG_VFUNC_ACTIVE
        uint32_t VEN_MSG_TYPE                :5;      ///<BIT [27:23] VEN_MSG_TYPE
        uint32_t VEN_MSG_TD                  :1;      ///<BIT [28] VEN_MSG_TD
        uint32_t VEN_MSG_TC                  :3;      ///<BIT [31:29] VEN_MSG_TC
    } b;
} PcieX2AssistPcieCoreVendorMessageGeneral1_t;

/// @brief 0xA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] Reserved
        uint32_t PF_FRS_GRANT                :1;      ///<BIT [7] PF_FRS_GRANT
        uint32_t RSVD_8_12                   :5;      ///<BIT [12:8] reserved
        uint32_t CFG_LINK_EQ_REQ_INT         :1;      ///<BIT [13] CFG_LINK_EQ_REQ_INT
        uint32_t CFG_VPD_INT_DIRECT          :1;      ///<BIT [14] CFG_VPD_INT_DIRECT
        uint32_t SYS_INT_STATUS              :1;      ///<BIT [15] SYS_INT_STATUS
        uint32_t DPA_SUBSTATE_UPDATE         :1;      ///<BIT [16] DPA_SUBSTATE_UPDATE
        uint32_t RSVD_17_23                  :7;      ///<BIT [23:17] reserved
        uint32_t FLR_PF_INT_1                :1;      ///<BIT [24] FLR_PF_INT_1
        uint32_t RSVD_25_29                  :5;      ///<BIT [29:25] reserved
        uint32_t CFG_VPD_INT                 :1;      ///<BIT [30] CFG_VPD_INT
        uint32_t RSVD_31                     :1;      ///<BIT [31] reserved
    } b;
} PcieX2AssistPcieCoreGlobal2_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXI_REMAP_TRG_SEL           :1;      ///<BIT [0] AXI_REMAP_TRG_SEL
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} PcieX2AssistPcieCoreGlobal3_t;

/// @brief 0x138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PWR_BUDGET_SEL              :8;      ///<BIT [7:0] PWR_BUDGET_SEL
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] reserved
        uint32_t PWR_BUDGET_FNUM             :1;      ///<BIT [12] PWR_BUDGET_FNUM
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] reserved
    } b;
} PcieX2AssistPowerBudgetControl_t;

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
        uint32_t RADM_QBUFFER_DATA_WTSEL     :2;      ///<BIT [17:16] RADM_QBUFFER_DATA_WTSEL
        uint32_t RADM_QBUFFER_DATA_RTSEL     :2;      ///<BIT [19:18] RADM_QBUFFER_DATA_RTSEL
        uint32_t RADM_QBUFFER_DATA_MTSEL     :2;      ///<BIT [21:20] RADM_QBUFFER_DATA_MTSEL
        uint32_t RASDES_EC_WTC               :2;      ///<BIT [23:22] RASDES_EC_WTC
        uint32_t RASDES_EC_RTC               :2;      ///<BIT [25:24] RASDES_EC_RTC
        uint32_t RASDES_EC_KP                :3;      ///<BIT [28:26] RASDES_EC_KP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] reserved
    } b;
} PcieX2AssistMemoryRtcWtcReg1_t;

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
} PcieCfg1_t;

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
        uint32_t OB_CPL_C2A_CDC_KP           :3;      ///<BIT [20:18] OB_CPL_C2A_CDC_KP
        uint32_t OB_CCMP_DATA_WTC            :2;      ///<BIT [22:21] OB_CCMP_DATA_WTC
        uint32_t OB_CCMP_DATA_RTC            :2;      ///<BIT [24:23] OB_CCMP_DATA_RTC
        uint32_t OB_CCMP_DATA_KP             :3;      ///<BIT [27:25] OB_CCMP_DATA_KP
        uint32_t RSVD_28_30                  :3;      ///<BIT [30:28] Reserved
        uint32_t MEM_CG_CTRL_DIS             :1;      ///<BIT [31] mem_cg_ctrl_dis
    } b;
} PcieX2AssistSramControl_t;

typedef struct
{
    PcieX2AssistPcieCoreGlobal0_t pcieX2AssistPcieCoreGlobal0;              // 0x0 : PCIe_Core_Global_0 / PCIe Core Global 0.
    PcieX2AssistPcieCoreGlobal1_t pcieX2AssistPcieCoreGlobal1;              // 0x4 : PCIe_Core_Global_1 / PCIe Core Global 1.
    uint32_t pcieX2AssistApplicationLtrLatency;                             // 0x8 : APP_LTR_LATENCY / Application LTR Latency.
    uint32_t pcieX2AssistApplicationLtrMessageLatency;                      // 0xC : APP_LTR_MSG_LATENCY / Application LTR Message Latency.
    PcieX2AssistPcieCoreCfg_t pcieX2AssistPcieCoreCfg;                      // 0x10 : PCI_Express_Core_Configure / PCI Express Core Configure.
    uint32_t pcieX2AssistCfgBar0Limit[2];                                   // 0x14 : CFG_BAR0_LIMIT[63:32] / Configure BAR 0 Limit [63:32].
    uint32_t pcieX2AssistCfgBar0Start[2];                                   // 0x1C : CFG_BAR0_START[63:32] / Configure BAR 0 Start [63:32].
    uint32_t pcieX2AssistCfgBar1Limit;                                      // 0x24 : CFG_BAR1_LIMIT / Configuration BAR 1 Limit.
    uint32_t pcieX2AssistCfgBar1Start;                                      // 0x28 : CFG_BAR1_START / Configure BAR 1 Start.
    uint32_t pcieX2AssistCfgBar2Limit6332;                                  // 0x2C : CFG_BAR2_LIMIT[63:32] / Configuration BAR2 Limit [63:32].
    uint32_t pcieX2AssistCfgBar2Limit310;                                   // 0x30 : CFG_BAR2_LIMIT[31:0] / Configure BAR 2 Limit [31:0].
    uint32_t pcieX2AssistCfgBar2Start[2];                                   // 0x34 : CFG_BAR2_START[63:32] / Configure BAR 2 Start [63:32].
    uint32_t pcieX2AssistCfgBar3Limit;                                      // 0x3C : CFG_BAR3_LIMIT / Configure BAR3 Limit.
    uint32_t pcieX2AssistCfgBar3Start;                                      // 0x40 : CFG_BAR3_START / Configure BAR 3 Start.
    uint32_t pcieX2AssistCfgBar4Limit0;                                     // 0x44 : CFG_BAR4_LIMIT[63:32] / Configure BAR 4 Limit 0.
    uint32_t pcieX2AssistCfgBar4Limit;                                      // 0x48 : CFG_BAR4_LIMIT[31:0] / Configure BAR 4 Limit.
    uint32_t pcieX2AssistCfgBar4Start[2];                                   // 0x4C : CFG_BAR4_START[63:32] / Configure BAR 4 Start [63:32].
    uint32_t pcieX2AssistCfgBar5Limit;                                      // 0x54 : CFG_BAR5_LIMIT / Configure BAR 5 Limit.
    uint32_t pcieX2AssistCfgBar5Start;                                      // 0x58 : CFG_BAR5_START / Configure BAR 5 Start.
    uint32_t pcieX2AssistCfgExpansionRomLimit;                              // 0x5C : CFG_EXP_ROM_LIMIT / Configure Expansion ROM Limit.
    uint32_t pcieX2AssistCfgExpansionRomStart;                              // 0x60 : CFG_EXP_ROM_START / Configure Expansion ROM Start.
    uint32_t pcieX2AssistCfgLtrMaximumLatency;                              // 0x64 : CFG_LTR_MAX_LATENCY / Configure LTR Maximum Latency.
    PcieX2AssistPcieCoreGeneralCfg_t pcieX2AssistPcieCoreGeneralCfg;        // 0x68 : PCIe_Core_General_Configuration / PCIe Core General Configuration.
    uint32_t pcieX2AssistCxplDebugInfo[2];                                  // 0x6C : CXPL_DEBUG_INFO[63:32] / CXPL Debug Info [63:32].
    PcieCoreCxplDebug2_t pcieCoreCxplDebug2;                                // 0x74 : PCIe_Core_CXPL_Debug_2 / PCIe Core CXPL Debug 2.
    uint32_t pcieX2AssistRadmMessagePayload[2];                             // 0x78 : RADM_MSG_PAYLOAD[63:32] / RADM Message Payload [63:32].
    PcieX2AssistPcieCoreRadmGeneral0_t pcieX2AssistPcieCoreRadmGeneral0;    // 0x80 : PCIe_Core_RADM_General_0 / PCIe Core RADM General 0.
    PcieX2AssistPcieCoreRadmGeneral1_t pcieX2AssistPcieCoreRadmGeneral1;    // 0x84 : PCIe_Core_RADM_General_1 / PCIe Core RADM General 1.
    PcieX2AssistPcieCoreTargetGeneral0_t pcieX2AssistPcieCoreTargetGeneral0;// 0x88 : PCIe_Core_Target_General_0 / PCIe Core Target General 0.
    PcieX2AssistPcieCoreTargetGeneral1_t pcieX2AssistPcieCoreTargetGeneral1;// 0x8C : PCIe_Core_Target_General_1 / PCIe Core Target General 1.
    uint32_t pcieX2AssistVendorDefinedMessageData6332;                      // 0x90 : VEN_MSG_DATA[63:32] / Vendor Defined Message Data [63:32].
    uint8_t rsvd94[8];                                                      // 0x94 : rsvd_94 / rsvd_94
    uint32_t pcieX2AssistVendorDefinedMessageData310;                       // 0x9C : VEN_MSG_DATA[31:0] / Vendor Defined Message Data [31:0].
    PcieX2AssistPcieCoreVendorMessageGeneral0_t pcieX2AssistPcieCoreVendorMessageGeneral0;// 0xA0 : PCIe_Core_Vendor_Message_General_0 / PCIe Core Vendor Message General 0.
    PcieX2AssistPcieCoreVendorMessageGeneral1_t pcieX2AssistPcieCoreVendorMessageGeneral1;// 0xA4 : PCIe_Core_Vendor_Message_General_1 / PCIe Core Vendor Message General 1.
    PcieX2AssistPcieCoreGlobal2_t pcieX2AssistPcieCoreGlobal2;              // 0xA8 : PCI_Express_Core_Global_2 / PCI Express Core Global 2.
    PcieX2AssistPcieCoreGlobal3_t pcieX2AssistPcieCoreGlobal3;              // 0xAC : PCI_Express_Core_Global_3 / PCI Express Core Global 3.
    uint8_t rsvdB0[16];                                                     // 0xB0 : rsvd_b0 / rsvd_b0
    PcieX2AssistPcieCoreReferenceClockRx_t pcieX2AssistPcieCoreReferenceClockRx;// 0xC0 : PCI_Express_Core_Reference_Clock_RX / PCI Express Core Reference Clock RX.
    PcieX2AssistPcieCoreFom_t pcieX2AssistPcieCoreFom;                      // 0xC4 : PCI_Express_Core_FOM / PCI Express Core FOM.
    uint8_t rsvdC8[12];                                                     // 0xC8 : rsvd_c8 / rsvd_c8
    PcieX2AssistPcieCoreIntrStatus_t pcieX2AssistPcieCoreIntrStatus;        // 0xD4 : PCIe_Core_Int_Status / PCIe Core Interrupt Status.
    PcieX2AssistPcieCoreIntrEnable_t pcieX2AssistPcieCoreIntrEnable;        // 0xD8 : PCIe_Core_Int_Enable / PCIe Core Interrupt Enable.
    PcieX2AssistPcieCoreLtrMessageControl_t pcieX2AssistPcieCoreLtrMessageControl;// 0xDC : PCIe_Core_LTR_Message_Control / PCIe Core LTR Message Control.
    uint32_t pcieX2AssistLtrEnableValue;                                    // 0xE0 : LTR_EN_VAL / LTR Enable Value.
    uint32_t pcieX2AssistLtrMessageL12Value;                                // 0xE4 : LTR_MSG_L1_2 / LTR Message L1.2 Value.
    uint32_t pcieX2AssistLtrFirmware0Value;                                 // 0xE8 : LTR_FW0_VAL / LTR Firmware 0 Value.
    uint32_t pcieX2AssistLtrFirmware1Value;                                 // 0xEC : LTR_FW1_VAL / LTR Firmware 1 Value.
    uint32_t pcieX2AssistLtrFirmware2Value;                                 // 0xF0 : LTR_FW2_VAL / LTR Firmware 2 Value.
    uint32_t pcieX2AssistLtrFirmware3Value;                                 // 0xF4 : LTR_FW3_VAL / LTR Firmware 3 Value.
    PcieX2AssistPcieCoreErrorCount0_t pcieX2AssistPcieCoreErrorCount0[3];   // 0xF8 : PCIe_Core_Error_Count_0 / PCIe Core Error Count 0.
    uint8_t rsvd104[12];                                                    // 0x104 : rsvd_104 / rsvd_104
    PcieX2AssistPcieCoreDrsFrsReady_t pcieX2AssistPcieCoreDrsFrsReady;      // 0x110 : PCIe_Core_DRS_FRS_Ready / PCIe Core DRS FRS Ready.
    uint8_t rsvd114[4];                                                     // 0x114 : rsvd_114 / rsvd_114
    PcieX2AssistPcieCoreErrorCount3_t pcieX2AssistPcieCoreErrorCount3;      // 0x118 : PCIe_Core_Error_Count_3 / PCIe Core Error Count 3.
    uint8_t rsvd11c[28];                                                    // 0x11C : rsvd_11c / rsvd_11c
    PcieX2AssistPowerBudgetControl_t pcieX2AssistPowerBudgetControl;        // 0x138 : Power_Budget_Control / Power Budget Control.
    uint32_t pcieX2AssistPowerBudgetData[8];                                // 0x13C : PWR_BUDGET_DATA_0 / Power Budget Data 0.
    uint32_t pcieX2AssistPowerBudgetDataFirmware;                           // 0x15C : PWR_BUDGET_DATA_FW / Power Budget Data Firmware.
    PcieX2AssistMemoryRtcWtcReg1_t pcieX2AssistMemoryRtcWtcReg1;            // 0x160 : Memory_RTC_/_WTC_Reg_1 / Memory RTC / WTC Reg 1.
    PcieX2AssistMemoryRtcWtcReg2_t pcieX2AssistMemoryRtcWtcReg2;            // 0x164 : Memory_RTC_/_WTC_Reg_2 / Memory RTC / WTC Reg 2.
    PcieX2AssistMemoryRtcWtcReg3_t pcieX2AssistMemoryRtcWtcReg3;            // 0x168 : Memory_RTC_/_WTC_Reg_3 / Memory RTC / WTC Reg 3.
    uint8_t rsvd16c[148];                                                   // 0x16C : rsvd_16c / rsvd_16c
    PcieX2AssistErrorStatus_t pcieX2AssistErrorStatus;                      // 0x200 : Error_Status / Error Status.
    PcieX2AssistErrorStatusIntrEnable_t pcieX2AssistErrorStatusIntrEnable;  // 0x204 : Error_Status_Int_En / Error status interrupt enable.
    uint8_t rsvd208[64];                                                    // 0x208 : rsvd_208 / rsvd_208
    PcieX2AssistAxiMasterPedingRequestCount_t pcieX2AssistAxiMasterPedingRequestCount;// 0x248 : AXI Master Peding Request Count / AXI Master Peding Request Count
    PcieX2AssistAxiSlavePedingRequestCount_t pcieX2AssistAxiSlavePedingRequestCount;// 0x24C : AXI Slave Peding Request Count / AXI Slave Peding Request Count
    PcieX2AssistSramCtrl1_t pcieX2AssistSramCtrl1;                          // 0x250 : SRAM_CTRL1 / SRAM_CTRL1.
    uint8_t rsvd254[60];                                                    // 0x254 : rsvd_254 / rsvd_254
    PcieX2AssistCiiRegisterAddress0_t pcieX2AssistCiiRegisterAddress0[2];   // 0x290 : CII_REG_ADDR0 / CII register address 0.
    PcieX2AssistCiiRegisterAddress2_t pcieX2AssistCiiRegisterAddress2;      // 0x298 : CII_REG_ADDR2 / CII register address 2.
    PcieX2AssistCiiRegisterAddress0_t pcieX2AssistCiiRegisterAddress3[5];   // 0x29C : CII_REG_ADDR3 / CII register address 3.
    uint8_t rsvd2b0[32];                                                    // 0x2B0 : rsvd_2b0 / rsvd_2b0
    uint32_t ciiLbcOverrideData;                                            // 0x2D0 : CII_LBC_OVERRIDE_DATA / CII LBC override data
    uint32_t lbcCiiData;                                                    // 0x2D4 : LBC_CII_DATA / LBC_CII_DATA
    uint8_t rsvd2d8[24];                                                    // 0x2D8 : rsvd_2d8 / rsvd_2d8
    PcieX2AssistCiiRegisterControl_t pcieX2AssistCiiRegisterControl;        // 0x2F0 : CII_REG_CONTROL / CII register control.
    uint32_t pcieX2AssistCiiHeader[3];                                      // 0x2F4 : CII_HDR_0 / CII header 0.
    uint8_t rsvd300[8];                                                     // 0x300 : rsvd_300 / rsvd_300
    PcieCfg1_t pcieCfg1;                                                    // 0x308 : PCIE_CFG_1 / PCIe configuration 1.
    PcieX2AssistMiscellaneousStatus2_t pcieX2AssistMiscellaneousStatus2;    // 0x30C : MISC_STATUS_2 / Miscellaneous status 2.
    uint8_t rsvd310[4];                                                     // 0x310 : rsvd_310 / rsvd_310
    PcieX2AssistSramControl_t pcieX2AssistSramControl;                      // 0x314 : SRAM_CTRL / SRAM control.
} PcieX2Assist_t;

COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreGlobal0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistApplicationLtrLatency)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistApplicationLtrMessageLatency)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreCfg)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar0Limit)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar0Start)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar1Limit)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar1Start)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar2Limit6332)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar2Limit310)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar2Start)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar3Limit)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar3Start)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar4Limit0)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar4Limit)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar4Start)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar5Limit)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgBar5Start)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgExpansionRomLimit)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgExpansionRomStart)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCfgLtrMaximumLatency)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCxplDebugInfo)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieCoreCxplDebug2)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistRadmMessagePayload)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreRadmGeneral1)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreTargetGeneral0)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreTargetGeneral1)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistVendorDefinedMessageData6332)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistVendorDefinedMessageData310)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreVendorMessageGeneral0)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreVendorMessageGeneral1)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreGlobal2)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPcieCoreGlobal3)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrEnableValue)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrMessageL12Value)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrFirmware0Value)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrFirmware1Value)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrFirmware2Value)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistLtrFirmware3Value)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPowerBudgetControl)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPowerBudgetData)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistPowerBudgetDataFirmware)==0x15C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistMemoryRtcWtcReg1)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,ciiLbcOverrideData)==0x2D0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,lbcCiiData)==0x2D4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistCiiHeader)==0x2F4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieCfg1)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieX2Assist_t,pcieX2AssistSramControl)==0x314,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PcieX2Assist_t rPcieAssistX2; ///< 0x12080000
