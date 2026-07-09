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
//! @brief pmu Registers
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
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] Reserved
        uint32_t L3_VDD_SEL                  :2;      ///<BIT [7:6] L3_VDD_SEL
        uint32_t RSVD_8                      :1;      ///<BIT [8] Reserved
        uint32_t L3_TBG_SEL                  :2;      ///<BIT [10:9] L3_TBG_SEL
        uint32_t L3_CPU_CLK_SEL              :1;      ///<BIT [11] L3_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L3_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L3_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_21                  :6;      ///<BIT [21:16] Reserved
        uint32_t L2_VDD_SEL                  :2;      ///<BIT [23:22] L2_VDD_SEL
        uint32_t RSVD_24                     :1;      ///<BIT [24] Reserved
        uint32_t L2_TBG_SEL                  :2;      ///<BIT [26:25] L2_TBG_SEL
        uint32_t L2_CPU_CLK_SEL              :1;      ///<BIT [27] L2_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L2_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L2_CPU_CLK_DIV_SEL
    } b;
} Cluster0L2l3Cfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_P0_GPIO_WKUP_EN        :14;     ///<BIT [13:0] PCIe_P0_GPIO_WKUP_EN
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t PCIE_P0_SMB_WKUP_EN         :1;      ///<BIT [16] PCIe_P0_SMB_WKUP_EN
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} PciePort0GpioWakeupEnable_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLUSTER0_PD                 :1;      ///<BIT [0] Cluster0_PD
        uint32_t RSVD_1                      :1;      ///<BIT [1] Reserved
        uint32_t CLUSTER0_SOC_PD             :1;      ///<BIT [2] Cluster0_SOC_PD
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t CLUSTER0_SRAM_LKG_EN        :1;      ///<BIT [4] Cluster0_SRAM_LKG_EN
        uint32_t CLUSTER0_VDD_OFF_EN         :1;      ///<BIT [5] Cluster0_Vdd_Off_EN
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] Reserved
        uint32_t CLUSTER0_ABORT_DET          :1;      ///<BIT [12] Cluster0_Abort_DET
        uint32_t CLUSTER0_RET_DET            :1;      ///<BIT [13] Cluster0_RET_DET
        uint32_t CLUSTER0_PWROFF_DET         :1;      ///<BIT [14] Cluster0_PWROFF_DET
        uint32_t CLUSTER0_PWRDWN_DET         :1;      ///<BIT [15] Cluster0_PWRDWN_DET
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} CpuCluster0PowerControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERST0_DB_H_TRHD            :20;     ///<BIT [19:0] PERST0_DB_H_TRHD
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] Reserved
    } b;
} Perst0DebouncingHighThr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_P0_TIMER1_WKUP_INTERRUPT_EN :1;      ///<BIT [0] PCIe_P0_Timer1_Wkup_Interrupt_EN
        uint32_t PCIE_P0_UART_TX_WKUP_EN     :1;      ///<BIT [1] PCIe_P0_UART_TX_WKUP_EN
        uint32_t PCIE_P0_UART_RX_WKUP_EN     :1;      ///<BIT [2] PCIe P0_UART_RX_WKUP_EN
        uint32_t PCIE_P0_CLKREQ_WKUP_EN      :1;      ///<BIT [3] PCIe_P0_CLKREQ_WKUP_EN
        uint32_t PCIE_P0_TIMER2_WKUP_INTERRUPT_EN :1;      ///<BIT [4] PCIe_P0_Timer2_Wkup_Interrupt_EN
        uint32_t PCIE_P0_TIMER3_WKUP_INTERRUPT_EN :1;      ///<BIT [5] PCIe_P0_Timer3_Wkup_Interrupt_EN
        uint32_t PCIE_P0_TIMER4_WKUP_INTERRUPT_EN :1;      ///<BIT [6] PCIe_P0_Timer4_Wkup_Interrupt_EN
        uint32_t RSVD_7_27                   :21;     ///<BIT [27:7] Reserved
        uint32_t PCIE_P0_C1_WKUP_EVENT_EN    :1;      ///<BIT [28] PCIe_P0_C1_WKUP_EVENT_EN
        uint32_t PCIE_P0_C0_WKUP_EVENT_EN    :1;      ///<BIT [29] PCIe_P0_C0_WKUP_EVENT_EN
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} PciePort0WakeupIntrEnable_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERST0_DB_L_TRHD            :20;     ///<BIT [19:0] PERST0_DB_L_TRHD
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] Reserved
    } b;
} Perst0DebouncingLowThr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLUSTER0_GPIO_WKUP_EN       :14;     ///<BIT [13:0] Cluster0_GPIO_WKUP_EN
        uint32_t RESERVED                    :2;      ///<BIT [15:14] Reserved
        uint32_t CLUSTER0_SMB_WKUP_EN        :1;      ///<BIT [16] Cluster0_SMB_WKUP_EN
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} Cluster0GpioWakeupEnable_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_LOAD_INDX               :3;      ///<BIT [2:0] CPU_LOAD_INDX
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t CPU_CURRENT_LOAD            :3;      ///<BIT [6:4] CPU_Current_Load
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] Reserved
    } b;
} CpuLoadStatus_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DYN_BUSY                    :1;      ///<BIT [0] DYN_BUSY
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t DVFS_CLUSTER0_INT_EN        :1;      ///<BIT [4] DVFS_Cluster0_INT_EN
        uint32_t DVFS_CLUSTER1_INT_EN        :1;      ///<BIT [5] DVFS_CLuster1_INT_EN
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t DVFS_CLUSTER0_WFI_EN        :1;      ///<BIT [8] DVFS_Cluster0_WFI_EN
        uint32_t DVFS_CLUSTER1_WFI_EN        :1;      ///<BIT [9] DVFS_Cluster1_WFI_EN
        uint32_t DVFS_CLUSTER0_WFE_EN        :1;      ///<BIT [10] DVFS_Cluster0_WFE_EN
        uint32_t DVFS_CLUSTER1_WFE_EN        :1;      ///<BIT [11] DVFS_Cluster1_WFE_EN
        uint32_t RSVD_12_16                  :5;      ///<BIT [16:12] Reserved
        uint32_t CLUSTER1_CLK_SEL_EN         :1;      ///<BIT [17] Cluster1_CLK_SEL_EN
        uint32_t RSVD_18                     :1;      ///<BIT [18] Reserved
        uint32_t CLUSTER1_TBG_EN             :1;      ///<BIT [19] Cluster1_TBG_EN
        uint32_t CLUSTER1_DIV_EN             :1;      ///<BIT [20] Cluster1_DIV_EN
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t DVFS_PPD_EN                 :1;      ///<BIT [24] DVFS_PPD_EN
        uint32_t RSVD_25                     :1;      ///<BIT [25] Reserved
        uint32_t CLUSTER0_CLK_SEL_EN         :1;      ///<BIT [26] Cluster0_CLK_SEL_EN
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t CLUSTER0_TBG_EN             :1;      ///<BIT [28] Cluster0_TBG_EN
        uint32_t CLUSTER0_DIV_EN             :1;      ///<BIT [29] Cluster0_DIV_EN
        uint32_t CLUSTER_VDD_EN              :1;      ///<BIT [30] Cluster_VDD_EN
        uint32_t DVFS                        :1;      ///<BIT [31] DVFS
    } b;
} DynamicModeOptions_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT_EXTEND_CNT              :8;      ///<BIT [7:0] INT_EXTEND_CNT
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] Reserved
        uint32_t CLK_UPDATE_SEL              :2;      ///<BIT [17:16] CLK_Update_SEL
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] Reserved
        uint32_t FREQ_CHG_SEL                :2;      ///<BIT [21:20] FREQ_CHG_SEL
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t VDD_CHG_SEL                 :2;      ///<BIT [25:24] VDD_CHG_SEL
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] Reserved
        uint32_t CNT_DWN_SEL                 :2;      ///<BIT [29:28] CNT_DWN_SEL
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} CounterValueSelect_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] Reserved
        uint32_t L1_VDD_SEL                  :2;      ///<BIT [7:6] L1_VDD_SEL
        uint32_t RSVD_8                      :1;      ///<BIT [8] Reserved
        uint32_t L1_TBG_SEL                  :2;      ///<BIT [10:9] L1_TBG_SEL
        uint32_t L1_CPU_CLK_SEL              :1;      ///<BIT [11] L1_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L1_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L1_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_21                  :6;      ///<BIT [21:16] Reserved
        uint32_t L0_VDD_SEL                  :2;      ///<BIT [23:22] L0_VDD_SEL
        uint32_t RSVD_24                     :1;      ///<BIT [24] Reserved
        uint32_t L0_TBG_SEL                  :2;      ///<BIT [26:25] L0_TBG_SEL
        uint32_t L0_CPU_CLK_SEL              :1;      ///<BIT [27] L0_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L0_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L0_CPU_CLK_DIV_SEL
    } b;
} Cluster0L0l1CfgIntMode_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] Reserved
        uint32_t L7_VDD_SEL                  :2;      ///<BIT [7:6] L7_VDD_SEL
        uint32_t RSVD_8                      :1;      ///<BIT [8] Reserved
        uint32_t L7_TBG_SEL                  :2;      ///<BIT [10:9] L7_TBG_SEL
        uint32_t L7_CPU_CLK_SEL              :1;      ///<BIT [11] L7_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L7_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L7_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_21                  :6;      ///<BIT [21:16] Reserved
        uint32_t L6_VDD_SEL                  :2;      ///<BIT [23:22] L6_VDD_SEL
        uint32_t RSVD_24                     :1;      ///<BIT [24] Reserved
        uint32_t L6_TBG_SEL                  :2;      ///<BIT [26:25] L6_TBG_SEL
        uint32_t L6_CPU_CLK_SEL              :1;      ///<BIT [27] L6_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L6_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L6_CPU_CLK_DIV_SEL
    } b;
} Cluster0L6l7CfgPpdMode_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] Reserved
        uint32_t L1_TBG_SEL                  :2;      ///<BIT [10:9] L1_TBG_SEL
        uint32_t L1_CPU_CLK_SEL              :1;      ///<BIT [11] L1_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L1_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L1_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_24                  :9;      ///<BIT [24:16] Reserved
        uint32_t L0_TBG_SEL                  :2;      ///<BIT [26:25] L0_TBG_SEL
        uint32_t L0_CPU_CLK_SEL              :1;      ///<BIT [27] L0_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L0_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L0_CPU_CLK_DIV_SEL
    } b;
} Cluster1L0l1CfgIntMode_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] Reserved
        uint32_t L3_TBG_SEL                  :2;      ///<BIT [10:9] L3_TBG_SEL
        uint32_t L3_CPU_CLK_SEL              :1;      ///<BIT [11] L3_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L3_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L3_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_24                  :9;      ///<BIT [24:16] Reserved
        uint32_t L2_TBG_SEL                  :2;      ///<BIT [26:25] L2_TBG_SEL
        uint32_t L2_CPU_CLK_SEL              :1;      ///<BIT [27] L2_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L2_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L2_CPU_CLK_DIV_SEL
    } b;
} Cluster1L2l3Cfg_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] Reserved
        uint32_t L5_TBG_SEL                  :2;      ///<BIT [10:9] L5_TBG_SEL
        uint32_t L5_CPU_CLK_SEL              :1;      ///<BIT [11] L5_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L5_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L5_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_21                  :6;      ///<BIT [21:16] Reserved
        uint32_t L4_VDD_SEL                  :2;      ///<BIT [23:22] L4_VDD_SEL
        uint32_t RSVD_24                     :1;      ///<BIT [24] Reserved
        uint32_t L4_TBG_SEL                  :2;      ///<BIT [26:25] L4_TBG_SEL
        uint32_t L4_CPU_CLK_SEL              :1;      ///<BIT [27] L4_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L4_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L4_CPU_CLK_DIV_SEL
    } b;
} Cluster1L4l5Cfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] Reserved
        uint32_t L7_TBG_SEL                  :2;      ///<BIT [10:9] L7_TBG_SEL
        uint32_t L7_CPU_CLK_SEL              :1;      ///<BIT [11] L7_CPU_CLK_SEL
        uint32_t RSVD_12                     :1;      ///<BIT [12] Reserved
        uint32_t L7_CPU_CLK_DIV_SEL          :3;      ///<BIT [15:13] L7_CPU_CLK_DIV_SEL
        uint32_t RSVD_16_24                  :9;      ///<BIT [24:16] Reserved
        uint32_t L6_TBG_SEL                  :2;      ///<BIT [26:25] L6_TBG_SEL
        uint32_t L6_CPU_CLK_SEL              :1;      ///<BIT [27] L6_CPU_CLK_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t L6_CPU_CLK_DIV_SEL          :3;      ///<BIT [31:29] L6_CPU_CLK_DIV_SEL
    } b;
} Cluster1L6l7CfgPpdMode_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FR_RUN_SEL_FW               :1;      ///<BIT [0] FR_RUN_SEL_FW
        uint32_t FR_RUN_OSC_EN               :1;      ///<BIT [1] FR_RUN_OSC_EN
        uint32_t PCIE_FROSC_FW_SEL           :1;      ///<BIT [2] PCIe_FROSC_FW_SEL
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] Reserved
        uint32_t DDRPHY_PDB_CORE_SEC0_STS    :1;      ///<BIT [8] DDRPHY_PDB_CORE_SEC0_STS
        uint32_t DDRPHY_PDB_CORE_SEC1_STS    :1;      ///<BIT [9] DDRPHY_PDB_CORE_SEC1_STS
        uint32_t RSVD_10_12                  :3;      ///<BIT [12:10] Reserved
        uint32_t DVFS_DET                    :1;      ///<BIT [13] DVFS_DET
        uint32_t SOC_PWRDWN_DET              :1;      ///<BIT [14] SOC_PWRDWN_DET
        uint32_t SOC_VDDV_OFF_DET            :1;      ///<BIT [15] SOC_VDDV_OFF_DET
        uint32_t PWR_DWN_CNTR_STAT           :8;      ///<BIT [23:16] PWR_DWN_CNTR_STAT
        uint32_t OSC_STABLE_CNTR_STAT        :4;      ///<BIT [27:24] OSC_STABLE_CNTR_STAT
        uint32_t OSC_CNT_SEL                 :1;      ///<BIT [28] OSC_CNT_SEL
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] Reserved
        uint32_t STB_CNT_ZERO                :1;      ///<BIT [31] STB_CNT_ZERO
    } b;
} PowerDownControl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED                    :1;      ///<BIT [0] Reserved
        uint32_t OSC_OFF_EN                  :1;      ///<BIT [1] OSC_OFF_EN
        uint32_t RSVD_2                      :1;      ///<BIT [2] Reserved
        uint32_t SOC_SRAM_LKG_EN             :1;      ///<BIT [3] SOC_SRAM_LKG_EN
        uint32_t SOC_VDDV_OFF_EN             :1;      ///<BIT [4] SOC_VDDV_OFF_EN
        uint32_t TBGA_OFF_EN                 :1;      ///<BIT [5] TBGA_OFF_EN
        uint32_t TBGB_OFF_EN                 :1;      ///<BIT [6] TBGB_OFF_EN
        uint32_t TBGC_OFF_EN                 :1;      ///<BIT [7] TBGC_OFF_EN
        uint32_t TBGD_OFF_EN                 :1;      ///<BIT [8] TBGD_OFF_EN
        uint32_t SOC_RST_DIS                 :1;      ///<BIT [9] SOC_RST_DIS
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t AVS_HOLD_MODE               :1;      ///<BIT [12] AVS_HOLD_MODE
        uint32_t AVS_VDD2_MODE               :1;      ///<BIT [13] AVS_VDD2_MODE
        uint32_t AVS_DISABLE_MODE            :1;      ///<BIT [14] AVS_DISABLE_MODE
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t FW_DDRPHY_PU                :1;      ///<BIT [16] FW_DDRPHY_PU
        uint32_t FW_DDRPHY_BYPASS            :1;      ///<BIT [17] FW_DDRPHY_BYPASS
        uint32_t DDRPHY_PDB_CORE             :1;      ///<BIT [18] DDRPHY_PDB_CORE
        uint32_t DDRPHY_PD_HW_EN             :1;      ///<BIT [19] DDRPHY_PD_HW_EN
        uint32_t FW_NANDPHY_PBD_CORE         :1;      ///<BIT [20] FW_NANDPHY_PBD_CORE
        uint32_t NANDPHY_PWRDWN_HW_EN        :1;      ///<BIT [21] NANDPHY_PWRDWN_HW_EN
        uint32_t RSVD_22_30                  :9;      ///<BIT [30:22] Reserved
        uint32_t DDR_32BIT_MOD_EN            :1;      ///<BIT [31] DDR_32Bit_Mod_En
    } b;
} PowerDownOptions_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VDDV_RCV2_CNT               :7;      ///<BIT [6:0] VDDV_RCV2_CNT
        uint32_t VDDV_RCV1_CNT               :9;      ///<BIT [15:7] VDDV_RCV1_CNT
        uint32_t OSC_STABLE_CNT              :4;      ///<BIT [19:16] OSC_STABLE_CNT
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t PWR_DWN_CNT                 :8;      ///<BIT [31:24] PWR_DWN_CNT
    } b;
} PowerDownCounters0_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDRPHY_PD_CNT               :13;     ///<BIT [12:0] DDRPHY_PD_CNT
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t PWR_REF_CNT                 :4;      ///<BIT [19:16] PWR_REF_CNT
        uint32_t VDDV_OFF_CNT                :4;      ///<BIT [23:20] VDDV_OFF_CNT
        uint32_t SRAM_LRM_CNT                :4;      ///<BIT [27:24] SRAM_LRM_CNT
        uint32_t SRAM_PWRUP_CNT              :4;      ///<BIT [31:28] SRAM_PWRUP_CNT
    } b;
} PowerDownCounters1_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEMREPAIR_TIMEOUT_VAL       :16;     ///<BIT [15:0] MEMRepair_Timeout_Val
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} PowerDownCouters2_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLUSTER0_WKP_DIS            :1;      ///<BIT [0] Cluster0_WKP_DIS
        uint32_t CLUSTER1_WKP_DIS            :1;      ///<BIT [1] CLuster1_WKP_DIS
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] Reserved
        uint32_t CLUSTER_WKP_CONFIG          :2;      ///<BIT [9:8] Cluster_WKP_CONFIG
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] Reserved
    } b;
} CpuWakeupCfg1_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLUSTER0_NCOREHALT          :4;      ///<BIT [3:0] Cluster0_nCOREHALT
        uint32_t CLUSTER1_NCOREHALT          :4;      ///<BIT [7:4] Cluster1_nCOREHALT
        uint32_t CM7_COREWAIT                :2;      ///<BIT [9:8] CM7_COREWAIT
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] Reserved
    } b;
} CpuWakeupCfg2_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_STDBY_SOC_PD_EN          :1;      ///<BIT [0] C0_STDBY_SOC_PD_EN
        uint32_t C1_STDBY_SOC_PD_EN          :1;      ///<BIT [1] C1_STDBY_SOC_PD_EN
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] Reserved
        uint32_t C0_STDBY_C0_PD_EN           :1;      ///<BIT [4] C0_STDBY_C0_PD_EN
        uint32_t C1_STDBY_C1_PD_EN           :1;      ///<BIT [5] C1_STDBY_C1_PD_EN
        uint32_t RSVD_6_19                   :14;     ///<BIT [19:6] Reserved
        uint32_t IGNORE_PCIE_PORT0_L1_2_VMAIN_EN :1;      ///<BIT [20] IGNORE_PCIE_Port0_L1_2_VMAIN_EN
        uint32_t IGNORE_PCIE_PORT1_L1_2_VMAIN_EN :1;      ///<BIT [21] IGNORE_PCIE_Port1_L1_2_VMAIN_EN
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t RSVD_24                     :1;      ///<BIT [24] IGNORE_Cluster0_LP
        uint32_t RSVD_25                     :1;      ///<BIT [25] IGNORE_Cluster1_LP
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t RSVD_27                     :1;      ///<BIT [27] IGNORE_Cluster0_ETMACTIVE
        uint32_t IGNORE_CLUSTER1_ETMACTIVE   :1;      ///<BIT [28] IGNORE_Cluster1_ETMACTIVE
        uint32_t IGNORE_C0_WFI               :1;      ///<BIT [29] IGNORE_C0_WFI
        uint32_t FORCE_LOGIC_CLK_ON          :1;      ///<BIT [30] FORCE_LOGIC_CLK_ON
        uint32_t IGNORE_C1_WFI               :1;      ///<BIT [31] IGNORE_C1_WFI
    } b;
} PowerDownOptions1_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_PORT0_PD               :1;      ///<BIT [0] PCIe_Port0_PD
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t PCIE_PORT0_SRAM_LKG_EN      :1;      ///<BIT [4] PCIe_Port0_SRAM_LKG_En
        uint32_t PCIE_PORT0_VDD_OFF_EN       :1;      ///<BIT [5] PCIe_Port0_Vdd_Off_En
        uint32_t RSVD_6_12                   :7;      ///<BIT [12:6] Reserved
        uint32_t PCIE_PORT0_RET_DET          :1;      ///<BIT [13] PCIe_Port0_RET_DET
        uint32_t PCIE_PORT0_PWROFF_DET       :1;      ///<BIT [14] PCIe_Port0_PWROFF_DET
        uint32_t PCIE_PORT0_PWRDWN_DET       :1;      ///<BIT [15] PCIe_Port0_PWRDWN_DET
        uint32_t PCIE_PORT1_PD               :1;      ///<BIT [16] PCIe_Port1_PD
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] Reserved
        uint32_t PCIE_PORT1_SRAM_LKG_EN      :1;      ///<BIT [20] PCIe_Port1_SRAM_LKG_En
        uint32_t PCIE_PORT1_VDD_OFF_EN       :1;      ///<BIT [21] PCIe_Port1_Vdd_Off_En
        uint32_t RSVD_22_28                  :7;      ///<BIT [28:22] Reserved
        uint32_t PCIE_PORT1_RET_DET          :1;      ///<BIT [29] PCIe_Port1_RET_DET
        uint32_t PCIE_PORT1_PWROFF_DET       :1;      ///<BIT [30] PCIe_Port1_PWROFF_DET
        uint32_t PCIE_PORT1_PWRDWN_DET       :1;      ///<BIT [31] PCIe_Port1_PWRDWN_DET
    } b;
} PciePort01PowerControl_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLKREQ_0_N_RAW              :1;      ///<BIT [0] CLKREQ_0_N_RAW
        uint32_t CLKREQ_0_N_RDET             :1;      ///<BIT [1] CLKREQ_0_N_RDET
        uint32_t CLKREQ_0_N_RDET_PS          :1;      ///<BIT [2] CLKREQ_0_N_RDET_PS
        uint32_t CLKREQ_1_N_RDET             :1;      ///<BIT [3] CLKREQ_1_N_RDET
        uint32_t CLKREQ_1_N_RDET_PS          :1;      ///<BIT [4] CLKREQ_1_N_RDET_PS
        uint32_t CLKREQ_1_N_RAW              :1;      ///<BIT [5] CLKREQ_1_N_RAW
        uint32_t CLKREQ_0_N_FDET             :1;      ///<BIT [6] CLKREQ_0_N_FDET
        uint32_t CLKREQ_0_N_FDET_PS          :1;      ///<BIT [7] CLKREQ_0_N_FDET_PS
        uint32_t CLKREQ_1_N_FDET             :1;      ///<BIT [8] CLKREQ_1_N_FDET
        uint32_t CLKREQ_1_N_FDET_PS          :1;      ///<BIT [9] CLKREQ_1_N_FDET_PS
        uint32_t PERST_0_N_RAW               :1;      ///<BIT [10] PERST_0_N_RAW
        uint32_t PERST_0_N_RDET              :1;      ///<BIT [11] PERST_0_N_RDET
        uint32_t RSVD_12                     :1;      ///<BIT [12] reserved
        uint32_t PERST_1_N_RDET              :1;      ///<BIT [13] PERST_1_N_RDET
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t PERST_1_N_RAW               :1;      ///<BIT [15] PERST_1_N_RAW
        uint32_t PERST_0_N_FDET              :1;      ///<BIT [16] PERST_0_N_FDET
        uint32_t RSVD_17                     :1;      ///<BIT [17] reserved
        uint32_t PERST_1_N_FDET              :1;      ///<BIT [18] PERST_1_N_FDET
        uint32_t RSVD_19                     :1;      ///<BIT [19] reserved
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t SMBALERT_RST_STS            :1;      ///<BIT [24] SMBALERT_RST_STS
        uint32_t RSVD_25                     :1;      ///<BIT [25] Reserved
        uint32_t PCIE_PORT0_PWR_OFF_REQ      :1;      ///<BIT [26] PCIe_Port0_PWR_OFF_REQ
        uint32_t PCIE_PORT0_PWR_RESUME_REQ   :1;      ///<BIT [27] PCIe_Port0_PWR_RESUME_REQ
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] Reserved
        uint32_t PCIE_PORT1_PWR_OFF_REQ      :1;      ///<BIT [30] PCIe_Port1_PWR_OFF_REQ
        uint32_t PCIE_PORT1_PWR_RESUME_REQ   :1;      ///<BIT [31] PCIe_Port1_PWR_RESUME_REQ
    } b;
} PcieSmbusPowerControlStatus_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] Reserved
        uint32_t CLKREQ_0_N_RDET_EN          :1;      ///<BIT [1] CLKREQ_0_N_RDET_EN
        uint32_t CLKREQ_0_N_RDET_PS_EN       :1;      ///<BIT [2] CLKREQ_0_N_RDET_PS_EN
        uint32_t CLKREQ_1_N_RDET_EN          :1;      ///<BIT [3] CLKREQ_1_N_RDET_EN
        uint32_t CLKREQ_1_N_RDET_PS_EN       :1;      ///<BIT [4] CLKREQ_1_N_RDET_PS_EN
        uint32_t RSVD_5                      :1;      ///<BIT [5] Reserved
        uint32_t CLKREQ_0_N_FDET_EN          :1;      ///<BIT [6] CLKREQ_0_N_FDET_EN
        uint32_t CLKREQ_0_N_FDET_PS_EN       :1;      ///<BIT [7] CLKREQ_0_N_FDET_PS_EN
        uint32_t CLKREQ_1_N_FDET_EN          :1;      ///<BIT [8] CLKREQ_1_N_FDET_EN
        uint32_t CLKREQ_1_N_FDET_PS_EN       :1;      ///<BIT [9] CLKREQ_1_N_FDET_PS_EN
        uint32_t RSVD_10                     :1;      ///<BIT [10] PERST_0_N_RAW_EN
        uint32_t PERST_0_N_RDET_EN           :1;      ///<BIT [11] PERST_0_N_RDET_EN
        uint32_t RSVD_12                     :1;      ///<BIT [12] reserved
        uint32_t PERST_1_N_RDET_EN           :1;      ///<BIT [13] PERST_1_N_RDET_EN
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t PERST_1_N_RAW_EN            :1;      ///<BIT [15] PERST_1_N_RAW_EN
        uint32_t PERST_0_N_FDET_EN           :1;      ///<BIT [16] PERST_0_N_FDET_EN
        uint32_t RSVD_17                     :1;      ///<BIT [17] reserved
        uint32_t PERST_1_N_FDET_EN           :1;      ///<BIT [18] PERST_1_N_FDET_EN
        uint32_t RSVD_19                     :1;      ///<BIT [19] reserved
        uint32_t PERST_0_N_RAW_B_EN          :1;      ///<BIT [20] PERST_0_N_RAW_B_EN
        uint32_t PERST_1_N_RAW_B_EN          :1;      ///<BIT [21] PERST_1_N_RAW_B_EN
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] reserved
        uint32_t SMBALERT_INT_ENABLE         :1;      ///<BIT [24] SMBALERT_INT_Enable
        uint32_t RSVD_25_29                  :5;      ///<BIT [29:25] Reserved
        uint32_t CLKREQ_N_INT_SEL            :1;      ///<BIT [30] CLKREQ_N_INT_SEL
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} PcieClkreqAndSmbusIntrEnable_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ROM_REG_CTRL_EN         :1;      ///<BIT [0] CPU_ROM_REG_CTRL_EN
        uint32_t CLUSTER0_ITCM_DTCM_REG_CTRL_EN :1;      ///<BIT [1] Cluster0_ITCM_DTCM_REG_CTRL_EN
        uint32_t CLUSTER0_SRAM_REG_CTRL_EN   :1;      ///<BIT [2] Cluster0_SRAM_REG_CTRL_EN
        uint32_t CLUSTER1_ITCM_DTCM_REG_CTRL_EN :1;      ///<BIT [3] Cluster1_ITCM_DTCM_REG_CTRL_EN
        uint32_t CLUSTER1_SRAM_REG_CTRL_EN   :1;      ///<BIT [4] Cluster1_SRAM_REG_CTRL_EN
        uint32_t RSVD_5                      :1;      ///<BIT [5] Reserved
        uint32_t FCT_SRAM_REG_CTRL_EN        :1;      ///<BIT [6] FCT_SRAM_REG_CTRL_EN
        uint32_t PCIE_PORT0_SRAM_REG_CTRL_EN :1;      ///<BIT [7] PCIe_Port0_SRAM_REG_CTRL_EN
        uint32_t PCIE_PORT1_SRAM_REG_CTRL_EN :1;      ///<BIT [8] PCIe_Port1_SRAM_REG_CTRL_EN
        uint32_t RSVD_9                      :1;      ///<BIT [9] Reserved
        uint32_t FCT_ROM_REG_CTRL_EN         :1;      ///<BIT [10] FCT_ROM_REG_CTRL_EN
        uint32_t MAES_NVME_RET_SRAM_REG_CTRL_EN :1;      ///<BIT [11] MAES_NVME_RET__SRAM_REG_CTRL_EN
        uint32_t IDS_SRAM_GRP1_REG_CTRL_EN   :1;      ///<BIT [12] IDS_SRAM_GRP1_REG_CTRL_EN
        uint32_t IDS_SRAM_GRP2_REG_CTRL_EN   :1;      ///<BIT [13] IDS_SRAM_GRP2_REG_CTRL_EN
        uint32_t RSVD_14                     :1;      ///<BIT [14] Reserved
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} MemoryPowerRegisterControlEnable_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] Reserved
        uint32_t CLUSTER0_ITCM_DTCM_SLP      :1;      ///<BIT [1] Cluster0_ITCM_DTCM_SLP
        uint32_t CLUSTER0_SRAM_SLP           :1;      ///<BIT [2] Cluster0_SRAM_SLP
        uint32_t CLUSTER1_ITCM_DTCM_SLP      :1;      ///<BIT [3] Cluster1_ITCM_DTCM_SLP
        uint32_t CLUSTER1_SRAM_SLP           :1;      ///<BIT [4] Cluster1_SRAM_SLP
        uint32_t UNI_SRAM_SLP                :1;      ///<BIT [5] UNI_SRAM_SLP
        uint32_t FCT_SRAM_SLP                :1;      ///<BIT [6] FCT_SRAM_SLP
        uint32_t PCIE_PORT0_SRAM_SLP         :1;      ///<BIT [7] PCIe_Port0_SRAM_SLP
        uint32_t PCIE_PORT1_SRAM_SLP         :1;      ///<BIT [8] PCIe_Port1_SRAM_SLP
        uint32_t CM3_SRAM_SLP                :1;      ///<BIT [9] CM3_SRAM_SLP
        uint32_t RSVD_10                     :1;      ///<BIT [10] Reserved
        uint32_t MAES_NVME_RET_SRAM_SLP      :1;      ///<BIT [11] MAES_NVME_RET_SRAM_SLP
        uint32_t IDS_SRAM_GRP1_SLP           :1;      ///<BIT [12] IDS_SRAM_GRP1_SLP
        uint32_t IDS_SRAM_GRP2_SLP           :1;      ///<BIT [13] IDS_SRAM_GRP2_SLP
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} MemoryPowerControl0SleepMode_t;

