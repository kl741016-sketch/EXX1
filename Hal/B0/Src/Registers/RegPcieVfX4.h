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
//! @brief pcie_registers_vf_x4 Registers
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
        uint32_t CFG_TLP_PFX_LOG_1_FIRST_BYTE :8;      ///<BIT [7:0] CFG_TLP_PFX_LOG_1_FIRST_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_SECOND_BYTE :8;      ///<BIT [15:8] CFG_TLP_PFX_LOG_1_SECOND_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_THIRD_BYTE :8;      ///<BIT [23:16] CFG_TLP_PFX_LOG_1_THIRD_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_FOURTH_BYTE :8;      ///<BIT [31:24] CFG_TLP_PFX_LOG_1_FOURTH_BYTE
    } b;
} VfTlpPrefixLog1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_DWORD_FIRST_BYTE      :8;      ///<BIT [7:0] FIRST_DWORD_FIRST_BYTE
        uint32_t FIRST_DWORD_SECOND_BYTE     :8;      ///<BIT [15:8] FIRST_DWORD_SECOND_BYTE
        uint32_t FIRST_DWORD_THIRD_BYTE      :8;      ///<BIT [23:16] FIRST_DWORD_THIRD_BYTE
        uint32_t FIRST_DWORD_FOURTH_BYTE     :8;      ///<BIT [31:24] FIRST_DWORD_FOURTH_BYTE
    } b;
} VfHdrLog0Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAR0_MEM_IO                 :1;      ///<BIT [0] BAR0_MEM_IO
        uint32_t BAR0_TYPE                   :2;      ///<BIT [2:1] BAR0_TYPE
        uint32_t BAR0_PREFETCH               :1;      ///<BIT [3] BAR0_PREFETCH
        uint32_t BAR0_START                  :28;     ///<BIT [31:4] BAR0_START
    } b;
} VfBar0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_TYPE0_VENDOR_ID         :16;     ///<BIT [15:0] PCI_TYPE0_VENDOR_ID
        uint32_t PCI_TYPE0_DEVICE_ID         :16;     ///<BIT [31:16] PCI_TYPE0_DEVICE_ID
    } b;
} VfDeviceIdVendorId_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_TYPE0_IO_EN             :1;      ///<BIT [0] PCI_TYPE0_IO_EN
        uint32_t PCI_TYPE0_MEM_SPACE_EN      :1;      ///<BIT [1] PCI_TYPE0_MEM_SPACE_EN
        uint32_t PCI_TYPE0_BUS_MASTER_EN     :1;      ///<BIT [2] PCI_TYPE0_BUS_MASTER_EN
        uint32_t PCI_TYPE0_SPECIAL_CYCLE_OPERATION :1;      ///<BIT [3] PCI_TYPE0_SPECIAL_CYCLE_OPERATION
        uint32_t PCI_TYPE_MWI_ENABLE         :1;      ///<BIT [4] PCI_TYPE_MWI_ENABLE
        uint32_t PCI_TYPE_VGA_PALETTE_SNOOP  :1;      ///<BIT [5] PCI_TYPE_VGA_PALETTE_SNOOP
        uint32_t PCI_TYPE0_PARITY_ERR_EN     :1;      ///<BIT [6] PCI_TYPE0_PARITY_ERR_EN
        uint32_t PCI_TYPE_IDSEL_STEPPING     :1;      ///<BIT [7] PCI_TYPE_IDSEL_STEPPING
        uint32_t PCI_TYPE0_SERREN            :1;      ///<BIT [8] PCI_TYPE0_SERREN
        uint32_t RSVD_9                      :1;      ///<BIT [9] RSVDP_9
        uint32_t PCI_TYPE0_INT_EN            :1;      ///<BIT [10] PCI_TYPE0_INT_EN
        uint32_t PCI_TYPE_RESERV             :5;      ///<BIT [15:11] PCI_TYPE_RESERV
        uint32_t IMM_READINESS               :1;      ///<BIT [16] IMM_READINESS
        uint32_t RSVD_17_18                  :2;      ///<BIT [18:17] RSVDP_17
        uint32_t INT_STATUS                  :1;      ///<BIT [19] INT_STATUS
        uint32_t CAP_LIST                    :1;      ///<BIT [20] CAP_LIST
        uint32_t FAST_66MHZ_CAP              :1;      ///<BIT [21] FAST_66MHZ_CAP
        uint32_t RSVD_22                     :1;      ///<BIT [22] RSVDP_22
        uint32_t FAST_B2B_CAP                :1;      ///<BIT [23] FAST_B2B_CAP
        uint32_t MASTER_DPE                  :1;      ///<BIT [24] MASTER_DPE
        uint32_t DEV_SEL_TIMING              :2;      ///<BIT [26:25] DEV_SEL_TIMING
        uint32_t SIGNALED_TARGET_ABORT       :1;      ///<BIT [27] SIGNALED_TARGET_ABORT
        uint32_t RCVD_TARGET_ABORT           :1;      ///<BIT [28] RCVD_TARGET_ABORT
        uint32_t RCVD_MASTER_ABORT           :1;      ///<BIT [29] RCVD_MASTER_ABORT
        uint32_t SIGNALED_SYS_ERR            :1;      ///<BIT [30] SIGNALED_SYS_ERR
        uint32_t DETECTED_PARITY_ERR         :1;      ///<BIT [31] DETECTED_PARITY_ERR
    } b;
} VfStatusCommand_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_ID                 :8;      ///<BIT [7:0] REVISION_ID
        uint32_t PROGRAM_INTERFACE           :8;      ///<BIT [15:8] PROGRAM_INTERFACE
        uint32_t SUBCLASS_CODE               :8;      ///<BIT [23:16] SUBCLASS_CODE
        uint32_t BASE_CLASS_CODE             :8;      ///<BIT [31:24] BASE_CLASS_CODE
    } b;
} VfClassCodeRevisionId_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CACHE_LINE_SIZE             :8;      ///<BIT [7:0] CACHE_LINE_SIZE
        uint32_t LATENCY_MASTER_TIMER        :8;      ///<BIT [15:8] LATENCY_MASTER_TIMER
        uint32_t HEADER_TYPE                 :7;      ///<BIT [22:16] HEADER_TYPE
        uint32_t MULTI_FUNC                  :1;      ///<BIT [23] MULTI_FUNC
        uint32_t BIST                        :8;      ///<BIT [31:24] BIST
    } b;
} VfBistHeaderTypeLatencyCacheLineSize_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUBSYS_VENDOR_ID            :16;     ///<BIT [15:0] SUBSYS_VENDOR_ID
        uint32_t SUBSYS_DEV_ID               :16;     ///<BIT [31:16] SUBSYS_DEV_ID
    } b;
} VfSubsystemIdSubsystemVendorId_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAP_POINTER                 :8;      ///<BIT [7:0] CAP_POINTER
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} VfPciCapPtr_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT_LINE                    :8;      ///<BIT [7:0] INT_LINE
        uint32_t INT_PIN                     :8;      ///<BIT [15:8] INT_PIN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} VfMaxLatencyMinGrantIntrPinIntrLine_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_ID              :8;      ///<BIT [7:0] PCI_MSI_CAP_ID
        uint32_t PCI_MSI_CAP_NEXT_OFFSET     :8;      ///<BIT [15:8] PCI_MSI_CAP_NEXT_OFFSET
        uint32_t PCI_MSI_ENABLE              :1;      ///<BIT [16] PCI_MSI_ENABLE
        uint32_t PCI_MSI_MULTIPLE_MSG_CAP    :3;      ///<BIT [19:17] PCI_MSI_MULTIPLE_MSG_CAP
        uint32_t PCI_MSI_MULTIPLE_MSG_EN     :3;      ///<BIT [22:20] PCI_MSI_MULTIPLE_MSG_EN
        uint32_t PCI_MSI_64_BIT_ADDR_CAP     :1;      ///<BIT [23] PCI_MSI_64_BIT_ADDR_CAP
        uint32_t PCI_PVM_SUPPORT             :1;      ///<BIT [24] PCI_PVM_SUPPORT
        uint32_t PCI_MSI_EXT_DATA_CAP        :1;      ///<BIT [25] PCI_MSI_EXT_DATA_CAP
        uint32_t PCI_MSI_EXT_DATA_EN         :1;      ///<BIT [26] PCI_MSI_EXT_DATA_EN
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} VfPciMsiCapIdNextCtrl_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] RSVDP_0
        uint32_t PCI_MSI_CAP_OFF_04H         :30;     ///<BIT [31:2] PCI_MSI_CAP_OFF_04H
    } b;
} VfMsiCapOff04h_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_OFF_08H         :16;     ///<BIT [15:0] PCI_MSI_CAP_OFF_08H
        uint32_t PCI_MSI_CAP_OFF_0AH         :16;     ///<BIT [31:16] PCI_MSI_CAP_OFF_0AH
    } b;
} VfMsiCapOff08h_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_OFF_0CH         :16;     ///<BIT [15:0] PCI_MSI_CAP_OFF_0CH
        uint32_t PCI_MSI_CAP_OFF_0EH         :16;     ///<BIT [31:16] PCI_MSI_CAP_OFF_0EH
    } b;
} VfMsiCapOff0ch_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_ID                 :8;      ///<BIT [7:0] PCIE_CAP_ID
        uint32_t PCIE_CAP_NEXT_PTR           :8;      ///<BIT [15:8] PCIE_CAP_NEXT_PTR
        uint32_t PCIE_CAP_REG                :4;      ///<BIT [19:16] PCIE_CAP_REG
        uint32_t PCIE_DEV_PORT_TYPE          :4;      ///<BIT [23:20] PCIE_DEV_PORT_TYPE
        uint32_t PCIE_SLOT_IMP               :1;      ///<BIT [24] PCIE_SLOT_IMP
        uint32_t PCIE_INT_MSG_NUM            :5;      ///<BIT [29:25] PCIE_INT_MSG_NUM
        uint32_t RSVD_30                     :1;      ///<BIT [30] RSVD
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} VfPcieCapIdPcieNextCapPtrPcieCap_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_MAX_PAYLOAD_SIZE   :3;      ///<BIT [2:0] PCIE_CAP_MAX_PAYLOAD_SIZE
        uint32_t PCIE_CAP_PHANTOM_FUNC_SUPPORT :2;      ///<BIT [4:3] PCIE_CAP_PHANTOM_FUNC_SUPPORT
        uint32_t PCIE_CAP_EXT_TAG_SUPP       :1;      ///<BIT [5] PCIE_CAP_EXT_TAG_SUPP
        uint32_t PCIE_CAP_EP_L0S_ACCPT_LATENCY :3;      ///<BIT [8:6] PCIE_CAP_EP_L0S_ACCPT_LATENCY
        uint32_t PCIE_CAP_EP_L1_ACCPT_LATENCY :3;      ///<BIT [11:9] PCIE_CAP_EP_L1_ACCPT_LATENCY
        uint32_t RSVD_12_14                  :3;      ///<BIT [14:12] RSVDP_12
        uint32_t PCIE_CAP_ROLE_BASED_ERR_REPORT :1;      ///<BIT [15] PCIE_CAP_ROLE_BASED_ERR_REPORT
        uint32_t RSVD_16_17                  :2;      ///<BIT [17:16] RSVDP_16
        uint32_t PCIE_CAP_CAP_SLOT_PWR_LMT_VALUE :8;      ///<BIT [25:18] PCIE_CAP_CAP_SLOT_PWR_LMT_VALUE
        uint32_t PCIE_CAP_CAP_SLOT_PWR_LMT_SCALE :2;      ///<BIT [27:26] PCIE_CAP_CAP_SLOT_PWR_LMT_SCALE
        uint32_t PCIE_CAP_FLR_CAP            :1;      ///<BIT [28] PCIE_CAP_FLR_CAP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} VfDeviceCapabilities_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CORR_ERR_REPORT_EN :1;      ///<BIT [0] PCIE_CAP_CORR_ERR_REPORT_EN
        uint32_t PCIE_CAP_NON_FATAL_ERR_REPORT_EN :1;      ///<BIT [1] PCIE_CAP_NON_FATAL_ERR_REPORT_EN
        uint32_t PCIE_CAP_FATAL_ERR_REPORT_EN :1;      ///<BIT [2] PCIE_CAP_FATAL_ERR_REPORT_EN
        uint32_t PCIE_CAP_UNSUPPORT_REQ_REP_EN :1;      ///<BIT [3] PCIE_CAP_UNSUPPORT_REQ_REP_EN
        uint32_t PCIE_CAP_EN_REL_ORDER       :1;      ///<BIT [4] PCIE_CAP_EN_REL_ORDER
        uint32_t PCIE_CAP_MAX_PAYLOAD_SIZE_CS :3;      ///<BIT [7:5] PCIE_CAP_MAX_PAYLOAD_SIZE_CS
        uint32_t PCIE_CAP_EXT_TAG_EN         :1;      ///<BIT [8] PCIE_CAP_EXT_TAG_EN
        uint32_t PCIE_CAP_PHANTOM_FUNC_EN    :1;      ///<BIT [9] PCIE_CAP_PHANTOM_FUNC_EN
        uint32_t PCIE_CAP_AUX_POWER_PM_EN    :1;      ///<BIT [10] PCIE_CAP_AUX_POWER_PM_EN
        uint32_t PCIE_CAP_EN_NO_SNOOP        :1;      ///<BIT [11] PCIE_CAP_EN_NO_SNOOP
        uint32_t PCIE_CAP_MAX_READ_REQ_SIZE  :3;      ///<BIT [14:12] PCIE_CAP_MAX_READ_REQ_SIZE
        uint32_t PCIE_CAP_INITIATE_FLR       :1;      ///<BIT [15] PCIE_CAP_INITIATE_FLR
        uint32_t PCIE_CAP_CORR_ERR_DETECTED  :1;      ///<BIT [16] PCIE_CAP_CORR_ERR_DETECTED
        uint32_t PCIE_CAP_NON_FATAL_ERR_DETECTED :1;      ///<BIT [17] PCIE_CAP_NON_FATAL_ERR_DETECTED
        uint32_t PCIE_CAP_FATAL_ERR_DETECTED :1;      ///<BIT [18] PCIE_CAP_FATAL_ERR_DETECTED
        uint32_t PCIE_CAP_UNSUPPORTED_REQ_DETECTED :1;      ///<BIT [19] PCIE_CAP_UNSUPPORTED_REQ_DETECTED
        uint32_t PCIE_CAP_AUX_POWER_DETECTED :1;      ///<BIT [20] PCIE_CAP_AUX_POWER_DETECTED
        uint32_t PCIE_CAP_TRANS_PENDING      :1;      ///<BIT [21] PCIE_CAP_TRANS_PENDING
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RSVDP_22
    } b;
} VfDeviceControlDeviceStatus_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_MAX_LINK_SPEED     :4;      ///<BIT [3:0] PCIE_CAP_MAX_LINK_SPEED
        uint32_t PCIE_CAP_MAX_LINK_WIDTH     :6;      ///<BIT [9:4] PCIE_CAP_MAX_LINK_WIDTH
        uint32_t PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT :2;      ///<BIT [11:10] PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT
        uint32_t PCIE_CAP_L0S_EXIT_LATENCY   :3;      ///<BIT [14:12] PCIE_CAP_L0S_EXIT_LATENCY
        uint32_t PCIE_CAP_L1_EXIT_LATENCY    :3;      ///<BIT [17:15] PCIE_CAP_L1_EXIT_LATENCY
        uint32_t PCIE_CAP_CLOCK_POWER_MAN    :1;      ///<BIT [18] PCIE_CAP_CLOCK_POWER_MAN
        uint32_t PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP :1;      ///<BIT [19] PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP
        uint32_t PCIE_CAP_DLL_ACTIVE_REP_CAP :1;      ///<BIT [20] PCIE_CAP_DLL_ACTIVE_REP_CAP
        uint32_t PCIE_CAP_LINK_BW_NOT_CAP    :1;      ///<BIT [21] PCIE_CAP_LINK_BW_NOT_CAP
        uint32_t PCIE_CAP_ASPM_OPT_COMPLIANCE :1;      ///<BIT [22] PCIE_CAP_ASPM_OPT_COMPLIANCE
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t PCIE_CAP_PORT_NUM           :8;      ///<BIT [31:24] PCIE_CAP_PORT_NUM
    } b;
} VfLinkCapabilities_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_ACTIVE_STATE_LINK_PM_CONTROL :2;      ///<BIT [1:0] PCIE_CAP_ACTIVE_STATE_LINK_PM_CONTROL
        uint32_t RSVD_2                      :1;      ///<BIT [2] RSVDP_2
        uint32_t PCIE_CAP_RCB                :1;      ///<BIT [3] PCIE_CAP_RCB
        uint32_t PCIE_CAP_LINK_DISABLE       :1;      ///<BIT [4] PCIE_CAP_LINK_DISABLE
        uint32_t PCIE_CAP_RETRAIN_LINK       :1;      ///<BIT [5] PCIE_CAP_RETRAIN_LINK
        uint32_t PCIE_CAP_COMMON_CLK_CONFIG  :1;      ///<BIT [6] PCIE_CAP_COMMON_CLK_CONFIG
        uint32_t PCIE_CAP_EXTENDED_SYNCH     :1;      ///<BIT [7] PCIE_CAP_EXTENDED_SYNCH
        uint32_t PCIE_CAP_EN_CLK_POWER_MAN   :1;      ///<BIT [8] PCIE_CAP_EN_CLK_POWER_MAN
        uint32_t PCIE_CAP_HW_AUTO_WIDTH_DISABLE :1;      ///<BIT [9] PCIE_CAP_HW_AUTO_WIDTH_DISABLE
        uint32_t PCIE_CAP_LINK_BW_MAN_INT_EN :1;      ///<BIT [10] PCIE_CAP_LINK_BW_MAN_INT_EN
        uint32_t PCIE_CAP_LINK_AUTO_BW_INT_EN :1;      ///<BIT [11] PCIE_CAP_LINK_AUTO_BW_INT_EN
        uint32_t RSVD_12_13                  :2;      ///<BIT [13:12] RSVDP_12
        uint32_t PCIE_CAP_DRS_SIGNALING_CONTROL :2;      ///<BIT [15:14] PCIE_CAP_DRS_SIGNALING_CONTROL
        uint32_t PCIE_CAP_LINK_SPEED         :4;      ///<BIT [19:16] PCIE_CAP_LINK_SPEED
        uint32_t PCIE_CAP_NEGO_LINK_WIDTH    :6;      ///<BIT [25:20] PCIE_CAP_NEGO_LINK_WIDTH
        uint32_t RSVD_26                     :1;      ///<BIT [26] RSVDP_26
        uint32_t PCIE_CAP_LINK_TRAINING      :1;      ///<BIT [27] PCIE_CAP_LINK_TRAINING
        uint32_t PCIE_CAP_SLOT_CLK_CONFIG    :1;      ///<BIT [28] PCIE_CAP_SLOT_CLK_CONFIG
        uint32_t PCIE_CAP_DLL_ACTIVE         :1;      ///<BIT [29] PCIE_CAP_DLL_ACTIVE
        uint32_t PCIE_CAP_LINK_BW_MAN_STATUS :1;      ///<BIT [30] PCIE_CAP_LINK_BW_MAN_STATUS
        uint32_t PCIE_CAP_LINK_AUTO_BW_STATUS :1;      ///<BIT [31] PCIE_CAP_LINK_AUTO_BW_STATUS
    } b;
} VfLinkControlLinkStatus_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CPL_TIMEOUT_RANGE  :4;      ///<BIT [3:0] PCIE_CAP_CPL_TIMEOUT_RANGE
        uint32_t PCIE_CAP_CPL_TIMEOUT_DISABLE_SUPPORT :1;      ///<BIT [4] PCIE_CAP_CPL_TIMEOUT_DISABLE_SUPPORT
        uint32_t PCIE_CAP_ARI_FORWARD_SUPPORT :1;      ///<BIT [5] PCIE_CAP_ARI_FORWARD_SUPPORT
        uint32_t PCIE_CAP_ATOMIC_ROUTING_SUPP :1;      ///<BIT [6] PCIE_CAP_ATOMIC_ROUTING_SUPP
        uint32_t PCIE_CAP_32_ATOMIC_CPL_SUPP :1;      ///<BIT [7] PCIE_CAP_32_ATOMIC_CPL_SUPP
        uint32_t PCIE_CAP_64_ATOMIC_CPL_SUPP :1;      ///<BIT [8] PCIE_CAP_64_ATOMIC_CPL_SUPP
        uint32_t PCIE_CAP_128_CAS_CPL_SUPP   :1;      ///<BIT [9] PCIE_CAP_128_CAS_CPL_SUPP
        uint32_t PCIE_CAP_NO_RO_EN_PR2PR_PAR :1;      ///<BIT [10] PCIE_CAP_NO_RO_EN_PR2PR_PAR
        uint32_t PCIE_CAP_LTR_SUPP           :1;      ///<BIT [11] PCIE_CAP_LTR_SUPP
        uint32_t PCIE_CAP_TPH_CMPLT_SUPPORT_0 :1;      ///<BIT [12] PCIE_CAP_TPH_CMPLT_SUPPORT_0
        uint32_t PCIE_CAP_TPH_CMPLT_SUPPORT_1 :1;      ///<BIT [13] PCIE_CAP_TPH_CMPLT_SUPPORT_1
        uint32_t PCIE_CAP2_LN_SYS_CLS        :2;      ///<BIT [15:14] PCIE_CAP2_LN_SYS_CLS
        uint32_t PCIE_CAP2_10_BIT_TAG_COMP_SUPPORT :1;      ///<BIT [16] PCIE_CAP2_10_BIT_TAG_COMP_SUPPORT
        uint32_t PCIE_CAP2_10_BIT_TAG_REQ_SUPPORT :1;      ///<BIT [17] PCIE_CAP2_10_BIT_TAG_REQ_SUPPORT
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t RSVD_24_30                  :7;      ///<BIT [30:24] RSVDP_24
        uint32_t PCIE_CAP_FRS_SUPPORTED      :1;      ///<BIT [31] PCIE_CAP_FRS_SUPPORTED
    } b;
} VfDeviceCapabilities2_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CPL_TIMEOUT_VALUE  :4;      ///<BIT [3:0] PCIE_CAP_CPL_TIMEOUT_VALUE
        uint32_t PCIE_CAP_CPL_TIMEOUT_DISABLE :1;      ///<BIT [4] PCIE_CAP_CPL_TIMEOUT_DISABLE
        uint32_t PCIE_CAP_ARI_FORWARD_SUPPORT_CS :1;      ///<BIT [5] PCIE_CAP_ARI_FORWARD_SUPPORT_CS
        uint32_t RSVD_6_9                    :4;      ///<BIT [9:6] Reserved
        uint32_t PCIE_CAP_LTR_EN             :1;      ///<BIT [10] PCIE_CAP_LTR_EN
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] Reserved
    } b;
} VfDeviceControl2DeviceStatus2_t;

