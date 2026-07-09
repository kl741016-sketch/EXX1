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
//! @brief pcie_registers_pf_x4 Registers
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
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVDP_0
        uint32_t SRIOV_VF_BAR0_TYPE          :2;      ///<BIT [2:1] SRIOV_VF_BAR0_TYPE
        uint32_t SRIOV_VF_BAR0_PREFETCH      :1;      ///<BIT [3] SRIOV_VF_BAR0_PREFETCH
        uint32_t SRIOV_VF_BAR0_START         :28;     ///<BIT [31:4] SRIOV_VF_BAR0_START
    } b;
} SriovBar0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSP_16G_TX_PRESET0          :4;      ///<BIT [3:0] DSP_16G_TX_PRESET0
        uint32_t USP_16G_TX_PRESET0          :4;      ///<BIT [7:4] USP_16G_TX_PRESET0
        uint32_t DSP_16G_TX_PRESET1          :4;      ///<BIT [11:8] DSP_16G_TX_PRESET1
        uint32_t USP_16G_TX_PRESET1          :4;      ///<BIT [15:12] USP_16G_TX_PRESET1
        uint32_t DSP_16G_TX_PRESET2          :4;      ///<BIT [19:16] DSP_16G_TX_PRESET2
        uint32_t USP_16G_TX_PRESET2          :4;      ///<BIT [23:20] USP_16G_TX_PRESET2
        uint32_t DSP_16G_TX_PRESET3          :4;      ///<BIT [27:24] DSP_16G_TX_PRESET3
        uint32_t USP_16G_TX_PRESET3          :4;      ///<BIT [31:28] USP_16G_TX_PRESET3
    } b;
} PciePfX4Pl16gCapOff20h_t;

/// @brief 0x168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARI_PCIE_EXTENDED_CAP_ID    :16;     ///<BIT [15:0] ARI_PCIE_EXTENDED_CAP_ID
        uint32_t ARI_CAP_VERSION             :4;      ///<BIT [19:16] ARI_CAP_VERSION
        uint32_t ARI_NEXT_OFFSET             :12;     ///<BIT [31:20] ARI_NEXT_OFFSET
    } b;
} AriBase_t;

/// @brief 0x16C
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
} Cap_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LANE_ERR_STATUS             :4;      ///<BIT [3:0] LANE_ERR_STATUS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVDP_LANE_ERR_STATUS
    } b;
} PciePfX4LaneErrStatus_t;

/// @brief 0x188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSP_TX_PRESET2              :4;      ///<BIT [3:0] DSP_TX_PRESET2
        uint32_t DSP_RX_PRESET_HINT2         :3;      ///<BIT [6:4] DSP_RX_PRESET_HINT2
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t USP_TX_PRESET2              :4;      ///<BIT [11:8] USP_TX_PRESET2
        uint32_t USP_RX_PRESET_HINT2         :3;      ///<BIT [14:12] USP_RX_PRESET_HINT2
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVDP_15
        uint32_t DSP_TX_PRESET3              :4;      ///<BIT [19:16] DSP_TX_PRESET3
        uint32_t DSP_RX_PRESET_HINT3         :3;      ///<BIT [22:20] DSP_RX_PRESET_HINT3
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t USP_TX_PRESET3              :4;      ///<BIT [27:24] USP_TX_PRESET3
        uint32_t USP_RX_PRESET_HINT3         :3;      ///<BIT [30:28] USP_RX_PRESET_HINT3
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} SpcieCapOff10h_t;

/// @brief 0x1A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LC_DPAR_STATUS              :4;      ///<BIT [3:0] LC_DPAR_STATUS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVDP_LC_DPAR_STATUS
    } b;
} PciePfX4Pl16gLcDparStatus_t;

/// @brief 0x1AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_RETIMER_DPAR_STATUS   :4;      ///<BIT [3:0] FIRST_RETIMER_DPAR_STATUS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVDP_FIRST_RETIMER_DPAR_STATUS
    } b;
} PciePfX4Pl16gFirstRetimerDparStatus_t;

/// @brief 0x1B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SECOND_RETIMER_DPAR_STATUS  :4;      ///<BIT [3:0] SECOND_RETIMER_DPAR_STATUS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVDP_SECOND_RETIMER_DPAR_STATUS
    } b;
} PciePfX4Pl16gSecondRetimerDparStatus_t;

/// @brief 0x1CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RECEIVER_NUMBER             :3;      ///<BIT [2:0] RECEIVER_NUMBER
        uint32_t MARGIN_TYPE                 :3;      ///<BIT [5:3] MARGIN_TYPE
        uint32_t USAGE_MODEL                 :1;      ///<BIT [6] USAGE_MODEL
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t MARGIN_PAYLOAD              :8;      ///<BIT [15:8] MARGIN_PAYLOAD
        uint32_t RECEIVER_NUMBER_STATUS      :3;      ///<BIT [18:16] RECEIVER_NUMBER_STATUS
        uint32_t MARGIN_TYPE_STATUS          :3;      ///<BIT [21:19] MARGIN_TYPE_STATUS
        uint32_t USAGE_MODEL_STATUS          :1;      ///<BIT [22] USAGE_MODEL_STATUS
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t MARGIN_PAYLOAD_STATUS       :8;      ///<BIT [31:24] MARGIN_PAYLOAD_STATUS
    } b;
} MarginLaneCntrlStatus_t;

/// @brief 0x1F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_PCIE_EXTENDED_CAP_ID  :16;     ///<BIT [15:0] SRIOV_PCIE_EXTENDED_CAP_ID
        uint32_t SRIOV_CAP_VERSION           :4;      ///<BIT [19:16] SRIOV_CAP_VERSION
        uint32_t SRIOV_NEXT_OFFSET           :12;     ///<BIT [31:20] SRIOV_NEXT_OFFSET
    } b;
} SriovBase_t;

/// @brief 0x1FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_VF_MIGRATION_CAP      :1;      ///<BIT [0] SRIOV_VF_MIGRATION_CAP
        uint32_t RSVD_1                      :1;      ///<BIT [1] SRIOV_ARI_CAP_HIER_PRESERVED
        uint32_t SRIOV_VF_10BIT_TAG_REQ_CAP  :1;      ///<BIT [2] SRIOV_VF_10BIT_TAG_REQ_CAP
        uint32_t RSVD_3_20                   :18;     ///<BIT [20:3] RSVDP_3
        uint32_t SRIOV_VF_MIGRATION_INT_MSG_NUM :10;     ///<BIT [30:21] SRIOV_VF_MIGRATION_INT_MSG_NUM
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} Capabilities_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_VF_ENABLE             :1;      ///<BIT [0] SRIOV_VF_ENABLE
        uint32_t SRIOV_VF_MIGRATION_ENABLE   :1;      ///<BIT [1] SRIOV_VF_MIGRATION_ENABLE
        uint32_t SRIOV_VF_MIGRATION_INT_ENABLE :1;      ///<BIT [2] SRIOV_VF_MIGRATION_INT_ENABLE
        uint32_t SRIOV_VF_MSE                :1;      ///<BIT [3] SRIOV_VF_MSE
        uint32_t SRIOV_ARI_CAPABLE_HIER      :1;      ///<BIT [4] SRIOV_ARI_CAPABLE_HIER
        uint32_t SRIOV_VF_10BIT_TAG_REQ_ENABLE :1;      ///<BIT [5] SRIOV_VF_10BIT_TAG_REQ_ENABLE
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVDP_6
    } b;
} StatusControl_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_INITIAL_VFS           :16;     ///<BIT [15:0] SRIOV_INITIAL_VFS
        uint32_t SRIOV_TOTAL_VFS             :16;     ///<BIT [31:16] SRIOV_TOTAL_VFS
    } b;
} TotalVfsInitialVfs_t;