/// @brief 0x9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] Reserved
        uint32_t CLUSTER0_ITCM_DTCM_DSLP     :1;      ///<BIT [1] Cluster0_ITCM_DTCM_DSLP
        uint32_t CLUSTER0_SRAM_DSLP          :1;      ///<BIT [2] Cluster0_SRAM_DSLP
        uint32_t CLUSTER1_ITCM_DTCM_DSLP     :1;      ///<BIT [3] Cluster1_ITCM_DTCM_DSLP
        uint32_t CLUSTER1_SRAM_DSLP          :1;      ///<BIT [4] Cluster1_SRAM_DSLP
        uint32_t UNI_SRAM_DSLP               :1;      ///<BIT [5] UNI_SRAM_DSLP
        uint32_t FCT_SRAM_DSLP               :1;      ///<BIT [6] FCT_SRAM_DSLP
        uint32_t PCIE_PORT0_SRAM_DSLP        :1;      ///<BIT [7] PCIe_Port0_SRAM_DSLP
        uint32_t PCIE_PORT1_SRAM_DSLP        :1;      ///<BIT [8] PCIe_Port1_SRAM_DSLP
        uint32_t CM3_SRAM_DSLP               :1;      ///<BIT [9] CM3_SRAM_DSLP
        uint32_t RSVD_10                     :1;      ///<BIT [10] Reserved
        uint32_t MAES_NVME_RET_SRAM_DSLP     :1;      ///<BIT [11] MAES_NVME_RET_SRAM_DSLP
        uint32_t IDS_SRAM_GRP1_DSLP          :1;      ///<BIT [12] IDS_SRAM_GRP1_DSLP
        uint32_t IDS_SRAM_GRP2_DSLP          :1;      ///<BIT [13] IDS_SRAM_GRP2_DSLP
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} MemoryPowerControl1DeepSleepMode_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ROM_SD                  :1;      ///<BIT [0] CPU_ROM_SD
        uint32_t CLUSTER0_ITCM_DTCM_SD       :1;      ///<BIT [1] Cluster0_ITCM_DTCM_SD
        uint32_t CLUSTER0_SRAM_SD            :1;      ///<BIT [2] Cluster0_SRAM_SD
        uint32_t CLUSTER1_ITCM_DTCM_SD       :1;      ///<BIT [3] Cluster1_ITCM_DTCM_SD
        uint32_t CLUSTER1_SRAM_SD            :1;      ///<BIT [4] Cluster1_SRAM_SD
        uint32_t UNI_SRAM_SD                 :1;      ///<BIT [5] UNI_SRAM_SD
        uint32_t FCT_SRAM_SD                 :1;      ///<BIT [6] FCT_SRAM_SD
        uint32_t PCIE_PORT0_SRAM_SD          :1;      ///<BIT [7] PCIe_Port0_SRAM_SD
        uint32_t PCIE_PORT1_SRAM_SD          :1;      ///<BIT [8] PCIe_Port1_SRAM_SD
        uint32_t CM3_SRAM_SD                 :1;      ///<BIT [9] CM3_SRAM_SD
        uint32_t FCT_ROM_SD                  :1;      ///<BIT [10] FCT_ROM_SD
        uint32_t MAES_NVME_RET_SRAM_SD       :1;      ///<BIT [11] MAES_NVME_RET_SRAM_SD
        uint32_t IDS_SRAM_GRP1_SD            :1;      ///<BIT [12] IDS_SRAM_GRP1_SD
        uint32_t IDS_SRAM_GRP2_SD            :1;      ///<BIT [13] IDS_SRAM_GRP2_SD
        uint32_t CM3_ROM_SD                  :1;      ///<BIT [14] CM3_ROM_SD
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} MemoryPowerControl2ShutDownMode_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GPIO_INT_POR                :14;     ///<BIT [13:0] GPIO_INT_POR
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t SMBALERT_RST_POR            :1;      ///<BIT [16] SMBALERT_RST_POR
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} GpioInteruptPolarityControl_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GPIO_INT_STS                :14;     ///<BIT [13:0] GPIO_INT_STS
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} GpioInteruptStatus_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SOC_GPIO_WKUP_EN            :14;     ///<BIT [13:0] SOC_GPIO_WKUP_EN
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t SOC_SMB_WKUP_EN             :1;      ///<BIT [16] SOC_SMB_WKUP_EN
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} SocGpioWakeupEnable_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GPIO0_INT_EN                :1;      ///<BIT [0] GPIO0_INT_EN
        uint32_t GPIO1_INT_EN                :1;      ///<BIT [1] GPIO1_INT_EN
        uint32_t GPIO2_INT_EN                :1;      ///<BIT [2] GPIO2_INT_EN
        uint32_t GPIO3_INT_EN                :1;      ///<BIT [3] GPIO3_INT_EN
        uint32_t GPIO4_INT_EN                :1;      ///<BIT [4] GPIO4_INT_EN
        uint32_t GPIO5_INT_EN                :1;      ///<BIT [5] GPIO5_INT_EN
        uint32_t GPIO6_INT_EN                :1;      ///<BIT [6] GPIO6_INT_EN
        uint32_t GPIO7_INT_EN                :1;      ///<BIT [7] GPIO7_INT_EN
        uint32_t GPIO8_INT_EN                :1;      ///<BIT [8] GPIO8_INT_EN
        uint32_t GPIO9_INT_EN                :1;      ///<BIT [9] GPIO9_INT_EN
        uint32_t GPIO10_INT_EN               :1;      ///<BIT [10] GPIO10_INT_EN
        uint32_t GPIO11_INT_EN               :1;      ///<BIT [11] GPIO11_INT_EN
        uint32_t GPIO12_INT_EN               :1;      ///<BIT [12] GPIO12_INT_EN
        uint32_t GPIO13_INT_EN               :1;      ///<BIT [13] GPIO13_INT_EN
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} GpioIntrEnable_t;

