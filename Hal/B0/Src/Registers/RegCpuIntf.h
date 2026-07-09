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
//! @brief cpuif Registers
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
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] rsvd_0_3
        uint32_t CFGEND                      :4;      ///<BIT [7:4] CFGEND
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] rsvd_8_11
        uint32_t CFGNMFI                     :4;      ///<BIT [15:12] CFGNMFI
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] rsvd_16_23
        uint32_t AXIPARITYLEVEL              :1;      ///<BIT [24] AXIPARITYLEVEL
        uint32_t DBGSWENABLE                 :4;      ///<BIT [28:25] DBGSWENABLE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} Cortexr8ControlRegister_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t EN                          :1;      ///<BIT [12] ENABLE
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} Ir8Mfilter_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :4;      ///<BIT [3:0] ENABLE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} Cortexr8ExternalEventEnable_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :4;      ///<BIT [3:0] ENABLE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} Cortexr8WatchDogResetControl_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTL                         :16;     ///<BIT [15:0] CTL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CpuScuRamControl_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTL                         :16;     ///<BIT [15:0] CTL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CpuCacheRamControl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTL                         :16;     ///<BIT [15:0] CTL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CpuTcmRamControl_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INTFDIV2_ON                 :1;      ///<BIT [0] INTFDIV2_ON
        uint32_t PERPHCLK_ON                 :1;      ///<BIT [1] PERPHCLK_ON
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} Cortexr8ClockControl_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORE_SW_RESET_N             :4;      ///<BIT [3:0] Core_SW_Reset_N
        uint32_t ETM_SW_RESET_N              :4;      ///<BIT [7:4] ETM_SW_Reset_N
        uint32_t WD_SW_RESET_N               :4;      ///<BIT [11:8] WD_SW_Reset_N
        uint32_t DBG_SW_RESET_N              :4;      ///<BIT [15:12] DBG_SW_Reset_N
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} Cortexr8Softreset_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT                         :1;      ///<BIT [0] INT
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} Scuevabort_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTL                         :16;     ///<BIT [15:0] CTL
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} Cortexr8SramControl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PWRCTLO0                    :2;      ///<BIT [1:0] PWRCTLO0
        uint32_t PWRCTLO1                    :2;      ///<BIT [3:2] PWRCTLO1
        uint32_t PWRCTLO2                    :2;      ///<BIT [5:4] PWRCTLO2
        uint32_t PWRCTLO3                    :2;      ///<BIT [7:6] PWRCTLO3
        uint32_t SCUIDLE                     :1;      ///<BIT [8] SCUIDLE
        uint32_t STANDBYWFE                  :4;      ///<BIT [12:9] STANDBYWFE
        uint32_t STANDBYWFI                  :4;      ///<BIT [16:13] STANDBYWFI
        uint32_t SMPNAMP                     :4;      ///<BIT [20:17] SMPnAMP
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} Cortexr8PowerControl_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INFAXIWAIT                  :1;      ///<BIT [0] InfAxiWait
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t WTABTENCTL                  :16;     ///<BIT [31:16] WtAbtEnCtl
    } b;
} Cortexr8SharedRamController_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DCEBEMPTY                   :4;      ///<BIT [3:0] DCEBEMPTY
        uint32_t ICEBEMPTY                   :4;      ///<BIT [7:4] ICEBEMPTY
        uint32_t DTCMEBEMPTY0                :1;      ///<BIT [8] DTCMEBEMPTY0
        uint32_t ITCMEBEMPTY0                :1;      ///<BIT [9] ITCMEBEMPTY0
        uint32_t DTCMEBEMPTY1                :1;      ///<BIT [10] DTCMEBEMPTY1
        uint32_t ITCMEBEMPTY1                :1;      ///<BIT [11] ITCMEBEMPTY1
        uint32_t DTCMEBEMPTY2                :1;      ///<BIT [12] DTCMEBEMPTY2
        uint32_t ITCMEBEMPTY2                :1;      ///<BIT [13] ITCMEBEMPTY2
        uint32_t DTCMEBEMPTY3                :1;      ///<BIT [14] DTCMEBEMPTY3
        uint32_t ITCMEBEMPTY3                :1;      ///<BIT [15] ITCMEBEMPTY3
        uint32_t SCUEBEMPTY                  :1;      ///<BIT [16] SCUEBEMPTY
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} Cortexr8Status_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC                         :18;     ///<BIT [17:0] ECC
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} EccErrAddr_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC                         :8;      ///<BIT [7:0] ECC
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EccErrValue_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC                         :2;      ///<BIT [1:0] ECC
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} EccErrStatus_t;

/// @brief 0xB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESP                        :2;      ///<BIT [1:0] RESP
        uint32_t RMW                         :1;      ///<BIT [2] RMW
        uint32_t ECC_FUNC                    :1;      ///<BIT [3] ECC_FUNC
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} EccErrEnable_t;

/// @brief 0xB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAMERR                      :1;      ///<BIT [0] RAMERR
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t FATALRAMERR                 :4;      ///<BIT [11:8] FATALRAMERR
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} Cr8RamErrStatus_t;