/// @brief 0x9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVDP_0
        uint32_t PCIE_CAP_SUPPORT_LINK_SPEED_VECTOR :7;      ///<BIT [7:1] PCIE_CAP_SUPPORT_LINK_SPEED_VECTOR
        uint32_t PCIE_CAP_CROSS_LINK_SUPPORT :1;      ///<BIT [8] PCIE_CAP_CROSS_LINK_SUPPORT
        uint32_t RSVD_9_22                   :14;     ///<BIT [22:9] RSVDP_9
        uint32_t PCIE_CAP_RETIMER_PRE_DET_SUPPORT :1;      ///<BIT [23] PCIE_CAP_RETIMER_PRE_DET_SUPPORT
        uint32_t PCIE_CAP_TWO_RETIMERS_PRE_DET_SUPPORT :1;      ///<BIT [24] PCIE_CAP_TWO_RETIMERS_PRE_DET_SUPPORT
        uint32_t RSVD_25_30                  :6;      ///<BIT [30:25] RSVDP_25
        uint32_t DRS_SUPPORTED               :1;      ///<BIT [31] DRS_SUPPORTED
    } b;
} VfLinkCapabilities2_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_TARGET_LINK_SPEED  :4;      ///<BIT [3:0] PCIE_CAP_TARGET_LINK_SPEED
        uint32_t PCIE_CAP_ENTER_COMPLIANCE   :1;      ///<BIT [4] PCIE_CAP_ENTER_COMPLIANCE
        uint32_t PCIE_CAP_HW_AUTO_SPEED_DISABLE :1;      ///<BIT [5] PCIE_CAP_HW_AUTO_SPEED_DISABLE
        uint32_t PCIE_CAP_SEL_DEEMPHASIS     :1;      ///<BIT [6] PCIE_CAP_SEL_DEEMPHASIS
        uint32_t PCIE_CAP_TX_MARGIN          :3;      ///<BIT [9:7] PCIE_CAP_TX_MARGIN
        uint32_t PCIE_CAP_ENTER_MODIFIED_COMPLIANCE :1;      ///<BIT [10] PCIE_CAP_ENTER_MODIFIED_COMPLIANCE
        uint32_t PCIE_CAP_COMPLIANCE_SOS     :1;      ///<BIT [11] PCIE_CAP_COMPLIANCE_SOS
        uint32_t PCIE_CAP_COMPLIANCE_PRESET  :4;      ///<BIT [15:12] PCIE_CAP_COMPLIANCE_PRESET
        uint32_t PCIE_CAP_CURR_DEEMPHASIS    :1;      ///<BIT [16] PCIE_CAP_CURR_DEEMPHASIS
        uint32_t PCIE_CAP_EQ_CPL             :1;      ///<BIT [17] PCIE_CAP_EQ_CPL
        uint32_t PCIE_CAP_EQ_CPL_P1          :1;      ///<BIT [18] PCIE_CAP_EQ_CPL_P1
        uint32_t PCIE_CAP_EQ_CPL_P2          :1;      ///<BIT [19] PCIE_CAP_EQ_CPL_P2
        uint32_t PCIE_CAP_EQ_CPL_P3          :1;      ///<BIT [20] PCIE_CAP_EQ_CPL_P3
        uint32_t PCIE_CAP_LINK_EQ_REQ        :1;      ///<BIT [21] PCIE_CAP_LINK_EQ_REQ
        uint32_t PCIE_CAP_RETIMER_PRE_DET    :1;      ///<BIT [22] PCIE_CAP_RETIMER_PRE_DET
        uint32_t PCIE_CAP_TWO_RETIMERS_PRE_DET :1;      ///<BIT [23] PCIE_CAP_TWO_RETIMERS_PRE_DET
        uint32_t PCIE_CAP_CROSSLINK_RESOLUTION :2;      ///<BIT [25:24] PCIE_CAP_CROSSLINK_RESOLUTION
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVDP_26
        uint32_t DOWNSTREAM_COMPO_PRESENCE   :3;      ///<BIT [30:28] DOWNSTREAM_COMPO_PRESENCE
        uint32_t DRS_MESSAGE_RECEIVED        :1;      ///<BIT [31] DRS_MESSAGE_RECEIVED
    } b;
} VfLinkControl2LinkStatus2_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_CAP_ID             :8;      ///<BIT [7:0] PCI_MSIX_CAP_ID
        uint32_t PCI_MSIX_CAP_NEXT_OFFSET    :8;      ///<BIT [15:8] PCI_MSIX_CAP_NEXT_OFFSET
        uint32_t PCI_MSIX_TABLE_SIZE         :11;     ///<BIT [26:16] PCI_MSIX_TABLE_SIZE
        uint32_t RSVD_27_29                  :3;      ///<BIT [29:27] RSVDP_27
        uint32_t PCI_MSIX_FUNCTION_MASK      :1;      ///<BIT [30] PCI_MSIX_FUNCTION_MASK
        uint32_t PCI_MSIX_ENABLE             :1;      ///<BIT [31] PCI_MSIX_ENABLE
    } b;
} VfPciMsixCapIdNextCtrl_t;

