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
//NFID Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_PWT0          :20;     ///<BIT [19:0] NFID_USEQ_PHS_PWT0
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} NfidPhaseWaitTime0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_CE_MAP_TBL0_0      :8;      ///<BIT [7:0] NFID_TSM_CE_MAP_TBL0_0
        uint32_t NFID_TSM_CE_MAP_TBL0_1      :8;      ///<BIT [15:8] NFID_TSM_CE_MAP_TBL0_1
        uint32_t NFID_TSM_CE_MAP_TBL0_2      :8;      ///<BIT [23:16] NFID_TSM_CE_MAP_TBL0_2
        uint32_t NFID_TSM_CE_MAP_TBL0_3      :8;      ///<BIT [31:24] NFID_TSM_CE_MAP_TBL0_3
    } b;
} NfidCeMapTbl003_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CMD_FMM0           :1;      ///<BIT [0] NFID_LJP_CMD_FMM0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidRegisterTriggeredManualPhaseModeLjp0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DLL_DELAY_TEST_LUN0    :10;     ///<BIT [9:0] NFID_DLL_DELAY_TEST_LUN0
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t NFID_DLL_DELAY_TEST_LUN1    :10;     ///<BIT [25:16] NFID_DLL_DELAY_TEST_LUN1
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} DllBypassDelayForLun01_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_GEN_DATA0     :8;      ///<BIT [7:0] NFID_USEQ_TSK_GEN_DATA0
        uint32_t NFID_USEQ_TSK_GEN_DATA1     :8;      ///<BIT [15:8] NFID_USEQ_TSK_GEN_DATA1
        uint32_t NFID_USEQ_TSK_GEN_DATA2     :8;      ///<BIT [23:16] NFID_USEQ_TSK_GEN_DATA2
        uint32_t NFID_USEQ_TSK_GEN_DATA3     :8;      ///<BIT [31:24] NFID_USEQ_TSK_GEN_DATA3
    } b;
} NfidGenericDataSelection0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_IPRD_0      :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_IPRD_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_IPRA_0      :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_IPRA_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidIprEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_PRES_0      :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_PRES_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_PSUS_0      :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_PSUS_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidPsEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_CE_MAP_TBL0_16     :8;      ///<BIT [7:0] NFID_TSM_CE_MAP_TBL0_16
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} NfidCeMapTbl016_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_ERES_0      :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_ERES_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_ESUS_0      :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_ESUS_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidEsEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_RAIV1         :16;     ///<BIT [15:0] NFID_USEQ_TSK_RAIV1
        uint32_t NFID_USEQ_TSK_RAIV2         :16;     ///<BIT [31:16] NFID_USEQ_TSK_RAIV2
    } b;
} NfidUseqTskRai1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_CRD_0       :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_CRD_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_CRA_0       :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_CRA_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidCrEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t NFID_TRP_CFG_D2SEL_LJM0     :2;      ///<BIT [9:8] NFID_TRP_CFG_D2SEL_LJM0
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t NFID_TRP_CFG_D3SEL_LJM0     :2;      ///<BIT [13:12] NFID_TRP_CFG_D3SEL_LJM0
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t NFID_TRP_CFG_D2SEL_LJM1     :2;      ///<BIT [25:24] NFID_TRP_CFG_D2SEL_LJM1
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] rsvd_26_27
        uint32_t NFID_TRP_CFG_D3SEL_LJM1     :2;      ///<BIT [29:28] NFID_TRP_CFG_D3SEL_LJM1
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NfidTracePortDwsSelForLjm0And1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_EBRD_0      :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_EBRD_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_EBRA_0      :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_EBRA_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidEbrEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_CADDR_0       :16;     ///<BIT [15:0] NFID_USEQ_TSK_CADDR_0
        uint32_t NFID_USEQ_TSK_CADDR_1       :16;     ///<BIT [31:16] NFID_USEQ_TSK_CADDR_1
    } b;
} NfidUseqTskCaddr01_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_DRES_0      :13;     ///<BIT [12:0] NFID_ECE_OP_PTR_DRES_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_DSUS_0      :13;     ///<BIT [28:16] NFID_ECE_OP_PTR_DSUS_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidDisEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_MPC_STT_FULL_0     :1;      ///<BIT [0] NFID_LJP_MPC_STT_FULL_0
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t NFID_LJP_MPS_STT_EMPTY_0    :1;      ///<BIT [8] NFID_LJP_MPS_STT_EMPTY_0
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t NFID_LJP_MPS_INTR_0         :1;      ///<BIT [16] NFID_LJP_MPS_INTR_0
        uint32_t NFID_LJP_MPS_INTR_MSK_0     :1;      ///<BIT [17] NFID_LJP_MPS_INTR_MSK_0
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NfidManualPhaseControlForLjp0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_STATIC_CLK_GATING_EN   :1;      ///<BIT [0] NFID_STATIC_CLK_GATING_EN
        uint32_t NFID_DYNAMIC_CLK_GATING_EN  :1;      ///<BIT [1] NFID_DYNAMIC_CLK_GATING_EN
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] rsvd_2_7
        uint32_t NFID_TOP_CTRL_RST           :1;      ///<BIT [8] NFID_TOP_CTRL_RST
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] rsvd_9_16
        uint32_t NFID_BCT_MEM_WTSEL          :2;      ///<BIT [18:17] NFID_BCT_MEM_WTSEL
        uint32_t NFID_BCT_MEM_RTSEL          :2;      ///<BIT [20:19] NFID_BCT_MEM_RTSEL
        uint32_t NFID_OP_MEM_WTSEL           :2;      ///<BIT [22:21] NFID_OP_MEM_WTSEL
        uint32_t NFID_OP_MEM_RTSEL           :2;      ///<BIT [24:23] NFID_OP_MEM_RTSEL
        uint32_t NFID_JOB_MEM_WTSEL          :2;      ///<BIT [26:25] NFID_JOB_MEM_WTSEL
        uint32_t NFID_JOB_MEM_RTSEL          :2;      ///<BIT [28:27] NFID_JOB_MEM_RTSEL
        uint32_t NFID_SRAM_DSLP              :1;      ///<BIT [29] NFID_SRAM_DSLP
        uint32_t NFID_SRAM_SLP               :1;      ///<BIT [30] NFID_SRAM_SLP
        uint32_t NFID_SRAM_SD                :1;      ///<BIT [31] NFID_SRAM_SD
    } b;
} NfidMemoryTimingAndClkGatingCtrl_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JBM_NUM_ETRY           :3;      ///<BIT [2:0] NFID_JBM_NUM_ETRY
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_JBM_ETRY_SIZE          :5;      ///<BIT [8:4] NFID_JBM_ETRY_SIZE
        uint32_t RSVD_9_30                   :22;     ///<BIT [30:9] rsvd_9_30
        uint32_t RSVD_31                     :1;      ///<BIT [31] nfid_jm_for_status_dis
    } b;
} NfidJobMemoryEntry_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] rsvd_0
        uint32_t NFID_LJP_CFG_ABM_SAO        :1;      ///<BIT [1] NFID_LJP_CFG_ABM_SAO
        uint32_t NFID_LJP_CFG_ABM_PAO        :1;      ///<BIT [2] NFID_LJP_CFG_ABM_PAO
        uint32_t RSVD_3                      :1;      ///<BIT [3] nfid_ljp_cfg_arq_pjp
        uint32_t RSVD_4                      :1;      ///<BIT [4] nfid_ljp_cfg_arq_ejp
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} NfidAbortCfg_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJS_RWJ_AWT_PG         :3;      ///<BIT [2:0] NFID_LJS_RWJ_AWT_PG
        uint32_t NFID_LJS_RWJ_AWT_RD         :3;      ///<BIT [5:3] NFID_LJS_RWJ_AWT_RD
        uint32_t NFID_LJS_HLJ_AWT_LOW        :3;      ///<BIT [8:6] NFID_LJS_HLJ_AWT_LOW
        uint32_t NFID_LJS_HLJ_AWT_HI         :3;      ///<BIT [11:9] NFID_LJS_HLJ_AWT_HI
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NfidLjsArbitrationWeights_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJS_CFG                :1;      ///<BIT [0] NFID_LJS_CFG
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidLjsCfg_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t NFID_ASE_OP_PTR_VLS         :13;     ///<BIT [28:16] NFID_ASE_OP_PTR_VLS
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidAseVolumeSelectPointer_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ASE_OP_CFG_VLS_EN      :1;      ///<BIT [0] NFID_ASE_OP_CFG_VLS_EN
        uint32_t NFID_ASE_OP_CFG_VLS_TYPE    :1;      ///<BIT [1] NFID_ASE_OP_CFG_VLS_TYPE
        uint32_t NFID_ASE_OP_CFG_LRS         :1;      ///<BIT [2] NFID_ASE_OP_CFG_LRS
        uint32_t RSVD_3                      :1;      ///<BIT [3] nfid_ase_op_cfg_vls_drs_dis
        uint32_t NFID_ASE_OP_PTR_LRS         :13;     ///<BIT [16:4] NFID_ASE_OP_PTR_LRS
        uint32_t NFID_VOL_LUN_TBL_RST        :1;      ///<BIT [17] NFID_VOL_LUN_TBL_RST
        uint32_t NFID_ASE_OP_PTR_DRS         :13;     ///<BIT [30:18] NFID_ASE_OP_PTR_DRS
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} NfidAseConfigAndRstPointerSetting_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_RSP_TML             :13;     ///<BIT [12:0] NFID_ND_RSP_TML
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} NfidStatusTimeout_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_CLK_UNIT          :11;     ///<BIT [10:0] NFID_USEQ_CLK_UNIT
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t RSVD_16_17                  :2;      ///<BIT [17:16] nfid_useq_ljp_timer_unit
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NfidClkUnit_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_PCR_RWT            :4;      ///<BIT [3:0] NFID_LJP_PCR_RWT
        uint32_t NFID_LJP_PCR_RTML           :8;      ///<BIT [11:4] NFID_LJP_PCR_RTML
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NfidLjpPcr_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_PWT_ADJ_R_UNIT :2;      ///<BIT [1:0] NFID_USEQ_PHS_PWT_ADJ_R_UNIT
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t NFID_USEQ_PHS_PWT_ADJ_NR_UNIT :1;      ///<BIT [4] NFID_USEQ_PHS_PWT_ADJ_NR_UNIT
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} NfidUseqPhsPwtAdjUnit_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_CPW_CFG_DAM   :1;      ///<BIT [0] NFID_USEQ_PHS_CPW_CFG_DAM
        uint32_t NFID_USEQ_PHS_CPW_CFG_DRP   :4;      ///<BIT [4:1] NFID_USEQ_PHS_CPW_CFG_DRP
        uint32_t NFID_USEQ_PHS_CPW_MIN_POT   :4;      ///<BIT [8:5] NFID_USEQ_PHS_CPW_MIN_POT
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} NfidCpwSetting_t;

/// @brief 0x148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CFG_ERH_LAE        :2;      ///<BIT [1:0] NFID_LJP_CFG_ERH_LAE
        uint32_t NFID_LJP_CFG_ERH_MME        :1;      ///<BIT [2] NFID_LJP_CFG_ERH_MME
        uint32_t NFID_LJP_CFG_ERH_PAE        :1;      ///<BIT [3] NFID_LJP_CFG_ERH_PAE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NfidLjpErrorHandling_t;

/// @brief 0x1F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_BCT_TGL_SDRD_EDGE_SEL :1;      ///<BIT [0] NFID_USEQ_BCT_TGL_SDRD_EDGE_SEL
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t NFID_USEQ_BCT_LGCY_SDRD_EDGE_SEL :1;      ///<BIT [16] NFID_USEQ_BCT_LGCY_SDRD_EDGE_SEL
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} NfidSdrEdgeSel_t;

/// @brief 0x1FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_NUM_DEV             :4;      ///<BIT [3:0] NFID_ND_NUM_DEV
        uint32_t NFID_ND_NUM_VOL             :4;      ///<BIT [7:4] NFID_ND_NUM_VOL
        uint32_t NFID_ND_NUM_LUN             :4;      ///<BIT [11:8] NFID_ND_NUM_LUN
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NfidDeviceSettings_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CFG_TCS            :1;      ///<BIT [0] NFID_LJP_CFG_TCS
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidDeviceChainCfg_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DTM_ALLOCATE_INTVAL    :8;      ///<BIT [7:0] NFID_DTM_ALLOCATE_INTVAL
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t NFID_LJS_INQUIRY_INTVAL     :8;      ///<BIT [23:16] NFID_LJS_INQUIRY_INTVAL
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} NfidBdsRequestInterval_t;

/// @brief 0x2C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_BLM_LEN       :12;     ///<BIT [11:0] NFID_USEQ_PHS_BLM_LEN
        uint32_t NFID_USEQ_PHS_BLM_CFG       :1;      ///<BIT [12] NFID_USEQ_PHS_BLM_CFG
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} NfidBurstLimitCfg_t;

/// @brief 0x2CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_MNS_ESUS        :8;      ///<BIT [7:0] NFID_ECE_OP_MNS_ESUS
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] rsvd_8_11
        uint32_t NFID_ECE_OP_TML_CFG_ESUS    :1;      ///<BIT [12] NFID_ECE_OP_TML_CFG_ESUS
        uint32_t NFID_ECE_OP_CFG_ESUS_CR     :1;      ///<BIT [13] NFID_ECE_OP_CFG_ESUS_CR
        uint32_t NFID_ECE_OP_CFG_ESUS_PS     :1;      ///<BIT [14] NFID_ECE_OP_CFG_ESUS_PS
        uint32_t NFID_ECE_OP_CFG_ESUS_IPR    :1;      ///<BIT [15] NFID_ECE_OP_CFG_ESUS_IPR
        uint32_t NFID_ECE_OP_MNS_PSUS        :6;      ///<BIT [21:16] NFID_ECE_OP_MNS_PSUS
        uint32_t RSVD_22_27                  :6;      ///<BIT [27:22] rsvd_22_27
        uint32_t NFID_ECE_OP_TML_CFG_PSUS    :1;      ///<BIT [28] NFID_ECE_OP_TML_CFG_PSUS
        uint32_t NFID_ECE_OP_CFG_PSUS_CR     :1;      ///<BIT [29] NFID_ECE_OP_CFG_PSUS_CR
        uint32_t NFID_ECE_OP_CFG_PSUS_IPR    :1;      ///<BIT [30] NFID_ECE_OP_CFG_PSUS_IPR
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} NfidSuspendExceptionalStateCfg_t;

/// @brief 0x2D0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PWT_ADJ_ESUS    :16;     ///<BIT [15:0] NFID_ECE_OP_PWT_ADJ_ESUS
        uint32_t NFID_ECE_OP_PWT_ADJ_PSUS    :12;     ///<BIT [27:16] NFID_ECE_OP_PWT_ADJ_PSUS
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} NfidSuspendExceptionalStatePwtAdjustment_t;

