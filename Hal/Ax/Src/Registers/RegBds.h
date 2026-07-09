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
//bds Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_ABT_WR_REQ          :1;      ///<BIT [0] BDS_AXI_ABT_WR_REQ
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsAxiAbortControl0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_ALMOST_EMPTY_READ_SLOT_NUM_THRE :8;      ///<BIT [7:0] BDS_ALMOST_EMPTY_READ_SLOT_NUM_THRE
        uint32_t BDS_ALMOST_FULL_READ_SLOT_NUM_THRE :8;      ///<BIT [15:8] BDS_ALMOST_FULL_READ_SLOT_NUM_THRE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} BdsAlmostFullEmptySlotThr1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_0 :4;      ///<BIT [3:0] BDS_BUF_NUM_READ_SLOT_CHD_0
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_1 :4;      ///<BIT [11:8] BDS_BUF_NUM_READ_SLOT_CHD_1
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_2 :4;      ///<BIT [19:16] BDS_BUF_NUM_READ_SLOT_CHD_2
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_3 :4;      ///<BIT [27:24] BDS_BUF_NUM_READ_SLOT_CHD_3
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsSlotNumberForReadChannelDedicatedSlots03_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_CW_ID               :4;      ///<BIT [3:0] BDS_AXI_CW_ID
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_AXI_CW_LEN              :8;      ///<BIT [15:8] BDS_AXI_CW_LEN
        uint32_t BDS_AXI_CW_LOCK             :2;      ///<BIT [17:16] BDS_AXI_CW_LOCK
        uint32_t BDS_AXI_WR_CACHEABLE        :1;      ///<BIT [18] BDS_AXI_WR_CACHEABLE
        uint32_t BDS_AXI_WR_BUFFERABLE       :1;      ///<BIT [19] BDS_AXI_WR_BUFFERABLE
        uint32_t BDS_AXI_CW_PROT             :3;      ///<BIT [22:20] BDS_AXI_CW_PROT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t BDS_AXI_CW_MAXRSP           :5;      ///<BIT [28:24] BDS_AXI_CW_MAXRSP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} BdsAxiCfg1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MBS_STT_CPU_0           :1;      ///<BIT [0] BDS_MBS_STT_CPU_0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsMbsSttCpu0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_0 :4;      ///<BIT [3:0] BDS_BUF_NUM_PROG_SLOT_CHD_0
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_1 :4;      ///<BIT [11:8] BDS_BUF_NUM_PROG_SLOT_CHD_1
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_2 :4;      ///<BIT [19:16] BDS_BUF_NUM_PROG_SLOT_CHD_2
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_3 :4;      ///<BIT [27:24] BDS_BUF_NUM_PROG_SLOT_CHD_3
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsSlotNumberForProgramChannelDedicatedSlots03_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_SLOT_SIZE           :13;     ///<BIT [12:0] BDS_BUF_SLOT_SIZE
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t BDS_BUF_NUM_SLOT_GRP        :6;      ///<BIT [21:16] BDS_BUF_NUM_SLOT_GRP
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} BdsCamGroupsSlotNumbers_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_READ_SLOT_SHR   :6;      ///<BIT [5:0] BDS_BUF_NUM_READ_SLOT_SHR
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t BDS_BUF_NUM_PROG_SLOT_SHR   :6;      ///<BIT [13:8] BDS_BUF_NUM_PROG_SLOT_SHR
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} BdsSlotNumberForSharedSlots_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_ERR_INJ             :8;      ///<BIT [7:0] BDS_MEM_ERR_INJ
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} BdsBufMemErrCfg0_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_1BE_EN              :1;      ///<BIT [0] BDS_MEM_1BE_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsBufMemErrCfg1_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_DATA_136_128 :9;      ///<BIT [8:0] BDS_MEM_CPU_ACC_DATA_136_128
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} BdsCpuAccessInputOutputData136128_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_ADDR        :11;     ///<BIT [10:0] BDS_MEM_CPU_ACC_ADDR
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} BdsCpuAccessAddress_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_EN          :1;      ///<BIT [0] BDS_MEM_CPU_ACC_EN
        uint32_t BDS_MEM_CPU_WR1_RD0         :1;      ///<BIT [1] BDS_MEM_CPU_WR1_RD0
        uint32_t BDS_MEM_CPU_ACC_ADDR_AUTO_INC :1;      ///<BIT [2] BDS_MEM_CPU_ACC_ADDR_AUTO_INC
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t BDS_MEM_CPU_ACC_ID          :4;      ///<BIT [7:4] BDS_MEM_CPU_ACC_ID
        uint32_t BDS_MEM_CPU_ACC_DATA_SEL    :2;      ///<BIT [9:8] BDS_MEM_CPU_ACC_DATA_SEL
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} BdsCpuAccessControl_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_WR_XFER_DONE        :1;      ///<BIT [0] BDS_AXI_WR_XFER_DONE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsAxiAbortStatus_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST                         :1;      ///<BIT [0] RST
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsTopCtrl_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_EN          :1;      ///<BIT [0] BDS_CAM_CPU_ACC_EN
        uint32_t BDS_CAM_CPU_ACC_ID          :4;      ///<BIT [4:1] BDS_CAM_CPU_ACC_ID
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} BdsCamCpuAccess0_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_ADDR        :5;      ///<BIT [4:0] BDS_CAM_CPU_ACC_ADDR
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} BdsCamCpuAccess1_t;

