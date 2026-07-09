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
//I2C_Port0_Interface Registers structure definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_MSTR_MODE              :1;      ///<BIT [0] I2C0_MSTR_MODE
        uint32_t I2C0_SPEED_IC               :2;      ///<BIT [2:1] I2C0_SPEED_IC
        uint32_t I2C0_10B_ADDR_SLAVE         :1;      ///<BIT [3] I2C0_10B_ADDR_SLAVE
        uint32_t I2C0_10B_ADDR_MSTR          :1;      ///<BIT [4] I2C0_10B_ADDR_MSTR
        uint32_t I2C0_RESTART_EN             :1;      ///<BIT [5] I2C0_RESTART_EN
        uint32_t I2C0_SLAVE_DIS              :1;      ///<BIT [6] I2C0_SLAVE_DIS
        uint32_t RSVD_7                      :1;      ///<BIT [7] reserved
        uint32_t I2C0_TX_EMPTY_CTRL          :1;      ///<BIT [8] I2C0_TX_EMPTY_CTRL
        uint32_t I2C0_RX_FIFO_FULL_HLD_CTRL  :1;      ///<BIT [9] I2C0_RX_FIFO_FULL_HLD_CTRL
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] reserved
    } b;
} I2cControlPort0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_TAR                    :10;     ///<BIT [9:0] I2C0_TAR
        uint32_t I2C0_GC_OR_START            :1;      ///<BIT [10] I2C0_GC_OR_START
        uint32_t I2C0_SPECIAL                :1;      ///<BIT [11] I2C0_SPECIAL
        uint32_t I2C0_10BITADDR_MASTER       :1;      ///<BIT [12] I2C0_10BITADDR_MASTER
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] reserved
    } b;
} I2cTargetAddressPort0_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_HS_MAR                 :3;      ///<BIT [2:0] I2C0_HS_MAR
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] reserved
    } b;
} I2cHighSpeedMasterModeCodeAddressPort0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_DAT                    :8;      ///<BIT [7:0] I2C0_DAT
        uint32_t I2C0_CMD                    :1;      ///<BIT [8] I2C0_CMD
        uint32_t RSVD_9_10                   :2;      ///<BIT [10:9] reserved
        uint32_t I2C0_FIRST_DATA_BYTE        :1;      ///<BIT [11] I2C0_FIRST_DATA_BYTE
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] reserved
    } b;
} I2cRxtxDataBufferAndCommandPort0_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_HS_SCL_HCNT            :16;     ///<BIT [15:0] I2C0_HS_SCL_HCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cHighSpeedClockSclHighCountPort0_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_HS_SCL_LCNT            :16;     ///<BIT [15:0] I2C0_HS_SCL_LCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cHighSpeedClockSclLowCountPort0_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_RX_UNDER               :1;      ///<BIT [0] I2C0_RX_UNDER
        uint32_t I2C0_RX_OVER                :1;      ///<BIT [1] I2C0_RX_OVER
        uint32_t I2C0_RX_FULL                :1;      ///<BIT [2] I2C0_RX_FULL
        uint32_t I2C0_TX_OVER                :1;      ///<BIT [3] I2C0_TX_OVER
        uint32_t I2C0_TX_EMPTY               :1;      ///<BIT [4] I2C0_TX_EMPTY
        uint32_t I2C0_RD_REQ                 :1;      ///<BIT [5] I2C0_RD_REQ
        uint32_t I2C0_TX_ABRT                :1;      ///<BIT [6] I2C0_TX_ABRT
        uint32_t I2C0_RX_DONE                :1;      ///<BIT [7] I2C0_RX_DONE
        uint32_t I2C0_ACT_CAP                :1;      ///<BIT [8] I2C0_ACT_CAP
        uint32_t I2C0_STOP_DET               :1;      ///<BIT [9] I2C0_STOP_DET
        uint32_t I2C0_START_DET              :1;      ///<BIT [10] I2C0_START_DET
        uint32_t I2C0_GEN_CALL               :1;      ///<BIT [11] I2C0_GEN_CALL
        uint32_t I2C0_RESTART_DET            :1;      ///<BIT [12] I2C0_RESTART_DET
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] reserved
    } b;
} I2cRawIntrStatusPort0_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_EN                     :1;      ///<BIT [0] I2C0_EN
        uint32_t I2C0_ABORT                  :1;      ///<BIT [1] I2C0_ABORT
        uint32_t I2C0_TX_CMD_BLOCK           :1;      ///<BIT [2] I2C0_TX_CMD_BLOCK
        uint32_t I2C0_SDA_STUCK_RECOVERY_ENABLE :1;      ///<BIT [3] I2C0_SDA_STUCK_RECOVERY_ENABLE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] reserved
    } b;
} I2cEnablePort0_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_ACT_STAT               :1;      ///<BIT [0] I2C0_ACT_STAT
        uint32_t I2C0_TFNF                   :1;      ///<BIT [1] I2C0_TFNF
        uint32_t I2C0_TFE                    :1;      ///<BIT [2] I2C0_TFE
        uint32_t I2C0_RFNE                   :1;      ///<BIT [3] I2C0_RFNE
        uint32_t I2C0_RFF                    :1;      ///<BIT [4] I2C0_RFF
        uint32_t I2C0_MST_ACTIVITY           :1;      ///<BIT [5] I2C0_MST_ACTIVITY
        uint32_t I2C0_SLV_ACTIVITY           :1;      ///<BIT [6] I2C0_SLV_ACTIVITY
        uint32_t I2C0_MST_HOLD_TX_FIFO_EMPTY :1;      ///<BIT [7] I2C0_MST_HOLD_TX_FIFO_EMPTY
        uint32_t I2C0_MST_HOLD_RX_FIFO_FULL  :1;      ///<BIT [8] I2C0_MST_HOLD_RX_FIFO_FULL
        uint32_t I2C0_SLV_HOLD_TX_FIFO_EMPTY :1;      ///<BIT [9] I2C0_SLV_HOLD_TX_FIFO_EMPTY
        uint32_t I2C0_SLV_HOLD_RX_FIFO_FULL  :1;      ///<BIT [10] I2C0_SLV_HOLD_RX_FIFO_FULL
        uint32_t I2C0_SDA_STUCK_NOT_RECOVERED :1;      ///<BIT [11] I2C0_SDA_STUCK_NOT_RECOVERED
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] reserved
    } b;
} I2cStatusPort0_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_ABRT_7B_ADDR_NOACK     :1;      ///<BIT [0] I2C0_ABRT_7B_ADDR_NOACK
        uint32_t I2C0_ABRT_10ADDR1_NOACK     :1;      ///<BIT [1] I2C0_ABRT_10ADDR1_NOACK
        uint32_t I2C0_ABRT_10ADDR2_NOACK     :1;      ///<BIT [2] I2C0_ABRT_10ADDR2_NOACK
        uint32_t I2C0_ABRT_TXDATA_NOACK      :1;      ///<BIT [3] I2C0_ABRT_TXDATA_NOACK
        uint32_t I2C0_ABRT_GCALL_NOACK       :1;      ///<BIT [4] I2C0_ABRT_GCALL_NOACK
        uint32_t I2C0_ABRT_GCALL_READ        :1;      ///<BIT [5] I2C0_ABRT_GCALL_READ
        uint32_t I2C0_ABRT_HS_ACKDET         :1;      ///<BIT [6] I2C0_ABRT_HS_ACKDET
        uint32_t I2C0_ABRT_SBYTE_ACKDET      :1;      ///<BIT [7] I2C0_ABRT_SBYTE_ACKDET
        uint32_t I2C0_ABRT_HS_NO_RSTRT       :1;      ///<BIT [8] I2C0_ABRT_HS_NO_RSTRT
        uint32_t I2C0_ABRT_SBYTE_NO_RSTRT    :1;      ///<BIT [9] I2C0_ABRT_SBYTE_NO_RSTRT
        uint32_t I2C0_ABRT_10B_RD_NO_RSTRT   :1;      ///<BIT [10] I2C0_ABRT_10B_RD_NO_RSTRT
        uint32_t I2C0_ABRT_MASTER_DIS        :1;      ///<BIT [11] I2C0_ABRT_MASTER_DIS
        uint32_t I2C0_ARB_LOST               :1;      ///<BIT [12] I2C0_ARB_LOST
        uint32_t I2C0_ABRT_SLV_FLUSH_TXFIFO  :1;      ///<BIT [13] I2C0_ABRT_SLV_FLUSH_TXFIFO
        uint32_t I2C0_ABRT_SLV_ARB_LOST      :1;      ///<BIT [14] I2C0_ABRT_SLV_ARB_LOST
        uint32_t I2C0_ABRT_SLV_RD_INTX       :1;      ///<BIT [15] I2C0_ABRT_SLV_RD_INTX
        uint32_t I2C0_ABRT_USER_ABORT        :1;      ///<BIT [16] I2C0_ABRT_USER_ABORT
        uint32_t RSVD_17_22                  :6;      ///<BIT [22:17] reserved
        uint32_t I2C0_TX_FLUSH_CNT           :9;      ///<BIT [31:23] I2C0_TX_FLUSH_CNT
    } b;
} I2cTransmitAbortSourcePort0_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_HS_SPKLEN              :8;      ///<BIT [7:0] I2C0_HS_SPKLEN
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} I2cHsSpikeSuppressionLimitPort0_t;

