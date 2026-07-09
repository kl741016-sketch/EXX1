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
//! @brief pcie_registers_pf_x2 Registers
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
        uint32_t DSP_16G_TX_PRESET0          :4;      ///<BIT [3:0] DSP_16G_TX_PRESET0
        uint32_t USP_16G_TX_PRESET0          :4;      ///<BIT [7:4] USP_16G_TX_PRESET0
        uint32_t DSP_16G_TX_PRESET1          :4;      ///<BIT [11:8] DSP_16G_TX_PRESET1
        uint32_t USP_16G_TX_PRESET1          :4;      ///<BIT [15:12] USP_16G_TX_PRESET1
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} PciePfX2Pl16gCapOff20h_t;

/// @brief 0x170
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LANE_ERR_STATUS             :2;      ///<BIT [1:0] LANE_ERR_STATUS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_LANE_ERR_STATUS
    } b;
} PciePfX2LaneErrStatus_t;

/// @brief 0x188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LC_DPAR_STATUS              :2;      ///<BIT [1:0] LC_DPAR_STATUS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_LC_DPAR_STATUS
    } b;
} PciePfX2Pl16gLcDparStatus_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_RETIMER_DPAR_STATUS   :2;      ///<BIT [1:0] FIRST_RETIMER_DPAR_STATUS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_FIRST_RETIMER_DPAR_STATUS
    } b;
} PciePfX2Pl16gFirstRetimerDparStatus_t;

/// @brief 0x190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SECOND_RETIMER_DPAR_STATUS  :2;      ///<BIT [1:0] SECOND_RETIMER_DPAR_STATUS
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_SECOND_RETIMER_DPAR_STATUS
    } b;
} PciePfX2Pl16gSecondRetimerDparStatus_t;

/// @brief 0x81C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TARGET_MAP_PF               :6;      ///<BIT [5:0] TARGET_MAP_PF
        uint32_t TARGET_MAP_ROM              :1;      ///<BIT [6] TARGET_MAP_ROM
        uint32_t RSVD_7_12                   :6;      ///<BIT [12:7] Reserved
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] TARGET_MAP_RESERVED_13_15
        uint32_t TARGET_MAP_INDEX            :5;      ///<BIT [20:16] TARGET_MAP_INDEX
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] TARGET_MAP_RESERVED_21_31
    } b;
} PciePfX2TrgtMapCtrlOff_t;

