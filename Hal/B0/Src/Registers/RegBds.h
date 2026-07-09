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
//! @brief bds_reg Registers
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
        uint32_t BDS_MBS_STT_CPU_0           :1;      ///<BIT [0] bds_mbs_stt_cpu_0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsMbsSttCpu0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_0 :4;      ///<BIT [3:0] bds_buf_num_read_slot_chd_0
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_1 :4;      ///<BIT [11:8] bds_buf_num_read_slot_chd_1
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_2 :4;      ///<BIT [19:16] bds_buf_num_read_slot_chd_2
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t BDS_BUF_NUM_READ_SLOT_CHD_3 :4;      ///<BIT [27:24] bds_buf_num_read_slot_chd_3
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsSlotNumberForReadChannelDedicatedSlots03_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_CW_ID               :4;      ///<BIT [3:0] bds_axi_cw_id
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_AXI_CW_LEN              :8;      ///<BIT [15:8] bds_axi_cw_len
        uint32_t BDS_AXI_CW_LOCK             :2;      ///<BIT [17:16] bds_axi_cw_lock
        uint32_t BDS_AXI_WR_CACHEABLE        :1;      ///<BIT [18] bds_axi_wr_cacheable
        uint32_t BDS_AXI_WR_BUFFERABLE       :1;      ///<BIT [19] bds_axi_wr_bufferable
        uint32_t BDS_AXI_CW_PROT             :3;      ///<BIT [22:20] bds_axi_cw_prot
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t BDS_AXI_CW_MAXRSP           :5;      ///<BIT [28:24] bds_axi_cw_maxrsp
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} BdsAxiCfg1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_0 :4;      ///<BIT [3:0] bds_buf_num_prog_slot_chd_0
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_1 :4;      ///<BIT [11:8] bds_buf_num_prog_slot_chd_1
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_2 :4;      ///<BIT [19:16] bds_buf_num_prog_slot_chd_2
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t BDS_BUF_NUM_PROG_SLOT_CHD_3 :4;      ///<BIT [27:24] bds_buf_num_prog_slot_chd_3
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsSlotNumberForProgramChannelDedicatedSlots03_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MBC_DATA_1_CPU_0        :24;     ///<BIT [23:0] bds_mbc_data_1_cpu_0
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} BdsMbcData1Cpu0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_ABT_WR_REQ          :1;      ///<BIT [0] bds_axi_abt_wr_req
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsAxiAbortControl0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_SLOT_SIZE           :13;     ///<BIT [12:0] bds_buf_slot_size
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t BDS_BUF_NUM_SLOT_GRP        :6;      ///<BIT [21:16] bds_buf_num_slot_grp
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} BdsCamGroupsSlotNumbers_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_NUM_READ_SLOT_SHR   :6;      ///<BIT [5:0] bds_buf_num_read_slot_shr
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t BDS_BUF_NUM_PROG_SLOT_SHR   :6;      ///<BIT [13:8] bds_buf_num_prog_slot_shr
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} BdsSlotNumberForSharedSlots_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_ERR_INJ             :8;      ///<BIT [7:0] bds_mem_err_inj
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} BdsBufMemErrCfg0_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_1BE_EN              :1;      ///<BIT [0] bds_mem_1be_en
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsBufMemErrCfg1_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_DATA_136_128 :9;      ///<BIT [8:0] bds_mem_cpu_acc_data_136_128
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} BdsCpuAccessInputoutputData136128_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_ADDR        :11;     ///<BIT [10:0] bds_mem_cpu_acc_addr
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} BdsCpuAccessAddress_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_MEM_CPU_ACC_EN          :1;      ///<BIT [0] bds_mem_cpu_acc_en
        uint32_t BDS_MEM_CPU_WR1_RD0         :1;      ///<BIT [1] bds_mem_cpu_wr1_rd0
        uint32_t BDS_MEM_CPU_ACC_ADDR_AUTO_INC :1;      ///<BIT [2] bds_mem_cpu_acc_addr_auto_inc
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t BDS_MEM_CPU_ACC_ID          :3;      ///<BIT [6:4] bds_mem_cpu_acc_id
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t BDS_MEM_CPU_ACC_DATA_SEL    :2;      ///<BIT [9:8] bds_mem_cpu_acc_data_sel
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] rsvd_10_31
    } b;
} BdsCpuAccessControl_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_AXI_WR_XFER_DONE        :1;      ///<BIT [0] bds_axi_wr_xfer_done
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsAxiAbortStatus_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST                         :1;      ///<BIT [0] rst
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} BdsTopCtrl_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_EN          :1;      ///<BIT [0] bds_cam_cpu_acc_en
        uint32_t BDS_CAM_CPU_ACC_ID          :4;      ///<BIT [4:1] bds_cam_cpu_acc_id
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} BdsCamCpuAccess0_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_ADDR        :5;      ///<BIT [4:0] bds_cam_cpu_acc_addr
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} BdsCamCpuAccess1_t;