/// @brief 0x140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SOC_TIMER1_WKUP_EN          :1;      ///<BIT [0] SOC_Timer1_WKUP_EN
        uint32_t SOC_UART_TX_WKUP_EN         :1;      ///<BIT [1] SOC_UART_TX_WKUP_EN
        uint32_t SOC_UART_RX_WKUP_EN         :1;      ///<BIT [2] SOC_UART_RX_WKUP_EN
        uint32_t SOC_CLKREQ_WKUP_EN          :1;      ///<BIT [3] SOC_CLKREQ_WKUP_EN
        uint32_t SOC_TIMER2_WKUP_EN          :1;      ///<BIT [4] SOC_Timer2_WKUP_EN
        uint32_t SOC_TIMER3_WKUP_EN          :1;      ///<BIT [5] SOC_Timer3_WKUP_EN
        uint32_t SOC_TIMER4_WKUP_EN          :1;      ///<BIT [6] SOC_Timer4_WKUP_EN
        uint32_t RSVD_7_27                   :21;     ///<BIT [27:7] Reserved
        uint32_t SOC_C1_WKUP_EVENT_EN        :1;      ///<BIT [28] SOC_C1_WKUP_EVENT_EN
        uint32_t SOC_C0_WKUP_EVENT_EN        :1;      ///<BIT [29] SOC_C0_WKUP_EVENT_EN
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} SocWakeupIntrEnable_t;

