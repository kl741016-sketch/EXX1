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
//! @brief APB_Registers Registers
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
        uint32_t CM3_RAM_UNCORR_ECC_ERR_CNT  :8;      ///<BIT [7:0] CM3_RAM_UNCORR_ECC_ERR_CNT
        uint32_t CM3_RAM_CORR_ECC_ERR_CNT    :8;      ///<BIT [15:8] CM3_RAM_CORR_ECC_ERR_CNT
        uint32_t CM3_ROM_UNCORR_ECC_ERR_CNT  :8;      ///<BIT [23:16] CM3_ROM_UNCORR_ECC_ERR_CNT
        uint32_t CM3_ROM_CORR_ECC_ERR_CNT    :8;      ///<BIT [31:24] CM3_ROM_CORR_ECC_ERR_CNT
    } b;
} EhsmMemoryEccErrorCount0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BCM_DAP_DIS                 :1;      ///<BIT [0] BCM_DAP_DIS
        uint32_t SOC_JTAG_DIS                :1;      ///<BIT [1] SOC_JTAG_DIS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] Reserved
    } b;
} DebugAccessPortDisableReg_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REPAIR_STAT                 :2;      ///<BIT [1:0] REPAIR_STAT
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} MemoryRepair_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAD_PIO_ZN                  :5;      ///<BIT [4:0] PAD_PIO_ZN
        uint32_t PAD_PIO_ZP                  :5;      ///<BIT [9:5] PAD_PIO_ZP
        uint32_t PAD_SIO_ZN                  :5;      ///<BIT [14:10] PAD_SIO_ZN
        uint32_t PAD_SIO_ZP                  :5;      ///<BIT [19:15] PAD_SIO_ZP
        uint32_t PAD_GIO_ZN                  :5;      ///<BIT [24:20] PAD_GIO_ZN
        uint32_t PAD_GIO_ZP                  :5;      ///<BIT [29:25] PAD_GIO_ZP
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} PadCfg_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] Reserved
        uint32_t GPIOPIN_6_4_PU              :3;      ///<BIT [6:4] GPIOPIN_6_4_PU
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t GPIOPIN_10_8_PU             :3;      ///<BIT [10:8] GPIOPIN_10_8_PU
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t GPIOPIN_13_12_PU            :2;      ///<BIT [13:12] GPIOPIN_13_12_PU
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] Reserved
        uint32_t GPIOPIN_6_4_PD              :3;      ///<BIT [22:20] GPIOPIN_6_4_PD
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t GPIOPIN_10_8_PD             :3;      ///<BIT [26:24] GPIOPIN_10_8_PD
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t GPIOPIN_13_12_PD            :2;      ///<BIT [29:28] GPIOPIN_13_12_PD
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} TestpinPullupAndPulldownEnable_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_JT0_CLK_PU              :1;      ///<BIT [0] PIN_JT0_CLK_PU
        uint32_t PIN_JT0_TMS_PU              :1;      ///<BIT [1] PIN_JT0_TMS_PU
        uint32_t PIN_JT0_DO_PU               :1;      ///<BIT [2] PIN_JT0_DO_PU
        uint32_t PIN_JT0_DI_PU               :1;      ///<BIT [3] PIN_JT0_DI_PU
        uint32_t PIN_JT0_RSTN_PU             :1;      ///<BIT [4] PIN_JT0_RSTN_PU
        uint32_t PIN_F_CS0_N_PU              :1;      ///<BIT [5] PIN_F_CS0_N_PU
        uint32_t PIN_F_CS1_N_PU              :1;      ///<BIT [6] PIN_F_CS1_N_PU
        uint32_t PIN_F_CLK_PU                :1;      ///<BIT [7] PIN_F_CLK_PU
        uint32_t PIN_F_D_PU                  :1;      ///<BIT [8] PIN_F_D_PU
        uint32_t PIN_F_Q_PU                  :1;      ///<BIT [9] PIN_F_Q_PU
        uint32_t PIN_SMBSUS_PU               :1;      ///<BIT [10] PIN_SMBSUS_PU
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] reserved
        uint32_t PIN_JT0_CLK_PD              :1;      ///<BIT [16] PIN_JT0_CLK_PD
        uint32_t PIN_JT0_TMS_PD              :1;      ///<BIT [17] PIN_JT0_TMS_PD
        uint32_t PIN_JT0_DO_PD               :1;      ///<BIT [18] PIN_JT0_DO_PD
        uint32_t PIN_JT0_DI_PD               :1;      ///<BIT [19] PIN_JT0_DI_PD
        uint32_t PIN_JT0_RSTN_PD             :1;      ///<BIT [20] PIN_JT0_RSTN_PD
        uint32_t PIN_F_CS0_N_PD              :1;      ///<BIT [21] PIN_F_CS0_N_PD
        uint32_t PIN_F_CS1_N_PD              :1;      ///<BIT [22] PIN_F_CS1_N_PD
        uint32_t PIN_F_CLK_PD                :1;      ///<BIT [23] PIN_F_CLK_PD
        uint32_t PIN_F_D_PD                  :1;      ///<BIT [24] PIN_F_D_PD
        uint32_t PIN_F_Q_PD                  :1;      ///<BIT [25] PIN_F_Q_PD
        uint32_t PIN_SMBSUS_PD               :1;      ///<BIT [26] PIN_SMBSUS_PD
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] reserved
    } b;
} MiscellaneousPinPullupAndPulldownEnable_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_OSC                     :1;      ///<BIT [0] RST_OSC
        uint32_t RST_RFSH                    :1;      ///<BIT [1] RST_RFSH
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] Reserved
        uint32_t RST_MCU                     :1;      ///<BIT [4] RST_MCU
        uint32_t RESERVED                    :1;      ///<BIT [5] reserved
        uint32_t RST_CPU_JT                  :1;      ///<BIT [6] RST_CPU_JT
        uint32_t RST_PDBG                    :1;      ///<BIT [7] RST_PDBG
        uint32_t RST_TRACE                   :1;      ///<BIT [8] RST_TRACE
        uint32_t RSVD_9                      :1;      ///<BIT [9] rsvd
        uint32_t RST_FLASH                   :1;      ///<BIT [10] RST_FLASH
        uint32_t RST_SYSAXI                  :1;      ///<BIT [11] RST_SYSAXI
        uint32_t RST_PCIAXI                  :1;      ///<BIT [12] RST_PCIAXI
        uint32_t RST_ECC                     :1;      ///<BIT [13] RST_ECC
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] reserved
        uint32_t WDT_RBOOT_TMR_MAX_VAL       :12;     ///<BIT [27:16] WDT_RBOOT_TMR_MAX_VAL
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] reserved1
    } b;
} ResetControl_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_TIMER                   :1;      ///<BIT [0] RST_TIMER
        uint32_t RST_UART                    :1;      ///<BIT [1] RST_UART
        uint32_t RST_DSM                     :1;      ///<BIT [2] RST_DSM
        uint32_t RST_XOR                     :1;      ///<BIT [3] RST_XOR
        uint32_t RST_DMAC                    :1;      ///<BIT [4] RST_DMAC
        uint32_t RST_PCIE0                   :1;      ///<BIT [5] RST_PCIE0
        uint32_t RST_PCIE1                   :1;      ///<BIT [6] RST_PCIE1
        uint32_t RST_FCLK                    :1;      ///<BIT [7] RST_FCLK
        uint32_t RST_NVME                    :1;      ///<BIT [8] RST_NVME
        uint32_t RST_DDR                     :1;      ///<BIT [9] RST_DDR
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] reserved
    } b;
} ResetControl2_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WARM_RESET_VAL              :16;     ///<BIT [15:0] WARM_RESET_VAL
        uint32_t WARM_RST_WIDTH              :8;      ///<BIT [23:16] WARM_RST_WIDTH
        uint32_t RSVD_24_29                  :6;      ///<BIT [29:24] RSVD
        uint32_t WDT_RST_SEL                 :1;      ///<BIT [30] WDT_RST_SEL
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD
    } b;
} ApbWarmResetControl1_t;

