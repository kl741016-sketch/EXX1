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
//! @brief NFID_CH0 Registers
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
        uint32_t NFID_USEQ_TSK_GEN_DATA0     :8;      ///<BIT [7:0] nfid_useq_tsk_gen_data0
        uint32_t NFID_USEQ_TSK_GEN_DATA1     :8;      ///<BIT [15:8] nfid_useq_tsk_gen_data1
        uint32_t NFID_USEQ_TSK_GEN_DATA2     :8;      ///<BIT [23:16] nfid_useq_tsk_gen_data2
        uint32_t NFID_USEQ_TSK_GEN_DATA3     :8;      ///<BIT [31:24] nfid_useq_tsk_gen_data3
    } b;
} NfidGenericDataSelection0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_EBRD_0      :13;     ///<BIT [12:0] nfid_ece_op_ptr_ebrd_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_EBRA_0      :13;     ///<BIT [28:16] nfid_ece_op_ptr_ebra_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidEbrEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_CADDR_0       :16;     ///<BIT [15:0] nfid_useq_tsk_caddr_0
        uint32_t NFID_USEQ_TSK_CADDR_1       :16;     ///<BIT [31:16] nfid_useq_tsk_caddr_1
    } b;
} NfidUseqTskCaddr01_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_ERES_0      :13;     ///<BIT [12:0] nfid_ece_op_ptr_eres_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_ESUS_0      :13;     ///<BIT [28:16] nfid_ece_op_ptr_esus_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidEsEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_DRES_0      :13;     ///<BIT [12:0] nfid_ece_op_ptr_dres_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_DSUS_0      :13;     ///<BIT [28:16] nfid_ece_op_ptr_dsus_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidDisEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_MPC_STT_FULL_0     :1;      ///<BIT [0] nfid_ljp_mpc_stt_full_0
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t NFID_LJP_MPS_STT_EMPTY_0    :1;      ///<BIT [8] nfid_ljp_mps_stt_empty_0
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t NFID_LJP_MPS_INTR_0         :1;      ///<BIT [16] nfid_ljp_mps_intr_0
        uint32_t NFID_LJP_MPS_INTR_MSK_0     :1;      ///<BIT [17] nfid_ljp_mps_intr_msk_0
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NfidManualPhaseControlForLjp0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_PWT0          :20;     ///<BIT [19:0] nfid_useq_phs_pwt0
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} NfidPhaseWaitTime0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LUN_MAP0               :13;     ///<BIT [12:0] nfid_lun_map0
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} NfidLunMap0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_CE_MAP_TBL0_16     :8;      ///<BIT [7:0] nfid_tsm_ce_map_tbl0_16
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} NfidCeMapTbl016_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_PRES_0      :13;     ///<BIT [12:0] nfid_ece_op_ptr_pres_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_PSUS_0      :13;     ///<BIT [28:16] nfid_ece_op_ptr_psus_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidPsEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_RAIV1         :16;     ///<BIT [15:0] nfid_useq_tsk_raiv1
        uint32_t NFID_USEQ_TSK_RAIV2         :16;     ///<BIT [31:16] nfid_useq_tsk_raiv2
    } b;
} NfidUseqTskRai1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_CRD_0       :13;     ///<BIT [12:0] nfid_ece_op_ptr_crd_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_CRA_0       :13;     ///<BIT [28:16] nfid_ece_op_ptr_cra_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidCrEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PTR_IPRD_0      :13;     ///<BIT [12:0] nfid_ece_op_ptr_iprd_0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ECE_OP_PTR_IPRA_0      :13;     ///<BIT [28:16] nfid_ece_op_ptr_ipra_0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidIprEepTblEntry0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t NFID_TRP_CFG_D2SEL_LJM0     :2;      ///<BIT [9:8] nfid_trp_cfg_d2sel_ljm0
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t NFID_TRP_CFG_D3SEL_LJM0     :2;      ///<BIT [13:12] nfid_trp_cfg_d3sel_ljm0
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t NFID_TRP_CFG_D2SEL_LJM1     :2;      ///<BIT [25:24] nfid_trp_cfg_d2sel_ljm1
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] rsvd_26_27
        uint32_t NFID_TRP_CFG_D3SEL_LJM1     :2;      ///<BIT [29:28] nfid_trp_cfg_d3sel_ljm1
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NfidTracePortDwsSelForLjm0And1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DLL_DELAY_TEST_LUN0    :10;     ///<BIT [9:0] nfid_dll_delay_test_lun0
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t NFID_DLL_DELAY_TEST_LUN1    :10;     ///<BIT [25:16] nfid_dll_delay_test_lun1
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} DllBypassDelayForLun01_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_CE_MAP_TBL0_0      :8;      ///<BIT [7:0] nfid_tsm_ce_map_tbl0_0
        uint32_t NFID_TSM_CE_MAP_TBL0_1      :8;      ///<BIT [15:8] nfid_tsm_ce_map_tbl0_1
        uint32_t NFID_TSM_CE_MAP_TBL0_2      :8;      ///<BIT [23:16] nfid_tsm_ce_map_tbl0_2
        uint32_t NFID_TSM_CE_MAP_TBL0_3      :8;      ///<BIT [31:24] nfid_tsm_ce_map_tbl0_3
    } b;
} NfidCeMapTbl003_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CMD_FMM0           :1;      ///<BIT [0] nfid_ljp_cmd_fmm0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidRegisterTriggeredManualPhaseModeLjp0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_STATIC_CLK_GATING_EN   :1;      ///<BIT [0] nfid_static_clk_gating_en
        uint32_t NFID_DYNAMIC_CLK_GATING_EN  :1;      ///<BIT [1] nfid_dynamic_clk_gating_en
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] rsvd_2_7
        uint32_t NFID_TOP_CTRL_RST           :1;      ///<BIT [8] nfid_top_ctrl_rst
        uint32_t RSVD_9_16                   :8;      ///<BIT [16:9] rsvd_9_16
        uint32_t NFID_BCT_MEM_WTSEL          :2;      ///<BIT [18:17] nfid_bct_mem_wtsel
        uint32_t NFID_BCT_MEM_RTSEL          :2;      ///<BIT [20:19] nfid_bct_mem_rtsel
        uint32_t NFID_OP_MEM_WTSEL           :2;      ///<BIT [22:21] nfid_op_mem_wtsel
        uint32_t NFID_OP_MEM_RTSEL           :2;      ///<BIT [24:23] nfid_op_mem_rtsel
        uint32_t NFID_JOB_MEM_WTSEL          :2;      ///<BIT [26:25] nfid_job_mem_wtsel
        uint32_t NFID_JOB_MEM_RTSEL          :2;      ///<BIT [28:27] nfid_job_mem_rtsel
        uint32_t NFID_SRAM_DSLP              :1;      ///<BIT [29] nfid_sram_dslp
        uint32_t NFID_SRAM_SLP               :1;      ///<BIT [30] nfid_sram_slp
        uint32_t NFID_SRAM_SD                :1;      ///<BIT [31] nfid_sram_sd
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
        uint32_t NFID_LJP_CFG_ABM_SAO        :1;      ///<BIT [1] nfid_ljp_cfg_abm_sao
        uint32_t NFID_LJP_CFG_ABM_PAO        :1;      ///<BIT [2] nfid_ljp_cfg_abm_pao
        uint32_t NFID_LJP_CFG_ARQ_PJP        :1;      ///<BIT [3] nfid_ljp_cfg_arq_pjp
        uint32_t NFID_LJP_CFG_ARQ_EJP        :1;      ///<BIT [4] nfid_ljp_cfg_arq_ejp
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} NfidAbortCfg_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJS_RWJ_AWT_PG         :3;      ///<BIT [2:0] nfid_ljs_rwj_awt_pg
        uint32_t NFID_LJS_RWJ_AWT_RD         :3;      ///<BIT [5:3] nfid_ljs_rwj_awt_rd
        uint32_t NFID_LJS_HLJ_AWT_LOW        :3;      ///<BIT [8:6] nfid_ljs_hlj_awt_low
        uint32_t NFID_LJS_HLJ_AWT_HI         :3;      ///<BIT [11:9] nfid_ljs_hlj_awt_hi
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NfidLjsArbitrationWeights_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJS_CFG                :1;      ///<BIT [0] nfid_ljs_cfg
        uint32_t NFID_LJS_CFG_PBS_INQM       :1;      ///<BIT [1] nfid_ljs_cfg_pbs_inqm
        uint32_t NFID_LJS_CFG_ARB_OPT        :1;      ///<BIT [2] nfid_ljs_cfg_arb_opt
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} NfidLjsCfg_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t NFID_ASE_OP_PTR_VLS         :13;     ///<BIT [28:16] nfid_ase_op_ptr_vls
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NfidAseVolumeSelectPointer_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ASE_OP_CFG_VLS_EN      :1;      ///<BIT [0] nfid_ase_op_cfg_vls_en
        uint32_t NFID_ASE_OP_CFG_VLS_TYPE    :1;      ///<BIT [1] nfid_ase_op_cfg_vls_type
        uint32_t NFID_ASE_OP_CFG_LRS         :1;      ///<BIT [2] nfid_ase_op_cfg_lrs
        uint32_t NFID_ASE_OP_CFG_VLS_DRS_DIS :1;      ///<BIT [3] nfid_ase_op_cfg_vls_drs_dis
        uint32_t NFID_ASE_OP_PTR_LRS         :13;     ///<BIT [16:4] nfid_ase_op_ptr_lrs
        uint32_t NFID_VOL_LUN_TBL_RST        :1;      ///<BIT [17] nfid_vol_lun_tbl_rst
        uint32_t NFID_ASE_OP_PTR_DRS         :13;     ///<BIT [30:18] nfid_ase_op_ptr_drs
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} NfidAseConfigAndRstPointerSetting_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_RSP_TML             :13;     ///<BIT [12:0] nfid_nd_rsp_tml
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} NfidStatusTimeout_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_CLK_UNIT          :11;     ///<BIT [10:0] nfid_useq_clk_unit
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} NfidClkUnit_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_PCR_RWT            :4;      ///<BIT [3:0] nfid_ljp_pcr_rwt
        uint32_t NFID_LJP_PCR_RTML           :10;     ///<BIT [13:4] nfid_ljp_pcr_rtml
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} NfidLjpPcr_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_PWT_ADJ_R_UNIT :2;      ///<BIT [1:0] nfid_useq_phs_pwt_adj_r_unit
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t NFID_USEQ_PHS_PWT_ADJ_NR_UNIT :1;      ///<BIT [4] nfid_useq_phs_pwt_adj_nr_unit
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} NfidUseqPhsPwtAdjUnit_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_PHS_CPW_CFG_DAM   :1;      ///<BIT [0] nfid_useq_phs_cpw_cfg_dam
        uint32_t NFID_USEQ_PHS_CPW_CFG_DRP   :4;      ///<BIT [4:1] nfid_useq_phs_cpw_cfg_drp
        uint32_t NFID_USEQ_PHS_CPW_MIN_POT   :4;      ///<BIT [8:5] nfid_useq_phs_cpw_min_pot
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} NfidCpwSetting_t;

/// @brief 0x138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_IDS_ADJ       :2;      ///<BIT [1:0] nfid_useq_tsk_ids_adj
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidUseqTskIdsAdj_t;

/// @brief 0x148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CFG_ERH_LAE        :2;      ///<BIT [1:0] nfid_ljp_cfg_erh_lae
        uint32_t NFID_LJP_CFG_ERH_MME        :1;      ///<BIT [2] nfid_ljp_cfg_erh_mme
        uint32_t NFID_LJP_CFG_ERH_PAE        :1;      ///<BIT [3] nfid_ljp_cfg_erh_pae
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NfidLjpErrorHandling_t;

/// @brief 0x1F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_BCT_TGL_SDRD_EDGE_SEL :1;      ///<BIT [0] nfid_useq_bct_tgl_sdrd_edge_sel
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t NFID_USEQ_BCT_LGCY_SDRD_EDGE_SEL :1;      ///<BIT [16] nfid_useq_bct_lgcy_sdrd_edge_sel
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} NfidSdrEdgeSel_t;

/// @brief 0x1FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_NUM_DEV             :4;      ///<BIT [3:0] nfid_nd_num_dev
        uint32_t NFID_ND_NUM_VOL             :4;      ///<BIT [7:4] nfid_nd_num_vol
        uint32_t NFID_ND_NUM_LUN             :4;      ///<BIT [11:8] nfid_nd_num_lun
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NfidDeviceSettings_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LJP_CFG_TCS            :1;      ///<BIT [0] nfid_ljp_cfg_tcs
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidDeviceChainCfg_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DTM_ALLOCATE_INTVAL    :8;      ///<BIT [7:0] nfid_dtm_allocate_intval
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t NFID_LJS_INQUIRY_INTVAL     :8;      ///<BIT [23:16] nfid_ljs_inquiry_intval
        uint32_t NFID_LJS_CFG_PBS_INQ_LMT    :8;      ///<BIT [31:24] nfid_ljs_cfg_pbs_inq_lmt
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
        uint32_t NFID_ECE_OP_MNS_ESUS        :8;      ///<BIT [7:0] nfid_ece_op_mns_esus
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] rsvd_8_11
        uint32_t NFID_ECE_OP_TML_CFG_ESUS    :1;      ///<BIT [12] nfid_ece_op_tml_cfg_esus
        uint32_t NFID_ECE_OP_CFG_ESUS_CR     :1;      ///<BIT [13] nfid_ece_op_cfg_esus_cr
        uint32_t NFID_ECE_OP_CFG_ESUS_PS     :1;      ///<BIT [14] nfid_ece_op_cfg_esus_ps
        uint32_t NFID_ECE_OP_CFG_ESUS_IPR    :1;      ///<BIT [15] nfid_ece_op_cfg_esus_ipr
        uint32_t NFID_ECE_OP_MNS_PSUS        :6;      ///<BIT [21:16] nfid_ece_op_mns_psus
        uint32_t RSVD_22_27                  :6;      ///<BIT [27:22] rsvd_22_27
        uint32_t NFID_ECE_OP_TML_CFG_PSUS    :1;      ///<BIT [28] nfid_ece_op_tml_cfg_psus
        uint32_t NFID_ECE_OP_CFG_PSUS_CR     :1;      ///<BIT [29] nfid_ece_op_cfg_psus_cr
        uint32_t NFID_ECE_OP_CFG_PSUS_IPR    :1;      ///<BIT [30] nfid_ece_op_cfg_psus_ipr
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} NfidSuspendExceptionalStateCfg_t;

/// @brief 0x2D0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_PWT_ADJ_ESUS    :16;     ///<BIT [15:0] nfid_ece_op_pwt_adj_esus
        uint32_t NFID_ECE_OP_PWT_ADJ_PSUS    :12;     ///<BIT [27:16] nfid_ece_op_pwt_adj_psus
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} NfidSuspendExceptionalStatePwtAdjustment_t;

/// @brief 0x2D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_MWT_ESUS        :15;     ///<BIT [14:0] nfid_ece_op_mwt_esus
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t NFID_ECE_OP_MWT_PSUS        :14;     ///<BIT [29:16] nfid_ece_op_mwt_psus
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NfidSuspendExceptionalStateMinWaitTime_t;

/// @brief 0x2D8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_ESUS        :24;     ///<BIT [23:0] nfid_ece_op_tml_esus
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} NfidEraseSuspendExceptionalStateAccumulationTime_t;

/// @brief 0x2DC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_PSUS        :24;     ///<BIT [23:0] nfid_ece_op_tml_psus
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} NfidProgramSuspendExceptionalStateAccumulationTime_t;

/// @brief 0x2E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_DSD_ESUS        :16;     ///<BIT [15:0] nfid_ece_op_dsd_esus
        uint32_t NFID_ECE_OP_DSD_PSUS        :16;     ///<BIT [31:16] nfid_ece_op_dsd_psus
    } b;
} NfidSuspendExceptionalStateDesiredDurationTime_t;

