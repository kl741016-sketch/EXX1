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
//id_efuse Registers structure definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START                       :1;      ///<BIT [0] START
        uint32_t WRITE                       :1;      ///<BIT [1] WRITE
        uint32_t READ                        :1;      ///<BIT [2] READ
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVD
        uint32_t READ_BACK                   :1;      ///<BIT [4] READ_BACK
        uint32_t RSVD_5                      :1;      ///<BIT [5] RSVD
        uint32_t PDWN                        :1;      ///<BIT [6] PDWN
        uint32_t MARGIN_READ                 :1;      ///<BIT [7] MARGIN_READ
        uint32_t TEST_EN                     :1;      ///<BIT [8] TEST_EN
        uint32_t TEST_MODE                   :2;      ///<BIT [10:9] TEST_MODE
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] RSVD
    } b;
} IdEfuseControl_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] DONE
        uint32_t RSVD                        :31;     ///<BIT [31:1] RSVD
    } b;
} IdEfuseIntr_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE_MASK                   :1;      ///<BIT [0] DONE_MASK
        uint32_t RSVD                        :31;     ///<BIT [31:1] RSVD
    } b;
} IdEfuseIntrMask_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROW_ADDR                    :10;     ///<BIT [9:0] ROW_ADDR
        uint32_t RSVD                        :22;     ///<BIT [31:10] RSVD
    } b;
} IdEfuseRowAddress_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OTP_RF                      :4;      ///<BIT [3:0] OTP_RF
        uint32_t RSVD                        :28;     ///<BIT [31:4] RSVD
    } b;
} IdEfuseRedundancyField_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] ENABLE
        uint32_t WRITE_TIME                  :15;     ///<BIT [15:1] WRITE_TIME
        uint32_t RSVD                        :16;     ///<BIT [31:16] RSVD
    } b;
} IdEfuseSclkControl_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FUSE_CSB                    :1;      ///<BIT [0] FUSE_CSB
        uint32_t FUSE_STROBE                 :1;      ///<BIT [1] FUSE_STROBE
        uint32_t FUSE_LOAD                   :1;      ///<BIT [2] FUSE_LOAD
        uint32_t FUSE_PGENB                  :1;      ///<BIT [3] FUSE_PGENB
        uint32_t FUSE_PS                     :1;      ///<BIT [4] FUSE_PS
        uint32_t FUSE_PD                     :1;      ///<BIT [5] FUSE_PD
        uint32_t FUSE_MR                     :1;      ///<BIT [6] FUSE_MR
        uint32_t FUSE_TRCS                   :1;      ///<BIT [7] FUSE_TRCS
        uint32_t FUSE_AT                     :2;      ///<BIT [9:8] FUSE_AT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD
        uint32_t FUSE_A                      :10;     ///<BIT [25:16] FUSE_A
        uint32_t RSVD_26_30                  :5;      ///<BIT [30:26] RSVD
        uint32_t CPU_DIR_CTRL_EN             :1;      ///<BIT [31] CPU_DIR_CTRL_EN
    } b;
} IdEfuseCpuDirectControl_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FUSE_RF                     :4;      ///<BIT [3:0] FUSE_RF
        uint32_t RSVD                        :28;     ///<BIT [31:4] RSVD
    } b;
} IdEfuseCpuDirectControlRedundancyField_t;

typedef struct
{
    IdEfuseControl_t idEfuseControl;                                        // 0x0 : IDFuseCntrl / ID EFUSE Control
    IdEfuseIntr_t idEfuseIntr;                                              // 0x4 : IDFuseInt / ID EFUSE Interrupt
    IdEfuseIntrMask_t idEfuseIntrMask;                                      // 0x8 : IDFuseIntMsk / ID EFUSE Interrupt Mask
    uint8_t rsvdC[4];                                                       // 0xC : rsvd_c / rsvd_c
    IdEfuseRowAddress_t idEfuseRowAddress;                                  // 0x10 : IDFuseRowAddr / ID EFUSE Row Address
    uint32_t idEfuseDataOtpData;                                            // 0x14 : IDFuseData / ID EFUSE Data
    uint8_t rsvd18[12];                                                     // 0x18 : rsvd_18 / rsvd_18
    IdEfuseRedundancyField_t idEfuseRedundancyField;                        // 0x24 : IDFuseRF / ID EFUSE Redundancy Field
    uint8_t rsvd28[16];                                                     // 0x28 : rsvd_28 / rsvd_28
    IdEfuseSclkControl_t idEfuseSclkControl;                                // 0x38 : IDFuseSclkCntrl / ID EFUSE SCLK Control
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    IdEfuseCpuDirectControl_t idEfuseCpuDirectControl;                      // 0x40 : IDFuseCPUDirCntrl / ID EFUSE CPU Direct Control
    uint32_t idEfuseCpuDirectControlDataFuseData;                           // 0x44 : IDFuseCPUDirCntrlData / ID EFUSE CPU Direct Control Data
    IdEfuseCpuDirectControlRedundancyField_t idEfuseCpuDirectControlRedundancyField;// 0x48 : IDFuseCPUDirCntrlRF / ID EFUSE CPU Direct Control Redundancy Field
} IdEfuse_t;

COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseIntr)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseIntrMask)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseRowAddress)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseDataOtpData)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseRedundancyField)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseSclkControl)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseCpuDirectControl)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseCpuDirectControlDataFuseData)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(IdEfuse_t,idEfuseCpuDirectControlRedundancyField)==0x48,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile IdEfuse_t rIdEfuse; ///< 0x10110000