/// @brief 0x208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_DATA        :27;     ///<BIT [26:0] BDS_CAM_CPU_ACC_DATA
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} BdsCamCpuAccess2_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_MEM_WRTC_EN         :1;      ///<BIT [0] BDS_BUF_MEM_WRTC_EN
        uint32_t BDS_BUF_MEM_WTC             :2;      ///<BIT [2:1] BDS_BUF_MEM_WTC
        uint32_t BDS_BUF_MEM_RTC             :2;      ///<BIT [4:3] BDS_BUF_MEM_RTC
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t BDS_BUF_MEM_SD              :4;      ///<BIT [19:16] BDS_BUF_MEM_SD
        uint32_t BDS_BUF_MEM_SLP             :4;      ///<BIT [23:20] BDS_BUF_MEM_SLP
        uint32_t BDS_BUF_MEM_DSLP            :4;      ///<BIT [27:24] BDS_BUF_MEM_DSLP
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsBufMemCtrl_t;

/// @brief 0xFFFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SD_HD_MAPPING_FOR_000       :2;      ///<BIT [1:0] SD_HD_MAPPING_FOR_000
        uint32_t SD_HD_MAPPING_FOR_001       :2;      ///<BIT [3:2] SD_HD_MAPPING_FOR_001
        uint32_t SD_HD_MAPPING_FOR_010       :2;      ///<BIT [5:4] SD_HD_MAPPING_FOR_010
        uint32_t SD_HD_MAPPING_FOR_011       :2;      ///<BIT [7:6] SD_HD_MAPPING_FOR_011
        uint32_t SD_HD_MAPPING_FOR_100       :2;      ///<BIT [9:8] SD_HD_MAPPING_FOR_100
        uint32_t SD_HD_MAPPING_FOR_101       :2;      ///<BIT [11:10] SD_HD_MAPPING_FOR_101
        uint32_t SD_HD_MAPPING_FOR_110       :2;      ///<BIT [13:12] SD_HD_MAPPING_FOR_110
        uint32_t SD_HD_MAPPING_FOR_111       :2;      ///<BIT [15:14] SD_HD_MAPPING_FOR_111
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} EcuDecRrd2bcLut_t;