/// @brief 0xB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_BIR                :3;      ///<BIT [2:0] PCI_MSIX_BIR
        uint32_t PCI_MSIX_TABLE_OFFSET       :29;     ///<BIT [31:3] PCI_MSIX_TABLE_OFFSET
    } b;
} VfMsixTableOffset_t;

/// @brief 0xB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_PBA_BIR            :3;      ///<BIT [2:0] PCI_MSIX_PBA_BIR
        uint32_t PCI_MSIX_PBA_OFFSET         :29;     ///<BIT [31:3] PCI_MSIX_PBA_OFFSET
    } b;
} VfMsixPbaOffset_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAP_ID                      :16;     ///<BIT [15:0] CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} VfAerExtCapHdrOff_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_STATUS      :1;      ///<BIT [4] DL_PROTOCOL_ERR_STATUS
        uint32_t SURPRISE_DOWN_ERR_STATUS    :1;      ///<BIT [5] SURPRISE_DOWN_ERR_STATUS
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_STATUS         :1;      ///<BIT [12] POIS_TLP_ERR_STATUS
        uint32_t FC_PROTOCOL_ERR_STATUS      :1;      ///<BIT [13] FC_PROTOCOL_ERR_STATUS
        uint32_t CMPLT_TIMEOUT_ERR_STATUS    :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_STATUS
        uint32_t CMPLT_ABORT_ERR_STATUS      :1;      ///<BIT [15] CMPLT_ABORT_ERR_STATUS
        uint32_t UNEXP_CMPLT_ERR_STATUS      :1;      ///<BIT [16] UNEXP_CMPLT_ERR_STATUS
        uint32_t REC_OVERFLOW_ERR_STATUS     :1;      ///<BIT [17] REC_OVERFLOW_ERR_STATUS
        uint32_t MALF_TLP_ERR_STATUS         :1;      ///<BIT [18] MALF_TLP_ERR_STATUS
        uint32_t ECRC_ERR_STATUS             :1;      ///<BIT [19] ECRC_ERR_STATUS
        uint32_t UNSUPPORTED_REQ_ERR_STATUS  :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_STATUS
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_STATUS         :1;      ///<BIT [22] INTERNAL_ERR_STATUS
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t RSVD_24_26                  :3;      ///<BIT [26:24] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} VfUncorrErrStatusOff_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_MASK        :1;      ///<BIT [4] DL_PROTOCOL_ERR_MASK
        uint32_t SURPRISE_DOWN_ERR_MASK      :1;      ///<BIT [5] SURPRISE_DOWN_ERR_MASK
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_MASK           :1;      ///<BIT [12] POIS_TLP_ERR_MASK
        uint32_t FC_PROTOCOL_ERR_MASK        :1;      ///<BIT [13] FC_PROTOCOL_ERR_MASK
        uint32_t CMPLT_TIMEOUT_ERR_MASK      :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_MASK
        uint32_t CMPLT_ABORT_ERR_MASK        :1;      ///<BIT [15] CMPLT_ABORT_ERR_MASK
        uint32_t UNEXP_CMPLT_ERR_MASK        :1;      ///<BIT [16] UNEXP_CMPLT_ERR_MASK
        uint32_t REC_OVERFLOW_ERR_MASK       :1;      ///<BIT [17] REC_OVERFLOW_ERR_MASK
        uint32_t MALF_TLP_ERR_MASK           :1;      ///<BIT [18] MALF_TLP_ERR_MASK
        uint32_t ECRC_ERR_MASK               :1;      ///<BIT [19] ECRC_ERR_MASK
        uint32_t UNSUPPORTED_REQ_ERR_MASK    :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_MASK
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_MASK           :1;      ///<BIT [22] INTERNAL_ERR_MASK
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t ATOMIC_EGRESS_BLOCKED_ERR_MASK :1;      ///<BIT [24] ATOMIC_EGRESS_BLOCKED_ERR_MASK
        uint32_t TLP_PRFX_BLOCKED_ERR_MASK   :1;      ///<BIT [25] TLP_PRFX_BLOCKED_ERR_MASK
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} VfUncorrErrMaskOff_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_SEVERITY    :1;      ///<BIT [4] DL_PROTOCOL_ERR_SEVERITY
        uint32_t SURPRISE_DOWN_ERR_SVRITY    :1;      ///<BIT [5] SURPRISE_DOWN_ERR_SVRITY
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_SEVERITY       :1;      ///<BIT [12] POIS_TLP_ERR_SEVERITY
        uint32_t FC_PROTOCOL_ERR_SEVERITY    :1;      ///<BIT [13] FC_PROTOCOL_ERR_SEVERITY
        uint32_t CMPLT_TIMEOUT_ERR_SEVERITY  :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_SEVERITY
        uint32_t CMPLT_ABORT_ERR_SEVERITY    :1;      ///<BIT [15] CMPLT_ABORT_ERR_SEVERITY
        uint32_t UNEXP_CMPLT_ERR_SEVERITY    :1;      ///<BIT [16] UNEXP_CMPLT_ERR_SEVERITY
        uint32_t REC_OVERFLOW_ERR_SEVERITY   :1;      ///<BIT [17] REC_OVERFLOW_ERR_SEVERITY
        uint32_t MALF_TLP_ERR_SEVERITY       :1;      ///<BIT [18] MALF_TLP_ERR_SEVERITY
        uint32_t ECRC_ERR_SEVERITY           :1;      ///<BIT [19] ECRC_ERR_SEVERITY
        uint32_t UNSUPPORTED_REQ_ERR_SEVERITY :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_SEVERITY
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_SEVERITY       :1;      ///<BIT [22] INTERNAL_ERR_SEVERITY
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t ATOMIC_EGRESS_BLOCKED_ERR_SEVERITY :1;      ///<BIT [24] ATOMIC_EGRESS_BLOCKED_ERR_SEVERITY
        uint32_t TLP_PRFX_BLOCKED_ERR_SEVERITY :1;      ///<BIT [25] TLP_PRFX_BLOCKED_ERR_SEVERITY
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} VfUncorrErrSevOff_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_ERR_STATUS               :1;      ///<BIT [0] RX_ERR_STATUS
        uint32_t RSVD_1_5                    :5;      ///<BIT [5:1] RSVDP_1
        uint32_t BAD_TLP_STATUS              :1;      ///<BIT [6] BAD_TLP_STATUS
        uint32_t BAD_DLLP_STATUS             :1;      ///<BIT [7] BAD_DLLP_STATUS
        uint32_t REPLAY_NO_ROLEOVER_STATUS   :1;      ///<BIT [8] REPLAY_NO_ROLEOVER_STATUS
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] RSVDP_9
        uint32_t RPL_TIMER_TIMEOUT_STATUS    :1;      ///<BIT [12] RPL_TIMER_TIMEOUT_STATUS
        uint32_t ADVISORY_NON_FATAL_ERR_STATUS :1;      ///<BIT [13] ADVISORY_NON_FATAL_ERR_STATUS
        uint32_t CORRECTED_INT_ERR_STATUS    :1;      ///<BIT [14] CORRECTED_INT_ERR_STATUS
        uint32_t HEADER_LOG_OVERFLOW_STATUS  :1;      ///<BIT [15] HEADER_LOG_OVERFLOW_STATUS
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} VfCorrErrStatusOff_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_ERR_MASK                 :1;      ///<BIT [0] RX_ERR_MASK
        uint32_t RSVD_1_5                    :5;      ///<BIT [5:1] RSVDP_1
        uint32_t BAD_TLP_MASK                :1;      ///<BIT [6] BAD_TLP_MASK
        uint32_t BAD_DLLP_MASK               :1;      ///<BIT [7] BAD_DLLP_MASK
        uint32_t REPLAY_NO_ROLEOVER_MASK     :1;      ///<BIT [8] REPLAY_NO_ROLEOVER_MASK
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] RSVDP_9
        uint32_t RPL_TIMER_TIMEOUT_MASK      :1;      ///<BIT [12] RPL_TIMER_TIMEOUT_MASK
        uint32_t ADVISORY_NON_FATAL_ERR_MASK :1;      ///<BIT [13] ADVISORY_NON_FATAL_ERR_MASK
        uint32_t CORRECTED_INT_ERR_MASK      :1;      ///<BIT [14] CORRECTED_INT_ERR_MASK
        uint32_t HEADER_LOG_OVERFLOW_MASK    :1;      ///<BIT [15] HEADER_LOG_OVERFLOW_MASK
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} VfCorrErrMaskOff_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_ERR_POINTER           :5;      ///<BIT [4:0] FIRST_ERR_POINTER
        uint32_t ECRC_GEN_CAP                :1;      ///<BIT [5] ECRC_GEN_CAP
        uint32_t ECRC_GEN_EN                 :1;      ///<BIT [6] ECRC_GEN_EN
        uint32_t ECRC_CHECK_CAP              :1;      ///<BIT [7] ECRC_CHECK_CAP
        uint32_t ECRC_CHECK_EN               :1;      ///<BIT [8] ECRC_CHECK_EN
        uint32_t MULTIPLE_HEADER_CAP         :1;      ///<BIT [9] MULTIPLE_HEADER_CAP
        uint32_t MULTIPLE_HEADER_EN          :1;      ///<BIT [10] MULTIPLE_HEADER_EN
        uint32_t TLP_PRFX_LOG_PRESENT        :1;      ///<BIT [11] TLP_PRFX_LOG_PRESENT
        uint32_t CTO_PRFX_HDR_LOG_CAP        :1;      ///<BIT [12] CTO_PRFX_HDR_LOG_CAP
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] RSVDP_13
    } b;
} VfAdvErrCapCtrlOff_t;