typedef struct
{
    Cortexr8ControlRegister_t cortexr8ControlRegister;                      // 0x0 : i_R8_ControlReg / CortexR8 Control Register.
    Ir8Mfilter_t ir8Mfilter;                                                // 0x4 : i_R8_MFILTER / IR8 MFILTER.
    Cortexr8ExternalEventEnable_t cortexr8ExternalEventEnable;              // 0x8 : i_R8_EXT_EVENT / CortexR8 external event enable.
    Cortexr8WatchDogResetControl_t cortexr8WatchDogResetControl;            // 0xC : i_R8_WDRESETREQ / CortexR8 Watch Dog Reset Control.
    uint8_t rsvd10[16];                                                     // 0x10 : rsvd_10 / rsvd_10
    CpuScuRamControl_t cpuScuRamControl;                                    // 0x20 : i_R8_CPU_SCU_RAM / CPU SCU RAM Control.
    CpuCacheRamControl_t cpuCacheRamControl;                                // 0x24 : i_R8_CPU_CPU_RAM / CPU CACHE RAM Control.
    uint8_t rsvd28[12];                                                     // 0x28 : rsvd_28 / rsvd_28
    CpuTcmRamControl_t cpuTcmRamControl;                                    // 0x34 : i_R8_CPU_TCM_RAM / CPU TCM RAM Control.
    Cortexr8ClockControl_t cortexr8ClockControl;                            // 0x38 : i_R8_ClkControl / CortexR8 Clock Control.
    Cortexr8Softreset_t cortexr8Softreset;                                  // 0x3C : i_R8_SoftReset / CortexR8 SoftReset
    Scuevabort_t scuevabort;                                                // 0x40 : i_R8_SCUEVABORT / SCUEVABORT
    Cortexr8SramControl_t cortexr8SramControl;                              // 0x44 : i_R8_SHRAM_RAM / CortexR8 SRAM Control.
    uint8_t rsvd48[4];                                                      // 0x48 : rsvd_48 / rsvd_48
    Cortexr8PowerControl_t cortexr8PowerControl;                            // 0x4C : o_R8_PwrCntrl / CortexR8 Power Control.
    uint32_t cortexr8SharedRamAbortLowAddress1;                             // 0x50 : i_R8_ABORTLOWADDR1 / CortexR8 Shared RAM Abort Low Address 1.
    uint32_t cortexr8SharedRamAbortHighAddress1;                            // 0x54 : i_R8_ABORTHIGHADDR1 / CortexR8 Shared RAM Abort High Address 1.
    uint32_t cortexr8SharedRamAbortLowAddress2;                             // 0x58 : i_R8_ABORTLOWADDR2 / CortexR8 Shared RAM Abort Low Address 2.
    uint32_t cortexr8SharedRamAbortHighAddress2;                            // 0x5C : i_R8_ABORTHIGHADDR2 / CortexR8 Shared RAM Abort High Address 2.
    uint32_t cortexr8SharedRamAbortSingleAddress;                           // 0x60 : i_R8_ABORTSINGLEADDR / CortexR8 Shared RAM Abort Single Address.
    uint32_t cortexr8SharedRamAxiRdwtabt;                                   // 0x64 : i_R8_AxiRdWtAbt / CortexR8 Shared RAM AXI RdWtAbt.
    uint32_t cortexr8SharedRamAxiWait;                                      // 0x68 : i_R8_AxiWrWait / CortexR8 Shared RAM AXI Wait.
    Cortexr8SharedRamController_t cortexr8SharedRamController;              // 0x6C : i_R8_SharedRAMCtl / CortexR8 Shared RAM Controller.
    Cortexr8Status_t cortexr8Status;                                        // 0x70 : o_R8_Status / CortexR8 Status.
    uint8_t rsvd74[20];                                                     // 0x74 : rsvd_74 / rsvd_74
    uint32_t intrPolarity[4];                                               // 0x88 : InterruptPolarity31_0 / Interrupt Polarity 31-0.
    uint8_t rsvd98[8];                                                      // 0x98 : rsvd_98 / rsvd_98
    EccErrAddr_t eccErrAddr;                                                // 0xA0 : i_R8_SSRAM_ERR_ADDR / ecc_err_addr
    uint32_t eccErrData6332;                                                // 0xA4 : i_R8_SSRAM_ERR_DATA_H_ECC / ecc_err_data_63_32
    uint32_t eccErrData310;                                                 // 0xA8 : i_R8_SSRAM_ERR_DATA_L_ECC / ecc_err_data_31_0
    EccErrValue_t eccErrValue;                                              // 0xAC : i_R8_SSRAM_ERR_VALUE / ecc_err_value
    EccErrStatus_t eccErrStatus;                                            // 0xB0 : i_R8_SSRAM_ERR_Status / ecc_err_status
    EccErrEnable_t eccErrEnable;                                            // 0xB4 : i_R8_SSRAM_ECC_EN / ecc_err_enable
    Cr8RamErrStatus_t cr8RamErrStatus;                                      // 0xB8 : o_R8_ERR / CR8 RAM Err Status
    uint8_t endPadding[68];
} Cpuif_t;

COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8ControlRegister)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,ir8Mfilter)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8ExternalEventEnable)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8WatchDogResetControl)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cpuScuRamControl)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cpuCacheRamControl)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cpuTcmRamControl)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8ClockControl)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8Softreset)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,scuevabort)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SramControl)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8PowerControl)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAbortLowAddress1)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAbortHighAddress1)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAbortLowAddress2)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAbortHighAddress2)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAbortSingleAddress)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAxiRdwtabt)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamAxiWait)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8SharedRamController)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,cortexr8Status)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,intrPolarity)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrData6332)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrData310)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrValue)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrStatus)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Cpuif_t,eccErrEnable)==0xB4,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Cpuif_t rCpuif[2]; ///< 0x14140000
extern volatile Cpuif_t rCpuifFpp[2]; ///< 0xF4140000
