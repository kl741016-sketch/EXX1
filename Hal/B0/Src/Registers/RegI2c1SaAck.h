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
//! @brief I2C1_SA_ACK_regs Registers
//!
//=============================================================================

// Generated with Dullahan v2.6.0.6d3facc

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
        uint32_t I2C1_SA_ACK_SAR1            :7;      ///<BIT [6:0] I2C1_SA_ACK_SAR1
        uint32_t RESERVED_0                  :25;     ///<BIT [31:7] reserved_0
    } b;
} I2cSlaveAddressAckSlaveAddress1Port1_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_SA_ACK_SAR1_EN         :1;      ///<BIT [0] I2C1_SA_ACK_SAR1_EN
        uint32_t I2C1_SA_ACK_SAR2_EN         :1;      ///<BIT [1] I2C1_SA_ACK_SAR2_EN
        uint32_t I2C1_SA_ACK_SAR3_EN         :1;      ///<BIT [2] I2C1_SA_ACK_SAR3_EN
        uint32_t I2C1_SA_ACK_SAR4_EN         :1;      ///<BIT [3] I2C1_SA_ACK_SAR4_EN
        uint32_t RESERVED_0                  :28;     ///<BIT [31:4] reserved_0
    } b;
} I2cSlaveAddressAckControlPort1_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_SA_ACK_ADDR_PHASE      :1;      ///<BIT [0] I2C1_SA_ACK_ADDR_PHASE
        uint32_t RESERVED_0                  :31;     ///<BIT [31:1] reserved_0
    } b;
} I2cSlaveAddressAckStatusPort1_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C1_SA_ACK_SPKLEN          :8;      ///<BIT [7:0] I2C1_SA_ACK_SPKLEN
        uint32_t RESERVED_0                  :24;     ///<BIT [31:8] reserved_0
    } b;
} I2cSpikeSuppressionLimitPort1_t;

typedef struct
{
    I2cSlaveAddressAckControlPort1_t i2cSlaveAddressAckControlPort1;        // 0x0 : I2C Slave Address ACK Control Port 1 / 
    I2cSlaveAddressAckStatusPort1_t i2cSlaveAddressAckStatusPort1;          // 0x4 : I2C Slave Address ACK Status Port 1 / 
    I2cSlaveAddressAckSlaveAddress1Port1_t i2cSlaveAddressAckSlaveAddress1Port1[4];// 0x8 : I2C Slave Address ACK Slave Address 1 Port 1 / 
    I2cSpikeSuppressionLimitPort1_t i2cSpikeSuppressionLimitPort1;          // 0x18 : I2C Spike Suppression Limit Port 1 / 
} I2c1SaAck_t;

COMPILE_ASSERT(offsetof(I2c1SaAck_t,i2cSlaveAddressAckControlPort1)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(I2c1SaAck_t,i2cSlaveAddressAckStatusPort1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(I2c1SaAck_t,i2cSlaveAddressAckSlaveAddress1Port1)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(I2c1SaAck_t,i2cSpikeSuppressionLimitPort1)==0x18,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile I2c1SaAck_t rI2c1SaAck; ///< 0x10109400