/// @brief 0x2D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_MWT_ESUS        :15;     ///<BIT [14:0] NFID_ECE_OP_MWT_ESUS
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t NFID_ECE_OP_MWT_PSUS        :14;     ///<BIT [29:16] NFID_ECE_OP_MWT_PSUS
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NfidSuspendExceptionalStateMinWaitTime_t;

/// @brief 0x2D8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_ESUS        :24;     ///<BIT [23:0] NFID_ECE_OP_TML_ESUS
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} NfidEraseSuspendExceptionalStateAccumulationTime_t;

/// @brief 0x2DC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_PSUS        :24;     ///<BIT [23:0] NFID_ECE_OP_TML_PSUS
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} NfidProgramSuspendExceptionalStateAccumulationTime_t;

/// @brief 0x2E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_DSD_ESUS        :16;     ///<BIT [15:0] NFID_ECE_OP_DSD_ESUS
        uint32_t NFID_ECE_OP_DSD_PSUS        :16;     ///<BIT [31:16] NFID_ECE_OP_DSD_PSUS
    } b;
} NfidSuspendExceptionalStateDesiredDurationTime_t;

/// @brief 0x2E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_CRD         :16;     ///<BIT [15:0] NFID_ECE_OP_TML_CRD
        uint32_t NFID_ECE_OP_CFG_CR_LIE      :1;      ///<BIT [16] NFID_ECE_OP_CFG_CR_LIE
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} NfidCrExceptionalStateCfg_t;

/// @brief 0x2E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_IPR         :16;     ///<BIT [15:0] NFID_ECE_OP_TML_IPR
        uint32_t NFID_ECE_OP_NUM_IPR         :3;      ///<BIT [18:16] NFID_ECE_OP_NUM_IPR
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t NFID_ECE_OP_CFG_IPR_AEOP_EN :1;      ///<BIT [20] NFID_ECE_OP_CFG_IPR_AEOP_EN
        uint32_t NFID_ECE_OP_CFG_IPR_DEOP_EN :1;      ///<BIT [21] NFID_ECE_OP_CFG_IPR_DEOP_EN
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} NfidIprExceptionalStateCfg_t;

/// @brief 0x2EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_DSUS        :16;     ///<BIT [15:0] NFID_ECE_OP_TML_DSUS
        uint32_t NFID_ECE_OP_CFG_DSUS_IPR    :1;      ///<BIT [16] NFID_ECE_OP_CFG_DSUS_IPR
        uint32_t NFID_ECE_OP_CFG_DSUS_CR     :1;      ///<BIT [17] NFID_ECE_OP_CFG_DSUS_CR
        uint32_t NFID_ECE_OP_CFG_DSUS_ITC_EN :1;      ///<BIT [18] NFID_ECE_OP_CFG_DSUS_ITC_EN
        uint32_t NFID_ECE_OP_CFG_DSUS_LIE    :1;      ///<BIT [19] NFID_ECE_OP_CFG_DSUS_LIE
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} NfidDsusExceptionalStateCfg_t;

/// @brief 0x2F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_RAIL          :5;      ///<BIT [4:0] NFID_USEQ_TSK_RAIL
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t NFID_USEQ_TSK_RAIR          :5;      ///<BIT [12:8] NFID_USEQ_TSK_RAIR
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_USEQ_TSK_RAIV0         :16;     ///<BIT [31:16] NFID_USEQ_TSK_RAIV0
    } b;
} NfidUseqTskRai0_t;

/// @brief 0x400
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_SYNC_EN             :1;      ///<BIT [0] NFID_NP_SYNC_EN
        uint32_t NFID_NP_SYNC_RST            :1;      ///<BIT [1] NFID_NP_SYNC_RST
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t NFID_NP_WRLD_RST_CFG        :1;      ///<BIT [4] NFID_NP_WRLD_RST_CFG
        uint32_t NFID_ZD                     :1;      ///<BIT [5] NFID_ZD
        uint32_t NFID_NP_ZD_EN               :1;      ///<BIT [6] NFID_NP_ZD_EN
        uint32_t NFID_NP_VREF_INT_EN         :1;      ///<BIT [7] NFID_NP_VREF_INT_EN
        uint32_t NFID_NP_ASYNC_MODE_EN       :1;      ///<BIT [8] NFID_NP_ASYNC_MODE_EN
        uint32_t RSVD_9_14                   :6;      ///<BIT [14:9] rsvd_9_14
        uint32_t NFID_NP_DSERMODE            :1;      ///<BIT [15] NFID_NP_DSERMODE
        uint32_t NFID_NP_PWRDWN              :1;      ///<BIT [16] NFID_NP_PWRDWN
        uint32_t RSVD_17_23                  :7;      ///<BIT [23:17] rsvd_17_23
        uint32_t RSVD_24                     :1;      ///<BIT [24] nfid_hw_phy_dis
        uint32_t RSVD_25_27                  :3;      ///<BIT [27:25] nfid_hw_phy_rdrst_wt
        uint32_t RSVD_28                     :1;      ///<BIT [28] nfid_hw_phy_odt_dis
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NdphyInitializationCtrlAndSetting_t;

/// @brief 0x404
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_WRST_SEL            :2;      ///<BIT [1:0] NFID_NP_WRST_SEL
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NdphyWrstSelForAllChannels_t;

/// @brief 0x408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ASYNC_DLY_CTRL         :8;      ///<BIT [7:0] NFID_ASYNC_DLY_CTRL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} FlashInterfaceDataLatchTimingControl_t;

/// @brief 0x40C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DLL_BYPASS_EN          :1;      ///<BIT [0] NFID_DLL_BYPASS_EN
        uint32_t NFID_DLL_RST                :1;      ///<BIT [1] NFID_DLL_RST
        uint32_t NFID_DLL_UPDATE_EN          :1;      ///<BIT [2] NFID_DLL_UPDATE_EN
        uint32_t NFID_DLL_TEST_EN            :1;      ///<BIT [3] NFID_DLL_TEST_EN
        uint32_t NFID_DLL_AUTO_UPDATE_EN     :1;      ///<BIT [4] NFID_DLL_AUTO_UPDATE_EN
        uint32_t NFID_DLL_GAIN2X             :2;      ///<BIT [6:5] NFID_DLL_GAIN2X
        uint32_t NFID_DLL_FAST_LOCK          :1;      ///<BIT [7] NFID_DLL_FAST_LOCK
        uint32_t NFID_DLL_PHSEL1             :6;      ///<BIT [13:8] NFID_DLL_PHSEL1
        uint32_t NFID_DLL_PHSEL0             :6;      ///<BIT [19:14] NFID_DLL_PHSEL0
        uint32_t NFID_DLL_LOCK               :1;      ///<BIT [20] NFID_DLL_LOCK
        uint32_t NFID_DLL_DELAY_OUT          :10;     ///<BIT [30:21] NFID_DLL_DELAY_OUT
        uint32_t NFID_DLL_CLK_TEST           :1;      ///<BIT [31] NFID_DLL_CLK_TEST
    } b;
} DllControlRegister_t;

/// @brief 0x430
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ0_DLY_SEL            :4;      ///<BIT [3:0] NFID_DQ0_DLY_SEL
        uint32_t NFID_DQ1_DLY_SEL            :4;      ///<BIT [7:4] NFID_DQ1_DLY_SEL
        uint32_t NFID_DQ2_DLY_SEL            :4;      ///<BIT [11:8] NFID_DQ2_DLY_SEL
        uint32_t NFID_DQ3_DLY_SEL            :4;      ///<BIT [15:12] NFID_DQ3_DLY_SEL
        uint32_t NFID_DQ4_DLY_SEL            :4;      ///<BIT [19:16] NFID_DQ4_DLY_SEL
        uint32_t NFID_DQ5_DLY_SEL            :4;      ///<BIT [23:20] NFID_DQ5_DLY_SEL
        uint32_t NFID_DQ6_DLY_SEL            :4;      ///<BIT [27:24] NFID_DQ6_DLY_SEL
        uint32_t NFID_DQ7_DLY_SEL            :4;      ///<BIT [31:28] NFID_DQ7_DLY_SEL
    } b;
} DqDlySelBit7To0_t;

/// @brief 0x434
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_DLY_SEL             :4;      ///<BIT [3:0] NFID_QS_DLY_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DqsOutputPathDelaySelect_t;

/// @brief 0x438
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ0_RD_DLY_SEL         :4;      ///<BIT [3:0] NFID_DQ0_RD_DLY_SEL
        uint32_t NFID_DQ1_RD_DLY_SEL         :4;      ///<BIT [7:4] NFID_DQ1_RD_DLY_SEL
        uint32_t NFID_DQ2_RD_DLY_SEL         :4;      ///<BIT [11:8] NFID_DQ2_RD_DLY_SEL
        uint32_t NFID_DQ3_RD_DLY_SEL         :4;      ///<BIT [15:12] NFID_DQ3_RD_DLY_SEL
        uint32_t NFID_DQ4_RD_DLY_SEL         :4;      ///<BIT [19:16] NFID_DQ4_RD_DLY_SEL
        uint32_t NFID_DQ5_RD_DLY_SEL         :4;      ///<BIT [23:20] NFID_DQ5_RD_DLY_SEL
        uint32_t NFID_DQ6_RD_DLY_SEL         :4;      ///<BIT [27:24] NFID_DQ6_RD_DLY_SEL
        uint32_t NFID_DQ7_RD_DLY_SEL         :4;      ///<BIT [31:28] NFID_DQ7_RD_DLY_SEL
    } b;
} DqRdDlySelBit7To0_t;

/// @brief 0x43C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_RD_DLY_SEL          :4;      ///<BIT [3:0] NFID_QS_RD_DLY_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NfidQsRdDlySel_t;

/// @brief 0x440
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ_DC_TUNE             :3;      ///<BIT [2:0] NFID_DQ_DC_TUNE
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_QSN_DC_TUNE            :3;      ///<BIT [6:4] NFID_QSN_DC_TUNE
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_QSP_DC_TUNE            :3;      ///<BIT [10:8] NFID_QSP_DC_TUNE
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_DQ_DEEMPHASIS_EN       :1;      ///<BIT [12] NFID_DQ_DEEMPHASIS_EN
        uint32_t NFID_QS_DEEMPHASIS_EN       :1;      ///<BIT [13] NFID_QS_DEEMPHASIS_EN
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} DqQsDcTuneDeemphasisEn_t;

/// @brief 0x444
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_VREF_SEL            :2;      ///<BIT [1:0] NFID_QS_VREF_SEL
        uint32_t NFID_D_DRV_SEL              :4;      ///<BIT [5:2] NFID_D_DRV_SEL
        uint32_t NFID_D_DRV_SEL_DEEMPHASIS   :2;      ///<BIT [7:6] NFID_D_DRV_SEL_DEEMPHASIS
        uint32_t NFID_QS_T_PU                :1;      ///<BIT [8] NFID_QS_T_PU
        uint32_t NFID_QS_T_PD                :1;      ///<BIT [9] NFID_QS_T_PD
        uint32_t NFID_QS_C_PU                :1;      ///<BIT [10] NFID_QS_C_PU
        uint32_t NFID_QS_C_PD                :1;      ///<BIT [11] NFID_QS_C_PD
        uint32_t NFID_DQ_PU                  :8;      ///<BIT [19:12] NFID_DQ_PU
        uint32_t NFID_DQ_PD                  :8;      ///<BIT [27:20] NFID_DQ_PD
        uint32_t NFID_DQ_VREF_SEL            :2;      ///<BIT [29:28] NFID_DQ_VREF_SEL
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DqQsPuPdDrvSelDrvSelDeemphasisVrefSel_t;

/// @brief 0x448
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_D_ODT_SEL              :3;      ///<BIT [2:0] NFID_D_ODT_SEL
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] rsvd_3_15
        uint32_t NFID_ODT_DLY_CTRL           :4;      ///<BIT [19:16] NFID_ODT_DLY_CTRL
        uint32_t NFID_DIS_PUPD_ODT1          :1;      ///<BIT [20] NFID_DIS_PUPD_ODT1
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DataSubPhyOdtSetting_t;

/// @brief 0x44C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_D_RCVEP                :3;      ///<BIT [2:0] NFID_D_RCVEP
        uint32_t NFID_D_RCVEN                :3;      ///<BIT [5:3] NFID_D_RCVEN
        uint32_t NFID_DQ_RECEN               :1;      ///<BIT [6] NFID_DQ_RECEN
        uint32_t NFID_QS_T_RECEN             :1;      ///<BIT [7] NFID_QS_T_RECEN
        uint32_t NFID_QS_C_RECEN             :1;      ///<BIT [8] NFID_QS_C_RECEN
        uint32_t NFID_D_MODE                 :1;      ///<BIT [9] NFID_D_MODE
        uint32_t NFID_D_RESERVE              :6;      ///<BIT [15:10] NFID_D_RESERVE
        uint32_t NFID_DQ_RCVTYPE             :1;      ///<BIT [16] NFID_DQ_RCVTYPE
        uint32_t NFID_QS_RCVTYPE             :1;      ///<BIT [17] NFID_QS_RCVTYPE
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} DataSubPhyReceiveSetting_t;

/// @brief 0x454
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_AD0_DLY_SEL            :4;      ///<BIT [3:0] NFID_AD0_DLY_SEL
        uint32_t NFID_AD_DLY_SEL             :4;      ///<BIT [7:4] NFID_AD_DLY_SEL
        uint32_t NFID_AD0_RD_DLY_SEL         :4;      ///<BIT [11:8] NFID_AD0_RD_DLY_SEL
        uint32_t NFID_AD_RD_DLY_SEL          :4;      ///<BIT [15:12] NFID_AD_RD_DLY_SEL
        uint32_t NFID_C_DC_TUNE              :3;      ///<BIT [18:16] NFID_C_DC_TUNE
        uint32_t NFID_C_DEEMPHASIS_EN        :1;      ///<BIT [19] NFID_C_DEEMPHASIS_EN
        uint32_t NFID_C_DRV_SEL              :4;      ///<BIT [23:20] NFID_C_DRV_SEL
        uint32_t NFID_C_DRV_SEL_DEEMPHASIS   :2;      ///<BIT [25:24] NFID_C_DRV_SEL_DEEMPHASIS
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} CmdSubphyControlSetting_t;

/// @brief 0x458
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_PD                   :6;      ///<BIT [5:0] NFID_C_PD
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t NFID_C_PU                   :6;      ///<BIT [13:8] NFID_C_PU
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t NFID_C_VREF_SEL             :2;      ///<BIT [25:24] NFID_C_VREF_SEL
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} CmdSubphyPuPdVRefSel_t;