/// @brief 0x150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C0_SOC_WKUP_EVENT_EN        :1;      ///<BIT [0] C0_SOC_WKUP_EVENT_EN
        uint32_t C0_PCIE_P1_WKUP_EVENT_EN    :1;      ///<BIT [1] C0_PCIe_P1_WKUP_EVENT_EN
        uint32_t C0_PCIE_P0_WKUP_EVENT_EN    :1;      ///<BIT [2] C0_PCIe_P0_WKUP_EVENT_EN
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] Reserved
        uint32_t C1_SOC_WKUP_EVENT_EN        :1;      ///<BIT [16] C1_SOC_WKUP_EVENT_EN
        uint32_t C1_PCIE_P1_WKUP_EVENT_EN    :1;      ///<BIT [17] C1_PCIe_P1_WKUP_EVENT_EN
        uint32_t C1_PCIE_P0_WKUP_EVENT_EN    :1;      ///<BIT [18] C1_PCIe_P0_WKUP_EVENT_EN
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] Reserved
    } b;
} Cluster0Cluster1WakeupIntrEnable_t;

/// @brief 0x160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] Reserved
        uint32_t IDS_MEMREPAIR_DONE          :1;      ///<BIT [16] IDS_MEMRepair_Done
        uint32_t C1_MEMREPAIR_DONE           :1;      ///<BIT [17] C1_MEMRepair_Done
        uint32_t C0_MEMREPAIR_DONE           :1;      ///<BIT [18] C0_MEMRepair_Done
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t CM3_SRAM_SD_BCM             :1;      ///<BIT [20] CM3_SRAM_SD_BCM
        uint32_t SOC_VDDOFF_DET_BCM          :1;      ///<BIT [21] SOC_VDDOFF_DET_BCM
        uint32_t SOC_PWRDWN_DET_BCM          :1;      ///<BIT [22] SOC_PWRDWN_DET_BCM
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t CM3_SLEEPING                :1;      ///<BIT [24] CM3_SLEEPING
        uint32_t CM3_SLEEPDEEP               :1;      ///<BIT [25] CM3_SLEEPDEEP
        uint32_t SOC_MEM_REPAIR_TIMEOUT      :1;      ///<BIT [26] SOC_MEM_REPAIR_TIMEOUT
        uint32_t CLUSTER1_MEM_REPAIR_TIMEOUT :1;      ///<BIT [27] Cluster1_MEM_REPAIR_TIMEOUT
        uint32_t CLUSTER0_MEM_REPAIR_TIMEOUT :1;      ///<BIT [28] Cluster0_MEM_REPAIR_TIMEOUT
        uint32_t SOC_MEM_REPAIR_STS          :1;      ///<BIT [29] SOC_MEM_REPAIR_STS
        uint32_t CLUSTER1_MEM_REPAIR_STS     :1;      ///<BIT [30] Cluster1_MEM_REPAIR_STS
        uint32_t CLUSTER0_MEM_REPAIR_STS     :1;      ///<BIT [31] Cluster0_MEM_REPAIR_STS
    } b;
} PowerControlStatus1_t;

