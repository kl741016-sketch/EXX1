#pragma once
//-----------------------------------------------------------------------------
// Copyright (c) 2021 Marvell International Ltd. and its affiliates. All rights reserved.
// The following files are subject to the limited use license agreement by and between Marvell and you, your employer or other entity on behalf of whom you act.
//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.4.2.8828bfa
//
//! @file
//! @brief  Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//NVMe_MI Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IB_HEAD_PTR                 :16;     ///<BIT [15:0] IB_HEAD_PTR
        uint32_t IB_TAIL_PTR                 :16;     ///<BIT [31:16] IB_TAIL_PTR
    } b;
} ManagementInterfaceInboundBufferPort0Pointer_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT_IB_P0_RECEIVED_MSG      :1;      ///<BIT [0] INT_IB_P0_RECEIVED_MSG
        uint32_t INT_IB_P1_RECEIVED_MSG      :1;      ///<BIT [1] INT_IB_P1_RECEIVED_MSG
        uint32_t INT_IB_P0_BUF_FULL          :1;      ///<BIT [2] INT_IB_P0_BUF_FULL
        uint32_t INT_IB_P1_BUF_FULL          :1;      ///<BIT [3] INT_IB_P1_BUF_FULL
        uint32_t INT_IB_ERROR                :1;      ///<BIT [4] INT_IB_ERROR
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] reserved
        uint32_t INT_OB_MSG_DONE             :1;      ///<BIT [16] INT_OB_MSG_DONE
        uint32_t INT_OB_BUF_EMPTY            :1;      ///<BIT [17] INT_OB_BUF_EMPTY
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] reserved
    } b;
} ManagementInterfaceIntrStatus_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT_IB_P0_RECEIVED_MSG_EN   :1;      ///<BIT [0] INT_IB_P0_RECEIVED_MSG_EN
        uint32_t INT_IB_P1_RECEIVED_MSG_EN   :1;      ///<BIT [1] INT_IB_P1_RECEIVED_MSG_EN
        uint32_t INT_IB_P0_BUF_FULL_EN       :1;      ///<BIT [2] INT_IB_P0_BUF_FULL_EN
        uint32_t INT_IB_P1_BUF_FULL_EN       :1;      ///<BIT [3] INT_IB_P1_BUF_FULL_EN
        uint32_t INT_IB_ERROR_EN             :1;      ///<BIT [4] INT_IB_ERROR_EN
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] reserved
        uint32_t INT_OB_MSG_DONE_EN          :1;      ///<BIT [16] INT_OB_MSG_DONE_EN
        uint32_t INT_OB_BUF_EMPTY_EN         :1;      ///<BIT [17] INT_OB_BUF_EMPTY_EN
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] reserved
    } b;
} ManagementInterfaceIntrEnable_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OB_HEAD_PTR                 :16;     ///<BIT [15:0] OB_HEAD_PTR
        uint32_t OB_TAIL_PTR                 :16;     ///<BIT [31:16] OB_TAIL_PTR
    } b;
} ManagementInterfaceOutboundBufferPointer_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_SEL_HDR_34DW            :1;      ///<BIT [0] CFG_SEL_HDR_34DW
        uint32_t WRONG_ADDR_ERROR            :1;      ///<BIT [1] WRONG_ADDR_ERROR
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] reserved
    } b;
} ManagementInterfaceCfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INIT_DONE                   :1;      ///<BIT [0] INIT_DONE
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] reserved
        uint32_t CLEAR_ERROR                 :1;      ///<BIT [16] CLEAR_ERROR
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] reserved
    } b;
} ManagementInterfaceControl_t;

typedef struct
{
    ManagementInterfaceIntrStatus_t managementInterfaceIntrStatus;          // 0x0 : Management_Interface_Interrupt_Status / Management Interface Interrupt Status
    ManagementInterfaceIntrEnable_t managementInterfaceIntrEnable;          // 0x4 : Management_Interface_Interrupt_Enable / Management Interface Interrupt Enable
    uint32_t inboundBufferPort0BaseAddress;                                 // 0x8 : IB_BASE_ADDR_0 / Inbound Buffer Port0 Base Address
    uint32_t inboundBufferPort0LimitAddress;                                // 0xC : IB_LIMIT_ADDR_0 / Inbound Buffer Port 0 Limit Address
    ManagementInterfaceInboundBufferPort0Pointer_t managementInterfaceInboundBufferPort0Pointer;// 0x10 : Management_Interface_Inbound_Buffer_Port_0_Pointer / Management Interface Inbound Buffer Port 0 Pointer
    uint32_t outboundBufferBaseAddress;                                     // 0x14 : OB_BASE_ADDR / Outbound Buffer Base Address
    uint32_t outboundBufferLimitAddress;                                    // 0x18 : OB_LIMIT_ADDR / Outbound Buffer Limit Address
    ManagementInterfaceOutboundBufferPointer_t managementInterfaceOutboundBufferPointer;// 0x1C : Management_Interface_Outbound_Buffer_Pointer / Management Interface Outbound Buffer Pointer
    ManagementInterfaceCfg_t managementInterfaceCfg;                        // 0x20 : Management_Interface_Configuration / Management Interface Configuration
    uint32_t packetManagerLowerAddress;                                     // 0x24 : PKTM_LOWER_ADDR / Packet Manager Lower Address
    uint32_t packetManagerUpperAddress;                                     // 0x28 : PKTM_UPPER_ADDR / Packet Manager Upper Address
    ManagementInterfaceControl_t managementInterfaceControl;                // 0x2C : Management_Interface_Control / Management Interface Control
    uint32_t errorCodeForInboundDatapath;                                   // 0x30 : ERROR_CODE / Error Code for Inbound Datapath
    uint32_t inboundBufferPort1BaseAddress;                                 // 0x34 : IB_BASE_ADDR_1 / Inbound Buffer Port1 Base Address
    uint32_t inboundBufferLimitAddress;                                     // 0x38 : IB_LIMIT_ADDR_1 / Inbound Buffer Limit Address
    ManagementInterfaceInboundBufferPort0Pointer_t managementInterfaceInboundBufferPort1Pointer;// 0x3C : Management_Interface_Inbound_Buffer_Port_1_Pointer / Management Interface Inbound Buffer Port 1 Pointer
} NvmeMi_t;

COMPILE_ASSERT(offsetof(NvmeMi_t,managementInterfaceIntrStatus)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,managementInterfaceIntrEnable)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,inboundBufferPort0BaseAddress)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,inboundBufferPort0LimitAddress)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,outboundBufferBaseAddress)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,outboundBufferLimitAddress)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,managementInterfaceOutboundBufferPointer)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,managementInterfaceCfg)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,packetManagerLowerAddress)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,packetManagerUpperAddress)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,managementInterfaceControl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,errorCodeForInboundDatapath)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,inboundBufferPort1BaseAddress)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeMi_t,inboundBufferLimitAddress)==0x38,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeMi_t rNvmeMi; ///< 0x1501A000
extern volatile NvmeMi_t rNvmeMiFpp; ///< 0xF501A000