/// @brief 0x208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_CAM_CPU_ACC_DATA        :27;     ///<BIT [26:0] bds_cam_cpu_acc_data
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} BdsCamCpuAccess2_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BDS_BUF_MEM_WRTC_EN         :1;      ///<BIT [0] bds_buf_mem_wrtc_en
        uint32_t BDS_BUF_MEM_WTC             :2;      ///<BIT [2:1] bds_buf_mem_wtc
        uint32_t BDS_BUF_MEM_RTC             :2;      ///<BIT [4:3] bds_buf_mem_rtc
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t BDS_BUF_MEM_SD              :4;      ///<BIT [19:16] bds_buf_mem_sd
        uint32_t BDS_BUF_MEM_SLP             :4;      ///<BIT [23:20] bds_buf_mem_slp
        uint32_t BDS_BUF_MEM_DSLP            :4;      ///<BIT [27:24] bds_buf_mem_dslp
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} BdsBufMemCtrl_t;

/// @brief 0xFFFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SD_HD_MAPPING_FOR_000       :2;      ///<BIT [1:0] sd_hd_mapping_for_000
        uint32_t SD_HD_MAPPING_FOR_001       :2;      ///<BIT [3:2] sd_hd_mapping_for_001
        uint32_t SD_HD_MAPPING_FOR_010       :2;      ///<BIT [5:4] sd_hd_mapping_for_010
        uint32_t SD_HD_MAPPING_FOR_011       :2;      ///<BIT [7:6] sd_hd_mapping_for_011
        uint32_t SD_HD_MAPPING_FOR_100       :2;      ///<BIT [9:8] sd_hd_mapping_for_100
        uint32_t SD_HD_MAPPING_FOR_101       :2;      ///<BIT [11:10] sd_hd_mapping_for_101
        uint32_t SD_HD_MAPPING_FOR_110       :2;      ///<BIT [13:12] sd_hd_mapping_for_110
        uint32_t SD_HD_MAPPING_FOR_111       :2;      ///<BIT [15:14] sd_hd_mapping_for_111
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} EcuDecRrd2bcLut_t;

