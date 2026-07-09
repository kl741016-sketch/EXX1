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
//! @brief fct Registers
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

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t FCT_FLASH_INT_STAT          :1;      ///<BIT [1] fct_flash_int_stat
        uint32_t RSVD_2_16                   :15;     ///<BIT [16:2] rsvd_2_16
        uint32_t FCT_FLASH_INT_EN            :1;      ///<BIT [17] fct_flash_int_en
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NandFlashControllerIntrEnableAndStatus_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TB_SELECT               :3;      ///<BIT [2:0] fct_tb_select
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} FctTopTestBusCfg_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_DSM_TRK_INT             :12;     ///<BIT [11:0] fct_dsm_trk_int
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NandFlashControllerDsmIntrForSocCpu_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_TST_SEL                 :4;      ///<BIT [3:0] pin_tst_sel
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NandPhyVdacPinTestSelect_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RRD_TYPE                    :2;      ///<BIT [1:0] rrd_type
        uint32_t RRD_EID_GEN                 :1;      ///<BIT [2] rrd_eid_gen
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} FctTopReadRetryDecodeConfig_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TRP_CFG_MSEL            :8;      ///<BIT [7:0] fct_trp_cfg_msel
        uint32_t FCT_TRP_CFG_DSEL            :8;      ///<BIT [15:8] fct_trp_cfg_dsel
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] rsvd_16_23
        uint32_t FCT_TRP_CFG_CSEL            :4;      ///<BIT [27:24] fct_trp_cfg_csel
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] rsvd_28_29
        uint32_t FCT_TRP_CFG_VIC             :2;      ///<BIT [31:30] fct_trp_cfg_vic
    } b;
} FctTracePortCfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TRP_NFID_CFG_EN         :1;      ///<BIT [0] fct_trp_nfid_cfg_en
        uint32_t FCT_TRP_DSM_CFG_EN          :1;      ///<BIT [1] fct_trp_dsm_cfg_en
        uint32_t FCT_TRP_ECU_CFG_EN          :1;      ///<BIT [2] fct_trp_ecu_cfg_en
        uint32_t FCT_TRP_BDS_CFG_EN          :1;      ///<BIT [3] fct_trp_bds_cfg_en
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} FctTracePortControl_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_EN                      :1;      ///<BIT [0] fct_en
        uint32_t FCT_INTF_INTR               :1;      ///<BIT [1] fct_intf_intr
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] rsvd_2_15
        uint32_t FCT_RST                     :1;      ///<BIT [16] fct_rst
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} FctTopControl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AHB_SERR_EN                 :1;      ///<BIT [0] ahb_serr_en
        uint32_t FCT_INTF_INTR_MSK           :1;      ///<BIT [1] fct_intf_intr_msk
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t AXI_SERR_EN                 :1;      ///<BIT [4] axi_serr_en
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t IAM_RST_ST                  :1;      ///<BIT [16] iam_rst_st
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} FctTopInterfaceCfg_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_RAID_SWAP_CNT_RESET     :1;      ///<BIT [0] fct_raid_swap_cnt_reset
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} FctRaidSwapCntRst_t;

typedef struct
{
    NandFlashControllerIntrEnableAndStatus_t nandFlashControllerIntrEnableAndStatus;// 0x0 : NAND Flash Controller Interrupt Enable and Status
    FctTopTestBusCfg_t fctTopTestBusCfg;                                    // 0x4 : FCT_TOP_TEST_BUS_CFG
    uint32_t fctTopRevisionIdFctRevisionId;                                 // 0x8 : FCT_TOP_REVISION_ID
    uint8_t rsvdC[16];                                                      // 0xC : rsvd_c / rsvd_c
    NandFlashControllerDsmIntrForSocCpu_t nandFlashControllerDsmIntrForSocCpu;// 0x1C : NAND Flash Controller DSM Interrupt for SoC CPU
    NandPhyVdacPinTestSelect_t nandPhyVdacPinTestSelect;                    // 0x20 : NAND PHY VDAC PIN TEST SELECT
    FctTopReadRetryDecodeConfig_t fctTopReadRetryDecodeConfig;              // 0x24 : FCT TOP READ RE-TRY DECODE CONFIG
    FctTracePortCfg_t fctTracePortCfg;                                      // 0x28 : FCT TRACE PORT CONFIGURATION
    FctTracePortControl_t fctTracePortControl;                              // 0x2C : FCT Trace Port Control
    FctTopControl_t fctTopControl;                                          // 0x30 : FCT TOP CONTROL
    FctTopInterfaceCfg_t fctTopInterfaceCfg;                                // 0x34 : FCT TOP INTERFACE CONFIGURATION
    uint32_t fctRaidSwapCnt;                                                // 0x38 : FCT_RAID_SWAP_CNT
    FctRaidSwapCntRst_t fctRaidSwapCntRst;                                  // 0x3C : FCT_RAID_SWAP_CNT_RST
    uint8_t rsvd40[65468];                                                  // 0x40 : rsvd_40 / rsvd_40
    uint32_t fctEndRsvdRsvd;                                                // 0xFFFC : FCT_END_REG_RSVD
} Fct_t;

COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerIntrEnableAndStatus)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopTestBusCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopRevisionIdFctRevisionId)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerDsmIntrForSocCpu)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandPhyVdacPinTestSelect)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopReadRetryDecodeConfig)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortCfg)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortControl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopControl)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopInterfaceCfg)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctRaidSwapCnt)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctRaidSwapCntRst)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctEndRsvdRsvd)==0xFFFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerIntrEnableAndStatus)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopTestBusCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopRevisionIdFctRevisionId)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,rsvdC)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerDsmIntrForSocCpu)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandPhyVdacPinTestSelect)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopReadRetryDecodeConfig)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortCfg)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortControl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopControl)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopInterfaceCfg)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctRaidSwapCnt)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctRaidSwapCntRst)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,rsvd40)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctEndRsvdRsvd)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Fct_t rFct; ///< 0x17000000
extern volatile Fct_t rFctFpp; ///< 0xF7000000
