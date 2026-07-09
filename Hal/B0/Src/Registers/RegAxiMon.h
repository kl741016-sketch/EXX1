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
//! @brief axi_mon_regs Registers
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
        uint32_t OB_PCIE_AXI_RD_CNT_P0       :7;      ///<BIT [6:0] OB_PCIe_AXI_RD_CNT_P0
        uint32_t RESERVED_6                  :1;      ///<BIT [7] RESERVED_6
        uint32_t OB_PCIE_AXI_WR_CNT_P0       :7;      ///<BIT [14:8] OB_PCIe_AXI_WR_CNT_P0
        uint32_t RESERVED_5                  :1;      ///<BIT [15] RESERVED_5
        uint32_t OB_NVME_AXI_RD_CNT_P0       :7;      ///<BIT [22:16] OB_NVMe_AXI_RD_CNT_P0
        uint32_t RESERVED_4                  :1;      ///<BIT [23] RESERVED_4
        uint32_t OB_NVME_AXI_WR_CNT_P0       :7;      ///<BIT [30:24] OB_NVMe_AXI_WR_CNT_P0
        uint32_t RESERVED_3                  :1;      ///<BIT [31] RESERVED_3
    } b;
} AxiOutboundPendingTransactionCounterMonitorPort0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXI_IB_MON_RD_EN_P0         :1;      ///<BIT [0] AXI_IB_MON_RD_EN_P0
        uint32_t AXI_IB_MON_WR_EN_P0         :1;      ///<BIT [1] AXI_IB_MON_WR_EN_P0
        uint32_t AXI_IB_MON_RD_TIMER_EN_P0   :1;      ///<BIT [2] AXI_IB_MON_RD_TIMER_EN_P0
        uint32_t AXI_IB_MON_WR_TIMER_EN_P0   :1;      ///<BIT [3] AXI_IB_MON_WR_TIMER_EN_P0
        uint32_t AXI_OB_MON_RD_EN_P0         :1;      ///<BIT [4] AXI_OB_MON_RD_EN_P0
        uint32_t AXI_OB_MON_WR_EN_P0         :1;      ///<BIT [5] AXI_OB_MON_WR_EN_P0
        uint32_t AXI_OB_MON_RD_TIMER_EN_P0   :1;      ///<BIT [6] AXI_OB_MON_RD_TIMER_EN_P0
        uint32_t AXI_OB_MON_WR_TIMER_EN_P0   :1;      ///<BIT [7] AXI_OB_MON_WR_TIMER_EN_P0
        uint32_t AXI_IB_MON_RD_EN_P1         :1;      ///<BIT [8] AXI_IB_MON_RD_EN_P1
        uint32_t AXI_IB_MON_WR_EN_P1         :1;      ///<BIT [9] AXI_IB_MON_WR_EN_P1
        uint32_t AXI_IB_MON_RD_TIMER_EN_P1   :1;      ///<BIT [10] AXI_IB_MON_RD_TIMER_EN_P1
        uint32_t AXI_IB_MON_WR_TIMER_EN_P1   :1;      ///<BIT [11] AXI_IB_MON_WR_TIMER_EN_P1
        uint32_t AXI_OB_MON_RD_EN_P1         :1;      ///<BIT [12] AXI_OB_MON_RD_EN_P1
        uint32_t AXI_OB_MON_WR_EN_P1         :1;      ///<BIT [13] AXI_OB_MON_WR_EN_P1
        uint32_t AXI_OB_MON_RD_TIMER_EN_P1   :1;      ///<BIT [14] AXI_OB_MON_RD_TIMER_EN_P1
        uint32_t AXI_OB_MON_WR_TIMER_EN_P1   :1;      ///<BIT [15] AXI_OB_MON_WR_TIMER_EN_P1
        uint32_t AXI_MONITOR_CONTROL_0_RESERVED :13;     ///<BIT [28:16] AXI_Monitor_Control_0_RESERVED
        uint32_t MON_SEL                     :3;      ///<BIT [31:29] mon_sel
    } b;
} AxiMonitorControl0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXI_IB_MON_RST_P0           :1;      ///<BIT [0] AXI_IB_MON_RST_P0
        uint32_t AXI_IB_MON_RST_P1           :1;      ///<BIT [1] AXI_IB_MON_RST_P1
        uint32_t CLR_TIMEOUT_IB_P0           :1;      ///<BIT [2] CLR_TIMEOUT_IB_P0
        uint32_t CLR_TIMEOUT_IB_P1           :1;      ///<BIT [3] CLR_TIMEOUT_IB_P1
        uint32_t RESET_FW_CONTROL_P0         :1;      ///<BIT [4] RESET_FW_CONTROL_P0
        uint32_t RESET_FW_CONTROL_P1         :1;      ///<BIT [5] RESET_FW_CONTROL_P1
        uint32_t AXI_IB_MON_FLR_RST_EN_P0    :1;      ///<BIT [6] AXI_IB_MON_FLR_RST_EN_P0
        uint32_t AXI_IB_MON_FLR_RST_EN_P1    :1;      ///<BIT [7] AXI_IB_MON_FLR_RST_EN_P1
        uint32_t AXI_OB_MON_RST_P0           :1;      ///<BIT [8] AXI_OB_MON_RST_P0
        uint32_t AXI_OB_MON_RST_P1           :1;      ///<BIT [9] AXI_OB_MON_RST_P1
        uint32_t CLR_TIMEOUT_OB_P0           :1;      ///<BIT [10] CLR_TIMEOUT_OB_P0
        uint32_t CLR_TIMEOUT_OB_P1           :1;      ///<BIT [11] CLR_TIMEOUT_OB_P1
        uint32_t AXI_OB_MON_WARM_RST_EN_P0   :1;      ///<BIT [12] AXI_OB_MON_WARM_RST_EN_P0
        uint32_t AXI_OB_MON_WARM_RST_EN_P1   :1;      ///<BIT [13] AXI_OB_MON_WARM_RST_EN_P1
        uint32_t AXI_MONITOR_CONTROL_1_RESERVED_14 :1;      ///<BIT [14] AXI_Monitor_Control_1_RESERVED_14
        uint32_t AXI_MONITOR_CONTROL_1_RESERVED_15 :1;      ///<BIT [15] AXI_Monitor_Control_1_RESERVED_15
        uint32_t AXI_MON_ERR_RESPONSE_EN_P0  :1;      ///<BIT [16] AXI_MON_ERR_RESPONSE_EN_P0
        uint32_t AXI_MON_ERR_RESPONSE_EN_P1  :1;      ///<BIT [17] AXI_MON_ERR_RESPONSE_EN_P1
        uint32_t CLR_AXI_WARM_RST_DET_P0     :1;      ///<BIT [18] CLR_AXI_WARM_RST_DET_P0
        uint32_t CLR_AXI_WARM_RST_DET_P1     :1;      ///<BIT [19] CLR_AXI_WARM_RST_DET_P1
        uint32_t BUS_TIMEOUT_HANDLING_EN_P0  :1;      ///<BIT [20] BUS_TIMEOUT_HANDLING_EN_P0
        uint32_t BUS_TIMEOUT_HANDLING_EN_P1  :1;      ///<BIT [21] BUS_TIMEOUT_HANDLING_EN_P1
        uint32_t AXI_MONITOR_CONTROL_1_RESERVED :10;     ///<BIT [31:22] AXI_Monitor_Control_1_RESERVED
    } b;
} AxiMonitorControl1_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t X4_MSTR_AREADY_TIMEOUT      :1;      ///<BIT [0] X4_MSTR_AREADY_TIMEOUT
        uint32_t X4_MSTR_RREADY_TIMEOUT      :1;      ///<BIT [1] X4_MSTR_RREADY_TIMEOUT
        uint32_t X4_MSTR_RVALID_TIMEOUT      :1;      ///<BIT [2] X4_MSTR_RVALID_TIMEOUT
        uint32_t X4_MSTR_AWREADY_TIMEOUT     :1;      ///<BIT [3] X4_MSTR_AWREADY_TIMEOUT
        uint32_t X4_MSTR_BREADY_TIMEOUT      :1;      ///<BIT [4] X4_MSTR_BREADY_TIMEOUT
        uint32_t X4_MSTR_WVALID_TIMEOUT      :1;      ///<BIT [5] X4_MSTR_WVALID_TIMEOUT
        uint32_t X4_MSTR_WREADY_TIMEOUT      :1;      ///<BIT [6] X4_MSTR_WREADY_TIMEOUT
        uint32_t AXI_MONITOR_DEBUG_STATUS_7RESERVED :1;      ///<BIT [7] AXI_Monitor_Debug_Status_7RESERVED
        uint32_t X2_MSTR_AREADY_TIMEOUT      :1;      ///<BIT [8] X2_MSTR_AREADY_TIMEOUT
        uint32_t X2_MSTR_RREADY_TIMEOUT      :1;      ///<BIT [9] X2_MSTR_RREADY_TIMEOUT
        uint32_t X2_MSTR_RVALID_TIMEOUT      :1;      ///<BIT [10] X2_MSTR_RVALID_TIMEOUT
        uint32_t X2_MSTR_AWREADY_TIMEOUT     :1;      ///<BIT [11] X2_MSTR_AWREADY_TIMEOUT
        uint32_t X2_MSTR_BREADY_TIMEOUT      :1;      ///<BIT [12] X2_MSTR_BREADY_TIMEOUT
        uint32_t X2_MSTR_WVALID_TIMEOUT      :1;      ///<BIT [13] X2_MSTR_WVALID_TIMEOUT
        uint32_t X2_MSTR_WREADY_TIMEOUT      :1;      ///<BIT [14] X2_MSTR_WREADY_TIMEOUT
        uint32_t AXI_MONITOR_DEBUG_STATUS_RSVD_15 :1;      ///<BIT [15] AXI_Monitor_Debug_Status_RSVD_15
        uint32_t X4_SLV_AREADY_TIMEOUT       :1;      ///<BIT [16] X4_SLV_AREADY_TIMEOUT
        uint32_t X4_SLV_RREADY_TIMEOUT       :1;      ///<BIT [17] X4_SLV_RREADY_TIMEOUT
        uint32_t X4_SLV_RVALID_TIMEOUT       :1;      ///<BIT [18] X4_SLV_RVALID_TIMEOUT
        uint32_t X4_SLV_AWREADY_TIMEOUT      :1;      ///<BIT [19] X4_SLV_AWREADY_TIMEOUT
        uint32_t X4_SLV_BVALID_TIMEOUT       :1;      ///<BIT [20] X4_SLV_BVALID_TIMEOUT
        uint32_t X4_SLV_WVALID_TIMEOUT       :1;      ///<BIT [21] X4_SLV_WVALID_TIMEOUT
        uint32_t X4_SLV_WREADY_TIMEOUT       :1;      ///<BIT [22] X4_SLV_WREADY_TIMEOUT
        uint32_t AXI_MONITOR_DEBUG_STATUS_RSVD_23 :1;      ///<BIT [23] AXI_Monitor_Debug_Status_RSVD_23
        uint32_t X2_SLV_AREADY_TIMEOUT       :1;      ///<BIT [24] X2_SLV_AREADY_TIMEOUT
        uint32_t X2_SLV_RREADY_TIMEOUT       :1;      ///<BIT [25] X2_SLV_RREADY_TIMEOUT
        uint32_t X2_SLV_RVALID_TIMEOUT       :1;      ///<BIT [26] X2_SLV_RVALID_TIMEOUT
        uint32_t X2_SLV_AWREADY_TIMEOUT      :1;      ///<BIT [27] X2_SLV_AWREADY_TIMEOUT
        uint32_t X2_SLV_BVALID_TIMEOUT       :1;      ///<BIT [28] X2_SLV_BVALID_TIMEOUT
        uint32_t X2_SLV_WVALID_TIMEOUT       :1;      ///<BIT [29] X2_SLV_WVALID_TIMEOUT
        uint32_t X2_SLV_WREADY_TIMEOUT       :1;      ///<BIT [30] X2_SLV_WREADY_TIMEOUT
        uint32_t AXI_MONITOR_DEBUG_STATUS_RSVD_31 :1;      ///<BIT [31] AXI_Monitor_Debug_Status_RSVD_31
    } b;
} AxiMonitorDebugStatus_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIS_REMAP_P0                :1;      ///<BIT [0] DIS_REMAP_P0
        uint32_t DIS_REMAP_P1                :1;      ///<BIT [1] DIS_REMAP_P1
        uint32_t DIS_ERR_MASK_P0             :1;      ///<BIT [2] DIS_ERR_MASK_P0
        uint32_t DIS_ERR_MASK_P1             :1;      ///<BIT [3] DIS_ERR_MASK_P1
        uint32_t RESET_MASK_FIFO_P0          :1;      ///<BIT [4] RESET_MASK_FIFO_P0
        uint32_t RESET_MASK_FIFO_P1          :1;      ///<BIT [5] RESET_MASK_FIFO_P1
        uint32_t TEST_MUX_SEL                :3;      ///<BIT [8:6] TEST_MUX_SEL
        uint32_t ERR_ADDR_MUX_SEL            :2;      ///<BIT [10:9] ERR_ADDR_MUX_SEL
        uint32_t CLR_ERR_ADDR_LOCK_OB        :1;      ///<BIT [11] CLR_ERR_ADDR_LOCK_OB
        uint32_t CLR_ERR_ADDR_LOCK_IB        :1;      ///<BIT [12] CLR_ERR_ADDR_LOCK_IB
        uint32_t NVME_WRAPPER_MISC_CONTROL_14RESERVED :2;      ///<BIT [14:13] NVMe_Wrapper_Misc_Control_14RESERVED
        uint32_t NVME_RESET                  :1;      ///<BIT [15] NVME_RESET
        uint32_t MAES_RESET                  :1;      ///<BIT [16] MAES_RESET
        uint32_t HWLL_RESET                  :1;      ///<BIT [17] HWLL_RESET
        uint32_t CLR_REMAP_RESET_DET_P0      :1;      ///<BIT [18] CLR_REMAP_RESET_DET_P0
        uint32_t CLR_REMAP_RESET_DET_P1      :1;      ///<BIT [19] CLR_REMAP_RESET_DET_P1
        uint32_t NVME_WRAPPER_MISC_CONTROL_RESERVED1 :9;      ///<BIT [28:20] NVME_Wrapper_Misc_Control_RESERVED1
        uint32_t PAUSE_OB_P0                 :1;      ///<BIT [29] PAUSE_OB_P0
        uint32_t PAUSE_OB_P1                 :1;      ///<BIT [30] PAUSE_OB_P1
        uint32_t NVME_WRAPPER_MISC_CONTROL_RESERVED0 :1;      ///<BIT [31] NVME_Wrapper_Misc_Control_RESERVED0
    } b;
} NvmeWrapperMiscControl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MC_PCIE_SB_CONTR_6_14_0     :15;     ///<BIT [14:0] MC_PCIe_SB_CONTR_6_14_0
        uint32_t MC_PCIE_SIDEBAND_CONTROL_6_15RESERVED :1;      ///<BIT [15] MC_PCIe_SIDEBAND_CONTROL_6_15RESERVED
        uint32_t MC_PCIE_SB_CONTR_6_30_16    :15;     ///<BIT [30:16] MC_PCIe_SB_CONTR_6_30_16
        uint32_t MC_PCIE_SIDEBAND_CONTROL_6_RSVD_31 :1;      ///<BIT [31] MC_PCIe_SIDEBAND_CONTROL_6_RSVD_31
    } b;
} McPcieSidebandControl6_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MC_PCIE_SB_CONTR_9_1_0      :2;      ///<BIT [1:0] MC_PCIe_SB_CONTR_9_1_0
        uint32_t MC_PCIE_SB_CONTR_9_3_2      :2;      ///<BIT [3:2] MC_PCIe_SB_CONTR_9_3_2
        uint32_t MC_PCIE_SIDEBAND_CONTROL_9_RESERVED :28;     ///<BIT [31:4] MC_PCIe_SIDEBAND_CONTROL_9_RESERVED
    } b;
} McPcieSidebandControl9_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLR_PF_UNPAUSE              :32;     ///<BIT [15:0] FLR_PF_UNPAUSE
    } b;
} FlrPhysicalFunctionUnpause_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IB_PCIE_AXI_RD_CNT          :7;      ///<BIT [6:0] IB_PCIe_AXI_RD_CNT
        uint32_t RESERVED_2                  :1;      ///<BIT [7] RESERVED_2
        uint32_t IB_PCIE_AXI_WR_CNT          :7;      ///<BIT [14:8] IB_PCIe_AXI_WR_CNT
        uint32_t RESERVED_1                  :17;     ///<BIT [31:15] RESERVED_1
    } b;
} AxiInboundPendingTransactionCounterMonitor_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HOT_RESET_READ_RESPONSE_HOLD :1;      ///<BIT [0] Hot_Reset_Read_Response_Hold
        uint32_t HOT_RESET_READ_RESPONSE_ERROR_MASK :1;      ///<BIT [1] Hot_Reset_Read_Response_Error_Mask
        uint32_t HOT_RESET_READ_DATA_MASK    :1;      ///<BIT [2] Hot_Reset_Read_Data_Mask
        uint32_t FLR_READ_RESPONSE_HOLD      :1;      ///<BIT [3] FLR_Read_Response_Hold
        uint32_t FLR_READ_RESPONSE_ERROR_MASK :1;      ///<BIT [4] FLR_Read_Response_Error_Mask
        uint32_t FLR_READ_DATA_MASK          :1;      ///<BIT [5] FLR_Read_Data_Mask
        uint32_t RESERVED_9                  :10;     ///<BIT [15:6] RESERVED_9
        uint32_t FLR_ENHNACE_DISABLE         :1;      ///<BIT [16] FLR_Enhnace_Disable
        uint32_t RESERVED_8                  :15;     ///<BIT [31:17] RESERVED_8
    } b;
} FwOutboundReadResponseControl_t;