/// @brief 0x9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESERVED_1                  :4;      ///<BIT [3:0] Reserved
        uint32_t WARM_RESET_MBOOT_COUNT      :16;     ///<BIT [19:4] Warm_Reset_Mboot_Count
        uint32_t RESERVED_2                  :9;      ///<BIT [28:20] Reserved
        uint32_t WARM_RESET_CPU_ONLY_STATUS  :1;      ///<BIT [29] Warm_Reset_CPU_Only_Status
        uint32_t WARM_RESET_CPU_ONLY         :1;      ///<BIT [30] Warm_Reset_CPU_Only
        uint32_t WARM_RESET_PCIE_EXCLUDE     :1;      ///<BIT [31] Warm_Reset_PCIE_Exclude
    } b;
} ApbWarmResetControl2_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_19                   :20;     ///<BIT [19:0] reserved
        uint32_t IDS_RTC                     :2;      ///<BIT [21:20] IDS_RTC
        uint32_t IDS_WTC                     :2;      ///<BIT [23:22] IDS_WTC
        uint32_t SPI_SRAM_PWDN               :1;      ///<BIT [24] SPI_SRAM_PWDN
        uint32_t RSVD_25                     :1;      ///<BIT [25] reserved
        uint32_t SPI_SRAM_MTSEL              :2;      ///<BIT [27:26] SPI_SRAM_MTSEL
        uint32_t SPI_SRAM_RTC                :2;      ///<BIT [29:28] SPI_SRAM_RTC
        uint32_t SPI_SRAM_WTC                :2;      ///<BIT [31:30] SPI_SRAM_WTC
    } b;
} SramControl1_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MC_MTX_XM_QOS               :2;      ///<BIT [1:0] MC_MTX_XM_QOS
        uint32_t CPU0_XM_QOS                 :2;      ///<BIT [3:2] CPU0_XM_QOS
        uint32_t CPU1_XM_QOS                 :2;      ///<BIT [5:4] CPU1_XM_QOS
        uint32_t NVME_M0_XM_QOS              :2;      ///<BIT [7:6] NVME_M0_XM_QOS
        uint32_t NVME_M3_XM_QOS              :2;      ///<BIT [9:8] NVME_M3_XM_QOS
        uint32_t SEQ_XM_QOS                  :2;      ///<BIT [11:10] SEQ_XM_QOS
        uint32_t DMAC_XM_QOS                 :2;      ///<BIT [13:12] DMAC_XM_QOS
        uint32_t NVME_M2_XM_QOS              :2;      ///<BIT [15:14] NVME_M2_XM_QOS
        uint32_t RSVD_16_17                  :2;      ///<BIT [17:16] RSVD
        uint32_t BCM_XM_QOS                  :2;      ///<BIT [19:18] BCM_XM_QOS
        uint32_t ECU_HWLL_XM_QOS             :2;      ///<BIT [21:20] ECU_HWLL_XM_QOS
        uint32_t RSVD_22_25                  :4;      ///<BIT [25:22] RSVD
        uint32_t IPCC_DDR_XM_QOS             :2;      ///<BIT [27:26] IPCC_DDR_XM_QOS
        uint32_t TAA_DDR_XM_QOS              :2;      ///<BIT [29:28] TAA_DDR_XM_QOS
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVD
    } b;
} MainMatrixQos_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_GPIO_EN                 :14;     ///<BIT [13:0] PIN_GPIO_EN
        uint32_t RSVD_14                     :1;      ///<BIT [14] reserved
        uint32_t SPI_EN                      :1;      ///<BIT [15] SPI_EN
        uint32_t FUNC3_PMIC_EN               :1;      ///<BIT [16] FUNC3_PMIC_EN
        uint32_t FUNC4_PETM_EN               :1;      ///<BIT [17] FUNC4_PETM_EN
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] reserved
    } b;
} GpioSel_t;