/// @brief 0x148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARI_PCIE_EXTENDED_CAP_ID    :16;     ///<BIT [15:0] ARI_PCIE_EXTENDED_CAP_ID
        uint32_t ARI_CAP_VERSION             :4;      ///<BIT [19:16] ARI_CAP_VERSION
        uint32_t ARI_NEXT_OFFSET             :12;     ///<BIT [31:20] ARI_NEXT_OFFSET
    } b;
} VfAriBase_t;

/// @brief 0x14C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARI_MFVC_FUN_GRP_CAP        :1;      ///<BIT [0] ARI_MFVC_FUN_GRP_CAP
        uint32_t ARI_ACS_FUN_GRP_CAP         :1;      ///<BIT [1] ARI_ACS_FUN_GRP_CAP
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t ARI_NEXT_FUN_NUM            :8;      ///<BIT [15:8] ARI_NEXT_FUN_NUM
        uint32_t ARI_MFVC_FUN_GRP_EN         :1;      ///<BIT [16] ARI_MFVC_FUN_GRP_EN
        uint32_t ARI_ACS_FUN_GRP_EN          :1;      ///<BIT [17] ARI_ACS_FUN_GRP_EN
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVDP_18
        uint32_t ARI_FUN_GRP                 :3;      ///<BIT [22:20] ARI_FUN_GRP
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] RSVDP_23
    } b;
} VfCap_t;

