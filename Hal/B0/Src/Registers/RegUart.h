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
//! @brief UART_Registers Registers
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
        uint32_t UART_RCVR_BFR               :8;      ///<BIT [7:0] UART_RCVR_BFR
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] reserved
        uint32_t OVRUN_ERR_MIRR_UART         :1;      ///<BIT [12] OVRUN_ERR_MIRR_UART
        uint32_t PARITY_ERR_DET_UART         :1;      ///<BIT [13] PARITY_ERR_DET_UART
        uint32_t FRAME_ERR_DET_UART          :1;      ///<BIT [14] FRAME_ERR_DET_UART
        uint32_t BREAK_DET_UART              :1;      ///<BIT [15] BREAK_DET_UART
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} UartReceiverBuffer_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UART_TRANS_HLD_UART         :8;      ///<BIT [7:0] UART_TRANS_HLD_UART
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} UartTransmitterHolding_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OVRUN_ERR_INT_EN_UART       :1;      ///<BIT [0] OVRUN_ERR_INT_EN_UART
        uint32_t PARITY_ERR_INT_EN_UART      :1;      ///<BIT [1] PARITY_ERR_INT_EN_UART
        uint32_t FRAME_ERR_INT_EN_UART       :1;      ///<BIT [2] FRAME_ERR_INT_EN_UART
        uint32_t BRK_DET_INT_EN_UART         :1;      ///<BIT [3] BRK_DET_INT_EN_UART
        uint32_t RX_RDY_INT_EN_UART          :1;      ///<BIT [4] RX_RDY_INT_EN_UART
        uint32_t TX_RDY_INT_EN_UART          :1;      ///<BIT [5] TX_RDY_INT_EN_UART
        uint32_t TX_EMPTY_INT_EN_UART        :1;      ///<BIT [6] TX_EMPTY_INT_EN_UART
        uint32_t RXFIFO_HALFFULL_INT_EN_UART :1;      ///<BIT [7] RXFIFO_HALFFULL_INT_EN_UART
        uint32_t TX_HALFFULL_INT_EN_UART     :1;      ///<BIT [8] TX_HALFFULL_INT_EN_UART
        uint32_t TWO_STOP_BITS_UART          :1;      ///<BIT [9] TWO_STOP_BITS_UART
        uint32_t PARITY_EN_UART              :1;      ///<BIT [10] PARITY_EN_UART
        uint32_t SEND_BREAK_SEQ_UART         :1;      ///<BIT [11] SEND_BREAK_SEQ_UART
        uint32_t LOOPBACK_RW_EN_UART         :1;      ///<BIT [12] LOOPBACK_RW_EN_UART
        uint32_t ST_MIRROR_EN_UART           :1;      ///<BIT [13] ST_MIRROR_EN_UART
        uint32_t RXFIFO_RST_UART             :1;      ///<BIT [14] RXFIFO_RST_UART
        uint32_t TXFIFO_RST_UART             :1;      ///<BIT [15] TXFIFO_RST_UART
        uint32_t RX_HFULL_SEL_UART           :2;      ///<BIT [17:16] RX_HFULL_SEL_UART
        uint32_t TX_HFULL_SEL_UART           :2;      ///<BIT [19:18] TX_HFULL_SEL_UART
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] reserved
    } b;
} UartControl_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OVRUN_ERR_UART              :1;      ///<BIT [0] OVRUN_ERR_UART
        uint32_t PARITY_ERR_UART             :1;      ///<BIT [1] PARITY_ERR_UART
        uint32_t FRAME_ERR_UART              :1;      ///<BIT [2] FRAME_ERR_UART
        uint32_t BRK_DET_UART                :1;      ///<BIT [3] BRK_DET_UART
        uint32_t RX_READY_UART               :1;      ///<BIT [4] RX_READY_UART
        uint32_t TX_READY_UART               :1;      ///<BIT [5] TX_READY_UART
        uint32_t TX_EMPTY_UART               :1;      ///<BIT [6] TX_EMPTY_UART
        uint32_t RXFIFO_HALF_FULL_UART       :1;      ///<BIT [7] RXFIFO_HALF_FULL_UART
        uint32_t RXFIFO_FULL_UART            :1;      ///<BIT [8] RXFIFO_FULL_UART
        uint32_t RX_TOGGLE_UART              :1;      ///<BIT [9] RX_TOGGLE_UART
        uint32_t TX_FIFO_HFULL_UART          :1;      ///<BIT [10] TX_FIFO_HFULL_UART
        uint32_t TX_FIFO_FULL_UART           :1;      ///<BIT [11] TX_FIFO_FULL_UART
        uint32_t RX_FIFO_EMPTY_UART          :1;      ///<BIT [12] RX_FIFO_EMPTY_UART
        uint32_t TX_FIFO_EMPTY_UART          :1;      ///<BIT [13] TX_FIFO_EMPTY_UART
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] reserved
    } b;
} UartStatus_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAUD_RATE_DIV_UART          :10;     ///<BIT [9:0] BAUD_RATE_DIV_UART
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] reserved
        uint32_t POSSR_ENT_1_UART            :6;      ///<BIT [21:16] POSSR_ENT_1_UART
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] reserved
        uint32_t POSSR_ENT_2_UART            :6;      ///<BIT [29:24] POSSR_ENT_2_UART
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] reserved
    } b;
} UartPrgrmmblOversamplingStack1_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POSSR_ENT_3_UART            :6;      ///<BIT [5:0] POSSR_ENT_3_UART
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] reserved
        uint32_t POSSR_ENT_4_UART            :6;      ///<BIT [13:8] POSSR_ENT_4_UART
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] reserved
    } b;
} UartPrgrmmblOversamplingStack2_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_TOOGLE_INT_EN_UART       :1;      ///<BIT [0] RX_TOOGLE_INT_EN_UART
        uint32_t TX_FIFO_FULL_INT_EN_UART    :1;      ///<BIT [1] TX_FIFO_FULL_INT_EN_UART
        uint32_t RX_FIFO_FULL_INT_EN_UART    :1;      ///<BIT [2] RX_FIFO_FULL_INT_EN_UART
        uint32_t TX_FIFO_EMPTY_INT_EN_UART   :1;      ///<BIT [3] TX_FIFO_EMPTY_INT_EN_UART
        uint32_t RX_FIFO_EMPTY_INT_EN_UART   :1;      ///<BIT [4] RX_FIFO_EMPTY_INT_EN_UART
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] reserved
    } b;
} UartControl2_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_FIFO_BYTE_CNT            :8;      ///<BIT [7:0] RX_FIFO_BYTE_CNT
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] reserved
        uint32_t TX_FIFO_BYTE_CNT            :8;      ///<BIT [23:16] TX_FIFO_BYTE_CNT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] reserved
    } b;
} UartStatus2_t;