/// @brief 0xF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TEST_MUX_MON_ELA_QUAL       :4;      ///<BIT [3:0] test_mux_mon_ela_qual
        uint32_t RSVD_4                      :1;      ///<BIT [4] reserved
        uint32_t IDS_MON_SEL                 :6;      ///<BIT [10:5] ids_mon_sel
        uint32_t MONITOR_BUS_SEL             :5;      ///<BIT [15:11] monitor_bus_sel
        uint32_t RSVD_16_26                  :11;     ///<BIT [26:16] reserved
        uint32_t CLK_GEN_MON_SEL             :5;      ///<BIT [31:27] clk_gen_mon_sel
    } b;
} TestCtrl_t;

/// @brief 0xF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_GPIO_OE                 :14;     ///<BIT [13:0] PIN_GPIO_OE
        uint32_t PIN_F_CLK_OE                :1;      ///<BIT [14] PIN_F_CLK_OE
        uint32_t PIN_CS0_N_OE                :1;      ///<BIT [15] PIN_CS0_N_OE
        uint32_t PIN_CS1_N_OE                :1;      ///<BIT [16] PIN_CS1_N_OE
        uint32_t PIN_F_D_OE                  :1;      ///<BIT [17] PIN_F_D_OE
        uint32_t PIN_F_Q_OE                  :1;      ///<BIT [18] PIN_F_Q_OE
        uint32_t RSVD_19_30                  :12;     ///<BIT [30:19] reserved
        uint32_t PIN_SMBSUS_OE               :1;      ///<BIT [31] PIN_SMBSUS_OE
    } b;
} TestpinOutputEnable_t;

/// @brief 0xFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_GPIO_OUTPUT             :14;     ///<BIT [13:0] PIN_GPIO_Output
        uint32_t PIN_F_CLK_OUTPUT            :1;      ///<BIT [14] PIN_F_CLK_Output
        uint32_t PIN_CS0_N_OUTPUT            :1;      ///<BIT [15] PIN_CS0_N_Output
        uint32_t PIN_CS1_N_OUTPUT            :1;      ///<BIT [16] PIN_CS1_N_Output
        uint32_t PIN_F_D_OUTPUT              :1;      ///<BIT [17] PIN_F_D_Output
        uint32_t PIN_F_Q_OUTPUT              :1;      ///<BIT [18] PIN_F_Q_Output
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] reserved 
    } b;
} TestpinOutput_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_GPIO_INPUT              :14;     ///<BIT [13:0] PIN_GPIO_Input
        uint32_t PIN_F_CLK_INPUT             :1;      ///<BIT [14] PIN_F_CLK_Input
        uint32_t PIN_CS0_N_INPUT             :1;      ///<BIT [15] PIN_CS0_N_Input
        uint32_t PIN_CS1_N_INPUT             :1;      ///<BIT [16] PIN_CS1_N_Input
        uint32_t PIN_F_D_INPUT               :1;      ///<BIT [17] PIN_F_D_Input
        uint32_t PIN_F_Q_INPUT               :1;      ///<BIT [18] PIN_F_Q_Input
        uint32_t PIN_JT0_DO_INPUT            :1;      ///<BIT [19] PIN_JT0_DO_Input
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] reserved
    } b;
} TestpinInput_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_BOOTSTRAP0_CS0_LATCHED_INPUT :1;      ///<BIT [0] PIN_BOOTSTRAP0_CS0_Latched_Input
        uint32_t PIN_BOOTSTRAP1_CS1_LATCHED_INPUT :1;      ///<BIT [1] PIN_BOOTSTRAP1_CS1_Latched_Input
        uint32_t PIN_BOOTSTRAP2_F_CLK_LATCHED_INPUT :1;      ///<BIT [2] PIN_BOOTSTRAP2_F_CLK_Latched_Input
        uint32_t PIN_BOOTSTRAP3_F_D_LATCHED_INPUT :1;      ///<BIT [3] PIN_BOOTSTRAP3_F_D_Latched_Input
        uint32_t PIN_BOOTSTAP4_F_Q_LATCHED_INPUT :1;      ///<BIT [4] PIN_BOOTSTAP4_F_Q_Latched_Input
        uint32_t PIN_GPIO0_LATCHED_INPUT     :1;      ///<BIT [5] PIN_GPIO0_Latched_Input
        uint32_t PIN_GPIO1_LATCHED_INPUT     :1;      ///<BIT [6] PIN_GPIO1_Latched_Input
        uint32_t PIN_GPIO2_LATCHED_INPUT     :1;      ///<BIT [7] PIN_GPIO2_Latched_Input
        uint32_t PIN_GPIO3_LATCHED_INPUT     :1;      ///<BIT [8] PIN_GPIO3_Latched_Input
        uint32_t PIN_GPIO4_LATCHED_INPUT     :1;      ///<BIT [9] PIN_GPIO4_Latched_Input
        uint32_t PIN_GPIO5_LATCHED_INPUT     :1;      ///<BIT [10] PIN_GPIO5_Latched_Input
        uint32_t PIN_GPIO6_LATCHED_INPUT     :1;      ///<BIT [11] PIN_GPIO6_Latched_Input
        uint32_t PIN_GPIO7_LATCHED_INPUT     :1;      ///<BIT [12] PIN_GPIO7_Latched_Input
        uint32_t PIN_GPIO8_LATCHED_INPUT     :1;      ///<BIT [13] PIN_GPIO8_Latched_Input
        uint32_t PIN_GPIO9_LATCHED_INPUT     :1;      ///<BIT [14] PIN_GPIO9_Latched_Input
        uint32_t PIN_GPIO10_LATCHED_INPUT    :1;      ///<BIT [15] PIN_GPIO10_Latched_Input
        uint32_t PIN_GPIO11_LATCHED_INPUT    :1;      ///<BIT [16] PIN_GPIO11_Latched_Input
        uint32_t PIN_BOOTSTRAP5_GPIO12_LATCHED_INPUT :1;      ///<BIT [17] PIN_BOOTSTRAP5_GPIO12_Latched_Input
        uint32_t PIN_BOOTSTRAP6_GPIO13_LATCHED_INPUT :1;      ///<BIT [18] PIN_BOOTSTRAP6_GPIO13_Latched_Input
        uint32_t PIN_BOOTSTRAP7_TX_LATCHED_INPUT :1;      ///<BIT [19] PIN_BOOTSTRAP7_TX_Latched_Input
        uint32_t PIN_BOOTSTRAP8_JT0_DO_LATCHED_INPUT :1;      ///<BIT [20] PIN_BOOTSTRAP8_JT0_DO_Latched_Input
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] reserved
    } b;
} TestpinLatchedInput_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UART_CTRL_FW_RX1            :1;      ///<BIT [0] UART_CTRL_FW_RX1
        uint32_t UART_CTRL_FW_TX1            :1;      ///<BIT [1] UART_CTRL_FW_TX1
        uint32_t RSVD_2                      :1;      ///<BIT [2] reserved
        uint32_t UART1_TX_OUT                :1;      ///<BIT [3] UART1_TX_OUT
        uint32_t UART1_RX_OUT                :1;      ///<BIT [4] UART1_RX_OUT
        uint32_t UART1_TX_OE                 :1;      ///<BIT [5] UART1_TX_OE
        uint32_t UART1_RX_OE                 :1;      ///<BIT [6] UART1_RX_OE
        uint32_t UART1_DIS                   :1;      ///<BIT [7] UART1_DIS
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] reserved
        uint32_t UART1_RX_FR_PAD             :1;      ///<BIT [16] UART1_RX_FR_PAD
        uint32_t UART1_TX_FR_PAD             :1;      ///<BIT [17] UART1_TX_FR_PAD
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] reserved
    } b;
} UartPinControl_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PSLVERR_MASK                :1;      ///<BIT [0] PSLVERR_MASK
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] reserved
        uint32_t C_REV                       :16;     ///<BIT [31:16] C_REV
    } b;
} DebugControl1_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TSEN_CH_SEL                 :3;      ///<BIT [2:0] TSEN_CH_SEL
        uint32_t TSEN_ADC_CH_SEL             :3;      ///<BIT [5:3] TSEN_ADC_CH_SEL
        uint32_t TSEN_ADC_MODE               :2;      ///<BIT [7:6] TSEN_ADC_MODE
        uint32_t TSEN_ADC_OSR                :2;      ///<BIT [9:8] TSEN_ADC_OSR
        uint32_t TSEN_ADC_CHOP_SEL           :2;      ///<BIT [11:10] TSEN_ADC_CHOP_SEL
        uint32_t TSEN_RESET                  :1;      ///<BIT [12] TSEN_RESET
        uint32_t TSEN_ATEST_SEL              :2;      ///<BIT [14:13] TSEN_ATEST_SEL
        uint32_t TSEN_RAW_SEL                :2;      ///<BIT [16:15] TSEN_RAW_SEL
        uint32_t TSEN_CAL                    :2;      ///<BIT [18:17] TSEN_CAL
        uint32_t TSEN_BG_TRIM                :4;      ///<BIT [22:19] TSEN_BG_TRIM
        uint32_t TSEN_CHOP_EN                :3;      ///<BIT [25:23] TSEN_CHOP_EN
        uint32_t TSEN_AVG_BYPASS             :1;      ///<BIT [26] TSEN_AVG_BYPASS
        uint32_t FUTURE_USE                  :2;      ///<BIT [28:27] Future_Use
        uint32_t TSEN_ADC_START              :1;      ///<BIT [29] TSEN_ADC_START
        uint32_t TSEN_ADC_EN                 :1;      ///<BIT [30] TSEN_ADC_EN
        uint32_t TSEN_BIAS                   :1;      ///<BIT [31] TSEN_BIAS
    } b;
} TemperatureSensorControl0_t;