typedef struct
{
    BdsCamGroupsSlotNumbers_t bdsCamGroupsSlotNumbers;                      // 0x0 : Backend Data Storage CAM groups slot numbers
    BdsSlotNumberForSharedSlots_t bdsSlotNumberForSharedSlots;              // 0x4 : Backend Data Storage slot number for shared slots
    BdsSlotNumberForProgramChannelDedicatedSlots03_t bdsSlotNumberForProgramChannelDedicatedSlots03[4];// 0x8 : Backend Data Storage slot number for program channel dedicated slots 0_3
    BdsSlotNumberForReadChannelDedicatedSlots03_t bdsSlotNumberForReadChannelDedicatedSlots03[4];// 0x18 : Backend Data Storage slot number for read channel dedicated slots 0_3
    BdsBufMemErrCfg0_t bdsBufMemErrCfg0;                                    // 0x28 : BDS_BUF_MEM_ERR_CFG_0
    BdsBufMemErrCfg1_t bdsBufMemErrCfg1;                                    // 0x2C : BDS_BUF_MEM_ERR_CFG_1
    uint32_t bdsCpuAccessInputoutputData310BdsMemCpuAccData310;             // 0x30 : Backend Data Storage CPU access input/output data 31_0
    uint32_t bdsCpuAccessInputoutputData6332BdsMemCpuAccData6332;           // 0x34 : Backend Data Storage CPU access input/output data_63_32
    uint32_t bdsCpuAccessInputoutputData9564BdsMemCpuAccData9564;           // 0x38 : Backend Data Storage CPU access input/output data_95_64
    uint32_t bdsCpuAccessInputoutputData12796BdsMemCpuAccData12796;         // 0x3C : Backend Data Storage CPU access input/output data_127_96
    BdsCpuAccessInputoutputData136128_t bdsCpuAccessInputoutputData136128;  // 0x40 : Backend Data Storage CPU access input/output data_136_128
    BdsCpuAccessAddress_t bdsCpuAccessAddress;                              // 0x44 : Backend Data Storage CPU access address
    BdsCpuAccessControl_t bdsCpuAccessControl;                              // 0x48 : Backend Data Storage CPU access control
    BdsAxiCfg1_t bdsAxiCfg1[2];                                             // 0x4C : BDS AXI Configuration 1
    uint8_t rsvd54[12];                                                     // 0x54 : rsvd_54 / rsvd_54
    BdsAxiAbortControl0_t bdsAxiAbortControl0[2];                           // 0x60 : BDS AXI Abort Control 0
    BdsAxiAbortStatus_t bdsAxiAbortStatus;                                  // 0x68 : BDS AXI Abort Status
    BdsAxiAbortControl0_t bdsAxiAbortControl;                               // 0x6C : BDS AXI Abort Control
    uint8_t rsvd70[16];                                                     // 0x70 : rsvd_70 / rsvd_70
    BdsTopCtrl_t bdsTopCtrl;                                                // 0x80 : BDS_TOP_CTRL
    uint8_t rsvd84[124];                                                    // 0x84 : rsvd_84 / rsvd_84
    uint32_t bdsMbcData0Cpu0BdsMbcData00;                                   // 0x100 : BDS MBC DATA 0 CPU 0
    BdsMbcData1Cpu0_t bdsMbcData1Cpu0;                                      // 0x104 : BDS MBC DATA 1 CPU 0
    BdsMbsSttCpu0_t bdsMbsSttCpu0;                                          // 0x108 : BDS MBS STT CPU 0
    uint32_t bdsMbsData0Cpu0;                                               // 0x10C : BDS MBS DATA 0 CPU 0
    uint32_t bdsMbsData1Cpu0;                                               // 0x110 : BDS MBS DATA 1 CPU 0
    uint32_t bdsMbcData0Cpu1BdsMbcData01;                                   // 0x114 : BDS MBC DATA 0 CPU 1
    BdsMbcData1Cpu0_t bdsMbcData1Cpu1;                                      // 0x118 : BDS MBC DATA 1 CPU 1
    BdsMbsSttCpu0_t bdsMbsSttCpu1;                                          // 0x11C : BDS MBS STT CPU 1
    uint32_t bdsMbsData0Cpu1;                                               // 0x120 : BDS MBS DATA 0 CPU 1
    uint32_t bdsMbsData1Cpu1;                                               // 0x124 : BDS MBS DATA 1 CPU 1
    uint32_t bdsMbcData0Cpu2BdsMbcData02;                                   // 0x128 : BDS MBC DATA 0 CPU 2
    BdsMbcData1Cpu0_t bdsMbcData1Cpu2;                                      // 0x12C : BDS MBC DATA 1 CPU 2
    BdsMbsSttCpu0_t bdsMbsSttCpu2;                                          // 0x130 : BDS MBS STT CPU 2
    uint32_t bdsMbsData0Cpu2;                                               // 0x134 : BDS MBS DATA 0 CPU 2
    uint32_t bdsMbsData1Cpu2;                                               // 0x138 : BDS MBS DATA 1 CPU 2
    uint32_t bdsMbcData0Cpu3BdsMbcData03;                                   // 0x13C : BDS MBC DATA 0 CPU 3
    BdsMbcData1Cpu0_t bdsMbcData1Cpu3;                                      // 0x140 : BDS MBC DATA 1 CPU 3
    BdsMbsSttCpu0_t bdsMbsSttCpu3;                                          // 0x144 : BDS MBS STT CPU 3
    uint32_t bdsMbsData0Cpu3;                                               // 0x148 : BDS MBS DATA 0 CPU 3
    uint32_t bdsMbsData1Cpu3;                                               // 0x14C : BDS MBS DATA 1 CPU 3
    uint8_t rsvd150[176];                                                   // 0x150 : rsvd_150 / rsvd_150
    BdsCamCpuAccess0_t bdsCamCpuAccess0;                                    // 0x200 : BDS CAM CPU ACCESS 0
    BdsCamCpuAccess1_t bdsCamCpuAccess1;                                    // 0x204 : BDS CAM CPU ACCESS 1
    BdsCamCpuAccess2_t bdsCamCpuAccess2;                                    // 0x208 : BDS CAM CPU ACCESS 2
    uint8_t rsvd20c[244];                                                   // 0x20C : rsvd_20c / rsvd_20c
    BdsBufMemCtrl_t bdsBufMemCtrl[8];                                       // 0x300 : BDS_BUF_MEM_CTRL_0
    uint8_t rsvd320[64732];                                                 // 0x320 : rsvd_320 / rsvd_320
    EcuDecRrd2bcLut_t ecuDecRrd2bcLut;                                      // 0xFFFC : ECU_DEC_RRD_2BC_LUT
} Bds_t;