typedef struct
{
    I2cControlPort0_t i2cControlPort0;                                      // 0x0 : I2C_Control_Port_0 / I2C Control Port 0.
    I2cTargetAddressPort0_t i2cTargetAddressPort0;                          // 0x4 : I2C_Target_Address_Port_0 / I2C Target Address Port 0.
    I2cSlaveAddressPort0_t i2cSlaveAddressPort0;                            // 0x8 : I2C_Slave_Address_Port_0 / I2C Slave Address Port 0.
    I2cHighSpeedMasterModeCodeAddressPort0_t i2cHighSpeedMasterModeCodeAddressPort0;// 0xC : I2C_High_Speed_Master_Mode_Code_Address_Port_0 / I2C High Speed Master Mode Code Address Port 0.
    I2cRxtxDataBufferAndCommandPort0_t i2cRxtxDataBufferAndCommandPort0;    // 0x10 : I2C_Rx_Tx_Data_Buffer_and_Command_Port_0 / I2C Rx/Tx Data Buffer and Command Port 0.
    I2cStandardSpeedClockSclHighCountPort0_t i2cStandardSpeedClockSclHighCountPort0;// 0x14 : I2C_Standard_Speed_Clock_SCL_High_Count_Port_0 / I2C Standard Speed Clock SCL High Count Port 0.
    I2cStandardSpeedClockSclLowCountPort0_t i2cStandardSpeedClockSclLowCountPort0;// 0x18 : I2C_Standard_Speed_Clock_SCL_Low_Count_Port_0 / I2C Standard Speed Clock SCL Low Count Port 0.
    I2cFastSpeedClockSclHighCountPort0_t i2cFastSpeedClockSclHighCountPort0;// 0x1C : I2C_Fast_Speed_Clock_SCL_High_Count_Port_0 / I2C Fast Speed Clock SCL High Count Port 0.
    I2cFastSpeedClockSclLowCountPort0_t i2cFastSpeedClockSclLowCountPort0;  // 0x20 : I2C_Fast_Speed_Clock_SCL_Low_Count_Port_0 / I2C Fast Speed Clock SCL Low Count Port 0.
    I2cHighSpeedClockSclHighCountPort0_t i2cHighSpeedClockSclHighCountPort0;// 0x24 : I2C_High_Speed_Clock_SCL_High_Count_Port_0 / I2C High Speed Clock SCL High Count Port 0.
    I2cHighSpeedClockSclLowCountPort0_t i2cHighSpeedClockSclLowCountPort0;  // 0x28 : I2C_High_Speed_Clock_SCL_Low_Count_Port_0 / I2C High Speed Clock SCL Low Count Port 0.
    I2cIntrStatusPort0_t i2cIntrStatusPort0;                                // 0x2C : I2C_Interrupt_Status_Port_0 / I2C Interrupt Status Port 0.
    I2cIntrMaskPort0_t i2cIntrMaskPort0;                                    // 0x30 : I2C_Interrupt_Mask_Port_0 / I2C Interrupt Mask Port 0.
    I2cRawIntrStatusPort0_t i2cRawIntrStatusPort0;                          // 0x34 : I2C_Raw_Interrupt_Status_Port_0 / I2C Raw Interrupt Status Port 0.
    I2cReceiveFifoThrPort0_t i2cReceiveFifoThrPort0;                        // 0x38 : I2C_Receive_FIFO_Threshold_Port_0 / I2C Receive FIFO Threshold Port 0.
    I2cTransmitFifoThrPort0_t i2cTransmitFifoThrPort0;                      // 0x3C : I2C_Transmit_FIFO_Threshold_Port_0 / I2C Transmit FIFO Threshold Port 0.
    ClearCombinedAndIndividualIntrPort0_t clearCombinedAndIndividualIntrPort0;// 0x40 : Clear_Combined_and_Individual_Interrupt_Port_0 / Clear Combined and Individual Interrupt Port 0.
    ClearRxUnderIntrPort0_t clearRxUnderIntrPort0;                          // 0x44 : Clear_RX_UNDER_Interrupt_Port_0 / Clear RX_UNDER Interrupt Port 0.
    ClearRxOverIntrPort0_t clearRxOverIntrPort0;                            // 0x48 : Clear_RX_OVER_Interrupt_Port_0 / Clear RX_OVER Interrupt Port 0.
    ClearTxOverIntrPort0_t clearTxOverIntrPort0;                            // 0x4C : Clear_TX_OVER_Interrupt_Port_0 / Clear TX_OVER Interrupt Port 0.
    ClearRdReqIntrPort0_t clearRdReqIntrPort0;                              // 0x50 : Clear_RD_REQ_Interrupt_Port_0 / Clear RD_REQ Interrupt Port 0.
    ClearTxAbrtIntrPort0_t clearTxAbrtIntrPort0;                            // 0x54 : Clear_TX_ABRT_Interrupt_Port_0 / Clear TX_ABRT Interrupt Port 0.
    ClearRxDoneIntrPort0_t clearRxDoneIntrPort0;                            // 0x58 : Clear_RX_DONE_Interrupt_Port_0 / Clear RX_DONE Interrupt Port 0.
    ClearActivityIntrPort0_t clearActivityIntrPort0;                        // 0x5C : Clear_ACTIVITY_Interrupt_Port_0 / Clear ACTIVITY Interrupt Port 0.
    ClearStopDetIntrPort0_t clearStopDetIntrPort0;                          // 0x60 : Clear_STOP_DET_Interrupt_Port_0 / Clear STOP_DET Interrupt Port 0.
    ClearStartDetIntrPort0_t clearStartDetIntrPort0;                        // 0x64 : Clear_START_DET_Interrupt_Port_0 / Clear START_DET Interrupt Port 0.
    ClearGenCallIntrPort0_t clearGenCallIntrPort0;                          // 0x68 : Clear_GEN_CALL_Interrupt_Port_0 / Clear GEN_CALL Interrupt Port 0.
    I2cEnablePort0_t i2cEnablePort0;                                        // 0x6C : I2C_Enable_Port_0 / I2C Enable Port 0.
    I2cStatusPort0_t i2cStatusPort0;                                        // 0x70 : I2C_Status_Port_0 / I2C Status Port 0.
    I2cTransmitFifoLevelPort0_t i2cTransmitFifoLevelPort0;                  // 0x74 : I2C_Transmit_FIFO_Level_Port_0 / I2C Transmit FIFO Level Port 0.
    I2cReceiveFifoLevelPort0_t i2cReceiveFifoLevelPort0;                    // 0x78 : I2C_Receive_FIFO_Level_Port_0 / I2C Receive FIFO Level Port 0.
    I2cSdaHoldTimeLengthPort0_t i2cSdaHoldTimeLengthPort0;                  // 0x7C : I2C_SDA_Hold_Time_Length_Port_0 / I2C SDA Hold Time Length Port 0.
    I2cTransmitAbortSourcePort0_t i2cTransmitAbortSourcePort0;              // 0x80 : I2C_Transmit_Abort_Source_Port_0 / I2C Transmit Abort Source Port 0.
    I2cGenerateSlvDataNackPort0_t i2cGenerateSlvDataNackPort0;              // 0x84 : I2C_Generate_SLV_DATA_NACK_Port_0 / I2C Generate SLV_DATA_NACK Port 0.
    uint8_t rsvd88[12];                                                     // 0x88 : rsvd_88 / rsvd_88
    I2cSdaSetupPort0_t i2cSdaSetupPort0;                                    // 0x94 : I2C_SDA_Setup_Port_0 / I2C SDA Setup Port 0.
    I2cAckGeneralCallPort0_t i2cAckGeneralCallPort0;                        // 0x98 : I2C_ACK_General_Call_Port_0 / I2C ACK General Call Port 0.
    I2cEnableStatusPort0_t i2cEnableStatusPort0;                            // 0x9C : I2C_Enable_Status_Port_0 / I2C Enable Status Port 0.
    I2cSsAndFsSpikeSuppressionLimitPort0_t i2cSsAndFsSpikeSuppressionLimitPort0;// 0xA0 : I2C_SS_and_FS_Spike_Suppression_Limit_Port_0 / I2C SS and FS Spike Suppression Limit Port 0.
    I2cHsSpikeSuppressionLimitPort0_t i2cHsSpikeSuppressionLimitPort0;      // 0xA4 : I2C_HS_Spike_Suppression_Limit_Port_0 / I2C HS Spike Suppression Limit Port 0.
    I2cClearRestartDetIntrPort0_t i2cClearRestartDetIntrPort0;              // 0xA8 : I2C_Clear_RESTART_DET_Interrupt_Port_0 / I2C Clear RESTART_DET Interrupt Port 0.
    uint8_t rsvdAc[72];                                                     // 0xAC : rsvd_ac / rsvd_ac
    ComponentParameter1Port0_t componentParameter1Port0;                    // 0xF4 : Component_Parameter_1_Port_0 / Component Parameter 1 Port 0.
    uint8_t rsvdF8[4];                                                      // 0xF8 : rsvd_f8 / rsvd_f8
    uint32_t i2cPort0InterfaceIcComponentType;                              // 0xFC : I2C0_COMP_TYPE / IC Component Type.
} I2cPort0Interface_t;

COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cControlPort0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cTargetAddressPort0)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cHighSpeedMasterModeCodeAddressPort0)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cRxtxDataBufferAndCommandPort0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cHighSpeedClockSclHighCountPort0)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cHighSpeedClockSclLowCountPort0)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cRawIntrStatusPort0)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cEnablePort0)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cStatusPort0)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cTransmitAbortSourcePort0)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cHsSpikeSuppressionLimitPort0)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2cPort0Interface_t,i2cPort0InterfaceIcComponentType)==0xFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile I2cPort0Interface_t rI2cPort0Interface; ///< 0x10108000