/// @brief 0x158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LNR_EXT_CAP_ID              :16;     ///<BIT [15:0] LNR_EXT_CAP_ID
        uint32_t LNR_CAP_VERSION             :4;      ///<BIT [19:16] LNR_CAP_VERSION
        uint32_t LNR_NEXT_OFFSET             :12;     ///<BIT [31:20] LNR_NEXT_OFFSET
    } b;
} VfLnrExtCapHdrOff_t;

/// @brief 0x15C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LNR_64_SUPPORTED            :1;      ///<BIT [0] LNR_64_SUPPORTED
        uint32_t LNR_128_SUPPORTED           :1;      ///<BIT [1] LNR_128_SUPPORTED
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t LNR_REGISTRATION_MAX        :5;      ///<BIT [12:8] LNR_REGISTRATION_MAX
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] RSVDP_13
        uint32_t LNR_ENABLE                  :1;      ///<BIT [16] LNR_ENABLE
        uint32_t LNR_CLS                     :1;      ///<BIT [17] LNR_CLS
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] RSVDP_18
        uint32_t LNR_REGISTRATION_LIMIT      :5;      ///<BIT [28:24] LNR_REGISTRATION_LIMIT
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} VfLnrCapControlOff_t;

typedef struct
{
    VfDeviceIdVendorId_t vfDeviceIdVendorId;                                // 0x0 : VF_DEVICE_ID_VENDOR_ID_REG / VF_DEVICE_ID_VENDOR_ID_REG
    VfStatusCommand_t vfStatusCommand;                                      // 0x4 : VF_STATUS_COMMAND_REG / VF_STATUS_COMMAND_REG
    VfClassCodeRevisionId_t vfClassCodeRevisionId;                          // 0x8 : VF_CLASS_CODE_REVISION_ID / VF_CLASS_CODE_REVISION_ID
    VfBistHeaderTypeLatencyCacheLineSize_t vfBistHeaderTypeLatencyCacheLineSize;// 0xC : VF_BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG / VF_BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG
    VfBar0_t vfBar0[6];                                                     // 0x10 : VF_BAR0_REG / VF_BAR0_REG
    uint32_t vfCardbusCisPtrCardbusCisPointer;                              // 0x28 : VF_CARDBUS_CIS_PTR_REG / VF_CARDBUS_CIS_PTR_REG
    VfSubsystemIdSubsystemVendorId_t vfSubsystemIdSubsystemVendorId;        // 0x2C : VF_SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG / VF_SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG
    uint8_t rsvd30[4];                                                      // 0x30 : rsvd_30 / rsvd_30
    VfPciCapPtr_t vfPciCapPtr;                                              // 0x34 : VF_PCI_CAP_PTR_REG / VF_PCI_CAP_PTR_REG
    uint8_t rsvd38[4];                                                      // 0x38 : rsvd_38 / rsvd_38
    VfMaxLatencyMinGrantIntrPinIntrLine_t vfMaxLatencyMinGrantIntrPinIntrLine;// 0x3C : VF_MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG / VF_MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG
    uint8_t rsvd40[16];                                                     // 0x40 : rsvd_40 / rsvd_40
    VfPciMsiCapIdNextCtrl_t vfPciMsiCapIdNextCtrl;                          // 0x50 : VF_PCI_MSI_CAP_ID_NEXT_CTRL_REG / VF_PCI_MSI_CAP_ID_NEXT_CTRL_REG
    VfMsiCapOff04h_t vfMsiCapOff04h;                                        // 0x54 : VF_MSI_CAP_OFF_04H_REG / VF_MSI_CAP_OFF_04H_REG
    VfMsiCapOff08h_t vfMsiCapOff08h;                                        // 0x58 : VF_MSI_CAP_OFF_08H_REG / VF_MSI_CAP_OFF_08H_REG
    VfMsiCapOff0ch_t vfMsiCapOff0ch;                                        // 0x5C : VF_MSI_CAP_OFF_0CH_REG / VF_MSI_CAP_OFF_0CH_REG
    uint32_t vfMsiCapOff10hPciMsiCapOff10h;                                 // 0x60 : VF_MSI_CAP_OFF_10H_REG / VF_MSI_CAP_OFF_10H_REG
    uint32_t vfMsiCapOff14hPciMsiCapOff14h;                                 // 0x64 : VF_MSI_CAP_OFF_14H_REG / VF_MSI_CAP_OFF_14H_REG
    uint8_t rsvd68[8];                                                      // 0x68 : rsvd_68 / rsvd_68
    VfPcieCapIdPcieNextCapPtrPcieCap_t vfPcieCapIdPcieNextCapPtrPcieCap;    // 0x70 : VF_PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG / VF_PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG
    VfDeviceCapabilities_t vfDeviceCapabilities;                            // 0x74 : VF_DEVICE_CAPABILITIES_REG / VF_DEVICE_CAPABILITIES_REG
    VfDeviceControlDeviceStatus_t vfDeviceControlDeviceStatus;              // 0x78 : VF_DEVICE_CONTROL_DEVICE_STATUS / VF_DEVICE_CONTROL_DEVICE_STATUS
    VfLinkCapabilities_t vfLinkCapabilities;                                // 0x7C : VF_LINK_CAPABILITIES_REG / VF_LINK_CAPABILITIES_REG
    VfLinkControlLinkStatus_t vfLinkControlLinkStatus;                      // 0x80 : VF_LINK_CONTROL_LINK_STATUS_REG / VF_LINK_CONTROL_LINK_STATUS_REG
    uint8_t rsvd84[16];                                                     // 0x84 : rsvd_84 / rsvd_84
    VfDeviceCapabilities2_t vfDeviceCapabilities2;                          // 0x94 : VF_DEVICE_CAPABILITIES2_REG / VF_DEVICE_CAPABILITIES2_REG
    VfDeviceControl2DeviceStatus2_t vfDeviceControl2DeviceStatus2;          // 0x98 : VF_DEVICE_CONTROL2_DEVICE_STATUS2_REG / VF_DEVICE_CONTROL2_DEVICE_STATUS2_REG
    VfLinkCapabilities2_t vfLinkCapabilities2;                              // 0x9C : VF_LINK_CAPABILITIES2_REG / VF_LINK_CAPABILITIES2_REG
    VfLinkControl2LinkStatus2_t vfLinkControl2LinkStatus2;                  // 0xA0 : VF_LINK_CONTROL2_LINK_STATUS2_REG / VF_LINK_CONTROL2_LINK_STATUS2_REG
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    VfPciMsixCapIdNextCtrl_t vfPciMsixCapIdNextCtrl;                        // 0xB0 : VF_PCI_MSIX_CAP_ID_NEXT_CTRL_REG / VF_PCI_MSIX_CAP_ID_NEXT_CTRL_REG
    VfMsixTableOffset_t vfMsixTableOffset;                                  // 0xB4 : VF_MSIX_TABLE_OFFSET_REG / VF_MSIX_TABLE_OFFSET_REG
    VfMsixPbaOffset_t vfMsixPbaOffset;                                      // 0xB8 : VF_MSIX_PBA_OFFSET_REG / VF_MSIX_PBA_OFFSET_REG
    uint8_t rsvdBc[68];                                                     // 0xBC : rsvd_bc / rsvd_bc
    VfAerExtCapHdrOff_t vfAerExtCapHdrOff;                                  // 0x100 : VF_AER_EXT_CAP_HDR_OFF / VF_AER_EXT_CAP_HDR_OFF
    VfUncorrErrStatusOff_t vfUncorrErrStatusOff;                            // 0x104 : VF_UNCORR_ERR_STATUS_OFF / VF_UNCORR_ERR_STATUS_OFF
    VfUncorrErrMaskOff_t vfUncorrErrMaskOff;                                // 0x108 : VF_UNCORR_ERR_MASK_OFF / VF_UNCORR_ERR_MASK_OFF
    VfUncorrErrSevOff_t vfUncorrErrSevOff;                                  // 0x10C : VF_UNCORR_ERR_SEV_OFF / VF_UNCORR_ERR_SEV_OFF
    VfCorrErrStatusOff_t vfCorrErrStatusOff;                                // 0x110 : VF_CORR_ERR_STATUS_OFF / VF_CORR_ERR_STATUS_OFF
    VfCorrErrMaskOff_t vfCorrErrMaskOff;                                    // 0x114 : VF_CORR_ERR_MASK_OFF / VF_CORR_ERR_MASK_OFF
    VfAdvErrCapCtrlOff_t vfAdvErrCapCtrlOff;                                // 0x118 : VF_ADV_ERR_CAP_CTRL_OFF / VF_ADV_ERR_CAP_CTRL_OFF
    VfHdrLog0Off_t vfHdrLog0Off[4];                                         // 0x11C : VF_HDR_LOG_0_OFF / VF_HDR_LOG_0_OFF
    uint8_t rsvd12c[12];                                                    // 0x12C : rsvd_12c / rsvd_12c
    VfTlpPrefixLog1Off_t vfTlpPrefixLog1Off[4];                             // 0x138 : VF_TLP_PREFIX_LOG_1_OFF / VF_TLP_PREFIX_LOG_1_OFF
    VfAriBase_t vfAriBase;                                                  // 0x148 : VF_ARI_BASE / VF_ARI_BASE
    VfCap_t vfCap;                                                          // 0x14C : VF_CAP_REG / VF_CAP_REG
    uint8_t rsvd150[8];                                                     // 0x150 : rsvd_150 / rsvd_150
    VfLnrExtCapHdrOff_t vfLnrExtCapHdrOff;                                  // 0x158 : VF_LNR_EXT_CAP_HDR_OFF / VF_LNR_EXT_CAP_HDR_OFF
    VfLnrCapControlOff_t vfLnrCapControlOff;                                // 0x15C : VF_LNR_CAP_CONTROL_OFF / VF_LNR_CAP_CONTROL_OFF
} PcieVfX4_t;

