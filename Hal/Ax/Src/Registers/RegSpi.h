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
//spi Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DV_RNG_0                    :10;     ///<BIT [9:0] DV_RNG_0
        uint32_t RSVD_10_14                  :5;      ///<BIT [14:10] reserved
        uint32_t EN_0                        :1;      ///<BIT [15] EN_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} DeviceRange0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DV_SPI_CLK_PERIOD_0         :2;      ///<BIT [1:0] DV_SPI_CLK_PERIOD_0
        uint32_t DV_CHIP_SEL_SETUP_0         :3;      ///<BIT [4:2] DV_CHIP_SEL_SETUP_0
        uint32_t DV_CHIP_SEL_HOLD_0          :3;      ///<BIT [7:5] DV_CHIP_SEL_HOLD_0
        uint32_t DV_CHIP_SEL_WAIT_0          :6;      ///<BIT [13:8] DV_CHIP_SEL_WAIT_0
        uint32_t W_FIFO_INT_EN_0             :1;      ///<BIT [14] W_FIFO_INT_EN_0
        uint32_t DV_SPI_CLK_DIV2_0           :1;      ///<BIT [15] DV_SPI_CLK_DIV2_0
        uint32_t DT_RD_FLSH_CMD_0            :8;      ///<BIT [23:16] DT_RD_FLSH_CMD_0
        uint32_t DT_W_FLSH_CMD_0             :8;      ///<BIT [31:24] DT_W_FLSH_CMD_0
    } b;
} DeviceDesc0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BYT_PRGM_VAL_0              :16;     ///<BIT [15:0] BYT_PRGM_VAL_0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} AutoAddressIncrementCommandTimerValue0_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DV_ALLCT                    :2;      ///<BIT [1:0] DV_ALLCT
        uint32_t SPI_QUAD_MODE               :1;      ///<BIT [2] SPI_QUAD_MODE
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] reserved
        uint32_t SPI_HCLK_SAMPLE_ENABLE      :1;      ///<BIT [16] SPI_HCLK_SAMPLE_ENABLE
        uint32_t SPI_W_FIFO_PAR_EN           :1;      ///<BIT [17] SPI_W_FIFO_PAR_EN
        uint32_t SPI_W_FIFO_PAR_ERR_INJ      :1;      ///<BIT [18] SPI_W_FIFO_PAR_ERR_INJ
        uint32_t SPI_W_FIFO_INIT             :1;      ///<BIT [19] SPI_W_FIFO_INIT
        uint32_t SPI_CLK_PRESCALE            :3;      ///<BIT [22:20] SPI_CLK_PRESCALE
        uint32_t RSVD_23                     :1;      ///<BIT [23] reserved
        uint32_t SPI_CLK_PRESCALE_EN         :1;      ///<BIT [24] SPI_CLK_PRESCALE_EN
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] reserved
    } b;
} SpiCfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXT_DV_SEL                  :2;      ///<BIT [1:0] EXT_DV_SEL
        uint32_t DV_CMD_LEN                  :3;      ///<BIT [4:2] DV_CMD_LEN
        uint32_t DV_RD_W                     :1;      ///<BIT [5] DV_RD_W
        uint32_t DV_RD_LEN                   :2;      ///<BIT [7:6] DV_RD_LEN
        uint32_t DV_CMD                      :8;      ///<BIT [15:8] DV_CMD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} DeviceCommandControl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DV_W_FIFO_HLD               :1;      ///<BIT [0] DV_W_FIFO_HLD
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} DeviceWriteFifoHold_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SPI_W_FIFO_INT              :1;      ///<BIT [0] SPI_W_FIFO_INT
        uint32_t SPI_W_FIFO_PAR_ERR_INT      :1;      ///<BIT [1] SPI_W_FIFO_PAR_ERR_INT
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] reserved
    } b;
} SpiIntr_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SPI_W_FIFO_INT_MSK          :1;      ///<BIT [0] SPI_W_FIFO_INT_MSK
        uint32_t SPI_W_FIFO_PAR_ERR_INT_MSK  :1;      ///<BIT [1] SPI_W_FIFO_PAR_ERR_INT_MSK
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] reserved
    } b;
} SpiIntrMask_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SPI_W_FIFO_PAR_ERR_ADDR     :6;      ///<BIT [5:0] SPI_W_FIFO_PAR_ERR_ADDR
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] reserved
    } b;
} SpiParityErrorAddress_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SPI_W_FIFO_PAR_ERR_PAR      :4;      ///<BIT [3:0] SPI_W_FIFO_PAR_ERR_PAR
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] reserved
    } b;
} SpiParityErrorParity_t;

typedef struct
{
    DeviceDesc0_t deviceDesc0[2];                                           // 0x0 : Device_Descriptor_0 / Device Descriptor 0.
    uint8_t rsvd8[8];                                                       // 0x8 : rsvd_8 / rsvd_8
    DeviceRange0_t deviceRange0[2];                                         // 0x10 : Device_Range_0 / Device Range 0.
    uint8_t rsvd18[8];                                                      // 0x18 : rsvd_18 / rsvd_18
    SpiCfg_t spiCfg;                                                        // 0x20 : SPI_Configuration / SPI Configuration.
    uint8_t rsvd24[4];                                                      // 0x24 : rsvd_24 / rsvd_24
    uint32_t commandDependent;                                              // 0x28 : CMD_DPNDNT / Command Dependent.
    DeviceCommandControl_t deviceCommandControl;                            // 0x2C : Device_Command_Control / Device Command Control.
    uint32_t deviceCommandReturnedData;                                     // 0x30 : DV_CMD_RT_DATA / Device Command Returned Data.
    DeviceWriteFifoHold_t deviceWriteFifoHold;                              // 0x34 : Device_Write_FIFO_Hold / Device Write FIFO Hold.
    AutoAddressIncrementCommandTimerValue0_t autoAddressIncrementCommandTimerValue0[2];// 0x38 : Auto_Address_Increment_Command_Timer_Value_0 / Auto Address Increment Command Timer Value 0.
    uint8_t rsvd40[8];                                                      // 0x40 : rsvd_40 / rsvd_40
    SpiIntr_t spiIntr;                                                      // 0x48 : SPI_Interrupt / SPI Interrupt.
    SpiIntrMask_t spiIntrMask;                                              // 0x4C : SPI_Interrupt_Mask / SPI Interrupt Mask
    SpiParityErrorAddress_t spiParityErrorAddress;                          // 0x50 : SPI_PAR_ERR_ADDR / SPI Parity Error Address
    uint32_t spiParityErrorDataSpiWFifoParErrData;                          // 0x54 : SPI_PAR_ERR_DATA / SPI Parity Error Data
    SpiParityErrorParity_t spiParityErrorParity;                            // 0x58 : SPI_PAR_ERR_PAR / SPI Parity Error Parity
} Spi_t;

COMPILE_ASSERT(offsetof(Spi_t,spiCfg)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,commandDependent)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,deviceCommandControl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,deviceCommandReturnedData)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,deviceWriteFifoHold)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,spiIntr)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,spiIntrMask)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,spiParityErrorAddress)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,spiParityErrorDataSpiWFifoParErrData)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Spi_t,spiParityErrorParity)==0x58,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Spi_t rSpi; ///< 0x1D000000
