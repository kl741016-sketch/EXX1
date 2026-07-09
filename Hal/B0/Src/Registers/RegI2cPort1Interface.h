#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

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
//I2C_Port_1_Interface Registers structure definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_MSTR_MODE                    :1;      ///<BIT [0] I2C1_MSTR_MODE
        uint32_t I2C1_SPEED_IC                     :2;      ///<BIT [2:1] I2C1_SPEED_IC
        uint32_t I2C1_10B_ADDR_SLAVE               :1;      ///<BIT [3] I2C1_10B_ADDR_SLAVE
        uint32_t I2C1_10B_ADDR_MSTR                :1;      ///<BIT [4] I2C1_10B_ADDR_MSTR
        uint32_t I2C1_RESTART_EN                   :1;      ///<BIT [5] I2C1_RESTART_EN
        uint32_t I2C1_SLAVE_DIS                    :1;      ///<BIT [6] I2C1_SLAVE_DIS
        uint32_t RSVD_7                            :1;      ///<BIT [7] reserved
        uint32_t I2C1_TX_EMPTY_CTRL                :1;      ///<BIT [8] I2C1_TX_EMPTY_CTRL
        uint32_t I2C1_RX_FIFO_FULL_HLD_CTRL        :1;      ///<BIT [9] I2C1_RX_FIFO_FULL_HLD_CTRL
        uint32_t I2C1_STOP_DET_IF_MASTER_ACTIVE    :1;      ///<BIT [10] I2C1_STOP_DET_IF_MASTER_ACTIVE
        uint32_t I2C1_BUS_CLEAR_FEATURE_CTRL       :1;      ///<BIT [11] I2C1_BUS_CLEAR_FEATURE_CTRL
        uint32_t RSVD_12_15                        :4;      ///<BIT [15:12] reserved
        uint32_t I2C1_OPTIONAL_SAR_CTRL            :1;      ///<BIT [16] I2C1_OPTIONAL_SAR_CTRL
        uint32_t I2C1_SMBUS_SLAVE_QUICK_CMD_EN     :1;      ///<BIT [17] I2C1_SMBUS_SLAVE_QUICK_CMD_EN
        uint32_t I2C1_SMBUS_ARP_EN                 :1;      ///<BIT [18] I2C1_SMBUS_ARP_EN
        uint32_t I2C1_SMBUS_PERSISTANT_SLV_ADDR_EN :1;      ///<BIT [19] I2C1_SMBUS_PERSISTANT_SLV_ADDR_EN
        uint32_t I2C1_SMBUS_PERSISTENT_SLV_ADDR2_EN:1;      ///<BIT [20] I2C1_SMBUS_PERSISTANT_SLV_ADDR2_EN
        uint32_t I2C1_SMBUS_PERSISTENT_SLV_ADDR3_EN:1;      ///<BIT [21] I2C1_SMBUS_PERSISTANT_SLV_ADDR3_EN
        uint32_t I2C1_SMBUS_PERSISTENT_SLV_ADDR4_EN:1;      ///<BIT [22] I2C1_SMBUS_PERSISTANT_SLV_ADDR4_EN
        uint32_t I2C1_SAR2_SMBUS_ARP_EN            :1;      ///<BIT [23] I2C1_SAR2_SMBUS_ARP_EN
        uint32_t I2C1_SAR3_SMBUS_ARP_EN            :1;      ///<BIT [24] I2C1_SAR3_SMBUS_ARP_EN
        uint32_t I2C1_SAR4_SMBUS_ARP_EN            :1;      ///<BIT [25] I2C1_SAR4_SMBUS_ARP_EN
        uint32_t RSVD_26_31                        :6;      ///<BIT [31:26] reserved
    } b;
} I2cControlPort1_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_TAR                    :10;     ///<BIT [9:0] I2C1_TAR
        uint32_t I2C1_GC_OR_START            :1;      ///<BIT [10] I2C1_GC_OR_START
        uint32_t I2C1_SPECIAL                :1;      ///<BIT [11] I2C1_SPECIAL
        uint32_t I2C1_10BITADDR_MASTER       :1;      ///<BIT [12] I2C1_10BITADDR_MASTER
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] reserved
        uint32_t I2C1_SMBUS_QUICK_CMD        :1;      ///<BIT [16] I2C1_SMBUS_QUICK_CMD
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] reserved
    } b;
} I2cTargetAddressPort1_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_DAT                    :8;      ///<BIT [7:0] I2C1_DAT
        uint32_t I2C1_CMD                    :1;      ///<BIT [8] I2C1_CMD
        uint32_t I2C1_STOP                   :1;      ///<BIT [9] I2C1_STOP
        uint32_t I2C1_RESTART                :1;      ///<BIT [10] I2C1_RESTART
        uint32_t I2C1_FIRST_DATA_BYTE        :1;      ///<BIT [11] I2C1_FIRST_DATA_BYTE
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] reserved
    } b;
} I2cRxtxDataBufferAndCommandPort1_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_R_RX_UNDER             :1;      ///<BIT [0] I2C1_R_RX_UNDER
        uint32_t I2C1_R_RX_OVER              :1;      ///<BIT [1] I2C1_R_RX_OVER
        uint32_t I2C1_R_RX_FULL              :1;      ///<BIT [2] I2C1_R_RX_FULL
        uint32_t I2C1_R_TX_OVER              :1;      ///<BIT [3] I2C1_R_TX_OVER
        uint32_t I2C1_R_TX_EMPTY             :1;      ///<BIT [4] I2C1_R_TX_EMPTY
        uint32_t I2C1_R_RD_REQ               :1;      ///<BIT [5] I2C1_R_RD_REQ
        uint32_t I2C1_R_TX_ABRT              :1;      ///<BIT [6] I2C1_R_TX_ABRT
        uint32_t I2C1_R_RX_DONE              :1;      ///<BIT [7] I2C1_R_RX_DONE
        uint32_t I2C1_R_ACTIVITY             :1;      ///<BIT [8] I2C1_R_ACTIVITY
        uint32_t I2C1_R_STOP_DET             :1;      ///<BIT [9] I2C1_R_STOP_DET
        uint32_t I2C1_R_START_DET            :1;      ///<BIT [10] I2C1_R_START_DET
        uint32_t I2C1_R_GEN_CALL             :1;      ///<BIT [11] I2C1_R_GEN_CALL
        uint32_t I2C1_R_RESTART_DET          :1;      ///<BIT [12] I2C1_R_RESTART_DET
        uint32_t I2C1_R_MST_ON_HOLD          :1;      ///<BIT [13] I2C1_R_MST_ON_HOLD
        uint32_t I2C1_R_SCL_STUCK_AT_LOW     :1;      ///<BIT [14] I2C1_R_SCL_STUCK_AT_LOW
        uint32_t I2C1_R_WR_REQ               :1;      ///<BIT [15] I2C1_R_WR_REQ
        uint32_t I2C1_R_SLV_ADDR1_TAG        :1;      ///<BIT [16] I2C1_R_SLV_ADDR1_TAG
        uint32_t I2C1_R_SLV_ADDR2_TAG        :1;      ///<BIT [17] I2C1_R_SLV_ADDR2_TAG
        uint32_t I2C1_R_SLV_ADDR3_TAG        :1;      ///<BIT [18] I2C1_R_SLV_ADDR3_TAG
        uint32_t I2C1_R_SLV_ADDR4_TAG        :1;      ///<BIT [19] I2C1_R_SLV_ADDR4_TAG
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] reserved
    } b;
} I2cIntrStatusPort1_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_M_RX_UNDER             :1;      ///<BIT [0] I2C1_M_RX_UNDER
        uint32_t I2C1_M_RX_OVER              :1;      ///<BIT [1] I2C1_M_RX_OVER
        uint32_t I2C1_M_RX_FULL              :1;      ///<BIT [2] I2C1_M_RX_FULL
        uint32_t I2C1_M_TX_OVER              :1;      ///<BIT [3] I2C1_M_TX_OVER
        uint32_t I2C1_M_TX_EMPTY             :1;      ///<BIT [4] I2C1_M_TX_EMPTY
        uint32_t I2C1_M_RD_REQ               :1;      ///<BIT [5] I2C1_M_RD_REQ
        uint32_t I2C1_M_TX_ABRT              :1;      ///<BIT [6] I2C1_M_TX_ABRT
        uint32_t I2C1_M_RX_DONE              :1;      ///<BIT [7] I2C1_M_RX_DONE
        uint32_t I2C1_M_ACTIVITY             :1;      ///<BIT [8] I2C1_M_ACTIVITY
        uint32_t I2C1_M_STOP_DET             :1;      ///<BIT [9] I2C1_M_STOP_DET
        uint32_t I2C1_M_START_DET            :1;      ///<BIT [10] I2C1_M_START_DET
        uint32_t I2C1_M_GEN_CALL             :1;      ///<BIT [11] I2C1_M_GEN_CALL
        uint32_t I2C1_M_RESTART_DET          :1;      ///<BIT [12] I2C1_M_RESTART_DET
        uint32_t I2C1_M_MST_ON_HOLD          :1;      ///<BIT [13] I2C1_M_MST_ON_HOLD
        uint32_t I2C1_M_SCL_STUCK_AT_LOW     :1;      ///<BIT [14] I2C1_M_SCL_STUCK_AT_LOW
        uint32_t I2C1_M_WR_REQ               :1;      ///<BIT [15] I2C1_M_WR_REQ
        uint32_t I2C1_M_SLV_ADDR1_TAG        :1;      ///<BIT [16] I2C1_M_SLV_ADDR1_TAG
        uint32_t I2C1_M_SLV_ADDR2_TAG        :1;      ///<BIT [17] I2C1_M_SLV_ADDR2_TAG
        uint32_t I2C1_M_SLV_ADDR3_TAG        :1;      ///<BIT [18] I2C1_M_SLV_ADDR3_TAG
        uint32_t I2C1_M_SLV_ADDR4_TAG        :1;      ///<BIT [19] I2C1_M_SLV_ADDR4_TAG
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] reserved
    } b;
} I2cIntrMaskPort1_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_RX_UNDER               :1;      ///<BIT [0] I2C1_RX_UNDER
        uint32_t I2C1_RX_OVER                :1;      ///<BIT [1] I2C1_RX_OVER
        uint32_t I2C1_RX_FULL                :1;      ///<BIT [2] I2C1_RX_FULL
        uint32_t I2C1_TX_OVER                :1;      ///<BIT [3] I2C1_TX_OVER
        uint32_t I2C1_TX_EMPTY               :1;      ///<BIT [4] I2C1_TX_EMPTY
        uint32_t I2C1_RD_REQ                 :1;      ///<BIT [5] I2C1_RD_REQ
        uint32_t I2C1_TX_ABRT                :1;      ///<BIT [6] I2C1_TX_ABRT
        uint32_t I2C1_RX_DONE                :1;      ///<BIT [7] I2C1_RX_DONE
        uint32_t I2C1_ACT_CAP                :1;      ///<BIT [8] I2C1_ACT_CAP
        uint32_t I2C1_STOP_DET               :1;      ///<BIT [9] I2C1_STOP_DET
        uint32_t I2C1_START_DET              :1;      ///<BIT [10] I2C1_START_DET
        uint32_t I2C1_GEN_CALL               :1;      ///<BIT [11] I2C1_GEN_CALL
        uint32_t I2C1_RESTART_DET            :1;      ///<BIT [12] I2C1_RESTART_DET
        uint32_t I2C1_MST_ON_HOLD            :1;      ///<BIT [13] I2C1_MST_ON_HOLD
        uint32_t I2C1_SCL_STUCK_AT_LOW       :1;      ///<BIT [14] I2C1_SCL_STUCK_AT_LOW
        uint32_t I2C1_WR_REQ                 :1;      ///<BIT [15] I2C1_WR_REQ
        uint32_t I2C1_SLV_ADDR1_TAG          :1;      ///<BIT [16] I2C1_SLV_ADDR1_TAG
        uint32_t I2C1_SLV_ADDR2_TAG          :1;      ///<BIT [17] I2C1_SLV_ADDR2_TAG
        uint32_t I2C1_SLV_ADDR3_TAG          :1;      ///<BIT [18] I2C1_SLV_ADDR3_TAG
        uint32_t I2C1_SLV_ADDR4_TAG          :1;      ///<BIT [19] I2C1_SLV_ADDR4_TAG
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] reserved
    } b;
} I2cRawIntrStatusPort1_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_EN                        :1;      ///<BIT [0] I2C1_EN
        uint32_t I2C1_ABORT                     :1;      ///<BIT [1] I2C1_ABORT
        uint32_t I2C1_TX_CMD_BLOCK              :1;      ///<BIT [2] I2C1_TX_CMD_BLOCK
        uint32_t I2C1_SDA_STUCK_RECOVERY_ENABLE :1;      ///<BIT [3] I2C1_SDA_STUCK_RECOVERY_ENABLE
        uint32_t RSVD_4_15                      :12;     ///<BIT [15:4] reserved
        uint32_t I2C1_SMBUS_CLK_RESET           :1;      ///<BIT [16] I2C1_SMBUS_CLK_RESET
        uint32_t I2C1_SMBUS_SUSPEND_EN          :1;      ///<BIT [17] I2C1_SMBUS_SUSPEND_EN
        uint32_t I2C1_SMBUS_ALERT_EN            :1;      ///<BIT [18] I2C1_SMBUS_ALERT_EN
        uint32_t I2C1_SAR_EN                    :1;      ///<BIT [19] I2C1_SAR_EN
        uint32_t I2C1_SAR2_EN                   :1;      ///<BIT [20] I2C1_SAR2_EN
        uint32_t I2C1_SAR3_EN                   :1;      ///<BIT [21] I2C1_SAR3_EN
        uint32_t I2C1_SAR4_EN                   :1;      ///<BIT [22] I2C1_SAR4_EN
        uint32_t RSVD_23_31                     :9;      ///<BIT [31:23] reserved
    } b;
} I2cEnablePort1_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_ACT_STAT                  :1;      ///<BIT [0] I2C1_ACT_STAT
        uint32_t I2C1_TFNF                      :1;      ///<BIT [1] I2C1_TFNF
        uint32_t I2C1_TFE                       :1;      ///<BIT [2] I2C1_TFE
        uint32_t I2C1_RFNE                      :1;      ///<BIT [3] I2C1_RFNE
        uint32_t I2C1_RFF                       :1;      ///<BIT [4] I2C1_RFF
        uint32_t I2C1_MST_ACTIVITY              :1;      ///<BIT [5] I2C1_MST_ACTIVITY
        uint32_t I2C1_SLV_ACTIVITY              :1;      ///<BIT [6] I2C1_SLV_ACTIVITY
        uint32_t I2C1_MST_HOLD_TX_FIFO_EMPTY    :1;      ///<BIT [7] I2C1_MST_HOLD_TX_FIFO_EMPTY
        uint32_t I2C1_MST_HOLD_RX_FIFO_FULL     :1;      ///<BIT [8] I2C1_MST_HOLD_RX_FIFO_FULL
        uint32_t I2C1_SLV_HOLD_TX_FIFO_EMPTY    :1;      ///<BIT [9] I2C1_SLV_HOLD_TX_FIFO_EMPTY
        uint32_t I2C1_SLV_HOLD_RX_FIFO_FULL     :1;      ///<BIT [10] I2C1_SLV_HOLD_RX_FIFO_FULL
        uint32_t I2C1_SDA_STUCK_NOT_RECOVERED   :1;      ///<BIT [11] I2C1_SDA_STUCK_NOT_RECOVERED
        uint32_t I2C1_SLV_ISO_DATA_CLK_STRETCH  :1;      ///<BIT [12] I2C1_SLV_ISO_DATA_CLK_STRETCH
        uint32_t RSVD_13_15                     :3;      ///<BIT [15:13] reserved
        uint32_t I2C1_SMBUS_QUICK_CMD_BIT       :1;      ///<BIT [16] I2C1_SMBUS_QUICK_CMD_BIT
        uint32_t I2C1_SMBUS_SLAVE_ADDR_VALID    :1;      ///<BIT [17] I2C1_SMBUS_SLAVE_ADDR_VALID
        uint32_t I2C1_SMBUS_SLAVE_ADDR_RESOLVED :1;      ///<BIT [18] I2C1_SMBUS_SLAVE_ADDR_RESOLVED
        uint32_t I2C1_SMBUS_SUSPEND_STATUS      :1;      ///<BIT [19] I2C1_SMBUS_SUSPEND_STATUS
        uint32_t I2C1_SMBUS_ALERT_STATUS        :1;      ///<BIT [20] I2C1_SMBUS_ALERT_STATUS
        uint32_t I2C1_SMBUS_SLAVE_ADDR2_VALID   :1;      ///<BIT [21] I2C1_SMBUS_SLAVE_ADDR2_VALID
        uint32_t I2C1_SMBUS_SLAVE_ADDR2_RESOLVED:1;      ///<BIT [22] I2C1_SMBUS_SLAVE_ADDR2_RESOLVED
        uint32_t I2C1_SMBUS_SLAVE_ADDR3_VALID   :1;      ///<BIT [23] I2C1_SMBUS_SLAVE_ADDR3_VALID
        uint32_t I2C1_SMBUS_SLAVE_ADDR3_RESOLVED:1;      ///<BIT [24] I2C1_SMBUS_SLAVE_ADDR3_RESOLVED
        uint32_t I2C1_SMBUS_SLAVE_ADDR4_VALID   :1;      ///<BIT [25] I2C1_SMBUS_SLAVE_ADDR4_VALID
        uint32_t I2C1_SMBUS_SLAVE_ADDR4_RESOLVED:1;      ///<BIT [26] I2C1_SMBUS_SLAVE_ADDR4_RESOLVED
        uint32_t RSVD_27_31                     :5;     ///<BIT [31:27] reserved
    } b;
} I2cStatusPort1_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_ABRT_7B_ADDR_NOACK     :1;      ///<BIT [0] I2C1_ABRT_7B_ADDR_NOACK
        uint32_t I2C1_ABRT_10ADDR1_NOACK     :1;      ///<BIT [1] I2C1_ABRT_10ADDR1_NOACK
        uint32_t I2C1_ABRT_10ADDR2_NOACK     :1;      ///<BIT [2] I2C1_ABRT_10ADDR2_NOACK
        uint32_t I2C1_ABRT_TXDATA_NOACK      :1;      ///<BIT [3] I2C1_ABRT_TXDATA_NOACK
        uint32_t I2C1_ABRT_GCALL_NOACK       :1;      ///<BIT [4] I2C1_ABRT_GCALL_NOACK
        uint32_t I2C1_ABRT_GCALL_READ        :1;      ///<BIT [5] I2C1_ABRT_GCALL_READ
        uint32_t RSVD_6                      :1;      ///<BIT [6] reserved
        uint32_t I2C1_ABRT_SBYTE_ACKDET      :1;      ///<BIT [7] I2C1_ABRT_SBYTE_ACKDET
        uint32_t I2C1_ABRT_HS_NORSTART       :1;      ///<BIT [8] I2C1_ABRT_HS_NORSTART
        uint32_t I2C1_ABRT_SBYTE_NO_RSTRT    :1;      ///<BIT [9] I2C1_ABRT_SBYTE_NO_RSTRT
        uint32_t I2C1_ABRT_10B_RD_NO_RSTRT   :1;      ///<BIT [10] I2C1_ABRT_10B_RD_NO_RSTRT
        uint32_t I2C1_ABRT_MASTER_DIS        :1;      ///<BIT [11] I2C1_ABRT_MASTER_DIS
        uint32_t I2C1_ARB_LOST               :1;      ///<BIT [12] I2C1_ARB_LOST
        uint32_t I2C1_ABRT_SLV_FLUSH_TXFIFO  :1;      ///<BIT [13] I2C1_ABRT_SLV_FLUSH_TXFIFO
        uint32_t I2C1_ABRT_SLV_ARB_LOST      :1;      ///<BIT [14] I2C1_ABRT_SLV_ARB_LOST
        uint32_t I2C1_ABRT_SLV_RD_INTX       :1;      ///<BIT [15] I2C1_ABRT_SLV_RD_INTX
        uint32_t I2C1_ABRT_USER_ABORT        :1;      ///<BIT [16] I2C1_ABRT_USER_ABORT
        uint32_t I2C1_ABRT_SDA_STUCK_AT_LOW  :1;      ///<BIT [17] I2C1_ABRT_SDA_STUCK_AT_LOW
        uint32_t RSVD_18_22                  :5;      ///<BIT [22:18] reserved
        uint32_t I2C1_TX_FLUSH_CNT           :9;      ///<BIT [31:23] I2C1_TX_FLUSH_CNT
    } b;
} I2cTransmitAbortSourcePort1_t;