/// @brief 0x2E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_CRD         :16;     ///<BIT [15:0] nfid_ece_op_tml_crd
        uint32_t NFID_ECE_OP_CFG_CR_LIE      :1;      ///<BIT [16] nfid_ece_op_cfg_cr_lie
        uint32_t NFID_ECE_OP_CFG_CR_ITC_EN   :1;      ///<BIT [17] nfid_ece_op_cfg_cr_itc_en
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} NfidCrExceptionalStateCfg_t;

/// @brief 0x2E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_IPR         :16;     ///<BIT [15:0] nfid_ece_op_tml_ipr
        uint32_t NFID_ECE_OP_NUM_IPR         :3;      ///<BIT [18:16] nfid_ece_op_num_ipr
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t NFID_ECE_OP_CFG_IPR_AEOP_EN :1;      ///<BIT [20] nfid_ece_op_cfg_ipr_aeop_en
        uint32_t NFID_ECE_OP_CFG_IPR_DEOP_EN :1;      ///<BIT [21] nfid_ece_op_cfg_ipr_deop_en
        uint32_t NFID_ECE_OP_CFG_IPR_PRI_DIS :1;      ///<BIT [22] nfid_ece_op_cfg_ipr_pri_dis
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t NFID_ECE_OP_CFG_IPR_REQ_TML :4;      ///<BIT [27:24] nfid_ece_op_cfg_ipr_req_tml
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} NfidIprExceptionalStateCfg_t;

/// @brief 0x2EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_TML_DSUS        :16;     ///<BIT [15:0] nfid_ece_op_tml_dsus
        uint32_t NFID_ECE_OP_CFG_DSUS_IPR    :1;      ///<BIT [16] nfid_ece_op_cfg_dsus_ipr
        uint32_t NFID_ECE_OP_CFG_DSUS_CR     :1;      ///<BIT [17] nfid_ece_op_cfg_dsus_cr
        uint32_t NFID_ECE_OP_CFG_DSUS_ITC_EN :1;      ///<BIT [18] nfid_ece_op_cfg_dsus_itc_en
        uint32_t NFID_ECE_OP_CFG_DSUS_LIE    :1;      ///<BIT [19] nfid_ece_op_cfg_dsus_lie
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} NfidDsusExceptionalStateCfg_t;

/// @brief 0x2F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_USEQ_TSK_RAIL          :5;      ///<BIT [4:0] nfid_useq_tsk_rail
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t NFID_USEQ_TSK_RAIR          :5;      ///<BIT [12:8] nfid_useq_tsk_rair
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_USEQ_TSK_RAIV0         :16;     ///<BIT [31:16] nfid_useq_tsk_raiv0
    } b;
} NfidUseqTskRai0_t;

/// @brief 0x400
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_SYNC_EN             :1;      ///<BIT [0] nfid_np_sync_en
        uint32_t NFID_NP_SYNC_RST            :1;      ///<BIT [1] nfid_np_sync_rst
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t NFID_NP_WRLD_RST_CFG        :1;      ///<BIT [4] nfid_np_wrld_rst_cfg
        uint32_t NFID_ZD                     :1;      ///<BIT [5] nfid_zd
        uint32_t NFID_NP_ZD_EN               :1;      ///<BIT [6] nfid_np_zd_en
        uint32_t NFID_NP_VREF_INT_EN         :1;      ///<BIT [7] nfid_np_vref_int_en
        uint32_t NFID_NP_ASYNC_MODE_EN       :1;      ///<BIT [8] nfid_np_async_mode_en
        uint32_t RSVD_9_14                   :6;      ///<BIT [14:9] rsvd_9_14
        uint32_t NFID_NP_DSERMODE            :1;      ///<BIT [15] nfid_np_dsermode
        uint32_t NFID_NP_PWRDWN              :1;      ///<BIT [16] nfid_np_pwrdwn
        uint32_t RSVD_17_23                  :7;      ///<BIT [23:17] rsvd_17_23
        uint32_t NFID_HW_PHY_DIS             :1;      ///<BIT [24] nfid_hw_phy_dis
        uint32_t NFID_HW_PHY_RDRST_WT        :3;      ///<BIT [27:25] nfid_hw_phy_rdrst_wt
        uint32_t NFID_HW_PHY_ODT_DIS         :1;      ///<BIT [28] nfid_hw_phy_odt_dis
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} NdphyInitializationCtrlAndSetting_t;

/// @brief 0x404
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_WRST_SEL            :2;      ///<BIT [1:0] nfid_np_wrst_sel
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NdphyWrstSelForAllChannels_t;

/// @brief 0x408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ASYNC_DLY_CTRL         :8;      ///<BIT [7:0] nfid_async_dly_ctrl
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} FlashInterfaceDataLatchTimingControl_t;

/// @brief 0x40C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DLL_BYPASS_EN          :1;      ///<BIT [0] nfid_dll_bypass_en
        uint32_t NFID_DLL_RST                :1;      ///<BIT [1] nfid_dll_rst
        uint32_t NFID_DLL_UPDATE_EN          :1;      ///<BIT [2] nfid_dll_update_en
        uint32_t NFID_DLL_TEST_EN            :1;      ///<BIT [3] nfid_dll_test_en
        uint32_t NFID_DLL_AUTO_UPDATE_EN     :1;      ///<BIT [4] nfid_dll_auto_update_en
        uint32_t NFID_DLL_GAIN2X             :2;      ///<BIT [6:5] nfid_dll_gain2x
        uint32_t NFID_DLL_FAST_LOCK          :1;      ///<BIT [7] nfid_dll_fast_lock
        uint32_t NFID_DLL_PHSEL1             :6;      ///<BIT [13:8] nfid_dll_phsel1
        uint32_t NFID_DLL_PHSEL0             :6;      ///<BIT [19:14] nfid_dll_phsel0
        uint32_t NFID_DLL_LOCK               :1;      ///<BIT [20] nfid_dll_lock
        uint32_t NFID_DLL_DELAY_OUT          :10;     ///<BIT [30:21] nfid_dll_delay_out
        uint32_t NFID_DLL_CLK_TEST           :1;      ///<BIT [31] nfid_dll_clk_test
    } b;
} DllControlRegister_t;

/// @brief 0x430
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ0_DLY_SEL            :4;      ///<BIT [3:0] nfid_dq0_dly_sel
        uint32_t NFID_DQ1_DLY_SEL            :4;      ///<BIT [7:4] nfid_dq1_dly_sel
        uint32_t NFID_DQ2_DLY_SEL            :4;      ///<BIT [11:8] nfid_dq2_dly_sel
        uint32_t NFID_DQ3_DLY_SEL            :4;      ///<BIT [15:12] nfid_dq3_dly_sel
        uint32_t NFID_DQ4_DLY_SEL            :4;      ///<BIT [19:16] nfid_dq4_dly_sel
        uint32_t NFID_DQ5_DLY_SEL            :4;      ///<BIT [23:20] nfid_dq5_dly_sel
        uint32_t NFID_DQ6_DLY_SEL            :4;      ///<BIT [27:24] nfid_dq6_dly_sel
        uint32_t NFID_DQ7_DLY_SEL            :4;      ///<BIT [31:28] nfid_dq7_dly_sel
    } b;
} DqDlySelBit7To0_t;

/// @brief 0x434
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_DLY_SEL             :4;      ///<BIT [3:0] nfid_qs_dly_sel
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DqsOutputPathDelaySelect_t;

/// @brief 0x438
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ0_RD_DLY_SEL         :4;      ///<BIT [3:0] nfid_dq0_rd_dly_sel
        uint32_t NFID_DQ1_RD_DLY_SEL         :4;      ///<BIT [7:4] nfid_dq1_rd_dly_sel
        uint32_t NFID_DQ2_RD_DLY_SEL         :4;      ///<BIT [11:8] nfid_dq2_rd_dly_sel
        uint32_t NFID_DQ3_RD_DLY_SEL         :4;      ///<BIT [15:12] nfid_dq3_rd_dly_sel
        uint32_t NFID_DQ4_RD_DLY_SEL         :4;      ///<BIT [19:16] nfid_dq4_rd_dly_sel
        uint32_t NFID_DQ5_RD_DLY_SEL         :4;      ///<BIT [23:20] nfid_dq5_rd_dly_sel
        uint32_t NFID_DQ6_RD_DLY_SEL         :4;      ///<BIT [27:24] nfid_dq6_rd_dly_sel
        uint32_t NFID_DQ7_RD_DLY_SEL         :4;      ///<BIT [31:28] nfid_dq7_rd_dly_sel
    } b;
} DqRdDlySelBit7To0_t;

/// @brief 0x43C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_RD_DLY_SEL          :4;      ///<BIT [3:0] nfid_qs_rd_dly_sel
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NfidQsRdDlySel_t;

/// @brief 0x440
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_DQ_DC_TUNE             :3;      ///<BIT [2:0] nfid_dq_dc_tune
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_QSN_DC_TUNE            :3;      ///<BIT [6:4] nfid_qsn_dc_tune
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_QSP_DC_TUNE            :3;      ///<BIT [10:8] nfid_qsp_dc_tune
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_DQ_DEEMPHASIS_EN       :1;      ///<BIT [12] nfid_dq_deemphasis_en
        uint32_t NFID_QS_DEEMPHASIS_EN       :1;      ///<BIT [13] nfid_qs_deemphasis_en
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} DqQsDcTuneDeemphasisEn_t;

/// @brief 0x444
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_QS_VREF_SEL            :2;      ///<BIT [1:0] nfid_qs_vref_sel
        uint32_t NFID_D_DRV_SEL              :4;      ///<BIT [5:2] nfid_d_drv_sel
        uint32_t NFID_D_DRV_SEL_DEEMPHASIS   :2;      ///<BIT [7:6] nfid_d_drv_sel_deemphasis
        uint32_t NFID_QS_T_PU                :1;      ///<BIT [8] nfid_qs_t_pu
        uint32_t NFID_QS_T_PD                :1;      ///<BIT [9] nfid_qs_t_pd
        uint32_t NFID_QS_C_PU                :1;      ///<BIT [10] nfid_qs_c_pu
        uint32_t NFID_QS_C_PD                :1;      ///<BIT [11] nfid_qs_c_pd
        uint32_t NFID_DQ_PU                  :8;      ///<BIT [19:12] nfid_dq_pu
        uint32_t NFID_DQ_PD                  :8;      ///<BIT [27:20] nfid_dq_pd
        uint32_t NFID_DQ_VREF_SEL            :2;      ///<BIT [29:28] nfid_dq_vref_sel
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DqQsPuPdDrvSelDrvSelDeemphasisVrefSel_t;

/// @brief 0x448
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_D_ODT_SEL              :3;      ///<BIT [2:0] nfid_d_odt_sel
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] rsvd_3_15
        uint32_t NFID_ODT_DLY_CTRL           :4;      ///<BIT [19:16] nfid_odt_dly_ctrl
        uint32_t NFID_DIS_PUPD_ODT1          :1;      ///<BIT [20] nfid_dis_pupd_odt1
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DataSubPhyOdtSetting_t;

/// @brief 0x44C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_D_RCVEP                :3;      ///<BIT [2:0] nfid_d_rcvep
        uint32_t NFID_D_RCVEN                :3;      ///<BIT [5:3] nfid_d_rcven
        uint32_t NFID_DQ_RECEN               :1;      ///<BIT [6] nfid_dq_recen
        uint32_t NFID_QS_T_RECEN             :1;      ///<BIT [7] nfid_qs_t_recen
        uint32_t NFID_QS_C_RECEN             :1;      ///<BIT [8] nfid_qs_c_recen
        uint32_t NFID_D_MODE                 :1;      ///<BIT [9] nfid_d_mode
        uint32_t NFID_D_RESERVE              :6;      ///<BIT [15:10] nfid_d_reserve
        uint32_t NFID_DQ_RCVTYPE             :1;      ///<BIT [16] nfid_dq_rcvtype
        uint32_t NFID_QS_RCVTYPE             :1;      ///<BIT [17] nfid_qs_rcvtype
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} DataSubPhyReceiveSetting_t;

/// @brief 0x454
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_AD0_DLY_SEL            :4;      ///<BIT [3:0] nfid_ad0_dly_sel
        uint32_t NFID_AD_DLY_SEL             :4;      ///<BIT [7:4] nfid_ad_dly_sel
        uint32_t NFID_AD0_RD_DLY_SEL         :4;      ///<BIT [11:8] nfid_ad0_rd_dly_sel
        uint32_t NFID_AD_RD_DLY_SEL          :4;      ///<BIT [15:12] nfid_ad_rd_dly_sel
        uint32_t NFID_C_DC_TUNE              :3;      ///<BIT [18:16] nfid_c_dc_tune
        uint32_t NFID_C_DEEMPHASIS_EN        :1;      ///<BIT [19] nfid_c_deemphasis_en
        uint32_t NFID_C_DRV_SEL              :4;      ///<BIT [23:20] nfid_c_drv_sel
        uint32_t NFID_C_DRV_SEL_DEEMPHASIS   :2;      ///<BIT [25:24] nfid_c_drv_sel_deemphasis
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} CmdSubphyControlSetting_t;

/// @brief 0x458
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_PD                   :6;      ///<BIT [5:0] nfid_c_pd
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t NFID_C_PU                   :6;      ///<BIT [13:8] nfid_c_pu
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t NFID_C_VREF_SEL             :2;      ///<BIT [25:24] nfid_c_vref_sel
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} CmdSubphyPuPdVRefSel_t;

/// @brief 0x45C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_RCVEN                :3;      ///<BIT [2:0] nfid_c_rcven
        uint32_t NFID_C_RCVEP                :3;      ///<BIT [5:3] nfid_c_rcvep
        uint32_t NFID_C_RECEN                :1;      ///<BIT [6] nfid_c_recen
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_C_RESERVE              :6;      ///<BIT [13:8] nfid_c_reserve
        uint32_t NFID_C_MODE                 :1;      ///<BIT [14] nfid_c_mode
        uint32_t NFID_C_DDRMODE              :1;      ///<BIT [15] nfid_c_ddrmode
        uint32_t NFID_C_RCVTYPE              :1;      ///<BIT [16] nfid_c_rcvtype
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} CmdSubphyReceiveSetting_t;

/// @brief 0x464
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_ODT_SEL              :3;      ///<BIT [2:0] nfid_c_odt_sel
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} CmdSubPhyOdtSetting_t;

/// @brief 0x468
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_C_RCK_SEL              :4;      ///<BIT [3:0] nfid_c_rck_sel
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} CkReadFifoReadPointerSelect_t;

/// @brief 0x46C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_RE_DLY_SEL             :4;      ///<BIT [3:0] nfid_re_dly_sel
        uint32_t NFID_RE_RD_DLY_SEL          :4;      ///<BIT [7:4] nfid_re_rd_dly_sel
        uint32_t NFID_RE_T_DC_TUNE           :3;      ///<BIT [10:8] nfid_re_t_dc_tune
        uint32_t NFID_RE_C_DC_TUNE           :3;      ///<BIT [13:11] nfid_re_c_dc_tune
        uint32_t NFID_RE_DEEMPHASIS_EN       :1;      ///<BIT [14] nfid_re_deemphasis_en
        uint32_t NFID_RE_DRV_SEL             :4;      ///<BIT [18:15] nfid_re_drv_sel
        uint32_t NFID_RE_DRV_SEL_DEEMPHASIS  :2;      ///<BIT [20:19] nfid_re_drv_sel_deemphasis
        uint32_t NFID_RE_T_PU                :1;      ///<BIT [21] nfid_re_t_pu
        uint32_t NFID_RE_T_PD                :1;      ///<BIT [22] nfid_re_t_pd
        uint32_t NFID_RE_C_PU                :1;      ///<BIT [23] nfid_re_c_pu
        uint32_t NFID_RE_C_PD                :1;      ///<BIT [24] nfid_re_c_pd
        uint32_t NFID_RE_ODT_SEL             :3;      ///<BIT [27:25] nfid_re_odt_sel
        uint32_t NFID_RE_VREF_SEL            :2;      ///<BIT [29:28] nfid_re_vref_sel
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} ReSubphyControlAndSetting_t;