typedef struct
{
    AxiMonitorControl0_t axiMonitorControl0;                                // 0x0 : AXI_Monitor_Control_0 / AXI_Monitor_Control_0
    AxiMonitorControl1_t axiMonitorControl1;                                // 0x4 : AXI_Monitor_Control_1 / AXI_Monitor_Control_1
    AxiMonitorDebugStatus_t axiMonitorDebugStatus;                          // 0x8 : AXI_Monitor_Debug_Status / AXI_Monitor_Debug_Status
    uint32_t axiMonRsvdReserved;                                            // 0xC : RSVD / RSVD
    uint32_t undefinedWriteLow;                                             // 0x10 : undefined_write_low / undefined_write_low
    uint32_t undefinedWriteHigh;                                            // 0x14 : undefined_write_high / undefined_write_high
    NvmeWrapperMiscControl_t nvmeWrapperMiscControl;                        // 0x18 : NVMe_Wrapper_Misc_Control / NVMe_Wrapper_Misc_Control
    uint32_t mcPcieSidebandControl0McPcieSbContr0;                          // 0x1C : MC_PCIe_SIDEBAND_CONTROL_0 / MC_PCIe_SIDEBAND_CONTROL_0
    uint32_t mcPcieSidebandControl1McPcieSbContr1;                          // 0x20 : MC_PCIe_SIDEBAND_CONTROL_1 / MC_PCIe_SIDEBAND_CONTROL_1
    uint32_t mcPcieSidebandControl2McPcieSbContr2;                          // 0x24 : MC_PCIe_SIDEBAND_CONTROL_2 / MC_PCIe_SIDEBAND_CONTROL_2
    uint32_t mcPcieSidebandControl3McPcieSbContr3;                          // 0x28 : MC_PCIe_SIDEBAND_CONTROL_3 / MC_PCIe_SIDEBAND_CONTROL_3
    uint32_t mcPcieSidebandControl4McPcieSbContr4;                          // 0x2C : MC_PCIe_SIDEBAND_CONTROL_4 / MC_PCIe_SIDEBAND_CONTROL_4
    uint32_t mcPcieSidebandControl5McPcieSbContr5;                          // 0x30 : MC_PCIe_SIDEBAND_CONTROL_5 / MC_PCIe_SIDEBAND_CONTROL_5
    McPcieSidebandControl6_t mcPcieSidebandControl6;                        // 0x34 : MC_PCIe_SIDEBAND_CONTROL_6 / MC_PCIe_SIDEBAND_CONTROL_6
    uint32_t mcPcieSidebandControl7McPcieSbContr7;                          // 0x38 : MC_PCIe_SIDEBAND_CONTROL_7 / MC_PCIe_SIDEBAND_CONTROL_7
    uint32_t mcPcieSidebandControl8McPcieSbContr8;                          // 0x3C : MC_PCIe_SIDEBAND_CONTROL_8 / MC_PCIe_SIDEBAND_CONTROL_8
    McPcieSidebandControl9_t mcPcieSidebandControl9;                        // 0x40 : MC_PCIe_SIDEBAND_CONTROL_9 / MC_PCIe_SIDEBAND_CONTROL_9
    uint32_t pcieErrorLoggingAddressLowPcieErrAddressLow;                   // 0x44 : PCIe_Error_Logging_Address_Low / PCIe_Error_Logging_Address_Low
    uint32_t pcieErrorLoggingAddressHighPcieErrAddressHigh;                 // 0x48 : PCIe_Error_Logging_Address_High / PCIe_Error_Logging_Address_High
    uint8_t rsvd4c[16];                                                     // 0x4C : rsvd_4c / rsvd_4c
    FlrPhysicalFunctionUnpause_t flrPhysicalFunctionUnpause;                // 0x5C : FLR_Physical_Function_Unpause / FLR_Physical_Function_Unpause
    uint32_t undefinedReadAddressLowUndefinedRdAddressLow;                  // 0x60 : Undefined_Read_Address_Low / Undefined_Read_Address_Low
    uint32_t undefinedReadAddressHighUndefinedRdAddressHigh;                // 0x64 : Undefined_Read_Address_High / Undefined_Read_Address_High
    uint32_t flrVirtualFunctionUnpauseFlrVfUnpause;                         // 0x68 : FLR_Virtual_Function_Unpause / FLR_Virtual_Function_Unpause
    uint32_t flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1;          // 0x6C : FLR_Physical_Function_Unpause_Control_1 / FLR_Physical_Function_Unpause_Control_1
    uint8_t rsvd70[8];                                                      // 0x70 : rsvd_70 / rsvd_70
    AxiInboundPendingTransactionCounterMonitor_t axiInboundPendingTransactionCounterMonitor;// 0x78 : AXI_Inbound_Pending_Transaction_Counter_Monitor / AXI_Inbound_Pending_Transaction_Counter_Monitor
    AxiOutboundPendingTransactionCounterMonitorPort0_t axiOutboundPendingTransactionCounterMonitorPort0;// 0x7C : AXI_Outbound_Pending_Transation_Counter_Monitor_Port_0 / AXI_Outbound_Pending_Transaction_Counter_Monitor_Port_0
    uint8_t rsvd80[4];                                                      // 0x80 : rsvd_80 / rsvd_80
    FwOutboundReadResponseControl_t fwOutboundReadResponseControl;          // 0x84 : FW_Outbound_Read_Response_Control / FW_Outbound_Read_Response_Control
    uint8_t rsvd88[4];                                                      // 0x88 : rsvd_88 / rsvd_88
    AxiOutboundPendingTransactionCounterMonitorPort0_t axiOutboundPendingTransactionCounterMonitorPort1;// 0x8C : AXI_Outbound_Pending_Transation_Counter_Monitor_Port_1 / AXI_Outbound_Pending_Transaction_Counter_Monitor_Port_1
} AxiMon_t;

COMPILE_ASSERT(offsetof(AxiMon_t,axiMonitorControl0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,axiMonitorControl1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,axiMonitorDebugStatus)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,axiMonRsvdReserved)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,undefinedWriteLow)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,undefinedWriteHigh)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,nvmeWrapperMiscControl)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl0McPcieSbContr0)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl1McPcieSbContr1)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl2McPcieSbContr2)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl3McPcieSbContr3)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl4McPcieSbContr4)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl5McPcieSbContr5)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl6)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl7McPcieSbContr7)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl8McPcieSbContr8)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,mcPcieSidebandControl9)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,pcieErrorLoggingAddressLowPcieErrAddressLow)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,pcieErrorLoggingAddressHighPcieErrAddressHigh)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,flrPhysicalFunctionUnpause)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,undefinedReadAddressLowUndefinedRdAddressLow)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,undefinedReadAddressHighUndefinedRdAddressHigh)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,flrVirtualFunctionUnpauseFlrVfUnpause)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,axiInboundPendingTransactionCounterMonitor)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(AxiMon_t,fwOutboundReadResponseControl)==0x84,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile AxiMon_t rAxiMon; ///< 0x15020000
extern volatile AxiMon_t rAxiMonFpp; ///< 0xF5020000