/// @brief 0xB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_CLR_SCL_STUCK          :1;      ///<BIT [0] I2C1_CLR_SCL_STUCK
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} I2cSmbusClearSclStuckAtLowDetectIntr_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_SMBUS_THIGH_MAX_BUS_IDLE_CNT :16;     ///<BIT [15:0] I2C1_SMBUS_THIGH_MAX_BUS_IDLE_CNT
        uint32_t RSVD_16_31                        :16;     ///<BIT [31:16] reserved
    } b;
} I2cSmbusThighMaxBusidleCount_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_R_SLV_CLOCK_EXTND_TIMEOUT     :1;      ///<BIT [0] I2C1_R_SLV_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_R_MST_CLOCK_EXTND_TIMEOUT     :1;      ///<BIT [1] I2C1_R_MST_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_R_QUICK_CMD_DET               :1;      ///<BIT [2] I2C1_R_QUICK_CMD_DET
        uint32_t I2C1_R_HOST_NOTIFY_MST_DET         :1;      ///<BIT [3] I2C1_R_HOST_NOTIFY_MST_DET
        uint32_t I2C1_R_ARP_PREPARE_CMD_DET         :1;      ///<BIT [4] I2C1_R_ARP_PREPARE_CMD_DET
        uint32_t I2C1_R_ARP_RST_CMD_DET             :1;      ///<BIT [5] I2C1_R_ARP_RST_CMD_DET
        uint32_t I2C1_R_ARP_GET_UDID_CMD_DET        :1;      ///<BIT [6] I2C1_R_ARP_GET_UDID_CMD_DET
        uint32_t I2C1_R_ARP_ASSGN_ADDI2C1_R_CMD_DET :1;      ///<BIT [7] I2C1_R_ARP_ASSGN_ADDI2C1_R_CMD_DET
        uint32_t I2C1_R_SLV_RX_PEC_NACK             :1;      ///<BIT [8] I2C1_R_SLV_RX_PEC_NACK
        uint32_t I2C1_R_SMBUS_SUSPEND_DET           :1;      ///<BIT [9] I2C1_R_SMBUS_SUSPEND_DET
        uint32_t I2C1_R_SMBUS_ALERT_DET             :1;      ///<BIT [10] I2C1_R_SMBUS_ALERT_DET
        uint32_t RSVD_11_31                         :21;     ///<BIT [31:11] reserved
    } b;
} I2cSmbusIntrStatus_t;