/// @brief 0x164
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLUSTER0_PWR_SW_CNTL_STS    :2;      ///<BIT [1:0] Cluster0_PWR_SW_Cntl_STS
        uint32_t CLUSTER1_PWR_SW_CNTL_STS    :2;      ///<BIT [3:2] Cluster1_PWR_SW_Cntl_STS
        uint32_t PCIE_P0_PWR_SW_CNTL_STS     :2;      ///<BIT [5:4] PCIe_P0_PWR_SW_Cntl_STS
        uint32_t PCIE_P1_PWR_SW_CNTL_STS     :2;      ///<BIT [7:6] PCIe_P1_PWR_SW_Cntl_STS
        uint32_t FCT1_PWR_SW_CNTL_STS        :2;      ///<BIT [9:8] FCT1_PWR_SW_Cntl_STS
        uint32_t FCT2_PWR_SW_CNTL_STS        :2;      ///<BIT [11:10] FCT2_PWR_SW_Cntl_STS
        uint32_t FCT3_PWR_SW_CNTL_STS        :2;      ///<BIT [13:12] FCT3_PWR_SW_Cntl_STS
        uint32_t FCT4_PWR_SW_CNTL_STS        :2;      ///<BIT [15:14] FCT4_PWR_SW_Cntl_STS
        uint32_t NVME_PWR_SW_CNTL_STS        :2;      ///<BIT [17:16] NVME_PWR_SW_Cntl_STS
        uint32_t MAES_PWR_SW_CNTL_STS        :2;      ///<BIT [19:18] MAES_PWR_SW_Cntl_STS
        uint32_t UNI_TOP1_PWR_SW_CNTL_STS    :2;      ///<BIT [21:20] UNI_TOP1_PWR_SW_Cntl_STS
        uint32_t UNI_TOP2_DDR_PWR_SW_CNTL_STS :2;      ///<BIT [23:22] UNI_TOP2_DDR PWR_SW_Cntl_STS
        uint32_t UNI_TOP2_PWR_SW_CNTL_STS    :2;      ///<BIT [25:24] UNI_TOP2_PWR_SW_Cntl_STS
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} PowerControlStatus2_t;