COMPILE_ASSERT(offsetof(Bds_t,bdsCamGroupsSlotNumbers)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForSharedSlots)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForProgramChannelDedicatedSlots03)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForReadChannelDedicatedSlots03)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg0)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg1)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData310BdsMemCpuAccData310)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData6332BdsMemCpuAccData6332)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData9564BdsMemCpuAccData9564)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData12796BdsMemCpuAccData12796)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData136128)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessAddress)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessControl)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiCfg1)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortControl0)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortStatus)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortControl)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsTopCtrl)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu0BdsMbcData00)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu0)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu0)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu0)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu0)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu1BdsMbcData01)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu1)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu1)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu1)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu1)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu2BdsMbcData02)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu2)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu2)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu2)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu2)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu3BdsMbcData03)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu3)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu3)==0x144,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu3)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu3)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess0)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess1)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess2)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemCtrl)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,ecuDecRrd2bcLut)==0xFFFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamGroupsSlotNumbers)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForSharedSlots)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForProgramChannelDedicatedSlots03)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsSlotNumberForReadChannelDedicatedSlots03)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg0)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemErrCfg1)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData310BdsMemCpuAccData310)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData6332BdsMemCpuAccData6332)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData9564BdsMemCpuAccData9564)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData12796BdsMemCpuAccData12796)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessInputoutputData136128)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessAddress)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCpuAccessControl)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiCfg1)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd54)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortControl0)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortStatus)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsAxiAbortControl)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd70)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsTopCtrl)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd84)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu0BdsMbcData00)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu0)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu0)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu0)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu0)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu1BdsMbcData01)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu1)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu1)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu1)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu1)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu2BdsMbcData02)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu2)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu2)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu2)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu2)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData0Cpu3BdsMbcData03)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbcData1Cpu3)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsSttCpu3)==0x144,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData0Cpu3)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsMbsData1Cpu3)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd150)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess0)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess1)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsCamCpuAccess2)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd20c)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,bdsBufMemCtrl)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,rsvd320)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Bds_t,ecuDecRrd2bcLut)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Bds_t rBds; ///< 0x17200000
extern volatile Bds_t rBdsFpp; ///< 0xF7200000