/// @brief 0xCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_M_SLV_CLOCK_EXTND_TIMEOUT :1;      ///<BIT [0] I2C1_M_SLV_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_M_MST_CLOCK_EXTND_TIMEOUT :1;      ///<BIT [1] I2C1_M_MST_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_M_QUICK_CMD_DET           :1;      ///<BIT [2] I2C1_M_QUICK_CMD_DET
        uint32_t I2C1_M_HOST_NOTIFY_MST_DET     :1;      ///<BIT [3] I2C1_M_HOST_NOTIFY_MST_DET
        uint32_t I2C1_M_ARP_PREPARE_CMD_DET     :1;      ///<BIT [4] I2C1_M_ARP_PREPARE_CMD_DET
        uint32_t I2C1_M_ARP_RST_CMD_DET         :1;      ///<BIT [5] I2C1_M_ARP_RST_CMD_DET
        uint32_t I2C1_M_ARP_GET_UDID_CMD_DET    :1;      ///<BIT [6] I2C1_M_ARP_GET_UDID_CMD_DET
        uint32_t I2C1_M_ARP_ASSGN_ADDM_CMD_DET  :1;      ///<BIT [7] I2C1_M_ARP_ASSGN_ADDM_CMD_DET
        uint32_t I2C1_M_SLV_RX_PEC_NACK         :1;      ///<BIT [8] I2C1_M_SLV_RX_PEC_NACK
        uint32_t I2C1_M_SMBUS_SUSPEND_DET       :1;      ///<BIT [9] I2C1_M_SMBUS_SUSPEND_DET
        uint32_t I2C1_M_SMBUS_ALERT_DET         :1;      ///<BIT [10] I2C1_M_SMBUS_ALERT_DET
        uint32_t RSVD_11_31                     :21;     ///<BIT [31:11] reserved
    } b;
} I2cSmbusIntrMask_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_SLV_CLOCK_EXTND_TIMEOUT :1;      ///<BIT [0] I2C1_SLV_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_MST_CLOCK_EXTND_TIMEOUT :1;      ///<BIT [1] I2C1_MST_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_QUICK_CMD_DET           :1;      ///<BIT [2] I2C1_QUICK_CMD_DET
        uint32_t I2C1_HOST_NOTIFY_MST_DET     :1;      ///<BIT [3] I2C1_HOST_NOTIFY_MST_DET
        uint32_t I2C1_ARP_PREPARE_CMD_DET     :1;      ///<BIT [4] I2C1_ARP_PREPARE_CMD_DET
        uint32_t I2C1_ARP_RST_CMD_DET         :1;      ///<BIT [5] I2C1_ARP_RST_CMD_DET
        uint32_t I2C1_ARP_GET_UDID_CMD_DET    :1;      ///<BIT [6] I2C1_ARP_GET_UDID_CMD_DET
        uint32_t I2C1_ARP_ASSGN_ADDCMD_DET    :1;      ///<BIT [7] I2C1_ARP_ASSGN_ADDCMD_DET
        uint32_t I2C1_SLV_RX_PEC_NACK         :1;      ///<BIT [8] I2C1_SLV_RX_PEC_NACK
        uint32_t I2C1_SMBUS_SUSPEND_DET       :1;      ///<BIT [9] I2C1_SMBUS_SUSPEND_DET
        uint32_t I2C1_SMBUS_ALERT_DET         :1;      ///<BIT [10] I2C1_SMBUS_ALERT_DET
        uint32_t RSVD_11_31                   :21;     ///<BIT [31:11] reserved
    } b;
} I2cSmbusRawIntrStatus_t;