/// @brief 0x45C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_RCVEN                :3;      ///<BIT [2:0] NFID_C_RCVEN
        uint32_t NFID_C_RCVEP                :3;      ///<BIT [5:3] NFID_C_RCVEP
        uint32_t NFID_C_RECEN                :1;      ///<BIT [6] NFID_C_RECEN
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_C_RESERVE              :6;      ///<BIT [13:8] NFID_C_RESERVE
        uint32_t NFID_C_MODE                 :1;      ///<BIT [14] NFID_C_MODE
        uint32_t NFID_C_DDRMODE              :1;      ///<BIT [15] NFID_C_DDRMODE
        uint32_t NFID_C_RCVTYPE              :1;      ///<BIT [16] NFID_C_RCVTYPE
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} CmdSubphyReceiveSetting_t;

/// @brief 0x464
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_ODT_SEL              :3;      ///<BIT [2:0] NFID_C_ODT_SEL
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} CmdSubPhyOdtSetting_t;

/// @brief 0x468
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_RCK_SEL              :4;      ///<BIT [3:0] NFID_C_RCK_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} CkReadFifoReadPointerSelect_t;

/// @brief 0x46C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_RE_DLY_SEL             :4;      ///<BIT [3:0] NFID_RE_DLY_SEL
        uint32_t NFID_RE_RD_DLY_SEL          :4;      ///<BIT [7:4] NFID_RE_RD_DLY_SEL
        uint32_t NFID_RE_T_DC_TUNE           :3;      ///<BIT [10:8] NFID_RE_T_DC_TUNE
        uint32_t NFID_RE_C_DC_TUNE           :3;      ///<BIT [13:11] NFID_RE_C_DC_TUNE
        uint32_t NFID_RE_DEEMPHASIS_EN       :1;      ///<BIT [14] NFID_RE_DEEMPHASIS_EN
        uint32_t NFID_RE_DRV_SEL             :4;      ///<BIT [18:15] NFID_RE_DRV_SEL
        uint32_t NFID_RE_DRV_SEL_DEEMPHASIS  :2;      ///<BIT [20:19] NFID_RE_DRV_SEL_DEEMPHASIS
        uint32_t NFID_RE_T_PU                :1;      ///<BIT [21] NFID_RE_T_PU
        uint32_t NFID_RE_T_PD                :1;      ///<BIT [22] NFID_RE_T_PD
        uint32_t NFID_RE_C_PU                :1;      ///<BIT [23] NFID_RE_C_PU
        uint32_t NFID_RE_C_PD                :1;      ///<BIT [24] NFID_RE_C_PD
        uint32_t NFID_RE_ODT_SEL             :3;      ///<BIT [27:25] NFID_RE_ODT_SEL
        uint32_t NFID_RE_VREF_SEL            :2;      ///<BIT [29:28] NFID_RE_VREF_SEL
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} ReSubphyControlAndSetting_t;

/// @brief 0x470
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_RE_T_RECEN             :1;      ///<BIT [0] NFID_RE_T_RECEN
        uint32_t NFID_RE_C_RECEN             :1;      ///<BIT [1] NFID_RE_C_RECEN
        uint32_t NFID_RE_RCVEN               :3;      ///<BIT [4:2] NFID_RE_RCVEN
        uint32_t NFID_RE_RCVEP               :3;      ///<BIT [7:5] NFID_RE_RCVEP
        uint32_t NFID_RE_MODE                :1;      ///<BIT [8] NFID_RE_MODE
        uint32_t NFID_RE_UBAL                :1;      ///<BIT [9] NFID_RE_UBAL
        uint32_t NFID_RE_RESERVE             :8;      ///<BIT [17:10] NFID_RE_RESERVE
        uint32_t NFID_RE_DDRMODE             :1;      ///<BIT [18] NFID_RE_DDRMODE
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t NFID_RE_RCVTYPE             :1;      ///<BIT [20] NFID_RE_RCVTYPE
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} ReSubphyReceiveSetting_t;

/// @brief 0x478
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_RCVTYPE             :1;      ///<BIT [0] NFID_WE_RCVTYPE
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t NFID_WE_VREF_SEL            :2;      ///<BIT [5:4] NFID_WE_VREF_SEL
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} WeReceiveSettings_t;

/// @brief 0x47C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_DRV_SEL             :4;      ///<BIT [3:0] NFID_WE_DRV_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NdphyWeDrvSel_t;

/// @brief 0x480
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_P_PU                :1;      ///<BIT [0] NFID_WE_P_PU
        uint32_t NFID_WE_P_PD                :1;      ///<BIT [1] NFID_WE_P_PD
        uint32_t NFID_WE_N_PU                :1;      ///<BIT [2] NFID_WE_N_PU
        uint32_t NFID_WE_N_PD                :1;      ///<BIT [3] NFID_WE_N_PD
        uint32_t NFID_WE_DLY_SEL             :4;      ///<BIT [7:4] NFID_WE_DLY_SEL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} NdphyWePuPdDlySel_t;

/// @brief 0x484
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NO_RE_C                :1;      ///<BIT [0] NFID_NO_RE_C
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t NFID_NO_DQS_C               :1;      ///<BIT [16] NFID_NO_DQS_C
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} DqsCAndReCPinDisable_t;

/// @brief 0x488
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_ZPR                 :5;      ///<BIT [4:0] NFID_NP_ZPR
        uint32_t NFID_NP_ZNR                 :5;      ///<BIT [9:5] NFID_NP_ZNR
        uint32_t NFID_NP_ZPN_ODT             :4;      ///<BIT [13:10] NFID_NP_ZPN_ODT
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} NdphyZprZnrZpnOdt_t;

/// @brief 0x48C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_CAL_ZP                 :5;      ///<BIT [4:0] NFID_CAL_ZP
        uint32_t NFID_CAL_ZN                 :5;      ///<BIT [9:5] NFID_CAL_ZN
        uint32_t NFID_CAL_ZPN_ODT            :4;      ///<BIT [13:10] NFID_CAL_ZPN_ODT
        uint32_t NFID_CAL_EN                 :1;      ///<BIT [14] NFID_CAL_EN
        uint32_t NFID_CAL_N_PB               :1;      ///<BIT [15] NFID_CAL_N_PB
        uint32_t NFID_CAL_ODT                :1;      ///<BIT [16] NFID_CAL_ODT
        uint32_t NFID_REXT120_SEL            :1;      ///<BIT [17] NFID_REXT120_SEL
        uint32_t NFID_REXT150_SEL            :1;      ///<BIT [18] NFID_REXT150_SEL
        uint32_t NFID_VDDO12_EN_CORE         :1;      ///<BIT [19] NFID_VDDO12_EN_CORE
        uint32_t NFID_CAL_INC                :1;      ///<BIT [20] NFID_CAL_INC
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} NdphyCalSubphySetting_t;

/// @brief 0x490
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_VDAC_POWERUP        :1;      ///<BIT [0] NFID_NP_VDAC_POWERUP
        uint32_t NFID_NP_VDAC_TSPT_SEL       :2;      ///<BIT [2:1] NFID_NP_VDAC_TSPT_SEL
        uint32_t NFID_NP_VDAC_VREF_CTRL      :7;      ///<BIT [9:3] NFID_NP_VDAC_VREF_CTRL
        uint32_t NFID_NP_VDAC_REFBUFF_BYP    :1;      ///<BIT [10] NFID_NP_VDAC_REFBUFF_BYP
        uint32_t NFID_NP_VDAC_REFBUFF_TRI    :1;      ///<BIT [11] NFID_NP_VDAC_REFBUFF_TRI
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NdphyVdacControl_t;

/// @brief 0x498
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_RPTR_DLY_CFG       :5;      ///<BIT [4:0] NFID_TSM_RPTR_DLY_CFG
        uint32_t RSVD_5                      :1;      ///<BIT [5] rsvd_5
        uint32_t NFID_TSM_SDR_RE_DLY_CFG     :3;      ///<BIT [8:6] NFID_TSM_SDR_RE_DLY_CFG
        uint32_t NFID_PHY_QS_GATE_DLY_CTRL   :7;      ///<BIT [15:9] NFID_PHY_QS_GATE_DLY_CTRL
        uint32_t NFID_TSM_QS_GATE_DLY_CFG    :7;      ///<BIT [22:16] NFID_TSM_QS_GATE_DLY_CFG
        uint32_t NFID_TSM_QS_GATE_EDGE_CFG   :2;      ///<BIT [24:23] NFID_TSM_QS_GATE_EDGE_CFG
        uint32_t NFID_TSM_QS_GATE_EN         :1;      ///<BIT [25] NFID_TSM_QS_GATE_EN
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} NfidTaskManagerCfg_t;

/// @brief 0x49C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_WRM_CYC_P          :3;      ///<BIT [2:0] NFID_TSM_WRM_CYC_P
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_TSM_WRM_CYC_R          :3;      ///<BIT [6:4] NFID_TSM_WRM_CYC_R
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] rsvd_7_31
    } b;
} WarmupCycleCfg_t;

/// @brief 0x4A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_MIO_CTRL_ME         :1;      ///<BIT [0] NFID_ND_MIO_CTRL_ME
        uint32_t RSVD_1                      :1;      ///<BIT [1] rsvd_1
        uint32_t NFID_ND_MIO_CTRL_CLE        :1;      ///<BIT [2] NFID_ND_MIO_CTRL_CLE
        uint32_t NFID_ND_MIO_CTRL_ALE        :1;      ///<BIT [3] NFID_ND_MIO_CTRL_ALE
        uint32_t NFID_ND_MIO_CTRL_WP         :1;      ///<BIT [4] NFID_ND_MIO_CTRL_WP
        uint32_t NFID_ND_MIO_CTRL_WE         :1;      ///<BIT [5] NFID_ND_MIO_CTRL_WE
        uint32_t RSVD_6                      :1;      ///<BIT [6] rsvd_6
        uint32_t NFID_ND_MIO_CTRL_RE         :2;      ///<BIT [8:7] NFID_ND_MIO_CTRL_RE
        uint32_t NFID_ND_MIO_CTRL_DQS        :2;      ///<BIT [10:9] NFID_ND_MIO_CTRL_DQS
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_ND_MIO_CTRL_DOE        :1;      ///<BIT [12] NFID_ND_MIO_CTRL_DOE
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ND_MIO_CTRL_CE         :8;      ///<BIT [23:16] NFID_ND_MIO_CTRL_CE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} ManualIoCtrlRegister_t;

/// @brief 0x4A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_MIO_DATA            :8;      ///<BIT [7:0] NFID_ND_MIO_DATA
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} ManualIoModeDataRegister_t;

/// @brief 0x4A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_MTC_WPTR           :3;      ///<BIT [2:0] NFID_TSM_MTC_WPTR
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_TSM_MTC_RPTR           :3;      ///<BIT [6:4] NFID_TSM_MTC_RPTR
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_TSM_MTS_WPTR           :3;      ///<BIT [10:8] NFID_TSM_MTS_WPTR
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_TSM_MTS_RPTR           :3;      ///<BIT [14:12] NFID_TSM_MTS_RPTR
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t NFID_TSM_MTC_ACNT           :2;      ///<BIT [17:16] NFID_TSM_MTC_ACNT
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] rsvd_18_19
        uint32_t NFID_TSM_MTC_VCNT           :2;      ///<BIT [21:20] NFID_TSM_MTC_VCNT
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t NFID_TSM_MTS_ACNT           :2;      ///<BIT [25:24] NFID_TSM_MTS_ACNT
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] rsvd_26_27
        uint32_t NFID_TSM_MTS_VCNT           :2;      ///<BIT [29:28] NFID_TSM_MTS_VCNT
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} ManualTaskFifoPointerAndAvailibilityCount_t;

/// @brief 0x4AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_MTS_INTR           :1;      ///<BIT [0] NFID_TSM_MTS_INTR
        uint32_t NFID_TSM_MTS_INTR_MSK       :1;      ///<BIT [1] NFID_TSM_MTS_INTR_MSK
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidTsmMtsIntr_t;

/// @brief 0x4F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BAE_OP_CFG             :1;      ///<BIT [0] NFID_BAE_OP_CFG
        uint32_t NFID_BASE_OP_IN_RESUME_PTR  :3;      ///<BIT [3:1] NFID_BASE_OP_IN_RESUME_PTR
        uint32_t RSVD_4                      :1;      ///<BIT [4] rsvd_4
        uint32_t NFID_BASE_OP_IN_PAUSE_PTR   :3;      ///<BIT [7:5] NFID_BASE_OP_IN_PAUSE_PTR
        uint32_t RSVD_8                      :1;      ///<BIT [8] rsvd_8
        uint32_t NFID_BASE_OP_OUT_RESUME_PTR :3;      ///<BIT [11:9] NFID_BASE_OP_OUT_RESUME_PTR
        uint32_t RSVD_12                     :1;      ///<BIT [12] rsvd_12
        uint32_t NFID_BAE_OP_OUT_PAUSE_PTR   :3;      ///<BIT [15:13] NFID_BAE_OP_OUT_PAUSE_PTR
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} BusAnomalyEventBctPointerAndCfg_t;

/// @brief 0x4FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TM_BAE_BUF_SIZE        :3;      ///<BIT [2:0] NFID_TM_BAE_BUF_SIZE
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t RSVD_8                      :1;      ///<BIT [8] nfid_bae_op_warmup_en
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} TaskManagerBusAnomalyBufferSize_t;

/// @brief 0x550
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BCT_MEM_CTRL_IERR      :1;      ///<BIT [0] NFID_BCT_MEM_CTRL_IERR
        uint32_t NFID_OP_MEM_CTRL_IERR       :1;      ///<BIT [1] NFID_OP_MEM_CTRL_IERR
        uint32_t NFID_JOB_MEM_CTRL_IERR      :1;      ///<BIT [2] NFID_JOB_MEM_CTRL_IERR
        uint32_t NFID_BCT_MEM_CTRL_LOCK      :1;      ///<BIT [3] NFID_BCT_MEM_CTRL_LOCK
        uint32_t NFID_OP_MEM_CTRL_LOCK       :1;      ///<BIT [4] NFID_OP_MEM_CTRL_LOCK
        uint32_t NFID_JOB_MEM_CTRL_LOCK      :1;      ///<BIT [5] NFID_JOB_MEM_CTRL_LOCK
        uint32_t NFID_BCT_MEM_CFG_1BE_EN     :1;      ///<BIT [6] NFID_BCT_MEM_CFG_1BE_EN
        uint32_t NFID_OP_MEM_CFG_1BE_EN      :1;      ///<BIT [7] NFID_OP_MEM_CFG_1BE_EN
        uint32_t NFID_JOB_MEM_CFG_1BE_EN     :1;      ///<BIT [8] NFID_JOB_MEM_CFG_1BE_EN
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} NfidMemoryCtrl_t;

/// @brief 0x554
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JOB_MEM_CTRL_FERR      :1;      ///<BIT [0] NFID_JOB_MEM_CTRL_FERR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidJobMemoryErrorInjection_t;

/// @brief 0x558
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_OP_MEM_CTRL_FERR       :1;      ///<BIT [0] NFID_OP_MEM_CTRL_FERR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidOperationMemoryErrorInjection_t;

/// @brief 0x55C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BCT_MEM_CTRL_FERR      :1;      ///<BIT [0] NFID_BCT_MEM_CTRL_FERR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidBctMemoryErrorInjection_t;

/// @brief 0x600
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_STT                 :1;      ///<BIT [0] NFID_PP_STT
        uint32_t NFID_PP_INTR_MSK            :1;      ///<BIT [1] NFID_PP_INTR_MSK
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidPhaseProcesserStatus_t;

/// @brief 0x604
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_CTRL_LOCK           :1;      ///<BIT [0] NFID_PP_CTRL_LOCK
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidPhaseProcesserLockingControl_t;

/// @brief 0x608
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_CC_MASK             :16;     ///<BIT [15:0] NFID_PP_CC_MASK
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} NfidPhaseProcesserChannelChainControl_t;

/// @brief 0x60C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_DC_MASK             :16;     ///<BIT [15:0] NFID_PP_DC_MASK
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} NfidPhaseProcesserDeviceChainControl_t;

/// @brief 0x610
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_NIC_MASK            :16;     ///<BIT [15:0] NFID_PP_NIC_MASK
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} NfidPhaseProcesserNonInterleaveChainControl_t;

/// @brief 0x614
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JDM_CTRL_FET_LOCK      :1;      ///<BIT [0] NFID_JDM_CTRL_FET_LOCK
        uint32_t NFID_JDM_CTRL_STT_LOCK      :1;      ///<BIT [1] NFID_JDM_CTRL_STT_LOCK
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidJobDescManagerLockControl_t;

/// @brief 0x618
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JBM_CMD                :1;      ///<BIT [0] NFID_JBM_CMD
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidJobDescManagerCommand_t;

/// @brief 0x680
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JBM_STT                :1;      ///<BIT [0] NFID_JBM_STT
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t NFID_JBM_ERSV_JOB_IDX       :7;      ///<BIT [14:8] NFID_JBM_ERSV_JOB_IDX
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} NfidJobMemoryReservationInformation_t;

/// @brief 0x6A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_CFG_EBR_ITC_EN  :1;      ///<BIT [0] NFID_ECE_OP_CFG_EBR_ITC_EN
        uint32_t NFID_ECE_OP_CFG_PBR_ITC_EN  :1;      ///<BIT [1] NFID_ECE_OP_CFG_PBR_ITC_EN
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidBackgroundReadExceptionalStateCfg_t;

/// @brief 0x760
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TRP_CFG_LJM_SEL        :3;      ///<BIT [2:0] NFID_TRP_CFG_LJM_SEL
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t NFID_TRP_CFG_D0SEL          :2;      ///<BIT [9:8] NFID_TRP_CFG_D0SEL
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t NFID_TRP_CFG_D1SEL          :2;      ///<BIT [13:12] NFID_TRP_CFG_D1SEL
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t NFID_TRP_CFG_D2SEL          :2;      ///<BIT [17:16] NFID_TRP_CFG_D2SEL
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] rsvd_18_19
        uint32_t NFID_TRP_CFG_D3SEL          :2;      ///<BIT [21:20] NFID_TRP_CFG_D3SEL
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} NfidTracePortCfg_t;

/// @brief 0x7C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LUN_ABORT_VLD_BMAP     :16;     ///<BIT [15:0] NFID_LUN_ABORT_VLD_BMAP
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} NfidLunAbortValidBitmap_t;

/// @brief 0x7C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t NFID_LUN_ABORT_TYPE_BMAP    :16;     ///<BIT [31:16] NFID_LUN_ABORT_TYPE_BMAP
    } b;
} NfidLunAbortTypeBitmap_t;

/// @brief 0x7C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LUN_ABORT_STRENGTH_BMAP :16;     ///<BIT [15:0] NFID_LUN_ABORT_STRENGTH_BMAP
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} NfidLunAbortStrengthBitmap_t;

/// @brief 0xE000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_MODULE_ID              :1;      ///<BIT [0] NFID_MODULE_ID
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidModuleId_t;