/// @brief 0x168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SOC_PWR_OFF                 :1;      ///<BIT [0] SOC_PWR_OFF
        uint32_t SOC_LOW_PWR                 :1;      ///<BIT [1] SOC_Low_PWR
        uint32_t CLUSTER0_PWR_OFF            :1;      ///<BIT [2] CLuster0_PWR_OFF
        uint32_t CLUSTER0_LOW_PWR            :1;      ///<BIT [3] Cluster0_Low_PWR
        uint32_t CLUSTER1_PWR_OFF            :1;      ///<BIT [4] Cluster1_PWR_OFF
        uint32_t CLUSTER1_LOW_PWR            :1;      ///<BIT [5] Cluster1_Low_PWR
        uint32_t PCIE_P0_PWR_OFF             :1;      ///<BIT [6] PCIe_P0_PWR_OFF
        uint32_t PCIE_P0_LOW_PWR             :1;      ///<BIT [7] PCIe_P0_Low_PWR
        uint32_t PCIE_P1_PWR_OFF             :1;      ///<BIT [8] PCIe_P1_PWR_OFF
        uint32_t PCIE_P1_LOW_PWR             :1;      ///<BIT [9] PCIe_P1_Low_PWR
        uint32_t RESERVED                    :6;      ///<BIT [15:10] Reserved
        uint32_t PCIE_P1_PWR_ON              :1;      ///<BIT [16] PCIe_P1_PWR_On
        uint32_t PCIE_P0_PWR_ON              :1;      ///<BIT [17] PCIe_P0_PWR_On
        uint32_t CLUSTER1_PWR_ON             :1;      ///<BIT [18] Cluster1_PWR_On
        uint32_t CLUSTER0_PWR_ON             :1;      ///<BIT [19] Cluster0_PWR_On
        uint32_t SOC_PWR_ON                  :1;      ///<BIT [20] SOC_PWR_On
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} PowerState_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SOC_PWRMGT_MON_SEL          :4;      ///<BIT [3:0] SOC_PWRMGT_MON_SEL
        uint32_t CLUSTER0_PWRMGT_MON_SEL     :2;      ///<BIT [5:4] Cluster0_PWRMGT_MON_SEL
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t CLUSTER1_PWRMGT_MON_SEL     :2;      ///<BIT [9:8] Cluster1_PWRMGT_MON_SEL
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t RSVD_12                     :1;      ///<BIT [12] PCIe_P0_PWRMGT_MON_SEL
        uint32_t RSVD_13                     :1;      ///<BIT [13] Reserved
        uint32_t PCIE_P1_PWRMGT_MON_SEL      :1;      ///<BIT [14] PCIe_P1_PWRMGT_MON_SEL
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t PWRMGT_MON_SEL              :4;      ///<BIT [19:16] PWRMGT_MON_SEL
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t DBG_DDRPHY_PU_0             :1;      ///<BIT [24] DBG_DDRPHY_PU_0
        uint32_t DBG_DDRPHY_PU_1             :1;      ///<BIT [25] DBG_DDRPHY_PU_1
        uint32_t DBG_DDRPHY_PU_2             :1;      ///<BIT [26] DBG_DDRPHY_PU_2
        uint32_t DBG_DDRPHY_BYPASS_0         :1;      ///<BIT [27] DBG_DDRPHY_BYPASS_0
        uint32_t DBG_DDRPHY_BYPASS_1         :1;      ///<BIT [28] DBG_DDRPHY_BYPASS_1
        uint32_t DBG_DDRPHY_BYPASS_2         :1;      ///<BIT [29] DBG_DDRPHY_BYPASS_2
        uint32_t RSVD_30                     :1;      ///<BIT [30] Reserved
        uint32_t DBG_DDRPHY_EN               :1;      ///<BIT [31] DBG_DDRPHY_EN
    } b;
} DebugPurposeRegister_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERST0_DB_IN_BLK            :1;      ///<BIT [0] PERST0_DB_IN_BLK
        uint32_t PERST0_DB_RST               :1;      ///<BIT [1] PERST0_DB_RST
        uint32_t PERST0_DB_BYPASS            :1;      ///<BIT [2] PERST0_DB_BYPASS
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t PERST1_DB_IN_BLK            :1;      ///<BIT [4] PERST1_DB_IN_BLK
        uint32_t PERST1_DB_RST               :1;      ///<BIT [5] PERST1_DB_RST
        uint32_t PERST1_DB_BYPASS            :1;      ///<BIT [6] PERST1_DB_BYPASS
        uint32_t RSVD_7_30                   :24;     ///<BIT [30:07] Reserved
        uint32_t PERST_DB_OSCCLK_SEL         :1;      ///<BIT [31] PERST_DB_OSCCLK_Sel
    } b;
} PerstDebouncingControlRegister_t;