typedef struct
{
    UartReceiverBuffer_t uartReceiverBuffer;                                // 0x0 : UART_Receiver_Buffer / UART Receiver Buffer.
    UartTransmitterHolding_t uartTransmitterHolding;                        // 0x4 : UART_Transmitter_Holding / UART Transmitter Holding.
    UartControl_t uartControl;                                              // 0x8 : UART_Control_1 / UART Control.
    UartStatus_t uartStatus;                                                // 0xC : UART_Status_1 / UART Status.
    UartPrgrmmblOversamplingStack1_t uartPrgrmmblOversamplingStack1;        // 0x10 : UART_Programmable_Oversampling_Stack_1 / UART Programmable Oversampling Stack 1.
    uint8_t rsvd14[12];                                                     // 0x14 : rsvd_14 / rsvd_14
    UartPrgrmmblOversamplingStack2_t uartPrgrmmblOversamplingStack2;        // 0x20 : UART_Programmable_Oversampling_Stack_2 / UART Programmable Oversampling Stack 2.
    uint8_t rsvd24[20];                                                     // 0x24 : rsvd_24 / rsvd_24
    UartControl2_t uartControl2;                                            // 0x38 : UART_Control_2 / UART Control 2.
    UartStatus2_t uartStatus2;                                              // 0x3C : UART_Status_2 / UART Status 2.
} Uart_t;

COMPILE_ASSERT(offsetof(Uart_t,uartReceiverBuffer)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartTransmitterHolding)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartControl)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartPrgrmmblOversamplingStack1)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartPrgrmmblOversamplingStack2)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartControl2)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Uart_t,uartStatus2)==0x3C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Uart_t rUart; ///< 0x11010000