typedef struct
{
    BdsCamGroupsSlotNumbers_t bdsCamGroupsSlotNumbers;                      // 0x0 : bds_reg_000 / Backend Data Storage CAM groups slot numbers
    BdsSlotNumberForSharedSlots_t bdsSlotNumberForSharedSlots;              // 0x4 : bds_reg_004 / Backend Data Storage slot number for shared slots
    BdsSlotNumberForProgramChannelDedicatedSlots03_t bdsSlotNumberForProgramChannelDedicatedSlots03[4];// 0x8 : bds_reg_008 / Backend Data Storage slot number for program channel dedicated slots 0_3
    BdsSlotNumberForReadChannelDedicatedSlots03_t bdsSlotNumberForReadChannelDedicatedSlots03[4];// 0x18 : bds_reg_018 / Backend Data Storage slot number for read channel dedicated slots 0_3
    BdsBufMemErrCfg0_t bdsBufMemErrCfg0;                                    // 0x28 : bds_reg_028 / BDS_BUF_MEM_ERR_CFG_0
    BdsBufMemErrCfg1_t bdsBufMemErrCfg1;                                    // 0x2C : bds_reg_02C / BDS_BUF_MEM_ERR_CFG_1
    uint32_t bdsCpuAccessInputOutputData310BdsMemCpuAccData310;             // 0x30 : bds_reg_030 / Backend Data Storage CPU access input_output data 31_0
    uint32_t bdsCpuAccessInputOutputData6332BdsMemCpuAccData6332;           // 0x34 : bds_reg_034 / Backend Data Storage CPU access input_output data_63_32
    uint32_t bdsCpuAccessInputOutputData9564BdsMemCpuAccData9564;           // 0x38 : bds_reg_038 / Backend Data Storage CPU access input_output data_95_64
    uint32_t bdsCpuAccessInputOutputData12796BdsMemCpuAccData12796;         // 0x3C : bds_reg_03C / Backend Data Storage CPU access input_output data_127_96
    BdsCpuAccessInputOutputData136128_t bdsCpuAccessInputOutputData136128;  // 0x40 : bds_reg_040 / Backend Data Storage CPU access input_output data_136_128
    BdsCpuAccessAddress_t bdsCpuAccessAddress;                              // 0x44 : bds_reg_044 / Backend Data Storage CPU access address
    BdsCpuAccessControl_t bdsCpuAccessControl;                              // 0x48 : bds_reg_048 / Backend Data Storage CPU access control
    BdsAxiCfg1_t bdsAxiCfg1[2];                                             // 0x4C : BDS_REG_04C / BDS AXI Configuration 1
    uint8_t rsvd54[4];                                                      // 0x54 : rsvd_54 / rsvd_54
    BdsAlmostFullEmptySlotThr1_t bdsAlmostFullEmptySlotThr1[2];             // 0x58 : BDS_REG_058 / BDS Almost Full_Empty Slot Threshold 1
    BdsAxiAbortControl0_t bdsAxiAbortControl0[2];                           // 0x60 : BDS_REG_060 / BDS AXI Abort Control 0
    BdsAxiAbortStatus_t bdsAxiAbortStatus;                                  // 0x68 : BDS_REG_068 / BDS AXI Abort Status
    BdsAxiAbortControl0_t bdsAxiAbortControl;                               // 0x6C : BDS_REG_06C / BDS AXI Abort Control
    uint8_t rsvd70[16];                                                     // 0x70 : rsvd_70 / rsvd_70
    BdsTopCtrl_t bdsTopCtrl;                                                // 0x80 : BDS_REG_080 / BDS_TOP_CTRL
    uint8_t rsvd84[124];                                                    // 0x84 : rsvd_84 / rsvd_84
    uint32_t bdsMbcData0Cpu0BdsMbcData00;                                   // 0x100 : BDS_REG_100 / BDS MBC DATA 0 CPU 0
    uint32_t bdsMbcData1Cpu0;                                               // 0x104 : BDS_REG_104 / BDS MBC DATA 1 CPU 0
    BdsMbsSttCpu0_t bdsMbsSttCpu0;                                          // 0x108 : BDS_REG_108 / BDS MBS STT CPU 0
    uint32_t bdsMbsData0Cpu0;                                               // 0x10C : BDS_REG_10c / BDS MBS DATA 0 CPU 0
    uint32_t bdsMbsData1Cpu0;                                               // 0x110 : BDS_REG_110 / BDS MBS DATA 1 CPU 0
    uint32_t bdsMbcData0Cpu1BdsMbcData01;                                   // 0x114 : BDS_REG_114 / BDS MBC DATA 0 CPU 1
    uint32_t bdsMbcData1Cpu1;                                               // 0x118 : BDS_REG_118 / BDS MBC DATA 1 CPU 1
    BdsMbsSttCpu0_t bdsMbsSttCpu1;                                          // 0x11C : BDS_REG_11c / BDS MBS STT CPU 1
    uint32_t bdsMbsData0Cpu1;                                               // 0x120 : BDS_REG_120 / BDS MBS DATA 0 CPU 1
    uint32_t bdsMbsData1Cpu1;                                               // 0x124 : BDS_REG_124 / BDS MBS DATA 1 CPU 1
    uint32_t bdsMbcData0Cpu2BdsMbcData02;                                   // 0x128 : BDS_REG_128 / BDS MBC DATA 0 CPU 2
    uint32_t bdsMbcData1Cpu2;                                               // 0x12C : BDS_REG_12c / BDS MBC DATA 1 CPU 2
    BdsMbsSttCpu0_t bdsMbsSttCpu2;                                          // 0x130 : BDS_REG_130 / BDS MBS STT CPU 2
    uint32_t bdsMbsData0Cpu2;                                               // 0x134 : BDS_REG_134 / BDS MBS DATA 0 CPU 2
    uint32_t bdsMbsData1Cpu2;                                               // 0x138 : BDS_REG_138 / BDS MBS DATA 1 CPU 2
    uint32_t bdsMbcData0Cpu3BdsMbcData03;                                   // 0x13C : BDS_REG_13c / BDS MBC DATA 0 CPU 3
    uint32_t bdsMbcData1Cpu3;                                               // 0x140 : BDS_REG_140 / BDS MBC DATA 1 CPU 3
    BdsMbsSttCpu0_t bdsMbsSttCpu3;                                          // 0x144 : BDS_REG_144 / BDS MBS STT CPU 3
    uint32_t bdsMbsData0Cpu3;                                               // 0x148 : BDS_REG_148 / BDS MBS DATA 0 CPU 3
    uint32_t bdsMbsData1Cpu3;                                               // 0x14C : BDS_REG_14c / BDS MBS DATA 1 CPU 3
    uint8_t rsvd150[176];                                                   // 0x150 : rsvd_150 / rsvd_150
    BdsCamCpuAccess0_t bdsCamCpuAccess0;                                    // 0x200 : BDS_REG_200 / BDS CAM CPU ACCESS 0
    BdsCamCpuAccess1_t bdsCamCpuAccess1;                                    // 0x204 : BDS_REG_204 / BDS CAM CPU ACCESS 1
    BdsCamCpuAccess2_t bdsCamCpuAccess2;                                    // 0x208 : BDS_REG_208 / BDS CAM CPU ACCESS 2
    uint8_t rsvd20c[244];                                                   // 0x20C : rsvd_20c / rsvd_20c
    BdsBufMemCtrl_t bdsBufMemCtrl[8];                                       // 0x300 : BDS_REG_300 / BDS_BUF_MEM_CTRL_0
    uint8_t rsvd320[64732];                                                 // 0x320 : rsvd_320 / rsvd_320
    EcuDecRrd2bcLut_t ecuDecRrd2bcLut;                                      // 0xFFFC : BDS_REG_FFFC / ECU_DEC_RRD_2BC_LUT
} Bds_t;

COMPILE_ASSERT(offsetof(Bds_t,bdsCamGroupsSlotNumbers)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForSharedSlots)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg0)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg1)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputOutputData310BdsMemCpuAccData310)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputOutputData6332BdsMemCpuAccData6332)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputOutputData9564BdsMemCpuAccData9564)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputOutputData12796BdsMemCpuAccData12796)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputOutputData136128)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessAddress)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessControl)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortStatus)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsTopCtrl)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu0BdsMbcData00)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu0)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu0)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu0)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu1BdsMbcData01)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu1)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu1)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu1)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu2BdsMbcData02)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu2)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu2)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu2)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu3BdsMbcData03)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu3)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu3)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu3)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess0)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess1)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess2)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemCtrl)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,ecuDecRrd2bcLut)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Bds_t rBds; ///< 0x17200000
extern volatile Bds_t rBdsFpp; ///< 0xF7200000