/// @brief 0xD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_CLR_SLV_CLOCK_EXTND_TIMEOUT   :1;      ///<BIT [0] I2C1_CLR_SLV_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_CLR_MST_CLOCK_EXTND_TIMEOUT   :1;      ///<BIT [1] I2C1_CLR_MST_CLOCK_EXTND_TIMEOUT
        uint32_t I2C1_CLR_QUICK_CMD_DET             :1;      ///<BIT [2] I2C1_CLR_QUICK_CMD_DET
        uint32_t I2C1_CLR_HOST_NOTIFY_MST_DET       :1;      ///<BIT [3] I2C1_CLR_HOST_NOTIFY_MST_DET
        uint32_t I2C1_CLR_ARP_PREPARE_CMD_DET       :1;      ///<BIT [4] I2C1_CLR_ARP_PREPARE_CMD_DET
        uint32_t I2C1_CLR_ARP_RST_CMD_DET           :1;      ///<BIT [5] I2C1_CLR_ARP_RST_CMD_DET
        uint32_t I2C1_CLR_ARP_GET_UDID_CMD_DET      :1;      ///<BIT [6] I2C1_CLR_ARP_GET_UDID_CMD_DET
        uint32_t I2C1_CLR_ARP_ASSGN_ADDCLR_CMD_DET  :1;      ///<BIT [7] I2C1_CLR_ARP_ASSGN_ADDCLR_CMD_DET
        uint32_t I2C1_CLR_SLV_RX_PEC_NACK           :1;      ///<BIT [8] I2C1_CLR_SLV_RX_PEC_NACK
        uint32_t I2C1_CLR_SMBUS_SUSPEND_DET         :1;      ///<BIT [9] I2C1_CLR_SMBUS_SUSPEND_DET
        uint32_t I2C1_CLR_SMBUS_ALERT_DET           :1;      ///<BIT [10] I2C1_CLR_SMBUS_ALERT_DET
        uint32_t RSVD_11_31                         :21;     ///<BIT [31:11] reserved
    } b;
} I2cSmbusClearIntr_t;