/// @brief 0x184
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TSEN_2_HOT_INT_THR          :10;     ///<BIT [9:0] TSEN_2_HOT_INT_THR
        uint32_t RSVD_10_12                  :3;      ///<BIT [12:10] reserved
        uint32_t TSEN_2_CLD_INT_THR          :10;     ///<BIT [22:13] TSEN_2_CLD_INT_THR
        uint32_t RSVD_23_25                  :3;      ///<BIT [25:23] reserved
        uint32_t TSEN_SAMPL_DONE_PEND_CLR    :1;      ///<BIT [26] TSEN_SAMPL_DONE_PEND_CLR
        uint32_t TSEN_2_CLD_PEND_CLR         :1;      ///<BIT [27] TSEN_2_CLD_PEND_CLR
        uint32_t TSEN_2_HOT_PEND_CLR         :1;      ///<BIT [28] TSEN_2_HOT_PEND_CLR
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] reserved
    } b;
} TemperatureSensorControl1_t;

/// @brief 0x188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TSEN_DATA_PA_CAL            :10;     ///<BIT [9:0] TSEN_DATA_PA_CAL
        uint32_t RSVD_10_12                  :3;      ///<BIT [12:10] reserved
        uint32_t TSEN_DATA_RAW               :10;     ///<BIT [22:13] TSEN_DATA_RAW
        uint32_t RSVD_23_30                  :8;      ///<BIT [30:23] reserved
        uint32_t TSEN_RDY                    :1;      ///<BIT [31] TSEN_RDY
    } b;
} TemperatureSensorStatus0_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TSEN_DATA_RDY               :10;     ///<BIT [9:0] TSEN_DATA_RDY
        uint32_t RSVD_10_12                  :3;      ///<BIT [12:10] reserved
        uint32_t TSEN_2_HOT_PEND             :1;      ///<BIT [13] TSEN_2_HOT_PEND
        uint32_t TSEN_2_CLD_PEND             :1;      ///<BIT [14] TSEN_2_CLD_PEND
        uint32_t TSEN_SAMPL_DONE_PEND        :1;      ///<BIT [15] TSEN_SAMPL_DONE_PEND
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} TemperatureSensorStatus1_t;

/// @brief 0x190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VOLTAGE_MONITOR_SELECT      :4;      ///<BIT [3:0] Voltage_Monitor_Select
        uint32_t VOLTAGE_MONITOR_SELECT_ENABLE :1;      ///<BIT [4] Voltage_Monitor_Select_Enable
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved
    } b;
} TemperatureSensorVoltageMonitor_t;

