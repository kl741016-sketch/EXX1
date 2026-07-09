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
//! @brief ddr_controller_registers Registers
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
        uint32_t ECC_SINGLE_ERROR_ADDR_WDATARAM0 :7;      ///<BIT [6:0] ecc_single_error_addr_wdataram0
        uint32_t RESERVED4                   :1;      ///<BIT [7] Reserved4
        uint32_t ECC_DOUBLE_ERROR_ADDR_WDATARAM0 :7;      ///<BIT [14:8] ecc_double_error_addr_wdataram0
        uint32_t RESERVED3                   :1;      ///<BIT [15] Reserved3
        uint32_t ECC_SINGLE_ERROR_ADDR_RRBRAM0 :7;      ///<BIT [22:16] ecc_single_error_addr_rrbram0
        uint32_t RESERVED2                   :1;      ///<BIT [23] Reserved2
        uint32_t ECC_DOUBLE_ERROR_ADDR_RRBRAM0 :7;      ///<BIT [30:24] ecc_double_error_addr_rrbram0
        uint32_t RESERVED1                   :1;      ///<BIT [31] Reserved1
    } b;
} SramEccErrAddr0Register_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UMCTL2_RESET                :1;      ///<BIT [0] UMCTL2_reset
        uint32_t DFIPHY_RESET                :1;      ///<BIT [1] DFIPHY_reset
        uint32_t DTE_RESET                   :1;      ///<BIT [2] DTE_reset
        uint32_t RESETN_PAD_RESET            :1;      ///<BIT [3] Resetn_pad_reset
        uint32_t CKE_PAD_RESET               :1;      ///<BIT [4] cke_pad_reset
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] Reserved
        uint32_t DDR_PHY_BIST_MODE           :1;      ///<BIT [16] DDR_PHY_BIST_MODE
        uint32_t RSVD_17                     :1;      ///<BIT [17] Reserved
        uint32_t SRAM_ECC_1BIT_INTR_EN       :1;      ///<BIT [18] SRAM_ECC_1bit_intr_en
        uint32_t SRAM_ECC_2BIT_INTR_EN       :1;      ///<BIT [19] SRAM_ECC_2bit_intr_en
        uint32_t ECC_CORR_ERR_INT_FAULT_EN   :1;      ///<BIT [20] ECC_CORR_ERR_INT_FAULT_EN
        uint32_t ECC_UNCORR_ERR_INT_FAULT_EN :1;      ///<BIT [21] ECC_UNCORR_ERR_INT_FAULT_EN
        uint32_t DERATE_TEMP_LIMIT_INT_FAULT_EN :1;      ///<BIT [22] DERATE_TEMP_LIMIT_INT_FAULT_EN
        uint32_t DFI_DATA_BYTE_DISABLE       :9;      ///<BIT [31:23] DFI_DATA_BYTE_DISABLE
    } b;
} AxiDctrlControlReset_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TEST_MUX_SEL                :6;      ///<BIT [5:0] test_mux_sel
        uint32_t AWADDR_SEL                  :2;      ///<BIT [7:6] awaddr_sel
        uint32_t ARADDR_SEL                  :2;      ///<BIT [9:8] araddr_sel
        uint32_t AXI_PORT_SEL                :3;      ///<BIT [12:10] AXI_port_sel
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} TestPinMuxSelect_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLUE_QUEUE_MASK_0           :1;      ///<BIT [0] Blue_Queue_Mask_0
        uint32_t RED_QUEUE_MASK_0            :1;      ///<BIT [1] Red_Queue_Mask_0
        uint32_t BLUE_QUEUE_MASK_1           :1;      ///<BIT [2] Blue_Queue_Mask_1
        uint32_t RED_QUEUE_MASK_1            :1;      ///<BIT [3] Red_Queue_Mask_1
        uint32_t BLUE_QUEUE_MASK_2           :1;      ///<BIT [4] Blue_Queue_Mask_2
        uint32_t RED_QUEUE_MASK_2            :1;      ///<BIT [5] Red_Queue_Mask_2
        uint32_t BLUE_QUEUE_MASK_3           :1;      ///<BIT [6] Blue_Queue_Mask_3
        uint32_t RED_QUEUE_MASK_3            :1;      ///<BIT [7] Red_Queue_Mask_3
        uint32_t BLUE_QUEUE_MASK_4           :1;      ///<BIT [8] Blue_Queue_Mask_4
        uint32_t RED_QUEUE_MASK_4            :1;      ///<BIT [9] Red_Queue_Mask_4
        uint32_t BLUE_QUEUE_MASK_5           :1;      ///<BIT [10] Blue_Queue_Mask_5
        uint32_t RED_QUEUE_MASK_5            :1;      ///<BIT [11] Red_Queue_Mask_5
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t WRITE_REQUEST_MASK_0        :1;      ///<BIT [16] Write_Request_Mask_0
        uint32_t WRITE_REQUEST_MASK_1        :1;      ///<BIT [17] Write_Request_Mask_1
        uint32_t WRITE_REQUEST_MASK_2        :1;      ///<BIT [18] Write_Request_Mask_2
        uint32_t WRITE_REQUEST_MASK_3        :1;      ///<BIT [19] Write_Request_Mask_3
        uint32_t WRITE_REQUEST_MASK_4        :1;      ///<BIT [20] Write_Request_Mask_4
        uint32_t WRITE_REQUEST_MASK_5        :1;      ///<BIT [21] Write_Request_Mask_5
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} UmctlAxiWriteReadMask_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARQOS_0_3_0                 :4;      ///<BIT [3:0] arqos_0_3_0
        uint32_t AWQOS_0_3_0                 :4;      ///<BIT [7:4] awqos_0_3_0
        uint32_t ARQOS_1_3_0                 :4;      ///<BIT [11:8] arqos_1_3_0
        uint32_t AWQOS_1_3_0                 :4;      ///<BIT [15:12] awqos_1_3_0
        uint32_t ARQOS_2_3_0                 :4;      ///<BIT [19:16] arqos_2_3_0
        uint32_t AWQOS_2_3_0                 :4;      ///<BIT [23:20] awqos_2_3_0
        uint32_t ARQOS_3_3_0                 :4;      ///<BIT [27:24] arqos_3_3_0
        uint32_t AWQOS_3_3_0                 :4;      ///<BIT [31:28] awqos_3_3_0
    } b;
} UmctlAxiQosControl0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARQOS_4_3_0                 :4;      ///<BIT [3:0] arqos_4_3_0
        uint32_t AWQOS_4_3_0                 :4;      ///<BIT [7:4] awqos_4_3_0
        uint32_t ARQOS_5_3_0                 :4;      ///<BIT [11:8] arqos_5_3_0
        uint32_t AWQOS_5_3_0                 :4;      ///<BIT [15:12] awqos_5_3_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} UmctlAxiQosControl1_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARURGENT_0                  :1;      ///<BIT [0] arurgent_0
        uint32_t AWURGENT_0                  :1;      ///<BIT [1] awurgent_0
        uint32_t ARURGENT_1                  :1;      ///<BIT [2] arurgent_1
        uint32_t AWURGENT_1                  :1;      ///<BIT [3] awurgent_1
        uint32_t ARURGENT_2                  :1;      ///<BIT [4] arurgent_2
        uint32_t AWURGENT_2                  :1;      ///<BIT [5] awurgent_2
        uint32_t ARURGENT_3                  :1;      ///<BIT [6] arurgent_3
        uint32_t AWURGENT_3                  :1;      ///<BIT [7] awurgent_3
        uint32_t ARURGENT_4                  :1;      ///<BIT [8] arurgent_4
        uint32_t AWURGENT_4                  :1;      ///<BIT [9] awurgent_4
        uint32_t ARURGENT_5                  :1;      ///<BIT [10] arurgent_5
        uint32_t AWURGENT_5                  :1;      ///<BIT [11] awurgent_5
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ARPOISON_0                  :1;      ///<BIT [16] arpoison_0
        uint32_t AWPOISON_0                  :1;      ///<BIT [17] awpoison_0
        uint32_t ARPOISON_1                  :1;      ///<BIT [18] arpoison_1
        uint32_t AWPOISON_1                  :1;      ///<BIT [19] awpoison_1
        uint32_t ARPOISON_2                  :1;      ///<BIT [20] arpoison_2
        uint32_t AWPOISON_2                  :1;      ///<BIT [21] awpoison_2
        uint32_t ARPOISON_3                  :1;      ///<BIT [22] arpoison_3
        uint32_t AWPOISON_3                  :1;      ///<BIT [23] awpoison_3
        uint32_t ARPOISON_4                  :1;      ///<BIT [24] arpoison_4
        uint32_t AWPOISON_4                  :1;      ///<BIT [25] awpoison_4
        uint32_t ARPOISON_5                  :1;      ///<BIT [26] arpoison_5
        uint32_t AWPOISON_5                  :1;      ///<BIT [27] awpoison_5
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} UmctlAxiPoisionUrgentControl_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARAUTOPRE_0                 :1;      ///<BIT [0] arautopre_0
        uint32_t AWAUTOPRE_0                 :1;      ///<BIT [1] awautopre_0
        uint32_t ARAUTOPRE_1                 :1;      ///<BIT [2] arautopre_1
        uint32_t AWAUTOPRE_1                 :1;      ///<BIT [3] awautopre_1
        uint32_t ARAUTOPRE_2                 :1;      ///<BIT [4] arautopre_2
        uint32_t AWAUTOPRE_2                 :1;      ///<BIT [5] awautopre_2
        uint32_t ARAUTOPRE_3                 :1;      ///<BIT [6] arautopre_3
        uint32_t AWAUTOPRE_3                 :1;      ///<BIT [7] awautopre_3
        uint32_t ARAUTOPRE_4                 :1;      ///<BIT [8] arautopre_4
        uint32_t AWAUTOPRE_4                 :1;      ///<BIT [9] awautopre_4
        uint32_t ARAUTOPRE_5                 :1;      ///<BIT [10] arautopre_5
        uint32_t AWAUTOPRE_5                 :1;      ///<BIT [11] awautopre_5
        uint32_t RESERVED                    :20;     ///<BIT [31:12] Reserved
    } b;
} UmctlAxiAutopreControl_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LPR_CREDIT_CNT_6_0          :7;      ///<BIT [6:0] lpr_credit_cnt_6_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t HPR_CREDIT_CNT_6_0          :7;      ///<BIT [14:8] hpr_credit_cnt_6_0
        uint32_t RSVD_15                     :1;      ///<BIT [15] RESERVED
        uint32_t WR_CREDIT_CNT_6_0           :7;      ///<BIT [22:16] wr_credit_cnt_6_0
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] Reserved
    } b;
} UmctlWritePriorityCreditCounter_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRITE_DATA_RAM_RCT_1_0      :2;      ///<BIT [1:0] Write_Data_RAM_RCT_1_0
        uint32_t WRITE_DATA_RAM_WCT_1_0      :2;      ///<BIT [3:2] Write_Data_RAM_WCT_1_0
        uint32_t WRITE_DATA_RAM_KP_2_0       :3;      ///<BIT [6:4] Write_Data_RAM_KP_2_0
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] Reserved
        uint32_t RRB_0_RAM_RCT_1_0           :2;      ///<BIT [17:16] RRB_0_RAM_RCT_1_0
        uint32_t RRB_0_RAM_WCT_1_0           :2;      ///<BIT [19:18] RRB_0_RAM_WCT_1_0
        uint32_t RRB_0_RAM_KP_2_0            :3;      ///<BIT [22:20] RRB_0_RAM_KP_2_0
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t RRB_1_RAM_RCT_1_0           :2;      ///<BIT [25:24] RRB_1_RAM_RCT_1_0
        uint32_t RRB_1_RAM_WCT_1_0           :2;      ///<BIT [27:26] RRB_1_RAM_WCT_1_0
        uint32_t RRB_1_RAM_KP_2_0            :3;      ///<BIT [30:28] RRB_1_RAM_KP_2_0
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} RrbRamWriteDataRamControlTiming_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RRB_2_RAM_RCT_1_0           :2;      ///<BIT [1:0] RRB_2_RAM_RCT_1_0
        uint32_t RRB_2_RAM_WCT_1_0           :2;      ///<BIT [3:2] RRB_2_RAM_WCT_1_0
        uint32_t RRB_2_RAM_KP_2_0            :3;      ///<BIT [6:4] RRB_2_RAM_KP_2_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t RRB_3_RAM_RCT_1_0           :2;      ///<BIT [9:8] RRB_3_RAM_RCT_1_0
        uint32_t RRB_3_RAM_WCT_1_0           :2;      ///<BIT [11:10] RRB_3_RAM_WCT_1_0
        uint32_t RRB_3_RAM_KP_2_0            :3;      ///<BIT [14:12] RRB_3_RAM_KP_2_0
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t RRB_4_RAM_RCT_1_0           :2;      ///<BIT [17:16] RRB_4_RAM_RCT_1_0
        uint32_t RRB_4_RAM_WCT_1_0           :2;      ///<BIT [19:18] RRB_4_RAM_WCT_1_0
        uint32_t RRB_4_RAM_KP_2_0            :3;      ///<BIT [22:20] RRB_4_RAM_KP_2_0
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t RRB_5_RAM_RCT_1_0           :2;      ///<BIT [25:24] RRB_5_RAM_RCT_1_0
        uint32_t RRB_5_RAM_WCT_1_0           :2;      ///<BIT [27:26] RRB_5_RAM_WCT_1_0
        uint32_t RRB_5_RAM_KP_2_0            :3;      ///<BIT [30:28] RRB_5_RAM_KP_2_0
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Rrb5RamRrb2RamControlTiming_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AW_PROT_0                   :3;      ///<BIT [2:0] aw_prot_0
        uint32_t AW_LOCK_0                   :1;      ///<BIT [3] aw_lock_0
        uint32_t AR_PROT_0                   :3;      ///<BIT [6:4] ar_prot_0
        uint32_t AR_LOCK_0                   :1;      ///<BIT [7] ar_lock_0
        uint32_t AW_PROT_1                   :3;      ///<BIT [10:8] aw_prot_1
        uint32_t AW_LOCK_1                   :1;      ///<BIT [11] aw_lock_1
        uint32_t AR_PROT_1                   :3;      ///<BIT [14:12] ar_prot_1
        uint32_t AR_LOCK_1                   :1;      ///<BIT [15] ar_lock_1
        uint32_t AW_PROT_2                   :3;      ///<BIT [18:16] aw_prot_2
        uint32_t AW_LOCK_2                   :1;      ///<BIT [19] aw_lock_2
        uint32_t AR_PROT_2                   :3;      ///<BIT [22:20] ar_prot_2
        uint32_t AR_LOCK_2                   :1;      ///<BIT [23] ar_lock_2
        uint32_t AW_PROT_3                   :3;      ///<BIT [26:24] aw_prot_3
        uint32_t AW_LOCK_3                   :1;      ///<BIT [27] aw_lock_3
        uint32_t AR_PROT_3                   :3;      ///<BIT [30:28] ar_prot_3
        uint32_t AR_LOCK_3                   :1;      ///<BIT [31] ar_lock_3
    } b;
} AxiPort0Port1SecurityControlRegister_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AW_PROT_4                   :3;      ///<BIT [2:0] aw_prot_4
        uint32_t AW_LOCK_4                   :1;      ///<BIT [3] aw_lock_4
        uint32_t AR_PROT_4                   :3;      ///<BIT [6:4] ar_prot_4
        uint32_t AR_LOCK_4                   :1;      ///<BIT [7] ar_lock_4
        uint32_t AW_PROT_5                   :3;      ///<BIT [10:8] aw_prot_5
        uint32_t AW_LOCK_5                   :1;      ///<BIT [11] aw_lock_5
        uint32_t AR_PROT_5                   :3;      ///<BIT [14:12] ar_prot_5
        uint32_t AR_LOCK_5                   :1;      ///<BIT [15] ar_lock_5
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} AxiPort4Port5SecurityControlRegister_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRAM_DSLP_PORT_CONTROL      :1;      ///<BIT [0] SRAM_DSLP_PORT_CONTROL
        uint32_t SRAM_SLP_PORT_CONTROL       :1;      ///<BIT [1] SRAM_SLP_PORT_CONTROL
        uint32_t SRAM_SD_PORT_CONTROL        :1;      ///<BIT [2] SRAM_SD_PORT_CONTROL
        uint32_t RESERVED                    :29;     ///<BIT [31:3] Reserved
    } b;
} DdrTopSramPowerControl_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_SINGLE_ERROR_WDATARAM0  :1;      ///<BIT [0] ecc_single_error_wdataram0
        uint32_t ECC_DOUBLE_ERROR_WDATARAM0  :1;      ///<BIT [1] ecc_double_error_wdataram0
        uint32_t ECC_SINGLE_ERROR_RRBRAM0    :1;      ///<BIT [2] ecc_single_error_rrbram0
        uint32_t ECC_DOUBLE_ERROR_RRBRAM0    :1;      ///<BIT [3] ecc_double_error_rrbram0
        uint32_t ECC_SINGLE_ERROR_RRBRAM1    :1;      ///<BIT [4] ecc_single_error_rrbram1
        uint32_t ECC_DOUBLE_ERROR_RRBRAM1    :1;      ///<BIT [5] ecc_double_error_rrbram1
        uint32_t ECC_SINGLE_ERROR_RRBRAM2    :1;      ///<BIT [6] ecc_single_error_rrbram2
        uint32_t ECC_DOUBLE_ERROR_RRBRAM2    :1;      ///<BIT [7] ecc_double_error_rrbram2
        uint32_t ECC_SINGLE_ERROR_RRBRAM3    :1;      ///<BIT [8] ecc_single_error_rrbram3
        uint32_t ECC_DOUBLE_ERROR_RRBRAM3    :1;      ///<BIT [9] ecc_double_error_rrbram3
        uint32_t ECC_SINGLE_ERROR_RRBRAM4    :1;      ///<BIT [10] ecc_single_error_rrbram4
        uint32_t ECC_DOUBLE_ERROR_RRBRAM4    :1;      ///<BIT [11] ecc_double_error_rrbram4
        uint32_t ECC_SINGLE_ERROR_RRBRAM5    :1;      ///<BIT [12] ecc_single_error_rrbram5
        uint32_t ECC_DOUBLE_ERROR_RRBRAM5    :1;      ///<BIT [13] ecc_double_error_rrbram5
        uint32_t RESERVED                    :18;     ///<BIT [31:14] Reserved
    } b;
} SramEccErrorRegister_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_SINGLE_ERROR_MASK_WDATARAM0 :1;      ///<BIT [0] ecc_single_error_mask_wdataram0
        uint32_t ECC_DOUBLE_ERROR_MASK_WDATARAM0 :1;      ///<BIT [1] ecc_double_error_mask_wdataram0
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM0 :1;      ///<BIT [2] ecc_single_error_mask_rrbram0
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM0 :1;      ///<BIT [3] ecc_double_error_mask_rrbram0
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM1 :1;      ///<BIT [4] ecc_single_error_mask_rrbram1
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM1 :1;      ///<BIT [5] ecc_double_error_mask_rrbram1
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM2 :1;      ///<BIT [6] ecc_single_error_mask_rrbram2
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM2 :1;      ///<BIT [7] ecc_double_error_mask_rrbram2
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM3 :1;      ///<BIT [8] ecc_single_error_mask_rrbram3
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM3 :1;      ///<BIT [9] ecc_double_error_mask_rrbram3
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM4 :1;      ///<BIT [10] ecc_single_error_mask_rrbram4
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM4 :1;      ///<BIT [11] ecc_double_error_mask_rrbram4
        uint32_t ECC_SINGLE_ERROR_MASK_RRBRAM5 :1;      ///<BIT [12] ecc_single_error_mask_rrbram5
        uint32_t ECC_DOUBLE_ERROR_MASK_RRBRAM5 :1;      ///<BIT [13] ecc_double_error_mask_rrbram5
        uint32_t RESERVED                    :18;     ///<BIT [31:14] Reserved
    } b;
} SramEccErrMaskRegister_t;