/// @brief 0x470
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_RE_T_RECEN             :1;      ///<BIT [0] nfid_re_t_recen
        uint32_t NFID_RE_C_RECEN             :1;      ///<BIT [1] nfid_re_c_recen
        uint32_t NFID_RE_RCVEN               :3;      ///<BIT [4:2] nfid_re_rcven
        uint32_t NFID_RE_RCVEP               :3;      ///<BIT [7:5] nfid_re_rcvep
        uint32_t NFID_RE_MODE                :1;      ///<BIT [8] nfid_re_mode
        uint32_t NFID_RE_UBAL                :1;      ///<BIT [9] nfid_re_ubal
        uint32_t NFID_RE_RESERVE             :8;      ///<BIT [17:10] nfid_re_reserve
        uint32_t NFID_RE_DDRMODE             :1;      ///<BIT [18] nfid_re_ddrmode
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t NFID_RE_RCVTYPE             :1;      ///<BIT [20] nfid_re_rcvtype
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} ReSubphyReceiveSetting_t;

/// @brief 0x478
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_RCVTYPE             :1;      ///<BIT [0] nfid_we_rcvtype
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t NFID_WE_VREF_SEL            :2;      ///<BIT [5:4] nfid_we_vref_sel
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] rsvd_6_31
    } b;
} WeReceiveSettings_t;

/// @brief 0x47C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_DRV_SEL             :4;      ///<BIT [3:0] nfid_we_drv_sel
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} NdphyWeDrvSel_t;

/// @brief 0x480
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_WE_P_PU                :1;      ///<BIT [0] nfid_we_p_pu
        uint32_t NFID_WE_P_PD                :1;      ///<BIT [1] nfid_we_p_pd
        uint32_t NFID_WE_N_PU                :1;      ///<BIT [2] nfid_we_n_pu
        uint32_t NFID_WE_N_PD                :1;      ///<BIT [3] nfid_we_n_pd
        uint32_t NFID_WE_DLY_SEL             :4;      ///<BIT [7:4] nfid_we_dly_sel
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} NdphyWePuPdDlySel_t;

/// @brief 0x484
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NO_RE_C                :1;      ///<BIT [0] nfid_no_re_c
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t NFID_NO_DQS_C               :1;      ///<BIT [16] nfid_no_dqs_c
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} DqsCAndReCPinDisable_t;

/// @brief 0x488
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_ZPR                 :5;      ///<BIT [4:0] nfid_np_zpr
        uint32_t NFID_NP_ZNR                 :5;      ///<BIT [9:5] nfid_np_znr
        uint32_t NFID_NP_ZPN_ODT             :4;      ///<BIT [13:10] nfid_np_zpn_odt
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} NdphyZprZnrZpnOdt_t;

/// @brief 0x48C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_CAL_ZP                 :5;      ///<BIT [4:0] nfid_cal_zp
        uint32_t NFID_CAL_ZN                 :5;      ///<BIT [9:5] nfid_cal_zn
        uint32_t NFID_CAL_ZPN_ODT            :4;      ///<BIT [13:10] nfid_cal_zpn_odt
        uint32_t NFID_CAL_EN                 :1;      ///<BIT [14] nfid_cal_en
        uint32_t NFID_CAL_N_PB               :1;      ///<BIT [15] nfid_cal_n_pb
        uint32_t NFID_CAL_ODT                :1;      ///<BIT [16] nfid_cal_odt
        uint32_t NFID_REXT120_SEL            :1;      ///<BIT [17] nfid_rext120_sel
        uint32_t NFID_REXT150_SEL            :1;      ///<BIT [18] nfid_rext150_sel
        uint32_t NFID_VDDO12_EN_CORE         :1;      ///<BIT [19] nfid_vddo12_en_core
        uint32_t NFID_CAL_INC                :1;      ///<BIT [20] nfid_cal_inc
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} NdphyCalSubphySetting_t;

/// @brief 0x490
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NP_VDAC_POWERUP        :1;      ///<BIT [0] nfid_np_vdac_powerup
        uint32_t NFID_NP_VDAC_TSPT_SEL       :2;      ///<BIT [2:1] nfid_np_vdac_tspt_sel
        uint32_t NFID_NP_VDAC_VREF_CTRL      :7;      ///<BIT [9:3] nfid_np_vdac_vref_ctrl
        uint32_t NFID_NP_VDAC_REFBUFF_BYP    :1;      ///<BIT [10] nfid_np_vdac_refbuff_byp
        uint32_t NFID_NP_VDAC_REFBUFF_TRI    :1;      ///<BIT [11] nfid_np_vdac_refbuff_tri
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} NdphyVdacControl_t;

/// @brief 0x498
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_RPTR_DLY_CFG       :5;      ///<BIT [4:0] nfid_tsm_rptr_dly_cfg
        uint32_t RSVD_5                      :1;      ///<BIT [5] rsvd_5
        uint32_t NFID_TSM_SDR_RE_DLY_CFG     :3;      ///<BIT [8:6] nfid_tsm_sdr_re_dly_cfg
        uint32_t NFID_PHY_QS_GATE_DLY_CTRL   :7;      ///<BIT [15:9] nfid_phy_qs_gate_dly_ctrl
        uint32_t NFID_TSM_QS_GATE_DLY_CFG    :7;      ///<BIT [22:16] nfid_tsm_qs_gate_dly_cfg
        uint32_t NFID_TSM_QS_GATE_EDGE_CFG   :2;      ///<BIT [24:23] nfid_tsm_qs_gate_edge_cfg
        uint32_t NFID_TSM_QS_GATE_EN         :1;      ///<BIT [25] nfid_tsm_qs_gate_en
        uint32_t NFID_TSM_CLE_ALE_SRC        :1;      ///<BIT [26] nfid_tsm_cle_ale_src
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} NfidTaskManagerCfg_t;

/// @brief 0x49C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_WRM_CYC_P          :3;      ///<BIT [2:0] nfid_tsm_wrm_cyc_p
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_TSM_WRM_CYC_R          :3;      ///<BIT [6:4] nfid_tsm_wrm_cyc_r
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] rsvd_7_15
        uint32_t NFID_TSM_WRM_CYC_DQS_MSK_DIS :1;      ///<BIT [16] nfid_tsm_wrm_cyc_dqs_msk_dis
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} WarmupCycleCfg_t;

/// @brief 0x4A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_MIO_CTRL_ME         :1;      ///<BIT [0] nfid_nd_mio_ctrl_me
        uint32_t RSVD_1                      :1;      ///<BIT [1] rsvd_1
        uint32_t NFID_ND_MIO_CTRL_CLE        :1;      ///<BIT [2] nfid_nd_mio_ctrl_cle
        uint32_t NFID_ND_MIO_CTRL_ALE        :1;      ///<BIT [3] nfid_nd_mio_ctrl_ale
        uint32_t NFID_ND_MIO_CTRL_WP         :1;      ///<BIT [4] nfid_nd_mio_ctrl_wp
        uint32_t NFID_ND_MIO_CTRL_WE         :1;      ///<BIT [5] nfid_nd_mio_ctrl_we
        uint32_t RSVD_6                      :1;      ///<BIT [6] rsvd_6
        uint32_t NFID_ND_MIO_CTRL_RE         :2;      ///<BIT [8:7] nfid_nd_mio_ctrl_re
        uint32_t NFID_ND_MIO_CTRL_DQS        :2;      ///<BIT [10:9] nfid_nd_mio_ctrl_dqs
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_ND_MIO_CTRL_DOE        :1;      ///<BIT [12] nfid_nd_mio_ctrl_doe
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t NFID_ND_MIO_CTRL_CE         :8;      ///<BIT [23:16] nfid_nd_mio_ctrl_ce
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} ManualIoCtrlRegister_t;

/// @brief 0x4A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ND_MIO_DATA            :8;      ///<BIT [7:0] nfid_nd_mio_data
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} ManualIoModeDataRegister_t;

/// @brief 0x4A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_MTC_WPTR           :3;      ///<BIT [2:0] nfid_tsm_mtc_wptr
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t NFID_TSM_MTC_RPTR           :3;      ///<BIT [6:4] nfid_tsm_mtc_rptr
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t NFID_TSM_MTS_WPTR           :3;      ///<BIT [10:8] nfid_tsm_mts_wptr
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_TSM_MTS_RPTR           :3;      ///<BIT [14:12] nfid_tsm_mts_rptr
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t NFID_TSM_MTC_ACNT           :2;      ///<BIT [17:16] nfid_tsm_mtc_acnt
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] rsvd_18_19
        uint32_t NFID_TSM_MTC_VCNT           :2;      ///<BIT [21:20] nfid_tsm_mtc_vcnt
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t NFID_TSM_MTS_ACNT           :2;      ///<BIT [25:24] nfid_tsm_mts_acnt
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] rsvd_26_27
        uint32_t NFID_TSM_MTS_VCNT           :2;      ///<BIT [29:28] nfid_tsm_mts_vcnt
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} ManualTaskFifoPointerAndAvailibilityCount_t;

/// @brief 0x4AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TSM_MTS_INTR           :1;      ///<BIT [0] nfid_tsm_mts_intr
        uint32_t NFID_TSM_MTS_INTR_MSK       :1;      ///<BIT [1] nfid_tsm_mts_intr_msk
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidTsmMtsIntr_t;

/// @brief 0x4E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_NDPHY_LPBK_EN          :1;      ///<BIT [0] nfid_ndphy_lpbk_en
        uint32_t NFID_LBT_SIG_SEL            :1;      ///<BIT [1] nfid_lbt_sig_sel
        uint32_t RSVD_2                      :1;      ///<BIT [2] rsvd_2
        uint32_t NFID_LBT_CHN_SEL            :4;      ///<BIT [6:3] nfid_lbt_chn_sel
        uint32_t NFID_LOOPBACK_MODE_SEL      :1;      ///<BIT [7] nfid_loopback_mode_sel
        uint32_t NFID_LOOPBACK_RESET_DONE    :1;      ///<BIT [8] nfid_loopback_reset_done
        uint32_t NFID_LOOPBACK_CE_4_8_SEL    :1;      ///<BIT [9] nfid_loopback_ce_4_8_sel
        uint32_t NFID_LOOPBACK_DDRMODE_D     :1;      ///<BIT [10] nfid_loopback_ddrmode_d
        uint32_t NFID_FORCE_ODT_EN_D         :1;      ///<BIT [11] nfid_force_odt_en_d
        uint32_t NFID_LOOPBACK_CE_DIS        :1;      ///<BIT [12] nfid_loopback_ce_dis
        uint32_t NFID_LOOPBACK_DDRMODE_C     :1;      ///<BIT [13] nfid_loopback_ddrmode_c
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t NFID_LBT_CNT                :16;     ///<BIT [31:16] nfid_lbt_cnt
    } b;
} NdphyLoopbackCfg1_t;

/// @brief 0x4E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LBT_SEED               :16;     ///<BIT [15:0] nfid_lbt_seed
        uint32_t NFID_LBT_SEED_DATA_MSB      :16;     ///<BIT [31:16] nfid_lbt_seed_data_msb
    } b;
} NdphyLoopbackCfg2_t;

/// @brief 0x4E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LBT_DLY_DQ             :4;      ///<BIT [3:0] nfid_lbt_dly_dq
        uint32_t NFID_LBT_DLY_CMD            :4;      ///<BIT [7:4] nfid_lbt_dly_cmd
        uint32_t NFID_LBT_DLY_RDQ_SEL        :3;      ///<BIT [10:8] nfid_lbt_dly_rdq_sel
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t NFID_LBT_RDQ_INIT           :3;      ///<BIT [14:12] nfid_lbt_rdq_init
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t NFID_LBT_DLY_RAD_SEL        :3;      ///<BIT [18:16] nfid_lbt_dly_rad_sel
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t NFID_LBT_RAD_INIT           :3;      ///<BIT [22:20] nfid_lbt_rad_init
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t NFID_LBT_DLY_CMP            :3;      ///<BIT [26:24] nfid_lbt_dly_cmp
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} NdphyLoopbackCfg3_t;

/// @brief 0x4EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LBT_TST_FINISH         :1;      ///<BIT [0] nfid_lbt_tst_finish
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] rsvd_1_15
        uint32_t NFID_LBT_TST_FAIL           :1;      ///<BIT [16] nfid_lbt_tst_fail
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} NdphyLoopbackStatus1_t;

/// @brief 0x4F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LBT_TST_STAT_DQ_0      :1;      ///<BIT [0] nfid_lbt_tst_stat_dq_0
        uint32_t NFID_LBT_TST_STAT_DQ_1      :1;      ///<BIT [1] nfid_lbt_tst_stat_dq_1
        uint32_t NFID_LBT_TST_STAT_DQ_2      :1;      ///<BIT [2] nfid_lbt_tst_stat_dq_2
        uint32_t NFID_LBT_TST_STAT_DQ_3      :1;      ///<BIT [3] nfid_lbt_tst_stat_dq_3
        uint32_t NFID_LBT_TST_STAT_DQ_4      :1;      ///<BIT [4] nfid_lbt_tst_stat_dq_4
        uint32_t NFID_LBT_TST_STAT_DQ_5      :1;      ///<BIT [5] nfid_lbt_tst_stat_dq_5
        uint32_t NFID_LBT_TST_STAT_DQ_6      :1;      ///<BIT [6] nfid_lbt_tst_stat_dq_6
        uint32_t NFID_LBT_TST_STAT_DQ_7      :1;      ///<BIT [7] nfid_lbt_tst_stat_dq_7
        uint32_t RSVD_8_16                   :9;      ///<BIT [16:8] rsvd_8_16
        uint32_t NFID_LBT_TST_STAT_WP        :1;      ///<BIT [17] nfid_lbt_tst_stat_wp
        uint32_t NFID_LBT_TST_STAT_WE        :1;      ///<BIT [18] nfid_lbt_tst_stat_we
        uint32_t NFID_LBT_TST_STAT_RE        :1;      ///<BIT [19] nfid_lbt_tst_stat_re
        uint32_t RSVD_20                     :1;      ///<BIT [20] rsvd_20
        uint32_t NFID_LBT_TST_STAT_ALE       :1;      ///<BIT [21] nfid_lbt_tst_stat_ale
        uint32_t NFID_LBT_TST_STAT_CE_0      :1;      ///<BIT [22] nfid_lbt_tst_stat_ce_0
        uint32_t NFID_LBT_TST_STAT_CE_1      :1;      ///<BIT [23] nfid_lbt_tst_stat_ce_1
        uint32_t NFID_LBT_TST_STAT_CE_2      :1;      ///<BIT [24] nfid_lbt_tst_stat_ce_2
        uint32_t NFID_LBT_TST_STAT_CE_3      :1;      ///<BIT [25] nfid_lbt_tst_stat_ce_3
        uint32_t NFID_LBT_TST_STAT_CE_4      :1;      ///<BIT [26] nfid_lbt_tst_stat_ce_4
        uint32_t NFID_LBT_TST_STAT_CE_5      :1;      ///<BIT [27] nfid_lbt_tst_stat_ce_5
        uint32_t NFID_LBT_TST_STAT_CE_6      :1;      ///<BIT [28] nfid_lbt_tst_stat_ce_6
        uint32_t NFID_LBT_TST_STAT_CE_7      :1;      ///<BIT [29] nfid_lbt_tst_stat_ce_7
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NdphyLoopbackStatus2_t;

/// @brief 0x4F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LBT_TST_DQ_DLY         :4;      ///<BIT [3:0] nfid_lbt_tst_dq_dly
        uint32_t NFID_LBT_TST_CMD_DLY        :4;      ///<BIT [7:4] nfid_lbt_tst_cmd_dly
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} NdphyLoopbackStatus3_t;