/// @brief 0x248
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CM3_RAM_UNCORR_ECC_ERR_INT  :1;      ///<BIT [0] CM3_RAM_UNCORR_ECC_ERR_INT
        uint32_t CM3_RAM_CORR_ECC_ERR_INT    :1;      ///<BIT [1] CM3_RAM_CORR_ECC_ERR_INT
        uint32_t CM3_ROM_UNCORR_ECC_ERR_INT  :1;      ///<BIT [2] CM3_ROM_UNCORR_ECC_ERR_INT
        uint32_t CM3_ROM_CORR_ECC_ERR_INT    :1;      ///<BIT [3] CM3_ROM_CORR_ECC_ERR_INT
        uint32_t SPAD_MEM0_UNCORR_ECC_ERR_INT :1;      ///<BIT [4] SPAD_MEM0_UNCORR_ECC_ERR_INT
        uint32_t SPAD_MEM0_CORR_ECC_ERR_INT  :1;      ///<BIT [5] SPAD_MEM0_CORR_ECC_ERR_INT
        uint32_t SPAD_MEM1_UNCORR_ECC_ERR_INT :1;      ///<BIT [6] SPAD_MEM1_UNCORR_ECC_ERR_INT
        uint32_t SPAD_MEM1_CORR_ECC_ERR_INT  :1;      ///<BIT [7] SPAD_MEM1_CORR_ECC_ERR_INT
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD
        uint32_t CM3_RAM_SELF_TEST_FAILED_INT :1;      ///<BIT [16] CM3_RAM_SELF_TEST_FAILED_INT
        uint32_t CM3_ROM_SELF_TEST_FAILED_INT :1;      ///<BIT [17] CM3_ROM_SELF_TEST_FAILED_INT
        uint32_t SPAD_MEM_SELF_TEST_FAILED_INT :1;      ///<BIT [18] SPAD_MEM_SELF_TEST_FAILED_INT
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RSVD
    } b;
} EhsmMemoryErrorIntr_t;

/// @brief 0x24C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CM3_RAM_UNCORR_ECC_ERR_INT_MSK :1;      ///<BIT [0] CM3_RAM_UNCORR_ECC_ERR_INT_MSK
        uint32_t CM3_RAM_CORR_ECC_ERR_INT_MSK :1;      ///<BIT [1] CM3_RAM_CORR_ECC_ERR_INT_MSK
        uint32_t CM3_ROM_UNCORR_ECC_ERR_INT_MSK :1;      ///<BIT [2] CM3_ROM_UNCORR_ECC_ERR_INT_MSK
        uint32_t CM3_ROM_CORR_ECC_ERR_INT_MSK :1;      ///<BIT [3] CM3_ROM_CORR_ECC_ERR_INT_MSK
        uint32_t SPAD_MEM0_UNCORR_ECC_ERR_INT_MSK :1;      ///<BIT [4] SPAD_MEM0_UNCORR_ECC_ERR_INT_MSK
        uint32_t SPAD_MEM0_CORR_ECC_ERR_INT_MSK :1;      ///<BIT [5] SPAD_MEM0_CORR_ECC_ERR_INT_MSK
        uint32_t SPAD_MEM1_UNCORR_ECC_ERR_INT_MSK :1;      ///<BIT [6] SPAD_MEM1_UNCORR_ECC_ERR_INT_MSK
        uint32_t SPAD_MEM1_CORR_ECC_ERR_INT_MSK :1;      ///<BIT [7] SPAD_MEM1_CORR_ECC_ERR_INT_MSK
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD
        uint32_t CM3_RAM_SELF_TEST_FAILED_INT_MSK :1;      ///<BIT [16] CM3_RAM_SELF_TEST_FAILED_INT_MSK
        uint32_t CM3_ROM_SELF_TEST_FAILED_INT_MSK :1;      ///<BIT [17] CM3_ROM_SELF_TEST_FAILED_INT_MSK
        uint32_t SPAD_MEM_SELF_TEST_FAILED_INT_MSK :1;      ///<BIT [18] SPAD_MEM_SELF_TEST_FAILED_INT_MSK
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RSVD
    } b;
} EhsmMemoryErrorIntrMask_t;

/// @brief 0x250
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CM3_RAM_UNCORR_ECC_ERR_INT_PEND :1;      ///<BIT [0] CM3_RAM_UNCORR_ECC_ERR_INT_PEND
        uint32_t CM3_RAM_CORR_ECC_ERR_INT_PEND :1;      ///<BIT [1] CM3_RAM_CORR_ECC_ERR_INT_PEND
        uint32_t CM3_ROM_UNCORR_ECC_ERR_INT_PEND :1;      ///<BIT [2] CM3_ROM_UNCORR_ECC_ERR_INT_PEND
        uint32_t CM3_ROM_CORR_ECC_ERR_INT_PEND :1;      ///<BIT [3] CM3_ROM_CORR_ECC_ERR_INT_PEND
        uint32_t SPAD_MEM0_UNCORR_ECC_ERR_INT_PEND :1;      ///<BIT [4] SPAD_MEM0_UNCORR_ECC_ERR_INT_PEND
        uint32_t SPAD_MEM0_CORR_ECC_ERR_INT_PEND :1;      ///<BIT [5] SPAD_MEM0_CORR_ECC_ERR_INT_PEND
        uint32_t SPAD_MEM1_UNCORR_ECC_ERR_INT_PEND :1;      ///<BIT [6] SPAD_MEM1_UNCORR_ECC_ERR_INT_PEND
        uint32_t SPAD_MEM1_CORR_ECC_ERR_INT_PEND :1;      ///<BIT [7] SPAD_MEM1_CORR_ECC_ERR_INT_PEND
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD
        uint32_t CM3_RAM_SELF_TEST_FAILED_INT_PEND :1;      ///<BIT [16] CM3_RAM_SELF_TEST_FAILED_INT_PEND
        uint32_t CM3_ROM_SELF_TEST_FAILED_INT_PEND :1;      ///<BIT [17] CM3_ROM_SELF_TEST_FAILED_INT_PEND
        uint32_t SPAD_MEM_SELF_TEST_FAILED_INT_PEND :1;      ///<BIT [18] SPAD_MEM_SELF_TEST_FAILED_INT_PEND
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RSVD
    } b;
} EhsmMemoryErrorIntrPending_t;