typedef struct
{
    CpuLoadStatus_t cpuLoadStatus;                                          // 0x0 : CPU_Load_Status / CPU Load Status
    DynamicModeOptions_t dynamicModeOptions;                                // 0x4 : Dynamic_Mode_Options / Dynamic Mode Options
    CounterValueSelect_t counterValueSelect;                                // 0x8 : Counter_Value_Select / Counter Value Select
    uint8_t rsvdC[4];                                                       // 0xC : rsvd_c / rsvd_c
    Cluster0L0l1CfgIntMode_t cluster0L0l1CfgIntMode;                        // 0x10 : Cluster0_L0_L1_Configuration_INT_Mode / Cluster0 L0/L1 Configuration INT Mode
    Cluster0L2l3Cfg_t cluster0L2l3Cfg[2];                                   // 0x14 : Cluster0_L2_L3_Configuration / Cluster0 L2/L3 Configuration
    Cluster0L6l7CfgPpdMode_t cluster0L6l7CfgPpdMode;                        // 0x1C : Cluster0_L6_L7_Configuration_PPD_mode / Cluster0 L6/L7 Configuration PPD Mode
    Cluster1L0l1CfgIntMode_t cluster1L0l1CfgIntMode;                        // 0x20 : Cluster1_L0_L1_Configuration_INT_mode / Cluster1 L0/L1 Configuration INT Mode
    Cluster1L2l3Cfg_t cluster1L2l3Cfg;                                      // 0x24 : Cluster1_L2_L3_Configuration / Cluster1 L2/L3 Configuration
    Cluster1L4l5Cfg_t cluster1L4l5Cfg;                                      // 0x28 : Cluster1_L4_L5_Configuration / Cluster1 L4/L5 Configuration
    Cluster1L6l7CfgPpdMode_t cluster1L6l7CfgPpdMode;                        // 0x2C : Cluster1_L6_L7_Configuration_PPD_mode / Cluster1 L6/L7 Configuration PPD Mode
    uint8_t rsvd30[16];                                                     // 0x30 : rsvd_30 / rsvd_30
    PowerDownControl_t powerDownControl;                                    // 0x40 : Power_Down_Control / Power Down Control
    CpuCluster0PowerControl_t cpuCluster0PowerControl[2];                   // 0x44 : CPU_Cluster0_Power_Control / CPU Cluster0 Power Control
    PowerDownOptions_t powerDownOptions;                                    // 0x4C : Power_Down_Options / Power Down Options
    PowerDownCounters0_t powerDownCounters0;                                // 0x50 : Power_Down_Counters_0 / Power Down Counters 0
    PowerDownCounters1_t powerDownCounters1;                                // 0x54 : Power_Down_Counters_1 / Power Down Counters 1
    PowerDownCouters2_t powerDownCouters2;                                  // 0x58 : Power_Down_Counters_2 / Power Down Couters 2
    uint8_t rsvd5c[8];                                                      // 0x5C : rsvd_5c / rsvd_5c
    CpuWakeupCfg1_t cpuWakeupCfg1;                                          // 0x64 : CPU_WAKEUP_CONFIG1 / CPU Wakeup Configure 1
    CpuWakeupCfg2_t cpuWakeupCfg2;                                          // 0x68 : CPU_WAKEUP_CONFIG2 / CPU Wakeup Configure 2
    uint8_t rsvd6c[20];                                                     // 0x6C : rsvd_6c / rsvd_6c
    PowerDownOptions1_t powerDownOptions1;                                  // 0x80 : Power_Down_Options1 / Power Down Options 1
    PciePort01PowerControl_t pciePort01PowerControl;                        // 0x84 : PCIe_Port0_1_Power_Control / PCIe Port01 Power Control
    PcieSmbusPowerControlStatus_t pcieSmbusPowerControlStatus;              // 0x88 : PCIe_SMBus_Power_Control_Status / PCIe SMBus Power Control Status
    PcieClkreqAndSmbusIntrEnable_t pcieClkreqAndSmbusIntrEnable;            // 0x8C : PCIe_CLKREQ_SMBus_Interrupt_Enable / PCIe CLKREQ and SMBus Interrupt Enable.
    MemoryPowerRegisterControlEnable_t memoryPowerRegisterControlEnable;    // 0x90 : Memory_Power_REG_CTRL_EN / Memory Power Register Control Enable
    uint8_t rsvd94[4];                                                      // 0x94 : rsvd_94 / rsvd_94
    MemoryPowerControl0SleepMode_t memoryPowerControl0SleepMode;            // 0x98 : Memory_Power_Control_0_SLP / Memory Power Control 0 Sleep Mode
    MemoryPowerControl1DeepSleepMode_t memoryPowerControl1DeepSleepMode;    // 0x9C : Memory_Power_Control_1_DSLP / Memory Power Control 1 Deep Sleep Mode
    MemoryPowerControl2ShutDownMode_t memoryPowerControl2ShutDownMode;      // 0xA0 : Memory_Power_Control_2_SD / Memory Power Control 2 Shut Down Mode
    uint8_t rsvdA4[92];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    GpioInteruptPolarityControl_t gpioInteruptPolarityControl;              // 0x100 : GPIO_Interupt_Polarity_Control / GPIO Interupt Polarity Control
    GpioInteruptStatus_t gpioInteruptStatus;                                // 0x104 : GPIO_Interupt_Status / GPIO Interupt Status
    SocGpioWakeupEnable_t socGpioWakeupEnable;                              // 0x108 : SOC_GPIO_Wakeup_EN / SOC GPIO Wakeup Enable
    PciePort0GpioWakeupEnable_t pciePort0GpioWakeupEnable[2];               // 0x10C : PCIe_Port0_GPIO_Wakeup_EN / PCIe Port0 GPIO Wakeup Enable
    Cluster0GpioWakeupEnable_t cluster0GpioWakeupEnable[2];                 // 0x114 : Cluster0_GPIO_Wakeup_EN / Cluster0 GPIO Wakeup Enable
    GpioIntrEnable_t gpioIntrEnable;                                        // 0x11C : GPIO_Interrupt_EN / GPIO Interrupt Enable
    uint32_t cluster0WakeupIntrEnable1C0IntEn;                              // 0x120 : Cluster0_Wakeup_Interrupt_EN_1 / Cluster0 Wakeup Interrupt Enable 1
    uint32_t cluster0WakeupIntrEnable2C0IntEn;                              // 0x124 : Cluster0_Wakeup_Interrupt_EN_2 / Cluster0 Wakeup interrupt Enable 2
    uint32_t cluster0WakeupIntrEnable3C0IntEn;                              // 0x128 : Cluster0_Wakeup_Interrupt_EN_3 / Cluster0 Wakeup Interrupt Enable 3
    uint32_t cluster0WakeupIntrEnable4;                                     // 0x12C : Cluster0_Wakeup_Interrupt_EN_4 / Cluster0 Wakeup Interrupt Enable 4
    uint32_t cluster1WakeupInterrtuptEnable1C1IntEn;                        // 0x130 : Cluster1_Wakeup_Interrtupt_EN_1 / Cluster1 Wakeup Interrtupt Enable 1
    uint32_t cluster1WakeupIntrEnable2C1IntEn;                              // 0x134 : Cluster1_Wakeup_Interrupt_EN_2 / Cluster1 Wakeup interrupt Enable 2
    uint32_t cluster1WakeupIntterruptEnable3C1IntEn;                        // 0x138 : Cluster1_Wakeup_Intterrupt_EN_3 / Cluster1 Wakeup Intterrupt Enable 3
    uint32_t cluster1WakeupIntrEnable4;                                     // 0x13C : Cluster1_Wakeup_Interrupt_EN_4 / Cluster1 Wakeup Interrupt Enable_4
    SocWakeupIntrEnable_t socWakeupIntrEnable;                              // 0x140 : SOC_Wakeup_Interrupt_EN / SOC Wakeup Interrupt Enable
    uint8_t rsvd144[4];                                                     // 0x144 : rsvd_144 / rsvd_144
    PciePort0WakeupIntrEnable_t pciePort0WakeupIntrEnable[2];               // 0x148 : Pcie_Port0_Wakeup_Interrupt_EN / Pcie Port0 Wakeup Interrupt Enable
    Cluster0Cluster1WakeupIntrEnable_t cluster0Cluster1WakeupIntrEnable;    // 0x150 : Cluster0/1_Wakeup Interrupt EN / Cluster0 & Cluster1 Wakeup Interrupt Enable
    uint8_t rsvd154[12];                                                    // 0x154 : rsvd_154 / rsvd_154
    PowerControlStatus1_t powerControlStatus1;                              // 0x160 : PWR_CNTL_STS1 / Power Control Status 1
    PowerControlStatus2_t powerControlStatus2;                              // 0x164 : PWR_CNTL_STS2 / Power Control Status2
    PowerState_t powerState;                                                // 0x168 : Power_State / Power State
    uint8_t rsvd16c[20];                                                    // 0x16C : rsvd_16c / rsvd_16c
    DebugPurposeRegister_t debugPurposeRegister;                            // 0x180 : Debug_purpose_Register / Debug purpose Register.
    uint8_t rsvd184[124];                                                   // 0x184 : rsvd_184 / rsvd_184
    uint32_t cluster0Core0VddOffReturningAddressCluster0C0RetAddr;          // 0x200 : Cluster0_C0_VDDOFF_Ret_Addr / Cluster0 Core0 VDD Off Returning Address
    uint32_t cluster0Core1VddOffReturningAddressCluster0C1RetAddr;          // 0x204 : Cluster0_C1_VDDOFF_Ret_Addr / Cluster0 Core1 VDD Off Returning Address
    uint32_t cluster0Core2VddOffReturningAddressCluster0C2RetAddr;          // 0x208 : Cluster0_C2_VDDOFF_Ret_Addr / Cluster0 Core2 VDD Off Returning Address
    uint32_t cluster0Core3VddOffReturningAddressCluster0C3RetAddr;          // 0x20C : Cluster0_C3_VDDOFF_Ret_Addr / Cluster0 Core3 VDD Off Returning Address
    uint32_t cluster1Core0VddOffReturningAddressCluster1C0RetAddr;          // 0x210 : Cluster1_C0_VDDOFF_Ret_Addr / Cluster1 Core0 VDD Off Returning Address
    uint32_t cluster1Core1VddOffReturningAddressCluster1C1RetAddr;          // 0x214 : Cluster1_C1_VDDOFF_Ret_Addr / Cluster1 Core1 VDD Off Returning Address
    uint32_t cluster1Core2VddOffReturningAddressCluster1C2RetAddr;          // 0x218 : Cluster1_C2_VDDOFF_Ret_Addr / Cluster1 Core2 VDD Off Returning Address
    uint32_t cluster1Core3VddOffReturningAddressCluster1C3RetAddr;          // 0x21C : Cluster1_C3_VDDOFF_Ret_Addr / Cluster1 Core3 VDD Off Returning Address
    uint32_t socRomSafemodeSetting[2];                                      // 0x220 : SOC_ROM_SafteMode_Setting_0 / SOC ROM Safe Mode Setting 0
    uint32_t cluster0Core0SocWatchDogTimerReturnAddressSocVddoffInfo0;      // 0x228 : Cluster0_C0_SOC_WDT_Ret_Addr / Cluster0 Core0 SOC Watch Dog Timer Return Address
    uint32_t socVddoffInfo[13];                                             // 0x22C : SOC_VDDOFF_INFO_1 / SOC VDDOFF INFO 1
    uint8_t rsvd260[160];                                                   // 0x260 : rsvd_260 / rsvd_260
    PerstDebouncingControlRegister_t perstDebouncingControlRegister;        // 0x300 : PERST_DB_CTRL_REG / PERST Debouncing Control Register
    Perst0DebouncingLowThr_t perst0DebouncingLowThr;                        // 0x304 : PERST0_DB_L_TRHD / PERST0 Debouncing Low Threshold
    Perst0DebouncingHighThr_t perst0DebouncingHighThr;                      // 0x308 : PERST0_DB_H_TRHD / PERST0 Debouncing High Threshold
    Perst0DebouncingLowThr_t perst1DebouncingLowThr;                        // 0x30C : PERST1_DB_L_TRHD / PERST1 Debouncing Low Threshold
    Perst0DebouncingHighThr_t perst1DebouncingHighThr;                      // 0x310 : PERST1_DB_H_TRHD / PERST1 Debouncing High Threshold
} Pmu_t;