typedef struct
{
    NfidMemoryTimingAndClkGatingCtrl_t nfidMemoryTimingAndClkGatingCtrl;    // 0x0 : NFID_000_REG / NFID Memory Timing and Clk Gating Ctrl
    uint32_t nfidNdLbmBm031;                                                // 0x4 : NFID_004_REG / NFID_ND_LBM_BM_0_31
    uint32_t nfidNdLbmBm3263;                                               // 0x8 : NFID_008_REG / NFID_ND_LBM_BM_32_63
    NfidJobMemoryEntry_t nfidJobMemoryEntry;                                // 0xC : NFID_00C_REG / NFID job memory entry
    NfidAbortCfg_t nfidAbortCfg;                                            // 0x10 : NFID_010_REG / NFID Abort Configuration
    NfidLjsArbitrationWeights_t nfidLjsArbitrationWeights;                  // 0x14 : NFID_014_REG / NFID LJS Arbitration weights
    NfidLjsCfg_t nfidLjsCfg;                                                // 0x18 : NFID_018_REG / NFID LJS CFG
    NfidAseVolumeSelectPointer_t nfidAseVolumeSelectPointer;                // 0x1C : NFID_01C_REG / NFID ASE Volume Select Pointer
    NfidAseConfigAndRstPointerSetting_t nfidAseConfigAndRstPointerSetting;  // 0x20 : NFID_020_REG / NFID ASE Config and RST Pointer setting
    NfidStatusTimeout_t nfidStatusTimeout;                                  // 0x24 : NFID_024_REG / NFID Status Timeout
    NfidClkUnit_t nfidClkUnit;                                              // 0x28 : NFID_028_REG / NFID CLK Unit
    NfidLjpPcr_t nfidLjpPcr;                                                // 0x2C : NFID_02C_REG / NFID_LJP_PCR
    NfidUseqPhsPwtAdjUnit_t nfidUseqPhsPwtAdjUnit;                          // 0x30 : NFID_030_REG / NFID_USEQ_PHS_PWT_ADJ_UNIT
    NfidCpwSetting_t nfidCpwSetting;                                        // 0x34 : NFID_034_REG / NFID CPW Setting
    NfidPhaseWaitTime0_t nfidPhaseWaitTime0[64];                            // 0x38 : NFID_038_REG / NFID Phase Wait Time 0
    uint8_t rsvd138[16];                                                    // 0x138 : rsvd_138 / rsvd_138
    NfidLjpErrorHandling_t nfidLjpErrorHandling;                            // 0x148 : NFID_148_REG / NFID LJP Error Handling
    NfidRegisterTriggeredManualPhaseModeLjp0_t nfidRegisterTriggeredManualPhaseModeLjp0[16];// 0x14C : NFID_14C_REG / NFID Register Triggered Manual Phase Mode LJP0
    uint8_t rsvd18c[48];                                                    // 0x18C : rsvd_18c / rsvd_18c
    NfidGenericDataSelection0_t nfidGenericDataSelection0[8];               // 0x1BC : NFID_1BC_REG / NFID Generic Data Selection0
    uint8_t rsvd1dc[20];                                                    // 0x1DC : rsvd_1dc / rsvd_1dc
    NfidSdrEdgeSel_t nfidSdrEdgeSel;                                        // 0x1F0 : NFID_1F0_REG / NFID SDR Edge Sel
    uint32_t nfidManualTaskCommandNfidTsmMtcData;                           // 0x1F4 : NFID_1F4_REG / NFID Manual Task Command
    uint32_t nfidManualTaskStatusNfidTsmMtsData;                            // 0x1F8 : NFID_1F8_REG / NFID Manual Task Status
    NfidDeviceSettings_t nfidDeviceSettings;                                // 0x1FC : NFID_1FC_REG / NFID Device settings
    NfidDeviceChainCfg_t nfidDeviceChainCfg;                                // 0x200 : NFID_200_REG / NFID Device Chain CFG
    NfidBdsRequestInterval_t nfidBdsRequestInterval;                        // 0x204 : NFID_204_REG / NFID BDS Request Interval
    NfidCrEepTblEntry0_t nfidCrEepTblEntry0;                                // 0x208 : NFID_208_REG / NFID CR EEP TBL Entry 0
    NfidPsEepTblEntry0_t nfidPsEepTblEntry0;                                // 0x20C : NFID_20C_REG / NFID PS EEP TBL Entry 0
    NfidEsEepTblEntry0_t nfidEsEepTblEntry0;                                // 0x210 : NFID_210_REG / NFID ES EEP TBL Entry 0
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry0;                              // 0x214 : NFID_214_REG / NFID EBR EEP TBL Entry 0
    NfidDisEepTblEntry0_t nfidDisEepTblEntry0;                              // 0x218 : NFID_218_REG / NFID DIS EEP TBL Entry 0
    NfidIprEepTblEntry0_t nfidIprEepTblEntry0;                              // 0x21C : NFID_21C_REG / NFID IPR EEP TBL Entry 0
    NfidCrEepTblEntry0_t nfidCrEepTblEntry1;                                // 0x220 : NFID_220_REG / NFID CR EEP TBL Entry 1
    NfidPsEepTblEntry0_t nfidPsEepTblEntry1;                                // 0x224 : NFID_224_REG / NFID PS EEP TBL Entry 1
    NfidEsEepTblEntry0_t nfidEsEepTblEntry1;                                // 0x228 : NFID_228_REG / NFID ES EEP TBL Entry 1
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry1;                              // 0x22C : NFID_22C_REG / NFID EBR EEP TBL Entry 1
    NfidDisEepTblEntry0_t nfidDisEepTblEntry1;                              // 0x230 : NFID_230_REG / NFID DIS EEP TBL Entry 1
    NfidIprEepTblEntry0_t nfidIprEepTblEntry1;                              // 0x234 : NFID_234_REG / NFID IPR EEP TBL Entry 1
    NfidCrEepTblEntry0_t nfidCrEepTblEntry2;                                // 0x238 : NFID_238_REG / NFID CR EEP TBL Entry 2
    NfidPsEepTblEntry0_t nfidPsEepTblEntry2;                                // 0x23C : NFID_23C_REG / NFID PS EEP TBL Entry 2
    NfidEsEepTblEntry0_t nfidEsEepTblEntry2;                                // 0x240 : NFID_240_REG / NFID ES EEP TBL Entry 2
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry2;                              // 0x244 : NFID_244_REG / NFID EBR EEP TBL Entry 2
    NfidDisEepTblEntry0_t nfidDisEepTblEntry2;                              // 0x248 : NFID_248_REG / NFID DIS EEP TBL Entry 2
    NfidIprEepTblEntry0_t nfidIprEepTblEntry2;                              // 0x24C : NFID_24C_REG / NFID IPR EEP TBL Entry 2
    NfidCrEepTblEntry0_t nfidCrEepTblEntry3;                                // 0x250 : NFID_250_REG / NFID CR EEP TBL Entry 3
    NfidPsEepTblEntry0_t nfidPsEepTblEntry3;                                // 0x254 : NFID_254_REG / NFID PS EEP TBL Entry 3
    NfidEsEepTblEntry0_t nfidEsEepTblEntry3;                                // 0x258 : NFID_258_REG / NFID ES EEP TBL Entry 3
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry3;                              // 0x25C : NFID_25C_REG / NFID EBR EEP TBL Entry 3
    NfidDisEepTblEntry0_t nfidDisEepTblEntry3;                              // 0x260 : NFID_260_REG / NFID DIS EEP TBL Entry 3
    NfidIprEepTblEntry0_t nfidIprEepTblEntry3;                              // 0x264 : NFID_264_REG / NFID IPR EEP TBL Entry 3
    NfidCrEepTblEntry0_t nfidCrEepTblEntry4;                                // 0x268 : NFID_268_REG / NFID CR EEP TBL Entry 4
    NfidPsEepTblEntry0_t nfidPsEepTblEntry4;                                // 0x26C : NFID_26C_REG / NFID PS EEP TBL Entry 4
    NfidEsEepTblEntry0_t nfidEsEepTblEntry4;                                // 0x270 : NFID_270_REG / NFID ES EEP TBL Entry 4
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry4;                              // 0x274 : NFID_274_REG / NFID EBR EEP TBL Entry 4
    NfidDisEepTblEntry0_t nfidDisEepTblEntry4;                              // 0x278 : NFID_278_REG / NFID DIS EEP TBL Entry 4
    NfidIprEepTblEntry0_t nfidIprEepTblEntry4;                              // 0x27C : NFID_27C_REG / NFID IPR EEP TBL Entry 4
    NfidCrEepTblEntry0_t nfidCrEepTblEntry5;                                // 0x280 : NFID_280_REG / NFID CR EEP TBL Entry 5
    NfidPsEepTblEntry0_t nfidPsEepTblEntry5;                                // 0x284 : NFID_284_REG / NFID PS EEP TBL Entry 5
    NfidEsEepTblEntry0_t nfidEsEepTblEntry5;                                // 0x288 : NFID_288_REG / NFID ES EEP TBL Entry 5
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry5;                              // 0x28C : NFID_28C_REG / NFID EBR EEP TBL Entry 5
    NfidDisEepTblEntry0_t nfidDisEepTblEntry5;                              // 0x290 : NFID_290_REG / NFID DIS EEP TBL Entry 5
    NfidIprEepTblEntry0_t nfidIprEepTblEntry5;                              // 0x294 : NFID_294_REG / NFID IPR EEP TBL Entry 5
    NfidCrEepTblEntry0_t nfidCrEepTblEntry6;                                // 0x298 : NFID_298_REG / NFID CR EEP TBL Entry 6
    NfidPsEepTblEntry0_t nfidPsEepTblEntry6;                                // 0x29C : NFID_29C_REG / NFID PS EEP TBL Entry 6
    NfidEsEepTblEntry0_t nfidEsEepTblEntry6;                                // 0x2A0 : NFID_2A0_REG / NFID ES EEP TBL Entry 6
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry6;                              // 0x2A4 : NFID_2A4_REG / NFID EBR EEP TBL Entry 6
    NfidDisEepTblEntry0_t nfidDisEepTblEntry6;                              // 0x2A8 : NFID_2A8_REG / NFID DIS EEP TBL Entry 6
    NfidIprEepTblEntry0_t nfidIprEepTblEntry6;                              // 0x2AC : NFID_2AC_REG / NFID IPR EEP TBL Entry 6
    NfidCrEepTblEntry0_t nfidCrEepTblEntry7;                                // 0x2B0 : NFID_2B0_REG / NFID CR EEP TBL Entry 7
    NfidPsEepTblEntry0_t nfidPsEepTblEntry7;                                // 0x2B4 : NFID_2B4_REG / NFID PS EEP TBL Entry 7
    NfidEsEepTblEntry0_t nfidEsEepTblEntry7;                                // 0x2B8 : NFID_2B8_REG / NFID ES EEP TBL Entry 7
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry7;                              // 0x2BC : NFID_2BC_REG / NFID EBR EEP TBL Entry 7
    NfidDisEepTblEntry0_t nfidDisEepTblEntry7;                              // 0x2C0 : NFID_2C0_REG / NFID DIS EEP TBL Entry 7
    NfidIprEepTblEntry0_t nfidIprEepTblEntry7;                              // 0x2C4 : NFID_2C4_REG / NFID IPR EEP TBL Entry 7
    NfidBurstLimitCfg_t nfidBurstLimitCfg;                                  // 0x2C8 : NFID_2C8_REG / NFID Burst Limit CFG
    NfidSuspendExceptionalStateCfg_t nfidSuspendExceptionalStateCfg;        // 0x2CC : NFID_2CC_REG / NFID Suspend Exceptional State CFG
    NfidSuspendExceptionalStatePwtAdjustment_t nfidSuspendExceptionalStatePwtAdjustment;// 0x2D0 : NFID_2D0_REG / NFID Suspend Exceptional State PWT Adjustment
    NfidSuspendExceptionalStateMinWaitTime_t nfidSuspendExceptionalStateMinWaitTime;// 0x2D4 : NFID_2D4_REG / NFID Suspend Exceptional State Min Wait Time
    NfidEraseSuspendExceptionalStateAccumulationTime_t nfidEraseSuspendExceptionalStateAccumulationTime;// 0x2D8 : NFID_2D8_REG / NFID Erase Suspend Exceptional State Accumulation Time
    NfidProgramSuspendExceptionalStateAccumulationTime_t nfidProgramSuspendExceptionalStateAccumulationTime;// 0x2DC : NFID_2DC_REG / NFID Program Suspend Exceptional State Accumulation Time
    NfidSuspendExceptionalStateDesiredDurationTime_t nfidSuspendExceptionalStateDesiredDurationTime;// 0x2E0 : NFID_2E0_REG / NFID Suspend Exceptional State Desired duration Time
    NfidCrExceptionalStateCfg_t nfidCrExceptionalStateCfg;                  // 0x2E4 : NFID_2E4_REG / NFID CR Exceptional State CFG
    NfidIprExceptionalStateCfg_t nfidIprExceptionalStateCfg;                // 0x2E8 : NFID_2E8_REG / NFID IPR Exceptional State CFG
    NfidDsusExceptionalStateCfg_t nfidDsusExceptionalStateCfg;              // 0x2EC : NFID_2EC_REG / NFID DSUS Exceptional State CFG
    uint8_t rsvd2f0[8];                                                     // 0x2F0 : rsvd_2f0 / rsvd_2f0
    NfidUseqTskRai0_t nfidUseqTskRai0;                                      // 0x2F8 : NFID_2F8_REG / NFID_USEQ_TSK_RAI0
    NfidUseqTskRai1_t nfidUseqTskRai1[3];                                   // 0x2FC : NFID_2FC_REG / NFID_USEQ_TSK_RAI1
    NfidUseqTskCaddr01_t nfidUseqTskCaddr01[4];                             // 0x308 : NFID_308_REG / NFID_USEQ_TSK_CADDR_0_1
    uint32_t nfidManualPhaseDataLjp0NfidLjpMpcData0;                        // 0x318 : NFID_318_REG / NFID Manual Phase Data LJP 0
    uint32_t nfidManualPhaseStatusLjp0NfidLjpMpsData0;                      // 0x31C : NFID_31C_REG / NFID Manual Phase STATUS LJP 0
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp0;          // 0x320 : NFID_320_REG / NFID Manual Phase Control for LJP 0
    uint32_t nfidManualPhaseDataLjp1NfidLjpMpcData1;                        // 0x324 : NFID_324_REG / NFID Manual Phase Data LJP 1
    uint32_t nfidManualPhaseStatusLjp1NfidLjpMpsData1;                      // 0x328 : NFID_328_REG / NFID Manual Phase STATUS LJP 1
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp1;          // 0x32C : NFID_32C_REG / NFID Manual Phase Control for LJP 1
    uint32_t nfidManualPhaseDataLjp2NfidLjpMpcData2;                        // 0x330 : NFID_330_REG / NFID Manual Phase Data LJP 2
    uint32_t nfidManualPhaseStatusLjp2NfidLjpMpsData2;                      // 0x334 : NFID_334_REG / NFID Manual Phase STATUS LJP 2
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp2;          // 0x338 : NFID_338_REG / NFID Manual Phase Control for LJP 2
    uint32_t nfidManualPhaseDataLjp3NfidLjpMpcData3;                        // 0x33C : NFID_33C_REG / NFID Manual Phase Data LJP 3
    uint32_t nfidManualPhaseStatusLjp3NfidLjpMpsData3;                      // 0x340 : NFID_340_REG / NFID Manual Phase STATUS LJP 3
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp3;          // 0x344 : NFID_344_REG / NFID Manual Phase Control for LJP 3
    uint32_t nfidManualPhaseDataLjp4NfidLjpMpcData4;                        // 0x348 : NFID_348_REG / NFID Manual Phase Data LJP 4
    uint32_t nfidManualPhaseStatusLjp4NfidLjpMpsData4;                      // 0x34C : NFID_34C_REG / NFID Manual Phase STATUS LJP 4
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp4;          // 0x350 : NFID_350_REG / NFID Manual Phase Control for LJP 4
    uint32_t nfidManualPhaseDataLjp5NfidLjpMpcData5;                        // 0x354 : NFID_354_REG / NFID Manual Phase Data LJP 5
    uint32_t nfidManualPhaseStatusLjp5NfidLjpMpsData5;                      // 0x358 : NFID_358_REG / NFID Manual Phase STATUS LJP 5
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp5;          // 0x35C : NFID_35C_REG / NFID Manual Phase Control for LJP 5
    uint32_t nfidManualPhaseDataLjp6NfidLjpMpcData6;                        // 0x360 : NFID_360_REG / NFID Manual Phase Data LJP 6
    uint32_t nfidManualPhaseStatusLjp6NfidLjpMpsData6;                      // 0x364 : NFID_364_REG / NFID Manual Phase STATUS LJP 6
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp6;          // 0x368 : NFID_368_REG / NFID Manual Phase Control for LJP 6
    uint32_t nfidManualPhaseDataLjp7NfidLjpMpcData7;                        // 0x36C : NFID_36C_REG / NFID Manual Phase Data LJP 7
    uint32_t nfidManualPhaseStatusLjp7NfidLjpMpsData7;                      // 0x370 : NFID_370_REG / NFID Manual Phase STATUS LJP 7
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp7;          // 0x374 : NFID_374_REG / NFID Manual Phase Control for LJP 7
    uint32_t nfidManualPhaseDataLjp8NfidLjpMpcData8;                        // 0x378 : NFID_378_REG / NFID Manual Phase Data LJP 8
    uint32_t nfidManualPhaseStatusLjp8NfidLjpMpsData8;                      // 0x37C : NFID_37C_REG / NFID Manual Phase STATUS LJP 8
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp8;          // 0x380 : NFID_380_REG / NFID Manual Phase Control for LJP 8
    uint32_t nfidManualPhaseDataLjp9NfidLjpMpcData9;                        // 0x384 : NFID_384_REG / NFID Manual Phase Data LJP 9
    uint32_t nfidManualPhaseStatusLjp9NfidLjpMpsData9;                      // 0x388 : NFID_388_REG / NFID Manual Phase STATUS LJP 9
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp9;          // 0x38C : NFID_38C_REG / NFID Manual Phase Control for LJP 9
    uint32_t nfidManualPhaseDataLjp10NfidLjpMpcData10;                      // 0x390 : NFID_390_REG / NFID Manual Phase Data LJP 10
    uint32_t nfidManualPhaseStatusLjp10NfidLjpMpsData10;                    // 0x394 : NFID_394_REG / NFID Manual Phase STATUS LJP 10
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp10;         // 0x398 : NFID_398_REG / NFID Manual Phase Control for LJP 10
    uint32_t nfidManualPhaseDataLjp11NfidLjpMpcData11;                      // 0x39C : NFID_39C_REG / NFID Manual Phase Data LJP 11
    uint32_t nfidManualPhaseStatusLjp11NfidLjpMpsData11;                    // 0x3A0 : NFID_3A0_REG / NFID Manual Phase STATUS LJP 11
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp11;         // 0x3A4 : NFID_3A4_REG / NFID Manual Phase Control for LJP 11
    uint32_t nfidManualPhaseDataLjp12NfidLjpMpcData12;                      // 0x3A8 : NFID_3A8_REG / NFID Manual Phase Data LJP 12
    uint32_t nfidManualPhaseStatusLjp12NfidLjpMpsData12;                    // 0x3AC : NFID_3AC_REG / NFID Manual Phase STATUS LJP 12
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp12;         // 0x3B0 : NFID_3B0_REG / NFID Manual Phase Control for LJP 12
    uint32_t nfidManualPhaseDataLjp13NfidLjpMpcData13;                      // 0x3B4 : NFID_3B4_REG / NFID Manual Phase Data LJP 13
    uint32_t nfidManualPhaseStatusLjp13NfidLjpMpsData13;                    // 0x3B8 : NFID_3B8_REG / NFID Manual Phase STATUS LJP 13
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp13;         // 0x3BC : NFID_3BC_REG / NFID Manual Phase Control for LJP 13
    uint32_t nfidManualPhaseDataLjp14NfidLjpMpcData14;                      // 0x3C0 : NFID_3C0_REG / NFID Manual Phase Data LJP 14
    uint32_t nfidManualPhaseStatusLjp14NfidLjpMpsData14;                    // 0x3C4 : NFID_3C4_REG / NFID Manual Phase STATUS LJP 14
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp14;         // 0x3C8 : NFID_3C8_REG / NFID Manual Phase Control for LJP 14
    uint32_t nfidManualPhaseDataLjp15NfidLjpMpcData15;                      // 0x3CC : NFID_3CC_REG / NFID Manual Phase Data LJP 15
    uint32_t nfidManualPhaseStatusLjp15NfidLjpMpsData15;                    // 0x3D0 : NFID_3D0_REG / NFID Manual Phase STATUS LJP 15
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp15;         // 0x3D4 : NFID_3D4_REG / NFID Manual Phase Control for LJP 15
    uint8_t rsvd3d8[40];                                                    // 0x3D8 : rsvd_3d8 / rsvd_3d8
    NdphyInitializationCtrlAndSetting_t ndphyInitializationCtrlAndSetting;  // 0x400 : NFID_400_REG / NDPHY Initialization Ctrl and Setting
    NdphyWrstSelForAllChannels_t ndphyWrstSelForAllChannels;                // 0x404 : NFID_404_REG / NDPHY WRST_SEL for all channels
    FlashInterfaceDataLatchTimingControl_t flashInterfaceDataLatchTimingControl;// 0x408 : NFID_408_REG / Flash Interface Data Latch Timing Control
    DllControlRegister_t dllControlRegister;                                // 0x40C : NFID_40C_REG / DLL Control Register
    DllBypassDelayForLun01_t dllBypassDelayForLun01[8];                     // 0x410 : NFID_410_REG / DLL bypass delay for LUN 0_1
    DqDlySelBit7To0_t dqDlySelBit7To0;                                      // 0x430 : NFID_430_REG / DQ_DLY_SEL bit 7 to 0
    DqsOutputPathDelaySelect_t dqsOutputPathDelaySelect;                    // 0x434 : NFID_434_REG / DQS Output Path Delay Select
    DqRdDlySelBit7To0_t dqRdDlySelBit7To0;                                  // 0x438 : NFID_438_REG / DQ_RD_DLY_SEL bit 7 to 0
    NfidQsRdDlySel_t nfidQsRdDlySel;                                        // 0x43C : NFID_43C_REG / NFID_QS_RD_DLY_SEL
    DqQsDcTuneDeemphasisEn_t dqQsDcTuneDeemphasisEn;                        // 0x440 : NFID_440_REG / DQ_QS  DC_TUNE DEEMPHASIS_EN
    DqQsPuPdDrvSelDrvSelDeemphasisVrefSel_t dqQsPuPdDrvSelDrvSelDeemphasisVrefSel;// 0x444 : NFID_444_REG / DQ_QS PU_PD DRV_SEL DRV_SEL_DEEMPHASIS VREF_SEL
    DataSubPhyOdtSetting_t dataSubPhyOdtSetting;                            // 0x448 : NFID_448_REG / Data Sub PHY ODT Setting
    DataSubPhyReceiveSetting_t dataSubPhyReceiveSetting;                    // 0x44C : NFID_44C_REG / Data Sub PHY Receive Setting
    uint8_t rsvd450[4];                                                     // 0x450 : rsvd_450 / rsvd_450
    CmdSubphyControlSetting_t cmdSubphyControlSetting;                      // 0x454 : NFID_454_REG / CMD Subphy Control Setting
    CmdSubphyPuPdVRefSel_t cmdSubphyPuPdVRefSel;                            // 0x458 : NFID_458_REG / CMD Subphy PU_PD V_REF_SEL
    CmdSubphyReceiveSetting_t cmdSubphyReceiveSetting;                      // 0x45C : NFID_45C_REG / CMD Subphy Receive Setting
    uint8_t rsvd460[4];                                                     // 0x460 : rsvd_460 / rsvd_460
    CmdSubPhyOdtSetting_t cmdSubPhyOdtSetting;                              // 0x464 : NFID_464_REG / CMD Sub PHY ODT Setting
    CkReadFifoReadPointerSelect_t ckReadFifoReadPointerSelect;              // 0x468 : NFID_468_REG / CK Read FIFO Read Pointer Select
    ReSubphyControlAndSetting_t reSubphyControlAndSetting;                  // 0x46C : NFID_46C_REG / RE Subphy Control and Setting
    ReSubphyReceiveSetting_t reSubphyReceiveSetting;                        // 0x470 : NFID_470_REG / RE Subphy Receive Setting
    uint8_t rsvd474[4];                                                     // 0x474 : rsvd_474 / rsvd_474
    WeReceiveSettings_t weReceiveSettings;                                  // 0x478 : NFID_478_REG / WE Receive Settings
    NdphyWeDrvSel_t ndphyWeDrvSel;                                          // 0x47C : NFID_47c_REG / NDPHY WE DRV SEL
    NdphyWePuPdDlySel_t ndphyWePuPdDlySel;                                  // 0x480 : NFID_480_REG / NDPHY WE PU PD DLY_SEL
    DqsCAndReCPinDisable_t dqsCAndReCPinDisable;                            // 0x484 : NFID_484_REG / DQS_C and RE_C Pin Disable
    NdphyZprZnrZpnOdt_t ndphyZprZnrZpnOdt;                                  // 0x488 : NFID_488_REG / NDPHY ZPR ZNR ZPN_ODT
    NdphyCalSubphySetting_t ndphyCalSubphySetting;                          // 0x48C : NFID_48C_REG / NDPHY CAL Subphy setting
    NdphyVdacControl_t ndphyVdacControl;                                    // 0x490 : NFID_490_REG / NDPHY VDAC control
    uint8_t rsvd494[4];                                                     // 0x494 : rsvd_494 / rsvd_494
    NfidTaskManagerCfg_t nfidTaskManagerCfg;                                // 0x498 : NFID_498_REG / NFID Task manager configuration
    WarmupCycleCfg_t warmupCycleCfg;                                        // 0x49C : NFID_49C_REG / Warmup Cycle Configuration
    ManualIoCtrlRegister_t manualIoCtrlRegister;                            // 0x4A0 : NFID_4A0_REG / Manual IO CTRL register
    ManualIoModeDataRegister_t manualIoModeDataRegister;                    // 0x4A4 : NFID_4A4_REG / Manual IO mode Data register
    ManualTaskFifoPointerAndAvailibilityCount_t manualTaskFifoPointerAndAvailibilityCount;// 0x4A8 : NFID_4A8_REG / Manual Task FIFO pointer and availibility count
    NfidTsmMtsIntr_t nfidTsmMtsIntr;                                        // 0x4AC : NFID_4AC_REG / NFID_TSM_MTS_INTR
    uint8_t rsvd4b0[72];                                                    // 0x4B0 : rsvd_4b0 / rsvd_4b0
    BusAnomalyEventBctPointerAndCfg_t busAnomalyEventBctPointerAndCfg;      // 0x4F8 : NFID_4F8_REG / Bus Anomaly Event BCT pointer and cfg
    TaskManagerBusAnomalyBufferSize_t taskManagerBusAnomalyBufferSize;      // 0x4FC : NFID_4FC_REG / Task Manager Bus Anomaly Buffer Size
    NfidCeMapTbl003_t nfidCeMapTbl003[4];                                   // 0x500 : NFID_500_REG / NFID CE Map TBL0 0_3
    NfidCeMapTbl016_t nfidCeMapTbl016;                                      // 0x510 : NFID_510_REG / NFID CE Map TBL0 16
    NfidCeMapTbl003_t nfidCeMapTbl103[4];                                   // 0x514 : NFID_514_REG / NFID CE Map TBL1 0_3
    NfidCeMapTbl016_t nfidCeMapTbl116;                                      // 0x524 : NFID_524_REG / NFID CE Map TBL1 16
    NfidCeMapTbl003_t nfidCeMapTbl203[4];                                   // 0x528 : NFID_528_REG / NFID CE Map TBL2 0_3
    NfidCeMapTbl016_t nfidCeMapTbl216;                                      // 0x538 : NFID_538_REG / NFID CE Map TBL2 16
    NfidCeMapTbl003_t nfidCeMapTbl303[4];                                   // 0x53C : NFID_53C_REG / NFID CE Map TBL3 0_3
    NfidCeMapTbl016_t nfidCeMapTbl316;                                      // 0x54C : NFID_54C_REG / NFID CE Map TBL3 16
    NfidMemoryCtrl_t nfidMemoryCtrl;                                        // 0x550 : NFID_550_REG / NFID Memory Ctrl
    NfidJobMemoryErrorInjection_t nfidJobMemoryErrorInjection;              // 0x554 : NFID_554_REG / NFID Job Memory Error Injection
    NfidOperationMemoryErrorInjection_t nfidOperationMemoryErrorInjection;  // 0x558 : NFID_558_REG / NFID Operation Memory Error Injection
    NfidBctMemoryErrorInjection_t nfidBctMemoryErrorInjection;              // 0x55C : NFID_55C_REG / NFID BCT Memory Error Injection
    uint8_t rsvd560[160];                                                   // 0x560 : rsvd_560 / rsvd_560
    NfidPhaseProcesserStatus_t nfidPhaseProcesserStatus;                    // 0x600 : NFID_600_REG / NFID Phase Processer Status
    NfidPhaseProcesserLockingControl_t nfidPhaseProcesserLockingControl;    // 0x604 : NFID_604_REG / NFID Phase Processer Locking Control
    NfidPhaseProcesserChannelChainControl_t nfidPhaseProcesserChannelChainControl;// 0x608 : NFID_608_REG / NFID Phase Processer Channel Chain Control
    NfidPhaseProcesserDeviceChainControl_t nfidPhaseProcesserDeviceChainControl;// 0x60C : NFID_60C_REG / NFID Phase Processer Device Chain Control
    NfidPhaseProcesserNonInterleaveChainControl_t nfidPhaseProcesserNonInterleaveChainControl;// 0x610 : NFID_610_REG / NFID Phase Processer Non_Interleave Chain Control
    NfidJobDescManagerLockControl_t nfidJobDescManagerLockControl;          // 0x614 : NFID_614_REG / NFID Job Descriptor Manager Lock control
    NfidJobDescManagerCommand_t nfidJobDescManagerCommand;                  // 0x618 : NFID_618_REG / NFID Job Descriptor Manager command
    uint8_t rsvd61c[4];                                                     // 0x61C : rsvd_61c / rsvd_61c
    uint32_t nfidJobMemoryEntryOccupiedBitmap310NfidJbmEobm310;             // 0x620 : NFID_620_REG / NFID job memory entry occupied bitmap 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmap6332NfidJbmEobm6332;           // 0x624 : NFID_624_REG / NFID job memory entry occupied bitmap 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmap9564NfidJbmEobm9564;           // 0x628 : NFID_628_REG / NFID job memory entry occupied bitmap 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmap12796NfidJbmEobm12796;         // 0x62C : NFID_62C_REG / NFID job memory entry occupied bitmap 127_96
    uint8_t rsvd630[16];                                                    // 0x630 : rsvd_630 / rsvd_630
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit310NfidJbmEobmW1s310; // 0x640 : NFID_640_REG / NFID job memory entry occupied bitmap set for bit 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit6332NfidJbmEobmW1s6332;// 0x644 : NFID_644_REG / NFID job memory entry occupied bitmap set for bit 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit9564NfidJbmEobmW1s9564;// 0x648 : NFID_648_REG / NFID job memory entry occupied bitmap set for bit 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit12796NfidJbmEobmW1s12796;// 0x64C : NFID_64C_REG / NFID job memory entry occupied bitmap set for bit 127_96
    uint8_t rsvd650[16];                                                    // 0x650 : rsvd_650 / rsvd_650
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit310NfidJbmEobmW1c310;// 0x660 : NFID_660_REG / NFID job memory entry occupied bitmap clear for bit 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit6332NfidJbmEobmW1c6332;// 0x664 : NFID_664_REG / NFID job memory entry occupied bitmap clear for bit 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit9564NfidJbmEobmW1c9564;// 0x668 : NFID_668_REG / NFID job memory entry occupied bitmap clear for bit 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit12796NfidJbmEobmW1c12796;// 0x66C : NFID_66C_REG / NFID job memory entry occupied bitmap clear for bit 127_96
    uint8_t rsvd670[16];                                                    // 0x670 : rsvd_670 / rsvd_670
    NfidJobMemoryReservationInformation_t nfidJobMemoryReservationInformation;// 0x680 : NFID_680_REG / NFID Job memory reservation Information
    uint8_t rsvd684[32];                                                    // 0x684 : rsvd_684 / rsvd_684
    NfidBackgroundReadExceptionalStateCfg_t nfidBackgroundReadExceptionalStateCfg;// 0x6A4 : NFID_6A4_REG / NFID Background Read Exceptional State CFG
    uint8_t rsvd6a8[8];                                                     // 0x6A8 : rsvd_6a8 / rsvd_6a8
    uint32_t nfidJobMemoryChainErrorBitmap310NfidJbmChebm310;               // 0x6B0 : NFID_6B0_REG / NFID job memory chain error bitmap 31_0
    uint32_t nfidJobMemoryChainErrorBitmap6332NfidJbmChebm6332;             // 0x6B4 : NFID_6B4_REG / NFID job memory chain error bitmap 63_32
    uint32_t nfidJobMemoryChainErrorBitmap9564NfidJbmChebm9564;             // 0x6B8 : NFID_6B8_REG / NFID job memory chain error bitmap 95_64
    uint32_t nfidJobMemoryChainErrorBitmap12796NfidJbmChebm12796;           // 0x6BC : NFID_6BC_REG / NFID job memory chain error bitmap 127_96
    uint8_t rsvd6c0[128];                                                   // 0x6C0 : rsvd_6c0 / rsvd_6c0
    NfidTracePortDwsSelForLjm0And1_t nfidTracePortDwsSelForLjm0And1[4];     // 0x740 : NFID_740_REG / NFID Trace Port DWs Sel for LJM 0 and 1
    uint8_t rsvd750[16];                                                    // 0x750 : rsvd_750 / rsvd_750
    NfidTracePortCfg_t nfidTracePortCfg;                                    // 0x760 : NFID_760_REG / NFID Trace Port CFG
    uint32_t nfidTracePortDw0NfidTrpDw0;                                    // 0x764 : NFID_764_REG / NFID Trace Port DW0
    uint32_t nfidTracePortDw1NfidTrpDw1;                                    // 0x768 : NFID_768_REG / NFID Trace Port DW1
    uint32_t nfidTracePortDw2NfidTrpDw2;                                    // 0x76C : NFID_76C_REG / NFID Trace Port DW2
    uint32_t nfidTracePortDw3NfidTrpDw3;                                    // 0x770 : NFID_770_REG / NFID Trace Port DW3
    uint8_t rsvd774[76];                                                    // 0x774 : rsvd_774 / rsvd_774
    NfidLunAbortValidBitmap_t nfidLunAbortValidBitmap;                      // 0x7C0 : NFID_7C0_REG / NFID LUN Abort Valid Bitmap
    NfidLunAbortTypeBitmap_t nfidLunAbortTypeBitmap;                        // 0x7C4 : NFID_7C4_REG / NFID LUN Abort Type Bitmap
    NfidLunAbortStrengthBitmap_t nfidLunAbortStrengthBitmap;                // 0x7C8 : NFID_7C8_REG / NFID LUN Abort Strength Bitmap
    uint8_t rsvd7cc[52];                                                    // 0x7CC : rsvd_7cc / rsvd_7cc
    uint32_t nfidLjp0SttDw0;                                                // 0x800 : NFID_800_REG / NFID LJP0 STT DW0
    uint32_t nfidLjp0SttDw1;                                                // 0x804 : NFID_804_REG / NFID LJP0 STT DW1
    uint32_t nfidLjp0SttDw2;                                                // 0x808 : NFID_808_REG / NFID LJP0 STT DW2
    uint32_t nfidLjp0SttDw3;                                                // 0x80C : NFID_80C_REG / NFID LJP0 STT DW3
    uint32_t nfidLjp0SttDw4;                                                // 0x810 : NFID_810_REG / NFID LJP0 STT DW4
    uint8_t rsvd814[8];                                                     // 0x814 : rsvd_814 / rsvd_814
    uint32_t nfidLjp0SttDw5;                                                // 0x81C : NFID_81C_REG / NFID LJP0 STT DW5
    uint8_t rsvd820[24];                                                    // 0x820 : rsvd_820 / rsvd_820
    uint32_t nfidLjp0NandDataDw0NfidLjp0NdDataDw0;                          // 0x838 : NFID_838_REG / NFID LJP 0 Nand Data DW0
    uint32_t nfidLjp0NandDataDw1NfidLjp0NdDataDw1;                          // 0x83C : NFID_83C_REG / NFID LJP 0 Nand Data DW1
    uint8_t rsvd840[64];                                                    // 0x840 : rsvd_840 / rsvd_840
    uint32_t nfidLjp1SttDw0;                                                // 0x880 : NFID_880_REG / NFID LJP1 STT DW0
    uint32_t nfidLjp1SttDw1;                                                // 0x884 : NFID_884_REG / NFID LJP1 STT DW1
    uint32_t nfidLjp1SttDw2;                                                // 0x888 : NFID_888_REG / NFID LJP1 STT DW2
    uint32_t nfidLjp1SttDw3;                                                // 0x88C : NFID_88C_REG / NFID LJP1 STT DW3
    uint32_t nfidLjp1SttDw4;                                                // 0x890 : NFID_890_REG / NFID LJP1 STT DW4
    uint8_t rsvd894[8];                                                     // 0x894 : rsvd_894 / rsvd_894
    uint32_t nfidLjp1SttDw5;                                                // 0x89C : NFID_89C_REG / NFID LJP1 STT DW5
    uint8_t rsvd8a0[24];                                                    // 0x8A0 : rsvd_8a0 / rsvd_8a0
    uint32_t nfidLjp1NandDataDw0NfidLjp1NdDataDw0;                          // 0x8B8 : NFID_8B8_REG / NFID LJP 1 Nand Data DW0
    uint32_t nfidLjp1NandDataDw1NfidLjp1NdDataDw1;                          // 0x8BC : NFID_8BC_REG / NFID LJP 1 Nand Data DW1
    uint8_t rsvd8c0[64];                                                    // 0x8C0 : rsvd_8c0 / rsvd_8c0
    uint32_t nfidLjp2SttDw0;                                                // 0x900 : NFID_900_REG / NFID LJP2 STT DW0
    uint32_t nfidLjp2SttDw1;                                                // 0x904 : NFID_904_REG / NFID LJP2 STT DW1
    uint32_t nfidLjp2SttDw2;                                                // 0x908 : NFID_908_REG / NFID LJP2 STT DW2
    uint32_t nfidLjp2SttDw3;                                                // 0x90C : NFID_90C_REG / NFID LJP2 STT DW3
    uint32_t nfidLjp2SttDw4;                                                // 0x910 : NFID_910_REG / NFID LJP2 STT DW4
    uint8_t rsvd914[8];                                                     // 0x914 : rsvd_914 / rsvd_914
    uint32_t nfidLjp2SttDw5;                                                // 0x91C : NFID_91C_REG / NFID LJP2 STT DW5
    uint8_t rsvd920[24];                                                    // 0x920 : rsvd_920 / rsvd_920
    uint32_t nfidLjp2NandDataDw0NfidLjp2NdDataDw0;                          // 0x938 : NFID_938_REG / NFID LJP 2 Nand Data DW0
    uint32_t nfidLjp2NandDataDw1NfidLjp2NdDataDw1;                          // 0x93C : NFID_93C_REG / NFID LJP 2 Nand Data DW1
    uint8_t rsvd940[64];                                                    // 0x940 : rsvd_940 / rsvd_940
    uint32_t nfidLjp3SttDw0;                                                // 0x980 : NFID_980_REG / NFID LJP3 STT DW0
    uint32_t nfidLjp3SttDw1;                                                // 0x984 : NFID_984_REG / NFID LJP3 STT DW1
    uint32_t nfidLjp3SttDw2;                                                // 0x988 : NFID_988_REG / NFID LJP3 STT DW2
    uint32_t nfidLjp3SttDw3;                                                // 0x98C : NFID_98C_REG / NFID LJP3 STT DW3
    uint32_t nfidLjp3SttDw4;                                                // 0x990 : NFID_990_REG / NFID LJP3 STT DW4
    uint8_t rsvd994[8];                                                     // 0x994 : rsvd_994 / rsvd_994
    uint32_t nfidLjp3SttDw5;                                                // 0x99C : NFID_99C_REG / NFID LJP3 STT DW5
    uint8_t rsvd9a0[24];                                                    // 0x9A0 : rsvd_9a0 / rsvd_9a0
    uint32_t nfidLjp3NandDataDw0NfidLjp3NdDataDw0;                          // 0x9B8 : NFID_9B8_REG / NFID LJP 3 Nand Data DW0
    uint32_t nfidLjp3NandDataDw1NfidLjp3NdDataDw1;                          // 0x9BC : NFID_9BC_REG / NFID LJP 3 Nand Data DW1
    uint8_t rsvd9c0[64];                                                    // 0x9C0 : rsvd_9c0 / rsvd_9c0
    uint32_t nfidLjp4SttDw0;                                                // 0xA00 : NFID_A00_REG / NFID LJP4 STT DW0
    uint32_t nfidLjp4SttDw1;                                                // 0xA04 : NFID_A04_REG / NFID LJP4 STT DW1
    uint32_t nfidLjp4SttDw2;                                                // 0xA08 : NFID_A08_REG / NFID LJP4 STT DW2
    uint32_t nfidLjp4SttDw3;                                                // 0xA0C : NFID_A0C_REG / NFID LJP4 STT DW3
    uint32_t nfidLjp4SttDw4;                                                // 0xA10 : NFID_A10_REG / NFID LJP4 STT DW4
    uint8_t rsvdA14[8];                                                     // 0xA14 : rsvd_a14 / rsvd_a14
    uint32_t nfidLjp4SttDw5;                                                // 0xA1C : NFID_A1C_REG / NFID LJP4 STT DW5
    uint8_t rsvdA20[24];                                                    // 0xA20 : rsvd_a20 / rsvd_a20
    uint32_t nfidLjp4NandDataDw0NfidLjp4NdDataDw0;                          // 0xA38 : NFID_A38_REG / NFID LJP 4 Nand Data DW0
    uint32_t nfidLjp4NandDataDw1NfidLjp4NdDataDw1;                          // 0xA3C : NFID_A3C_REG / NFID LJP 4 Nand Data DW1
    uint8_t rsvdA40[64];                                                    // 0xA40 : rsvd_a40 / rsvd_a40
    uint32_t nfidLjp5SttDw0;                                                // 0xA80 : NFID_A80_REG / NFID LJP5 STT DW0
    uint32_t nfidLjp5SttDw1;                                                // 0xA84 : NFID_A84_REG / NFID LJP5 STT DW1
    uint32_t nfidLjp5SttDw2;                                                // 0xA88 : NFID_A88_REG / NFID LJP5 STT DW2
    uint32_t nfidLjp5SttDw3;                                                // 0xA8C : NFID_A8C_REG / NFID LJP5 STT DW3
    uint32_t nfidLjp5SttDw4;                                                // 0xA90 : NFID_A90_REG / NFID LJP5 STT DW4
    uint8_t rsvdA94[8];                                                     // 0xA94 : rsvd_a94 / rsvd_a94
    uint32_t nfidLjp5SttDw5;                                                // 0xA9C : NFID_A9C_REG / NFID LJP5 STT DW5
    uint8_t rsvdAa0[24];                                                    // 0xAA0 : rsvd_aa0 / rsvd_aa0
    uint32_t nfidLjp5NandDataDw0NfidLjp5NdDataDw0;                          // 0xAB8 : NFID_AB8_REG / NFID LJP 5 Nand Data DW0
    uint32_t nfidLjp5NandDataDw1NfidLjp5NdDataDw1;                          // 0xABC : NFID_ABC_REG / NFID LJP 5 Nand Data DW1
    uint8_t rsvdAc0[64];                                                    // 0xAC0 : rsvd_ac0 / rsvd_ac0
    uint32_t nfidLjp6SttDw0;                                                // 0xB00 : NFID_B00_REG / NFID LJP6 STT DW0
    uint32_t nfidLjp6SttDw1;                                                // 0xB04 : NFID_B04_REG / NFID LJP6 STT DW1
    uint32_t nfidLjp6SttDw2;                                                // 0xB08 : NFID_B08_REG / NFID LJP6 STT DW2
    uint32_t nfidLjp6SttDw3;                                                // 0xB0C : NFID_B0C_REG / NFID LJP6 STT DW3
    uint32_t nfidLjp6SttDw4;                                                // 0xB10 : NFID_B10_REG / NFID LJP6 STT DW4
    uint8_t rsvdB14[8];                                                     // 0xB14 : rsvd_b14 / rsvd_b14
    uint32_t nfidLjp6SttDw5;                                                // 0xB1C : NFID_B1C_REG / NFID LJP6 STT DW5
    uint8_t rsvdB20[24];                                                    // 0xB20 : rsvd_b20 / rsvd_b20
    uint32_t nfidLjp6NandDataDw0NfidLjp6NdDataDw0;                          // 0xB38 : NFID_B38_REG / NFID LJP 6 Nand Data DW0
    uint32_t nfidLjp6NandDataDw1NfidLjp6NdDataDw1;                          // 0xB3C : NFID_B3C_REG / NFID LJP 6 Nand Data DW1
    uint8_t rsvdB40[64];                                                    // 0xB40 : rsvd_b40 / rsvd_b40
    uint32_t nfidLjp7SttDw0;                                                // 0xB80 : NFID_B80_REG / NFID LJP7 STT DW0
    uint32_t nfidLjp7SttDw1;                                                // 0xB84 : NFID_B84_REG / NFID LJP7 STT DW1
    uint32_t nfidLjp7SttDw2;                                                // 0xB88 : NFID_B88_REG / NFID LJP7 STT DW2
    uint32_t nfidLjp7SttDw3;                                                // 0xB8C : NFID_B8C_REG / NFID LJP7 STT DW3
    uint32_t nfidLjp7SttDw4;                                                // 0xB90 : NFID_B90_REG / NFID LJP7 STT DW4
    uint8_t rsvdB94[8];                                                     // 0xB94 : rsvd_b94 / rsvd_b94
    uint32_t nfidLjp7SttDw5;                                                // 0xB9C : NFID_B9C_REG / NFID LJP7 STT DW5
    uint8_t rsvdBa0[24];                                                    // 0xBA0 : rsvd_ba0 / rsvd_ba0
    uint32_t nfidLjp7NandDataDw0NfidLjp7NdDataDw0;                          // 0xBB8 : NFID_BB8_REG / NFID LJP 7 Nand Data DW0
    uint32_t nfidLjp7NandDataDw1NfidLjp7NdDataDw1;                          // 0xBBC : NFID_BBC_REG / NFID LJP 7 Nand Data DW1
    uint8_t rsvdBc0[64];                                                    // 0xBC0 : rsvd_bc0 / rsvd_bc0
    uint32_t nfidLjp8SttDw0;                                                // 0xC00 : NFID_C00_REG / NFID LJP8 STT DW0
    uint32_t nfidLjp8SttDw1;                                                // 0xC04 : NFID_C04_REG / NFID LJP8 STT DW1
    uint32_t nfidLjp8SttDw2;                                                // 0xC08 : NFID_C08_REG / NFID LJP8 STT DW2
    uint32_t nfidLjp8SttDw3;                                                // 0xC0C : NFID_C0C_REG / NFID LJP8 STT DW3
    uint32_t nfidLjp8SttDw4;                                                // 0xC10 : NFID_C10_REG / NFID LJP8 STT DW4
    uint8_t rsvdC14[8];                                                     // 0xC14 : rsvd_c14 / rsvd_c14
    uint32_t nfidLjp8SttDw5;                                                // 0xC1C : NFID_C1C_REG / NFID LJP8 STT DW5
    uint8_t rsvdC20[24];                                                    // 0xC20 : rsvd_c20 / rsvd_c20
    uint32_t nfidLjp8NandDataDw0NfidLjp8NdDataDw0;                          // 0xC38 : NFID_C38_REG / NFID LJP 8 Nand Data DW0
    uint32_t nfidLjp8NandDataDw1NfidLjp8NdDataDw1;                          // 0xC3C : NFID_C3C_REG / NFID LJP 8 Nand Data DW1
    uint8_t rsvdC40[64];                                                    // 0xC40 : rsvd_c40 / rsvd_c40
    uint32_t nfidLjp9SttDw0;                                                // 0xC80 : NFID_C80_REG / NFID LJP9 STT DW0
    uint32_t nfidLjp9SttDw1;                                                // 0xC84 : NFID_C84_REG / NFID LJP9 STT DW1
    uint32_t nfidLjp9SttDw2;                                                // 0xC88 : NFID_C88_REG / NFID LJP9 STT DW2
    uint32_t nfidLjp9SttDw3;                                                // 0xC8C : NFID_C8C_REG / NFID LJP9 STT DW3
    uint32_t nfidLjp9SttDw4;                                                // 0xC90 : NFID_C90_REG / NFID LJP9 STT DW4
    uint8_t rsvdC94[8];                                                     // 0xC94 : rsvd_c94 / rsvd_c94
    uint32_t nfidLjp9SttDw5;                                                // 0xC9C : NFID_C9C_REG / NFID LJP9 STT DW5
    uint8_t rsvdCa0[24];                                                    // 0xCA0 : rsvd_ca0 / rsvd_ca0
    uint32_t nfidLjp9NandDataDw0NfidLjp9NdDataDw0;                          // 0xCB8 : NFID_CB8_REG / NFID LJP 9 Nand Data DW0
    uint32_t nfidLjp9NandDataDw1NfidLjp9NdDataDw1;                          // 0xCBC : NFID_CBC_REG / NFID LJP 9 Nand Data DW1
    uint8_t rsvdCc0[64];                                                    // 0xCC0 : rsvd_cc0 / rsvd_cc0
    uint32_t nfidLjp10SttDw0;                                               // 0xD00 : NFID_D00_REG / NFID LJP10 STT DW0
    uint32_t nfidLjp10SttDw1;                                               // 0xD04 : NFID_D04_REG / NFID LJP10 STT DW1
    uint32_t nfidLjp10SttDw2;                                               // 0xD08 : NFID_D08_REG / NFID LJP10 STT DW2
    uint32_t nfidLjp10SttDw3;                                               // 0xD0C : NFID_D0C_REG / NFID LJP10 STT DW3
    uint32_t nfidLjp10SttDw4;                                               // 0xD10 : NFID_D10_REG / NFID LJP10 STT DW4
    uint8_t rsvdD14[8];                                                     // 0xD14 : rsvd_d14 / rsvd_d14
    uint32_t nfidLjp10SttDw5;                                               // 0xD1C : NFID_D1C_REG / NFID LJP10 STT DW5
    uint8_t rsvdD20[24];                                                    // 0xD20 : rsvd_d20 / rsvd_d20
    uint32_t nfidLjp10NandDataDw0NfidLjp10NdDataDw0;                        // 0xD38 : NFID_D38_REG / NFID LJP 10 Nand Data DW0
    uint32_t nfidLjp10NandDataDw1NfidLjp10NdDataDw1;                        // 0xD3C : NFID_D3C_REG / NFID LJP 10 Nand Data DW1
    uint8_t rsvdD40[64];                                                    // 0xD40 : rsvd_d40 / rsvd_d40
    uint32_t nfidLjp11SttDw0;                                               // 0xD80 : NFID_D80_REG / NFID LJP11 STT DW0
    uint32_t nfidLjp11SttDw1;                                               // 0xD84 : NFID_D84_REG / NFID LJP11 STT DW1
    uint32_t nfidLjp11SttDw2;                                               // 0xD88 : NFID_D88_REG / NFID LJP11 STT DW2
    uint32_t nfidLjp11SttDw3;                                               // 0xD8C : NFID_D8C_REG / NFID LJP11 STT DW3
    uint32_t nfidLjp11SttDw4;                                               // 0xD90 : NFID_D90_REG / NFID LJP11 STT DW4
    uint8_t rsvdD94[8];                                                     // 0xD94 : rsvd_d94 / rsvd_d94
    uint32_t nfidLjp11SttDw5;                                               // 0xD9C : NFID_D9C_REG / NFID LJP11 STT DW5
    uint8_t rsvdDa0[24];                                                    // 0xDA0 : rsvd_da0 / rsvd_da0
    uint32_t nfidLjp11NandDataDw0NfidLjp11NdDataDw0;                        // 0xDB8 : NFID_DB8_REG / NFID LJP 11 Nand Data DW0
    uint32_t nfidLjp11NandDataDw1NfidLjp11NdDataDw1;                        // 0xDBC : NFID_DBC_REG / NFID LJP 11 Nand Data DW1
    uint8_t rsvdDc0[64];                                                    // 0xDC0 : rsvd_dc0 / rsvd_dc0
    uint32_t nfidLjp12SttDw0;                                               // 0xE00 : NFID_E00_REG / NFID LJP12 STT DW0
    uint32_t nfidLjp12SttDw1;                                               // 0xE04 : NFID_E04_REG / NFID LJP12 STT DW1
    uint32_t nfidLjp12SttDw2;                                               // 0xE08 : NFID_E08_REG / NFID LJP12 STT DW2
    uint32_t nfidLjp12SttDw3;                                               // 0xE0C : NFID_E0C_REG / NFID LJP12 STT DW3
    uint32_t nfidLjp12SttDw4;                                               // 0xE10 : NFID_E10_REG / NFID LJP12 STT DW4
    uint8_t rsvdE14[8];                                                     // 0xE14 : rsvd_e14 / rsvd_e14
    uint32_t nfidLjp12SttDw5;                                               // 0xE1C : NFID_E1C_REG / NFID LJP12 STT DW5
    uint8_t rsvdE20[24];                                                    // 0xE20 : rsvd_e20 / rsvd_e20
    uint32_t nfidLjp12NandDataDw0NfidLjp12NdDataDw0;                        // 0xE38 : NFID_E38_REG / NFID LJP 12 Nand Data DW0
    uint32_t nfidLjp12NandDataDw1NfidLjp12NdDataDw1;                        // 0xE3C : NFID_E3C_REG / NFID LJP 12 Nand Data DW1
    uint8_t rsvdE40[64];                                                    // 0xE40 : rsvd_e40 / rsvd_e40
    uint32_t nfidLjp13SttDw0;                                               // 0xE80 : NFID_E80_REG / NFID LJP13 STT DW0
    uint32_t nfidLjp13SttDw1;                                               // 0xE84 : NFID_E84_REG / NFID LJP13 STT DW1
    uint32_t nfidLjp13SttDw2;                                               // 0xE88 : NFID_E88_REG / NFID LJP13 STT DW2
    uint32_t nfidLjp13SttDw3;                                               // 0xE8C : NFID_E8C_REG / NFID LJP13 STT DW3
    uint32_t nfidLjp13SttDw4;                                               // 0xE90 : NFID_E90_REG / NFID LJP13 STT DW4
    uint8_t rsvdE94[8];                                                     // 0xE94 : rsvd_e94 / rsvd_e94
    uint32_t nfidLjp13SttDw5;                                               // 0xE9C : NFID_E9C_REG / NFID LJP13 STT DW5
    uint8_t rsvdEa0[24];                                                    // 0xEA0 : rsvd_ea0 / rsvd_ea0
    uint32_t nfidLjp13NandDataDw0NfidLjp13NdDataDw0;                        // 0xEB8 : NFID_EB8_REG / NFID LJP 13 Nand Data DW0
    uint32_t nfidLjp13NandDataDw1NfidLjp13NdDataDw1;                        // 0xEBC : NFID_EBC_REG / NFID LJP 13 Nand Data DW1
    uint8_t rsvdEc0[64];                                                    // 0xEC0 : rsvd_ec0 / rsvd_ec0
    uint32_t nfidLjp14SttDw0;                                               // 0xF00 : NFID_F00_REG / NFID LJP14 STT DW0
    uint32_t nfidLjp14SttDw1;                                               // 0xF04 : NFID_F04_REG / NFID LJP14 STT DW1
    uint32_t nfidLjp14SttDw2;                                               // 0xF08 : NFID_F08_REG / NFID LJP14 STT DW2
    uint32_t nfidLjp14SttDw3;                                               // 0xF0C : NFID_F0C_REG / NFID LJP14 STT DW3
    uint32_t nfidLjp14SttDw4;                                               // 0xF10 : NFID_F10_REG / NFID LJP14 STT DW4
    uint8_t rsvdF14[8];                                                     // 0xF14 : rsvd_f14 / rsvd_f14
    uint32_t nfidLjp14SttDw5;                                               // 0xF1C : NFID_F1C_REG / NFID LJP14 STT DW5
    uint8_t rsvdF20[24];                                                    // 0xF20 : rsvd_f20 / rsvd_f20
    uint32_t nfidLjp14NandDataDw0NfidLjp14NdDataDw0;                        // 0xF38 : NFID_F38_REG / NFID LJP 14 Nand Data DW0
    uint32_t nfidLjp14NandDataDw1NfidLjp14NdDataDw1;                        // 0xF3C : NFID_F3C_REG / NFID LJP 14 Nand Data DW1
    uint8_t rsvdF40[64];                                                    // 0xF40 : rsvd_f40 / rsvd_f40
    uint32_t nfidLjp15SttDw0;                                               // 0xF80 : NFID_F80_REG / NFID LJP15 STT DW0
    uint32_t nfidLjp15SttDw1;                                               // 0xF84 : NFID_F84_REG / NFID LJP15 STT DW1
    uint32_t nfidLjp15SttDw2;                                               // 0xF88 : NFID_F88_REG / NFID LJP15 STT DW2
    uint32_t nfidLjp15SttDw3;                                               // 0xF8C : NFID_F8C_REG / NFID LJP15 STT DW3
    uint32_t nfidLjp15SttDw4;                                               // 0xF90 : NFID_F90_REG / NFID LJP15 STT DW4
    uint8_t rsvdF94[8];                                                     // 0xF94 : rsvd_f94 / rsvd_f94
    uint32_t nfidLjp15SttDw5;                                               // 0xF9C : NFID_F9C_REG / NFID LJP15 STT DW5
    uint8_t rsvdFa0[24];                                                    // 0xFA0 : rsvd_fa0 / rsvd_fa0
    uint32_t nfidLjp15NandDataDw0NfidLjp15NdDataDw0;                        // 0xFB8 : NFID_FB8_REG / NFID LJP 15 Nand Data DW0
    uint32_t nfidLjp15NandDataDw1NfidLjp15NdDataDw1;                        // 0xFBC : NFID_FBC_REG / NFID LJP 15 Nand Data DW1
    uint8_t rsvdFc0[53312];                                                 // 0xFC0 : rsvd_fc0 / rsvd_fc0
    NfidModuleId_t nfidModuleId;                                            // 0xE000 : NFID_E000_REG / nfid module id
    uint8_t endPadding[8188];                                               // 0xE004 :  / 
} Nfid_t;