typedef struct
{
    PciePfX2DeviceIdVendorId_t pciePfX2DeviceIdVendorId;                    // 0x0 : DEVICE_ID_VENDOR_ID_REG / DEVICE_ID_VENDOR_ID_REG
    PciePfX2StatusCommand_t pciePfX2StatusCommand;                          // 0x4 : STATUS_COMMAND_REG / STATUS_COMMAND_REG
    PciePfX2ClassCodeRevisionId_t pciePfX2ClassCodeRevisionId;              // 0x8 : CLASS_CODE_REVISION_ID / CLASS_CODE_REVISION_ID
    PciePfX2BistHeaderTypeLatencyCacheLineSize_t pciePfX2BistHeaderTypeLatencyCacheLineSize;// 0xC : BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG / BIST_HEADER_TYPE_LATENCY_CACHE_LINE_SIZE_REG
    PciePfX2Bar0_t pciePfX2Bar0[6];                                         // 0x10 : BAR0_REG / BAR0_REG
    uint32_t pciePfX2CardbusCisPtrCardbusCisPointer;                        // 0x28 : CARDBUS_CIS_PTR_REG / CARDBUS_CIS_PTR_REG
    PciePfX2SubsystemIdSubsystemVendorId_t pciePfX2SubsystemIdSubsystemVendorId;// 0x2C : SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG / SUBSYSTEM_ID_SUBSYSTEM_VENDOR_ID_REG
    PciePfX2ExpRomBaseAddr_t pciePfX2ExpRomBaseAddr;                        // 0x30 : EXP_ROM_BASE_ADDR_REG / EXP_ROM_BASE_ADDR_REG
    PciePfX2PciCapPtr_t pciePfX2PciCapPtr;                                  // 0x34 : PCI_CAP_PTR_REG / PCI_CAP_PTR_REG
    uint8_t rsvd38[4];                                                      // 0x38 : rsvd_38 / rsvd_38
    PciePfX2MaxLatencyMinGrantIntrPinIntrLine_t pciePfX2MaxLatencyMinGrantIntrPinIntrLine;// 0x3C : MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG / MAX_LATENCY_MIN_GRANT_INTERRUPT_PIN_INTERRUPT_LINE_REG
    PciePfX2CapIdNxtPtr_t pciePfX2CapIdNxtPtr;                              // 0x40 : CAP_ID_NXT_PTR_REG / CAP_ID_NXT_PTR_REG
    PciePfX2ConStatus_t pciePfX2ConStatus;                                  // 0x44 : CON_STATUS_REG / CON_STATUS_REG
    uint8_t rsvd48[8];                                                      // 0x48 : rsvd_48 / rsvd_48
    PciePfX2PciMsiCapIdNextCtrl_t pciePfX2PciMsiCapIdNextCtrl;              // 0x50 : PCI_MSI_CAP_ID_NEXT_CTRL_REG / PCI_MSI_CAP_ID_NEXT_CTRL_REG
    PciePfX2MsiCapOff04h_t pciePfX2MsiCapOff04h;                            // 0x54 : MSI_CAP_OFF_04H_REG / MSI_CAP_OFF_04H_REG
    PciePfX2MsiCapOff08h_t pciePfX2MsiCapOff08h;                            // 0x58 : MSI_CAP_OFF_08H_REG / MSI_CAP_OFF_08H_REG
    PciePfX2MsiCapOff0ch_t pciePfX2MsiCapOff0ch;                            // 0x5C : MSI_CAP_OFF_0CH_REG / MSI_CAP_OFF_0CH_REG
    uint8_t rsvd60[16];                                                     // 0x60 : rsvd_60 / rsvd_60
    PciePfX2PcieCapIdPcieNextCapPtrPcieCap_t pciePfX2PcieCapIdPcieNextCapPtrPcieCap;// 0x70 : PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG / PCIE_CAP_ID_PCIE_NEXT_CAP_PTR_PCIE_CAP_REG
    PciePfX2DeviceCapabilities_t pciePfX2DeviceCapabilities;                // 0x74 : DEVICE_CAPABILITIES_REG / DEVICE_CAPABILITIES_REG
    PciePfX2DeviceControlDeviceStatus_t pciePfX2DeviceControlDeviceStatus;  // 0x78 : DEVICE_CONTROL_DEVICE_STATUS / DEVICE_CONTROL_DEVICE_STATUS
    PciePfX2LinkCapabilities_t pciePfX2LinkCapabilities;                    // 0x7C : LINK_CAPABILITIES_REG / LINK_CAPABILITIES_REG
    PciePfX2LinkControlLinkStatus_t pciePfX2LinkControlLinkStatus;          // 0x80 : LINK_CONTROL_LINK_STATUS_REG / LINK_CONTROL_LINK_STATUS_REG
    uint8_t rsvd84[16];                                                     // 0x84 : rsvd_84 / rsvd_84
    PciePfX2DeviceCapabilities2_t pciePfX2DeviceCapabilities2;              // 0x94 : DEVICE_CAPABILITIES2_REG / DEVICE_CAPABILITIES2_REG
    PciePfX2DeviceControl2DeviceStatus2_t pciePfX2DeviceControl2DeviceStatus2;// 0x98 : DEVICE_CONTROL2_DEVICE_STATUS2_REG / DEVICE_CONTROL2_DEVICE_STATUS2_REG
    PciePfX2LinkCapabilities2_t pciePfX2LinkCapabilities2;                  // 0x9C : LINK_CAPABILITIES2_REG / LINK_CAPABILITIES2_REG
    PciePfX2LinkControl2LinkStatus2_t pciePfX2LinkControl2LinkStatus2;      // 0xA0 : LINK_CONTROL2_LINK_STATUS2_REG / LINK_CONTROL2_LINK_STATUS2_REG
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    PciePfX2PciMsixCapIdNextCtrl_t pciePfX2PciMsixCapIdNextCtrl;            // 0xB0 : PCI_MSIX_CAP_ID_NEXT_CTRL_REG / PCI_MSIX_CAP_ID_NEXT_CTRL_REG
    PciePfX2MsixTableOffset_t pciePfX2MsixTableOffset;                      // 0xB4 : MSIX_TABLE_OFFSET_REG / MSIX_TABLE_OFFSET_REG
    PciePfX2MsixPbaOffset_t pciePfX2MsixPbaOffset;                          // 0xB8 : MSIX_PBA_OFFSET_REG / MSIX_PBA_OFFSET_REG
    uint8_t rsvdBc[20];                                                     // 0xBC : rsvd_bc / rsvd_bc
    PciePfX2VpdBase_t pciePfX2VpdBase;                                      // 0xD0 : VPD_BASE / VPD_BASE
    uint32_t pciePfX2DataVpdData;                                           // 0xD4 : DATA_REG / DATA_REG
    uint8_t rsvdD8[40];                                                     // 0xD8 : rsvd_d8 / rsvd_d8
    PciePfX2AerExtCapHdrOff_t pciePfX2AerExtCapHdrOff;                      // 0x100 : AER_EXT_CAP_HDR_OFF / AER_EXT_CAP_HDR_OFF
    PciePfX2UncorrErrStatusOff_t pciePfX2UncorrErrStatusOff;                // 0x104 : UNCORR_ERR_STATUS_OFF / UNCORR_ERR_STATUS_OFF
    PciePfX2UncorrErrMaskOff_t pciePfX2UncorrErrMaskOff;                    // 0x108 : UNCORR_ERR_MASK_OFF / UNCORR_ERR_MASK_OFF
    PciePfX2UncorrErrSevOff_t pciePfX2UncorrErrSevOff;                      // 0x10C : UNCORR_ERR_SEV_OFF / UNCORR_ERR_SEV_OFF
    PciePfX2CorrErrStatusOff_t pciePfX2CorrErrStatusOff;                    // 0x110 : CORR_ERR_STATUS_OFF / CORR_ERR_STATUS_OFF
    PciePfX2CorrErrMaskOff_t pciePfX2CorrErrMaskOff;                        // 0x114 : CORR_ERR_MASK_OFF / CORR_ERR_MASK_OFF
    PciePfX2AdvErrCapCtrlOff_t pciePfX2AdvErrCapCtrlOff;                    // 0x118 : ADV_ERR_CAP_CTRL_OFF / ADV_ERR_CAP_CTRL_OFF
    PciePfX2HdrLog0Off_t pciePfX2HdrLog0Off[4];                             // 0x11C : HDR_LOG_0_OFF / HDR_LOG_0_OFF
    uint8_t rsvd12c[12];                                                    // 0x12C : rsvd_12c / rsvd_12c
    PciePfX2TlpPrefixLog1Off_t pciePfX2TlpPrefixLog1Off[4];                 // 0x138 : TLP_PREFIX_LOG_1_OFF / TLP_PREFIX_LOG_1_OFF
    PciePfX2SnBase_t pciePfX2SnBase;                                        // 0x148 : SN_BASE / SN_BASE
    uint32_t pciePfX2SerNumDw1SnSerNumReg1Dw;                               // 0x14C : SER_NUM_REG_DW_1 / SER_NUM_REG_DW_1
    uint32_t pciePfX2SerNumDw2SnSerNumReg2Dw;                               // 0x150 : SER_NUM_REG_DW_2 / SER_NUM_REG_DW_2
    uint8_t rsvd154[4];                                                     // 0x154 : rsvd_154 / rsvd_154
    PciePfX2PbBase_t pciePfX2PbBase;                                        // 0x158 : PB_BASE / PB_BASE
    PciePfX2PbDataSelect_t pciePfX2PbDataSelect;                            // 0x15C : PB_DATA_SELECT / PB_DATA_SELECT
    PciePfX2DataPb_t pciePfX2DataPb;                                        // 0x160 : DATA_REG_PB / DATA_REG_PB
    PciePfX2CapPb_t pciePfX2CapPb;                                          // 0x164 : CAP_REG_PB / CAP_REG_PB
    PciePfX2SpcieCapHeader_t pciePfX2SpcieCapHeader;                        // 0x168 : SPCIE_CAP_HEADER_REG / SPCIE_CAP_HEADER_REG
    PciePfX2LinkControl3_t pciePfX2LinkControl3;                            // 0x16C : LINK_CONTROL3_REG / LINK_CONTROL3_REG
    PciePfX2LaneErrStatus_t pciePfX2LaneErrStatus;                          // 0x170 : LANE_ERR_STATUS_REG / LANE_ERR_STATUS_REG
    PciePfX2SpcieCapOff0ch_t pciePfX2SpcieCapOff0ch;                        // 0x174 : SPCIE_CAP_OFF_0CH_REG / SPCIE_CAP_OFF_0CH_REG
    PciePfX2Pl16gExtCapHdr_t pciePfX2Pl16gExtCapHdr;                        // 0x178 : PL16G_EXT_CAP_HDR_REG / PL16G_EXT_CAP_HDR_REG
    uint32_t pciePfX2Pl16gCapability;                                       // 0x17C : PL16G_CAPABILITY_REG / PL16G_CAPABILITY_REG
    uint32_t pciePfX2Pl16gControl;                                          // 0x180 : PL16G_CONTROL_REG / PL16G_CONTROL_REG
    PciePfX2Pl16gStatus_t pciePfX2Pl16gStatus;                              // 0x184 : PL16G_STATUS_REG / PL16G_STATUS_REG
    PciePfX2Pl16gLcDparStatus_t pciePfX2Pl16gLcDparStatus;                  // 0x188 : PL16G_LC_DPAR_STATUS_REG / PL16G_LC_DPAR_STATUS_REG
    PciePfX2Pl16gFirstRetimerDparStatus_t pciePfX2Pl16gFirstRetimerDparStatus;// 0x18C : PL16G_FIRST_RETIMER_DPAR_STATUS_REG / PL16G_FIRST_RETIMER_DPAR_STATUS_REG
    PciePfX2Pl16gSecondRetimerDparStatus_t pciePfX2Pl16gSecondRetimerDparStatus;// 0x190 : PL16G_SECOND_RETIMER_DPAR_STATUS_REG / PL16G_SECOND_RETIMER_DPAR_STATUS_REG
    uint8_t rsvd194[4];                                                     // 0x194 : rsvd_194 / rsvd_194
    PciePfX2Pl16gCapOff20h_t pciePfX2Pl16gCapOff20h;                        // 0x198 : PL16G_CAP_OFF_20H_REG / PL16G_CAP_OFF_20H_REG
    PciePfX2MarginExtCapHdr_t pciePfX2MarginExtCapHdr;                      // 0x19C : MARGIN_EXT_CAP_HDR_REG / MARGIN_EXT_CAP_HDR_REG
    PciePfX2MarginPortCapabilitiesStatus_t pciePfX2MarginPortCapabilitiesStatus;// 0x1A0 : MARGIN_PORT_CAPABILITIES_STATUS_REG / MARGIN_PORT_CAPABILITIES_STATUS_REG
    PciePfX2MarginLaneCntrlStatus_t pciePfX2MarginLaneCntrlStatus[2];       // 0x1A4 : MARGIN_LANE_CNTRL_STATUS0_REG / MARGIN_LANE_CNTRL_STATUS0_REG
    PciePfX2Pl16gExtCapHdr_t pciePfX2Pl32gExtCapHdr;                        // 0x1AC : PL32G_EXT_CAP_HDR_REG / PL32G_EXT_CAP_HDR_REG
    PciePfX2Pl32gCapability_t pciePfX2Pl32gCapability;                      // 0x1B0 : PL32G_CAPABILITY_REG / PL32G_CAPABILITY_REG
    PciePfX2Pl32gControl_t pciePfX2Pl32gControl;                            // 0x1B4 : PL32G_CONTROL_REG / PL32G_CONTROL_REG
    PciePfX2Pl32gStatus_t pciePfX2Pl32gStatus;                              // 0x1B8 : PL32G_STATUS_REG / PL32G_STATUS_REG
    PciePfX2Pl32gRcvdModTsData1_t pciePfX2Pl32gRcvdModTsData1;              // 0x1BC : PL32G_RCVD_MOD_TS_DATA1_REG / PL32G_RCVD_MOD_TS_DATA1_REG
    PciePfX2Pl32gRcvdModTsData2_t pciePfX2Pl32gRcvdModTsData2;              // 0x1C0 : PL32G_RCVD_MOD_TS_DATA2_REG / PL32G_RCVD_MOD_TS_DATA2_REG
    PciePfX2Pl32gTxModTsData1_t pciePfX2Pl32gTxModTsData1;                  // 0x1C4 : PL32G_TX_MOD_TS_DATA1_REG / PL32G_TX_MOD_TS_DATA1_REG
    PciePfX2Pl32gTxModTsData2_t pciePfX2Pl32gTxModTsData2;                  // 0x1C8 : PL32G_TX_MOD_TS_DATA2_REG / PL32G_TX_MOD_TS_DATA2_REG
    PciePfX2Pl16gCapOff20h_t pciePfX2Pl32gCapOff20h;                        // 0x1CC : PL32G_CAP_OFF_20H_REG / PL32G_CAP_OFF_20H_REG
    PciePfX2TphExtCapHdr_t pciePfX2TphExtCapHdr;                            // 0x1D0 : TPH_EXT_CAP_HDR_REG / TPH_EXT_CAP_HDR_REG
    PciePfX2TphReqCap_t pciePfX2TphReqCap;                                  // 0x1D4 : TPH_REQ_CAP_REG_REG / TPH_REQ_CAP_REG_REG
    PciePfX2TphReqControl_t pciePfX2TphReqControl;                          // 0x1D8 : TPH_REQ_CONTROL_REG_REG / TPH_REQ_CONTROL_REG_REG
    PciePfX2TphStTable0_t pciePfX2TphStTable0;                              // 0x1DC : TPH_ST_TABLE_REG_0 / TPH_ST_TABLE_REG_0
    uint8_t rsvd1e0[124];                                                   // 0x1E0 : rsvd_1e0 / rsvd_1e0
    PciePfX2LtrCapHdr_t pciePfX2LtrCapHdr;                                  // 0x25C : LTR_CAP_HDR_REG / LTR_CAP_HDR_REG
    PciePfX2LtrLatency_t pciePfX2LtrLatency;                                // 0x260 : LTR_LATENCY_REG / LTR_LATENCY_REG
    PciePfX2L1subCapHeader_t pciePfX2L1subCapHeader;                        // 0x264 : L1SUB_CAP_HEADER_REG / L1SUB_CAP_HEADER_REG
    PciePfX2L1subCapability_t pciePfX2L1subCapability;                      // 0x268 : L1SUB_CAPABILITY_REG / L1SUB_CAPABILITY_REG
    PciePfX2L1subControl1_t pciePfX2L1subControl1;                          // 0x26C : L1SUB_CONTROL1_REG / L1SUB_CONTROL1_REG
    PciePfX2L1subControl2_t pciePfX2L1subControl2;                          // 0x270 : L1SUB_CONTROL2_REG / L1SUB_CONTROL2_REG
    PciePfX2DpaExtCapHdr_t pciePfX2DpaExtCapHdr;                            // 0x274 : DPA_EXT_CAP_HDR_REG / DPA_EXT_CAP_HDR_REG
    PciePfX2DpaCap_t pciePfX2DpaCap;                                        // 0x278 : DPA_CAP_REG / DPA_CAP_REG
    uint32_t pciePfX2DpaLatIndX1Indicator1;                                 // 0x27C : DPA_LAT_IND_REG / DPA_LAT_IND_REG
    PciePfX2DpaStatusCntrl_t pciePfX2DpaStatusCntrl;                        // 0x280 : DPA_STATUS_CNTRL_REG / DPA_STATUS_CNTRL_REG
    PciePfX2DpaPwrAllocArray0_t pciePfX2DpaPwrAllocArray0[8];               // 0x284 : DPA_PWR_ALLOC_ARRAY0 / DPA_PWR_ALLOC_ARRAY0
    PciePfX2LnrExtCapHdrOff_t pciePfX2LnrExtCapHdrOff;                      // 0x2A4 : LNR_EXT_CAP_HDR_OFF / LNR_EXT_CAP_HDR_OFF
    PciePfX2LnrCapControlOff_t pciePfX2LnrCapControlOff;                    // 0x2A8 : LNR_CAP_CONTROL_OFF / LNR_CAP_CONTROL_OFF
    PciePfX2RasDesCapHeader_t pciePfX2RasDesCapHeader;                      // 0x2AC : RAS_DES_CAP_HEADER_REG / RAS_DES_CAP_HEADER_REG
    PciePfX2VendorSpecificHeader_t pciePfX2VendorSpecificHeader;            // 0x2B0 : VENDOR_SPECIFIC_HEADER_REG / VENDOR_SPECIFIC_HEADER_REG
    PciePfX2EventCounterControl_t pciePfX2EventCounterControl;              // 0x2B4 : EVENT_COUNTER_CONTROL_REG / EVENT_COUNTER_CONTROL_REG
    uint32_t pciePfX2EventCounterDataEventCounterData;                      // 0x2B8 : EVENT_COUNTER_DATA_REG / EVENT_COUNTER_DATA_REG
    PciePfX2TimeBasedAnalysisControl_t pciePfX2TimeBasedAnalysisControl;    // 0x2BC : TIME_BASED_ANALYSIS_CONTROL_REG / TIME_BASED_ANALYSIS_CONTROL_REG
    uint32_t pciePfX2TimeBasedAnalysisDataTimeBasedAnalysisData;            // 0x2C0 : TIME_BASED_ANALYSIS_DATA_REG / TIME_BASED_ANALYSIS_DATA_REG
    uint32_t pciePfX2TimeBasedAnalysisData6332TimeBasedAnalysisData6332;    // 0x2C4 : TIME_BASED_ANALYSIS_DATA_63_32_REG / TIME_BASED_ANALYSIS_DATA_63_32_REG
    uint8_t rsvd2c8[20];                                                    // 0x2C8 : rsvd_2c8 / rsvd_2c8
    PciePfX2EinjEnable_t pciePfX2EinjEnable;                                // 0x2DC : EINJ_ENABLE_REG / EINJ_ENABLE_REG
    PciePfX2Einj0Crc_t pciePfX2Einj0Crc;                                    // 0x2E0 : EINJ0_CRC_REG / EINJ0_CRC_REG
    PciePfX2Einj1Seqnum_t pciePfX2Einj1Seqnum;                              // 0x2E4 : EINJ1_SEQNUM_REG / EINJ1_SEQNUM_REG
    PciePfX2Einj2Dllp_t pciePfX2Einj2Dllp;                                  // 0x2E8 : EINJ2_DLLP_REG / EINJ2_DLLP_REG
    PciePfX2Einj3Symbol_t pciePfX2Einj3Symbol;                              // 0x2EC : EINJ3_SYMBOL_REG / EINJ3_SYMBOL_REG
    PciePfX2Einj4Fc_t pciePfX2Einj4Fc;                                      // 0x2F0 : EINJ4_FC_REG / EINJ4_FC_REG
    PciePfX2Einj5SpTlp_t pciePfX2Einj5SpTlp;                                // 0x2F4 : EINJ5_SP_TLP_REG / EINJ5_SP_TLP_REG
    uint32_t pciePfX2Einj6ComparePointH0Einj6ComparePointH0;                // 0x2F8 : EINJ6_COMPARE_POINT_H0_REG / EINJ6_COMPARE_POINT_H0_REG
    uint32_t pciePfX2Einj6ComparePointH1Einj6ComparePointH1;                // 0x2FC : EINJ6_COMPARE_POINT_H1_REG / EINJ6_COMPARE_POINT_H1_REG
    uint32_t pciePfX2Einj6ComparePointH2Einj6ComparePointH2;                // 0x300 : EINJ6_COMPARE_POINT_H2_REG / EINJ6_COMPARE_POINT_H2_REG
    uint32_t pciePfX2Einj6ComparePointH3Einj6ComparePointH3;                // 0x304 : EINJ6_COMPARE_POINT_H3_REG / EINJ6_COMPARE_POINT_H3_REG
    uint32_t pciePfX2Einj6CompareValueH0Einj6CompareValueH0;                // 0x308 : EINJ6_COMPARE_VALUE_H0_REG / EINJ6_COMPARE_VALUE_H0_REG
    uint32_t pciePfX2Einj6CompareValueH1Einj6CompareValueH1;                // 0x30C : EINJ6_COMPARE_VALUE_H1_REG / EINJ6_COMPARE_VALUE_H1_REG
    uint32_t pciePfX2Einj6CompareValueH2Einj6CompareValueH2;                // 0x310 : EINJ6_COMPARE_VALUE_H2_REG / EINJ6_COMPARE_VALUE_H2_REG
    uint32_t pciePfX2Einj6CompareValueH3Einj6CompareValueH3;                // 0x314 : EINJ6_COMPARE_VALUE_H3_REG / EINJ6_COMPARE_VALUE_H3_REG
    uint32_t pciePfX2Einj6ChangePointH0Einj6ChangePointH0;                  // 0x318 : EINJ6_CHANGE_POINT_H0_REG / EINJ6_CHANGE_POINT_H0_REG
    uint32_t pciePfX2Einj6ChangePointH1Einj6ChangePointH1;                  // 0x31C : EINJ6_CHANGE_POINT_H1_REG / EINJ6_CHANGE_POINT_H1_REG
    uint32_t pciePfX2Einj6ChangePointH2Einj6ChangePointH2;                  // 0x320 : EINJ6_CHANGE_POINT_H2_REG / EINJ6_CHANGE_POINT_H2_REG
    uint32_t pciePfX2Einj6ChangePointH3Einj6ChangePointH3;                  // 0x324 : EINJ6_CHANGE_POINT_H3_REG / EINJ6_CHANGE_POINT_H3_REG
    uint32_t pciePfX2Einj6ChangeValueH0Einj6ChangeValueH0;                  // 0x328 : EINJ6_CHANGE_VALUE_H0_REG / EINJ6_CHANGE_VALUE_H0_REG
    uint32_t pciePfX2Einj6ChangeValueH1Einj6ChangeValueH1;                  // 0x32C : EINJ6_CHANGE_VALUE_H1_REG / EINJ6_CHANGE_VALUE_H1_REG
    uint32_t pciePfX2Einj6ChangeValueH2Einj6ChangeValueH2;                  // 0x330 : EINJ6_CHANGE_VALUE_H2_REG / EINJ6_CHANGE_VALUE_H2_REG
    uint32_t pciePfX2Einj6ChangeValueH3Einj6ChangeValueH3;                  // 0x334 : EINJ6_CHANGE_VALUE_H3_REG / EINJ6_CHANGE_VALUE_H3_REG
    PciePfX2Einj6Tlp_t pciePfX2Einj6Tlp;                                    // 0x338 : EINJ6_TLP_REG / EINJ6_TLP_REG
    uint8_t rsvd33c[16];                                                    // 0x33C : rsvd_33c / rsvd_33c
    PciePfX2SdControl1_t pciePfX2SdControl1;                                // 0x34C : SD_CONTROL1_REG / SD_CONTROL1_REG
    PciePfX2SdControl2_t pciePfX2SdControl2;                                // 0x350 : SD_CONTROL2_REG / SD_CONTROL2_REG
    uint8_t rsvd354[8];                                                     // 0x354 : rsvd_354 / rsvd_354
    PciePfX2SdStatusL1lane_t pciePfX2SdStatusL1lane;                        // 0x35C : SD_STATUS_L1LANE_REG / SD_STATUS_L1LANE_REG
    PciePfX2SdStatusL1ltssm_t pciePfX2SdStatusL1ltssm;                      // 0x360 : SD_STATUS_L1LTSSM_REG / SD_STATUS_L1LTSSM_REG
    PciePfX2SdStatusPm_t pciePfX2SdStatusPm;                                // 0x364 : SD_STATUS_PM_REG / SD_STATUS_PM_REG
    PciePfX2SdStatusL2_t pciePfX2SdStatusL2;                                // 0x368 : SD_STATUS_L2_REG / SD_STATUS_L2_REG
    PciePfX2SdStatusL3fc_t pciePfX2SdStatusL3fc;                            // 0x36C : SD_STATUS_L3FC_REG / SD_STATUS_L3FC_REG
    PciePfX2SdStatusL3_t pciePfX2SdStatusL3;                                // 0x370 : SD_STATUS_L3_REG / SD_STATUS_L3_REG
    uint8_t rsvd374[8];                                                     // 0x374 : rsvd_374 / rsvd_374
    PciePfX2SdEqControl1_t pciePfX2SdEqControl1;                            // 0x37C : SD_EQ_CONTROL1_REG / SD_EQ_CONTROL1_REG
    PciePfX2SdEqControl2_t pciePfX2SdEqControl2;                            // 0x380 : SD_EQ_CONTROL2_REG / SD_EQ_CONTROL2_REG
    PciePfX2SdEqControl3_t pciePfX2SdEqControl3;                            // 0x384 : SD_EQ_CONTROL3_REG / SD_EQ_CONTROL3_REG
    uint8_t rsvd388[4];                                                     // 0x388 : rsvd_388 / rsvd_388
    PciePfX2SdEqStatus1_t pciePfX2SdEqStatus1;                              // 0x38C : SD_EQ_STATUS1_REG / SD_EQ_STATUS1_REG
    PciePfX2SdEqStatus2_t pciePfX2SdEqStatus2;                              // 0x390 : SD_EQ_STATUS2_REG / SD_EQ_STATUS2_REG
    PciePfX2SdEqStatus3_t pciePfX2SdEqStatus3;                              // 0x394 : SD_EQ_STATUS3_REG / SD_EQ_STATUS3_REG
    uint8_t rsvd398[20];                                                    // 0x398 : rsvd_398 / rsvd_398
    PciePfX2RasdpExtCapHdrOff_t pciePfX2RasdpExtCapHdrOff;                  // 0x3AC : RASDP_EXT_CAP_HDR_OFF / RASDP_EXT_CAP_HDR_OFF
    PciePfX2RasdpVendorSpecificHdrOff_t pciePfX2RasdpVendorSpecificHdrOff;  // 0x3B0 : RASDP_VENDOR_SPECIFIC_HDR_OFF / RASDP_VENDOR_SPECIFIC_HDR_OFF
    PciePfX2RasdpErrorProtCtrlOff_t pciePfX2RasdpErrorProtCtrlOff;          // 0x3B4 : RASDP_ERROR_PROT_CTRL_OFF / RASDP_ERROR_PROT_CTRL_OFF
    PciePfX2RasdpCorrCounterCtrlOff_t pciePfX2RasdpCorrCounterCtrlOff;      // 0x3B8 : RASDP_CORR_COUNTER_CTRL_OFF / RASDP_CORR_COUNTER_CTRL_OFF
    PciePfX2RasdpCorrCountReportOff_t pciePfX2RasdpCorrCountReportOff;      // 0x3BC : RASDP_CORR_COUNT_REPORT_OFF / RASDP_CORR_COUNT_REPORT_OFF
    PciePfX2RasdpUncorrCounterCtrlOff_t pciePfX2RasdpUncorrCounterCtrlOff;  // 0x3C0 : RASDP_UNCORR_COUNTER_CTRL_OFF / RASDP_UNCORR_COUNTER_CTRL_OFF
    PciePfX2RasdpUncorrCountReportOff_t pciePfX2RasdpUncorrCountReportOff;  // 0x3C4 : RASDP_UNCORR_COUNT_REPORT_OFF / RASDP_UNCORR_COUNT_REPORT_OFF
    PciePfX2RasdpErrorInjCtrlOff_t pciePfX2RasdpErrorInjCtrlOff;            // 0x3C8 : RASDP_ERROR_INJ_CTRL_OFF / RASDP_ERROR_INJ_CTRL_OFF
    PciePfX2RasdpCorrErrorLocationOff_t pciePfX2RasdpCorrErrorLocationOff;  // 0x3CC : RASDP_CORR_ERROR_LOCATION_OFF / RASDP_CORR_ERROR_LOCATION_OFF
    PciePfX2RasdpUncorrErrorLocationOff_t pciePfX2RasdpUncorrErrorLocationOff;// 0x3D0 : RASDP_UNCORR_ERROR_LOCATION_OFF / RASDP_UNCORR_ERROR_LOCATION_OFF
    PciePfX2RasdpErrorModeEnOff_t pciePfX2RasdpErrorModeEnOff;              // 0x3D4 : RASDP_ERROR_MODE_EN_OFF / RASDP_ERROR_MODE_EN_OFF
    PciePfX2RasdpErrorModeClearOff_t pciePfX2RasdpErrorModeClearOff;        // 0x3D8 : RASDP_ERROR_MODE_CLEAR_OFF / RASDP_ERROR_MODE_CLEAR_OFF
    PciePfX2RasdpRamAddrCorrErrorOff_t pciePfX2RasdpRamAddrCorrErrorOff;    // 0x3DC : RASDP_RAM_ADDR_CORR_ERROR_OFF / RASDP_RAM_ADDR_CORR_ERROR_OFF
    PciePfX2RasdpRamAddrUncorrErrorOff_t pciePfX2RasdpRamAddrUncorrErrorOff;// 0x3E0 : RASDP_RAM_ADDR_UNCORR_ERROR_OFF / RASDP_RAM_ADDR_UNCORR_ERROR_OFF
    PciePfX2DataLinkFeatureExtHdrOff_t pciePfX2DataLinkFeatureExtHdrOff;    // 0x3E4 : DATA_LINK_FEATURE_EXT_HDR_OFF / DATA_LINK_FEATURE_EXT_HDR_OFF
    PciePfX2DataLinkFeatureCapOff_t pciePfX2DataLinkFeatureCapOff;          // 0x3E8 : DATA_LINK_FEATURE_CAP_OFF / DATA_LINK_FEATURE_CAP_OFF
    PciePfX2DataLinkFeatureStatusOff_t pciePfX2DataLinkFeatureStatusOff;    // 0x3EC : DATA_LINK_FEATURE_STATUS_OFF / DATA_LINK_FEATURE_STATUS_OFF
    uint8_t rsvd3f0[784];                                                   // 0x3F0 : rsvd_3f0 / rsvd_3f0
    PciePfX2AckLatencyTimerOff_t pciePfX2AckLatencyTimerOff;                // 0x700 : ACK_LATENCY_TIMER_OFF / ACK_LATENCY_TIMER_OFF
    uint32_t pciePfX2VendorSpecDllpOffVendorSpecDllp;                       // 0x704 : VENDOR_SPEC_DLLP_OFF / VENDOR_SPEC_DLLP_OFF
    PciePfX2PortForceOff_t pciePfX2PortForceOff;                            // 0x708 : PORT_FORCE_OFF / PORT_FORCE_OFF
    PciePfX2AckFAspmCtrlOff_t pciePfX2AckFAspmCtrlOff;                      // 0x70C : ACK_F_ASPM_CTRL_OFF / ACK_F_ASPM_CTRL_OFF
    PciePfX2PortLinkCtrlOff_t pciePfX2PortLinkCtrlOff;                      // 0x710 : PORT_LINK_CTRL_OFF / PORT_LINK_CTRL_OFF
    PciePfX2LaneSkewOff_t pciePfX2LaneSkewOff;                              // 0x714 : LANE_SKEW_OFF / LANE_SKEW_OFF
    PciePfX2TimerCtrlMaxFuncNumOff_t pciePfX2TimerCtrlMaxFuncNumOff;        // 0x718 : TIMER_CTRL_MAX_FUNC_NUM_OFF / TIMER_CTRL_MAX_FUNC_NUM_OFF
    PciePfX2SymbolTimerFilter1Off_t pciePfX2SymbolTimerFilter1Off;          // 0x71C : SYMBOL_TIMER_FILTER_1_OFF / SYMBOL_TIMER_FILTER_1_OFF
    uint32_t pciePfX2FilterMask2OffMaskRadm2;                               // 0x720 : FILTER_MASK_2_OFF / FILTER_MASK_2_OFF
    PciePfX2AmbaMulObDecompNpSubReqCtrlOff_t pciePfX2AmbaMulObDecompNpSubReqCtrlOff;// 0x724 : AMBA_MUL_OB_DECOMP_NP_SUB_REQ_CTRL_OFF / AMBA_MUL_OB_DECOMP_NP_SUB_REQ_CTRL_OFF
    uint32_t pciePfX2PlDebug0OffDebReg0;                                    // 0x728 : PL_DEBUG0_OFF / PL_DEBUG0_OFF
    uint32_t pciePfX2PlDebug1OffDebReg1;                                    // 0x72C : PL_DEBUG1_OFF / PL_DEBUG1_OFF
    PciePfX2TxPFcCreditStatusOff_t pciePfX2TxPFcCreditStatusOff;            // 0x730 : TX_P_FC_CREDIT_STATUS_OFF / TX_P_FC_CREDIT_STATUS_OFF
    PciePfX2TxNpFcCreditStatusOff_t pciePfX2TxNpFcCreditStatusOff;          // 0x734 : TX_NP_FC_CREDIT_STATUS_OFF / TX_NP_FC_CREDIT_STATUS_OFF
    PciePfX2TxCplFcCreditStatusOff_t pciePfX2TxCplFcCreditStatusOff;        // 0x738 : TX_CPL_FC_CREDIT_STATUS_OFF / TX_CPL_FC_CREDIT_STATUS_OFF
    PciePfX2QueueStatusOff_t pciePfX2QueueStatusOff;                        // 0x73C : QUEUE_STATUS_OFF / QUEUE_STATUS_OFF
    PciePfX2VcTxArbi1Off_t pciePfX2VcTxArbi1Off[2];                         // 0x740 : VC_TX_ARBI_1_OFF / VC_TX_ARBI_1_OFF
    PciePfX2Vc0PRxQCtrlOff_t pciePfX2Vc0PRxQCtrlOff;                        // 0x748 : VC0_P_RX_Q_CTRL_OFF / VC0_P_RX_Q_CTRL_OFF
    PciePfX2Vc0NpRxQCtrlOff_t pciePfX2Vc0NpRxQCtrlOff;                      // 0x74C : VC0_NP_RX_Q_CTRL_OFF / VC0_NP_RX_Q_CTRL_OFF
    PciePfX2Vc0CplRxQCtrlOff_t pciePfX2Vc0CplRxQCtrlOff;                    // 0x750 : VC0_CPL_RX_Q_CTRL_OFF / VC0_CPL_RX_Q_CTRL_OFF
    uint8_t rsvd754[184];                                                   // 0x754 : rsvd_754 / rsvd_754
    PciePfX2Gen2CtrlOff_t pciePfX2Gen2CtrlOff;                              // 0x80C : GEN2_CTRL_OFF / GEN2_CTRL_OFF
    uint32_t pciePfX2PhyStatusOffPhyStatus;                                 // 0x810 : PHY_STATUS_OFF / PHY_STATUS_OFF
    uint32_t pciePfX2PhyControlOffPhyControl;                               // 0x814 : PHY_CONTROL_OFF / PHY_CONTROL_OFF
    uint8_t rsvd818[4];                                                     // 0x818 : rsvd_818 / rsvd_818
    PciePfX2TrgtMapCtrlOff_t pciePfX2TrgtMapCtrlOff;                        // 0x81C : TRGT_MAP_CTRL_OFF / TRGT_MAP_CTRL_OFF
    uint8_t rsvd820[108];                                                   // 0x820 : rsvd_820 / rsvd_820
    PciePfX2ClockGatingCtrlOff_t pciePfX2ClockGatingCtrlOff;                // 0x88C : CLOCK_GATING_CTRL_OFF / CLOCK_GATING_CTRL_OFF
    PciePfX2Gen3RelatedOff_t pciePfX2Gen3RelatedOff;                        // 0x890 : GEN3_RELATED_OFF / GEN3_RELATED_OFF
    uint8_t rsvd894[20];                                                    // 0x894 : rsvd_894 / rsvd_894
    PciePfX2Gen3EqControlOff_t pciePfX2Gen3EqControlOff;                    // 0x8A8 : GEN3_EQ_CONTROL_OFF / GEN3_EQ_CONTROL_OFF
    uint8_t rsvd8ac[8];                                                     // 0x8AC : rsvd_8ac / rsvd_8ac
    PciePfX2OrderRuleCtrlOff_t pciePfX2OrderRuleCtrlOff;                    // 0x8B4 : ORDER_RULE_CTRL_OFF / ORDER_RULE_CTRL_OFF
    PciePfX2PipeLoopbackControlOff_t pciePfX2PipeLoopbackControlOff;        // 0x8B8 : PIPE_LOOPBACK_CONTROL_OFF / PIPE_LOOPBACK_CONTROL_OFF
    PciePfX2MiscControl1Off_t pciePfX2MiscControl1Off;                      // 0x8BC : MISC_CONTROL_1_OFF / MISC_CONTROL_1_OFF
    PciePfX2MultiLaneControlOff_t pciePfX2MultiLaneControlOff;              // 0x8C0 : MULTI_LANE_CONTROL_OFF / MULTI_LANE_CONTROL_OFF
    PciePfX2PhyInteropCtrlOff_t pciePfX2PhyInteropCtrlOff;                  // 0x8C4 : PHY_INTEROP_CTRL_OFF / PHY_INTEROP_CTRL_OFF
    PciePfX2TrgtCplLutDeleteEntryOff_t pciePfX2TrgtCplLutDeleteEntryOff;    // 0x8C8 : TRGT_CPL_LUT_DELETE_ENTRY_OFF / TRGT_CPL_LUT_DELETE_ENTRY_OFF
    PciePfX2LinkFlushControlOff_t pciePfX2LinkFlushControlOff;              // 0x8CC : LINK_FLUSH_CONTROL_OFF / LINK_FLUSH_CONTROL_OFF
    PciePfX2AmbaErrorResponseDefaultOff_t pciePfX2AmbaErrorResponseDefaultOff;// 0x8D0 : AMBA_ERROR_RESPONSE_DEFAULT_OFF / AMBA_ERROR_RESPONSE_DEFAULT_OFF
    PciePfX2AmbaLinkTimeoutOff_t pciePfX2AmbaLinkTimeoutOff;                // 0x8D4 : AMBA_LINK_TIMEOUT_OFF / AMBA_LINK_TIMEOUT_OFF
    PciePfX2AmbaOrderingCtrlOff_t pciePfX2AmbaOrderingCtrlOff;              // 0x8D8 : AMBA_ORDERING_CTRL_OFF / AMBA_ORDERING_CTRL_OFF
    uint8_t rsvd8dc[4];                                                     // 0x8DC : rsvd_8dc / rsvd_8dc
    PciePfX2CoherencyControl1Off_t pciePfX2CoherencyControl1Off;            // 0x8E0 : COHERENCY_CONTROL_1_OFF / COHERENCY_CONTROL_1_OFF
    uint32_t pciePfX2CoherencyControl2OffCfgMemtypeBoundaryHighAddr;        // 0x8E4 : COHERENCY_CONTROL_2_OFF / COHERENCY_CONTROL_2_OFF
    PciePfX2CoherencyControl3Off_t pciePfX2CoherencyControl3Off;            // 0x8E8 : COHERENCY_CONTROL_3_OFF / COHERENCY_CONTROL_3_OFF
    uint8_t rsvd8ec[4];                                                     // 0x8EC : rsvd_8ec / rsvd_8ec
    PciePfX2AxiMstrMsgAddrLowOff_t pciePfX2AxiMstrMsgAddrLowOff;            // 0x8F0 : AXI_MSTR_MSG_ADDR_LOW_OFF / AXI_MSTR_MSG_ADDR_LOW_OFF
    uint32_t pciePfX2AxiMstrMsgAddrHighOffCfgAximstrMsgAddrHigh;            // 0x8F4 : AXI_MSTR_MSG_ADDR_HIGH_OFF / AXI_MSTR_MSG_ADDR_HIGH_OFF
    uint32_t pciePfX2PcieVersionNumberOffVersionNumber;                     // 0x8F8 : PCIE_VERSION_NUMBER_OFF / PCIE_VERSION_NUMBER_OFF
    uint32_t pciePfX2PcieVersionTypeOffVersionType;                         // 0x8FC : PCIE_VERSION_TYPE_OFF / PCIE_VERSION_TYPE_OFF
    uint8_t rsvd900[528];                                                   // 0x900 : rsvd_900 / rsvd_900
    PciePfX2PlAppBusDevNumStatusOff_t pciePfX2PlAppBusDevNumStatusOff;      // 0xB10 : PL_APP_BUS_DEV_NUM_STATUS_OFF / PL_APP_BUS_DEV_NUM_STATUS_OFF
    uint8_t rsvdB14[8];                                                     // 0xB14 : rsvd_b14 / rsvd_b14
    PciePfX2PcipmTrafficCtrlOff_t pciePfX2PcipmTrafficCtrlOff;              // 0xB1C : PCIPM_TRAFFIC_CTRL_OFF / PCIPM_TRAFFIC_CTRL_OFF
    uint8_t rsvdB20[16];                                                    // 0xB20 : rsvd_b20 / rsvd_b20
    PciePfX2PlLtrLatencyOff_t pciePfX2PlLtrLatencyOff;                      // 0xB30 : PL_LTR_LATENCY_OFF / PL_LTR_LATENCY_OFF
    uint8_t rsvdB34[12];                                                    // 0xB34 : rsvd_b34 / rsvd_b34
    PciePfX2AuxClkFreqOff_t pciePfX2AuxClkFreqOff;                          // 0xB40 : AUX_CLK_FREQ_OFF / AUX_CLK_FREQ_OFF
    PciePfX2L1SubstatesOff_t pciePfX2L1SubstatesOff;                        // 0xB44 : L1_SUBSTATES_OFF / L1_SUBSTATES_OFF
    PciePfX2PowerdownCtrlStatusOff_t pciePfX2PowerdownCtrlStatusOff;        // 0xB48 : POWERDOWN_CTRL_STATUS_OFF / POWERDOWN_CTRL_STATUS_OFF
    uint8_t rsvdB4c[52];                                                    // 0xB4C : rsvd_b4c / rsvd_b4c
    PciePfX2Gen4LaneMargining1Off_t pciePfX2Gen4LaneMargining1Off;          // 0xB80 : GEN4_LANE_MARGINING_1_OFF / GEN4_LANE_MARGINING_1_OFF
    PciePfX2Gen4LaneMargining2Off_t pciePfX2Gen4LaneMargining2Off;          // 0xB84 : GEN4_LANE_MARGINING_2_OFF / GEN4_LANE_MARGINING_2_OFF
    uint8_t rsvdB88[8];                                                     // 0xB88 : rsvd_b88 / rsvd_b88
    PciePfX2PipeRelatedOff_t pciePfX2PipeRelatedOff;                        // 0xB90 : PIPE_RELATED_OFF / PIPE_RELATED_OFF
} PciePfX2_t;

COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2CardbusCisPtrCardbusCisPointer)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2DataVpdData)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2SerNumDw1SnSerNumReg1Dw)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2SerNumDw2SnSerNumReg2Dw)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2LaneErrStatus)==0x170,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Pl16gCapability)==0x17C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Pl16gControl)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Pl16gLcDparStatus)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Pl16gFirstRetimerDparStatus)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Pl16gSecondRetimerDparStatus)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2DpaLatIndX1Indicator1)==0x27C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2EventCounterDataEventCounterData)==0x2B8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2TimeBasedAnalysisDataTimeBasedAnalysisData)==0x2C0,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2TimeBasedAnalysisData6332TimeBasedAnalysisData6332)==0x2C4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ComparePointH0Einj6ComparePointH0)==0x2F8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ComparePointH1Einj6ComparePointH1)==0x2FC,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ComparePointH2Einj6ComparePointH2)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ComparePointH3Einj6ComparePointH3)==0x304,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6CompareValueH0Einj6CompareValueH0)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6CompareValueH1Einj6CompareValueH1)==0x30C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6CompareValueH2Einj6CompareValueH2)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6CompareValueH3Einj6CompareValueH3)==0x314,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangePointH0Einj6ChangePointH0)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangePointH1Einj6ChangePointH1)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangePointH2Einj6ChangePointH2)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangePointH3Einj6ChangePointH3)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangeValueH0Einj6ChangeValueH0)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangeValueH1Einj6ChangeValueH1)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangeValueH2Einj6ChangeValueH2)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2Einj6ChangeValueH3Einj6ChangeValueH3)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2VendorSpecDllpOffVendorSpecDllp)==0x704,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2FilterMask2OffMaskRadm2)==0x720,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PlDebug0OffDebReg0)==0x728,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PlDebug1OffDebReg1)==0x72C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PhyStatusOffPhyStatus)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PhyControlOffPhyControl)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2TrgtMapCtrlOff)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2CoherencyControl2OffCfgMemtypeBoundaryHighAddr)==0x8E4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2AxiMstrMsgAddrHighOffCfgAximstrMsgAddrHigh)==0x8F4,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PcieVersionNumberOffVersionNumber)==0x8F8,"check register structure offset");
COMPILE_ASSERT(offsetof(PciePfX2_t,pciePfX2PcieVersionTypeOffVersionType)==0x8FC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PciePfX2_t rPciePfX2; ///< 0x12000000
