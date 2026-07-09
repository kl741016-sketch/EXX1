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
//fct Registers structure definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t FCT_FLASH_INT_STAT          :1;      ///<BIT [1] FCT_FLASH_INT_STAT
        uint32_t RSVD_2_16                   :15;     ///<BIT [16:2] rsvd_2_16
        uint32_t FCT_FLASH_INT_EN            :1;      ///<BIT [17] FCT_FLASH_INT_EN
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NandFlashControllerIntrEnableAndStatus_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TB_SELECT               :3;      ///<BIT [2:0] FCT_TB_SELECT
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} FctTopTestBusCfg_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_DSM_TRK_INT             :12;     ///<BIT [11:0] FCT_DSM_TRK_INT
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NandFlashControllerDsmIntrForSocCpu_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIN_TST_SEL                 :4;      ///<BIT [3:0] PIN_TST_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NandPhyVdacPinTestSelect_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RRD_TYPE                    :2;      ///<BIT [1:0] RRD_TYPE
        uint32_t RRD_EID_GEN                 :1;      ///<BIT [2] RRD_EID_GEN
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} FctTopReadReTryDecodeConfig_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TRP_CFG_MSEL            :8;      ///<BIT [7:0] FCT_TRP_CFG_MSEL
        uint32_t FCT_TRP_CFG_DSEL            :8;      ///<BIT [15:8] FCT_TRP_CFG_DSEL
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] rsvd_16_23
        uint32_t FCT_TRP_CFG_CSEL            :4;      ///<BIT [27:24] FCT_TRP_CFG_CSEL
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] rsvd_28_29
        uint32_t FCT_TRP_CFG_VIC             :2;      ///<BIT [31:30] FCT_TRP_CFG_VIC
    } b;
} FctTracePortCfg_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_TRP_NFID_CFG_EN         :1;      ///<BIT [0] FCT_TRP_NFID_CFG_EN
        uint32_t FCT_TRP_DSM_CFG_EN          :1;      ///<BIT [1] FCT_TRP_DSM_CFG_EN
        uint32_t FCT_TRP_ECU_CFG_EN          :1;      ///<BIT [2] FCT_TRP_ECU_CFG_EN
        uint32_t FCT_TRP_BDS_CFG_EN          :1;      ///<BIT [3] FCT_TRP_BDS_CFG_EN
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} FctTracePortControl_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FCT_EN                      :1;      ///<BIT [0] FCT_EN
        uint32_t FCT_INTF_INTR               :1;      ///<BIT [1] FCT_INTF_INTR
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] rsvd_2_15
        uint32_t FCT_RST                     :1;      ///<BIT [16] FCT_RST
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} FctTopControl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AHB_SERR_EN                 :1;      ///<BIT [0] AHB_SERR_EN
        uint32_t FCT_INTF_INTR_MSK           :1;      ///<BIT [1] FCT_INTF_INTR_MSK
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t AXI_SERR_EN                 :1;      ///<BIT [4] AXI_SERR_EN
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] rsvd_5_15
        uint32_t IAM_RST_ST                  :1;      ///<BIT [16] IAM_RST_ST
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} FctTopInterfaceCfg_t;

typedef struct
{
    NandFlashControllerIntrEnableAndStatus_t nandFlashControllerIntrEnableAndStatus;// 0x0 : FCT_TOP_INT_CTRL / NAND Flash Controller Interrupt Enable and Status
    FctTopTestBusCfg_t fctTopTestBusCfg;                                    // 0x4 : FCT_TOP_TEST_BUS_CFG / FCT_TOP_TEST_BUS_CFG
    uint32_t fctTopRevisionIdFctRevisionId;                                 // 0x8 : FCT_TOP_REVISION_ID / FCT_TOP_REVISION_ID
    uint8_t rsvdC[16];                                                      // 0xC : rsvd_c / rsvd_c
    NandFlashControllerDsmIntrForSocCpu_t nandFlashControllerDsmIntrForSocCpu;// 0x1C : FCT_TOP_TRK_INT / NAND Flash Controller DSM Interrupt for SoC CPU
    NandPhyVdacPinTestSelect_t nandPhyVdacPinTestSelect;                    // 0x20 : FCT_NDPHY_VDAC_CTRL / NAND PHY VDAC PIN TEST SELECT
    FctTopReadReTryDecodeConfig_t fctTopReadReTryDecodeConfig;              // 0x24 : FCT_RRD_CFG / FCT TOP READ RE_TRY DECODE CONFIG
    FctTracePortCfg_t fctTracePortCfg;                                      // 0x28 : FCT_028_REG / FCT TRACE PORT CONFIGURATION
    FctTracePortControl_t fctTracePortControl;                              // 0x2C : FCT_02C_CFG / FCT Trace Port Control
    FctTopControl_t fctTopControl;                                          // 0x30 : FCT_TOP_CTRL / FCT TOP CONTROL
    FctTopInterfaceCfg_t fctTopInterfaceCfg;                                // 0x34 : FCT_INTF_CFG / FCT TOP INTERFACE CONFIGURATION
} Fct_t;

COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerIntrEnableAndStatus)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopTestBusCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopRevisionIdFctRevisionId)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandFlashControllerDsmIntrForSocCpu)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,nandPhyVdacPinTestSelect)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopReadReTryDecodeConfig)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortCfg)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTracePortControl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopControl)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Fct_t,fctTopInterfaceCfg)==0x34,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Fct_t rFct; ///< 0x17000000
extern volatile Fct_t rFctFpp; ///< 0xF7000000