COMPILE_ASSERT(offsetof(Nfid_t,nfidMemoryTimingAndClkGatingCtrl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidNdLbmBm031)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidNdLbmBm3263)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntry)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidAbortCfg)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjsArbitrationWeights)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjsCfg)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidAseVolumeSelectPointer)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidAseConfigAndRstPointerSetting)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidStatusTimeout)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidClkUnit)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjpPcr)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqPhsPwtAdjUnit)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCpwSetting)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjpErrorHandling)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSdrEdgeSel)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskCommandNfidTsmMtcData)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskStatusNfidTsmMtsData)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceSettings)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceChainCfg)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBdsRequestInterval)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBurstLimitCfg)==0x2C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSuspendExceptionalStateCfg)==0x2CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSuspendExceptionalStatePwtAdjustment)==0x2D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSuspendExceptionalStateMinWaitTime)==0x2D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEraseSuspendExceptionalStateAccumulationTime)==0x2D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidProgramSuspendExceptionalStateAccumulationTime)==0x2DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSuspendExceptionalStateDesiredDurationTime)==0x2E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrExceptionalStateCfg)==0x2E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprExceptionalStateCfg)==0x2E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDsusExceptionalStateCfg)==0x2EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskRai0)==0x2F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp0NfidLjpMpcData0)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp0NfidLjpMpsData0)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp1NfidLjpMpcData1)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp1NfidLjpMpsData1)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp2NfidLjpMpcData2)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp2NfidLjpMpsData2)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp3NfidLjpMpcData3)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp3NfidLjpMpsData3)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp4NfidLjpMpcData4)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp4NfidLjpMpsData4)==0x34C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp5NfidLjpMpcData5)==0x354,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp5NfidLjpMpsData5)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp6NfidLjpMpcData6)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp6NfidLjpMpsData6)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp7NfidLjpMpcData7)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp7NfidLjpMpsData7)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp8NfidLjpMpcData8)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp8NfidLjpMpsData8)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp9NfidLjpMpcData9)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp9NfidLjpMpsData9)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp10NfidLjpMpcData10)==0x390,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp10NfidLjpMpsData10)==0x394,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp11NfidLjpMpcData11)==0x39C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp11NfidLjpMpsData11)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp12NfidLjpMpcData12)==0x3A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp12NfidLjpMpsData12)==0x3AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp13NfidLjpMpcData13)==0x3B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp13NfidLjpMpsData13)==0x3B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp14NfidLjpMpcData14)==0x3C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp14NfidLjpMpsData14)==0x3C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp15NfidLjpMpcData15)==0x3CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp15NfidLjpMpsData15)==0x3D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyInitializationCtrlAndSetting)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWrstSelForAllChannels)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,flashInterfaceDataLatchTimingControl)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dllControlRegister)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqDlySelBit7To0)==0x430,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqsOutputPathDelaySelect)==0x434,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqRdDlySelBit7To0)==0x438,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidQsRdDlySel)==0x43C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqQsDcTuneDeemphasisEn)==0x440,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqQsPuPdDrvSelDrvSelDeemphasisVrefSel)==0x444,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dataSubPhyOdtSetting)==0x448,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dataSubPhyReceiveSetting)==0x44C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyControlSetting)==0x454,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyPuPdVRefSel)==0x458,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyReceiveSetting)==0x45C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubPhyOdtSetting)==0x464,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ckReadFifoReadPointerSelect)==0x468,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,reSubphyControlAndSetting)==0x46C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,reSubphyReceiveSetting)==0x470,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,weReceiveSettings)==0x478,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWeDrvSel)==0x47C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWePuPdDlySel)==0x480,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqsCAndReCPinDisable)==0x484,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyZprZnrZpnOdt)==0x488,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyCalSubphySetting)==0x48C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyVdacControl)==0x490,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTaskManagerCfg)==0x498,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,warmupCycleCfg)==0x49C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualIoCtrlRegister)==0x4A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualIoModeDataRegister)==0x4A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualTaskFifoPointerAndAvailibilityCount)==0x4A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTsmMtsIntr)==0x4AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,busAnomalyEventBctPointerAndCfg)==0x4F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,taskManagerBusAnomalyBufferSize)==0x4FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidMemoryCtrl)==0x550,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryErrorInjection)==0x554,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidOperationMemoryErrorInjection)==0x558,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBctMemoryErrorInjection)==0x55C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserStatus)==0x600,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserLockingControl)==0x604,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserChannelChainControl)==0x608,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserDeviceChainControl)==0x60C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserNonInterleaveChainControl)==0x610,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobDescManagerLockControl)==0x614,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobDescManagerCommand)==0x618,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap310NfidJbmEobm310)==0x620,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap6332NfidJbmEobm6332)==0x624,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap9564NfidJbmEobm9564)==0x628,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap12796NfidJbmEobm12796)==0x62C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit310NfidJbmEobmW1s310)==0x640,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit6332NfidJbmEobmW1s6332)==0x644,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit9564NfidJbmEobmW1s9564)==0x648,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit12796NfidJbmEobmW1s12796)==0x64C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit310NfidJbmEobmW1c310)==0x660,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit6332NfidJbmEobmW1c6332)==0x664,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit9564NfidJbmEobmW1c9564)==0x668,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit12796NfidJbmEobmW1c12796)==0x66C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryReservationInformation)==0x680,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBackgroundReadExceptionalStateCfg)==0x6A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap310NfidJbmChebm310)==0x6B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap6332NfidJbmChebm6332)==0x6B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap9564NfidJbmChebm9564)==0x6B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap12796NfidJbmChebm12796)==0x6BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortCfg)==0x760,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw0NfidTrpDw0)==0x764,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw1NfidTrpDw1)==0x768,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw2NfidTrpDw2)==0x76C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw3NfidTrpDw3)==0x770,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortValidBitmap)==0x7C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortTypeBitmap)==0x7C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortStrengthBitmap)==0x7C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw0)==0x800,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw1)==0x804,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw2)==0x808,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw3)==0x80C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw4)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw5)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0NandDataDw0NfidLjp0NdDataDw0)==0x838,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0NandDataDw1NfidLjp0NdDataDw1)==0x83C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw0)==0x880,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw1)==0x884,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw2)==0x888,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw3)==0x88C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw4)==0x890,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw5)==0x89C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1NandDataDw0NfidLjp1NdDataDw0)==0x8B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1NandDataDw1NfidLjp1NdDataDw1)==0x8BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw0)==0x900,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw1)==0x904,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw2)==0x908,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw3)==0x90C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw4)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw5)==0x91C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2NandDataDw0NfidLjp2NdDataDw0)==0x938,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2NandDataDw1NfidLjp2NdDataDw1)==0x93C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw0)==0x980,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw1)==0x984,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw2)==0x988,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw3)==0x98C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw4)==0x990,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw5)==0x99C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3NandDataDw0NfidLjp3NdDataDw0)==0x9B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3NandDataDw1NfidLjp3NdDataDw1)==0x9BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw0)==0xA00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw1)==0xA04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw2)==0xA08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw3)==0xA0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw4)==0xA10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw5)==0xA1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4NandDataDw0NfidLjp4NdDataDw0)==0xA38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4NandDataDw1NfidLjp4NdDataDw1)==0xA3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw0)==0xA80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw1)==0xA84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw2)==0xA88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw3)==0xA8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw4)==0xA90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw5)==0xA9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5NandDataDw0NfidLjp5NdDataDw0)==0xAB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5NandDataDw1NfidLjp5NdDataDw1)==0xABC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw0)==0xB00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw1)==0xB04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw2)==0xB08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw3)==0xB0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw4)==0xB10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw5)==0xB1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6NandDataDw0NfidLjp6NdDataDw0)==0xB38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6NandDataDw1NfidLjp6NdDataDw1)==0xB3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw0)==0xB80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw1)==0xB84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw2)==0xB88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw3)==0xB8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw4)==0xB90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw5)==0xB9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7NandDataDw0NfidLjp7NdDataDw0)==0xBB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7NandDataDw1NfidLjp7NdDataDw1)==0xBBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw0)==0xC00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw1)==0xC04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw2)==0xC08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw3)==0xC0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw4)==0xC10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw5)==0xC1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8NandDataDw0NfidLjp8NdDataDw0)==0xC38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8NandDataDw1NfidLjp8NdDataDw1)==0xC3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw0)==0xC80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw1)==0xC84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw2)==0xC88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw3)==0xC8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw4)==0xC90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw5)==0xC9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9NandDataDw0NfidLjp9NdDataDw0)==0xCB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9NandDataDw1NfidLjp9NdDataDw1)==0xCBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw0)==0xD00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw1)==0xD04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw2)==0xD08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw3)==0xD0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw4)==0xD10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw5)==0xD1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10NandDataDw0NfidLjp10NdDataDw0)==0xD38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10NandDataDw1NfidLjp10NdDataDw1)==0xD3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw0)==0xD80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw1)==0xD84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw2)==0xD88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw3)==0xD8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw4)==0xD90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw5)==0xD9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11NandDataDw0NfidLjp11NdDataDw0)==0xDB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11NandDataDw1NfidLjp11NdDataDw1)==0xDBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw0)==0xE00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw1)==0xE04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw2)==0xE08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw3)==0xE0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw4)==0xE10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw5)==0xE1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12NandDataDw0NfidLjp12NdDataDw0)==0xE38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12NandDataDw1NfidLjp12NdDataDw1)==0xE3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw0)==0xE80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw1)==0xE84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw2)==0xE88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw3)==0xE8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw4)==0xE90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw5)==0xE9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13NandDataDw0NfidLjp13NdDataDw0)==0xEB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13NandDataDw1NfidLjp13NdDataDw1)==0xEBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw0)==0xF00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw1)==0xF04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw2)==0xF08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw3)==0xF0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw4)==0xF10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw5)==0xF1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14NandDataDw0NfidLjp14NdDataDw0)==0xF38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14NandDataDw1NfidLjp14NdDataDw1)==0xF3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw0)==0xF80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw1)==0xF84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw2)==0xF88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw3)==0xF8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw4)==0xF90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw5)==0xF9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15NandDataDw0NfidLjp15NdDataDw0)==0xFB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15NandDataDw1NfidLjp15NdDataDw1)==0xFBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidModuleId)==0xE000,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Nfid_t rNfid[16]; ///< 0x17400000
extern volatile Nfid_t rNfidFpp[16]; ///< 0xF7400000
