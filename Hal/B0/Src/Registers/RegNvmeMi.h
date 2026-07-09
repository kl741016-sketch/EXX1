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
//! @brief NVMe_Management_Interface_Registers Registers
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
        uint32_t INT_IB_ERROR_FIFO_FULL      :1;      ///<BIT [5] INT_IB_FIFO_FULL_ERROR
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] reserved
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
        uint32_t INT_IB_ERROR_FIFO_FULL_EN   :1;      ///<BIT [5] INT_IB_FIFO_FULL_ERROR_EN
        uint32_t RSVD_5_15                   :10;     ///<BIT [15:6] reserved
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
        uint32_t CFG_IB_SEL_HDR_34DW         :1;      ///<BIT [0] CFG_IB_SEL_HDR_34DW
        uint32_t CFG_WRONG_ADDR_ERROR        :1;      ///<BIT [1] CFG_WRONG_ADDR_ERROR
        uint32_t CFG_OB_SEL_HDR_34DW         :1;      ///<BIT [2] CFG_OB_SEL_HDR_34DW
        uint32_t CFG_IB_SEL_ENDIAN           :1;      ///<BIT [3] CFG_IB_SEL_ENDIAN
        uint32_t CFG_OB_SEL_ENDIAN           :1;      ///<BIT [4] CFG_OB_SEL_ENDIAN
        uint32_t CFG_IGNORE_NON_MSG          :1;      ///<BIT [5] CFG_IGNORE_NON_MSG
        uint32_t CFG_EN_R3_ERR_CHK           :1;      ///<BIT [6] CFG_EN_R3_ERR_CHK
        uint32_t CFG_IB_ERR_ACCESS           :1;      ///<BIT [7] CFG_IB_ERR_ACCESS
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} ManagementInterfaceCfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INIT_DONE                   :1;      ///<BIT [0] INIT_DONE
        uint32_t PAUSE                       :1;      ///<BIT [1] PAUSE, state machine go to init state and waitting for INIT_DONE to resume,
                                                      ///         MI HW Pause, after this field set, no MCTP is process.
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] reserved
        uint32_t SIG_IB_CLEAR_ERROR          :1;      ///<BIT [16] SIG_IB_CLEAR_ERROR, Disable because error request would recovered by retry.
        uint32_t SIG_OB_CLEAR_ERROR          :1;      ///<BIT [17] SIG_OB_CLEAR_ERROR, Disable because error request would recovered by retry.
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] reserved
    } b;
} ManagementInterfaceControl_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PENDING_TAGS                 :16;     ///<BIT [15:0] PENDING_TAGS, inbound tag to write 1, outbound tag to clear 1.
        uint32_t RSVD_16_31                   :16;     ///<BIT [31:16] reserved
    } b;
} ManagementInterfacePendingTags_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IB_STATE_CTRL                :4;     ///<BIT [3:0] INBOUND_STATE_CTRL, write can change ib FSM.
        uint32_t RSVD_4_31                    :28;    ///<BIT [31:16] reserved
    } b;
} ManagementInterfaceInboundCtrol_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OB_STATE_CTRL                :4;     ///<BIT [3:0] ONBOUND_STATE_CTRL, write can change ob FSM.
        uint32_t RSVD_4_31                    :28;    ///<BIT [31:16] reserved
    } b;
} ManagementInterfaceOutboundCtronl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IB_FW_TAIL_PTR               :16;    ///<BIT [15:0] IB_FW_TAIL_PTR
        uint32_t RSVD_16_31                   :16;    ///<BIT [31:16] reserved
    } b;
} ManagementInterfaceInboundFwTailPointer_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_COUNT                   :2;     ///<BIT [2:0] ERROR_COUNT, mi error count.
        uint32_t RSVD_3_31                     :29;    ///<BIT [31:3] reserved
    } b;
} ManagementInterfaceErrorCount_t;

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
    ManagementInterfacePendingTags_t managementInterfacePendingTags;        // 0x40 : PENDING_TAGS, inbound tag to write 1, outbound tag to clear 1.
    ManagementInterfaceInboundCtrol_t managementInterfaceInboundCtrol;      // 0x44 : INBOUND_STATE_CTRL, write can change ib FSM.
    ManagementInterfaceOutboundCtronl_t managementInterfaceOutboundCtrol;   // 0x48 : ONBOUND_STATE_CTRL, write can change ob FSM.
    ManagementInterfaceInboundFwTailPointer_t managementInterfaceInboundFwPointer;  // 0x4C : IB_FW_TAIL_PTR, fw tail pointer
    ManagementInterfaceErrorCount_t managementInterfaceErrorCount;          // 0x50 : ERROR_COUNT, mi error count.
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