/// @brief 0x208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_NUM_VFS               :16;     ///<BIT [15:0] SRIOV_NUM_VFS
        uint32_t SRIOV_FDL                   :8;      ///<BIT [23:16] SRIOV_FDL
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} SriovNumVfs_t;

/// @brief 0x20C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_VF_OFFSET             :16;     ///<BIT [15:0] SRIOV_VF_OFFSET
        uint32_t SRIOV_VF_STRIDE             :16;     ///<BIT [31:16] SRIOV_VF_STRIDE
    } b;
} SriovVfOffsetPosition_t;

/// @brief 0x210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] RSVDP_0
        uint32_t SRIOV_VF_DEVICE_ID          :16;     ///<BIT [31:16] SRIOV_VF_DEVICE_ID
    } b;
} VfDeviceId_t;

/// @brief 0x234
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SRIOV_VF_MIGRATION_STATE_BIR :3;      ///<BIT [2:0] SRIOV_VF_MIGRATION_STATE_BIR
        uint32_t SRIOV_VF_MIGRATION_STATE_OFFSET :29;     ///<BIT [31:3] SRIOV_VF_MIGRATION_STATE_OFFSET
    } b;
} VfMigrationStateArray_t;

/// @brief 0x81C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TARGET_MAP_PF               :6;      ///<BIT [5:0] TARGET_MAP_PF
        uint32_t TARGET_MAP_ROM              :1;      ///<BIT [6] TARGET_MAP_ROM
        uint32_t TARGET_MAP_VF               :6;      ///<BIT [12:7] TARGET_MAP_VF
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] TARGET_MAP_RESERVED_13_15
        uint32_t TARGET_MAP_INDEX            :5;      ///<BIT [20:16] TARGET_MAP_INDEX
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] TARGET_MAP_RESERVED_21_31
    } b;
} PciePfX4TrgtMapCtrlOff_t;