/// @brief 0x260
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LCS_VALID                   :1;      ///<BIT [0] LCS_VALID
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RESERVED
    } b;
} ApbShadowStatus_t;

/// @brief 0x264
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LIFE_CYCLE_STATE            :4;      ///<BIT [3:0] life_cycle_state
        uint32_t PERMNT_DIS_UART             :1;      ///<BIT [4] permnt_dis_uart
        uint32_t PERMNT_DIS_SOC_JTAG         :1;      ///<BIT [5] permnt_dis_soc_jtag
        uint32_t PERMNT_DIS_BCM_JTAG         :1;      ///<BIT [6] permnt_dis_bcm_jtag
        uint32_t DIS_UART_STATE              :1;      ///<BIT [7] dis_uart_state
        uint32_t DIS_SOC_JTAG_STATE          :1;      ///<BIT [8] dis_soc_jtag_state
        uint32_t DIS_BCM_JTAG_STATE          :1;      ///<BIT [9] dis_bcm_jtag_state
        uint32_t REMAINING_UART_CONFIG       :4;      ///<BIT [13:10] remaining_uart_config
        uint32_t REMAINING_SOC_JTAG_CONFIG   :4;      ///<BIT [17:14] remaining_soc_jtag_config
        uint32_t REMAINING_BCM_JTAG_CONFIG   :4;      ///<BIT [21:18] remaining_bcm_jtag_config
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RESERVED
    } b;
} ApbDeviceLcsAndDebugPortAccessStatus_t;

/// @brief 0x268
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DISABLE_BOOT_STRAP0         :1;      ///<BIT [0] disable_boot_strap0
        uint32_t DISABLE_BOOT_STRAP1         :1;      ///<BIT [1] disable_boot_strap1
        uint32_t DISABLE_BOOT_STRAP2         :1;      ///<BIT [2] disable_boot_strap2
        uint32_t DISABLE_BOOT_STRAP3         :1;      ///<BIT [3] disable_boot_strap3
        uint32_t DISABLE_BOOT_STRAP4         :1;      ///<BIT [4] disable_boot_strap4
        uint32_t DISABLE_BOOT_STRAP5         :1;      ///<BIT [5] disable_boot_strap5
        uint32_t DISABLE_BOOT_STRAP6         :1;      ///<BIT [6] disable_boot_strap6
        uint32_t SECURE_BOOT                 :1;      ///<BIT [7] secure_boot
        uint32_t ENCRYPTED_BOOT              :1;      ///<BIT [8] encrypted_boot
        uint32_t MEASURED_BOOT               :1;      ///<BIT [9] measured_boot
        uint32_t SECURE_BOOT_LOCK            :1;      ///<BIT [10] secure_boot_lock
        uint32_t ENCRYPTED_BOOT_LOCK         :1;      ///<BIT [11] encrypted_boot_lock
        uint32_t MEASURED_BOOT_LOCK          :1;      ///<BIT [12] measured_boot_lock
        uint32_t DSA_SCHEME_ID               :3;      ///<BIT [15:13] dsa_scheme_id
        uint32_t AES_SCHEME_ID               :4;      ///<BIT [19:16] aes_scheme_id
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] RESERVED
    } b;
} ApbBootromCfgStatus_t;

/// @brief 0x26C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECP_SUPPORT                 :1;      ///<BIT [0] ecp_support
        uint32_t FIPS_MODE                   :1;      ///<BIT [1] fips_mode
        uint32_t L0_FW_AES_KEY_READ_DIS      :1;      ///<BIT [2] L0_fw_aes_key_read_dis
        uint32_t UDS_READ_DISABLE            :1;      ///<BIT [3] uds_read_disable
        uint32_t RKEK_READ_DISABLE           :1;      ///<BIT [4] rkek_read_disable
        uint32_t RKEK_LOCK                   :1;      ///<BIT [5] rkek_lock
        uint32_t UUID_LOCK                   :1;      ///<BIT [6] uuid_lock
        uint32_t DISABLE_BCM_CRYPTO          :1;      ///<BIT [7] disable_bcm_crypto
        uint32_t DISABLE_BCM_SELF_TEST       :1;      ///<BIT [8] disable_bcm_self_test
        uint32_t DISABLE_SOC_CRYPTO          :1;      ///<BIT [9] disable_soc_crypto
        uint32_t AUTH_CMD_MODE               :1;      ///<BIT [10] auth_cmd_mode
        uint32_t KAK0_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [11] kak0_binding_digest_provisioned
        uint32_t KAK1_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [12] kak1_binding_digest_provisioned
        uint32_t KAK2_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [13] kak2_binding_digest_provisioned
        uint32_t KAK3_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [14] kak3_binding_digest_provisioned
        uint32_t L0_FW_AES_KEY0_PROVISIONED  :1;      ///<BIT [15] L0_fw_aes_key0_provisioned
        uint32_t L0_FW_AES_KEY1_PROVISIONED  :1;      ///<BIT [16] L0_fw_aes_key1_provisioned
        uint32_t L0_FW_AES_KEY2_PROVISIONED  :1;      ///<BIT [17] L0_fw_aes_key2_provisioned
        uint32_t L0_FW_AES_KEY3_PROVISIONED  :1;      ///<BIT [18] L0_fw_aes_key3_provisioned
        uint32_t UDS_PROVISIONED             :1;      ///<BIT [19] uds_provisioned
        uint32_t RKEK_PROVISIONED            :1;      ///<BIT [20] rkek_provisioned
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RESERVED
    } b;
} ApbRootOfTrustSetupStatus_t;