/// @brief 0x4F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BAE_OP_CFG             :1;      ///<BIT [0] nfid_bae_op_cfg
        uint32_t NFID_BASE_OP_IN_RESUME_PTR  :4;      ///<BIT [4:1] nfid_base_op_in_resume_ptr
        uint32_t NFID_BASE_OP_IN_PAUSE_PTR   :4;      ///<BIT [8:5] nfid_base_op_in_pause_ptr
        uint32_t NFID_BASE_OP_OUT_RESUME_PTR :4;      ///<BIT [12:9] nfid_base_op_out_resume_ptr
        uint32_t NFID_BAE_OP_OUT_PAUSE_PTR   :4;      ///<BIT [16:13] nfid_bae_op_out_pause_ptr
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} BusAnomalyEventBctPointerAndCfg_t;

/// @brief 0x4FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TM_BAE_BUF_SIZE        :3;      ///<BIT [2:0] nfid_tm_bae_buf_size
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} TaskManagerBusAnomalyBufferSize_t;

/// @brief 0x550
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BCT_MEM_CTRL_IERR      :1;      ///<BIT [0] nfid_bct_mem_ctrl_ierr
        uint32_t NFID_OP_MEM_CTRL_IERR       :1;      ///<BIT [1] nfid_op_mem_ctrl_ierr
        uint32_t NFID_JOB_MEM_CTRL_IERR      :1;      ///<BIT [2] nfid_job_mem_ctrl_ierr
        uint32_t NFID_BCT_MEM_CTRL_LOCK      :1;      ///<BIT [3] nfid_bct_mem_ctrl_lock
        uint32_t NFID_OP_MEM_CTRL_LOCK       :1;      ///<BIT [4] nfid_op_mem_ctrl_lock
        uint32_t NFID_JOB_MEM_CTRL_LOCK      :1;      ///<BIT [5] nfid_job_mem_ctrl_lock
        uint32_t NFID_BCT_MEM_CFG_1BE_EN     :1;      ///<BIT [6] nfid_bct_mem_cfg_1be_en
        uint32_t NFID_OP_MEM_CFG_1BE_EN      :1;      ///<BIT [7] nfid_op_mem_cfg_1be_en
        uint32_t NFID_JOB_MEM_CFG_1BE_EN     :1;      ///<BIT [8] nfid_job_mem_cfg_1be_en
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} NfidMemoryCtrl_t;

/// @brief 0x554
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JOB_MEM_CTRL_FERR      :1;      ///<BIT [0] nfid_job_mem_ctrl_ferr
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidJobMemoryErrorInjection_t;

/// @brief 0x558
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_OP_MEM_CTRL_FERR       :1;      ///<BIT [0] nfid_op_mem_ctrl_ferr
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidOperationMemoryErrorInjection_t;

/// @brief 0x55C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_BCT_MEM_CTRL_FERR      :1;      ///<BIT [0] nfid_bct_mem_ctrl_ferr
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidBctMemoryErrorInjection_t;

/// @brief 0x600
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_STT                 :1;      ///<BIT [0] nfid_pp_stt
        uint32_t NFID_PP_INTR_MSK            :1;      ///<BIT [1] nfid_pp_intr_msk
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidPhaseProcesserStatus_t;

/// @brief 0x604
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_PP_CTRL_LOCK           :1;      ///<BIT [0] nfid_pp_ctrl_lock
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidPhaseProcesserLockingControl_t;

/// @brief 0x614
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JDM_CTRL_FET_LOCK      :1;      ///<BIT [0] nfid_jdm_ctrl_fet_lock
        uint32_t NFID_JDM_CTRL_STT_LOCK      :1;      ///<BIT [1] nfid_jdm_ctrl_stt_lock
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidJobDescManagerLockControl_t;

/// @brief 0x618
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JBM_CMD                :1;      ///<BIT [0] nfid_jbm_cmd
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidJobDescManagerCommand_t;

/// @brief 0x680
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_JBM_STT                :1;      ///<BIT [0] nfid_jbm_stt
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t NFID_JBM_ERSV_JOB_IDX       :7;      ///<BIT [14:8] nfid_jbm_ersv_job_idx
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} NfidJobMemoryReservationInformation_t;

/// @brief 0x69C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_MWT_SEL_ESUS_THR :8;      ///<BIT [7:0] nfid_ece_op_mwt_sel_esus_thr
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t NFID_ECE_OP_MWT_ESUS_1      :15;     ///<BIT [30:16] nfid_ece_op_mwt_esus_1
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} NfidEraseSuspendMinWaitCfg_t;

/// @brief 0x6A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_MWT_SEL_PSUS_THR :6;      ///<BIT [5:0] nfid_ece_op_mwt_sel_psus_thr
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] rsvd_6_15
        uint32_t NFID_ECE_OP_MWT_PSUS_1      :14;     ///<BIT [29:16] nfid_ece_op_mwt_psus_1
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} NfidProgramSuspendMinWaitCfg_t;

/// @brief 0x6A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_ECE_OP_CFG_EBR_ITC_EN  :1;      ///<BIT [0] nfid_ece_op_cfg_ebr_itc_en
        uint32_t NFID_ECE_OP_CFG_PBR_ITC_EN  :1;      ///<BIT [1] nfid_ece_op_cfg_pbr_itc_en
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} NfidBackgroundReadExceptionalStateCfg_t;

/// @brief 0x760
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_TRP_CFG_LJM_SEL        :3;      ///<BIT [2:0] nfid_trp_cfg_ljm_sel
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t NFID_TRP_CFG_D0SEL          :2;      ///<BIT [9:8] nfid_trp_cfg_d0sel
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t NFID_TRP_CFG_D1SEL          :2;      ///<BIT [13:12] nfid_trp_cfg_d1sel
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t NFID_TRP_CFG_D2SEL          :2;      ///<BIT [17:16] nfid_trp_cfg_d2sel
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] rsvd_18_19
        uint32_t NFID_TRP_CFG_D3SEL          :2;      ///<BIT [21:20] nfid_trp_cfg_d3sel
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} NfidTracePortCfg_t;

/// @brief 0x7C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_LUN_ABORT_VLD_BMAP     :16;     ///<BIT [15:0] nfid_lun_abort_vld_bmap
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
        uint32_t NFID_LUN_ABORT_TYPE_BMAP    :16;     ///<BIT [31:16] nfid_lun_abort_type_bmap
    } b;
} NfidLunAbortTypeBitmap_t;

/// @brief 0x7CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_SDR_TGL_MODE_ALGNMT    :1;      ///<BIT [0] nfid_sdr_tgl_mode_algnmt
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidSdrToggleModeDqAlignment_t;

/// @brief 0xFFFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NFID_MODULE_ID              :1;      ///<BIT [0] nfid_module_id
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} NfidModuleId_t;