/// @brief 0xD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_OPTIONAL_SAR           :7;      ///<BIT [6:0] I2C1_OPTIONAL_SAR
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] reserved
    } b;
} I2cSmbusOptionalSlaveAddress_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_CLR_WR_REQ             :1;      ///<BIT [0] I2C1_CLR_WR_REQ
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearWrReqIntrPort1_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_CLR_SLV_ADDR_TAG       :1;      ///<BIT [0] I2C1_CLR_SLV_ADDR_TAG
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearSlvAddrTagIntrPort1_t;

typedef struct
{
    I2cControlPort1_t i2cControlPort1;                                      // 0x0 : I2C_Control_Port_1 / I2C Control Port 1.
    I2cTargetAddressPort1_t i2cTargetAddressPort1;                          // 0x4 : I2C_Target_Address_Port_1 / I2C Target Address Port 1.
    I2cSlaveAddressPort0_t i2cSlaveAddressPort1;                            // 0x8 : I2C_Slave_Address_Port_1 / I2C Slave Address Port 1.
    uint8_t rsvdC[4];                                                       // 0xC : rsvd_c / rsvd_c
    I2cRxtxDataBufferAndCommandPort1_t i2cRxtxDataBufferAndCommandPort1;    // 0x10 : I2C_Rx_Tx_Data_Buffer_and_Command_Port_1 / I2C Rx/Tx Data Buffer and Command Port 1.
    I2cStandardSpeedClockSclHighCountPort0_t i2cStandardSpeedClockSclHighCountPort1;// 0x14 : I2C_Standard_Speed_Clock_SCL_High_Count_Port_1 / I2C Standard Speed Clock SCL High Count Port 1.
    I2cStandardSpeedClockSclLowCountPort0_t i2cStandardSpeedClockSclLowCountPort1;// 0x18 : I2C_Standard_Speed_Clock_SCL_Low_Count_Port_1 / I2C Standard Speed Clock SCL Low Count Port 1.
    I2cFastSpeedClockSclHighCountPort0_t i2cFastSpeedClockSclHighCountPort1;// 0x1C : I2C_Fast_Speed_Clock_SCL_High_Count_Port_1 / I2C Fast Speed Clock SCL High Count Port 1.
    I2cFastSpeedClockSclLowCountPort0_t i2cFastSpeedClockSclLowCountPort1;  // 0x20 : I2C_Fast_Speed_Clock_SCL_Low_Count_Port_1 / I2C Fast Speed Clock SCL Low Count Port 1.
    uint8_t rsvd24[8];                                                      // 0x24 : rsvd_24 / rsvd_24
    I2cIntrStatusPort1_t i2cIntrStatusPort1;                                // 0x2C : I2C_Interrupt_Status_Port_1 / I2C Interrupt Status Port 1.
    I2cIntrMaskPort1_t i2cIntrMaskPort1;                                    // 0x30 : I2C_Interrupt_Mask_Port_1 / I2C Interrupt Mask Port 1.
    I2cRawIntrStatusPort1_t i2cRawIntrStatusPort1;                          // 0x34 : I2C_Raw_Interrupt_Status_Port_1 / I2C Raw Interrupt Status Port 1.
    I2cReceiveFifoThrPort0_t i2cReceiveFifoThrPort1;                        // 0x38 : I2C_Receive_FIFO_Threshold_Port_1 / I2C Receive FIFO Threshold Port 1.
    I2cTransmitFifoThrPort0_t i2cTransmitFifoThrPort1;                      // 0x3C : I2C_Transmit_FIFO_Threshold_Port_1 / I2C Transmit FIFO Threshold Port 1.
    ClearCombinedAndIndividualIntrPort0_t clearCombinedAndIndividualIntrPort1;// 0x40 : Clear_Combined_and_Individual_Interrupt_Port_1 / Clear Combined and Individual Interrupt Port 1.
    ClearRxUnderIntrPort0_t clearRxUnderIntrPort1;                          // 0x44 : Clear_RX_UNDER_Interrupt_Port_1 / Clear RX_UNDER Interrupt Port 1.
    ClearRxOverIntrPort0_t clearRxOverIntrPort1;                            // 0x48 : Clear_RX_OVER_Interrupt_Port_1 / Clear RX_OVER Interrupt Port 1.
    ClearTxOverIntrPort0_t clearTxOverIntrPort1;                            // 0x4C : Clear_TX_OVER_Interrupt_Port_1 / Clear TX_OVER Interrupt Port 1.
    ClearRdReqIntrPort0_t clearRdReqIntrPort1;                              // 0x50 : Clear_RD_REQ_Interrupt_Port_1 / Clear RD_REQ Interrupt Port 1.
    ClearTxAbrtIntrPort0_t clearTxAbrtIntrPort1;                            // 0x54 : Clear_TX_ABRT_Interrupt_Port_1 / Clear TX_ABRT Interrupt Port 1.
    ClearRxDoneIntrPort0_t clearRxDoneIntrPort1;                            // 0x58 : Clear_RX_DONE_Interrupt_Port_1 / Clear RX_DONE Interrupt Port 1.
    ClearActivityIntrPort0_t clearActivityIntrPort1;                        // 0x5C : Clear_ACTIVITY_Interrupt_Port_1 / Clear ACTIVITY Interrupt Port 1.
    ClearStopDetIntrPort0_t clearStopDetIntrPort1;                          // 0x60 : Clear_STOP_DET_Interrupt_Port_1 / Clear STOP_DET Interrupt Port 1.
    ClearStartDetIntrPort0_t clearStartDetIntrPort1;                        // 0x64 : Clear_START_DET_Interrupt_Port_1 / Clear START_DET Interrupt Port 1.
    ClearGenCallIntrPort0_t clearGenCallIntrPort1;                          // 0x68 : Clear_GEN_CALL_Interrupt_Port_1 / Clear GEN_CALL Interrupt Port 1.
    I2cEnablePort1_t i2cEnablePort1;                                        // 0x6C : I2C_Enable_Port_1 / I2C Enable Port 1.
    I2cStatusPort1_t i2cStatusPort1;                                        // 0x70 : I2C_Status_Port_1 / I2C Status Port 1.
    I2cTransmitFifoLevelPort0_t i2cTransmitFifoLevelPort1;                  // 0x74 : I2C_Transmit_FIFO_Level_Port_1 / I2C Transmit FIFO Level Port 1.
    I2cReceiveFifoLevelPort0_t i2cReceiveFifoLevelPort1;                    // 0x78 : I2C_Receive_FIFO_Level_Port_1 / I2C Receive FIFO Level Port 1.
    I2cSdaHoldTimeLengthPort0_t i2cSdaHoldTimeLengthPort1;                  // 0x7C : I2C_SDA_Hold_Time_Length_Port_1 / I2C SDA Hold Time Length Port 1.
    I2cTransmitAbortSourcePort1_t i2cTransmitAbortSourcePort1;              // 0x80 : I2C_Transmit_Abort_Source_Port_1 / I2C Transmit Abort Source Port 1.
    I2cGenerateSlvDataNackPort0_t i2cGenerateSlvDataNackPort1;              // 0x84 : I2C_Generate_SLV_DATA_NACK_Port_1 / I2C Generate SLV_DATA_NACK Port 1.
    uint8_t rsvd88[12];                                                     // 0x88 : rsvd_88 / rsvd_88
    I2cSdaSetupPort0_t i2cSdaSetupPort1;                                    // 0x94 : I2C_SDA_Setup_Port_1 / I2C SDA Setup Port 1.
    I2cAckGeneralCallPort0_t i2cAckGeneralCallPort1;                        // 0x98 : I2C_ACK_General_Call_Port_1 / I2C ACK General Call Port 1.
    I2cEnableStatusPort0_t i2cEnableStatusPort1;                            // 0x9C : I2C_Enable_Status_Port_1 / I2C Enable Status Port 1.
    I2cSsAndFsSpikeSuppressionLimitPort0_t i2cSsAndFsSpikeSuppressionLimitPort1;// 0xA0 : I2C_SS_and_FS_Spike_Suppression_Limit_Port_1 / I2C SS and FS Spike Suppression Limit Port 1.
    uint8_t rsvdA4[4];                                                      // 0xA4 : rsvd_a4 / rsvd_a4
    I2cClearRestartDetIntrPort0_t i2cClearRestartDetIntrPort1;              // 0xA8 : I2C_Clear_RESTART_DET_Interrupt_Port_1 / I2C Clear RESTART_DET Interrupt Port 1.
    uint32_t i2cSclStuckLowTimeout;                                         // 0xAC : I2C1_SCL_STUCK_LOW_TIMEOUT / I2C SCL Stuck Low Timeout.
    uint32_t i2cSdaStuckLowTimeout;                                         // 0xB0 : I2C1_SDA_STUCK_LOW_TIMEOUT / I2C SDA Stuck Low Timeout.
    I2cSmbusClearSclStuckAtLowDetectIntr_t i2cSmbusClearSclStuckAtLowDetectIntr;// 0xB4 : I2C_SMBUS_Clear_SCL_Stuck_at_Low_Detect_Interrupt / I2C SMBUS Clear SCL Stuck at Low Detect Interrupt.
    uint8_t rsvdB8[4];                                                      // 0xB8 : rsvd_b8 / rsvd_b8
    uint32_t smbusSlaveClockExtendTimeoutLow;                               // 0xBC : I2C1_SMBUS_CLK_LOW_SEXT_TIMEOUT / SMBUS Slave Clock Extend Timeout Low.
    uint32_t smbusMasterClockExtendTimeoutLow;                              // 0xC0 : I2C1_SMBUS_CLK_LOW_MEXT_TIMEOUT / SMBUS Master Clock Extend Timeout Low.
    I2cSmbusThighMaxBusidleCount_t i2cSmbusThighMaxBusidleCount;            // 0xC4 : I2C_SMBUS_Thigh_MAX_Bus_Idle_Count / I2C SMBUS Thigh MAX Bus-Idle Count.
    I2cSmbusIntrStatus_t i2cSmbusIntrStatus;                                // 0xC8 : I2C_SMBUS_Interrupt_Status / I2C SMBUS Interrupt Status.
    I2cSmbusIntrMask_t i2cSmbusIntrMask;                                    // 0xCC : I2C_SMBUS_Interrupt_Mask / I2C SMBUS Interrupt Mask.
    I2cSmbusRawIntrStatus_t i2cSmbusRawIntrStatus;                          // 0xD0 : I2C_SMBUS_Raw_Interrupt_Status / I2C SMBUS Raw Interrupt Status.
    I2cSmbusClearIntr_t i2cSmbusClearIntr;                                  // 0xD4 : I2C_SMBUS_Clear_Interrupt / I2C SMBUS Clear Interrupt.
    I2cSmbusOptionalSlaveAddress_t i2cSmbusOptionalSlaveAddress;            // 0xD8 : I2C_SMBUS_Optional_Slave_Address / I2C SMBUS Optional Slave Address.
    uint32_t i2cSmbusArpUdidWord0;                                          // 0xDC : i2cSmbusArpUdidWord0.
    uint32_t i2cSmbusArpUdidWord1;                                          // 0xE0 : i2cSmbusArpUdidWord1.
    uint32_t i2cSmbusArpUdidWord2;                                          // 0xE4 : i2cSmbusArpUdidWord2.
    uint32_t i2cSmbusArpUdidWord3;                                          // 0xE8 : i2cSmbusArpUdidWord3.
    uint8_t rsvdEC[8];                                                      // 0xEC : rsvd_ec / rsvd_ec
    ComponentParameter1Port0_t componentParameter1Port1;                    // 0xF4 : Component_Parameter_1_Port_1 / Component Parameter 1 Port 1.
    uint8_t rsvdF8[4];                                                      // 0xF8 : rsvd_f8 / rsvd_f8
    uint32_t i2cPort1InterfaceIcComponentType;                              // 0xFC : I2C1_COMP_TYPE / IC Component Type.
    I2cSlaveAddressPort0_t i2cSlaveAddres2;                                 // 0x100: I2C_Slave_Address2 / I2C Slave Address 2.
    I2cSlaveAddressPort0_t i2cSlaveAddres3;                                 // 0x104: I2C_Slave_Address3 / I2C Slave Address 3.
    I2cSlaveAddressPort0_t i2cSlaveAddres4;                                 // 0x108: I2C_Slave_Address4 / I2C Slave Address 4.
    uint8_t rsvd10C[16];                                                    // 0x10C: rsvd_10c / rsvd_10c
    ClearWrReqIntrPort1_t  clearWrReqIntrPort1;                             // 0x11C: Clear_WR_REQ_Interrupt_Port_1 / Clear WR_REQ Interrupt Port 1.
    ClearSlvAddrTagIntrPort1_t clearSlvAddrTagIntrPort1;                    // 0x120: Clear_SLV_ADDR_TAG_Interrupt_Port_1 / Clear SLV_ADDR_TAG Interrupt Port 1.
    uint32_t i2cSar2SmbusArpUdidWord0;                                      // 0x124: i2cSar2SmbusArpUdidWord0.
    uint32_t i2cSar2SmbusArpUdidWord1;                                      // 0x128: i2cSar2SmbusArpUdidWord1.
    uint32_t i2cSar2SmbusArpUdidWord2;                                      // 0x12C: i2cSar2SmbusArpUdidWord2.
    uint32_t i2cSar2SmbusArpUdidWord3;                                      // 0x130: i2cSar2SmbusArpUdidWord3.
    uint32_t i2cSar3SmbusArpUdidWord0;                                      // 0x134: i2cSar3SmbusArpUdidWord0.
    uint32_t i2cSar3SmbusArpUdidWord1;                                      // 0x138: i2cSar3SmbusArpUdidWord1.
    uint32_t i2cSar3SmbusArpUdidWord2;                                      // 0x13C: i2cSar3SmbusArpUdidWord2.
    uint32_t i2cSar3SmbusArpUdidWord3;                                      // 0x140: i2cSar3SmbusArpUdidWord3.
    uint32_t i2cSar4SmbusArpUdidWord0;                                      // 0x144: i2cSar4SmbusArpUdidWord0.
    uint32_t i2cSar4SmbusArpUdidWord1;                                      // 0x148: i2cSar4SmbusArpUdidWord1.
    uint32_t i2cSar4SmbusArpUdidWord2;                                      // 0x14C: i2cSar4SmbusArpUdidWord2.
    uint32_t i2cSar4SmbusArpUdidWord3;                                      // 0x150: i2cSar4SmbusArpUdidWord3.

} I2cPort1Interface_t;

COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cControlPort1)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cTargetAddressPort1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cRxtxDataBufferAndCommandPort1)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cRawIntrStatusPort1)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cEnablePort1)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cStatusPort1)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cTransmitAbortSourcePort1)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSclStuckLowTimeout)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSdaStuckLowTimeout)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusClearSclStuckAtLowDetectIntr)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,smbusSlaveClockExtendTimeoutLow)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,smbusMasterClockExtendTimeoutLow)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusThighMaxBusidleCount)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusIntrStatus)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusIntrMask)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusRawIntrStatus)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusClearIntr)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusOptionalSlaveAddress)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusArpUdidWord0)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusArpUdidWord1)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusArpUdidWord2)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSmbusArpUdidWord3)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cPort1InterfaceIcComponentType)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSlaveAddres2)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSlaveAddres3)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSlaveAddres4)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,clearWrReqIntrPort1)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,clearSlvAddrTagIntrPort1)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar2SmbusArpUdidWord0)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar2SmbusArpUdidWord1)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar2SmbusArpUdidWord2)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar2SmbusArpUdidWord3)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar3SmbusArpUdidWord0)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar3SmbusArpUdidWord1)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar3SmbusArpUdidWord2)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar3SmbusArpUdidWord3)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar4SmbusArpUdidWord0)==0x144,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar4SmbusArpUdidWord1)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar4SmbusArpUdidWord2)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort1Interface_t,i2cSar4SmbusArpUdidWord3)==0x150,"check register structure offset");
//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile I2cPort1Interface_t rI2cPort1Interface; ///< 0x10109000