/// @brief 0x160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRAM_ECC_1BIT_ERROR_INJECTION :1;      ///<BIT [0] sram_ecc_1bit_error_injection
        uint32_t SRAM_ECC_2BIT_ERROR_INJECTION :1;      ///<BIT [1] sram_ecc_2bit_error_injection
        uint32_t RESERVED                    :30;     ///<BIT [31:2] Reserved
    } b;
} SramEccErrorInjRegister_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RDLVL_EN                    :1;      ///<BIT [0] RDLVL_EN
        uint32_t RDLVL_RESP_SYNC             :1;      ///<BIT [1] RDLVL_RESP_SYNC
        uint32_t WRLVL_EN                    :1;      ///<BIT [2] WRLVL_EN
        uint32_t RESERVED                    :29;     ///<BIT [31:3] Reserved
    } b;
} DdrTopTrainingCtrl_t;

typedef struct
{
    AxiDctrlControlReset_t axiDctrlControlReset;                            // 0x0 : AXI_DCTRL_CTRL_RST / AXI_DCTRL_Control_Reset
    TestPinMuxSelect_t testPinMuxSelect;                                    // 0x4 : Test_Pin_Mux_Select / Test_Pin_Mux_Select
    UmctlAxiWriteReadMask_t umctlAxiWriteReadMask;                          // 0x8 : UMCTL_AXI_Write_Read_Mask / UMCTL_AXI_Write_Read_Mask
    UmctlAxiQosControl0_t umctlAxiQosControl0;                              // 0xC : UMCTL_AXI_QoS_Control_0 / UMCTL_AXI_QoS_Control_0
    UmctlAxiQosControl1_t umctlAxiQosControl1;                              // 0x10 : UMCTL_AXI_QoS_Control_1 / UMCTL_AXI_QoS_Control_1
    UmctlAxiPoisionUrgentControl_t umctlAxiPoisionUrgentControl;            // 0x14 : UMCTL_AXI_Poision_Urgent_Control / UMCTL_AXI_Poision_Urgent_Control
    UmctlAxiAutopreControl_t umctlAxiAutopreControl;                        // 0x18 : UMCTL_AXI_Autopre_Control / UMCTL_AXI_Autopre_Control
    UmctlWritePriorityCreditCounter_t umctlWritePriorityCreditCounter;      // 0x1C : UMCTL_Credit_Counters / UMCTL_Write_Priority_Credit_Counter
    uint8_t rsvd20[32];                                                     // 0x20 : rsvd_20 / rsvd_20
    uint32_t mrrDataByte0Bus0RegisterMrrData0Reg;                           // 0x40 : MRR_DATA_BYTE0_BUS_0_REG / mrr data byte0 bus0 register
    uint32_t mrrDataByte0Bus1RegisterMrrData1Reg;                           // 0x44 : MRR_DATA_BYTE0_BUS_1_REG / mrr data byte0 bus1 register
    uint32_t mrrDataByte1Bus0RegisterMrrData2Reg;                           // 0x48 : MRR_DATA_BYTE1_BUS_0_REG / mrr data byte1 bus0 register
    uint32_t mrrDataByte1Bus1RegisterMrrData3Reg;                           // 0x4C : MRR_DATA_BYTE1_BUS_1_REG / mrr data byte1 bus1 register
    uint32_t mrrDataByte2Bus0RegisterMrrData4Reg;                           // 0x50 : MRR_DATA_BYTE2_BUS_0_REG / mrr data byte2 bus0 register
    uint32_t mrrDataByte2Bus1RegisterMrrData5Reg;                           // 0x54 : MRR_DATA_BYTE2_BUS_1_REG / mrr data byte2 bus1 register
    uint32_t mrrDataByte3Bus0RegisterMrrData6Reg;                           // 0x58 : MRR_DATA_BYTE3_BUS_0_REG / mrr data byte3 bus0 register
    uint32_t mrrDataByte3Bus1RegisterMrrData7Reg;                           // 0x5C : MRR_DATA_BYTE3_BUS_1_REG / mrr data byte3 bus1 register
    uint32_t mrrDataByte4Bus0RegisterMrrData8Reg;                           // 0x60 : MRR_DATA_BYTE4_BUS_0_REG / mrr data byte4 bus0 register
    uint8_t rsvd64[12];                                                     // 0x64 : rsvd_64 / rsvd_64
    uint32_t mrrDataByte4Bus1RegisterMrrData0Reg;                           // 0x70 : MRR_DATA_BYTE4_BUS_1_REG / mrr data byte4 bus1 register
    uint32_t mrrDataByte5Bus0RegisterMrrData1Reg;                           // 0x74 : MRR_DATA_BYTE5_BUS_0_REG / mrr data byte5 bus0 register
    uint32_t mrrDataByte5Bus1RegisterMrrData2Reg;                           // 0x78 : MRR_DATA_BYTE5_BUS_1_REG / mrr data byte5 bus1 register
    uint32_t mrrDataByte6Bus0RegisterMrrData3Reg;                           // 0x7C : MRR_DATA_BYTE6_BUS_0_REG / mrr data byte6 bus0 register
    uint32_t mrrDataByte6Bus1RegisterMrrData4Reg;                           // 0x80 : MRR_DATA_BYTE6_BUS_1_REG / mrr data byte6 bus1 register
    uint32_t mrrDataByte7Bus0RegisterMrrData5Reg;                           // 0x84 : MRR_DATA_BYTE7_BUS_0_REG / mrr data byte7 bus0 register
    uint32_t mrrDataByte7Bus1RegisterMrrData6Reg;                           // 0x88 : MRR_DATA_BYTE7_BUS_1_REG / mrr data byte7 bus1 register
    uint32_t mrrDataByte8Bus0RegisterMrrData7Reg;                           // 0x8C : MRR_DATA_BYTE8_BUS_0_REG / mrr data byte8 bus0 register
    uint32_t mrrDataByte8Bus1RegisterMrrData8Reg;                           // 0x90 : MRR_DATA_BYTE8_BUS_1_REG / mrr data byte8 bus1 register
    uint8_t rsvd94[108];                                                    // 0x94 : rsvd_94 / rsvd_94
    RrbRamWriteDataRamControlTiming_t rrbRamWriteDataRamControlTiming;      // 0x100 : RRB_RAM_Write_Data_RAM_Control_Timing / RRB_RAM_Write_Data_RAM_Control_Timing
    Rrb5RamRrb2RamControlTiming_t rrb5RamRrb2RamControlTiming;              // 0x104 : RRB_5_RAM_RRB_2_RAM_Control_Timing / RRB_5_RAM_RRB_2_RAM_Control_Timing
    AxiPort0Port1SecurityControlRegister_t axiPort0Port1SecurityControlRegister;// 0x108 : AXI_Port_0_Port_3_sec / AXI Port 0_Port 1 security control register
    AxiPort4Port5SecurityControlRegister_t axiPort4Port5SecurityControlRegister;// 0x10C : AXI_Port_4_Port_5_sec / AXI Port 4_Port 5 security control register
    DdrTopSramPowerControl_t ddrTopSramPowerControl;                        // 0x110 : DDR_TOP_SRAM_POWER_CONTROL / DDR_TOP_SRAM_POWER_CONTROL
    uint8_t rsvd114[12];                                                    // 0x114 : rsvd_114 / rsvd_114
    SramEccErrorRegister_t sramEccErrorRegister;                            // 0x120 : SRAM_ECC_ERROR_REG / sram ecc error register
    SramEccErrMaskRegister_t sramEccErrMaskRegister;                        // 0x124 : SRAM_ECC_ERR_MASK_REG / sram ecc err mask register
    uint8_t rsvd128[8];                                                     // 0x128 : rsvd_128 / rsvd_128
    SramEccErrAddr0Register_t sramEccErrAddr0Register[4];                   // 0x130 : SRAM_ECC_ERR_ADDR0_REG / sram ecc err addr0 register
    uint8_t rsvd140[32];                                                    // 0x140 : rsvd_140 / rsvd_140
    SramEccErrorInjRegister_t sramEccErrorInjRegister;                      // 0x160 : SRAM_ECC_ERR_INJ_REG / sram ecc error inj register
    uint8_t rsvd164[156];                                                   // 0x164 : rsvd_164 / rsvd_164
    DdrTopTrainingCtrl_t ddrTopTrainingCtrl;                                // 0x200 : DDR_TOP_TRAINING_CTRL / DDR_TOP_TRAINING_CTRL
} DdrController_t;