/// @brief 0x270
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t KEY_MANIFEST_VERSION_CONTROL :16;     ///<BIT [15:0] key_manifest_version_control
        uint32_t KEY_REVOCATION_CONTROL      :3;      ///<BIT [18:16] key_revocation_control
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RESERVED
    } b;
} ApbKeyRevokeStatus_t;

/// @brief 0x274
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LOADER_FW_SECURITY_VERSION  :4;      ///<BIT [3:0] loader_fw_security_version
        uint32_t MAIN_FW_SECURITY_VERSION    :5;      ///<BIT [8:4] main_fw_security_version
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RESERVED
    } b;
} ApbFirmwareSecurityVersion_t;

/// @brief 0x278
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEASURED_UNENFORCED         :1;      ///<BIT [0] measured_unenforced
        uint32_t RS_MVB1                     :1;      ///<BIT [1] rs_mvb1
        uint32_t RS_MVB2                     :1;      ///<BIT [2] rs_mvb2
        uint32_t RS_MVB3                     :1;      ///<BIT [3] rs_mvb3
        uint32_t RS_MVB4                     :1;      ///<BIT [4] rs_mvb4
        uint32_t RS_MVB5                     :1;      ///<BIT [5] rs_mvb5
        uint32_t RS_MVB6                     :1;      ///<BIT [6] rs_mvb6
        uint32_t RS_MVB7                     :1;      ///<BIT [7] rs_mvb7
        uint32_t RS_MVB8                     :1;      ///<BIT [8] rs_mvb8
        uint32_t RS_MVB9                     :1;      ///<BIT [9] rs_mvb9
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RESERVED
    } b;
} ApbAdditionalOtpStatusRegister_t;

/// @brief 0x290
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] TS1N_SLP
        uint32_t RSVD_1                      :1;      ///<BIT [1] TS1N_DSLP
        uint32_t RSVD_2                      :1;      ///<BIT [2] TS1N_SD
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t TS1N_RTSEL                  :2;      ///<BIT [5:4] TS1N_RTSEL
        uint32_t TS1N_WTSEL                  :2;      ///<BIT [7:6] TS1N_WTSEL
        uint32_t RSVD_8                      :1;      ///<BIT [8] TS5N_SLP
        uint32_t RSVD_9                      :1;      ///<BIT [9] TS5N_DSLP
        uint32_t RSVD_10                     :1;      ///<BIT [10] TS5N_SD
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t TS5N_RTSEL                  :2;      ///<BIT [13:12] TS5N_RTSEL
        uint32_t TS5N_WTSEL                  :2;      ///<BIT [15:14] TS5N_WTSEL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved.
    } b;
} CoresightSramTimingControl_t;

/// @brief 0x2A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ELA_INT_SEL                 :4;      ///<BIT [3:0] ELA_INT_SEL
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVD
        uint32_t ELA_INT_TO_SPI125           :4;      ///<BIT [11:8] ELA_INT_TO_SPI125
        uint32_t ELA_INT_TO_SPI126           :4;      ///<BIT [15:12] ELA_INT_TO_SPI126
        uint32_t ELA_SIGCLKEN60              :7;      ///<BIT [22:16] ELA_SIGCLKEN[6:0]
        uint32_t RSVD_23_25                  :3;      ///<BIT [25:23] RSVD
        uint32_t ELA_SIGCLKEN10              :1;      ///<BIT [26] ELA_SIGCLKEN[10]
        uint32_t RSVD                        :5;      ///<BIT [31:27] RSVD
    } b;
} ElaControlRegister_t;

/// @brief 0x2A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ELA_INT_STAT30              :4;      ///<BIT [3:0] ELA_INT_STAT[3:0]
        uint32_t RSVD                        :28;     ///<BIT [31:4] RSVD
    } b;
} ElaOutputIntrStatus_t;