COMPILE_ASSERT(offsetof(Pmu_t,cpuLoadStatus)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,dynamicModeOptions)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,counterValueSelect)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0L0l1CfgIntMode)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0L6l7CfgPpdMode)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1L0l1CfgIntMode)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1L2l3Cfg)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1L4l5Cfg)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1L6l7CfgPpdMode)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownControl)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownOptions)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownCounters0)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownCounters1)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownCouters2)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cpuWakeupCfg1)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cpuWakeupCfg2)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerDownOptions1)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,pciePort01PowerControl)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,pcieSmbusPowerControlStatus)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,pcieClkreqAndSmbusIntrEnable)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,memoryPowerRegisterControlEnable)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,memoryPowerControl0SleepMode)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,memoryPowerControl1DeepSleepMode)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,memoryPowerControl2ShutDownMode)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,gpioInteruptPolarityControl)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,gpioInteruptStatus)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,socGpioWakeupEnable)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,gpioIntrEnable)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0WakeupIntrEnable1C0IntEn)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0WakeupIntrEnable2C0IntEn)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0WakeupIntrEnable3C0IntEn)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0WakeupIntrEnable4)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1WakeupInterrtuptEnable1C1IntEn)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1WakeupIntrEnable2C1IntEn)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1WakeupIntterruptEnable3C1IntEn)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1WakeupIntrEnable4)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,socWakeupIntrEnable)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Cluster1WakeupIntrEnable)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerControlStatus1)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerControlStatus2)==0x164,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,powerState)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,debugPurposeRegister)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Core0VddOffReturningAddressCluster0C0RetAddr)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Core1VddOffReturningAddressCluster0C1RetAddr)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Core2VddOffReturningAddressCluster0C2RetAddr)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Core3VddOffReturningAddressCluster0C3RetAddr)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1Core0VddOffReturningAddressCluster1C0RetAddr)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1Core1VddOffReturningAddressCluster1C1RetAddr)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1Core2VddOffReturningAddressCluster1C2RetAddr)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster1Core3VddOffReturningAddressCluster1C3RetAddr)==0x21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,socRomSafemodeSetting)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,cluster0Core0SocWatchDogTimerReturnAddressSocVddoffInfo0)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,socVddoffInfo)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Pmu_t,perstDebouncingControlRegister)==0x300,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Pmu_t rPmu; ///< 0x10113000