COMPILE_ASSERT(offsetof(PcieVfX4_t,vfDeviceIdVendorId)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfStatusCommand)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfClassCodeRevisionId)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfBistHeaderTypeLatencyCacheLineSize)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfCardbusCisPtrCardbusCisPointer)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfSubsystemIdSubsystemVendorId)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfPciCapPtr)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMaxLatencyMinGrantIntrPinIntrLine)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfPciMsiCapIdNextCtrl)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsiCapOff04h)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsiCapOff08h)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsiCapOff0ch)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsiCapOff10hPciMsiCapOff10h)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsiCapOff14hPciMsiCapOff14h)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfPcieCapIdPcieNextCapPtrPcieCap)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfDeviceCapabilities)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfDeviceControlDeviceStatus)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLinkCapabilities)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLinkControlLinkStatus)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfDeviceCapabilities2)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfDeviceControl2DeviceStatus2)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLinkCapabilities2)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLinkControl2LinkStatus2)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfPciMsixCapIdNextCtrl)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsixTableOffset)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfMsixPbaOffset)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfAerExtCapHdrOff)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfUncorrErrStatusOff)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfUncorrErrMaskOff)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfUncorrErrSevOff)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfCorrErrStatusOff)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfCorrErrMaskOff)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfAdvErrCapCtrlOff)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfAriBase)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfCap)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLnrExtCapHdrOff)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(PcieVfX4_t,vfLnrCapControlOff)==0x15C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PcieVfX4_t rPcieVfX4; ///< 0x10002000