typedef struct
{
    PciePfX2DeviceIdVendorId_t pciePfX4DeviceIdVendorId;                    // 0x0 : DEVICE_ID_VENDOR_ID_REG / DEVICE_ID_VENDOR_ID_REG
    PciePfX2StatusCommand_t pciePfX4StatusCommand;                          // 0x4 : STATUS_COMMAND_REG / STATUS_COMMAND_REG
    PciePfX2ClassCodeRevisionId_t pciePfX4ClassCodeRevisionId;              // 0x8 : CLASS_CODE_REVISION_ID / CLASS_CODE_REVISION_ID
    PciePfX2BistHeaderTypeLatencyCacheLineSize_t pciePfX4BistHeaderTypeLatencyCacheLineSize;// 0xC : BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG / BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG
    PciePfX2Bar0_t pciePfX4Bar0[6];                                         // 0x10 : BAR0_REG / BAR0_REG
    uint32_t pciePfX4CardbusCisPtrCardbusCisPointer;                        // 0x28 : CARDBUS_CIS_PTR_REG / CARDBUS_CIS_PTR_REG
    PciePfX2SubsystemIdSubsystemVendorId_t pciePfX4SubsystemIdSubsystemVendorId;// 0x2C : SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG / SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG
    PciePfX2ExpRomBaseAddr_t pciePfX4ExpRomBaseAddr;                        // 0x30 : EXP_ROM_BASE_ADDR_REG / EXP_ROM_BASE_ADDR_REG
    PciePfX2PciCapPtr_t pciePfX4PciCapPtr;                                  // 0x34 : PCI_CAP_PTR_REG / PCI_CAP_PTR_REG
    uint8_t rsvd38[4];                                                      // 0x38 : rsvd_38 / rsvd_38
    PciePfX2MaxLatencyMinGrantIntrPinIntrLine_t pciePfX4MaxLatencyMinGrantIntrPinIntrLine;// 0x3C : MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG / MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG
    PciePfX2CapIdNxtPtr_t pciePfX4CapIdNxtPtr;                              // 0x40 : CAP_ID_NXT_PTR_REG / CAP_ID_NXT_PTR_REG
    PciePfX2ConStatus_t pciePfX4ConStatus;                                  // 0x44 : CON_STATUS_REG / CON_STATUS_REG
    uint8_t rsvd48[8];                                                      // 0x48 : rsvd_48 / rsvd_48
    PciePfX2PciMsiCapIdNextCtrl_t pciePfX4PciMsiCapIdNextCtrl;              // 0x50 : PCI_MSI_CAP_ID_NEXT_CTRL_REG / PCI_MSI_CAP_ID_NEXT_CTRL_REG
    PciePfX2MsiCapOff04h_t pciePfX4MsiCapOff04h;                            // 0x54 : MSI_CAP_OFF_04H_REG / MSI_CAP_OFF_04H_REG
    PciePfX2MsiCapOff08h_t pciePfX4MsiCapOff08h;                            // 0x58 : MSI_CAP_OFF_08H_REG / MSI_CAP_OFF_08H_REG
    PciePfX2MsiCapOff0ch_t pciePfX4MsiCapOff0ch;                            // 0x5C : MSI_CAP_OFF_0CH_REG / MSI_CAP_OFF_0CH_REG
    uint32_t msiCapOff10hPciMsiCapOff10h;                                   // 0x60 : MSI_CAP_OFF_10H_REG / MSI_CAP_OFF_10H_REG
    uint32_t msiCapOff14hPciMsiCapOff14h;                                   // 0x64 : MSI_CAP_OFF_14H_REG / MSI_CAP_OFF_14H_REG
    uint8_t rsvd68[8];                                                      // 0x68 : rsvd_68 / rsvd_68
    PciePfX2PcieCapIdPcieNextCapPtrPcieCap_t pciePfX4PcieCapIdPcieNextCapPtrPcieCap;// 0x70 : PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG / PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG
    PciePfX2DeviceCapabilities_t pciePfX4DeviceCapabilities;                // 0x74 : DEVICE_CAPABILITIES_REG / DEVICE_CAPABILITIES_REG
    PciePfX2DeviceControlDeviceStatus_t pciePfX4DeviceControlDeviceStatus;  // 0x78 : DEVICE_CONTROL_DEVICE_STATUS / DEVICE_CONTROL_DEVICE_STATUS
    PciePfX2LinkCapabilities_t pciePfX4LinkCapabilities;                    // 0x7C : LINK_CAPABILITIES_REG / LINK_CAPABILITIES_REG
    PciePfX2LinkControlLinkStatus_t pciePfX4LinkControlLinkStatus;          // 0x80 : LINK_CONTROL_LINK_STATUS_REG / LINK_CONTROL_LINK_STATUS_REG
    uint8_t rsvd84[16];                                                     // 0x84 : rsvd_84 / rsvd_84
    PciePfX2DeviceCapabilities2_t pciePfX4DeviceCapabilities2;              // 0x94 : DEVICE_CAPABILITIES2_REG / DEVICE_CAPABILITIES2_REG
    PciePfX2DeviceControl2DeviceStatus2_t pciePfX4DeviceControl2DeviceStatus2;// 0x98 : DEVICE_CONTROL2_DEVICE_STATUS2_REG / DEVICE_CONTROL2_DEVICE_STATUS2_REG
    PciePfX2LinkCapabilities2_t pciePfX4LinkCapabilities2;                  // 0x9C : LINK_CAPABILITIES2_REG / LINK_CAPABILITIES2_REG
    PciePfX2LinkControl2LinkStatus2_t pciePfX4LinkControl2LinkStatus2;      // 0xA0 : LINK_CONTROL2_LINK_STATUS2_REG / LINK_CONTROL2_LINK_STATUS2_REG
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    PciePfX2PciMsixCapIdNextCtrl_t pciePfX4PciMsixCapIdNextCtrl;            // 0xB0 : PCI_MSIX_CAP_ID_NEXT_CTRL_REG / PCI_MSIX_CAP_ID_NEXT_CTRL_REG
    PciePfX2MsixTableOffset_t pciePfX4MsixTableOffset;                      // 0xB4 : MSIX_TABLE_OFFSET_REG / MSIX_TABLE_OFFSET_REG
    PciePfX2MsixPbaOffset_t pciePfX4MsixPbaOffset;                          // 0xB8 : MSIX_PBA_OFFSET_REG / MSIX_PBA_OFFSET_REG
    uint8_t rsvdBc[20];                                                     // 0xBC : rsvd_bc / rsvd_bc
    PciePfX2VpdBase_t pciePfX4VpdBase;                                      // 0xD0 : VPD_BASE / VPD_BASE
    uint32_t pciePfX4DataVpdData;                                           // 0xD4 : DATA_REG / DATA_REG
    uint8_t rsvdD8[40];                                                     // 0xD8 : rsvd_d8 / rsvd_d8
    PciePfX2AerExtCapHdrOff_t pciePfX4AerExtCapHdrOff;                      // 0x100 : AER_EXT_CAP_HDR_OFF / AER_EXT_CAP_HDR_OFF
    PciePfX2UncorrErrStatusOff_t pciePfX4UncorrErrStatusOff;                // 0x104 : UNCORR_ERR_STATUS_OFF / UNCORR_ERR_STATUS_OFF
    PciePfX2UncorrErrMaskOff_t pciePfX4UncorrErrMaskOff;                    // 0x108 : UNCORR_ERR_MASK_OFF / UNCORR_ERR_MASK_OFF
    PciePfX2UncorrErrSevOff_t pciePfX4UncorrErrSevOff;                      // 0x10C : UNCORR_ERR_SEV_OFF / UNCORR_ERR_SEV_OFF
    PciePfX2CorrErrStatusOff_t pciePfX4CorrErrStatusOff;                    // 0x110 : CORR_ERR_STATUS_OFF / CORR_ERR_STATUS_OFF
    PciePfX2CorrErrMaskOff_t pciePfX4CorrErrMaskOff;                        // 0x114 : CORR_ERR_MASK_OFF / CORR_ERR_MASK_OFF
    PciePfX2AdvErrCapCtrlOff_t pciePfX4AdvErrCapCtrlOff;                    // 0x118 : ADV_ERR_CAP_CTRL_OFF / ADV_ERR_CAP_CTRL_OFF
    PciePfX2HdrLog0Off_t pciePfX4HdrLog0Off[4];                             // 0x11C : HDR_LOG_0_OFF / HDR_LOG_0_OFF
    uint8_t rsvd12c[12];                                                    // 0x12C : rsvd_12c / rsvd_12c
    PciePfX2TlpPrefixLog1Off_t pciePfX4TlpPrefixLog1Off[4];                 // 0x138 : TLP_PREFIX_LOG_1_OFF / TLP_PREFIX_LOG_1_OFF
    PciePfX2SnBase_t pciePfX4SnBase;                                        // 0x148 : SN_BASE / SN_BASE
    uint32_t pciePfX4SerNumDw1SnSerNumReg1Dw;                               // 0x14C : SER_NUM_REG_DW_1 / SER_NUM_REG_DW_1
    uint32_t pciePfX4SerNumDw2SnSerNumReg2Dw;                               // 0x150 : SER_NUM_REG_DW_2 / SER_NUM_REG_DW_2
    uint8_t rsvd154[4];                                                     // 0x154 : rsvd_154 / rsvd_154
    PciePfX2PbBase_t pciePfX4PbBase;                                        // 0x158 : PB_BASE / PB_BASE
    PciePfX2PbDataSelect_t pciePfX4PbDataSelect;                            // 0x15C : PB_DATA_SELECT / PB_DATA_SELECT
    PciePfX2DataPb_t pciePfX4DataPb;                                        // 0x160 : DATA_REG_PB / DATA_REG_PB
    PciePfX2CapPb_t pciePfX4CapPb;                                          // 0x164 : CAP_REG_PB / CAP_REG_PB
    AriBase_t ariBase;                                                      // 0x168 : ARI_BASE / ARI_BASE
    Cap_t cap;                                                              // 0x16C : CAP_REG / CAP_REG
    uint8_t rsvd170[8];                                                     // 0x170 : rsvd_170 / rsvd_170
    PciePfX2SpcieCapHeader_t pciePfX4SpcieCapHeader;                        // 0x178 : SPCIE_CAP_HEADER_REG / SPCIE_CAP_HEADER_REG
    PciePfX2LinkControl3_t pciePfX4LinkControl3;                            // 0x17C : LINK_CONTROL3_REG / LINK_CONTROL3_REG
    PciePfX4LaneErrStatus_t pciePfX4LaneErrStatus;                          // 0x180 : LANE_ERR_STATUS_REG / LANE_ERR_STATUS_REG
    PciePfX2SpcieCapOff0ch_t pciePfX4SpcieCapOff0ch;                        // 0x184 : SPCIE_CAP_OFF_0CH_REG / SPCIE_CAP_OFF_0CH_REG
    SpcieCapOff10h_t spcieCapOff10h;                                        // 0x188 : SPCIE_CAP_OFF_10H_REG / SPCIE_CAP_OFF_10H_REG
    uint8_t rsvd18c[12];                                                    // 0x18C : rsvd_18c / rsvd_18c
    PciePfX2Pl16gExtCapHdr_t pciePfX4Pl16gExtCapHdr;                        // 0x198 : PL16G_EXT_CAP_HDR_REG / PL16G_EXT_CAP_HDR_REG
    uint32_t pciePfX4Pl16gCapability;                                       // 0x19C : PL16G_CAPABILITY_REG / PL16G_CAPABILITY_REG
    uint32_t pciePfX4Pl16gControl;                                          // 0x1A0 : PL16G_CONTROL_REG / PL16G_CONTROL_REG
    PciePfX2Pl16gStatus_t pciePfX4Pl16gStatus;                              // 0x1A4 : PL16G_STATUS_REG / PL16G_STATUS_REG
    PciePfX4Pl16gLcDparStatus_t pciePfX4Pl16gLcDparStatus;                  // 0x1A8 : PL16G_LC_DPAR_STATUS_REG / PL16G_LC_DPAR_STATUS_REG
    PciePfX4Pl16gFirstRetimerDparStatus_t pciePfX4Pl16gFirstRetimerDparStatus;// 0x1AC : PL16G_FIRST_RETIMER_DPAR_STATUS_REG / PL16G_FIRST_RETIMER_DPAR_STATUS_REG
    PciePfX4Pl16gSecondRetimerDparStatus_t pciePfX4Pl16gSecondRetimerDparStatus;// 0x1B0 : PL16G_SECOND_RETIMER_DPAR_STATUS_REG / PL16G_SECOND_RETIMER_DPAR_STATUS_REG
    uint8_t rsvd1b4[4];                                                     // 0x1B4 : rsvd_1b4 / rsvd_1b4
    PciePfX4Pl16gCapOff20h_t pciePfX4Pl16gCapOff20h;                        // 0x1B8 : PL16G_CAP_OFF_20H_REG / PL16G_CAP_OFF_20H_REG
    PciePfX2MarginExtCapHdr_t pciePfX4MarginExtCapHdr;                      // 0x1BC : MARGIN_EXT_CAP_HDR_REG / MARGIN_EXT_CAP_HDR_REG
    PciePfX2MarginPortCapabilitiesStatus_t pciePfX4MarginPortCapabilitiesStatus;// 0x1C0 : MARGIN_PORT_CAPABILITIES_STATUS_REG / MARGIN_PORT_CAPABILITIES_STATUS_REG
    PciePfX2MarginLaneCntrlStatus_t pciePfX4MarginLaneCntrlStatus[2];       // 0x1C4 : MARGIN_LANE_CNTRL_STATUS0_REG / MARGIN_LANE_CNTRL_STATUS0_REG
    MarginLaneCntrlStatus_t marginLaneCntrlStatus[2];                       // 0x1CC : MARGIN_LANE_CNTRL_STATUS2_REG / MARGIN_LANE_CNTRL_STATUS2_REG
    PciePfX2Pl16gExtCapHdr_t pciePfX4Pl32gExtCapHdr;                        // 0x1D4 : PL32G_EXT_CAP_HDR_REG / PL32G_EXT_CAP_HDR_REG
    PciePfX2Pl32gCapability_t pciePfX4Pl32gCapability;                      // 0x1D8 : PL32G_CAPABILITY_REG / PL32G_CAPABILITY_REG
    PciePfX2Pl32gControl_t pciePfX4Pl32gControl;                            // 0x1DC : PL32G_CONTROL_REG / PL32G_CONTROL_REG
    PciePfX2Pl32gStatus_t pciePfX4Pl32gStatus;                              // 0x1E0 : PL32G_STATUS_REG / PL32G_STATUS_REG
    PciePfX2Pl32gRcvdModTsData1_t pciePfX4Pl32gRcvdModTsData1;              // 0x1E4 : PL32G_RCVD_MOD_TS_DATA1_REG / PL32G_RCVD_MOD_TS_DATA1_REG
    PciePfX2Pl32gRcvdModTsData2_t pciePfX4Pl32gRcvdModTsData2;              // 0x1E8 : PL32G_RCVD_MOD_TS_DATA2_REG / PL32G_RCVD_MOD_TS_DATA2_REG
    PciePfX2Pl32gTxModTsData1_t pciePfX4Pl32gTxModTsData1;                  // 0x1EC : PL32G_TX_MOD_TS_DATA1_REG / PL32G_TX_MOD_TS_DATA1_REG
    PciePfX2Pl32gTxModTsData2_t pciePfX4Pl32gTxModTsData2;                  // 0x1F0 : PL32G_TX_MOD_TS_DATA2_REG / PL32G_TX_MOD_TS_DATA2_REG
    PciePfX4Pl16gCapOff20h_t pciePfX4Pl32gCapOff20h;                        // 0x1F4 : PL32G_CAP_OFF_20H_REG / PL32G_CAP_OFF_20H_REG
    SriovBase_t sriovBase;                                                  // 0x1F8 : SRIOV_BASE_REG / SRIOV_BASE_REG
    Capabilities_t capabilities;                                            // 0x1FC : CAPABILITIES_REG / CAPABILITIES_REG
    StatusControl_t statusControl;                                          // 0x200 : STATUS_CONTROL_REG / STATUS_CONTROL_REG
    TotalVfsInitialVfs_t totalVfsInitialVfs;                                // 0x204 : TOTAL_VFS_INITIAL_VFS_REG / TOTAL_VFS_INITIAL_VFS_REG
    SriovNumVfs_t sriovNumVfs;                                              // 0x208 : SRIOV_NUM_VFS / SRIOV_NUM_VFS
    SriovVfOffsetPosition_t sriovVfOffsetPosition;                          // 0x20C : SRIOV_VF_OFFSET_POSITION / SRIOV_VF_OFFSET_POSITION
    VfDeviceId_t vfDeviceId;                                                // 0x210 : VF_DEVICE_ID_REG / VF_DEVICE_ID_REG
    uint32_t supPageSizesSriovSupPageSize;                                  // 0x214 : SUP_PAGE_SIZES_REG / SUP_PAGE_SIZES_REG
    uint32_t systemPageSize;                                                // 0x218 : SYSTEM_PAGE_SIZE_REG / SYSTEM_PAGE_SIZE_REG
    SriovBar0_t sriovBar0[6];                                               // 0x21C : SRIOV_BAR0_REG / SRIOV_BAR0_REG
    VfMigrationStateArray_t vfMigrationStateArray;                          // 0x234 : VF_MIGRATION_STATE_ARRAY_REG / VF_MIGRATION_STATE_ARRAY_REG
    PciePfX2TphExtCapHdr_t pciePfX4TphExtCapHdr;                            // 0x238 : TPH_EXT_CAP_HDR_REG / TPH_EXT_CAP_HDR_REG
    PciePfX2TphReqCap_t pciePfX4TphReqCap;                                  // 0x23C : TPH_REQ_CAP_REG_REG / TPH_REQ_CAP_REG_REG
    PciePfX2TphReqControl_t pciePfX4TphReqControl;                          // 0x240 : TPH_REQ_CONTROL_REG_REG / TPH_REQ_CONTROL_REG_REG
    PciePfX2TphStTable0_t pciePfX4TphStTable0;                              // 0x244 : TPH_ST_TABLE_REG_0 / TPH_ST_TABLE_REG_0
    uint8_t rsvd248[124];                                                   // 0x248 : rsvd_248 / rsvd_248
    PciePfX2LtrCapHdr_t pciePfX4LtrCapHdr;                                  // 0x2C4 : LTR_CAP_HDR_REG / LTR_CAP_HDR_REG
    PciePfX2LtrLatency_t pciePfX4LtrLatency;                                // 0x2C8 : LTR_LATENCY_REG / LTR_LATENCY_REG
    PciePfX2L1subCapHeader_t pciePfX4L1subCapHeader;                        // 0x2CC : L1SUB_CAP_HEADER_REG / L1SUB_CAP_HEADER_REG
    PciePfX2L1subCapability_t pciePfX4L1subCapability;                      // 0x2D0 : L1SUB_CAPABILITY_REG / L1SUB_CAPABILITY_REG
    PciePfX2L1subControl1_t pciePfX4L1subControl1;                          // 0x2D4 : L1SUB_CONTROL1_REG / L1SUB_CONTROL1_REG
    PciePfX2L1subControl2_t pciePfX4L1subControl2;                          // 0x2D8 : L1SUB_CONTROL2_REG / L1SUB_CONTROL2_REG
    PciePfX2DpaExtCapHdr_t pciePfX4DpaExtCapHdr;                            // 0x2DC : DPA_EXT_CAP_HDR_REG / DPA_EXT_CAP_HDR_REG
    PciePfX2DpaCap_t pciePfX4DpaCap;                                        // 0x2E0 : DPA_CAP_REG / DPA_CAP_REG
    uint32_t pciePfX4DpaLatIndX1Indicator1;                                 // 0x2E4 : DPA_LAT_IND_REG / DPA_LAT_IND_REG
    PciePfX2DpaStatusCntrl_t pciePfX4DpaStatusCntrl;                        // 0x2E8 : DPA_STATUS_CNTRL_REG / DPA_STATUS_CNTRL_REG
    PciePfX2DpaPwrAllocArray0_t pciePfX4DpaPwrAllocArray0[8];               // 0x2EC : DPA_PWR_ALLOC_ARRAY0 / DPA_PWR_ALLOC_ARRAY0
    PciePfX2LnrExtCapHdrOff_t pciePfX4LnrExtCapHdrOff;                      // 0x30C : LNR_EXT_CAP_HDR_OFF / LNR_EXT_CAP_HDR_OFF
    PciePfX2LnrCapControlOff_t pciePfX4LnrCapControlOff;                    // 0x310 : LNR_CAP_CONTROL_OFF / LNR_CAP_CONTROL_OFF
    PciePfX2RasDesCapHeader_t pciePfX4RasDesCapHeader;                      // 0x314 : RAS_DES_CAP_HEADER_REG / RAS_DES_CAP_HEADER_REG
    PciePfX2VendorSpecificHeader_t pciePfX4VendorSpecificHeader;            // 0x318 : VENDOR_SPECIFIC_HEADER_REG / VENDOR_SPECIFIC_HEADER_REG
    PciePfX2EventCounterControl_t pciePfX4EventCounterControl;              // 0x31C : EVENT_COUNTER_CONTROL_REG / EVENT_COUNTER_CONTROL_REG
    uint32_t pciePfX4EventCounterDataEventCounterData;                      // 0x320 : EVENT_COUNTER_DATA_REG / EVENT_COUNTER_DATA_REG
    PciePfX2TimeBasedAnalysisControl_t pciePfX4TimeBasedAnalysisControl;    // 0x324 : TIME_BASED_ANALYSIS_CONTROL_REG / TIME_BASED_ANALYSIS_CONTROL_REG
    uint32_t pciePfX4TimeBasedAnalysisDataTimeBasedAnalysisData;            // 0x328 : TIME_BASED_ANALYSIS_DATA_REG / TIME_BASED_ANALYSIS_DATA_REG
    uint32_t pciePfX4TimeBasedAnalysisData6332TimeBasedAnalysisData6332;    // 0x32C : TIME_BASED_ANALYSIS_DATA_63_32_REG / TIME_BASED_ANALYSIS_DATA_63_32_REG
    uint8_t rsvd330[20];                                                    // 0x330 : rsvd_330 / rsvd_330
    PciePfX2EinjEnable_t pciePfX4EinjEnable;                                // 0x344 : EINJ_ENABLE_REG / EINJ_ENABLE_REG
    PciePfX2Einj0Crc_t pciePfX4Einj0Crc;                                    // 0x348 : EINJ0_CRC_REG / EINJ0_CRC_REG
    PciePfX2Einj1Seqnum_t pciePfX4Einj1Seqnum;                              // 0x34C : EINJ1_SEQNUM_REG / EINJ1_SEQNUM_REG
    PciePfX2Einj2Dllp_t pciePfX4Einj2Dllp;                                  // 0x350 : EINJ2_DLLP_REG / EINJ2_DLLP_REG
    PciePfX2Einj3Symbol_t pciePfX4Einj3Symbol;                              // 0x354 : EINJ3_SYMBOL_REG / EINJ3_SYMBOL_REG
    PciePfX2Einj4Fc_t pciePfX4Einj4Fc;                                      // 0x358 : EINJ4_FC_REG / EINJ4_FC_REG
    PciePfX2Einj5SpTlp_t pciePfX4Einj5SpTlp;                                // 0x35C : EINJ5_SP_TLP_REG / EINJ5_SP_TLP_REG
    uint32_t pciePfX4Einj6ComparePointH0Einj6ComparePointH0;                // 0x360 : EINJ6_COMPARE_POINT_H0_REG / EINJ6_COMPARE_POINT_H0_REG
    uint32_t pciePfX4Einj6ComparePointH1Einj6ComparePointH1;                // 0x364 : EINJ6_COMPARE_POINT_H1_REG / EINJ6_COMPARE_POINT_H1_REG
    uint32_t pciePfX4Einj6ComparePointH2Einj6ComparePointH2;                // 0x368 : EINJ6_COMPARE_POINT_H2_REG / EINJ6_COMPARE_POINT_H2_REG
    uint32_t pciePfX4Einj6ComparePointH3Einj6ComparePointH3;                // 0x36C : EINJ6_COMPARE_POINT_H3_REG / EINJ6_COMPARE_POINT_H3_REG
    uint32_t pciePfX4Einj6CompareValueH0Einj6CompareValueH0;                // 0x370 : EINJ6_COMPARE_VALUE_H0_REG / EINJ6_COMPARE_VALUE_H0_REG
    uint32_t pciePfX4Einj6CompareValueH1Einj6CompareValueH1;                // 0x374 : EINJ6_COMPARE_VALUE_H1_REG / EINJ6_COMPARE_VALUE_H1_REG
    uint32_t pciePfX4Einj6CompareValueH2Einj6CompareValueH2;                // 0x378 : EINJ6_COMPARE_VALUE_H2_REG / EINJ6_COMPARE_VALUE_H2_REG
    uint32_t pciePfX4Einj6CompareValueH3Einj6CompareValueH3;                // 0x37C : EINJ6_COMPARE_VALUE_H3_REG / EINJ6_COMPARE_VALUE_H3_REG
    uint32_t pciePfX4Einj6ChangePointH0Einj6ChangePointH0;                  // 0x380 : EINJ6_CHANGE_POINT_H0_REG / EINJ6_CHANGE_POINT_H0_REG
    uint32_t pciePfX4Einj6ChangePointH1Einj6ChangePointH1;                  // 0x384 : EINJ6_CHANGE_POINT_H1_REG / EINJ6_CHANGE_POINT_H1_REG
    uint32_t pciePfX4Einj6ChangePointH2Einj6ChangePointH2;                  // 0x388 : EINJ6_CHANGE_POINT_H2_REG / EINJ6_CHANGE_POINT_H2_REG
    uint32_t pciePfX4Einj6ChangePointH3Einj6ChangePointH3;                  // 0x38C : EINJ6_CHANGE_POINT_H3_REG / EINJ6_CHANGE_POINT_H3_REG
    uint32_t pciePfX4Einj6ChangeValueH0Einj6ChangeValueH0;                  // 0x390 : EINJ6_CHANGE_VALUE_H0_REG / EINJ6_CHANGE_VALUE_H0_REG
    uint32_t pciePfX4Einj6ChangeValueH1Einj6ChangeValueH1;                  // 0x394 : EINJ6_CHANGE_VALUE_H1_REG / EINJ6_CHANGE_VALUE_H1_REG
    uint32_t pciePfX4Einj6ChangeValueH2Einj6ChangeValueH2;                  // 0x398 : EINJ6_CHANGE_VALUE_H2_REG / EINJ6_CHANGE_VALUE_H2_REG
    uint32_t pciePfX4Einj6ChangeValueH3Einj6ChangeValueH3;                  // 0x39C : EINJ6_CHANGE_VALUE_H3_REG / EINJ6_CHANGE_VALUE_H3_REG
    PciePfX2Einj6Tlp_t pciePfX4Einj6Tlp;                                    // 0x3A0 : EINJ6_TLP_REG / EINJ6_TLP_REG
    uint8_t rsvd3a4[16];                                                    // 0x3A4 : rsvd_3a4 / rsvd_3a4
    PciePfX2SdControl1_t pciePfX4SdControl1;                                // 0x3B4 : SD_CONTROL1_REG / SD_CONTROL1_REG
    PciePfX2SdControl2_t pciePfX4SdControl2;                                // 0x3B8 : SD_CONTROL2_REG / SD_CONTROL2_REG
    uint8_t rsvd3bc[8];                                                     // 0x3BC : rsvd_3bc / rsvd_3bc
    PciePfX2SdStatusL1lane_t pciePfX4SdStatusL1lane;                        // 0x3C4 : SD_STATUS_L1LANE_REG / SD_STATUS_L1LANE_REG
    PciePfX2SdStatusL1ltssm_t pciePfX4SdStatusL1ltssm;                      // 0x3C8 : SD_STATUS_L1LTSSM_REG / SD_STATUS_L1LTSSM_REG
    PciePfX2SdStatusPm_t pciePfX4SdStatusPm;                                // 0x3CC : SD_STATUS_PM_REG / SD_STATUS_PM_REG
    PciePfX2SdStatusL2_t pciePfX4SdStatusL2;                                // 0x3D0 : SD_STATUS_L2_REG / SD_STATUS_L2_REG
    PciePfX2SdStatusL3fc_t pciePfX4SdStatusL3fc;                            // 0x3D4 : SD_STATUS_L3FC_REG / SD_STATUS_L3FC_REG
    PciePfX2SdStatusL3_t pciePfX4SdStatusL3;                                // 0x3D8 : SD_STATUS_L3_REG / SD_STATUS_L3_REG
    uint8_t rsvd3dc[8];                                                     // 0x3DC : rsvd_3dc / rsvd_3dc
    PciePfX2SdEqControl1_t pciePfX4SdEqControl1;                            // 0x3E4 : SD_EQ_CONTROL1_REG / SD_EQ_CONTROL1_REG
    PciePfX2SdEqControl2_t pciePfX4SdEqControl2;                            // 0x3E8 : SD_EQ_CONTROL2_REG / SD_EQ_CONTROL2_REG
    PciePfX2SdEqControl3_t pciePfX4SdEqControl3;                            // 0x3EC : SD_EQ_CONTROL3_REG / SD_EQ_CONTROL3_REG
    uint8_t rsvd3f0[4];                                                     // 0x3F0 : rsvd_3f0 / rsvd_3f0
    PciePfX2SdEqStatus1_t pciePfX4SdEqStatus1;                              // 0x3F4 : SD_EQ_STATUS1_REG / SD_EQ_STATUS1_REG
    PciePfX2SdEqStatus2_t pciePfX4SdEqStatus2;                              // 0x3F8 : SD_EQ_STATUS2_REG / SD_EQ_STATUS2_REG
    PciePfX2SdEqStatus3_t pciePfX4SdEqStatus3;                              // 0x3FC : SD_EQ_STATUS3_REG / SD_EQ_STATUS3_REG
    uint8_t rsvd400[20];                                                    // 0x400 : rsvd_400 / rsvd_400
    PciePfX2RasdpExtCapHdrOff_t pciePfX4RasdpExtCapHdrOff;                  // 0x414 : RASDP_EXT_CAP_HDR_OFF / RASDP_EXT_CAP_HDR_OFF
    PciePfX2RasdpVendorSpecificHdrOff_t pciePfX4RasdpVendorSpecificHdrOff;  // 0x418 : RASDP_VENDOR_SPECIFIC_HDR_OFF / RASDP_VENDOR_SPECIFIC_HDR_OFF
    PciePfX2RasdpErrorProtCtrlOff_t pciePfX4RasdpErrorProtCtrlOff;          // 0x41C : RASDP_ERROR_PROT_CTRL_OFF / RASDP_ERROR_PROT_CTRL_OFF
    PciePfX2RasdpCorrCounterCtrlOff_t pciePfX4RasdpCorrCounterCtrlOff;      // 0x420 : RASDP_CORR_COUNTER_CTRL_OFF / RASDP_CORR_COUNTER_CTRL_OFF
    PciePfX2RasdpCorrCountReportOff_t pciePfX4RasdpCorrCountReportOff;      // 0x424 : RASDP_CORR_COUNT_REPORT_OFF / RASDP_CORR_COUNT_REPORT_OFF
    PciePfX2RasdpUncorrCounterCtrlOff_t pciePfX4RasdpUncorrCounterCtrlOff;  // 0x428 : RASDP_UNCORR_COUNTER_CTRL_OFF / RASDP_UNCORR_COUNTER_CTRL_OFF
    PciePfX2RasdpUncorrCountReportOff_t pciePfX4RasdpUncorrCountReportOff;  // 0x42C : RASDP_UNCORR_COUNT_REPORT_OFF / RASDP_UNCORR_COUNT_REPORT_OFF
    PciePfX2RasdpErrorInjCtrlOff_t pciePfX4RasdpErrorInjCtrlOff;            // 0x430 : RASDP_ERROR_INJ_CTRL_OFF / RASDP_ERROR_INJ_CTRL_OFF
    PciePfX2RasdpCorrErrorLocationOff_t pciePfX4RasdpCorrErrorLocationOff;  // 0x434 : RASDP_CORR_ERROR_LOCATION_OFF / RASDP_CORR_ERROR_LOCATION_OFF
    PciePfX2RasdpUncorrErrorLocationOff_t pciePfX4RasdpUncorrErrorLocationOff;// 0x438 : RASDP_UNCORR_ERROR_LOCATION_OFF / RASDP_UNCORR_ERROR_LOCATION_OFF
    PciePfX2RasdpErrorModeEnOff_t pciePfX4RasdpErrorModeEnOff;              // 0x43C : RASDP_ERROR_MODE_EN_OFF / RASDP_ERROR_MODE_EN_OFF
    PciePfX2RasdpErrorModeClearOff_t pciePfX4RasdpErrorModeClearOff;        // 0x440 : RASDP_ERROR_MODE_CLEAR_OFF / RASDP_ERROR_MODE_CLEAR_OFF
    PciePfX2RasdpRamAddrCorrErrorOff_t pciePfX4RasdpRamAddrCorrErrorOff;    // 0x444 : RASDP_RAM_ADDR_CORR_ERROR_OFF / RASDP_RAM_ADDR_CORR_ERROR_OFF
    PciePfX2RasdpRamAddrUncorrErrorOff_t pciePfX4RasdpRamAddrUncorrErrorOff;// 0x448 : RASDP_RAM_ADDR_UNCORR_ERROR_OFF / RASDP_RAM_ADDR_UNCORR_ERROR_OFF
    PciePfX2DataLinkFeatureExtHdrOff_t pciePfX4DataLinkFeatureExtHdrOff;    // 0x44C : DATA_LINK_FEATURE_EXT_HDR_OFF / DATA_LINK_FEATURE_EXT_HDR_OFF
    PciePfX2DataLinkFeatureCapOff_t pciePfX4DataLinkFeatureCapOff;          // 0x450 : DATA_LINK_FEATURE_CAP_OFF / DATA_LINK_FEATURE_CAP_OFF
    PciePfX2DataLinkFeatureStatusOff_t pciePfX4DataLinkFeatureStatusOff;    // 0x454 : DATA_LINK_FEATURE_STATUS_OFF / DATA_LINK_FEATURE_STATUS_OFF
    uint8_t rsvd458[680];                                                   // 0x458 : rsvd_458 / rsvd_458
    PciePfX2AckLatencyTimerOff_t pciePfX4AckLatencyTimerOff;                // 0x700 : ACK_LATENCY_TIMER_OFF / ACK_LATENCY_TIMER_OFF
    uint32_t pciePfX4VendorSpecDllpOffVendorSpecDllp;                       // 0x704 : VENDOR_SPEC_DLLP_OFF / VENDOR_SPEC_DLLP_OFF
    PciePfX2PortForceOff_t pciePfX4PortForceOff;                            // 0x708 : PORT_FORCE_OFF / PORT_FORCE_OFF
    PciePfX2AckFAspmCtrlOff_t pciePfX4AckFAspmCtrlOff;                      // 0x70C : ACK_F_ASPM_CTRL_OFF / ACK_F_ASPM_CTRL_OFF
    PciePfX2PortLinkCtrlOff_t pciePfX4PortLinkCtrlOff;                      // 0x710 : PORT_LINK_CTRL_OFF / PORT_LINK_CTRL_OFF
    PciePfX2LaneSkewOff_t pciePfX4LaneSkewOff;                              // 0x714 : LANE_SKEW_OFF / LANE_SKEW_OFF
    PciePfX2TimerCtrlMaxFuncNumOff_t pciePfX4TimerCtrlMaxFuncNumOff;        // 0x718 : TIMER_CTRL_MAX_FUNC_NUM_OFF / TIMER_CTRL_MAX_FUNC_NUM_OFF
    PciePfX2SymbolTimerFilter1Off_t pciePfX4SymbolTimerFilter1Off;          // 0x71C : SYMBOL_TIMER_FILTER_1_OFF / SYMBOL_TIMER_FILTER_1_OFF
    uint32_t pciePfX4FilterMask2OffMaskRadm2;                               // 0x720 : FILTER_MASK_2_OFF / FILTER_MASK_2_OFF
    PciePfX2AmbaMulObDecompNpSubReqCtrlOff_t pciePfX4AmbaMulObDecompNpSubReqCtrlOff;// 0x724 : AMBA_MUL_OB_DECOMP_NP_SUB_REQ_CTRL_OFF / AMBA_MUL_OB_DECOMP_NP_SUB_REQ_CTRL_OFF
    uint32_t pciePfX4PlDebug0OffDebReg0;                                    // 0x728 : PL_DEBUG0_OFF / PL_DEBUG0_OFF
    uint32_t pciePfX4PlDebug1OffDebReg1;                                    // 0x72C : PL_DEBUG1_OFF / PL_DEBUG1_OFF
    PciePfX2TxPFcCreditStatusOff_t pciePfX4TxPFcCreditStatusOff;            // 0x730 : TX_P_FC_CREDIT_STATUS_OFF / TX_P_FC_CREDIT_STATUS_OFF
    PciePfX2TxNpFcCreditStatusOff_t pciePfX4TxNpFcCreditStatusOff;          // 0x734 : TX_NP_FC_CREDIT_STATUS_OFF / TX_NP_FC_CREDIT_STATUS_OFF
    PciePfX2TxCplFcCreditStatusOff_t pciePfX4TxCplFcCreditStatusOff;        // 0x738 : TX_CPL_FC_CREDIT_STATUS_OFF / TX_CPL_FC_CREDIT_STATUS_OFF
    PciePfX2QueueStatusOff_t pciePfX4QueueStatusOff;                        // 0x73C : QUEUE_STATUS_OFF / QUEUE_STATUS_OFF
    PciePfX2VcTxArbi1Off_t pciePfX4VcTxArbi1Off[2];                         // 0x740 : VC_TX_ARBI_1_OFF / VC_TX_ARBI_1_OFF
    PciePfX2Vc0PRxQCtrlOff_t pciePfX4Vc0PRxQCtrlOff;                        // 0x748 : VC0_P_RX_Q_CTRL_OFF / VC0_P_RX_Q_CTRL_OFF
    PciePfX2Vc0NpRxQCtrlOff_t pciePfX4Vc0NpRxQCtrlOff;                      // 0x74C : VC0_NP_RX_Q_CTRL_OFF / VC0_NP_RX_Q_CTRL_OFF
    PciePfX2Vc0CplRxQCtrlOff_t pciePfX4Vc0CplRxQCtrlOff;                    // 0x750 : VC0_CPL_RX_Q_CTRL_OFF / VC0_CPL_RX_Q_CTRL_OFF
    uint8_t rsvd754[184];                                                   // 0x754 : rsvd_754 / rsvd_754
    PciePfX2Gen2CtrlOff_t pciePfX4Gen2CtrlOff;                              // 0x80C : GEN2_CTRL_OFF / GEN2_CTRL_OFF
    uint32_t pciePfX4PhyStatusOffPhyStatus;                                 // 0x810 : PHY_STATUS_OFF / PHY_STATUS_OFF
    uint32_t pciePfX4PhyControlOffPhyControl;                               // 0x814 : PHY_CONTROL_OFF / PHY_CONTROL_OFF
    uint8_t rsvd818[4];                                                     // 0x818 : rsvd_818 / rsvd_818
    PciePfX4TrgtMapCtrlOff_t pciePfX4TrgtMapCtrlOff;                        // 0x81C : TRGT_MAP_CTRL_OFF / TRGT_MAP_CTRL_OFF
    uint8_t rsvd820[108];                                                   // 0x820 : rsvd_820 / rsvd_820
    PciePfX2ClockGatingCtrlOff_t pciePfX4ClockGatingCtrlOff;                // 0x88C : CLOCK_GATING_CTRL_OFF / CLOCK_GATING_CTRL_OFF
    PciePfX2Gen3RelatedOff_t pciePfX4Gen3RelatedOff;                        // 0x890 : GEN3_RELATED_OFF / GEN3_RELATED_OFF
    uint8_t rsvd894[20];                                                    // 0x894 : rsvd_894 / rsvd_894
    PciePfX2Gen3EqControlOff_t pciePfX4Gen3EqControlOff;                    // 0x8A8 : GEN3_EQ_CONTROL_OFF / GEN3_EQ_CONTROL_OFF
    uint8_t rsvd8ac[8];                                                     // 0x8AC : rsvd_8ac / rsvd_8ac
    PciePfX2OrderRuleCtrlOff_t pciePfX4OrderRuleCtrlOff;                    // 0x8B4 : ORDER_RULE_CTRL_OFF / ORDER_RULE_CTRL_OFF
    PciePfX2PipeLoopbackControlOff_t pciePfX4PipeLoopbackControlOff;        // 0x8B8 : PIPE_LOOPBACK_CONTROL_OFF / PIPE_LOOPBACK_CONTROL_OFF
    PciePfX2MiscControl1Off_t pciePfX4MiscControl1Off;                      // 0x8BC : MISC_CONTROL_1_OFF / MISC_CONTROL_1_OFF
    PciePfX2MultiLaneControlOff_t pciePfX4MultiLaneControlOff;              // 0x8C0 : MULTI_LANE_CONTROL_OFF / MULTI_LANE_CONTROL_OFF
    PciePfX2PhyInteropCtrlOff_t pciePfX4PhyInteropCtrlOff;                  // 0x8C4 : PHY_INTEROP_CTRL_OFF / PHY_INTEROP_CTRL_OFF
    PciePfX2TrgtCplLutDeleteEntryOff_t pciePfX4TrgtCplLutDeleteEntryOff;    // 0x8C8 : TRGT_CPL_LUT_DELETE_ENTRY_OFF / TRGT_CPL_LUT_DELETE_ENTRY_OFF
    PciePfX2LinkFlushControlOff_t pciePfX4LinkFlushControlOff;              // 0x8CC : LINK_FLUSH_CONTROL_OFF / LINK_FLUSH_CONTROL_OFF
    PciePfX2AmbaErrorResponseDefaultOff_t pciePfX4AmbaErrorResponseDefaultOff;// 0x8D0 : AMBA_ERROR_RESPONSE_DEFAULT_OFF / AMBA_ERROR_RESPONSE_DEFAULT_OFF
    PciePfX2AmbaLinkTimeoutOff_t pciePfX4AmbaLinkTimeoutOff;                // 0x8D4 : AMBA_LINK_TIMEOUT_OFF / AMBA_LINK_TIMEOUT_OFF
    PciePfX2AmbaOrderingCtrlOff_t pciePfX4AmbaOrderingCtrlOff;              // 0x8D8 : AMBA_ORDERING_CTRL_OFF / AMBA_ORDERING_CTRL_OFF
    uint8_t rsvd8dc[4];                                                     // 0x8DC : rsvd_8dc / rsvd_8dc
    PciePfX2CoherencyControl1Off_t pciePfX4CoherencyControl1Off;            // 0x8E0 : COHERENCY_CONTROL_1_OFF / COHERENCY_CONTROL_1_OFF
    uint32_t pciePfX4CoherencyControl2OffCfgMemtypeBoundaryHighAddr;        // 0x8E4 : COHERENCY_CONTROL_2_OFF / COHERENCY_CONTROL_2_OFF
    PciePfX2CoherencyControl3Off_t pciePfX4CoherencyControl3Off;            // 0x8E8 : COHERENCY_CONTROL_3_OFF / COHERENCY_CONTROL_3_OFF
    uint8_t rsvd8ec[4];                                                     // 0x8EC : rsvd_8ec / rsvd_8ec
    PciePfX2AxiMstrMsgAddrLowOff_t pciePfX4AxiMstrMsgAddrLowOff;            // 0x8F0 : AXI_MSTR_MSG_ADDR_LOW_OFF / AXI_MSTR_MSG_ADDR_LOW_OFF
    uint32_t pciePfX4AxiMstrMsgAddrHighOffCfgAximstrMsgAddrHigh;            // 0x8F4 : AXI_MSTR_MSG_ADDR_HIGH_OFF / AXI_MSTR_MSG_ADDR_HIGH_OFF
    uint32_t pciePfX4PcieVersionNumberOffVersionNumber;                     // 0x8F8 : PCIE_VERSION_NUMBER_OFF / PCIE_VERSION_NUMBER_OFF
    uint32_t pciePfX4PcieVersionTypeOffVersionType;                         // 0x8FC : PCIE_VERSION_TYPE_OFF / PCIE_VERSION_TYPE_OFF
    uint8_t rsvd900[528];                                                   // 0x900 : rsvd_900 / rsvd_900
    PciePfX2PlAppBusDevNumStatusOff_t pciePfX4PlAppBusDevNumStatusOff;      // 0xB10 : PL_APP_BUS_DEV_NUM_STATUS_OFF / PL_APP_BUS_DEV_NUM_STATUS_OFF
    uint8_t rsvdB14[8];                                                     // 0xB14 : rsvd_b14 / rsvd_b14
    PciePfX2PcipmTrafficCtrlOff_t pciePfX4PcipmTrafficCtrlOff;              // 0xB1C : PCIPM_TRAFFIC_CTRL_OFF / PCIPM_TRAFFIC_CTRL_OFF
    uint8_t rsvdB20[16];                                                    // 0xB20 : rsvd_b20 / rsvd_b20
    PciePfX2PlLtrLatencyOff_t pciePfX4PlLtrLatencyOff;                      // 0xB30 : PL_LTR_LATENCY_OFF / PL_LTR_LATENCY_OFF
    uint8_t rsvdB34[12];                                                    // 0xB34 : rsvd_b34 / rsvd_b34
    PciePfX2AuxClkFreqOff_t pciePfX4AuxClkFreqOff;                          // 0xB40 : AUX_CLK_FREQ_OFF / AUX_CLK_FREQ_OFF
    PciePfX2L1SubstatesOff_t pciePfX4L1SubstatesOff;                        // 0xB44 : L1_SUBSTATES_OFF / L1_SUBSTATES_OFF
    PciePfX2PowerdownCtrlStatusOff_t pciePfX4PowerdownCtrlStatusOff;        // 0xB48 : POWERDOWN_CTRL_STATUS_OFF / POWERDOWN_CTRL_STATUS_OFF
    uint8_t rsvdB4c[52];                                                    // 0xB4C : rsvd_b4c / rsvd_b4c
    PciePfX2Gen4LaneMargining1Off_t pciePfX4Gen4LaneMargining1Off;          // 0xB80 : GEN4_LANE_MARGINING_1_OFF / GEN4_LANE_MARGINING_1_OFF
    PciePfX2Gen4LaneMargining2Off_t pciePfX4Gen4LaneMargining2Off;          // 0xB84 : GEN4_LANE_MARGINING_2_OFF / GEN4_LANE_MARGINING_2_OFF
    uint8_t rsvdB88[8];                                                     // 0xB88 : rsvd_b88 / rsvd_b88
    PciePfX2PipeRelatedOff_t pciePfX4PipeRelatedOff;                        // 0xB90 : PIPE_RELATED_OFF / PIPE_RELATED_OFF
} PciePfX4_t;

COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4CardbusCisPtrCardbusCisPointer)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,msiCapOff10hPciMsiCapOff10h)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,msiCapOff14hPciMsiCapOff14h)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4DataVpdData)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4SerNumDw1SnSerNumReg1Dw)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4SerNumDw2SnSerNumReg2Dw)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,ariBase)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,cap)==0x16C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4LaneErrStatus)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,spcieCapOff10h)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Pl16gCapability)==0x19C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Pl16gControl)==0x1A0,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Pl16gLcDparStatus)==0x1A8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Pl16gFirstRetimerDparStatus)==0x1AC,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Pl16gSecondRetimerDparStatus)==0x1B0,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,marginLaneCntrlStatus)==0x1CC,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,sriovBase)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,capabilities)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,statusControl)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,totalVfsInitialVfs)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,sriovNumVfs)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,sriovVfOffsetPosition)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,vfDeviceId)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,supPageSizesSriovSupPageSize)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,systemPageSize)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,vfMigrationStateArray)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4DpaLatIndX1Indicator1)==0x2E4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4EventCounterDataEventCounterData)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4TimeBasedAnalysisDataTimeBasedAnalysisData)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4TimeBasedAnalysisData6332TimeBasedAnalysisData6332)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ComparePointH0Einj6ComparePointH0)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ComparePointH1Einj6ComparePointH1)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ComparePointH2Einj6ComparePointH2)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ComparePointH3Einj6ComparePointH3)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6CompareValueH0Einj6CompareValueH0)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6CompareValueH1Einj6CompareValueH1)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6CompareValueH2Einj6CompareValueH2)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6CompareValueH3Einj6CompareValueH3)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangePointH0Einj6ChangePointH0)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangePointH1Einj6ChangePointH1)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangePointH2Einj6ChangePointH2)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangePointH3Einj6ChangePointH3)==0x38C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangeValueH0Einj6ChangeValueH0)==0x390,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangeValueH1Einj6ChangeValueH1)==0x394,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangeValueH2Einj6ChangeValueH2)==0x398,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4Einj6ChangeValueH3Einj6ChangeValueH3)==0x39C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4VendorSpecDllpOffVendorSpecDllp)==0x704,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4FilterMask2OffMaskRadm2)==0x720,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PlDebug0OffDebReg0)==0x728,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PlDebug1OffDebReg1)==0x72C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PhyStatusOffPhyStatus)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PhyControlOffPhyControl)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4TrgtMapCtrlOff)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4CoherencyControl2OffCfgMemtypeBoundaryHighAddr)==0x8E4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4AxiMstrMsgAddrHighOffCfgAximstrMsgAddrHigh)==0x8F4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PcieVersionNumberOffVersionNumber)==0x8F8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX4_t,pciePfX4PcieVersionTypeOffVersionType)==0x8FC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PciePfX4_t rPciePfX4; ///< 0x10000000