typedef struct
{
    uint8_t rsvd10115000[16];                                               // 0x0 :  / 
    DebugAccessPortDisableReg_t debugAccessPortDisableReg;                  // 0x10 : DapFrcDisReg / Debug Access Port Disable Reg
    uint8_t rsvd14[100];                                                    // 0x14 : rsvd_14 / rsvd_14
    MemoryRepair_t memoryRepair;                                            // 0x78 : MEM_REPAIR / Memory Repair
    uint8_t rsvd7c[4];                                                      // 0x7C : rsvd_7c / rsvd_7c
    PadCfg_t padCfg;                                                        // 0x80 : Pad_Configuration / Pad Configuration
    TestpinPullupAndPulldownEnable_t testpinPullupAndPulldownEnable;        // 0x84 : Testpin_PU_PD_Enable / Testpin Pull-up and Pull-down Enable
    MiscellaneousPinPullupAndPulldownEnable_t miscellaneousPinPullupAndPulldownEnable;// 0x88 : Misc_Pin_PU_PD_Enable / Miscellaneous Pin Pull-up and Pull-down Enable
    uint8_t rsvd8c[4];                                                      // 0x8C : rsvd_8c / rsvd_8c
    ResetControl_t resetControl;                                            // 0x90 : Reset_Control / Reset Control
    ResetControl2_t resetControl2;                                          // 0x94 : Reset_Control_2 / Reset Control 2
    ApbWarmResetControl1_t apbWarmResetControl1;                            // 0x98 : WARM_RESET_REG / Warm Reset Control
    ApbWarmResetControl2_t apbWarmResetControl2;                            // 0x9C : Warm_Reset_Control_Reg / Warm_Reset_Control_Reg
    SramControl1_t sramControl1;                                            // 0xA0 : SRAM_Control_1 / SRAM Control 1
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    MainMatrixQos_t mainMatrixQos;                                          // 0xB0 : MAIN_MTX_QOS / Main Matrix QOS
    uint8_t rsvdB4[60];                                                     // 0xB4 : rsvd_b4 / rsvd_b4
    GpioSel_t gpioSel;                                                      // 0xF0 : GPIO_SEL / GPIO_SEL
    TestCtrl_t testCtrl;                                                    // 0xF4 : TEST_CTRL / TEST_CTRL
    TestpinOutputEnable_t testpinOutputEnable;                              // 0xF8 : Testpin_Output_Enable / Testpin_Output_Enable
    TestpinOutput_t testpinOutput;                                          // 0xFC : Testpin_Output / Testpin_Output
    TestpinInput_t testpinInput;                                            // 0x100 : Testpin_Input / Testpin_Input
    TestpinLatchedInput_t testpinLatchedInput;                              // 0x104 : Testpin_Latched_Input / Testpin_Latched_Input
    uint8_t rsvd108[16];                                                    // 0x108 : rsvd_108 / rsvd_108
    UartPinControl_t uartPinControl;                                        // 0x118 : UART_Pin_Control / UART Pin Control
    uint8_t rsvd11c[4];                                                     // 0x11C : rsvd_11c / rsvd_11c
    DebugControl1_t debugControl1;                                          // 0x120 : Debug_Control_1 / Debug Control 1
    uint8_t rsvd124[92];                                                    // 0x124 : rsvd_124 / rsvd_124
    TemperatureSensorControl0_t temperatureSensorControl0;                  // 0x180 : Temperature_Sensor_Control_0 / Temperature Sensor Control 0
    TemperatureSensorControl1_t temperatureSensorControl1;                  // 0x184 : Temperature_Sensor_Control_1 / Temperature Sensor Control 1
    TemperatureSensorStatus0_t temperatureSensorStatus0;                    // 0x188 : Temperature_Sensor_Status_0 / Temperature Sensor Status 0
    TemperatureSensorStatus1_t temperatureSensorStatus1;                    // 0x18C : Temperature_Sensor_Status_1 / Temperature Sensor Status 1
    TemperatureSensorVoltageMonitor_t temperatureSensorVoltageMonitor;      // 0x190 : Temperature_Sensor_Voltage_Monitor / Temperature Sensor Voltage Monitor
    uint8_t rsvd194[172];                                                   // 0x194 : rsvd_194 / rsvd_194
    EhsmMemoryEccErrorCount0_t ehsmMemoryEccErrorCount0[2];                 // 0x240 : EHSM_MEM_ECC_ERR_CNT_0 / eHSM Memory ECC Error Count 0
    EhsmMemoryErrorIntr_t ehsmMemoryErrorIntr;                              // 0x248 : EHSM_MEM_ERR_INT / eHSM Memory Error Interrupt
    EhsmMemoryErrorIntrMask_t ehsmMemoryErrorIntrMask;                      // 0x24C : EHSM_MEM_ERR_INT_MSK / eHSM Memory Error Interrupt Mask
    EhsmMemoryErrorIntrPending_t ehsmMemoryErrorIntrPending;                // 0x250 : EHSM_MEM_ERR_INT_PEND / eHSM Memory Error Interrupt Pending
    uint8_t rsvd254[12];                                                    // 0x254 : rsvd_254 / rsvd_254
    ApbShadowStatus_t apbShadowStatus;                                      // 0x260 : SHADOW_REG_STATUS / SHADOW_REG_STATUS
    ApbDeviceLcsAndDebugPortAccessStatus_t apbDeviceLcsAndDebugPortAccessStatus;// 0x264 : LCS_DEBUG_PORT_STATUS / Device LCS and Debug Port Access Status
    ApbBootromCfgStatus_t apbBootromCfgStatus;                              // 0x268 : BOOTROM_CONFIG_STATUS / BootROM Configuration Status
    ApbRootOfTrustSetupStatus_t apbRootOfTrustSetupStatus;                  // 0x26C : ROOT_OF_TRUST_STATUS / Root of Trust Setup Status
    ApbKeyRevokeStatus_t apbKeyRevokeStatus;                                // 0x270 : KEY_REVOC_STATUS / Key Revoke Status
    ApbFirmwareSecurityVersion_t apbFirmwareSecurityVersion;                // 0x274 : FW_SECURITY_VERSION / Firmware Security Version
    ApbAdditionalOtpStatusRegister_t apbAdditionalOtpStatusRegister;        // 0x278 : ADDITIONAL_OTP_STATUS / Additional OTP Status Register
    uint8_t rsvd27c[20];                                                    // 0x27C : rsvd_27c / rsvd_27c
    CoresightSramTimingControl_t coresightSramTimingControl;                // 0x290 : CS_SRAM_CTRL / CoreSight SRAM Timing control
    uint8_t rsvd294[16];                                                    // 0x294 : rsvd_294 / rsvd_294
    ElaControlRegister_t elaControlRegister;                                // 0x2A4 : ELA_CONTROL_REG / Ela Control Register
    ElaOutputIntrStatus_t elaOutputIntrStatus;                              // 0x2A8 : ELA_INT_STAT / ELA Output Interrupt Status
} Apb_t;

COMPILE_ASSERT(offsetof(Apb_t,debugAccessPortDisableReg)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,memoryRepair)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,padCfg)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testpinPullupAndPulldownEnable)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,miscellaneousPinPullupAndPulldownEnable)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,resetControl)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,resetControl2)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbWarmResetControl1)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbWarmResetControl2)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,sramControl1)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,mainMatrixQos)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,gpioSel)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testCtrl)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testpinOutputEnable)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testpinOutput)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testpinInput)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,testpinLatchedInput)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,uartPinControl)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,debugControl1)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,temperatureSensorControl0)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,temperatureSensorControl1)==0x184,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,temperatureSensorStatus0)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,temperatureSensorStatus1)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,temperatureSensorVoltageMonitor)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,ehsmMemoryErrorIntr)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,ehsmMemoryErrorIntrMask)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,ehsmMemoryErrorIntrPending)==0x250,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbShadowStatus)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbDeviceLcsAndDebugPortAccessStatus)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbBootromCfgStatus)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbRootOfTrustSetupStatus)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbKeyRevokeStatus)==0x270,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbFirmwareSecurityVersion)==0x274,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,apbAdditionalOtpStatusRegister)==0x278,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,coresightSramTimingControl)==0x290,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,elaControlRegister)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Apb_t,elaOutputIntrStatus)==0x2A8,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Apb_t rApb; ///< 0x10115000