typedef struct
{
    NfidMemoryTimingAndClkGatingCtrl_t nfidMemoryTimingAndClkGatingCtrl;    // 0x0 : NFID Memory Timing and Clk Gating Ctrl
    uint32_t nfidNdLbmBm031;                                                // 0x4 : NFID_ND_LBM_BM_0_31
    uint32_t nfidNdLbmBm3263;                                               // 0x8 : NFID_ND_LBM_BM_32_63
    NfidJobMemoryEntry_t nfidJobMemoryEntry;                                // 0xC : NFID job memory entry
    NfidAbortCfg_t nfidAbortCfg;                                            // 0x10 : NFID Abort Configuration
    NfidLjsArbitrationWeights_t nfidLjsArbitrationWeights;                  // 0x14 : NFID LJS Arbitration weights
    NfidLjsCfg_t nfidLjsCfg;                                                // 0x18 : NFID LJS CFG
    NfidAseVolumeSelectPointer_t nfidAseVolumeSelectPointer;                // 0x1C : NFID ASE Volume Select Pointer
    NfidAseConfigAndRstPointerSetting_t nfidAseConfigAndRstPointerSetting;  // 0x20 : NFID ASE Config and RST Pointer setting
    NfidStatusTimeout_t nfidStatusTimeout;                                  // 0x24 : NFID Status Timeout
    NfidClkUnit_t nfidClkUnit;                                              // 0x28 : NFID CLK Unit
    NfidLjpPcr_t nfidLjpPcr;                                                // 0x2C : NFID_LJP_PCR
    NfidUseqPhsPwtAdjUnit_t nfidUseqPhsPwtAdjUnit;                          // 0x30 : NFID_USEQ_PHS_PWT_ADJ_UNIT
    NfidCpwSetting_t nfidCpwSetting;                                        // 0x34 : NFID CPW Setting
    NfidPhaseWaitTime0_t nfidPhaseWaitTime0[64];                            // 0x38 : NFID Phase Wait Time 0
    NfidUseqTskIdsAdj_t nfidUseqTskIdsAdj;                                  // 0x138 : NFID_USEQ_TSK_IDS_ADJ
    uint8_t rsvd13c[12];                                                    // 0x13C : rsvd_13c / rsvd_13c
    NfidLjpErrorHandling_t nfidLjpErrorHandling;                            // 0x148 : NFID LJP Error Handling
    NfidRegisterTriggeredManualPhaseModeLjp0_t nfidRegisterTriggeredManualPhaseModeLjp0[16];// 0x14C : NFID Register Triggered Manual Phase Mode LJP0
    uint8_t rsvd18c[48];                                                    // 0x18C : rsvd_18c / rsvd_18c
    NfidGenericDataSelection0_t nfidGenericDataSelection0[8];               // 0x1BC : NFID Generic Data Selection0
    uint8_t rsvd1dc[20];                                                    // 0x1DC : rsvd_1dc / rsvd_1dc
    NfidSdrEdgeSel_t nfidSdrEdgeSel;                                        // 0x1F0 : NFID SDR Edge Sel
    uint32_t nfidManualTaskCommandNfidTsmMtcData;                           // 0x1F4 : NFID Manual Task Command
    uint32_t nfidManualTaskStatusNfidTsmMtsData;                            // 0x1F8 : NFID Manual Task Status
    NfidDeviceSettings_t nfidDeviceSettings;                                // 0x1FC : NFID Device settings
    NfidDeviceChainCfg_t nfidDeviceChainCfg;                                // 0x200 : NFID Device Chain CFG
    NfidBdsRequestInterval_t nfidBdsRequestInterval;                        // 0x204 : NFID BDS Request Interval
    NfidCrEepTblEntry0_t nfidCrEepTblEntry0;                                // 0x208 : NFID CR EEP TBL Entry 0
    NfidPsEepTblEntry0_t nfidPsEepTblEntry0;                                // 0x20C : NFID PS EEP TBL Entry 0
    NfidEsEepTblEntry0_t nfidEsEepTblEntry0;                                // 0x210 : NFID ES EEP TBL Entry 0
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry0;                              // 0x214 : NFID EBR EEP TBL Entry 0
    NfidDisEepTblEntry0_t nfidDisEepTblEntry0;                              // 0x218 : NFID DIS EEP TBL Entry 0
    NfidIprEepTblEntry0_t nfidIprEepTblEntry0;                              // 0x21C : NFID IPR EEP TBL Entry 0
    NfidCrEepTblEntry0_t nfidCrEepTblEntry1;                                // 0x220 : NFID CR EEP TBL Entry 1
    NfidPsEepTblEntry0_t nfidPsEepTblEntry1;                                // 0x224 : NFID PS EEP TBL Entry 1
    NfidEsEepTblEntry0_t nfidEsEepTblEntry1;                                // 0x228 : NFID ES EEP TBL Entry 1
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry1;                              // 0x22C : NFID EBR EEP TBL Entry 1
    NfidDisEepTblEntry0_t nfidDisEepTblEntry1;                              // 0x230 : NFID DIS EEP TBL Entry 1
    NfidIprEepTblEntry0_t nfidIprEepTblEntry1;                              // 0x234 : NFID IPR EEP TBL Entry 1
    NfidCrEepTblEntry0_t nfidCrEepTblEntry2;                                // 0x238 : NFID CR EEP TBL Entry 2
    NfidPsEepTblEntry0_t nfidPsEepTblEntry2;                                // 0x23C : NFID PS EEP TBL Entry 2
    NfidEsEepTblEntry0_t nfidEsEepTblEntry2;                                // 0x240 : NFID ES EEP TBL Entry 2
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry2;                              // 0x244 : NFID EBR EEP TBL Entry 2
    NfidDisEepTblEntry0_t nfidDisEepTblEntry2;                              // 0x248 : NFID DIS EEP TBL Entry 2
    NfidIprEepTblEntry0_t nfidIprEepTblEntry2;                              // 0x24C : NFID IPR EEP TBL Entry 2
    NfidCrEepTblEntry0_t nfidCrEepTblEntry3;                                // 0x250 : NFID CR EEP TBL Entry 3
    NfidPsEepTblEntry0_t nfidPsEepTblEntry3;                                // 0x254 : NFID PS EEP TBL Entry 3
    NfidEsEepTblEntry0_t nfidEsEepTblEntry3;                                // 0x258 : NFID ES EEP TBL Entry 3
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry3;                              // 0x25C : NFID EBR EEP TBL Entry 3
    NfidDisEepTblEntry0_t nfidDisEepTblEntry3;                              // 0x260 : NFID DIS EEP TBL Entry 3
    NfidIprEepTblEntry0_t nfidIprEepTblEntry3;                              // 0x264 : NFID IPR EEP TBL Entry 3
    NfidCrEepTblEntry0_t nfidCrEepTblEntry4;                                // 0x268 : NFID CR EEP TBL Entry 4
    NfidPsEepTblEntry0_t nfidPsEepTblEntry4;                                // 0x26C : NFID PS EEP TBL Entry 4
    NfidEsEepTblEntry0_t nfidEsEepTblEntry4;                                // 0x270 : NFID ES EEP TBL Entry 4
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry4;                              // 0x274 : NFID EBR EEP TBL Entry 4
    NfidDisEepTblEntry0_t nfidDisEepTblEntry4;                              // 0x278 : NFID DIS EEP TBL Entry 4
    NfidIprEepTblEntry0_t nfidIprEepTblEntry4;                              // 0x27C : NFID IPR EEP TBL Entry 4
    NfidCrEepTblEntry0_t nfidCrEepTblEntry5;                                // 0x280 : NFID CR EEP TBL Entry 5
    NfidPsEepTblEntry0_t nfidPsEepTblEntry5;                                // 0x284 : NFID PS EEP TBL Entry 5
    NfidEsEepTblEntry0_t nfidEsEepTblEntry5;                                // 0x288 : NFID ES EEP TBL Entry 5
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry5;                              // 0x28C : NFID EBR EEP TBL Entry 5
    NfidDisEepTblEntry0_t nfidDisEepTblEntry5;                              // 0x290 : NFID DIS EEP TBL Entry 5
    NfidIprEepTblEntry0_t nfidIprEepTblEntry5;                              // 0x294 : NFID IPR EEP TBL Entry 5
    NfidCrEepTblEntry0_t nfidCrEepTblEntry6;                                // 0x298 : NFID CR EEP TBL Entry 6
    NfidPsEepTblEntry0_t nfidPsEepTblEntry6;                                // 0x29C : NFID PS EEP TBL Entry 6
    NfidEsEepTblEntry0_t nfidEsEepTblEntry6;                                // 0x2A0 : NFID ES EEP TBL Entry 6
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry6;                              // 0x2A4 : NFID EBR EEP TBL Entry 6
    NfidDisEepTblEntry0_t nfidDisEepTblEntry6;                              // 0x2A8 : NFID DIS EEP TBL Entry 6
    NfidIprEepTblEntry0_t nfidIprEepTblEntry6;                              // 0x2AC : NFID IPR EEP TBL Entry 6
    NfidCrEepTblEntry0_t nfidCrEepTblEntry7;                                // 0x2B0 : NFID CR EEP TBL Entry 7
    NfidPsEepTblEntry0_t nfidPsEepTblEntry7;                                // 0x2B4 : NFID PS EEP TBL Entry 7
    NfidEsEepTblEntry0_t nfidEsEepTblEntry7;                                // 0x2B8 : NFID ES EEP TBL Entry 7
    NfidEbrEepTblEntry0_t nfidEbrEepTblEntry7;                              // 0x2BC : NFID EBR EEP TBL Entry 7
    NfidDisEepTblEntry0_t nfidDisEepTblEntry7;                              // 0x2C0 : NFID DIS EEP TBL Entry 7
    NfidIprEepTblEntry0_t nfidIprEepTblEntry7;                              // 0x2C4 : NFID IPR EEP TBL Entry 7
    NfidBurstLimitCfg_t nfidBurstLimitCfg;                                  // 0x2C8 : NFID_2C8_REG / NFID Burst Limit CFG
    NfidSuspendExceptionalStateCfg_t nfidSuspendExceptionalStateCfg;        // 0x2CC : NFID Suspend Exceptional State CFG
    NfidSuspendExceptionalStatePwtAdjustment_t nfidSuspendExceptionalStatePwtAdjustment;// 0x2D0 : NFID Suspend Exceptional State PWT Adjustment
    NfidSuspendExceptionalStateMinWaitTime_t nfidSuspendExceptionalStateMinWaitTime;// 0x2D4 : NFID Suspend Exceptional State Min Wait Time
    NfidEraseSuspendExceptionalStateAccumulationTime_t nfidEraseSuspendExceptionalStateAccumulationTime;// 0x2D8 : NFID Erase Suspend Exceptional State Accumulation Time
    NfidProgramSuspendExceptionalStateAccumulationTime_t nfidProgramSuspendExceptionalStateAccumulationTime;// 0x2DC : NFID Program Suspend Exceptional State Accumulation Time
    NfidSuspendExceptionalStateDesiredDurationTime_t nfidSuspendExceptionalStateDesiredDurationTime;// 0x2E0 : NFID Suspend Exceptional State Desired duration Time
    NfidCrExceptionalStateCfg_t nfidCrExceptionalStateCfg;                  // 0x2E4 : NFID CR Exceptional State CFG
    NfidIprExceptionalStateCfg_t nfidIprExceptionalStateCfg;                // 0x2E8 : NFID IPR Exceptional State CFG
    NfidDsusExceptionalStateCfg_t nfidDsusExceptionalStateCfg;              // 0x2EC : NFID DSUS Exceptional State CFG
    uint8_t rsvd2f0[8];                                                     // 0x2F0 : rsvd_2f0 / rsvd_2f0
    NfidUseqTskRai0_t nfidUseqTskRai0;                                      // 0x2F8 : NFID_USEQ_TSK_RAI0
    NfidUseqTskRai1_t nfidUseqTskRai1[3];                                   // 0x2FC : NFID_USEQ_TSK_RAI1
    NfidUseqTskCaddr01_t nfidUseqTskCaddr01[4];                             // 0x308 : NFID_USEQ_TSK_CADDR_0_1
    uint32_t nfidManualPhaseDataLjp0NfidLjpMpcData0;                        // 0x318 : NFID Manual Phase Data LJP 0
    uint32_t nfidManualPhaseStatusLjp0NfidLjpMpsData0;                      // 0x31C : NFID Manual Phase STATUS LJP 0
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp0;          // 0x320 : NFID Manual Phase Control for LJP 0
    uint32_t nfidManualPhaseDataLjp1NfidLjpMpcData1;                        // 0x324 : NFID Manual Phase Data LJP 1
    uint32_t nfidManualPhaseStatusLjp1NfidLjpMpsData1;                      // 0x328 : NFID Manual Phase STATUS LJP 1
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp1;          // 0x32C : NFID Manual Phase Control for LJP 1
    uint32_t nfidManualPhaseDataLjp2NfidLjpMpcData2;                        // 0x330 : NFID Manual Phase Data LJP 2
    uint32_t nfidManualPhaseStatusLjp2NfidLjpMpsData2;                      // 0x334 : NFID Manual Phase STATUS LJP 2
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp2;          // 0x338 : NFID Manual Phase Control for LJP 2
    uint32_t nfidManualPhaseDataLjp3NfidLjpMpcData3;                        // 0x33C : NFID Manual Phase Data LJP 3
    uint32_t nfidManualPhaseStatusLjp3NfidLjpMpsData3;                      // 0x340 : NFID Manual Phase STATUS LJP 3
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp3;          // 0x344 : NFID Manual Phase Control for LJP 3
    uint32_t nfidManualPhaseDataLjp4NfidLjpMpcData4;                        // 0x348 : NFID Manual Phase Data LJP 4
    uint32_t nfidManualPhaseStatusLjp4NfidLjpMpsData4;                      // 0x34C : NFID Manual Phase STATUS LJP 4
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp4;          // 0x350 : NFID Manual Phase Control for LJP 4
    uint32_t nfidManualPhaseDataLjp5NfidLjpMpcData5;                        // 0x354 : NFID Manual Phase Data LJP 5
    uint32_t nfidManualPhaseStatusLjp5NfidLjpMpsData5;                      // 0x358 : NFID Manual Phase STATUS LJP 5
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp5;          // 0x35C : NFID Manual Phase Control for LJP 5
    uint32_t nfidManualPhaseDataLjp6NfidLjpMpcData6;                        // 0x360 : NFID Manual Phase Data LJP 6
    uint32_t nfidManualPhaseStatusLjp6NfidLjpMpsData6;                      // 0x364 : NFID Manual Phase STATUS LJP 6
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp6;          // 0x368 : NFID Manual Phase Control for LJP 6
    uint32_t nfidManualPhaseDataLjp7NfidLjpMpcData7;                        // 0x36C : NFID Manual Phase Data LJP 7
    uint32_t nfidManualPhaseStatusLjp7NfidLjpMpsData7;                      // 0x370 : NFID Manual Phase STATUS LJP 7
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp7;          // 0x374 : NFID Manual Phase Control for LJP 7
    uint32_t nfidManualPhaseDataLjp8NfidLjpMpcData8;                        // 0x378 : NFID Manual Phase Data LJP 8
    uint32_t nfidManualPhaseStatusLjp8NfidLjpMpsData8;                      // 0x37C : NFID Manual Phase STATUS LJP 8
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp8;          // 0x380 : NFID Manual Phase Control for LJP 8
    uint32_t nfidManualPhaseDataLjp9NfidLjpMpcData9;                        // 0x384 : NFID Manual Phase Data LJP 9
    uint32_t nfidManualPhaseStatusLjp9NfidLjpMpsData9;                      // 0x388 : NFID Manual Phase STATUS LJP 9
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp9;          // 0x38C : NFID Manual Phase Control for LJP 9
    uint32_t nfidManualPhaseDataLjp10NfidLjpMpcData10;                      // 0x390 : NFID Manual Phase Data LJP 10
    uint32_t nfidManualPhaseStatusLjp10NfidLjpMpsData10;                    // 0x394 : NFID Manual Phase STATUS LJP 10
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp10;         // 0x398 : NFID Manual Phase Control for LJP 10
    uint32_t nfidManualPhaseDataLjp11NfidLjpMpcData11;                      // 0x39C : NFID Manual Phase Data LJP 11
    uint32_t nfidManualPhaseStatusLjp11NfidLjpMpsData11;                    // 0x3A0 : NFID Manual Phase STATUS LJP 11
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp11;         // 0x3A4 : NFID Manual Phase Control for LJP 11
    uint32_t nfidManualPhaseDataLjp12NfidLjpMpcData12;                      // 0x3A8 : NFID Manual Phase Data LJP 12
    uint32_t nfidManualPhaseStatusLjp12NfidLjpMpsData12;                    // 0x3AC : NFID Manual Phase STATUS LJP 12
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp12;         // 0x3B0 : NFID Manual Phase Control for LJP 12
    uint32_t nfidManualPhaseDataLjp13NfidLjpMpcData13;                      // 0x3B4 : NFID Manual Phase Data LJP 13
    uint32_t nfidManualPhaseStatusLjp13NfidLjpMpsData13;                    // 0x3B8 : NFID Manual Phase STATUS LJP 13
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp13;         // 0x3BC : NFID Manual Phase Control for LJP 13
    uint32_t nfidManualPhaseDataLjp14NfidLjpMpcData14;                      // 0x3C0 : NFID Manual Phase Data LJP 14
    uint32_t nfidManualPhaseStatusLjp14NfidLjpMpsData14;                    // 0x3C4 : NFID Manual Phase STATUS LJP 14
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp14;         // 0x3C8 : NFID Manual Phase Control for LJP 14
    uint32_t nfidManualPhaseDataLjp15NfidLjpMpcData15;                      // 0x3CC : NFID Manual Phase Data LJP 15
    uint32_t nfidManualPhaseStatusLjp15NfidLjpMpsData15;                    // 0x3D0 : NFID Manual Phase STATUS LJP 15
    NfidManualPhaseControlForLjp0_t nfidManualPhaseControlForLjp15;         // 0x3D4 : NFID Manual Phase Control for LJP 15
    uint8_t rsvd3d8[40];                                                    // 0x3D8 : rsvd_3d8 / rsvd_3d8
    NdphyInitializationCtrlAndSetting_t ndphyInitializationCtrlAndSetting;  // 0x400 : NDPHY Initialization Ctrl and Setting
    NdphyWrstSelForAllChannels_t ndphyWrstSelForAllChannels;                // 0x404 : NDPHY WRST_SEL for all channels
    FlashInterfaceDataLatchTimingControl_t flashInterfaceDataLatchTimingControl;// 0x408 : Flash Interface Data Latch Timing Control
    DllControlRegister_t dllControlRegister;                                // 0x40C : DLL Control Register
    DllBypassDelayForLun01_t dllBypassDelayForLun01[8];                     // 0x410 : DLL bypass delay for LUN 0_1
    DqDlySelBit7To0_t dqDlySelBit7To0;                                      // 0x430 : DQ_DLY_SEL bit 7 to 0
    DqsOutputPathDelaySelect_t dqsOutputPathDelaySelect;                    // 0x434 : DQS Output Path Delay Select
    DqRdDlySelBit7To0_t dqRdDlySelBit7To0;                                  // 0x438 : DQ_RD_DLY_SEL bit 7 to 0
    NfidQsRdDlySel_t nfidQsRdDlySel;                                        // 0x43C : NFID_QS_RD_DLY_SEL
    DqQsDcTuneDeemphasisEn_t dqQsDcTuneDeemphasisEn;                        // 0x440 : DQ_QS  DC_TUNE DEEMPHASIS_EN
    DqQsPuPdDrvSelDrvSelDeemphasisVrefSel_t dqQsPuPdDrvSelDrvSelDeemphasisVrefSel;// 0x444 : DQ_QS PU_PD DRV_SEL DRV_SEL_DEEMPHASIS VREF_SEL
    DataSubPhyOdtSetting_t dataSubPhyOdtSetting;                            // 0x448 : Data Sub PHY ODT Setting
    DataSubPhyReceiveSetting_t dataSubPhyReceiveSetting;                    // 0x44C : Data Sub PHY Receive Setting
    uint8_t rsvd450[4];                                                     // 0x450 : rsvd_450 / rsvd_450
    CmdSubphyControlSetting_t cmdSubphyControlSetting;                      // 0x454 : CMD Subphy Control Setting
    CmdSubphyPuPdVRefSel_t cmdSubphyPuPdVRefSel;                            // 0x458 : CMD Subphy PU_PD V_REF_SEL
    CmdSubphyReceiveSetting_t cmdSubphyReceiveSetting;                      // 0x45C : CMD Subphy Receive Setting
    uint8_t rsvd460[4];                                                     // 0x460 : rsvd_460 / rsvd_460
    CmdSubPhyOdtSetting_t cmdSubPhyOdtSetting;                              // 0x464 : CMD Sub PHY ODT Setting
    CkReadFifoReadPointerSelect_t ckReadFifoReadPointerSelect;              // 0x468 : CK Read FIFO Read Pointer Select
    ReSubphyControlAndSetting_t reSubphyControlAndSetting;                  // 0x46C : RE Subphy Control and Setting
    ReSubphyReceiveSetting_t reSubphyReceiveSetting;                        // 0x470 : RE Subphy Receive Setting
    uint8_t rsvd474[4];                                                     // 0x474 : rsvd_474 / rsvd_474
    WeReceiveSettings_t weReceiveSettings;                                  // 0x478 : WE Receive Settings
    NdphyWeDrvSel_t ndphyWeDrvSel;                                          // 0x47C : NDPHY WE DRV SEL
    NdphyWePuPdDlySel_t ndphyWePuPdDlySel;                                  // 0x480 : NDPHY WE PU PD DLY_SEL
    DqsCAndReCPinDisable_t dqsCAndReCPinDisable;                            // 0x484 : DQS_C and RE_C Pin Disable
    NdphyZprZnrZpnOdt_t ndphyZprZnrZpnOdt;                                  // 0x488 : NDPHY ZPR ZNR ZPN_ODT
    NdphyCalSubphySetting_t ndphyCalSubphySetting;                          // 0x48C : NDPHY CAL Subphy setting
    NdphyVdacControl_t ndphyVdacControl;                                    // 0x490 : NDPHY VDAC control
    uint8_t rsvd494[4];                                                     // 0x494 : rsvd_494 / rsvd_494
    NfidTaskManagerCfg_t nfidTaskManagerCfg;                                // 0x498 : NFID Task manager configuration
    WarmupCycleCfg_t warmupCycleCfg;                                        // 0x49C : Warmup Cycle Configuration
    ManualIoCtrlRegister_t manualIoCtrlRegister;                            // 0x4A0 : Manual IO CTRL register
    ManualIoModeDataRegister_t manualIoModeDataRegister;                    // 0x4A4 : Manual IO mode Data register
    ManualTaskFifoPointerAndAvailibilityCount_t manualTaskFifoPointerAndAvailibilityCount;// 0x4A8 : Manual Task FIFO pointer and availibility count
    NfidTsmMtsIntr_t nfidTsmMtsIntr;                                        // 0x4AC : NFID_TSM_MTS_INTR
    uint8_t rsvd4b0[48];                                                    // 0x4B0 : rsvd_4b0 / rsvd_4b0
    NdphyLoopbackCfg1_t ndphyLoopbackCfg1;                                  // 0x4E0 : NDPHY Loopback Configuration 1
    NdphyLoopbackCfg2_t ndphyLoopbackCfg2;                                  // 0x4E4 : NDPHY Loopback Configuration 2
    NdphyLoopbackCfg3_t ndphyLoopbackCfg3;                                  // 0x4E8 : NDPHY Loopback Configuration 3
    NdphyLoopbackStatus1_t ndphyLoopbackStatus1;                            // 0x4EC : NDPHY Loopback Status 1
    NdphyLoopbackStatus2_t ndphyLoopbackStatus2;                            // 0x4F0 : NDPHY Loopback Status 2
    NdphyLoopbackStatus3_t ndphyLoopbackStatus3;                            // 0x4F4 : NDPHY Loopback Status 3
    BusAnomalyEventBctPointerAndCfg_t busAnomalyEventBctPointerAndCfg;      // 0x4F8 : Bus Anomaly Event BCT pointer and cfg
    TaskManagerBusAnomalyBufferSize_t taskManagerBusAnomalyBufferSize;      // 0x4FC : Task Manager Bus Anomaly Buffer Size
    NfidCeMapTbl003_t nfidCeMapTbl003[4];                                   // 0x500 : NFID CE Map TBL0 0_3
    NfidCeMapTbl016_t nfidCeMapTbl016;                                      // 0x510 : NFID CE Map TBL0 16
    NfidCeMapTbl003_t nfidCeMapTbl103[4];                                   // 0x514 : NFID CE Map TBL1 0_3
    NfidCeMapTbl016_t nfidCeMapTbl116;                                      // 0x524 : NFID CE Map TBL1 16
    NfidCeMapTbl003_t nfidCeMapTbl203[4];                                   // 0x528 : NFID CE Map TBL2 0_3
    NfidCeMapTbl016_t nfidCeMapTbl216;                                      // 0x538 : NFID CE Map TBL2 16
    NfidCeMapTbl003_t nfidCeMapTbl303[4];                                   // 0x53C : NFID CE Map TBL3 0_3
    NfidCeMapTbl016_t nfidCeMapTbl316;                                      // 0x54C : NFID CE Map TBL3 16
    NfidMemoryCtrl_t nfidMemoryCtrl;                                        // 0x550 : NFID Memory Ctrl
    NfidJobMemoryErrorInjection_t nfidJobMemoryErrorInjection;              // 0x554 : NFID Job Memory Error Injection
    NfidOperationMemoryErrorInjection_t nfidOperationMemoryErrorInjection;  // 0x558 : NFID Operation Memory Error Injection
    NfidBctMemoryErrorInjection_t nfidBctMemoryErrorInjection;              // 0x55C : NFID BCT Memory Error Injection
    uint8_t rsvd560[160];                                                   // 0x560 : rsvd_560 / rsvd_560
    NfidPhaseProcesserStatus_t nfidPhaseProcesserStatus;                    // 0x600 : NFID Phase Processer Status
    NfidPhaseProcesserLockingControl_t nfidPhaseProcesserLockingControl;    // 0x604 : NFID Phase Processer Locking Control
    uint8_t rsvd608[12];                                                    // 0x608 : rsvd_608 / rsvd_608
    NfidJobDescManagerLockControl_t nfidJobDescManagerLockControl;          // 0x614 : NFID Job Descriptor Manager Lock control
    NfidJobDescManagerCommand_t nfidJobDescManagerCommand;                  // 0x618 : NFID Job Descriptor Manager command
    uint8_t rsvd61c[4];                                                     // 0x61C : rsvd_61c / rsvd_61c
    uint32_t nfidJobMemoryEntryOccupiedBitmap310NfidJbmEobm310;             // 0x620 : NFID job memory entry occupied bitmap 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmap6332NfidJbmEobm6332;           // 0x624 : NFID job memory entry occupied bitmap 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmap9564NfidJbmEobm9564;           // 0x628 : NFID job memory entry occupied bitmap 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmap12796NfidJbmEobm12796;         // 0x62C : NFID job memory entry occupied bitmap 127_96
    uint8_t rsvd630[16];                                                    // 0x630 : rsvd_630 / rsvd_630
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit310NfidJbmEobmW1s310; // 0x640 : NFID job memory entry occupied bitmap set for bit 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit6332NfidJbmEobmW1s6332;// 0x644 : NFID job memory entry occupied bitmap set for bit 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit9564NfidJbmEobmW1s9564;// 0x648 : NFID job memory entry occupied bitmap set for bit 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmapSetForBit12796NfidJbmEobmW1s12796;// 0x64C : NFID job memory entry occupied bitmap set for bit 127_96
    uint8_t rsvd650[16];                                                    // 0x650 : rsvd_650 / rsvd_650
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit310NfidJbmEobmW1c310;// 0x660 : NFID job memory entry occupied bitmap clear for bit 31_0
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit6332NfidJbmEobmW1c6332;// 0x664 : NFID job memory entry occupied bitmap clear for bit 63_32
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit9564NfidJbmEobmW1c9564;// 0x668 : NFID job memory entry occupied bitmap clear for bit 95_64
    uint32_t nfidJobMemoryEntryOccupiedBitmapClearForBit12796NfidJbmEobmW1c12796;// 0x66C : NFID job memory entry occupied bitmap clear for bit 127_96
    uint8_t rsvd670[16];                                                    // 0x670 : rsvd_670 / rsvd_670
    NfidJobMemoryReservationInformation_t nfidJobMemoryReservationInformation;// 0x680 : NFID Job memory reservation Information
    uint8_t rsvd684[24];                                                    // 0x684 : rsvd_684 / rsvd_684
    NfidEraseSuspendMinWaitCfg_t nfidEraseSuspendMinWaitCfg;                // 0x69C : NFID Erase Suspend Min Wait CFG
    NfidProgramSuspendMinWaitCfg_t nfidProgramSuspendMinWaitCfg;            // 0x6A0 : NFID Program Suspend Min Wait CFG
    NfidBackgroundReadExceptionalStateCfg_t nfidBackgroundReadExceptionalStateCfg;// 0x6A4 : NFID Background Read Exceptional State CFG
    uint8_t rsvd6a8[8];                                                     // 0x6A8 : rsvd_6a8 / rsvd_6a8
    uint32_t nfidJobMemoryChainErrorBitmap310NfidJbmChebm310;               // 0x6B0 : NFID job memory chain error bitmap 31_0
    uint32_t nfidJobMemoryChainErrorBitmap6332NfidJbmChebm6332;             // 0x6B4 : NFID job memory chain error bitmap 63_32
    uint32_t nfidJobMemoryChainErrorBitmap9564NfidJbmChebm9564;             // 0x6B8 : NFID job memory chain error bitmap 95_64
    uint32_t nfidJobMemoryChainErrorBitmap12796NfidJbmChebm12796;           // 0x6BC : NFID job memory chain error bitmap 127_96
    uint8_t rsvd6c0[128];                                                   // 0x6C0 : rsvd_6c0 / rsvd_6c0
    NfidTracePortDwsSelForLjm0And1_t nfidTracePortDwsSelForLjm0And1[8];     // 0x740 : NFID Trace Port DWs Sel for LJM 0 and 1
    NfidTracePortCfg_t nfidTracePortCfg;                                    // 0x760 : NFID Trace Port CFG
    uint32_t nfidTracePortDw0NfidTrpDw0;                                    // 0x764 : NFID Trace Port DW0
    uint32_t nfidTracePortDw1NfidTrpDw1;                                    // 0x768 : NFID Trace Port DW1
    uint32_t nfidTracePortDw2NfidTrpDw2;                                    // 0x76C : NFID Trace Port DW2
    uint32_t nfidTracePortDw3NfidTrpDw3;                                    // 0x770 : NFID Trace Port DW3
    uint8_t rsvd774[12];                                                    // 0x774 : rsvd_774 / rsvd_774
    NfidLunMap0_t nfidLunMap0[16];                                          // 0x780 : NFID LUN Map 0
    NfidLunAbortValidBitmap_t nfidLunAbortValidBitmap;                      // 0x7C0 : NFID LUN Abort Valid Bitmap
    NfidLunAbortTypeBitmap_t nfidLunAbortTypeBitmap;                        // 0x7C4 : NFID LUN Abort Type Bitmap
    uint8_t rsvd7c8[4];                                                     // 0x7C8 : rsvd_7c8 / rsvd_7c8
    NfidSdrToggleModeDqAlignment_t nfidSdrToggleModeDqAlignment;            // 0x7CC : NFID SDR TOGGLE MODE DQ ALIGNMENT
    uint8_t rsvd7d0[48];                                                    // 0x7D0 : rsvd_7d0 / rsvd_7d0
    uint32_t nfidLjp0SttDw0;                                                // 0x800 : NFID LJP0 STT DW0
    uint32_t nfidLjp0SttDw1;                                                // 0x804 : NFID LJP0 STT DW1
    uint32_t nfidLjp0SttDw2;                                                // 0x808 : NFID LJP0 STT DW2
    uint32_t nfidLjp0SttDw3;                                                // 0x80C : NFID LJP0 STT DW3
    uint32_t nfidLjp0SttDw4;                                                // 0x810 : NFID LJP0 STT DW4
    uint8_t rsvd814[8];                                                     // 0x814 : rsvd_814 / rsvd_814
    uint32_t nfidLjp0SttDw5;                                                // 0x81C : NFID LJP0 STT DW5
    uint8_t rsvd820[24];                                                    // 0x820 : rsvd_820 / rsvd_820
    uint32_t nfidLjp0NandDataDw0NfidLjp0NdDataDw0;                          // 0x838 : NFID LJP 0 Nand Data DW0
    uint32_t nfidLjp0NandDataDw1NfidLjp0NdDataDw1;                          // 0x83C : NFID LJP 0 Nand Data DW1
    uint8_t rsvd840[64];                                                    // 0x840 : rsvd_840 / rsvd_840
    uint32_t nfidLjp1SttDw0;                                                // 0x880 : NFID LJP1 STT DW0
    uint32_t nfidLjp1SttDw1;                                                // 0x884 : NFID LJP1 STT DW1
    uint32_t nfidLjp1SttDw2;                                                // 0x888 : NFID LJP1 STT DW2
    uint32_t nfidLjp1SttDw3;                                                // 0x88C : NFID LJP1 STT DW3
    uint32_t nfidLjp1SttDw4;                                                // 0x890 : NFID LJP1 STT DW4
    uint8_t rsvd894[8];                                                     // 0x894 : rsvd_894 / rsvd_894
    uint32_t nfidLjp1SttDw5;                                                // 0x89C : NFID LJP1 STT DW5
    uint8_t rsvd8a0[24];                                                    // 0x8A0 : rsvd_8a0 / rsvd_8a0
    uint32_t nfidLjp1NandDataDw0NfidLjp1NdDataDw0;                          // 0x8B8 : NFID LJP 1 Nand Data DW0
    uint32_t nfidLjp1NandDataDw1NfidLjp1NdDataDw1;                          // 0x8BC : NFID LJP 1 Nand Data DW1
    uint8_t rsvd8c0[64];                                                    // 0x8C0 : rsvd_8c0 / rsvd_8c0
    uint32_t nfidLjp2SttDw0;                                                // 0x900 : NFID LJP2 STT DW0
    uint32_t nfidLjp2SttDw1;                                                // 0x904 : NFID LJP2 STT DW1
    uint32_t nfidLjp2SttDw2;                                                // 0x908 : NFID LJP2 STT DW2
    uint32_t nfidLjp2SttDw3;                                                // 0x90C : NFID LJP2 STT DW3
    uint32_t nfidLjp2SttDw4;                                                // 0x910 : NFID LJP2 STT DW4
    uint8_t rsvd914[8];                                                     // 0x914 : rsvd_914 / rsvd_914
    uint32_t nfidLjp2SttDw5;                                                // 0x91C : NFID LJP2 STT DW5
    uint8_t rsvd920[24];                                                    // 0x920 : rsvd_920 / rsvd_920
    uint32_t nfidLjp2NandDataDw0NfidLjp2NdDataDw0;                          // 0x938 : NFID LJP 2 Nand Data DW0
    uint32_t nfidLjp2NandDataDw1NfidLjp2NdDataDw1;                          // 0x93C : NFID LJP 2 Nand Data DW1
    uint8_t rsvd940[64];                                                    // 0x940 : rsvd_940 / rsvd_940
    uint32_t nfidLjp3SttDw0;                                                // 0x980 : NFID LJP3 STT DW0
    uint32_t nfidLjp3SttDw1;                                                // 0x984 : NFID LJP3 STT DW1
    uint32_t nfidLjp3SttDw2;                                                // 0x988 : NFID LJP3 STT DW2
    uint32_t nfidLjp3SttDw3;                                                // 0x98C : NFID LJP3 STT DW3
    uint32_t nfidLjp3SttDw4;                                                // 0x990 : NFID LJP3 STT DW4
    uint8_t rsvd994[8];                                                     // 0x994 : rsvd_994 / rsvd_994
    uint32_t nfidLjp3SttDw5;                                                // 0x99C : NFID LJP3 STT DW5
    uint8_t rsvd9a0[24];                                                    // 0x9A0 : rsvd_9a0 / rsvd_9a0
    uint32_t nfidLjp3NandDataDw0NfidLjp3NdDataDw0;                          // 0x9B8 : NFID LJP 3 Nand Data DW0
    uint32_t nfidLjp3NandDataDw1NfidLjp3NdDataDw1;                          // 0x9BC : NFID LJP 3 Nand Data DW1
    uint8_t rsvd9c0[64];                                                    // 0x9C0 : rsvd_9c0 / rsvd_9c0
    uint32_t nfidLjp4SttDw0;                                                // 0xA00 : NFID LJP4 STT DW0
    uint32_t nfidLjp4SttDw1;                                                // 0xA04 : NFID LJP4 STT DW1
    uint32_t nfidLjp4SttDw2;                                                // 0xA08 : NFID LJP4 STT DW2
    uint32_t nfidLjp4SttDw3;                                                // 0xA0C : NFID LJP4 STT DW3
    uint32_t nfidLjp4SttDw4;                                                // 0xA10 : NFID LJP4 STT DW4
    uint8_t rsvdA14[8];                                                     // 0xA14 : rsvd_a14 / rsvd_a14
    uint32_t nfidLjp4SttDw5;                                                // 0xA1C : NFID LJP4 STT DW5
    uint8_t rsvdA20[24];                                                    // 0xA20 : rsvd_a20 / rsvd_a20
    uint32_t nfidLjp4NandDataDw0NfidLjp4NdDataDw0;                          // 0xA38 : NFID LJP 4 Nand Data DW0
    uint32_t nfidLjp4NandDataDw1NfidLjp4NdDataDw1;                          // 0xA3C : NFID LJP 4 Nand Data DW1
    uint8_t rsvdA40[64];                                                    // 0xA40 : rsvd_a40 / rsvd_a40
    uint32_t nfidLjp5SttDw0;                                                // 0xA80 : NFID LJP5 STT DW0
    uint32_t nfidLjp5SttDw1;                                                // 0xA84 : NFID LJP5 STT DW1
    uint32_t nfidLjp5SttDw2;                                                // 0xA88 : NFID LJP5 STT DW2
    uint32_t nfidLjp5SttDw3;                                                // 0xA8C : NFID LJP5 STT DW3
    uint32_t nfidLjp5SttDw4;                                                // 0xA90 : NFID LJP5 STT DW4
    uint8_t rsvdA94[8];                                                     // 0xA94 : rsvd_a94 / rsvd_a94
    uint32_t nfidLjp5SttDw5;                                                // 0xA9C : NFID LJP5 STT DW5
    uint8_t rsvdAa0[24];                                                    // 0xAA0 : rsvd_aa0 / rsvd_aa0
    uint32_t nfidLjp5NandDataDw0NfidLjp5NdDataDw0;                          // 0xAB8 : NFID LJP 5 Nand Data DW0
    uint32_t nfidLjp5NandDataDw1NfidLjp5NdDataDw1;                          // 0xABC : NFID LJP 5 Nand Data DW1
    uint8_t rsvdAc0[64];                                                    // 0xAC0 : rsvd_ac0 / rsvd_ac0
    uint32_t nfidLjp6SttDw0;                                                // 0xB00 : NFID LJP6 STT DW0
    uint32_t nfidLjp6SttDw1;                                                // 0xB04 : NFID LJP6 STT DW1
    uint32_t nfidLjp6SttDw2;                                                // 0xB08 : NFID LJP6 STT DW2
    uint32_t nfidLjp6SttDw3;                                                // 0xB0C : NFID LJP6 STT DW3
    uint32_t nfidLjp6SttDw4;                                                // 0xB10 : NFID LJP6 STT DW4
    uint8_t rsvdB14[8];                                                     // 0xB14 : rsvd_b14 / rsvd_b14
    uint32_t nfidLjp6SttDw5;                                                // 0xB1C : NFID LJP6 STT DW5
    uint8_t rsvdB20[24];                                                    // 0xB20 : rsvd_b20 / rsvd_b20
    uint32_t nfidLjp6NandDataDw0NfidLjp6NdDataDw0;                          // 0xB38 : NFID LJP 6 Nand Data DW0
    uint32_t nfidLjp6NandDataDw1NfidLjp6NdDataDw1;                          // 0xB3C : NFID LJP 6 Nand Data DW1
    uint8_t rsvdB40[64];                                                    // 0xB40 : rsvd_b40 / rsvd_b40
    uint32_t nfidLjp7SttDw0;                                                // 0xB80 : NFID LJP7 STT DW0
    uint32_t nfidLjp7SttDw1;                                                // 0xB84 : NFID LJP7 STT DW1
    uint32_t nfidLjp7SttDw2;                                                // 0xB88 : NFID LJP7 STT DW2
    uint32_t nfidLjp7SttDw3;                                                // 0xB8C : NFID LJP7 STT DW3
    uint32_t nfidLjp7SttDw4;                                                // 0xB90 : NFID LJP7 STT DW4
    uint8_t rsvdB94[8];                                                     // 0xB94 : rsvd_b94 / rsvd_b94
    uint32_t nfidLjp7SttDw5;                                                // 0xB9C : NFID LJP7 STT DW5
    uint8_t rsvdBa0[24];                                                    // 0xBA0 : rsvd_ba0 / rsvd_ba0
    uint32_t nfidLjp7NandDataDw0NfidLjp7NdDataDw0;                          // 0xBB8 : NFID LJP 7 Nand Data DW0
    uint32_t nfidLjp7NandDataDw1NfidLjp7NdDataDw1;                          // 0xBBC : NFID LJP 7 Nand Data DW1
    uint8_t rsvdBc0[64];                                                    // 0xBC0 : rsvd_bc0 / rsvd_bc0
    uint32_t nfidLjp8SttDw0;                                                // 0xC00 : NFID LJP8 STT DW0
    uint32_t nfidLjp8SttDw1;                                                // 0xC04 : NFID LJP8 STT DW1
    uint32_t nfidLjp8SttDw2;                                                // 0xC08 : NFID LJP8 STT DW2
    uint32_t nfidLjp8SttDw3;                                                // 0xC0C : NFID LJP8 STT DW3
    uint32_t nfidLjp8SttDw4;                                                // 0xC10 : NFID LJP8 STT DW4
    uint8_t rsvdC14[8];                                                     // 0xC14 : rsvd_c14 / rsvd_c14
    uint32_t nfidLjp8SttDw5;                                                // 0xC1C : NFID LJP8 STT DW5
    uint8_t rsvdC20[24];                                                    // 0xC20 : rsvd_c20 / rsvd_c20
    uint32_t nfidLjp8NandDataDw0NfidLjp8NdDataDw0;                          // 0xC38 : NFID LJP 8 Nand Data DW0
    uint32_t nfidLjp8NandDataDw1NfidLjp8NdDataDw1;                          // 0xC3C : NFID LJP 8 Nand Data DW1
    uint8_t rsvdC40[64];                                                    // 0xC40 : rsvd_c40 / rsvd_c40
    uint32_t nfidLjp9SttDw0;                                                // 0xC80 : NFID LJP9 STT DW0
    uint32_t nfidLjp9SttDw1;                                                // 0xC84 : NFID LJP9 STT DW1
    uint32_t nfidLjp9SttDw2;                                                // 0xC88 : NFID LJP9 STT DW2
    uint32_t nfidLjp9SttDw3;                                                // 0xC8C : NFID LJP9 STT DW3
    uint32_t nfidLjp9SttDw4;                                                // 0xC90 : NFID LJP9 STT DW4
    uint8_t rsvdC94[8];                                                     // 0xC94 : rsvd_c94 / rsvd_c94
    uint32_t nfidLjp9SttDw5;                                                // 0xC9C : NFID LJP9 STT DW5
    uint8_t rsvdCa0[24];                                                    // 0xCA0 : rsvd_ca0 / rsvd_ca0
    uint32_t nfidLjp9NandDataDw0NfidLjp9NdDataDw0;                          // 0xCB8 : NFID LJP 9 Nand Data DW0
    uint32_t nfidLjp9NandDataDw1NfidLjp9NdDataDw1;                          // 0xCBC : NFID LJP 9 Nand Data DW1
    uint8_t rsvdCc0[64];                                                    // 0xCC0 : rsvd_cc0 / rsvd_cc0
    uint32_t nfidLjp10SttDw0;                                               // 0xD00 : NFID LJP10 STT DW0
    uint32_t nfidLjp10SttDw1;                                               // 0xD04 : NFID LJP10 STT DW1
    uint32_t nfidLjp10SttDw2;                                               // 0xD08 : NFID LJP10 STT DW2
    uint32_t nfidLjp10SttDw3;                                               // 0xD0C : NFID LJP10 STT DW3
    uint32_t nfidLjp10SttDw4;                                               // 0xD10 : NFID LJP10 STT DW4
    uint8_t rsvdD14[8];                                                     // 0xD14 : rsvd_d14 / rsvd_d14
    uint32_t nfidLjp10SttDw5;                                               // 0xD1C : NFID LJP10 STT DW5
    uint8_t rsvdD20[24];                                                    // 0xD20 : rsvd_d20 / rsvd_d20
    uint32_t nfidLjp10NandDataDw0NfidLjp10NdDataDw0;                        // 0xD38 : NFID LJP 10 Nand Data DW0
    uint32_t nfidLjp10NandDataDw1NfidLjp10NdDataDw1;                        // 0xD3C : NFID LJP 10 Nand Data DW1
    uint8_t rsvdD40[64];                                                    // 0xD40 : rsvd_d40 / rsvd_d40
    uint32_t nfidLjp11SttDw0;                                               // 0xD80 : NFID LJP11 STT DW0
    uint32_t nfidLjp11SttDw1;                                               // 0xD84 : NFID LJP11 STT DW1
    uint32_t nfidLjp11SttDw2;                                               // 0xD88 : NFID LJP11 STT DW2
    uint32_t nfidLjp11SttDw3;                                               // 0xD8C : NFID LJP11 STT DW3
    uint32_t nfidLjp11SttDw4;                                               // 0xD90 : NFID LJP11 STT DW4
    uint8_t rsvdD94[8];                                                     // 0xD94 : rsvd_d94 / rsvd_d94
    uint32_t nfidLjp11SttDw5;                                               // 0xD9C : NFID LJP11 STT DW5
    uint8_t rsvdDa0[24];                                                    // 0xDA0 : rsvd_da0 / rsvd_da0
    uint32_t nfidLjp11NandDataDw0NfidLjp11NdDataDw0;                        // 0xDB8 : NFID LJP 11 Nand Data DW0
    uint32_t nfidLjp11NandDataDw1NfidLjp11NdDataDw1;                        // 0xDBC : NFID LJP 11 Nand Data DW1
    uint8_t rsvdDc0[64];                                                    // 0xDC0 : rsvd_dc0 / rsvd_dc0
    uint32_t nfidLjp12SttDw0;                                               // 0xE00 : NFID LJP12 STT DW0
    uint32_t nfidLjp12SttDw1;                                               // 0xE04 : NFID LJP12 STT DW1
    uint32_t nfidLjp12SttDw2;                                               // 0xE08 : NFID LJP12 STT DW2
    uint32_t nfidLjp12SttDw3;                                               // 0xE0C : NFID LJP12 STT DW3
    uint32_t nfidLjp12SttDw4;                                               // 0xE10 : NFID LJP12 STT DW4
    uint8_t rsvdE14[8];                                                     // 0xE14 : rsvd_e14 / rsvd_e14
    uint32_t nfidLjp12SttDw5;                                               // 0xE1C : NFID LJP12 STT DW5
    uint8_t rsvdE20[24];                                                    // 0xE20 : rsvd_e20 / rsvd_e20
    uint32_t nfidLjp12NandDataDw0NfidLjp12NdDataDw0;                        // 0xE38 : NFID LJP 12 Nand Data DW0
    uint32_t nfidLjp12NandDataDw1NfidLjp12NdDataDw1;                        // 0xE3C : NFID LJP 12 Nand Data DW1
    uint8_t rsvdE40[64];                                                    // 0xE40 : rsvd_e40 / rsvd_e40
    uint32_t nfidLjp13SttDw0;                                               // 0xE80 : NFID LJP13 STT DW0
    uint32_t nfidLjp13SttDw1;                                               // 0xE84 : NFID LJP13 STT DW1
    uint32_t nfidLjp13SttDw2;                                               // 0xE88 : NFID LJP13 STT DW2
    uint32_t nfidLjp13SttDw3;                                               // 0xE8C : NFID LJP13 STT DW3
    uint32_t nfidLjp13SttDw4;                                               // 0xE90 : NFID LJP13 STT DW4
    uint8_t rsvdE94[8];                                                     // 0xE94 : rsvd_e94 / rsvd_e94
    uint32_t nfidLjp13SttDw5;                                               // 0xE9C : NFID LJP13 STT DW5
    uint8_t rsvdEa0[24];                                                    // 0xEA0 : rsvd_ea0 / rsvd_ea0
    uint32_t nfidLjp13NandDataDw0NfidLjp13NdDataDw0;                        // 0xEB8 : NFID LJP 13 Nand Data DW0
    uint32_t nfidLjp13NandDataDw1NfidLjp13NdDataDw1;                        // 0xEBC : NFID LJP 13 Nand Data DW1
    uint8_t rsvdEc0[64];                                                    // 0xEC0 : rsvd_ec0 / rsvd_ec0
    uint32_t nfidLjp14SttDw0;                                               // 0xF00 : NFID LJP14 STT DW0
    uint32_t nfidLjp14SttDw1;                                               // 0xF04 : NFID LJP14 STT DW1
    uint32_t nfidLjp14SttDw2;                                               // 0xF08 : NFID LJP14 STT DW2
    uint32_t nfidLjp14SttDw3;                                               // 0xF0C : NFID LJP14 STT DW3
    uint32_t nfidLjp14SttDw4;                                               // 0xF10 : NFID LJP14 STT DW4
    uint8_t rsvdF14[8];                                                     // 0xF14 : rsvd_f14 / rsvd_f14
    uint32_t nfidLjp14SttDw5;                                               // 0xF1C : NFID LJP14 STT DW5
    uint8_t rsvdF20[24];                                                    // 0xF20 : rsvd_f20 / rsvd_f20
    uint32_t nfidLjp14NandDataDw0NfidLjp14NdDataDw0;                        // 0xF38 : NFID LJP 14 Nand Data DW0
    uint32_t nfidLjp14NandDataDw1NfidLjp14NdDataDw1;                        // 0xF3C : NFID LJP 14 Nand Data DW1
    uint8_t rsvdF40[64];                                                    // 0xF40 : rsvd_f40 / rsvd_f40
    uint32_t nfidLjp15SttDw0;                                               // 0xF80 : NFID LJP15 STT DW0
    uint32_t nfidLjp15SttDw1;                                               // 0xF84 : NFID LJP15 STT DW1
    uint32_t nfidLjp15SttDw2;                                               // 0xF88 : NFID LJP15 STT DW2
    uint32_t nfidLjp15SttDw3;                                               // 0xF8C : NFID LJP15 STT DW3
    uint32_t nfidLjp15SttDw4;                                               // 0xF90 : NFID LJP15 STT DW4
    uint8_t rsvdF94[8];                                                     // 0xF94 : rsvd_f94 / rsvd_f94
    uint32_t nfidLjp15SttDw5;                                               // 0xF9C : NFID LJP15 STT DW5
    uint8_t rsvdFa0[24];                                                    // 0xFA0 : rsvd_fa0 / rsvd_fa0
    uint32_t nfidLjp15NandDataDw0NfidLjp15NdDataDw0;                        // 0xFB8 : NFID LJP 15 Nand Data DW0
    uint32_t nfidLjp15NandDataDw1NfidLjp15NdDataDw1;                        // 0xFBC : NFID LJP 15 Nand Data DW1
    uint8_t rsvdFc0[64];                                                    // 0xFC0 : rsvd_fc0 / rsvd_fc0
    uint32_t nfidLjs0SttDw;                                                 // 0x1000 : nfid ljs0 stt dw
    uint32_t nfidLjs1SttDw;                                                 // 0x1004 : nfid ljs1 stt dw
    uint32_t nfidLjs2SttDw;                                                 // 0x1008 : nfid ljs2 stt dw
    uint32_t nfidLjs3SttDw;                                                 // 0x100C : nfid ljs3 stt dw
    uint32_t nfidLjs4SttDw;                                                 // 0x1010 : nfid ljs4 stt dw
    uint32_t nfidLjs5SttDw;                                                 // 0x1014 : nfid ljs5 stt dw
    uint32_t nfidLjs6SttDw;                                                 // 0x1018 : nfid ljs6 stt dw
    uint32_t nfidLjs7SttDw;                                                 // 0x101C : nfid ljs7 stt dw
    uint32_t nfidLjs8SttDw;                                                 // 0x1020 : nfid ljs8 stt dw
    uint32_t nfidLjs9SttDw;                                                 // 0x1024 : nfid ljs9 stt dw
    uint32_t nfidLjs10SttDw;                                                // 0x1028 : nfid ljs10 stt dw
    uint32_t nfidLjs11SttDw;                                                // 0x102C : nfid ljs11 stt dw
    uint32_t nfidLjs12SttDw;                                                // 0x1030 : nfid ljs12 stt dw
    uint32_t nfidLjs13SttDw;                                                // 0x1034 : nfid ljs13 stt dw
    uint32_t nfidLjs14SttDw;                                                // 0x1038 : nfid ljs14 stt dw
    uint32_t nfidLjs15SttDw;                                                // 0x103C : nfid ljs15 stt dw
    uint8_t rsvd1040[61372];                                                // 0x1040 : rsvd_1040 / rsvd_1040
    NfidModuleId_t nfidModuleId;                                            // 0xFFFC : nfid module id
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
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseWaitTime0)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskIdsAdj)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjpErrorHandling)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidRegisterTriggeredManualPhaseModeLjp0)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidGenericDataSelection0)==0x1BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSdrEdgeSel)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskCommandNfidTsmMtcData)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskStatusNfidTsmMtsData)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceSettings)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceChainCfg)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBdsRequestInterval)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry0)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry0)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry0)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry0)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry0)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry0)==0x21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry1)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry1)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry1)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry1)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry1)==0x230,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry1)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry2)==0x238,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry2)==0x23C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry2)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry2)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry2)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry2)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry3)==0x250,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry3)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry3)==0x258,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry3)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry3)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry3)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry4)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry4)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry4)==0x270,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry4)==0x274,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry4)==0x278,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry4)==0x27C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry5)==0x280,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry5)==0x284,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry5)==0x288,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry5)==0x28C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry5)==0x290,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry5)==0x294,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry6)==0x298,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry6)==0x29C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry6)==0x2A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry6)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry6)==0x2A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry6)==0x2AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry7)==0x2B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry7)==0x2B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry7)==0x2B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry7)==0x2BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry7)==0x2C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry7)==0x2C4,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskRai1)==0x2FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskCaddr01)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp0NfidLjpMpcData0)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp0NfidLjpMpsData0)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp0)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp1NfidLjpMpcData1)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp1NfidLjpMpsData1)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp1)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp2NfidLjpMpcData2)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp2NfidLjpMpsData2)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp2)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp3NfidLjpMpcData3)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp3NfidLjpMpsData3)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp3)==0x344,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp4NfidLjpMpcData4)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp4NfidLjpMpsData4)==0x34C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp4)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp5NfidLjpMpcData5)==0x354,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp5NfidLjpMpsData5)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp5)==0x35C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp6NfidLjpMpcData6)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp6NfidLjpMpsData6)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp6)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp7NfidLjpMpcData7)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp7NfidLjpMpsData7)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp7)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp8NfidLjpMpcData8)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp8NfidLjpMpsData8)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp8)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp9NfidLjpMpcData9)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp9NfidLjpMpsData9)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp9)==0x38C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp10NfidLjpMpcData10)==0x390,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp10NfidLjpMpsData10)==0x394,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp10)==0x398,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp11NfidLjpMpcData11)==0x39C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp11NfidLjpMpsData11)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp11)==0x3A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp12NfidLjpMpcData12)==0x3A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp12NfidLjpMpsData12)==0x3AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp12)==0x3B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp13NfidLjpMpcData13)==0x3B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp13NfidLjpMpsData13)==0x3B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp13)==0x3BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp14NfidLjpMpcData14)==0x3C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp14NfidLjpMpsData14)==0x3C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp14)==0x3C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp15NfidLjpMpcData15)==0x3CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp15NfidLjpMpsData15)==0x3D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp15)==0x3D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyInitializationCtrlAndSetting)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWrstSelForAllChannels)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,flashInterfaceDataLatchTimingControl)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dllControlRegister)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dllBypassDelayForLun01)==0x410,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg1)==0x4E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg2)==0x4E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg3)==0x4E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus1)==0x4EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus2)==0x4F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus3)==0x4F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,busAnomalyEventBctPointerAndCfg)==0x4F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,taskManagerBusAnomalyBufferSize)==0x4FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl003)==0x500,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl016)==0x510,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl103)==0x514,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl116)==0x524,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl203)==0x528,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl216)==0x538,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl303)==0x53C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl316)==0x54C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidMemoryCtrl)==0x550,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryErrorInjection)==0x554,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidOperationMemoryErrorInjection)==0x558,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBctMemoryErrorInjection)==0x55C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserStatus)==0x600,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserLockingControl)==0x604,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,nfidEraseSuspendMinWaitCfg)==0x69C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidProgramSuspendMinWaitCfg)==0x6A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBackgroundReadExceptionalStateCfg)==0x6A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap310NfidJbmChebm310)==0x6B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap6332NfidJbmChebm6332)==0x6B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap9564NfidJbmChebm9564)==0x6B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap12796NfidJbmChebm12796)==0x6BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDwsSelForLjm0And1)==0x740,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortCfg)==0x760,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw0NfidTrpDw0)==0x764,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw1NfidTrpDw1)==0x768,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw2NfidTrpDw2)==0x76C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw3NfidTrpDw3)==0x770,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunMap0)==0x780,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortValidBitmap)==0x7C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortTypeBitmap)==0x7C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSdrToggleModeDqAlignment)==0x7CC,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs0SttDw)==0x1000,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs1SttDw)==0x1004,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs2SttDw)==0x1008,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs3SttDw)==0x100C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs4SttDw)==0x1010,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs5SttDw)==0x1014,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs6SttDw)==0x1018,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs7SttDw)==0x101C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs8SttDw)==0x1020,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs9SttDw)==0x1024,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs10SttDw)==0x1028,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs11SttDw)==0x102C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs12SttDw)==0x1030,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs13SttDw)==0x1034,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs14SttDw)==0x1038,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs15SttDw)==0x103C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidModuleId)==0xFFFC,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseWaitTime0)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskIdsAdj)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd13c)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjpErrorHandling)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidRegisterTriggeredManualPhaseModeLjp0)==0x14C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd18c)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidGenericDataSelection0)==0x1BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd1dc)==0x1DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSdrEdgeSel)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskCommandNfidTsmMtcData)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualTaskStatusNfidTsmMtsData)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceSettings)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDeviceChainCfg)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBdsRequestInterval)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry0)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry0)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry0)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry0)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry0)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry0)==0x21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry1)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry1)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry1)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry1)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry1)==0x230,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry1)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry2)==0x238,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry2)==0x23C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry2)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry2)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry2)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry2)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry3)==0x250,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry3)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry3)==0x258,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry3)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry3)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry3)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry4)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry4)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry4)==0x270,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry4)==0x274,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry4)==0x278,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry4)==0x27C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry5)==0x280,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry5)==0x284,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry5)==0x288,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry5)==0x28C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry5)==0x290,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry5)==0x294,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry6)==0x298,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry6)==0x29C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry6)==0x2A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry6)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry6)==0x2A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry6)==0x2AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCrEepTblEntry7)==0x2B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPsEepTblEntry7)==0x2B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEsEepTblEntry7)==0x2B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEbrEepTblEntry7)==0x2BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidDisEepTblEntry7)==0x2C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidIprEepTblEntry7)==0x2C4,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Nfid_t,rsvd2f0)==0x2F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskRai0)==0x2F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskRai1)==0x2FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidUseqTskCaddr01)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp0NfidLjpMpcData0)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp0NfidLjpMpsData0)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp0)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp1NfidLjpMpcData1)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp1NfidLjpMpsData1)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp1)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp2NfidLjpMpcData2)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp2NfidLjpMpsData2)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp2)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp3NfidLjpMpcData3)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp3NfidLjpMpsData3)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp3)==0x344,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp4NfidLjpMpcData4)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp4NfidLjpMpsData4)==0x34C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp4)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp5NfidLjpMpcData5)==0x354,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp5NfidLjpMpsData5)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp5)==0x35C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp6NfidLjpMpcData6)==0x360,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp6NfidLjpMpsData6)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp6)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp7NfidLjpMpcData7)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp7NfidLjpMpsData7)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp7)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp8NfidLjpMpcData8)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp8NfidLjpMpsData8)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp8)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp9NfidLjpMpcData9)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp9NfidLjpMpsData9)==0x388,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp9)==0x38C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp10NfidLjpMpcData10)==0x390,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp10NfidLjpMpsData10)==0x394,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp10)==0x398,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp11NfidLjpMpcData11)==0x39C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp11NfidLjpMpsData11)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp11)==0x3A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp12NfidLjpMpcData12)==0x3A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp12NfidLjpMpsData12)==0x3AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp12)==0x3B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp13NfidLjpMpcData13)==0x3B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp13NfidLjpMpsData13)==0x3B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp13)==0x3BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp14NfidLjpMpcData14)==0x3C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp14NfidLjpMpsData14)==0x3C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp14)==0x3C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseDataLjp15NfidLjpMpcData15)==0x3CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseStatusLjp15NfidLjpMpsData15)==0x3D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidManualPhaseControlForLjp15)==0x3D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd3d8)==0x3D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyInitializationCtrlAndSetting)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWrstSelForAllChannels)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,flashInterfaceDataLatchTimingControl)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dllControlRegister)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dllBypassDelayForLun01)==0x410,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqDlySelBit7To0)==0x430,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqsOutputPathDelaySelect)==0x434,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqRdDlySelBit7To0)==0x438,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidQsRdDlySel)==0x43C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqQsDcTuneDeemphasisEn)==0x440,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqQsPuPdDrvSelDrvSelDeemphasisVrefSel)==0x444,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dataSubPhyOdtSetting)==0x448,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dataSubPhyReceiveSetting)==0x44C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd450)==0x450,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyControlSetting)==0x454,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyPuPdVRefSel)==0x458,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubphyReceiveSetting)==0x45C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd460)==0x460,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,cmdSubPhyOdtSetting)==0x464,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ckReadFifoReadPointerSelect)==0x468,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,reSubphyControlAndSetting)==0x46C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,reSubphyReceiveSetting)==0x470,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd474)==0x474,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,weReceiveSettings)==0x478,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWeDrvSel)==0x47C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyWePuPdDlySel)==0x480,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,dqsCAndReCPinDisable)==0x484,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyZprZnrZpnOdt)==0x488,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyCalSubphySetting)==0x48C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyVdacControl)==0x490,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd494)==0x494,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTaskManagerCfg)==0x498,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,warmupCycleCfg)==0x49C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualIoCtrlRegister)==0x4A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualIoModeDataRegister)==0x4A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,manualTaskFifoPointerAndAvailibilityCount)==0x4A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTsmMtsIntr)==0x4AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd4b0)==0x4B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg1)==0x4E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg2)==0x4E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackCfg3)==0x4E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus1)==0x4EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus2)==0x4F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,ndphyLoopbackStatus3)==0x4F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,busAnomalyEventBctPointerAndCfg)==0x4F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,taskManagerBusAnomalyBufferSize)==0x4FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl003)==0x500,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl016)==0x510,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl103)==0x514,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl116)==0x524,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl203)==0x528,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl216)==0x538,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl303)==0x53C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidCeMapTbl316)==0x54C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidMemoryCtrl)==0x550,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryErrorInjection)==0x554,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidOperationMemoryErrorInjection)==0x558,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBctMemoryErrorInjection)==0x55C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd560)==0x560,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserStatus)==0x600,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidPhaseProcesserLockingControl)==0x604,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd608)==0x608,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobDescManagerLockControl)==0x614,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobDescManagerCommand)==0x618,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd61c)==0x61C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap310NfidJbmEobm310)==0x620,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap6332NfidJbmEobm6332)==0x624,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap9564NfidJbmEobm9564)==0x628,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmap12796NfidJbmEobm12796)==0x62C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd630)==0x630,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit310NfidJbmEobmW1s310)==0x640,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit6332NfidJbmEobmW1s6332)==0x644,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit9564NfidJbmEobmW1s9564)==0x648,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapSetForBit12796NfidJbmEobmW1s12796)==0x64C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd650)==0x650,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit310NfidJbmEobmW1c310)==0x660,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit6332NfidJbmEobmW1c6332)==0x664,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit9564NfidJbmEobmW1c9564)==0x668,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryEntryOccupiedBitmapClearForBit12796NfidJbmEobmW1c12796)==0x66C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd670)==0x670,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryReservationInformation)==0x680,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd684)==0x684,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidEraseSuspendMinWaitCfg)==0x69C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidProgramSuspendMinWaitCfg)==0x6A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidBackgroundReadExceptionalStateCfg)==0x6A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd6a8)==0x6A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap310NfidJbmChebm310)==0x6B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap6332NfidJbmChebm6332)==0x6B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap9564NfidJbmChebm9564)==0x6B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidJobMemoryChainErrorBitmap12796NfidJbmChebm12796)==0x6BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd6c0)==0x6C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDwsSelForLjm0And1)==0x740,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortCfg)==0x760,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw0NfidTrpDw0)==0x764,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw1NfidTrpDw1)==0x768,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw2NfidTrpDw2)==0x76C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidTracePortDw3NfidTrpDw3)==0x770,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd774)==0x774,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunMap0)==0x780,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortValidBitmap)==0x7C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLunAbortTypeBitmap)==0x7C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd7c8)==0x7C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidSdrToggleModeDqAlignment)==0x7CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd7d0)==0x7D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw0)==0x800,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw1)==0x804,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw2)==0x808,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw3)==0x80C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw4)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd814)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0SttDw5)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd820)==0x820,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0NandDataDw0NfidLjp0NdDataDw0)==0x838,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp0NandDataDw1NfidLjp0NdDataDw1)==0x83C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd840)==0x840,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw0)==0x880,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw1)==0x884,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw2)==0x888,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw3)==0x88C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw4)==0x890,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd894)==0x894,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1SttDw5)==0x89C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd8a0)==0x8A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1NandDataDw0NfidLjp1NdDataDw0)==0x8B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp1NandDataDw1NfidLjp1NdDataDw1)==0x8BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd8c0)==0x8C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw0)==0x900,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw1)==0x904,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw2)==0x908,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw3)==0x90C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw4)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd914)==0x914,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2SttDw5)==0x91C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd920)==0x920,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2NandDataDw0NfidLjp2NdDataDw0)==0x938,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp2NandDataDw1NfidLjp2NdDataDw1)==0x93C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd940)==0x940,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw0)==0x980,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw1)==0x984,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw2)==0x988,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw3)==0x98C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw4)==0x990,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd994)==0x994,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3SttDw5)==0x99C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd9a0)==0x9A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3NandDataDw0NfidLjp3NdDataDw0)==0x9B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp3NandDataDw1NfidLjp3NdDataDw1)==0x9BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd9c0)==0x9C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw0)==0xA00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw1)==0xA04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw2)==0xA08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw3)==0xA0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw4)==0xA10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdA14)==0xA14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4SttDw5)==0xA1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdA20)==0xA20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4NandDataDw0NfidLjp4NdDataDw0)==0xA38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp4NandDataDw1NfidLjp4NdDataDw1)==0xA3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdA40)==0xA40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw0)==0xA80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw1)==0xA84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw2)==0xA88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw3)==0xA8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw4)==0xA90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdA94)==0xA94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5SttDw5)==0xA9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdAa0)==0xAA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5NandDataDw0NfidLjp5NdDataDw0)==0xAB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp5NandDataDw1NfidLjp5NdDataDw1)==0xABC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdAc0)==0xAC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw0)==0xB00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw1)==0xB04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw2)==0xB08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw3)==0xB0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw4)==0xB10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdB14)==0xB14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6SttDw5)==0xB1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdB20)==0xB20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6NandDataDw0NfidLjp6NdDataDw0)==0xB38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp6NandDataDw1NfidLjp6NdDataDw1)==0xB3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdB40)==0xB40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw0)==0xB80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw1)==0xB84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw2)==0xB88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw3)==0xB8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw4)==0xB90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdB94)==0xB94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7SttDw5)==0xB9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdBa0)==0xBA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7NandDataDw0NfidLjp7NdDataDw0)==0xBB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp7NandDataDw1NfidLjp7NdDataDw1)==0xBBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdBc0)==0xBC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw0)==0xC00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw1)==0xC04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw2)==0xC08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw3)==0xC0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw4)==0xC10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdC14)==0xC14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8SttDw5)==0xC1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdC20)==0xC20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8NandDataDw0NfidLjp8NdDataDw0)==0xC38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp8NandDataDw1NfidLjp8NdDataDw1)==0xC3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdC40)==0xC40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw0)==0xC80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw1)==0xC84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw2)==0xC88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw3)==0xC8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw4)==0xC90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdC94)==0xC94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9SttDw5)==0xC9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdCa0)==0xCA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9NandDataDw0NfidLjp9NdDataDw0)==0xCB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp9NandDataDw1NfidLjp9NdDataDw1)==0xCBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdCc0)==0xCC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw0)==0xD00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw1)==0xD04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw2)==0xD08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw3)==0xD0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw4)==0xD10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdD14)==0xD14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10SttDw5)==0xD1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdD20)==0xD20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10NandDataDw0NfidLjp10NdDataDw0)==0xD38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp10NandDataDw1NfidLjp10NdDataDw1)==0xD3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdD40)==0xD40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw0)==0xD80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw1)==0xD84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw2)==0xD88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw3)==0xD8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw4)==0xD90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdD94)==0xD94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11SttDw5)==0xD9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdDa0)==0xDA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11NandDataDw0NfidLjp11NdDataDw0)==0xDB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp11NandDataDw1NfidLjp11NdDataDw1)==0xDBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdDc0)==0xDC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw0)==0xE00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw1)==0xE04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw2)==0xE08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw3)==0xE0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw4)==0xE10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdE14)==0xE14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12SttDw5)==0xE1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdE20)==0xE20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12NandDataDw0NfidLjp12NdDataDw0)==0xE38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp12NandDataDw1NfidLjp12NdDataDw1)==0xE3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdE40)==0xE40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw0)==0xE80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw1)==0xE84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw2)==0xE88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw3)==0xE8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw4)==0xE90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdE94)==0xE94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13SttDw5)==0xE9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdEa0)==0xEA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13NandDataDw0NfidLjp13NdDataDw0)==0xEB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp13NandDataDw1NfidLjp13NdDataDw1)==0xEBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdEc0)==0xEC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw0)==0xF00,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw1)==0xF04,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw2)==0xF08,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw3)==0xF0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw4)==0xF10,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdF14)==0xF14,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14SttDw5)==0xF1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdF20)==0xF20,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14NandDataDw0NfidLjp14NdDataDw0)==0xF38,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp14NandDataDw1NfidLjp14NdDataDw1)==0xF3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdF40)==0xF40,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw0)==0xF80,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw1)==0xF84,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw2)==0xF88,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw3)==0xF8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw4)==0xF90,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdF94)==0xF94,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15SttDw5)==0xF9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdFa0)==0xFA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15NandDataDw0NfidLjp15NdDataDw0)==0xFB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjp15NandDataDw1NfidLjp15NdDataDw1)==0xFBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvdFc0)==0xFC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs0SttDw)==0x1000,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs1SttDw)==0x1004,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs2SttDw)==0x1008,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs3SttDw)==0x100C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs4SttDw)==0x1010,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs5SttDw)==0x1014,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs6SttDw)==0x1018,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs7SttDw)==0x101C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs8SttDw)==0x1020,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs9SttDw)==0x1024,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs10SttDw)==0x1028,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs11SttDw)==0x102C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs12SttDw)==0x1030,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs13SttDw)==0x1034,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs14SttDw)==0x1038,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidLjs15SttDw)==0x103C,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,rsvd1040)==0x1040,"check register structure offset");
COMPILE_ASSERT(offsetof(Nfid_t,nfidModuleId)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Nfid_t rNfid[16]; ///< 0x17400000
extern volatile Nfid_t rNfidFpp[16]; ///< 0xF7400000