COMPILE_ASSERT(offsetof(DdrController_t,axiDctrlControlReset)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,testPinMuxSelect)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlAxiWriteReadMask)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlAxiQosControl0)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlAxiQosControl1)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlAxiPoisionUrgentControl)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlAxiAutopreControl)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,umctlWritePriorityCreditCounter)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte0Bus0RegisterMrrData0Reg)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte0Bus1RegisterMrrData1Reg)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte1Bus0RegisterMrrData2Reg)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte1Bus1RegisterMrrData3Reg)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte2Bus0RegisterMrrData4Reg)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte2Bus1RegisterMrrData5Reg)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte3Bus0RegisterMrrData6Reg)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte3Bus1RegisterMrrData7Reg)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte4Bus0RegisterMrrData8Reg)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte4Bus1RegisterMrrData0Reg)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte5Bus0RegisterMrrData1Reg)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte5Bus1RegisterMrrData2Reg)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte6Bus0RegisterMrrData3Reg)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte6Bus1RegisterMrrData4Reg)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte7Bus0RegisterMrrData5Reg)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte7Bus1RegisterMrrData6Reg)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte8Bus0RegisterMrrData7Reg)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,mrrDataByte8Bus1RegisterMrrData8Reg)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,rrbRamWriteDataRamControlTiming)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,rrb5RamRrb2RamControlTiming)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,axiPort0Port1SecurityControlRegister)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,axiPort4Port5SecurityControlRegister)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,ddrTopSramPowerControl)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,sramEccErrorRegister)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,sramEccErrMaskRegister)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,sramEccErrorInjRegister)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(DdrController_t,ddrTopTrainingCtrl)==0x200,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile DdrController_t rDdrController; ///< 0x11004800
