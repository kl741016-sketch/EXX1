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
//ecu Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DAB_AXI_CW_ID           :4;      ///<BIT [3:0] ECU_DAB_AXI_CW_ID
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t ECU_DAB_AXI_CW_LEN          :8;      ///<BIT [15:8] ECU_DAB_AXI_CW_LEN
        uint32_t ECU_DAB_AXI_CW_LOCK         :2;      ///<BIT [17:16] ECU_DAB_AXI_CW_LOCK
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_DAB_AXI_WR_BUFFERABLE   :1;      ///<BIT [19] ECU_DAB_AXI_WR_BUFFERABLE
        uint32_t ECU_DAB_AXI_CW_PROT         :3;      ///<BIT [22:20] ECU_DAB_AXI_CW_PROT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DAB_AXI_CW_MAXRSP       :5;      ///<BIT [28:24] ECU_DAB_AXI_CW_MAXRSP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiReadCfg3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_AXI_CW_ID               :4;      ///<BIT [3:0] ECU_AXI_CW_ID
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t ECU_AXI_CW_LEN              :8;      ///<BIT [15:8] ECU_AXI_CW_LEN
        uint32_t ECU_AXI_CW_LOCK             :2;      ///<BIT [17:16] ECU_AXI_CW_LOCK
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_AXI_WR_BUFFERABLE       :1;      ///<BIT [19] ECU_AXI_WR_BUFFERABLE
        uint32_t ECU_AXI_CW_PROT             :3;      ///<BIT [22:20] ECU_AXI_CW_PROT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_AXI_CW_MAXRSP           :5;      ///<BIT [28:24] ECU_AXI_CW_MAXRSP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiCfg1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ETC_AIC_TBL_0           :3;      ///<BIT [2:0] ECU_ETC_AIC_TBL_0
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t ECU_ETC_AIC_TBL_1           :3;      ///<BIT [6:4] ECU_ETC_AIC_TBL_1
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_ETC_AIC_TBL_2           :3;      ///<BIT [10:8] ECU_ETC_AIC_TBL_2
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t ECU_ETC_AIC_TBL_3           :3;      ///<BIT [14:12] ECU_ETC_AIC_TBL_3
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_ETC_AIC_TBL_4           :3;      ///<BIT [18:16] ECU_ETC_AIC_TBL_4
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t ECU_ETC_AIC_TBL_5           :3;      ///<BIT [22:20] ECU_ETC_AIC_TBL_5
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_ETC_AIC_TBL_6           :3;      ///<BIT [26:24] ECU_ETC_AIC_TBL_6
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t ECU_ETC_AIC_TBL_7           :3;      ///<BIT [30:28] ECU_ETC_AIC_TBL_7
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuEtcAicTbl07_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_SOL_THR_0           :11;     ///<BIT [10:0] ECU_DEC_SOL_THR_0
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t ECU_DEC_SOL_THR_1           :11;     ///<BIT [26:16] ECU_DEC_SOL_THR_1
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} EcuDecSolThrP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t ECU_HWLL_AXI_CW_LEN         :8;      ///<BIT [15:8] ECU_HWLL_AXI_CW_LEN
        uint32_t ECU_HWLL_AXI_CW_LOCK        :2;      ///<BIT [17:16] ECU_HWLL_AXI_CW_LOCK
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_HWLL_AXI_WR_BUFFERABLE  :1;      ///<BIT [19] ECU_HWLL_AXI_WR_BUFFERABLE
        uint32_t ECU_HWLL_AXI_CW_PROT        :3;      ///<BIT [22:20] ECU_HWLL_AXI_CW_PROT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_HWLL_AXI_CW_MAXRSP      :5;      ///<BIT [28:24] ECU_HWLL_AXI_CW_MAXRSP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiReadCfg5_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] ecu_max_au_err_thr
        uint32_t RSVD_12_17                  :6;      ///<BIT [17:12] rsvd_12_17
        uint32_t ECU_META_AUX_RCVR           :1;      ///<BIT [18] ECU_META_AUX_RCVR
        uint32_t RSVD_19                     :1;      ///<BIT [19] ecu_hwll_meta_read_skip_en
        uint32_t RSVD_20                     :1;      ///<BIT [20] ecu_swll_meta_read_skip_en
        uint32_t RSVD_21                     :1;      ///<BIT [21] ecu_sqcr_aux_parity_chk_en
        uint32_t RSVD_22                     :1;      ///<BIT [22] ecu_flc_ll_parity_chk_en
        uint32_t RSVD_23                     :1;      ///<BIT [23] ecu_send_uncorr_toddr
        uint32_t RSVD_24                     :1;      ///<BIT [24] ecu_mpecc_xor_hlba_sel
        uint32_t RSVD_25                     :1;      ///<BIT [25] ecu_send_uncorr_histo_ecnt
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] ecu_soft_info_if_type
        uint32_t RSVD_28                     :1;      ///<BIT [28] rsvd_28
        uint32_t RSVD_29                     :1;      ///<BIT [29] ecu_force_raid_buf_clk
        uint32_t RSVD_30                     :1;      ///<BIT [30] ecu_fifo_core_clock_gate_enable
        uint32_t RSVD_31                     :1;      ///<BIT [31] ecu_force_ec_clk
    } b;
} EcuControlAndCfg1_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] ecu_etc_isoch_tmp
        uint32_t RSVD_12_29                  :18;     ///<BIT [29:12] rsvd_12_29
        uint32_t ECU_ETC_HRN_EN              :1;      ///<BIT [30] ECU_ETC_HRN_EN
        uint32_t RSVD_31                     :1;      ///<BIT [31] ecu_etc_isochronous_mode
    } b;
} EcuControlAndCfg2_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ETC_FAIRNESS_AU_BDG     :2;      ///<BIT [1:0] ECU_ETC_FAIRNESS_AU_BDG
        uint32_t RSVD_2_13                   :12;     ///<BIT [13:2] ecu_etc_isoch_au_bdg
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} EcuControlAndCfg3_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t ECU_SCR_SEED_MAP_SEL        :1;      ///<BIT [16] ECU_SCR_SEED_MAP_SEL
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} EcuControlAndCfg4_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_SEP_MODE_BASE_ADDR_39_32 :8;      ///<BIT [7:0] ECU_SEP_MODE_BASE_ADDR_39_32
        uint32_t ECU_SEP_MODE_SCALE_FACTOR   :2;      ///<BIT [9:8] ECU_SEP_MODE_SCALE_FACTOR
        uint32_t RSVD_10                     :1;      ///<BIT [10] rsvd_10
        uint32_t ECU_SEP_MODE_STEP_SIZE      :5;      ///<BIT [15:11] ECU_SEP_MODE_STEP_SIZE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} EcuSepModeCfg2_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_REG_SSD_ERR_BASE_ADDR_39_32 :8;      ///<BIT [7:0] ECU_REG_SSD_ERR_BASE_ADDR_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuSsdErrBaseAddr3932_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_EN                 :1;      ///<BIT [0] ECU_RAID_EN
        uint32_t RSVD_1_4                    :4;      ///<BIT [4:1] rsvd_1_4
        uint32_t ECU_RAID_CFG                :4;      ///<BIT [8:5] ECU_RAID_CFG
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} EcuRaidControlAndStatus0_t;

/// @brief 0xD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_INT_BUF_NUM_SLOT   :9;      ///<BIT [8:0] ECU_RAID_INT_BUF_NUM_SLOT
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t ECU_RAID_EXT_BUF_NUM_SLOT   :12;     ///<BIT [27:16] ECU_RAID_EXT_BUF_NUM_SLOT
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} EcuRaidBufferCfg1_t;

/// @brief 0xD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_8                    :9;      ///<BIT [8:0] ecu_raid_addr_ptr
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] rsvd_9_11
        uint32_t ECU_RAID_BUF_SLOT_SIZE      :14;     ///<BIT [25:12] ECU_RAID_BUF_SLOT_SIZE
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} EcuRaidBufferCfg2_t;

/// @brief 0xE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_EXT_BUF_BADDR_39_32 :8;      ///<BIT [7:0] ECU_RAID_EXT_BUF_BADDR_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuRaidBufferCfg4_t;

/// @brief 0x150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t RSVD_6                      :1;      ///<BIT [6] ecu_fw_rrd_en
        uint32_t ECU_HWLL_ABORT_ON_DEC_ERR   :1;      ///<BIT [7] ECU_HWLL_ABORT_ON_DEC_ERR
        uint32_t RSVD_8                      :1;      ///<BIT [8] ecu_hwll_error_code_mask
        uint32_t RSVD_9_21                   :13;     ///<BIT [21:9] rsvd_9_21
        uint32_t ECU_HWLL_ERROR_AVT_PTR      :7;      ///<BIT [28:22] ECU_HWLL_ERROR_AVT_PTR
        uint32_t ECU_HWLL_PRE_FETCH_Q_EMPTY  :1;      ///<BIT [29] ECU_HWLL_PRE_FETCH_Q_EMPTY
        uint32_t RSVD_30                     :1;      ///<BIT [30] ecu_hwll_remote_pre_fetch_q_empty
        uint32_t ECU_HWLL_ABORT_FINISHED     :1;      ///<BIT [31] ECU_HWLL_ABORT_FINISHED
    } b;
} HwRrdControlReg_t;

/// @brief 0x154
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_HWLL_ERROR_CMD_ID_SAVED :1;      ///<BIT [0] ECU_HWLL_ERROR_CMD_ID_SAVED
        uint32_t ECU_HWLL_ERROR_CMD_ID       :9;      ///<BIT [9:1] ECU_HWLL_ERROR_CMD_ID
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t ECU_HWLL_CLEAN_CMD_ID       :9;      ///<BIT [24:16] ECU_HWLL_CLEAN_CMD_ID
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} HwllErrorStatus1_t;

/// @brief 0x158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_HWLL_FETCH_ENABLE       :1;      ///<BIT [0] ECU_HWLL_FETCH_ENABLE
        uint32_t ECU_HWLL_FETCH_RESET        :1;      ///<BIT [1] ECU_HWLL_FETCH_RESET
        uint32_t ECU_HWLL_PENDING_CLEAR      :1;      ///<BIT [2] ECU_HWLL_PENDING_CLEAR
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} HwllFetchControlSignals_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_AXI0_ID_ERR_INT         :1;      ///<BIT [0] ECU_AXI0_ID_ERR_INT
        uint32_t ECU_AXI0_PAR_ERR_INT        :1;      ///<BIT [1] ECU_AXI0_PAR_ERR_INT
        uint32_t ECU_AXI0_RD_RESP_ERR_INT    :1;      ///<BIT [2] ECU_AXI0_RD_RESP_ERR_INT
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t ECU_AXI0_RD_BLEN_ERR_INT    :1;      ///<BIT [4] ECU_AXI0_RD_BLEN_ERR_INT
        uint32_t ECU_AXI0_WR_RESP_ERR_INT    :1;      ///<BIT [5] ECU_AXI0_WR_RESP_ERR_INT
        uint32_t RSVD_6                      :1;      ///<BIT [6] rsvd_6
        uint32_t ECU_AXI0_WR_ID_ERR_INT      :1;      ///<BIT [7] ECU_AXI0_WR_ID_ERR_INT
        uint32_t ECU_AXI1_RD_ID_ERR_INT      :1;      ///<BIT [8] ECU_AXI1_RD_ID_ERR_INT
        uint32_t ECU_AXI1_RD_PAR_ERR_INT     :1;      ///<BIT [9] ECU_AXI1_RD_PAR_ERR_INT
        uint32_t ECU_AXI1_RD_SLAVE_ERR_INT   :1;      ///<BIT [10] ECU_AXI1_RD_SLAVE_ERR_INT
        uint32_t ECU_AXI1_RD_DECODE_ERR_INT  :1;      ///<BIT [11] ECU_AXI1_RD_DECODE_ERR_INT
        uint32_t ECU_AXI1_RD_BLEN_ERR_INT    :1;      ///<BIT [12] ECU_AXI1_RD_BLEN_ERR_INT
        uint32_t ECU_AXI1_WR_SLAVE_ERR_INT   :1;      ///<BIT [13] ECU_AXI1_WR_SLAVE_ERR_INT
        uint32_t ECU_AXI1_WR_DECODE_ERR_INT  :1;      ///<BIT [14] ECU_AXI1_WR_DECODE_ERR_INT
        uint32_t ECU_AXI1_WR_ID_ERR_INT      :1;      ///<BIT [15] ECU_AXI1_WR_ID_ERR_INT
        uint32_t ECU_AXI2_RD_ID_ERR_INT      :1;      ///<BIT [16] ECU_AXI2_RD_ID_ERR_INT
        uint32_t ECU_AXI2_RD_PAR_ERR_INT     :1;      ///<BIT [17] ECU_AXI2_RD_PAR_ERR_INT
        uint32_t ECU_AXI2_RD_SLAVE_ERR_INT   :1;      ///<BIT [18] ECU_AXI2_RD_SLAVE_ERR_INT
        uint32_t ECU_AXI2_RD_DECODE_ERR_INT  :1;      ///<BIT [19] ECU_AXI2_RD_DECODE_ERR_INT
        uint32_t ECU_AXI2_RD_BLEN_ERR_INT    :1;      ///<BIT [20] ECU_AXI2_RD_BLEN_ERR_INT
        uint32_t ECU_AXI2_WR_SLAVE_ERR_INT   :1;      ///<BIT [21] ECU_AXI2_WR_SLAVE_ERR_INT
        uint32_t ECU_AXI2_WR_DECODE_ERR_INT  :1;      ///<BIT [22] ECU_AXI2_WR_DECODE_ERR_INT
        uint32_t ECU_AXI2_WR_ID_ERR_INT      :1;      ///<BIT [23] ECU_AXI2_WR_ID_ERR_INT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} EcuAxiIntr1_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_SWAP_CTRL_ERR_INT  :1;      ///<BIT [0] ECU_RAID_SWAP_CTRL_ERR_INT
        uint32_t ECU_ENC_ECU_LL_DPP_ERR_INT  :1;      ///<BIT [1] ECU_ENC_ECU_LL_DPP_ERR_INT
        uint32_t ECU_ENC_LL_ERR_INT          :1;      ///<BIT [2] ECU_ENC_LL_ERR_INT
        uint32_t ECU_ENC_AU_ID_DPP_ERR_INT   :1;      ///<BIT [3] ECU_ENC_AU_ID_DPP_ERR_INT
        uint32_t ECU_DEC_CMEM_ERR_INT        :4;      ///<BIT [7:4] ECU_DEC_CMEM_ERR_INT
        uint32_t ECU_DEC_ECU_LL_DPP_ERR_INT  :1;      ///<BIT [8] ECU_DEC_ECU_LL_DPP_ERR_INT
        uint32_t ECU_DEC_LL_ERR_INT          :1;      ///<BIT [9] ECU_DEC_LL_ERR_INT
        uint32_t ECU_DEC_AU_ID_DPP_ERR_INT   :1;      ///<BIT [10] ECU_DEC_AU_ID_DPP_ERR_INT
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} EcuAxiIntr2_t;

/// @brief 0x220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_MPECC_ERR_HOST_INDEX :6;      ///<BIT [5:0] ECU_ENC_MPECC_ERR_HOST_INDEX
        uint32_t ECU_ENC_MPECC_ERR_MORE_THAN_1 :1;      ///<BIT [6] ECU_ENC_MPECC_ERR_MORE_THAN_1
        uint32_t RSVD_7_30                   :24;     ///<BIT [30:7] rsvd_7_30
        uint32_t ECU_ENC_MPECC_ERR_DATA_TYPE :1;      ///<BIT [31] ECU_ENC_MPECC_ERR_DATA_TYPE
    } b;
} MpeccStatus0_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_SCR_DPP_ERR_INJ     :1;      ///<BIT [0] ECU_ENC_SCR_DPP_ERR_INJ
        uint32_t ECU_ENC_MCRC_DPP_ERR_INJ    :1;      ///<BIT [1] ECU_ENC_MCRC_DPP_ERR_INJ
        uint32_t ECU_DEC_SCR_DPP_ERR_INJ     :1;      ///<BIT [2] ECU_DEC_SCR_DPP_ERR_INJ
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuScrMcrcDppErrInj_t;

/// @brief 0x80C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_DEC_CONFIG_RD_SEL   :3;      ///<BIT [2:0] ECU_ITR_DEC_CONFIG_RD_SEL
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t ECU_ITR_DEC_CONFIG_CODESEL_0 :1;      ///<BIT [8] ECU_ITR_DEC_CONFIG_CODESEL_0
        uint32_t ECU_ITR_DEC_CONFIG_RD_WRB   :1;      ///<BIT [9] ECU_ITR_DEC_CONFIG_RD_WRB
        uint32_t ECU_ITR_DEC_CONFIG_MODE_ON  :1;      ///<BIT [10] ECU_ITR_DEC_CONFIG_MODE_ON
        uint32_t ECU_ITR_DEC_CONFIG_RDY      :1;      ///<BIT [11] ECU_ITR_DEC_CONFIG_RDY
        uint32_t ECU_ITR_DEC_CONFIG_CODESEL_1 :1;      ///<BIT [12] ECU_ITR_DEC_CONFIG_CODESEL_1
        uint32_t RSVD_13_14                  :2;      ///<BIT [14:13] rsvd_13_14
        uint32_t ECU_ITR_DEC_CONFIG_INIT     :1;      ///<BIT [15] ECU_ITR_DEC_CONFIG_INIT
        uint32_t RSVD_16                     :1;      ///<BIT [16] rsvd_16
        uint32_t ECU_ITR_DEC_CFG_CRC_ERROR   :1;      ///<BIT [17] ECU_ITR_DEC_CFG_CRC_ERROR
        uint32_t ECU_ITR_DEC_CFG_AXI_ERROR   :1;      ///<BIT [18] ECU_ITR_DEC_CFG_AXI_ERROR
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} EcuSchDnlDecAcc_t;

/// @brief 0x810
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t ECU_ITR_ENC_CONFIG_CODESEL_0 :1;      ///<BIT [8] ECU_ITR_ENC_CONFIG_CODESEL_0
        uint32_t ECU_ITR_ENC_CONFIG_RD_WRB   :1;      ///<BIT [9] ECU_ITR_ENC_CONFIG_RD_WRB
        uint32_t ECU_ITR_ENC_CONFIG_MODE_ON  :1;      ///<BIT [10] ECU_ITR_ENC_CONFIG_MODE_ON
        uint32_t ECU_ITR_ENC_CONFIG_RDY      :1;      ///<BIT [11] ECU_ITR_ENC_CONFIG_RDY
        uint32_t ECU_ITR_ENC_CONFIG_CODESEL_1 :1;      ///<BIT [12] ECU_ITR_ENC_CONFIG_CODESEL_1
        uint32_t RSVD_13                     :1;      ///<BIT [13] rsvd_13
        uint32_t ECU_ITR_ENC_CONFIG_BUSY     :1;      ///<BIT [14] ECU_ITR_ENC_CONFIG_BUSY
        uint32_t ECU_ITR_ENC_CONFIG_INIT     :1;      ///<BIT [15] ECU_ITR_ENC_CONFIG_INIT
        uint32_t ECU_ITR_ENC_CFG_CRC_ERROR   :1;      ///<BIT [16] ECU_ITR_ENC_CFG_CRC_ERROR
        uint32_t ECU_ITR_ENC_CFG_OVERFLOW_ERROR :1;      ///<BIT [17] ECU_ITR_ENC_CFG_OVERFLOW_ERROR
        uint32_t ECU_ITR_ENC_CFG_AXI_ERROR   :1;      ///<BIT [18] ECU_ITR_ENC_CFG_AXI_ERROR
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} EcuSchDnlEncAcc_t;

/// @brief 0x818
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_PARITY_LEN_0        :9;      ///<BIT [8:0] ECU_ITR_PARITY_LEN_0
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t ECU_ITR_PARITY_LEN_1        :9;      ///<BIT [24:16] ECU_ITR_PARITY_LEN_1
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} LdpcCode01ParityLength_t;

/// @brief 0x81C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_CW_LEN_0            :12;     ///<BIT [11:0] ECU_ITR_CW_LEN_0
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t ECU_ITR_CW_LEN_1            :12;     ///<BIT [27:16] ECU_ITR_CW_LEN_1
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} LdpcCode01CodewordLength_t;

/// @brief 0x830
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_IDEC_CPA_TGT_ITER   :4;      ///<BIT [3:0] ECU_DEC_IDEC_CPA_TGT_ITER
        uint32_t ECU_DEC_IDEC_CPA_OFFSET     :5;      ///<BIT [8:4] ECU_DEC_IDEC_CPA_OFFSET
        uint32_t ECU_DEC_IDEC_CFG_CPA_EN     :1;      ///<BIT [9] ECU_DEC_IDEC_CFG_CPA_EN
        uint32_t ECU_DEC_IDEC_CFG_EAT_EN     :1;      ///<BIT [10] ECU_DEC_IDEC_CFG_EAT_EN
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t ECU_ITR_IDEC_ERR_CNT_W_PAR  :1;      ///<BIT [12] ECU_ITR_IDEC_ERR_CNT_W_PAR
        uint32_t RSVD_13                     :1;      ///<BIT [13] ecu_itr_idec_keep_par_1bit
        uint32_t RSVD_14                     :1;      ///<BIT [14] ecu_itr_idec_keep_par_2bit
        uint32_t ECU_DEC_IDEC_DBG_HALT_SEL   :1;      ///<BIT [15] ECU_DEC_IDEC_DBG_HALT_SEL
        uint32_t ECU_DEC_IDEC_DBG_CORE_EN    :4;      ///<BIT [19:16] ECU_DEC_IDEC_DBG_CORE_EN
        uint32_t RSVD_20                     :1;      ///<BIT [20] ecu_dec_rrd_cfg_sdm
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} IdecGlobalConfig0_t;

/// @brief 0x834
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_FRT_THR             :13;     ///<BIT [12:0] ECU_DEC_FRT_THR
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] rsvd_13_31
    } b;
} IdecGlobalConfig1_t;

/// @brief 0x8C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] itr_rdec_err_cnt_w_par
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t RSVD_4                      :1;      ///<BIT [4] itr_rdec_cw_found_en
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t ECU_DEC_RDEC_CFG_FRT_EAT_EN :1;      ///<BIT [8] ECU_DEC_RDEC_CFG_FRT_EAT_EN
        uint32_t ECU_DEC_RDEC_CFG_DRT_EAT_EN :1;      ///<BIT [9] ECU_DEC_RDEC_CFG_DRT_EAT_EN
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t ECU_DEC_RDEC_LLR_LUT_DW0    :5;      ///<BIT [20:16] ECU_DEC_RDEC_LLR_LUT_DW0
        uint32_t ECU_DEC_RDEC_LLR_LUT_DW1    :5;      ///<BIT [25:21] ECU_DEC_RDEC_LLR_LUT_DW1
        uint32_t RSVD_26_29                  :4;      ///<BIT [29:26] rsvd_26_29
        uint32_t ECU_DEC_RDEC_DBG_CORE_EN    :2;      ///<BIT [31:30] ECU_DEC_RDEC_DBG_CORE_EN
    } b;
} RdecGlobalConfig0_t;

/// @brief 0x8C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_RRD_LLR_LUT_DW3     :5;      ///<BIT [4:0] ECU_DEC_RRD_LLR_LUT_DW3
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t ECU_DEC_RRD_LLR_LUT_DW2     :5;      ///<BIT [12:8] ECU_DEC_RRD_LLR_LUT_DW2
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t ECU_DEC_RRD_LLR_LUT_DW1     :5;      ///<BIT [20:16] ECU_DEC_RRD_LLR_LUT_DW1
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t ECU_DEC_RRD_LLR_LUT_DW0     :5;      ///<BIT [28:24] ECU_DEC_RRD_LLR_LUT_DW0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} RdecGlobalConfig1_t;

/// @brief 0x8C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_RDEC_Q_SCALE_B_DRT  :8;      ///<BIT [7:0] ECU_DEC_RDEC_Q_SCALE_B_DRT
        uint32_t ECU_DEC_RDEC_Q_SCALE_A_DRT  :4;      ///<BIT [11:8] ECU_DEC_RDEC_Q_SCALE_A_DRT
        uint32_t ECU_DEC_RDEC_Q_SCALE_B_RGL  :8;      ///<BIT [19:12] ECU_DEC_RDEC_Q_SCALE_B_RGL
        uint32_t ECU_DEC_RDEC_Q_SCALE_A_RGL  :4;      ///<BIT [23:20] ECU_DEC_RDEC_Q_SCALE_A_RGL
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} RdecGlobalConfig2_t;

/// @brief 0x910
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_STAGE1_DBG_CORE_EN  :3;      ///<BIT [2:0] ECU_ENC_STAGE1_DBG_CORE_EN
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuEncCfg_t;

/// @brief 0x984
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_SCHEDULER_CFG_MODE  :2;      ///<BIT [1:0] ECU_ITR_SCHEDULER_CFG_MODE
        uint32_t ECU_ITR_SCHEDULER_CFG_CODE_SEL :1;      ///<BIT [2] ECU_ITR_SCHEDULER_CFG_CODE_SEL
        uint32_t ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL :1;      ///<BIT [3] ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] rsvd_4_15
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_SZ :16;     ///<BIT [31:16] ECU_EC_CORE_CODE_FROM_AXI_SZ
    } b;
} EcuSchDnlCfg_t;

/// @brief 0x988
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_SCH_DNL_DEC_ROM_CODE_SIZE :13;     ///<BIT [12:0] ECU_SCH_DNL_DEC_ROM_CODE_SIZE
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t ECU_SCH_DNL_ENC_ROM_CODE_SIZE :13;     ///<BIT [28:16] ECU_SCH_DNL_ENC_ROM_CODE_SIZE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuSchDnlRomCodeSize_t;

/// @brief 0x990
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_15_0 :16;     ///<BIT [15:0] ECU_EC_CORE_CODE_FROM_AXI_ADDR_15_0
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_31_16 :16;     ///<BIT [31:16] ECU_EC_CORE_CODE_FROM_AXI_ADDR_31_16
    } b;
} EcuSchDnlExtCodeBaddr310_t;

/// @brief 0x994
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_0 :7;      ///<BIT [6:0] ECU_DEC_MAX_NUM_ITER_IDEC_1B_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_1 :7;      ///<BIT [14:8] ECU_DEC_MAX_NUM_ITER_IDEC_1B_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_2 :7;      ///<BIT [22:16] ECU_DEC_MAX_NUM_ITER_IDEC_1B_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_3 :7;      ///<BIT [30:24] ECU_DEC_MAX_NUM_ITER_IDEC_1B_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterIdec1b_t;

/// @brief 0x99C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_0 :7;      ///<BIT [6:0] ECU_DEC_MAX_NUM_ITER_RDEC_FRT_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_1 :7;      ///<BIT [14:8] ECU_DEC_MAX_NUM_ITER_RDEC_FRT_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_2 :7;      ///<BIT [22:16] ECU_DEC_MAX_NUM_ITER_RDEC_FRT_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_3 :7;      ///<BIT [30:24] ECU_DEC_MAX_NUM_ITER_RDEC_FRT_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterRdecFrt_t;

/// @brief 0x9A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_0 :7;      ///<BIT [6:0] ECU_DEC_MAX_NUM_ITER_RDEC_DRT_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_1 :7;      ///<BIT [14:8] ECU_DEC_MAX_NUM_ITER_RDEC_DRT_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_2 :7;      ///<BIT [22:16] ECU_DEC_MAX_NUM_ITER_RDEC_DRT_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_3 :7;      ///<BIT [30:24] ECU_DEC_MAX_NUM_ITER_RDEC_DRT_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterRdecDrt_t;

/// @brief 0x9A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_39_32 :8;      ///<BIT [7:0] ECU_EC_CORE_CODE_FROM_AXI_ADDR_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuSchDnlExtCodeBaddr3932_t;

/// @brief 0x1000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_CFG             :1;      ///<BIT [0] ECU_DEC_DRT_CFG
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t RSVD_8_13                   :6;      ///<BIT [13:8] ecu_dec_drt_bbld_thr
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] rsvd_14_31
    } b;
} DeepRetryCfgRegister_t;

/// @brief 0x1048
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RRT_DREM_BADDR_CWM_H    :8;      ///<BIT [7:0] ECU_RRT_DREM_BADDR_CWM_H
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CwmExternalMemoryRegisterH_t;

/// @brief 0x1050
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RRT_DREM_BADDR_BIM_H    :8;      ///<BIT [7:0] ECU_RRT_DREM_BADDR_BIM_H
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} BimExternalMemoryRegisterH_t;

/// @brief 0x1144
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_0 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister0_t;

/// @brief 0x1148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_1 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_1
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister1_t;

/// @brief 0x114C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_2 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_2
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister2_t;

/// @brief 0x1150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_3 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_3
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister3_t;

/// @brief 0x1154
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_4 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_4
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister4_t;

/// @brief 0x1158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_5 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_5
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister5_t;

/// @brief 0x115C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_6 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_6
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister6_t;

/// @brief 0x1160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_7 :1;      ///<BIT [0] ECU_DEC_DRT_HIST_CMD_ETRY_7
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister7_t;

/// @brief 0x1164
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_0 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_0
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister0_t;

/// @brief 0x1168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_1 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_1
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister1_t;

/// @brief 0x116C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_2 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_2
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister2_t;

/// @brief 0x1170
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_3 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_3
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister3_t;

/// @brief 0x1174
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_4 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_4
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister4_t;

/// @brief 0x1178
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_5 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_5
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister5_t;

/// @brief 0x117C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_6 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_6
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister6_t;

/// @brief 0x1180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_7 :2;      ///<BIT [1:0] ECU_DEC_DRT_HIST_STT_ETRY_7
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister7_t;

/// @brief 0x1184
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_0 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_0
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister0_t;

/// @brief 0x1188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_1 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_1
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister1_t;

/// @brief 0x118C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_2 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_2
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister2_t;

/// @brief 0x1190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_3 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_3
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister3_t;

/// @brief 0x1194
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_4 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_4
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister4_t;

/// @brief 0x1198
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_5 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_5
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister5_t;

/// @brief 0x119C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_6 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_6
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister6_t;

/// @brief 0x11A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_7 :15;     ///<BIT [14:0] ECU_DEC_DRT_HIST_DATA_ETRY_7
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister7_t;

/// @brief 0x1A4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_0    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_0
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable0_t;

/// @brief 0x1A50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_1    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_1
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable1_t;

/// @brief 0x1A54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_2    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_2
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable2_t;

/// @brief 0x1A58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_3    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_3
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable3_t;

/// @brief 0x1A5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_4    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_4
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable4_t;

/// @brief 0x1A60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_5    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_5
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable5_t;

/// @brief 0x1A64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_6    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_6
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable6_t;

/// @brief 0x1A68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_7    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_7
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable7_t;

/// @brief 0x1A6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_8    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_8
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable8_t;

/// @brief 0x1A70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_9    :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_9
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable9_t;

/// @brief 0x1A74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_10   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_10
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable10_t;

/// @brief 0x1A78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_11   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_11
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable11_t;

/// @brief 0x1A7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_12   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_12
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable12_t;

/// @brief 0x1A80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_13   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_13
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable13_t;

/// @brief 0x1A84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_14   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_14
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable14_t;

/// @brief 0x1A88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_15   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_15
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable15_t;

/// @brief 0x1A8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_16   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_16
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable16_t;

/// @brief 0x1A90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_17   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_17
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable17_t;

/// @brief 0x1A94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_18   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_18
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable18_t;

/// @brief 0x1A98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_19   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_19
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable19_t;

/// @brief 0x1A9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_20   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_20
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable20_t;

/// @brief 0x1AA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_21   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_21
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable21_t;

/// @brief 0x1AA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_22   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_22
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable22_t;

/// @brief 0x1AA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_23   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_23
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable23_t;

/// @brief 0x1AAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_24   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_24
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable24_t;

/// @brief 0x1AB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_25   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_25
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable25_t;

/// @brief 0x1AB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_26   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_26
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable26_t;

/// @brief 0x1AB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_27   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_27
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable27_t;

/// @brief 0x1ABC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_28   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_28
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable28_t;

/// @brief 0x1AC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_29   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_29
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable29_t;

/// @brief 0x1AC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_30   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_30
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable30_t;

/// @brief 0x1AC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_31   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_31
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable31_t;

/// @brief 0x1ACC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_32   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_32
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable32_t;

/// @brief 0x1AD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_33   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_33
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable33_t;

/// @brief 0x1AD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_34   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_34
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable34_t;

/// @brief 0x1AD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_35   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_35
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable35_t;

/// @brief 0x1ADC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_36   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_36
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable36_t;

/// @brief 0x1AE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_37   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_37
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable37_t;

/// @brief 0x1AE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_38   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_38
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable38_t;

/// @brief 0x1AE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_39   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_39
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable39_t;

/// @brief 0x1AEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_40   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_40
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable40_t;

/// @brief 0x1AF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_41   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_41
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable41_t;

/// @brief 0x1AF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_42   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_42
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable42_t;

/// @brief 0x1AF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_43   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_43
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable43_t;

/// @brief 0x1AFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_44   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_44
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable44_t;

/// @brief 0x1B00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_45   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_45
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable45_t;

/// @brief 0x1B04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_46   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_46
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable46_t;

/// @brief 0x1B08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_47   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_47
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable47_t;

/// @brief 0x1B0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_48   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_48
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable48_t;

/// @brief 0x1B10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_49   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_49
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable49_t;

/// @brief 0x1B14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_50   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_50
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable50_t;

/// @brief 0x1B18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_51   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_51
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable51_t;

/// @brief 0x1B1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_52   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_52
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable52_t;

/// @brief 0x1B20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_53   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_53
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable53_t;

/// @brief 0x1B24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_54   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_54
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable54_t;

/// @brief 0x1B28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_55   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_55
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable55_t;

/// @brief 0x1B2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_56   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_56
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable56_t;

/// @brief 0x1B30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_57   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_57
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable57_t;

/// @brief 0x1B34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_58   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_58
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable58_t;

/// @brief 0x1B38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_59   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_59
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable59_t;

/// @brief 0x1B3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_60   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_60
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable60_t;

/// @brief 0x1B40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_61   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_61
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable61_t;

/// @brief 0x1B44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_62   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_62
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable62_t;

/// @brief 0x1B48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_63   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_63
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable63_t;

/// @brief 0x1B4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_64   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_64
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable64_t;

/// @brief 0x1B50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_65   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_65
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable65_t;

/// @brief 0x1B54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_66   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_66
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable66_t;

/// @brief 0x1B58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_67   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_67
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable67_t;

/// @brief 0x1B5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_68   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_68
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable68_t;

/// @brief 0x1B60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_69   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_69
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable69_t;

/// @brief 0x1B64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_70   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_70
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable70_t;

/// @brief 0x1B68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_71   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_71
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable71_t;

/// @brief 0x1B6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_72   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_72
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable72_t;

/// @brief 0x1B70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_73   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_73
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable73_t;

/// @brief 0x1B74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_74   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_74
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable74_t;

/// @brief 0x1B78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_75   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_75
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable75_t;

/// @brief 0x1B7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_76   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_76
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable76_t;

/// @brief 0x1B80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_77   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_77
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable77_t;

/// @brief 0x1B84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_78   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_78
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable78_t;

/// @brief 0x1B88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_79   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_79
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable79_t;

/// @brief 0x1B8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_80   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_80
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable80_t;

/// @brief 0x1B90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_81   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_81
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable81_t;

/// @brief 0x1B94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_82   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_82
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable82_t;

/// @brief 0x1B98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_83   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_83
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable83_t;

/// @brief 0x1B9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_84   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_84
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable84_t;

/// @brief 0x1BA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_85   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_85
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable85_t;

/// @brief 0x1BA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_86   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_86
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable86_t;

/// @brief 0x1BA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_87   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_87
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable87_t;

/// @brief 0x1BAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_88   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_88
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable88_t;

/// @brief 0x1BB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_89   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_89
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable89_t;

/// @brief 0x1BB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_90   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_90
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable90_t;

/// @brief 0x1BB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_91   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_91
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable91_t;

/// @brief 0x1BBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_92   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_92
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable92_t;

/// @brief 0x1BC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_93   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_93
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable93_t;

/// @brief 0x1BC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_94   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_94
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable94_t;

/// @brief 0x1BC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_95   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_95
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable95_t;

/// @brief 0x1BCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_96   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_96
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable96_t;

/// @brief 0x1BD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_97   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_97
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable97_t;

/// @brief 0x1BD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_98   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_98
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable98_t;

/// @brief 0x1BD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_99   :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_99
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable99_t;

/// @brief 0x1BDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_100  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_100
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable100_t;

/// @brief 0x1BE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_101  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_101
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable101_t;

/// @brief 0x1BE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_102  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_102
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable102_t;

/// @brief 0x1BE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_103  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_103
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable103_t;

/// @brief 0x1BEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_104  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_104
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable104_t;

/// @brief 0x1BF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_105  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_105
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable105_t;

/// @brief 0x1BF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_106  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_106
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable106_t;

/// @brief 0x1BF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_107  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_107
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable107_t;

/// @brief 0x1BFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_108  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_108
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable108_t;

/// @brief 0x1C00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_109  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_109
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable109_t;

/// @brief 0x1C04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_110  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_110
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable110_t;

/// @brief 0x1C08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_111  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_111
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable111_t;

/// @brief 0x1C0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_112  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_112
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable112_t;

/// @brief 0x1C10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_113  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_113
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable113_t;

/// @brief 0x1C14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_114  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_114
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable114_t;

/// @brief 0x1C18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_115  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_115
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable115_t;

/// @brief 0x1C1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_116  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_116
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable116_t;

/// @brief 0x1C20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_117  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_117
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable117_t;

/// @brief 0x1C24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_118  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_118
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable118_t;

/// @brief 0x1C28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_119  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_119
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable119_t;

/// @brief 0x1C2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_120  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_120
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable120_t;

/// @brief 0x1C30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_121  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_121
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable121_t;

/// @brief 0x1C34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_122  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_122
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable122_t;

/// @brief 0x1C38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_123  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_123
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable123_t;

/// @brief 0x1C3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_124  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_124
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable124_t;

/// @brief 0x1C40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_125  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_125
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable125_t;

/// @brief 0x1C44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_126  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_126
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable126_t;

/// @brief 0x1C48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_127  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_127
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable127_t;

/// @brief 0x1C4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_128  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_128
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable128_t;

/// @brief 0x1C50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_129  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_129
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable129_t;

/// @brief 0x1C54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_130  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_130
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable130_t;

/// @brief 0x1C58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_131  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_131
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable131_t;

/// @brief 0x1C5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_132  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_132
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable132_t;

/// @brief 0x1C60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_133  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_133
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable133_t;

/// @brief 0x1C64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_134  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_134
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable134_t;

/// @brief 0x1C68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_135  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_135
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable135_t;

/// @brief 0x1C6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_136  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_136
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable136_t;

/// @brief 0x1C70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_137  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_137
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable137_t;

/// @brief 0x1C74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_138  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_138
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable138_t;

/// @brief 0x1C78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_139  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_139
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable139_t;

/// @brief 0x1C7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_140  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_140
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable140_t;

/// @brief 0x1C80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_141  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_141
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable141_t;

/// @brief 0x1C84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_142  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_142
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable142_t;

/// @brief 0x1C88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_143  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_143
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable143_t;

/// @brief 0x1C8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_144  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_144
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable144_t;

/// @brief 0x1C90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_145  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_145
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable145_t;

/// @brief 0x1C94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_146  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_146
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable146_t;

/// @brief 0x1C98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_147  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_147
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable147_t;

/// @brief 0x1C9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_148  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_148
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable148_t;

/// @brief 0x1CA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_149  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_149
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable149_t;

/// @brief 0x1CA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_150  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_150
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable150_t;

/// @brief 0x1CA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_151  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_151
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable151_t;

/// @brief 0x1CAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_152  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_152
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable152_t;

/// @brief 0x1CB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_153  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_153
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable153_t;

/// @brief 0x1CB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_154  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_154
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable154_t;

/// @brief 0x1CB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_155  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_155
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable155_t;

/// @brief 0x1CBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_156  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_156
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable156_t;

/// @brief 0x1CC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_157  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_157
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable157_t;

/// @brief 0x1CC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_158  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_158
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable158_t;

/// @brief 0x1CC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_159  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_159
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable159_t;

/// @brief 0x1CCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_160  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_160
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable160_t;

/// @brief 0x1CD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_161  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_161
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable161_t;

/// @brief 0x1CD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_162  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_162
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable162_t;

/// @brief 0x1CD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_163  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_163
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable163_t;

/// @brief 0x1CDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_164  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_164
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable164_t;

/// @brief 0x1CE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_165  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_165
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable165_t;

/// @brief 0x1CE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_166  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_166
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable166_t;

/// @brief 0x1CE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_167  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_167
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable167_t;

/// @brief 0x1CEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_168  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_168
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable168_t;

/// @brief 0x1CF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_169  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_169
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable169_t;

/// @brief 0x1CF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_170  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_170
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable170_t;

/// @brief 0x1CF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_171  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_171
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable171_t;

/// @brief 0x1CFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_172  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_172
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable172_t;

/// @brief 0x1D00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_173  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_173
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable173_t;

/// @brief 0x1D04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_174  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_174
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable174_t;

/// @brief 0x1D08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_175  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_175
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable175_t;

/// @brief 0x1D0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_176  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_176
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable176_t;

/// @brief 0x1D10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_177  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_177
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable177_t;

/// @brief 0x1D14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_178  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_178
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable178_t;

/// @brief 0x1D18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_179  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_179
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable179_t;

/// @brief 0x1D1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_180  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_180
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable180_t;

/// @brief 0x1D20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_181  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_181
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable181_t;

/// @brief 0x1D24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_182  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_182
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable182_t;

/// @brief 0x1D28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_183  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_183
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable183_t;

/// @brief 0x1D2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_184  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_184
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable184_t;

/// @brief 0x1D30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_185  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_185
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable185_t;

/// @brief 0x1D34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_186  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_186
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable186_t;

/// @brief 0x1D38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_187  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_187
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable187_t;

/// @brief 0x1D3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_188  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_188
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable188_t;

/// @brief 0x1D40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_189  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_189
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable189_t;

/// @brief 0x1D44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_190  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_190
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable190_t;

/// @brief 0x1D48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_191  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_191
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable191_t;

/// @brief 0x1D4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_192  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_192
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable192_t;

/// @brief 0x1D50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_193  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_193
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable193_t;

/// @brief 0x1D54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_194  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_194
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable194_t;

/// @brief 0x1D58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_195  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_195
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable195_t;

/// @brief 0x1D5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_196  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_196
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable196_t;

/// @brief 0x1D60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_197  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_197
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable197_t;

/// @brief 0x1D64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_198  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_198
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable198_t;

/// @brief 0x1D68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_199  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_199
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable199_t;

/// @brief 0x1D6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_200  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_200
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable200_t;

/// @brief 0x1D70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_201  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_201
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable201_t;

/// @brief 0x1D74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_202  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_202
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable202_t;

/// @brief 0x1D78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_203  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_203
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable203_t;

/// @brief 0x1D7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_204  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_204
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable204_t;

/// @brief 0x1D80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_205  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_205
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable205_t;

/// @brief 0x1D84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_206  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_206
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable206_t;

/// @brief 0x1D88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_207  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_207
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable207_t;

/// @brief 0x1D8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_208  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_208
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable208_t;

/// @brief 0x1D90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_209  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_209
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable209_t;

/// @brief 0x1D94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_210  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_210
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable210_t;

/// @brief 0x1D98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_211  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_211
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable211_t;

/// @brief 0x1D9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_212  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_212
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable212_t;

/// @brief 0x1DA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_213  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_213
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable213_t;

/// @brief 0x1DA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_214  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_214
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable214_t;

/// @brief 0x1DA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_215  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_215
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable215_t;

/// @brief 0x1DAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_216  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_216
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable216_t;

/// @brief 0x1DB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_217  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_217
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable217_t;

/// @brief 0x1DB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_218  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_218
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable218_t;

/// @brief 0x1DB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_219  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_219
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable219_t;

/// @brief 0x1DBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_220  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_220
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable220_t;

/// @brief 0x1DC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_221  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_221
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable221_t;

/// @brief 0x1DC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_222  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_222
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable222_t;

/// @brief 0x1DC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_223  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_223
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable223_t;

/// @brief 0x1DCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_224  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_224
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable224_t;

/// @brief 0x1DD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_225  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_225
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable225_t;

/// @brief 0x1DD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_226  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_226
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable226_t;

/// @brief 0x1DD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_227  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_227
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable227_t;

/// @brief 0x1DDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_228  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_228
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable228_t;

/// @brief 0x1DE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_229  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_229
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable229_t;

/// @brief 0x1DE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_230  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_230
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable230_t;

/// @brief 0x1DE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_231  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_231
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable231_t;

/// @brief 0x1DEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_232  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_232
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable232_t;

/// @brief 0x1DF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_233  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_233
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable233_t;

/// @brief 0x1DF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_234  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_234
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable234_t;

/// @brief 0x1DF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_235  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_235
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable235_t;

/// @brief 0x1DFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_236  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_236
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable236_t;

/// @brief 0x1E00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_237  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_237
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable237_t;

/// @brief 0x1E04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_238  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_238
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable238_t;

/// @brief 0x1E08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_239  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_239
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable239_t;

/// @brief 0x1E0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_240  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_240
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable240_t;

/// @brief 0x1E10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_241  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_241
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable241_t;

/// @brief 0x1E14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_242  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_242
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable242_t;

/// @brief 0x1E18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_243  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_243
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable243_t;

/// @brief 0x1E1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_244  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_244
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable244_t;

/// @brief 0x1E20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_245  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_245
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable245_t;

/// @brief 0x1E24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_246  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_246
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable246_t;

/// @brief 0x1E28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_247  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_247
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable247_t;

/// @brief 0x1E2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_248  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_248
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable248_t;

/// @brief 0x1E30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_249  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_249
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable249_t;

/// @brief 0x1E34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_250  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_250
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable250_t;

/// @brief 0x1E38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_251  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_251
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable251_t;

/// @brief 0x1E3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_252  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_252
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable252_t;

/// @brief 0x1E40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_253  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_253
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable253_t;

/// @brief 0x1E44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_254  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_254
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable254_t;

/// @brief 0x1E48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_255  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_255
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable255_t;

/// @brief 0x1E4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_256  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_256
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable256_t;

/// @brief 0x1E50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_257  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_257
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable257_t;

/// @brief 0x1E54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_258  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_258
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable258_t;

/// @brief 0x1E58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_259  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_259
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable259_t;

/// @brief 0x1E5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_260  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_260
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable260_t;

/// @brief 0x1E60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_261  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_261
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable261_t;

/// @brief 0x1E64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_262  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_262
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable262_t;

/// @brief 0x1E68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_263  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_263
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable263_t;

/// @brief 0x1E6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_264  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_264
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable264_t;

/// @brief 0x1E70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_265  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_265
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable265_t;

/// @brief 0x1E74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_266  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_266
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable266_t;

/// @brief 0x1E78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_267  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_267
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable267_t;

/// @brief 0x1E7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_268  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_268
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable268_t;

/// @brief 0x1E80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_269  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_269
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable269_t;

/// @brief 0x1E84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_270  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_270
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable270_t;

/// @brief 0x1E88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_271  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_271
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable271_t;

/// @brief 0x1E8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_272  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_272
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable272_t;

/// @brief 0x1E90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_273  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_273
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable273_t;

/// @brief 0x1E94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_274  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_274
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable274_t;

/// @brief 0x1E98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_275  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_275
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable275_t;

/// @brief 0x1E9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_276  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_276
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable276_t;

/// @brief 0x1EA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_277  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_277
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable277_t;

/// @brief 0x1EA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_278  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_278
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable278_t;

/// @brief 0x1EA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_279  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_279
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable279_t;

/// @brief 0x1EAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_280  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_280
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable280_t;

/// @brief 0x1EB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_281  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_281
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable281_t;

/// @brief 0x1EB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_282  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_282
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable282_t;

/// @brief 0x1EB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_283  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_283
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable283_t;

/// @brief 0x1EBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_284  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_284
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable284_t;

/// @brief 0x1EC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_285  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_285
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable285_t;

/// @brief 0x1EC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_286  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_286
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable286_t;

/// @brief 0x1EC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_287  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_287
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable287_t;

/// @brief 0x1ECC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_288  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_288
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable288_t;

/// @brief 0x1ED0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_289  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_289
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable289_t;

/// @brief 0x1ED4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_290  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_290
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable290_t;

/// @brief 0x1ED8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_291  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_291
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable291_t;

/// @brief 0x1EDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_292  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_292
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable292_t;

/// @brief 0x1EE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_293  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_293
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable293_t;

/// @brief 0x1EE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_294  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_294
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable294_t;

/// @brief 0x1EE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_295  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_295
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable295_t;

/// @brief 0x1EEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_296  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_296
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable296_t;

/// @brief 0x1EF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_297  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_297
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable297_t;

/// @brief 0x1EF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_298  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_298
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable298_t;

/// @brief 0x1EF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_299  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_299
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable299_t;

/// @brief 0x1EFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_300  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_300
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable300_t;

/// @brief 0x1F00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_301  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_301
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable301_t;

/// @brief 0x1F04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_302  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_302
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable302_t;

/// @brief 0x1F08
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_303  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_303
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable303_t;

/// @brief 0x1F0C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_304  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_304
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable304_t;

/// @brief 0x1F10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_305  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_305
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable305_t;

/// @brief 0x1F14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_306  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_306
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable306_t;

/// @brief 0x1F18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_307  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_307
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable307_t;

/// @brief 0x1F1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_308  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_308
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable308_t;

/// @brief 0x1F20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_309  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_309
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable309_t;

/// @brief 0x1F24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_310  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_310
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable310_t;

/// @brief 0x1F28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_311  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_311
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable311_t;

/// @brief 0x1F2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_312  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_312
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable312_t;

/// @brief 0x1F30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_313  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_313
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable313_t;

/// @brief 0x1F34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_314  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_314
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable314_t;

/// @brief 0x1F38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_315  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_315
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable315_t;

/// @brief 0x1F3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_316  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_316
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable316_t;

/// @brief 0x1F40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_317  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_317
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable317_t;

/// @brief 0x1F44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_318  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_318
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable318_t;

/// @brief 0x1F48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_319  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_319
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable319_t;

/// @brief 0x1F4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_320  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_320
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable320_t;

/// @brief 0x1F50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_321  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_321
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable321_t;

/// @brief 0x1F54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_322  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_322
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable322_t;

/// @brief 0x1F58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_323  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_323
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable323_t;

/// @brief 0x1F5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_324  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_324
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable324_t;

/// @brief 0x1F60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_325  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_325
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable325_t;

/// @brief 0x1F64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_326  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_326
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable326_t;

/// @brief 0x1F68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_327  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_327
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable327_t;

/// @brief 0x1F6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_328  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_328
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable328_t;

/// @brief 0x1F70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_329  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_329
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable329_t;

/// @brief 0x1F74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_330  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_330
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable330_t;

/// @brief 0x1F78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_331  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_331
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable331_t;

/// @brief 0x1F7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_332  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_332
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable332_t;

/// @brief 0x1F80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_333  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_333
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable333_t;

/// @brief 0x1F84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_334  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_334
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable334_t;

/// @brief 0x1F88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_335  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_335
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable335_t;

/// @brief 0x1F8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_336  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_336
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable336_t;

/// @brief 0x1F90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_337  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_337
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable337_t;

/// @brief 0x1F94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_338  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_338
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable338_t;

/// @brief 0x1F98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_339  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_339
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable339_t;

/// @brief 0x1F9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_340  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_340
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable340_t;

/// @brief 0x1FA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_341  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_341
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable341_t;

/// @brief 0x1FA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_342  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_342
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable342_t;

/// @brief 0x1FA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_343  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_343
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable343_t;

/// @brief 0x1FAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_344  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_344
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable344_t;

/// @brief 0x1FB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_345  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_345
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable345_t;

/// @brief 0x1FB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_346  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_346
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable346_t;

/// @brief 0x1FB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_347  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_347
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable347_t;

/// @brief 0x1FBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_348  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_348
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable348_t;

/// @brief 0x1FC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_349  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_349
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable349_t;

/// @brief 0x1FC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_350  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_350
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable350_t;

/// @brief 0x1FC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_351  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_351
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable351_t;

/// @brief 0x1FCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_352  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_352
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable352_t;

/// @brief 0x1FD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_353  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_353
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable353_t;

/// @brief 0x1FD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_354  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_354
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable354_t;

/// @brief 0x1FD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_355  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_355
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable355_t;

/// @brief 0x1FDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_356  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_356
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable356_t;

/// @brief 0x1FE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_357  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_357
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable357_t;

/// @brief 0x1FE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_358  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_358
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable358_t;

/// @brief 0x1FE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_359  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_359
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable359_t;

/// @brief 0x1FEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_360  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_360
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable360_t;

/// @brief 0x1FF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_361  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_361
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable361_t;

/// @brief 0x1FF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_362  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_362
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable362_t;

/// @brief 0x1FF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_363  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_363
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable363_t;

/// @brief 0x1FFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_364  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_364
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable364_t;

/// @brief 0x2000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_365  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_365
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable365_t;

/// @brief 0x2004
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_366  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_366
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable366_t;

/// @brief 0x2008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_367  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_367
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable367_t;

/// @brief 0x200C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_368  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_368
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable368_t;

/// @brief 0x2010
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_369  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_369
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable369_t;

/// @brief 0x2014
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_370  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_370
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable370_t;

/// @brief 0x2018
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_371  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_371
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable371_t;

/// @brief 0x201C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_372  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_372
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable372_t;

/// @brief 0x2020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_373  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_373
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable373_t;

/// @brief 0x2024
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_374  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_374
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable374_t;

/// @brief 0x2028
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_375  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_375
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable375_t;

/// @brief 0x202C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_376  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_376
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable376_t;

/// @brief 0x2030
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_377  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_377
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable377_t;

/// @brief 0x2034
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_378  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_378
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable378_t;

/// @brief 0x2038
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_379  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_379
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable379_t;

/// @brief 0x203C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_380  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_380
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable380_t;

/// @brief 0x2040
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_381  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_381
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable381_t;

/// @brief 0x2044
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_382  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_382
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable382_t;

/// @brief 0x2048
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_383  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_383
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable383_t;

/// @brief 0x204C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_384  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_384
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable384_t;

/// @brief 0x2050
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_385  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_385
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable385_t;

/// @brief 0x2054
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_386  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_386
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable386_t;

/// @brief 0x2058
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_387  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_387
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable387_t;

/// @brief 0x205C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_388  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_388
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable388_t;

/// @brief 0x2060
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_389  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_389
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable389_t;

/// @brief 0x2064
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_390  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_390
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable390_t;

/// @brief 0x2068
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_391  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_391
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable391_t;

/// @brief 0x206C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_392  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_392
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable392_t;

/// @brief 0x2070
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_393  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_393
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable393_t;

/// @brief 0x2074
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_394  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_394
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable394_t;

/// @brief 0x2078
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_395  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_395
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable395_t;

/// @brief 0x207C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_396  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_396
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable396_t;

/// @brief 0x2080
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_397  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_397
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable397_t;

/// @brief 0x2084
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_398  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_398
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable398_t;

/// @brief 0x2088
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_399  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_399
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable399_t;

/// @brief 0x208C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_400  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_400
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable400_t;

/// @brief 0x2090
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_401  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_401
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable401_t;

/// @brief 0x2094
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_402  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_402
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable402_t;

/// @brief 0x2098
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_403  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_403
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable403_t;

/// @brief 0x209C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_404  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_404
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable404_t;

/// @brief 0x20A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_405  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_405
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable405_t;

/// @brief 0x20A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_406  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_406
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable406_t;

/// @brief 0x20A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_407  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_407
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable407_t;

/// @brief 0x20AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_408  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_408
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable408_t;

/// @brief 0x20B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_409  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_409
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable409_t;

/// @brief 0x20B4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_410  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_410
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable410_t;

/// @brief 0x20B8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_411  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_411
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable411_t;

/// @brief 0x20BC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_412  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_412
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable412_t;

/// @brief 0x20C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_413  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_413
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable413_t;

/// @brief 0x20C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_414  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_414
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable414_t;

/// @brief 0x20C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_415  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_415
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable415_t;

/// @brief 0x20CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_416  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_416
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable416_t;

/// @brief 0x20D0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_417  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_417
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable417_t;

/// @brief 0x20D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_418  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_418
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable418_t;

/// @brief 0x20D8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_419  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_419
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable419_t;

/// @brief 0x20DC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_420  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_420
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable420_t;

/// @brief 0x20E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_421  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_421
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable421_t;

/// @brief 0x20E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_422  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_422
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable422_t;

/// @brief 0x20E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_423  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_423
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable423_t;

/// @brief 0x20EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_424  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_424
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable424_t;

/// @brief 0x20F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_425  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_425
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable425_t;

/// @brief 0x20F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_426  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_426
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable426_t;

/// @brief 0x20F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_427  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_427
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable427_t;

/// @brief 0x20FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_428  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_428
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable428_t;

/// @brief 0x2100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_429  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_429
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable429_t;

/// @brief 0x2104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_430  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_430
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable430_t;

/// @brief 0x2108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_431  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_431
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable431_t;

/// @brief 0x210C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_432  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_432
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable432_t;

/// @brief 0x2110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_433  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_433
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable433_t;

/// @brief 0x2114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_434  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_434
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable434_t;

/// @brief 0x2118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_435  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_435
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable435_t;

/// @brief 0x211C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_436  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_436
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable436_t;

/// @brief 0x2120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_437  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_437
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable437_t;

/// @brief 0x2124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_438  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_438
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable438_t;

/// @brief 0x2128
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_439  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_439
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable439_t;

/// @brief 0x212C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_440  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_440
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable440_t;

/// @brief 0x2130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_441  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_441
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable441_t;

/// @brief 0x2134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_442  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_442
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable442_t;

/// @brief 0x2138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_443  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_443
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable443_t;

/// @brief 0x213C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_444  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_444
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable444_t;

/// @brief 0x2140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_445  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_445
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable445_t;

/// @brief 0x2144
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_446  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_446
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable446_t;

/// @brief 0x2148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_447  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_447
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable447_t;

/// @brief 0x214C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_448  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_448
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable448_t;

/// @brief 0x2150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_449  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_449
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable449_t;

/// @brief 0x2154
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_450  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_450
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable450_t;

/// @brief 0x2158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_451  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_451
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable451_t;

/// @brief 0x215C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_452  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_452
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable452_t;

/// @brief 0x2160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_453  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_453
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable453_t;

/// @brief 0x2164
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_454  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_454
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable454_t;

/// @brief 0x2168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_455  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_455
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable455_t;

/// @brief 0x216C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_456  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_456
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable456_t;

/// @brief 0x2170
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_457  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_457
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable457_t;

/// @brief 0x2174
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_458  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_458
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable458_t;

/// @brief 0x2178
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_459  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_459
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable459_t;

/// @brief 0x217C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_460  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_460
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable460_t;

/// @brief 0x2180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_461  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_461
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable461_t;

/// @brief 0x2184
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_462  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_462
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable462_t;

/// @brief 0x2188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_463  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_463
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable463_t;

/// @brief 0x218C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_464  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_464
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable464_t;

/// @brief 0x2190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_465  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_465
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable465_t;

/// @brief 0x2194
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_466  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_466
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable466_t;

/// @brief 0x2198
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_467  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_467
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable467_t;

/// @brief 0x219C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_468  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_468
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable468_t;

/// @brief 0x21A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_469  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_469
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable469_t;

/// @brief 0x21A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_470  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_470
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable470_t;

/// @brief 0x21A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_471  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_471
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable471_t;

/// @brief 0x21AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_472  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_472
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable472_t;

/// @brief 0x21B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_473  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_473
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable473_t;

/// @brief 0x21B4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_474  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_474
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable474_t;

/// @brief 0x21B8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_475  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_475
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable475_t;

/// @brief 0x21BC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_476  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_476
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable476_t;

/// @brief 0x21C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_477  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_477
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable477_t;

/// @brief 0x21C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_478  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_478
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable478_t;

/// @brief 0x21C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_479  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_479
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable479_t;

/// @brief 0x21CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_480  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_480
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable480_t;

/// @brief 0x21D0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_481  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_481
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable481_t;

/// @brief 0x21D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_482  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_482
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable482_t;

/// @brief 0x21D8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_483  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_483
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable483_t;

/// @brief 0x21DC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_484  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_484
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable484_t;

/// @brief 0x21E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_485  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_485
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable485_t;

/// @brief 0x21E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_486  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_486
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable486_t;

/// @brief 0x21E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_487  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_487
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable487_t;

/// @brief 0x21EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_488  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_488
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable488_t;

/// @brief 0x21F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_489  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_489
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable489_t;

/// @brief 0x21F4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_490  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_490
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable490_t;

/// @brief 0x21F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_491  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_491
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable491_t;

/// @brief 0x21FC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_492  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_492
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable492_t;

/// @brief 0x2200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_493  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_493
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable493_t;

/// @brief 0x2204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_494  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_494
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable494_t;

/// @brief 0x2208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_495  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_495
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable495_t;

/// @brief 0x220C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_496  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_496
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable496_t;

/// @brief 0x2210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_497  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_497
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable497_t;

/// @brief 0x2214
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_498  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_498
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable498_t;

/// @brief 0x2218
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_499  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_499
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable499_t;

/// @brief 0x221C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_500  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_500
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable500_t;

/// @brief 0x2220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_501  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_501
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable501_t;

/// @brief 0x2224
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_502  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_502
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable502_t;

/// @brief 0x2228
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_503  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_503
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable503_t;

/// @brief 0x222C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_504  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_504
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable504_t;

/// @brief 0x2230
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_505  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_505
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable505_t;

/// @brief 0x2234
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_506  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_506
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable506_t;

/// @brief 0x2238
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_507  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_507
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable507_t;

/// @brief 0x223C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_508  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_508
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable508_t;

/// @brief 0x2240
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_509  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_509
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable509_t;

/// @brief 0x2244
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_510  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_510
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable510_t;

/// @brief 0x2248
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_511  :5;      ///<BIT [4:0] ECU_DEC_DRT_LLR_LUT_DW_511
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable511_t;

/// @brief 0x234C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] ecu_rrt_rrem_num_etry_p0
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] ecu_rrt_rrem_num_etry_p1
        uint32_t ECU_RRT_MAX_CW_SIZE         :16;     ///<BIT [31:16] ECU_RRT_MAX_CW_SIZE
    } b;
} ReadRetryExternalMemoryPartitionSize_t;

/// @brief 0x3000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCR_LUT_CPU_ACC_ADDR        :8;      ///<BIT [7:0] SCR_LUT_CPU_ACC_ADDR
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t SCR_LUT_CPU_ACC_EN          :1;      ///<BIT [16] SCR_LUT_CPU_ACC_EN
        uint32_t SCR_LUT_CPU_ACC_RD0_WR1     :1;      ///<BIT [17] SCR_LUT_CPU_ACC_RD0_WR1
        uint32_t SCR_LUT_CPU_ACC_ADDR_AUTO_INC :1;      ///<BIT [18] SCR_LUT_CPU_ACC_ADDR_AUTO_INC
        uint32_t SCR_LUT_CPU_ACC_ID          :3;      ///<BIT [21:19] SCR_LUT_CPU_ACC_ID
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} EcuScsLutCpuAccCtrl_t;

/// @brief 0x8FFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_MEM_CTRL                :1;      ///<BIT [0] ECU_MEM_CTRL
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} EcuMemCtrl_t;

/// @brief 0x9000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_TOP_CTRL_RST            :1;      ///<BIT [0] ECU_TOP_CTRL_RST
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} EcuTopCtrl_t;

/// @brief 0x9004
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CTRL_AXI_ABT       :1;      ///<BIT [0] ECU_INTF_CTRL_AXI_ABT
        uint32_t ECU_INTF_CTRL_HWL_ABT       :1;      ///<BIT [1] ECU_INTF_CTRL_HWL_ABT
        uint32_t ECU_INTF_CTRL_HRN_ABT       :1;      ///<BIT [2] ECU_INTF_CTRL_HRN_ABT
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntfCtrl_t;

/// @brief 0x9008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CTRL_AXI_ABT_DONE  :1;      ///<BIT [0] ECU_INTF_CTRL_AXI_ABT_DONE
        uint32_t ECU_INTF_CTRL_HWL_ABT_DONE  :1;      ///<BIT [1] ECU_INTF_CTRL_HWL_ABT_DONE
        uint32_t ECU_INTF_CTRL_HRN_ABT_DONE  :1;      ///<BIT [2] ECU_INTF_CTRL_HRN_ABT_DONE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntfStt_t;

/// @brief 0x9020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CFG_AXI_RD_ERR_DIS :2;      ///<BIT [1:0] ECU_INTF_CFG_AXI_RD_ERR_DIS
        uint32_t ECU_INTF_CFG_AXI_WR_ERR_DIS :2;      ///<BIT [3:2] ECU_INTF_CFG_AXI_WR_ERR_DIS
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} EcuIntfCfg_t;

typedef struct
{
    uint8_t rsvd17300000[4];                                                // 0x0 :  / 
    EcuControlAndCfg1_t ecuControlAndCfg1;                                  // 0x4 : ecu_reg_004 / ecu control and configuration 1
    EcuControlAndCfg2_t ecuControlAndCfg2;                                  // 0x8 : ECU_REG_008 / ECU Control and Configuration 2
    EcuControlAndCfg3_t ecuControlAndCfg3;                                  // 0xC : ECU_REG_00C / ECU Control and Configuration 3
    EcuControlAndCfg4_t ecuControlAndCfg4;                                  // 0x10 : ECU_REG_010 / ECU Control and Configuration 4
    uint32_t ecuControlAndCfg5EcuScrSeedVal;                                // 0x14 : ECU_REG_014 / ECU Control and Configuration 5
    uint32_t ecuControlAndCfg6EcuScrSeedMask;                               // 0x18 : ECU_REG_018 / ECU Control and Configuration 6
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    EcuEtcAicTbl07_t ecuEtcAicTbl07[8];                                     // 0x20 : ECU_REG_020 / ECU_ETC_AIC_TBL 0_7
    uint32_t mediaMetadataComparisonMask0EcuXfrMmdCompMsk310;               // 0x40 : ECU_REG_040 / Media Metadata Comparison Mask 0
    uint32_t mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332;              // 0x44 : ECU_REG_044 / Media Metadata Comparison Mask 1
    uint32_t mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564;              // 0x48 : ECU_REG_048 / Media Metadata Comparison Mask 2
    uint8_t rsvd4c[36];                                                     // 0x4C : rsvd_4c / rsvd_4c
    EcuAxiCfg1_t ecuAxiCfg1[2];                                             // 0x70 : ECU_AXI_REG_070 / ECU AXI Configuration 1
    EcuAxiReadCfg3_t ecuAxiReadCfg3[2];                                     // 0x78 : ECU_AXI_REG_078 / ECU AXI Read Configuration 3
    EcuAxiReadCfg5_t ecuAxiReadCfg5[2];                                     // 0x80 : ECU_AXI_REG_080 / ECU AXI Read Configuration 5
    uint8_t rsvd88[12];                                                     // 0x88 : rsvd_88 / rsvd_88
    uint32_t ecuSepModeCfg1EcuSepModeBaseAddr310;                           // 0x94 : ECU_AXI_REG_094 / ECU SEP MODE Configuration 1
    EcuSepModeCfg2_t ecuSepModeCfg2;                                        // 0x98 : ECU_AXI_REG_098 / ECU SEP MODE Configuration 2
    uint8_t rsvd9c[40];                                                     // 0x9C : rsvd_9c / rsvd_9c
    uint32_t ecuSsdErrBaseAddr310EcuRegSsdErrBaseAddr310;                   // 0xC4 : ECU_REG_0C4 / ECU_REG_SSD_ERR_BASE_ADDR_31_0
    EcuSsdErrBaseAddr3932_t ecuSsdErrBaseAddr3932;                          // 0xC8 : ECU_REG_0C8 / ECU_REG_SSD_ERR_BASE_ADDR_39_32
    uint8_t rsvdCc[4];                                                      // 0xCC : rsvd_cc / rsvd_cc
    EcuRaidControlAndStatus0_t ecuRaidControlAndStatus0;                    // 0xD0 : ECU_REG_0D0 / ECU RAID Control and Status 0
    EcuRaidBufferCfg1_t ecuRaidBufferCfg1;                                  // 0xD4 : ECU_REG_0D4 / ECU RAID Buffer Configuration 1
    EcuRaidBufferCfg2_t ecuRaidBufferCfg2;                                  // 0xD8 : ECU_REG_0D8 / ECU RAID Buffer Configuration 2
    uint32_t ecuRaidBufferCfg3EcuRaidExtBufBaddr310;                        // 0xDC : ECU_REG_0DC / ECU RAID Buffer Configuration 3
    EcuRaidBufferCfg4_t ecuRaidBufferCfg4;                                  // 0xE0 : ECU_REG_0E0 / ECU RAID Buffer Configuration 4
    uint8_t rsvdE4[108];                                                    // 0xE4 : rsvd_e4 / rsvd_e4
    HwRrdControlReg_t hwRrdControlReg;                                      // 0x150 : ECU_REG_150 / HW RRD Control Reg
    HwllErrorStatus1_t hwllErrorStatus1;                                    // 0x154 : ECU_REG_154 / HWLL Error Status 1
    HwllFetchControlSignals_t hwllFetchControlSignals;                      // 0x158 : ECU_REG_158 / HWLL Fetch Control Signals
    uint8_t rsvd15c[100];                                                   // 0x15C : rsvd_15c / rsvd_15c
    uint32_t n1sAccumulationCounter0EcuXferAccOneCnt0;                      // 0x1C0 : ECU_REG_1C0 / _1s Accumulation Counter 0
    uint32_t n1sAccumulationCounter1EcuXferAccOneCnt1;                      // 0x1C4 : ECU_REG_1C4 / _1s Accumulation Counter 1
    uint32_t n1sAccumulationCounter2EcuXferAccOneCnt2;                      // 0x1C8 : ECU_REG_1C8 / _1s Accumulation Counter 2
    uint32_t n1sAccumulationCounter3EcuXferAccOneCnt3;                      // 0x1CC : ECU_REG_1CC / _1s Accumulation Counter 3
    uint8_t rsvd1d0[48];                                                    // 0x1D0 : rsvd_1d0 / rsvd_1d0
    EcuAxiIntr1_t ecuAxiIntr1;                                              // 0x200 : ECU_REG_200 / ECU AXI Interrupt 1
    EcuAxiIntr2_t ecuAxiIntr2;                                              // 0x204 : ECU_REG_204 / ECU AXI Interrupt 2
    uint8_t rsvd208[24];                                                    // 0x208 : rsvd_208 / rsvd_208
    MpeccStatus0_t mpeccStatus0;                                            // 0x220 : ECU_REG_220 / MPECC Status 0
    uint8_t rsvd224[220];                                                   // 0x224 : rsvd_224 / rsvd_224
    EcuScrMcrcDppErrInj_t ecuScrMcrcDppErrInj;                              // 0x300 : ECU_REG_300 / ECU_SCR_MCRC_DPP_ERR_INJ
    uint8_t rsvd304[1288];                                                  // 0x304 : rsvd_304 / rsvd_304
    EcuSchDnlDecAcc_t ecuSchDnlDecAcc;                                      // 0x80C : itr_dec_cfg_reg0 / ECU_SCH_DNL_DEC_ACC
    EcuSchDnlEncAcc_t ecuSchDnlEncAcc;                                      // 0x810 : itr_enc_cfg_reg / ECU_SCH_DNL_ENC_ACC
    uint32_t ecuSchDnlEncDataEcuItrEncConfigRwdataIo;                       // 0x814 : ITR_ENC_DATA_REG / ECU_SCH_DNL_ENC_DATA
    LdpcCode01ParityLength_t ldpcCode01ParityLength;                        // 0x818 : itr_plen_reg0 / LDPC code 0_ 1 parity length
    LdpcCode01CodewordLength_t ldpcCode01CodewordLength;                    // 0x81C : itr_cwlen_reg0 / LDPC code 0_ 1 codeword length
    uint8_t rsvd820[4];                                                     // 0x820 : rsvd_820 / rsvd_820
    uint32_t ecuSchDnlDecDataEcuItrDecConfigRwdataIo;                       // 0x824 : ITR_DEC_DATA_REG / ECU_SCH_DNL_DEC_DATA
    EcuDecSolThrP0_t ecuDecSolThrP0[2];                                     // 0x828 : ECU_DEC_SOL_THR_P0 / ECU_DEC_SOL_THR_P0
    IdecGlobalConfig0_t idecGlobalConfig0;                                  // 0x830 : IDEC_control_830 / IDEC global config 0
    IdecGlobalConfig1_t idecGlobalConfig1;                                  // 0x834 : IDEC_control_834 / IDEC global config 1
    uint8_t rsvd838[136];                                                   // 0x838 : rsvd_838 / rsvd_838
    RdecGlobalConfig0_t rdecGlobalConfig0;                                  // 0x8C0 : rdec_reg_8C0 / RDEC global config 0
    RdecGlobalConfig1_t rdecGlobalConfig1;                                  // 0x8C4 : rdec_reg_8C4 / RDEC global config 1
    RdecGlobalConfig2_t rdecGlobalConfig2;                                  // 0x8C8 : rdec_reg_8C8 / RDEC global config 2
    uint8_t rsvd8cc[68];                                                    // 0x8CC : rsvd_8cc / rsvd_8cc
    EcuEncCfg_t ecuEncCfg;                                                  // 0x910 : LDPC_ENC_REG_0 / ECU_ENC_CFG
    uint8_t rsvd914[112];                                                   // 0x914 : rsvd_914 / rsvd_914
    EcuSchDnlCfg_t ecuSchDnlCfg;                                            // 0x984 : EC_core_044 / ECU_SCH_DNL_CFG
    EcuSchDnlRomCodeSize_t ecuSchDnlRomCodeSize;                            // 0x988 : EC_core_048 / ECU_SCH_DNL_ROM_CODE_SIZE
    uint8_t rsvd98c[4];                                                     // 0x98C : rsvd_98c / rsvd_98c
    EcuSchDnlExtCodeBaddr310_t ecuSchDnlExtCodeBaddr310;                    // 0x990 : EC_core_050 / ECU_SCH_DNL_EXT_CODE_BADDR_31_0
    EcuDecMaxNumIterIdec1b_t ecuDecMaxNumIterIdec1b;                        // 0x994 : EC_core_054 / ECU_DEC_MAX_NUM_ITER_IDEC_1B
    uint8_t rsvd998[4];                                                     // 0x998 : rsvd_998 / rsvd_998
    EcuDecMaxNumIterRdecFrt_t ecuDecMaxNumIterRdecFrt;                      // 0x99C : EC_core_05C / ECU_DEC_MAX_NUM_ITER_RDEC_FRT
    EcuDecMaxNumIterRdecDrt_t ecuDecMaxNumIterRdecDrt;                      // 0x9A0 : EC_core_060 / ECU_DEC_MAX_NUM_ITER_RDEC_DRT
    EcuSchDnlExtCodeBaddr3932_t ecuSchDnlExtCodeBaddr3932;                  // 0x9A4 : EC_core_064 / ECU_SCH_DNL_EXT_CODE_BADDR_39_32
    uint8_t rsvd9a8[344];                                                   // 0x9A8 : rsvd_9a8 / rsvd_9a8
    uint32_t ecuAufmt0Dw0Aufmt0Dword0;                                      // 0xB00 : ECU_REG_b00 / ECU_AUFMT_0_DW0
    uint32_t ecuAufmt01Aufmt0Dword1;                                        // 0xB04 : ECU_REG_b04 / ECU_AUFMT_0_1
    uint32_t ecuAufmt02Aufmt0Dword2;                                        // 0xB08 : ECU_REG_b08 / ECU_AUFMT_0_2
    uint32_t ecuAufmt03Aufmt0Dword3;                                        // 0xB0C : ECU_REG_b0c / ECU_AUFMT_0_3
    uint32_t ecuAufmt04Aufmt0Dword4;                                        // 0xB10 : ECU_REG_b10 / ECU_AUFMT_0_4
    uint32_t ecuAufmt05Aufmt0Dword5;                                        // 0xB14 : ECU_REG_b14 / ECU_AUFMT_0_5
    uint32_t ecuAufmt06Aufmt0Dword6;                                        // 0xB18 : ECU_REG_b18 / ECU_AUFMT_0_6
    uint32_t ecuAufmt07Aufmt0Dword7;                                        // 0xB1C : ECU_REG_b1c / ECU_AUFMT_0_7
    uint32_t ecuAufmt08Aufmt0Dword8;                                        // 0xB20 : ECU_REG_b20 / ECU_AUFMT_0_8
    uint32_t ecuAufmt09Aufmt0Dword9;                                        // 0xB24 : ECU_REG_b24 / ECU_AUFMT_0_9
    uint32_t ecuAufmt1Dw0Aufmt1Dword0;                                      // 0xB28 : ECU_REG_b28 / ECU_AUFMT_1_DW0
    uint32_t ecuAufmt11Aufmt1Dword1;                                        // 0xB2C : ECU_REG_b2c / ECU_AUFMT_1_1
    uint32_t ecuAufmt12Aufmt1Dword2;                                        // 0xB30 : ECU_REG_b30 / ECU_AUFMT_1_2
    uint32_t ecuAufmt13Aufmt1Dword3;                                        // 0xB34 : ECU_REG_b34 / ECU_AUFMT_1_3
    uint32_t ecuAufmt14Aufmt1Dword4;                                        // 0xB38 : ECU_REG_b38 / ECU_AUFMT_1_4
    uint32_t ecuAufmt15Aufmt1Dword5;                                        // 0xB3C : ECU_REG_b3c / ECU_AUFMT_1_5
    uint32_t ecuAufmt16Aufmt1Dword6;                                        // 0xB40 : ECU_REG_b40 / ECU_AUFMT_1_6
    uint32_t ecuAufmt17Aufmt1Dword7;                                        // 0xB44 : ECU_REG_b44 / ECU_AUFMT_1_7
    uint32_t ecuAufmt18Aufmt1Dword8;                                        // 0xB48 : ECU_REG_b48 / ECU_AUFMT_1_8
    uint32_t ecuAufmt19Aufmt1Dword9;                                        // 0xB4C : ECU_REG_b4c / ECU_AUFMT_1_9
    uint32_t ecuAufmt2Dw0Aufmt2Dword0;                                      // 0xB50 : ECU_REG_b50 / ECU_AUFMT_2_DW0
    uint32_t ecuAufmt21Aufmt2Dword1;                                        // 0xB54 : ECU_REG_b54 / ECU_AUFMT_2_1
    uint32_t ecuAufmt22Aufmt2Dword2;                                        // 0xB58 : ECU_REG_b58 / ECU_AUFMT_2_2
    uint32_t ecuAufmt23Aufmt2Dword3;                                        // 0xB5C : ECU_REG_b5c / ECU_AUFMT_2_3
    uint32_t ecuAufmt24Aufmt2Dword4;                                        // 0xB60 : ECU_REG_b60 / ECU_AUFMT_2_4
    uint32_t ecuAufmt25Aufmt2Dword5;                                        // 0xB64 : ECU_REG_b64 / ECU_AUFMT_2_5
    uint32_t ecuAufmt26Aufmt2Dword6;                                        // 0xB68 : ECU_REG_b68 / ECU_AUFMT_2_6
    uint32_t ecuAufmt27Aufmt2Dword7;                                        // 0xB6C : ECU_REG_b6c / ECU_AUFMT_2_7
    uint32_t ecuAufmt28Aufmt2Dword8;                                        // 0xB70 : ECU_REG_b70 / ECU_AUFMT_2_8
    uint32_t ecuAufmt29Aufmt2Dword9;                                        // 0xB74 : ECU_REG_b74 / ECU_AUFMT_2_9
    uint32_t ecuAufmt3Dw0Aufmt3Dword0;                                      // 0xB78 : ECU_REG_b78 / ECU_AUFMT_3_DW0
    uint32_t ecuAufmt31Aufmt3Dword1;                                        // 0xB7C : ECU_REG_b7c / ECU_AUFMT_3_1
    uint32_t ecuAufmt32Aufmt3Dword2;                                        // 0xB80 : ECU_REG_b80 / ECU_AUFMT_3_2
    uint32_t ecuAufmt33Aufmt3Dword3;                                        // 0xB84 : ECU_REG_b84 / ECU_AUFMT_3_3
    uint32_t ecuAufmt34Aufmt3Dword4;                                        // 0xB88 : ECU_REG_b88 / ECU_AUFMT_3_4
    uint32_t ecuAufmt35Aufmt3Dword5;                                        // 0xB8C : ECU_REG_b8c / ECU_AUFMT_3_5
    uint32_t ecuAufmt36Aufmt3Dword6;                                        // 0xB90 : ECU_REG_b90 / ECU_AUFMT_3_6
    uint32_t ecuAufmt37Aufmt3Dword7;                                        // 0xB94 : ECU_REG_b94 / ECU_AUFMT_3_7
    uint32_t ecuAufmt38Aufmt3Dword8;                                        // 0xB98 : ECU_REG_b98 / ECU_AUFMT_3_8
    uint32_t ecuAufmt39Aufmt3Dword9;                                        // 0xB9C : ECU_REG_b9c / ECU_AUFMT_3_9
    uint32_t ecuAufmt4Dw0Aufmt4Dword0;                                      // 0xBA0 : ECU_REG_ba0 / ECU_AUFMT_4_DW0
    uint32_t ecuAufmt41Aufmt4Dword1;                                        // 0xBA4 : ECU_REG_ba4 / ECU_AUFMT_4_1
    uint32_t ecuAufmt42Aufmt4Dword2;                                        // 0xBA8 : ECU_REG_ba8 / ECU_AUFMT_4_2
    uint32_t ecuAufmt43Aufmt4Dword3;                                        // 0xBAC : ECU_REG_bac / ECU_AUFMT_4_3
    uint32_t ecuAufmt44Aufmt4Dword4;                                        // 0xBB0 : ECU_REG_bb0 / ECU_AUFMT_4_4
    uint32_t ecuAufmt45Aufmt4Dword5;                                        // 0xBB4 : ECU_REG_bb4 / ECU_AUFMT_4_5
    uint32_t ecuAufmt46Aufmt4Dword6;                                        // 0xBB8 : ECU_REG_bb8 / ECU_AUFMT_4_6
    uint32_t ecuAufmt47Aufmt4Dword7;                                        // 0xBBC : ECU_REG_bbc / ECU_AUFMT_4_7
    uint32_t ecuAufmt48Aufmt4Dword8;                                        // 0xBC0 : ECU_REG_bc0 / ECU_AUFMT_4_8
    uint32_t ecuAufmt49Aufmt4Dword9;                                        // 0xBC4 : ECU_REG_bc4 / ECU_AUFMT_4_9
    uint32_t ecuAufmt5Dw0Aufmt5Dword0;                                      // 0xBC8 : ECU_REG_bc8 / ECU_AUFMT_5_DW0
    uint32_t ecuAufmt51Aufmt5Dword1;                                        // 0xBCC : ECU_REG_bcc / ECU_AUFMT_5_1
    uint32_t ecuAufmt52Aufmt5Dword2;                                        // 0xBD0 : ECU_REG_bd0 / ECU_AUFMT_5_2
    uint32_t ecuAufmt53Aufmt5Dword3;                                        // 0xBD4 : ECU_REG_bd4 / ECU_AUFMT_5_3
    uint32_t ecuAufmt54Aufmt5Dword4;                                        // 0xBD8 : ECU_REG_bd8 / ECU_AUFMT_5_4
    uint32_t ecuAufmt55Aufmt5Dword5;                                        // 0xBDC : ECU_REG_bdc / ECU_AUFMT_5_5
    uint32_t ecuAufmt56Aufmt5Dword6;                                        // 0xBE0 : ECU_REG_be0 / ECU_AUFMT_5_6
    uint32_t ecuAufmt57Aufmt5Dword7;                                        // 0xBE4 : ECU_REG_be4 / ECU_AUFMT_5_7
    uint32_t ecuAufmt58Aufmt5Dword8;                                        // 0xBE8 : ECU_REG_be8 / ECU_AUFMT_5_8
    uint32_t ecuAufmt59Aufmt5Dword9;                                        // 0xBEC : ECU_REG_bec / ECU_AUFMT_5_9
    uint32_t ecuAufmt6Dw0Aufmt6Dword0;                                      // 0xBF0 : ECU_REG_bf0 / ECU_AUFMT_6_DW0
    uint32_t ecuAufmt61Aufmt6Dword1;                                        // 0xBF4 : ECU_REG_bf4 / ECU_AUFMT_6_1
    uint32_t ecuAufmt62Aufmt6Dword2;                                        // 0xBF8 : ECU_REG_bf8 / ECU_AUFMT_6_2
    uint32_t ecuAufmt63Aufmt6Dword3;                                        // 0xBFC : ECU_REG_bfc / ECU_AUFMT_6_3
    uint32_t ecuAufmt64Aufmt6Dword4;                                        // 0xC00 : ECU_REG_c00 / ECU_AUFMT_6_4
    uint32_t ecuAufmt65Aufmt6Dword5;                                        // 0xC04 : ECU_REG_c04 / ECU_AUFMT_6_5
    uint32_t ecuAufmt66Aufmt6Dword6;                                        // 0xC08 : ECU_REG_c08 / ECU_AUFMT_6_6
    uint32_t ecuAufmt67Aufmt6Dword7;                                        // 0xC0C : ECU_REG_c0c / ECU_AUFMT_6_7
    uint32_t ecuAufmt68Aufmt6Dword8;                                        // 0xC10 : ECU_REG_c10 / ECU_AUFMT_6_8
    uint32_t ecuAufmt69Aufmt6Dword9;                                        // 0xC14 : ECU_REG_c14 / ECU_AUFMT_6_9
    uint32_t ecuAufmt7Dw0Aufmt7Dword0;                                      // 0xC18 : ECU_REG_c18 / ECU_AUFMT_7_DW0
    uint32_t ecuAufmt71Aufmt7Dword1;                                        // 0xC1C : ECU_REG_c1c / ECU_AUFMT_7_1
    uint32_t ecuAufmt72Aufmt7Dword2;                                        // 0xC20 : ECU_REG_c20 / ECU_AUFMT_7_2
    uint32_t ecuAufmt73Aufmt7Dword3;                                        // 0xC24 : ECU_REG_c24 / ECU_AUFMT_7_3
    uint32_t ecuAufmt74Aufmt7Dword4;                                        // 0xC28 : ECU_REG_c28 / ECU_AUFMT_7_4
    uint32_t ecuAufmt75Aufmt7Dword5;                                        // 0xC2C : ECU_REG_c2c / ECU_AUFMT_7_5
    uint32_t ecuAufmt76Aufmt7Dword6;                                        // 0xC30 : ECU_REG_c30 / ECU_AUFMT_7_6
    uint32_t ecuAufmt77Aufmt7Dword7;                                        // 0xC34 : ECU_REG_c34 / ECU_AUFMT_7_7
    uint32_t ecuAufmt78Aufmt7Dword8;                                        // 0xC38 : ECU_REG_c38 / ECU_AUFMT_7_8
    uint32_t ecuAufmt79Aufmt7Dword9;                                        // 0xC3C : ECU_REG_c3c / ECU_AUFMT_7_9
    uint32_t ecuAufmt8Dw0Aufmt8Dword0;                                      // 0xC40 : ECU_REG_c40 / ECU_AUFMT_8_DW0
    uint32_t ecuAufmt81Aufmt8Dword1;                                        // 0xC44 : ECU_REG_c44 / ECU_AUFMT_8_1
    uint32_t ecuAufmt82Aufmt8Dword2;                                        // 0xC48 : ECU_REG_c48 / ECU_AUFMT_8_2
    uint32_t ecuAufmt83Aufmt8Dword3;                                        // 0xC4C : ECU_REG_c4c / ECU_AUFMT_8_3
    uint32_t ecuAufmt84Aufmt8Dword4;                                        // 0xC50 : ECU_REG_c50 / ECU_AUFMT_8_4
    uint32_t ecuAufmt85Aufmt8Dword5;                                        // 0xC54 : ECU_REG_c54 / ECU_AUFMT_8_5
    uint32_t ecuAufmt86Aufmt8Dword6;                                        // 0xC58 : ECU_REG_c58 / ECU_AUFMT_8_6
    uint32_t ecuAufmt87Aufmt8Dword7;                                        // 0xC5C : ECU_REG_c5c / ECU_AUFMT_8_7
    uint32_t ecuAufmt88Aufmt8Dword8;                                        // 0xC60 : ECU_REG_c60 / ECU_AUFMT_8_8
    uint32_t ecuAufmt89Aufmt8Dword9;                                        // 0xC64 : ECU_REG_c64 / ECU_AUFMT_8_9
    uint32_t ecuAufmt9Dw0Aufmt9Dword0;                                      // 0xC68 : ECU_REG_c68 / ECU_AUFMT_9_DW0
    uint32_t ecuAufmt91Aufmt9Dword1;                                        // 0xC6C : ECU_REG_c6c / ECU_AUFMT_9_1
    uint32_t ecuAufmt92Aufmt9Dword2;                                        // 0xC70 : ECU_REG_c70 / ECU_AUFMT_9_2
    uint32_t ecuAufmt93Aufmt9Dword3;                                        // 0xC74 : ECU_REG_c74 / ECU_AUFMT_9_3
    uint32_t ecuAufmt94Aufmt9Dword4;                                        // 0xC78 : ECU_REG_c78 / ECU_AUFMT_9_4
    uint32_t ecuAufmt95Aufmt9Dword5;                                        // 0xC7C : ECU_REG_c7c / ECU_AUFMT_9_5
    uint32_t ecuAufmt96Aufmt9Dword6;                                        // 0xC80 : ECU_REG_c80 / ECU_AUFMT_9_6
    uint32_t ecuAufmt97Aufmt9Dword7;                                        // 0xC84 : ECU_REG_c84 / ECU_AUFMT_9_7
    uint32_t ecuAufmt98Aufmt9Dword8;                                        // 0xC88 : ECU_REG_c88 / ECU_AUFMT_9_8
    uint32_t ecuAufmt99Aufmt9Dword9;                                        // 0xC8C : ECU_REG_c8c / ECU_AUFMT_9_9
    uint32_t ecuAufmt10Dw0Aufmt10Dword0;                                    // 0xC90 : ECU_REG_c90 / ECU_AUFMT_10_DW0
    uint32_t ecuAufmt101Aufmt10Dword1;                                      // 0xC94 : ECU_REG_c94 / ECU_AUFMT_10_1
    uint32_t ecuAufmt102Aufmt10Dword2;                                      // 0xC98 : ECU_REG_c98 / ECU_AUFMT_10_2
    uint32_t ecuAufmt103Aufmt10Dword3;                                      // 0xC9C : ECU_REG_c9c / ECU_AUFMT_10_3
    uint32_t ecuAufmt104Aufmt10Dword4;                                      // 0xCA0 : ECU_REG_ca0 / ECU_AUFMT_10_4
    uint32_t ecuAufmt105Aufmt10Dword5;                                      // 0xCA4 : ECU_REG_ca4 / ECU_AUFMT_10_5
    uint32_t ecuAufmt106Aufmt10Dword6;                                      // 0xCA8 : ECU_REG_ca8 / ECU_AUFMT_10_6
    uint32_t ecuAufmt107Aufmt10Dword7;                                      // 0xCAC : ECU_REG_cac / ECU_AUFMT_10_7
    uint32_t ecuAufmt108Aufmt10Dword8;                                      // 0xCB0 : ECU_REG_cb0 / ECU_AUFMT_10_8
    uint32_t ecuAufmt109Aufmt10Dword9;                                      // 0xCB4 : ECU_REG_cb4 / ECU_AUFMT_10_9
    uint32_t ecuAufmt11Dw0Aufmt11Dword0;                                    // 0xCB8 : ECU_REG_cb8 / ECU_AUFMT_11_DW0
    uint32_t ecuAufmt111Aufmt11Dword1;                                      // 0xCBC : ECU_REG_cbc / ECU_AUFMT_11_1
    uint32_t ecuAufmt112Aufmt11Dword2;                                      // 0xCC0 : ECU_REG_cc0 / ECU_AUFMT_11_2
    uint32_t ecuAufmt113Aufmt11Dword3;                                      // 0xCC4 : ECU_REG_cc4 / ECU_AUFMT_11_3
    uint32_t ecuAufmt114Aufmt11Dword4;                                      // 0xCC8 : ECU_REG_cc8 / ECU_AUFMT_11_4
    uint32_t ecuAufmt115Aufmt11Dword5;                                      // 0xCCC : ECU_REG_ccc / ECU_AUFMT_11_5
    uint32_t ecuAufmt116Aufmt11Dword6;                                      // 0xCD0 : ECU_REG_cd0 / ECU_AUFMT_11_6
    uint32_t ecuAufmt117Aufmt11Dword7;                                      // 0xCD4 : ECU_REG_cd4 / ECU_AUFMT_11_7
    uint32_t ecuAufmt118Aufmt11Dword8;                                      // 0xCD8 : ECU_REG_cd8 / ECU_AUFMT_11_8
    uint32_t ecuAufmt119Aufmt11Dword9;                                      // 0xCDC : ECU_REG_cdc / ECU_AUFMT_11_9
    uint32_t ecuAufmt12Dw0Aufmt12Dword0;                                    // 0xCE0 : ECU_REG_ce0 / ECU_AUFMT_12_DW0
    uint32_t ecuAufmt121Aufmt12Dword1;                                      // 0xCE4 : ECU_REG_ce4 / ECU_AUFMT_12_1
    uint32_t ecuAufmt122Aufmt12Dword2;                                      // 0xCE8 : ECU_REG_ce8 / ECU_AUFMT_12_2
    uint32_t ecuAufmt123Aufmt12Dword3;                                      // 0xCEC : ECU_REG_cec / ECU_AUFMT_12_3
    uint32_t ecuAufmt124Aufmt12Dword4;                                      // 0xCF0 : ECU_REG_cf0 / ECU_AUFMT_12_4
    uint32_t ecuAufmt125Aufmt12Dword5;                                      // 0xCF4 : ECU_REG_cf4 / ECU_AUFMT_12_5
    uint32_t ecuAufmt126Aufmt12Dword6;                                      // 0xCF8 : ECU_REG_cf8 / ECU_AUFMT_12_6
    uint32_t ecuAufmt127Aufmt12Dword7;                                      // 0xCFC : ECU_REG_cfc / ECU_AUFMT_12_7
    uint32_t ecuAufmt128Aufmt12Dword8;                                      // 0xD00 : ECU_REG_d00 / ECU_AUFMT_12_8
    uint32_t ecuAufmt129Aufmt12Dword9;                                      // 0xD04 : ECU_REG_d04 / ECU_AUFMT_12_9
    uint32_t ecuAufmt13Dw0Aufmt13Dword0;                                    // 0xD08 : ECU_REG_d08 / ECU_AUFMT_13_DW0
    uint32_t ecuAufmt131Aufmt13Dword1;                                      // 0xD0C : ECU_REG_d0c / ECU_AUFMT_13_1
    uint32_t ecuAufmt132Aufmt13Dword2;                                      // 0xD10 : ECU_REG_d10 / ECU_AUFMT_13_2
    uint32_t ecuAufmt133Aufmt13Dword3;                                      // 0xD14 : ECU_REG_d14 / ECU_AUFMT_13_3
    uint32_t ecuAufmt134Aufmt13Dword4;                                      // 0xD18 : ECU_REG_d18 / ECU_AUFMT_13_4
    uint32_t ecuAufmt135Aufmt13Dword5;                                      // 0xD1C : ECU_REG_d1c / ECU_AUFMT_13_5
    uint32_t ecuAufmt136Aufmt13Dword6;                                      // 0xD20 : ECU_REG_d20 / ECU_AUFMT_13_6
    uint32_t ecuAufmt137Aufmt13Dword7;                                      // 0xD24 : ECU_REG_d24 / ECU_AUFMT_13_7
    uint32_t ecuAufmt138Aufmt13Dword8;                                      // 0xD28 : ECU_REG_d28 / ECU_AUFMT_13_8
    uint32_t ecuAufmt139Aufmt13Dword9;                                      // 0xD2C : ECU_REG_d2c / ECU_AUFMT_13_9
    uint32_t ecuAufmt14Dw0Aufmt14Dword0;                                    // 0xD30 : ECU_REG_d30 / ECU_AUFMT_14_DW0
    uint32_t ecuAufmt141Aufmt14Dword1;                                      // 0xD34 : ECU_REG_d34 / ECU_AUFMT_14_1
    uint32_t ecuAufmt142Aufmt14Dword2;                                      // 0xD38 : ECU_REG_d38 / ECU_AUFMT_14_2
    uint32_t ecuAufmt143Aufmt14Dword3;                                      // 0xD3C : ECU_REG_d3c / ECU_AUFMT_14_3
    uint32_t ecuAufmt144Aufmt14Dword4;                                      // 0xD40 : ECU_REG_d40 / ECU_AUFMT_14_4
    uint32_t ecuAufmt145Aufmt14Dword5;                                      // 0xD44 : ECU_REG_d44 / ECU_AUFMT_14_5
    uint32_t ecuAufmt146Aufmt14Dword6;                                      // 0xD48 : ECU_REG_d48 / ECU_AUFMT_14_6
    uint32_t ecuAufmt147Aufmt14Dword7;                                      // 0xD4C : ECU_REG_d4c / ECU_AUFMT_14_7
    uint32_t ecuAufmt148Aufmt14Dword8;                                      // 0xD50 : ECU_REG_d50 / ECU_AUFMT_14_8
    uint32_t ecuAufmt149Aufmt14Dword9;                                      // 0xD54 : ECU_REG_d54 / ECU_AUFMT_14_9
    uint32_t ecuAufmt15Dw0Aufmt15Dword0;                                    // 0xD58 : ECU_REG_d58 / ECU_AUFMT_15_DW0
    uint32_t ecuAufmt151Aufmt15Dword1;                                      // 0xD5C : ECU_REG_d5c / ECU_AUFMT_15_1
    uint32_t ecuAufmt152Aufmt15Dword2;                                      // 0xD60 : ECU_REG_d60 / ECU_AUFMT_15_2
    uint32_t ecuAufmt153Aufmt15Dword3;                                      // 0xD64 : ECU_REG_d64 / ECU_AUFMT_15_3
    uint32_t ecuAufmt154Aufmt15Dword4;                                      // 0xD68 : ECU_REG_d68 / ECU_AUFMT_15_4
    uint32_t ecuAufmt155Aufmt15Dword5;                                      // 0xD6C : ECU_REG_d6c / ECU_AUFMT_15_5
    uint32_t ecuAufmt156Aufmt15Dword6;                                      // 0xD70 : ECU_REG_d70 / ECU_AUFMT_15_6
    uint32_t ecuAufmt157Aufmt15Dword7;                                      // 0xD74 : ECU_REG_d74 / ECU_AUFMT_15_7
    uint32_t ecuAufmt158Aufmt15Dword8;                                      // 0xD78 : ECU_REG_d78 / ECU_AUFMT_15_8
    uint32_t ecuAufmt159Aufmt15Dword9;                                      // 0xD7C : ECU_REG_d7c / ECU_AUFMT_15_9
    uint32_t ecuAufmt16Dw0Aufmt16Dword0;                                    // 0xD80 : ECU_REG_d80 / ECU_AUFMT_16_DW0
    uint32_t ecuAufmt161Aufmt16Dword1;                                      // 0xD84 : ECU_REG_d84 / ECU_AUFMT_16_1
    uint32_t ecuAufmt162Aufmt16Dword2;                                      // 0xD88 : ECU_REG_d88 / ECU_AUFMT_16_2
    uint32_t ecuAufmt163Aufmt16Dword3;                                      // 0xD8C : ECU_REG_d8c / ECU_AUFMT_16_3
    uint32_t ecuAufmt164Aufmt16Dword4;                                      // 0xD90 : ECU_REG_d90 / ECU_AUFMT_16_4
    uint32_t ecuAufmt165Aufmt16Dword5;                                      // 0xD94 : ECU_REG_d94 / ECU_AUFMT_16_5
    uint32_t ecuAufmt166Aufmt16Dword6;                                      // 0xD98 : ECU_REG_d98 / ECU_AUFMT_16_6
    uint32_t ecuAufmt167Aufmt16Dword7;                                      // 0xD9C : ECU_REG_d9c / ECU_AUFMT_16_7
    uint32_t ecuAufmt168Aufmt16Dword8;                                      // 0xDA0 : ECU_REG_da0 / ECU_AUFMT_16_8
    uint32_t ecuAufmt169Aufmt16Dword9;                                      // 0xDA4 : ECU_REG_da4 / ECU_AUFMT_16_9
    uint32_t ecuAufmt17Dw0Aufmt17Dword0;                                    // 0xDA8 : ECU_REG_da8 / ECU_AUFMT_17_DW0
    uint32_t ecuAufmt171Aufmt17Dword1;                                      // 0xDAC : ECU_REG_dac / ECU_AUFMT_17_1
    uint32_t ecuAufmt172Aufmt17Dword2;                                      // 0xDB0 : ECU_REG_db0 / ECU_AUFMT_17_2
    uint32_t ecuAufmt173Aufmt17Dword3;                                      // 0xDB4 : ECU_REG_db4 / ECU_AUFMT_17_3
    uint32_t ecuAufmt174Aufmt17Dword4;                                      // 0xDB8 : ECU_REG_db8 / ECU_AUFMT_17_4
    uint32_t ecuAufmt175Aufmt17Dword5;                                      // 0xDBC : ECU_REG_dbc / ECU_AUFMT_17_5
    uint32_t ecuAufmt176Aufmt17Dword6;                                      // 0xDC0 : ECU_REG_dc0 / ECU_AUFMT_17_6
    uint32_t ecuAufmt177Aufmt17Dword7;                                      // 0xDC4 : ECU_REG_dc4 / ECU_AUFMT_17_7
    uint32_t ecuAufmt178Aufmt17Dword8;                                      // 0xDC8 : ECU_REG_dc8 / ECU_AUFMT_17_8
    uint32_t ecuAufmt179Aufmt17Dword9;                                      // 0xDCC : ECU_REG_dcc / ECU_AUFMT_17_9
    uint32_t ecuAufmt18Dw0Aufmt18Dword0;                                    // 0xDD0 : ECU_REG_dd0 / ECU_AUFMT_18_DW0
    uint32_t ecuAufmt181Aufmt18Dword1;                                      // 0xDD4 : ECU_REG_dd4 / ECU_AUFMT_18_1
    uint32_t ecuAufmt182Aufmt18Dword2;                                      // 0xDD8 : ECU_REG_dd8 / ECU_AUFMT_18_2
    uint32_t ecuAufmt183Aufmt18Dword3;                                      // 0xDDC : ECU_REG_ddc / ECU_AUFMT_18_3
    uint32_t ecuAufmt184Aufmt18Dword4;                                      // 0xDE0 : ECU_REG_de0 / ECU_AUFMT_18_4
    uint32_t ecuAufmt185Aufmt18Dword5;                                      // 0xDE4 : ECU_REG_de4 / ECU_AUFMT_18_5
    uint32_t ecuAufmt186Aufmt18Dword6;                                      // 0xDE8 : ECU_REG_de8 / ECU_AUFMT_18_6
    uint32_t ecuAufmt187Aufmt18Dword7;                                      // 0xDEC : ECU_REG_dec / ECU_AUFMT_18_7
    uint32_t ecuAufmt188Aufmt18Dword8;                                      // 0xDF0 : ECU_REG_df0 / ECU_AUFMT_18_8
    uint32_t ecuAufmt189Aufmt18Dword9;                                      // 0xDF4 : ECU_REG_df4 / ECU_AUFMT_18_9
    uint32_t ecuAufmt19Dw0Aufmt19Dword0;                                    // 0xDF8 : ECU_REG_df8 / ECU_AUFMT_19_DW0
    uint32_t ecuAufmt191Aufmt19Dword1;                                      // 0xDFC : ECU_REG_dfc / ECU_AUFMT_19_1
    uint32_t ecuAufmt192Aufmt19Dword2;                                      // 0xE00 : ECU_REG_e00 / ECU_AUFMT_19_2
    uint32_t ecuAufmt193Aufmt19Dword3;                                      // 0xE04 : ECU_REG_e04 / ECU_AUFMT_19_3
    uint32_t ecuAufmt194Aufmt19Dword4;                                      // 0xE08 : ECU_REG_e08 / ECU_AUFMT_19_4
    uint32_t ecuAufmt195Aufmt19Dword5;                                      // 0xE0C : ECU_REG_e0c / ECU_AUFMT_19_5
    uint32_t ecuAufmt196Aufmt19Dword6;                                      // 0xE10 : ECU_REG_e10 / ECU_AUFMT_19_6
    uint32_t ecuAufmt197Aufmt19Dword7;                                      // 0xE14 : ECU_REG_e14 / ECU_AUFMT_19_7
    uint32_t ecuAufmt198Aufmt19Dword8;                                      // 0xE18 : ECU_REG_e18 / ECU_AUFMT_19_8
    uint32_t ecuAufmt199Aufmt19Dword9;                                      // 0xE1C : ECU_REG_e1c / ECU_AUFMT_19_9
    uint32_t ecuAufmt20Dw0Aufmt20Dword0;                                    // 0xE20 : ECU_REG_e20 / ECU_AUFMT_20_DW0
    uint32_t ecuAufmt201Aufmt20Dword1;                                      // 0xE24 : ECU_REG_e24 / ECU_AUFMT_20_1
    uint32_t ecuAufmt202Aufmt20Dword2;                                      // 0xE28 : ECU_REG_e28 / ECU_AUFMT_20_2
    uint32_t ecuAufmt203Aufmt20Dword3;                                      // 0xE2C : ECU_REG_e2c / ECU_AUFMT_20_3
    uint32_t ecuAufmt204Aufmt20Dword4;                                      // 0xE30 : ECU_REG_e30 / ECU_AUFMT_20_4
    uint32_t ecuAufmt205Aufmt20Dword5;                                      // 0xE34 : ECU_REG_e34 / ECU_AUFMT_20_5
    uint32_t ecuAufmt206Aufmt20Dword6;                                      // 0xE38 : ECU_REG_e38 / ECU_AUFMT_20_6
    uint32_t ecuAufmt207Aufmt20Dword7;                                      // 0xE3C : ECU_REG_e3c / ECU_AUFMT_20_7
    uint32_t ecuAufmt208Aufmt20Dword8;                                      // 0xE40 : ECU_REG_e40 / ECU_AUFMT_20_8
    uint32_t ecuAufmt209Aufmt20Dword9;                                      // 0xE44 : ECU_REG_e44 / ECU_AUFMT_20_9
    uint32_t ecuAufmt21Dw0Aufmt21Dword0;                                    // 0xE48 : ECU_REG_e48 / ECU_AUFMT_21_DW0
    uint32_t ecuAufmt211Aufmt21Dword1;                                      // 0xE4C : ECU_REG_e4c / ECU_AUFMT_21_1
    uint32_t ecuAufmt212Aufmt21Dword2;                                      // 0xE50 : ECU_REG_e50 / ECU_AUFMT_21_2
    uint32_t ecuAufmt213Aufmt21Dword3;                                      // 0xE54 : ECU_REG_e54 / ECU_AUFMT_21_3
    uint32_t ecuAufmt214Aufmt21Dword4;                                      // 0xE58 : ECU_REG_e58 / ECU_AUFMT_21_4
    uint32_t ecuAufmt215Aufmt21Dword5;                                      // 0xE5C : ECU_REG_e5c / ECU_AUFMT_21_5
    uint32_t ecuAufmt216Aufmt21Dword6;                                      // 0xE60 : ECU_REG_e60 / ECU_AUFMT_21_6
    uint32_t ecuAufmt217Aufmt21Dword7;                                      // 0xE64 : ECU_REG_e64 / ECU_AUFMT_21_7
    uint32_t ecuAufmt218Aufmt21Dword8;                                      // 0xE68 : ECU_REG_e68 / ECU_AUFMT_21_8
    uint32_t ecuAufmt219Aufmt21Dword9;                                      // 0xE6C : ECU_REG_e6c / ECU_AUFMT_21_9
    uint32_t ecuAufmt22Dw0Aufmt22Dword0;                                    // 0xE70 : ECU_REG_e70 / ECU_AUFMT_22_DW0
    uint32_t ecuAufmt221Aufmt22Dword1;                                      // 0xE74 : ECU_REG_e74 / ECU_AUFMT_22_1
    uint32_t ecuAufmt222Aufmt22Dword2;                                      // 0xE78 : ECU_REG_e78 / ECU_AUFMT_22_2
    uint32_t ecuAufmt223Aufmt22Dword3;                                      // 0xE7C : ECU_REG_e7c / ECU_AUFMT_22_3
    uint32_t ecuAufmt224Aufmt22Dword4;                                      // 0xE80 : ECU_REG_e80 / ECU_AUFMT_22_4
    uint32_t ecuAufmt225Aufmt22Dword5;                                      // 0xE84 : ECU_REG_e84 / ECU_AUFMT_22_5
    uint32_t ecuAufmt226Aufmt22Dword6;                                      // 0xE88 : ECU_REG_e88 / ECU_AUFMT_22_6
    uint32_t ecuAufmt227Aufmt22Dword7;                                      // 0xE8C : ECU_REG_e8c / ECU_AUFMT_22_7
    uint32_t ecuAufmt228Aufmt22Dword8;                                      // 0xE90 : ECU_REG_e90 / ECU_AUFMT_22_8
    uint32_t ecuAufmt229Aufmt22Dword9;                                      // 0xE94 : ECU_REG_e94 / ECU_AUFMT_22_9
    uint32_t ecuAufmt23Dw0Aufmt23Dword0;                                    // 0xE98 : ECU_REG_e98 / ECU_AUFMT_23_DW0
    uint32_t ecuAufmt231Aufmt23Dword1;                                      // 0xE9C : ECU_REG_e9c / ECU_AUFMT_23_1
    uint32_t ecuAufmt232Aufmt23Dword2;                                      // 0xEA0 : ECU_REG_ea0 / ECU_AUFMT_23_2
    uint32_t ecuAufmt233Aufmt23Dword3;                                      // 0xEA4 : ECU_REG_ea4 / ECU_AUFMT_23_3
    uint32_t ecuAufmt234Aufmt23Dword4;                                      // 0xEA8 : ECU_REG_ea8 / ECU_AUFMT_23_4
    uint32_t ecuAufmt235Aufmt23Dword5;                                      // 0xEAC : ECU_REG_eac / ECU_AUFMT_23_5
    uint32_t ecuAufmt236Aufmt23Dword6;                                      // 0xEB0 : ECU_REG_eb0 / ECU_AUFMT_23_6
    uint32_t ecuAufmt237Aufmt23Dword7;                                      // 0xEB4 : ECU_REG_eb4 / ECU_AUFMT_23_7
    uint32_t ecuAufmt238Aufmt23Dword8;                                      // 0xEB8 : ECU_REG_eb8 / ECU_AUFMT_23_8
    uint32_t ecuAufmt239Aufmt23Dword9;                                      // 0xEBC : ECU_REG_ebc / ECU_AUFMT_23_9
    uint32_t ecuAufmt24Dw0Aufmt24Dword0;                                    // 0xEC0 : ECU_REG_ec0 / ECU_AUFMT_24_DW0
    uint32_t ecuAufmt241Aufmt24Dword1;                                      // 0xEC4 : ECU_REG_ec4 / ECU_AUFMT_24_1
    uint32_t ecuAufmt242Aufmt24Dword2;                                      // 0xEC8 : ECU_REG_ec8 / ECU_AUFMT_24_2
    uint32_t ecuAufmt243Aufmt24Dword3;                                      // 0xECC : ECU_REG_ecc / ECU_AUFMT_24_3
    uint32_t ecuAufmt244Aufmt24Dword4;                                      // 0xED0 : ECU_REG_ed0 / ECU_AUFMT_24_4
    uint32_t ecuAufmt245Aufmt24Dword5;                                      // 0xED4 : ECU_REG_ed4 / ECU_AUFMT_24_5
    uint32_t ecuAufmt246Aufmt24Dword6;                                      // 0xED8 : ECU_REG_ed8 / ECU_AUFMT_24_6
    uint32_t ecuAufmt247Aufmt24Dword7;                                      // 0xEDC : ECU_REG_edc / ECU_AUFMT_24_7
    uint32_t ecuAufmt248Aufmt24Dword8;                                      // 0xEE0 : ECU_REG_ee0 / ECU_AUFMT_24_8
    uint32_t ecuAufmt249Aufmt24Dword9;                                      // 0xEE4 : ECU_REG_ee4 / ECU_AUFMT_24_9
    uint32_t ecuAufmt25Dw0Aufmt25Dword0;                                    // 0xEE8 : ECU_REG_ee8 / ECU_AUFMT_25_DW0
    uint32_t ecuAufmt251Aufmt25Dword1;                                      // 0xEEC : ECU_REG_eec / ECU_AUFMT_25_1
    uint32_t ecuAufmt252Aufmt25Dword2;                                      // 0xEF0 : ECU_REG_ef0 / ECU_AUFMT_25_2
    uint32_t ecuAufmt253Aufmt25Dword3;                                      // 0xEF4 : ECU_REG_ef4 / ECU_AUFMT_25_3
    uint32_t ecuAufmt254Aufmt25Dword4;                                      // 0xEF8 : ECU_REG_ef8 / ECU_AUFMT_25_4
    uint32_t ecuAufmt255Aufmt25Dword5;                                      // 0xEFC : ECU_REG_efc / ECU_AUFMT_25_5
    uint32_t ecuAufmt256Aufmt25Dword6;                                      // 0xF00 : ECU_REG_f00 / ECU_AUFMT_25_6
    uint32_t ecuAufmt257Aufmt25Dword7;                                      // 0xF04 : ECU_REG_f04 / ECU_AUFMT_25_7
    uint32_t ecuAufmt258Aufmt25Dword8;                                      // 0xF08 : ECU_REG_f08 / ECU_AUFMT_25_8
    uint32_t ecuAufmt259Aufmt25Dword9;                                      // 0xF0C : ECU_REG_f0c / ECU_AUFMT_25_9
    uint32_t ecuAufmt26Dw0Aufmt26Dword0;                                    // 0xF10 : ECU_REG_f10 / ECU_AUFMT_26_DW0
    uint32_t ecuAufmt261Aufmt26Dword1;                                      // 0xF14 : ECU_REG_f14 / ECU_AUFMT_26_1
    uint32_t ecuAufmt262Aufmt26Dword2;                                      // 0xF18 : ECU_REG_f18 / ECU_AUFMT_26_2
    uint32_t ecuAufmt263Aufmt26Dword3;                                      // 0xF1C : ECU_REG_f1c / ECU_AUFMT_26_3
    uint32_t ecuAufmt264Aufmt26Dword4;                                      // 0xF20 : ECU_REG_f20 / ECU_AUFMT_26_4
    uint32_t ecuAufmt265Aufmt26Dword5;                                      // 0xF24 : ECU_REG_f24 / ECU_AUFMT_26_5
    uint32_t ecuAufmt266Aufmt26Dword6;                                      // 0xF28 : ECU_REG_f28 / ECU_AUFMT_26_6
    uint32_t ecuAufmt267Aufmt26Dword7;                                      // 0xF2C : ECU_REG_f2c / ECU_AUFMT_26_7
    uint32_t ecuAufmt268Aufmt26Dword8;                                      // 0xF30 : ECU_REG_f30 / ECU_AUFMT_26_8
    uint32_t ecuAufmt269Aufmt26Dword9;                                      // 0xF34 : ECU_REG_f34 / ECU_AUFMT_26_9
    uint32_t ecuAufmt27Dw0Aufmt27Dword0;                                    // 0xF38 : ECU_REG_f38 / ECU_AUFMT_27_DW0
    uint32_t ecuAufmt271Aufmt27Dword1;                                      // 0xF3C : ECU_REG_f3c / ECU_AUFMT_27_1
    uint32_t ecuAufmt272Aufmt27Dword2;                                      // 0xF40 : ECU_REG_f40 / ECU_AUFMT_27_2
    uint32_t ecuAufmt273Aufmt27Dword3;                                      // 0xF44 : ECU_REG_f44 / ECU_AUFMT_27_3
    uint32_t ecuAufmt274Aufmt27Dword4;                                      // 0xF48 : ECU_REG_f48 / ECU_AUFMT_27_4
    uint32_t ecuAufmt275Aufmt27Dword5;                                      // 0xF4C : ECU_REG_f4c / ECU_AUFMT_27_5
    uint32_t ecuAufmt276Aufmt27Dword6;                                      // 0xF50 : ECU_REG_f50 / ECU_AUFMT_27_6
    uint32_t ecuAufmt277Aufmt27Dword7;                                      // 0xF54 : ECU_REG_f54 / ECU_AUFMT_27_7
    uint32_t ecuAufmt278Aufmt27Dword8;                                      // 0xF58 : ECU_REG_f58 / ECU_AUFMT_27_8
    uint32_t ecuAufmt279Aufmt27Dword9;                                      // 0xF5C : ECU_REG_f5c / ECU_AUFMT_27_9
    uint32_t ecuAufmt28Dw0Aufmt28Dword0;                                    // 0xF60 : ECU_REG_f60 / ECU_AUFMT_28_DW0
    uint32_t ecuAufmt281Aufmt28Dword1;                                      // 0xF64 : ECU_REG_f64 / ECU_AUFMT_28_1
    uint32_t ecuAufmt282Aufmt28Dword2;                                      // 0xF68 : ECU_REG_f68 / ECU_AUFMT_28_2
    uint32_t ecuAufmt283Aufmt28Dword3;                                      // 0xF6C : ECU_REG_f6c / ECU_AUFMT_28_3
    uint32_t ecuAufmt284Aufmt28Dword4;                                      // 0xF70 : ECU_REG_f70 / ECU_AUFMT_28_4
    uint32_t ecuAufmt285Aufmt28Dword5;                                      // 0xF74 : ECU_REG_f74 / ECU_AUFMT_28_5
    uint32_t ecuAufmt286Aufmt28Dword6;                                      // 0xF78 : ECU_REG_f78 / ECU_AUFMT_28_6
    uint32_t ecuAufmt287Aufmt28Dword7;                                      // 0xF7C : ECU_REG_f7c / ECU_AUFMT_28_7
    uint32_t ecuAufmt288Aufmt28Dword8;                                      // 0xF80 : ECU_REG_f80 / ECU_AUFMT_28_8
    uint32_t ecuAufmt289Aufmt28Dword9;                                      // 0xF84 : ECU_REG_f84 / ECU_AUFMT_28_9
    uint32_t ecuAufmt29Dw0Aufmt29Dword0;                                    // 0xF88 : ECU_REG_f88 / ECU_AUFMT_29_DW0
    uint32_t ecuAufmt291Aufmt29Dword1;                                      // 0xF8C : ECU_REG_f8c / ECU_AUFMT_29_1
    uint32_t ecuAufmt292Aufmt29Dword2;                                      // 0xF90 : ECU_REG_f90 / ECU_AUFMT_29_2
    uint32_t ecuAufmt293Aufmt29Dword3;                                      // 0xF94 : ECU_REG_f94 / ECU_AUFMT_29_3
    uint32_t ecuAufmt294Aufmt29Dword4;                                      // 0xF98 : ECU_REG_f98 / ECU_AUFMT_29_4
    uint32_t ecuAufmt295Aufmt29Dword5;                                      // 0xF9C : ECU_REG_f9c / ECU_AUFMT_29_5
    uint32_t ecuAufmt296Aufmt29Dword6;                                      // 0xFA0 : ECU_REG_fa0 / ECU_AUFMT_29_6
    uint32_t ecuAufmt297Aufmt29Dword7;                                      // 0xFA4 : ECU_REG_fa4 / ECU_AUFMT_29_7
    uint32_t ecuAufmt298Aufmt29Dword8;                                      // 0xFA8 : ECU_REG_fa8 / ECU_AUFMT_29_8
    uint32_t ecuAufmt299Aufmt29Dword9;                                      // 0xFAC : ECU_REG_fac / ECU_AUFMT_29_9
    uint32_t ecuAufmt30Dw0Aufmt30Dword0;                                    // 0xFB0 : ECU_REG_fb0 / ECU_AUFMT_30_DW0
    uint32_t ecuAufmt301Aufmt30Dword1;                                      // 0xFB4 : ECU_REG_fb4 / ECU_AUFMT_30_1
    uint32_t ecuAufmt302Aufmt30Dword2;                                      // 0xFB8 : ECU_REG_fb8 / ECU_AUFMT_30_2
    uint32_t ecuAufmt303Aufmt30Dword3;                                      // 0xFBC : ECU_REG_fbc / ECU_AUFMT_30_3
    uint32_t ecuAufmt304Aufmt30Dword4;                                      // 0xFC0 : ECU_REG_fc0 / ECU_AUFMT_30_4
    uint32_t ecuAufmt305Aufmt30Dword5;                                      // 0xFC4 : ECU_REG_fc4 / ECU_AUFMT_30_5
    uint32_t ecuAufmt306Aufmt30Dword6;                                      // 0xFC8 : ECU_REG_fc8 / ECU_AUFMT_30_6
    uint32_t ecuAufmt307Aufmt30Dword7;                                      // 0xFCC : ECU_REG_fcc / ECU_AUFMT_30_7
    uint32_t ecuAufmt308Aufmt30Dword8;                                      // 0xFD0 : ECU_REG_fd0 / ECU_AUFMT_30_8
    uint32_t ecuAufmt309Aufmt30Dword9;                                      // 0xFD4 : ECU_REG_fd4 / ECU_AUFMT_30_9
    uint32_t ecuAufmt31Dw0Aufmt31Dword0;                                    // 0xFD8 : ECU_REG_fd8 / ECU_AUFMT_31_DW0
    uint32_t ecuAufmt311Aufmt31Dword1;                                      // 0xFDC : ECU_REG_fdc / ECU_AUFMT_31_1
    uint32_t ecuAufmt312Aufmt31Dword2;                                      // 0xFE0 : ECU_REG_fe0 / ECU_AUFMT_31_2
    uint32_t ecuAufmt313Aufmt31Dword3;                                      // 0xFE4 : ECU_REG_fe4 / ECU_AUFMT_31_3
    uint32_t ecuAufmt314Aufmt31Dword4;                                      // 0xFE8 : ECU_REG_fe8 / ECU_AUFMT_31_4
    uint32_t ecuAufmt315Aufmt31Dword5;                                      // 0xFEC : ECU_REG_fec / ECU_AUFMT_31_5
    uint32_t ecuAufmt316Aufmt31Dword6;                                      // 0xFF0 : ECU_REG_ff0 / ECU_AUFMT_31_6
    uint32_t ecuAufmt317Aufmt31Dword7;                                      // 0xFF4 : ECU_REG_ff4 / ECU_AUFMT_31_7
    uint32_t ecuAufmt318Aufmt31Dword8;                                      // 0xFF8 : ECU_REG_ff8 / ECU_AUFMT_31_8
    uint32_t ecuAufmt319Aufmt31Dword9;                                      // 0xFFC : ECU_REG_ffc / ECU_AUFMT_31_9
    DeepRetryCfgRegister_t deepRetryCfgRegister;                            // 0x1000 : ECU_REG_1000 / Deep Retry CFG Register
    uint32_t deepRetryCommandRegister0EcuDecDrtCmdEtry0;                    // 0x1004 : ECU_REG_1004 / Deep Retry Command Register 0
    uint32_t deepRetryCommandRegister1EcuDecDrtCmdEtry1;                    // 0x1008 : ECU_REG_1008 / Deep Retry Command Register 1
    uint32_t deepRetryCommandRegister2EcuDecDrtCmdEtry2;                    // 0x100C : ECU_REG_100c / Deep Retry Command Register 2
    uint32_t deepRetryCommandRegister3EcuDecDrtCmdEtry3;                    // 0x1010 : ECU_REG_1010 / Deep Retry Command Register 3
    uint32_t deepRetryCommandRegister4EcuDecDrtCmdEtry4;                    // 0x1014 : ECU_REG_1014 / Deep Retry Command Register 4
    uint32_t deepRetryCommandRegister5EcuDecDrtCmdEtry5;                    // 0x1018 : ECU_REG_1018 / Deep Retry Command Register 5
    uint32_t deepRetryCommandRegister6EcuDecDrtCmdEtry6;                    // 0x101C : ECU_REG_101c / Deep Retry Command Register 6
    uint32_t deepRetryCommandRegister7EcuDecDrtCmdEtry7;                    // 0x1020 : ECU_REG_1020 / Deep Retry Command Register 7
    uint32_t deepRetryStatusRegister0EcuDecDrtSttEtry0;                     // 0x1024 : ECU_REG_1024 / Deep Retry Status Register 0
    uint32_t deepRetryStatusRegister1EcuDecDrtSttEtry1;                     // 0x1028 : ECU_REG_1028 / Deep Retry Status Register 1
    uint32_t deepRetryStatusRegister2EcuDecDrtSttEtry2;                     // 0x102C : ECU_REG_102c / Deep Retry Status Register 2
    uint32_t deepRetryStatusRegister3EcuDecDrtSttEtry3;                     // 0x1030 : ECU_REG_1030 / Deep Retry Status Register 3
    uint32_t deepRetryStatusRegister4EcuDecDrtSttEtry4;                     // 0x1034 : ECU_REG_1034 / Deep Retry Status Register 4
    uint32_t deepRetryStatusRegister5EcuDecDrtSttEtry5;                     // 0x1038 : ECU_REG_1038 / Deep Retry Status Register 5
    uint32_t deepRetryStatusRegister6EcuDecDrtSttEtry6;                     // 0x103C : ECU_REG_103c / Deep Retry Status Register 6
    uint32_t deepRetryStatusRegister7EcuDecDrtSttEtry7;                     // 0x1040 : ECU_REG_1040 / Deep Retry Status Register 7
    uint32_t cwmExternalMemoryRegisterLEcuRrtDremBaddrCwmL;                 // 0x1044 : ECU_REG_1044 / CWM External Memory Register L
    CwmExternalMemoryRegisterH_t cwmExternalMemoryRegisterH;                // 0x1048 : ECU_REG_1048 / CWM External Memory Register H
    uint32_t bimExternalMemoryRegisterLEcuRrtDremBaddrBimL;                 // 0x104C : ECU_REG_104c / BIM External Memory Register L
    BimExternalMemoryRegisterH_t bimExternalMemoryRegisterH;                // 0x1050 : ECU_REG_1050 / BIM External Memory Register H
    uint8_t rsvd1054[240];                                                  // 0x1054 : rsvd_1054 / rsvd_1054
    DeepRetryHistogramCommandRegister0_t deepRetryHistogramCommandRegister0;// 0x1144 : ECU_REG_1144 / Deep Retry Histogram Command Register 0
    DeepRetryHistogramCommandRegister1_t deepRetryHistogramCommandRegister1;// 0x1148 : ECU_REG_1148 / Deep Retry Histogram Command Register 1
    DeepRetryHistogramCommandRegister2_t deepRetryHistogramCommandRegister2;// 0x114C : ECU_REG_114c / Deep Retry Histogram Command Register 2
    DeepRetryHistogramCommandRegister3_t deepRetryHistogramCommandRegister3;// 0x1150 : ECU_REG_1150 / Deep Retry Histogram Command Register 3
    DeepRetryHistogramCommandRegister4_t deepRetryHistogramCommandRegister4;// 0x1154 : ECU_REG_1154 / Deep Retry Histogram Command Register 4
    DeepRetryHistogramCommandRegister5_t deepRetryHistogramCommandRegister5;// 0x1158 : ECU_REG_1158 / Deep Retry Histogram Command Register 5
    DeepRetryHistogramCommandRegister6_t deepRetryHistogramCommandRegister6;// 0x115C : ECU_REG_115c / Deep Retry Histogram Command Register 6
    DeepRetryHistogramCommandRegister7_t deepRetryHistogramCommandRegister7;// 0x1160 : ECU_REG_1160 / Deep Retry Histogram Command Register 7
    DeepRetryHistogramStatusRegister0_t deepRetryHistogramStatusRegister0;  // 0x1164 : ECU_REG_1164 / Deep Retry Histogram Status Register 0
    DeepRetryHistogramStatusRegister1_t deepRetryHistogramStatusRegister1;  // 0x1168 : ECU_REG_1168 / Deep Retry Histogram Status Register 1
    DeepRetryHistogramStatusRegister2_t deepRetryHistogramStatusRegister2;  // 0x116C : ECU_REG_116c / Deep Retry Histogram Status Register 2
    DeepRetryHistogramStatusRegister3_t deepRetryHistogramStatusRegister3;  // 0x1170 : ECU_REG_1170 / Deep Retry Histogram Status Register 3
    DeepRetryHistogramStatusRegister4_t deepRetryHistogramStatusRegister4;  // 0x1174 : ECU_REG_1174 / Deep Retry Histogram Status Register 4
    DeepRetryHistogramStatusRegister5_t deepRetryHistogramStatusRegister5;  // 0x1178 : ECU_REG_1178 / Deep Retry Histogram Status Register 5
    DeepRetryHistogramStatusRegister6_t deepRetryHistogramStatusRegister6;  // 0x117C : ECU_REG_117c / Deep Retry Histogram Status Register 6
    DeepRetryHistogramStatusRegister7_t deepRetryHistogramStatusRegister7;  // 0x1180 : ECU_REG_1180 / Deep Retry Histogram Status Register 7
    DeepRetryHistogramDataRegister0_t deepRetryHistogramDataRegister0;      // 0x1184 : ECU_REG_1184 / Deep Retry Histogram Data Register 0
    DeepRetryHistogramDataRegister1_t deepRetryHistogramDataRegister1;      // 0x1188 : ECU_REG_1188 / Deep Retry Histogram Data Register 1
    DeepRetryHistogramDataRegister2_t deepRetryHistogramDataRegister2;      // 0x118C : ECU_REG_118c / Deep Retry Histogram Data Register 2
    DeepRetryHistogramDataRegister3_t deepRetryHistogramDataRegister3;      // 0x1190 : ECU_REG_1190 / Deep Retry Histogram Data Register 3
    DeepRetryHistogramDataRegister4_t deepRetryHistogramDataRegister4;      // 0x1194 : ECU_REG_1194 / Deep Retry Histogram Data Register 4
    DeepRetryHistogramDataRegister5_t deepRetryHistogramDataRegister5;      // 0x1198 : ECU_REG_1198 / Deep Retry Histogram Data Register 5
    DeepRetryHistogramDataRegister6_t deepRetryHistogramDataRegister6;      // 0x119C : ECU_REG_119c / Deep Retry Histogram Data Register 6
    DeepRetryHistogramDataRegister7_t deepRetryHistogramDataRegister7;      // 0x11A0 : ECU_REG_11a0 / Deep Retry Histogram Data Register 7
    uint8_t rsvd11a4[2216];                                                 // 0x11A4 : rsvd_11a4 / rsvd_11a4
    DeepRetryLlrLookupTable0_t deepRetryLlrLookupTable0;                    // 0x1A4C : ECU_REG_1a4c / Deep Retry LLR lookup Table 0
    DeepRetryLlrLookupTable1_t deepRetryLlrLookupTable1;                    // 0x1A50 : ECU_REG_1a50 / Deep Retry LLR lookup Table 1
    DeepRetryLlrLookupTable2_t deepRetryLlrLookupTable2;                    // 0x1A54 : ECU_REG_1a54 / Deep Retry LLR lookup Table 2
    DeepRetryLlrLookupTable3_t deepRetryLlrLookupTable3;                    // 0x1A58 : ECU_REG_1a58 / Deep Retry LLR lookup Table 3
    DeepRetryLlrLookupTable4_t deepRetryLlrLookupTable4;                    // 0x1A5C : ECU_REG_1a5c / Deep Retry LLR lookup Table 4
    DeepRetryLlrLookupTable5_t deepRetryLlrLookupTable5;                    // 0x1A60 : ECU_REG_1a60 / Deep Retry LLR lookup Table 5
    DeepRetryLlrLookupTable6_t deepRetryLlrLookupTable6;                    // 0x1A64 : ECU_REG_1a64 / Deep Retry LLR lookup Table 6
    DeepRetryLlrLookupTable7_t deepRetryLlrLookupTable7;                    // 0x1A68 : ECU_REG_1a68 / Deep Retry LLR lookup Table 7
    DeepRetryLlrLookupTable8_t deepRetryLlrLookupTable8;                    // 0x1A6C : ECU_REG_1a6c / Deep Retry LLR lookup Table 8
    DeepRetryLlrLookupTable9_t deepRetryLlrLookupTable9;                    // 0x1A70 : ECU_REG_1a70 / Deep Retry LLR lookup Table 9
    DeepRetryLlrLookupTable10_t deepRetryLlrLookupTable10;                  // 0x1A74 : ECU_REG_1a74 / Deep Retry LLR lookup Table 10
    DeepRetryLlrLookupTable11_t deepRetryLlrLookupTable11;                  // 0x1A78 : ECU_REG_1a78 / Deep Retry LLR lookup Table 11
    DeepRetryLlrLookupTable12_t deepRetryLlrLookupTable12;                  // 0x1A7C : ECU_REG_1a7c / Deep Retry LLR lookup Table 12
    DeepRetryLlrLookupTable13_t deepRetryLlrLookupTable13;                  // 0x1A80 : ECU_REG_1a80 / Deep Retry LLR lookup Table 13
    DeepRetryLlrLookupTable14_t deepRetryLlrLookupTable14;                  // 0x1A84 : ECU_REG_1a84 / Deep Retry LLR lookup Table 14
    DeepRetryLlrLookupTable15_t deepRetryLlrLookupTable15;                  // 0x1A88 : ECU_REG_1a88 / Deep Retry LLR lookup Table 15
    DeepRetryLlrLookupTable16_t deepRetryLlrLookupTable16;                  // 0x1A8C : ECU_REG_1a8c / Deep Retry LLR lookup Table 16
    DeepRetryLlrLookupTable17_t deepRetryLlrLookupTable17;                  // 0x1A90 : ECU_REG_1a90 / Deep Retry LLR lookup Table 17
    DeepRetryLlrLookupTable18_t deepRetryLlrLookupTable18;                  // 0x1A94 : ECU_REG_1a94 / Deep Retry LLR lookup Table 18
    DeepRetryLlrLookupTable19_t deepRetryLlrLookupTable19;                  // 0x1A98 : ECU_REG_1a98 / Deep Retry LLR lookup Table 19
    DeepRetryLlrLookupTable20_t deepRetryLlrLookupTable20;                  // 0x1A9C : ECU_REG_1a9c / Deep Retry LLR lookup Table 20
    DeepRetryLlrLookupTable21_t deepRetryLlrLookupTable21;                  // 0x1AA0 : ECU_REG_1aa0 / Deep Retry LLR lookup Table 21
    DeepRetryLlrLookupTable22_t deepRetryLlrLookupTable22;                  // 0x1AA4 : ECU_REG_1aa4 / Deep Retry LLR lookup Table 22
    DeepRetryLlrLookupTable23_t deepRetryLlrLookupTable23;                  // 0x1AA8 : ECU_REG_1aa8 / Deep Retry LLR lookup Table 23
    DeepRetryLlrLookupTable24_t deepRetryLlrLookupTable24;                  // 0x1AAC : ECU_REG_1aac / Deep Retry LLR lookup Table 24
    DeepRetryLlrLookupTable25_t deepRetryLlrLookupTable25;                  // 0x1AB0 : ECU_REG_1ab0 / Deep Retry LLR lookup Table 25
    DeepRetryLlrLookupTable26_t deepRetryLlrLookupTable26;                  // 0x1AB4 : ECU_REG_1ab4 / Deep Retry LLR lookup Table 26
    DeepRetryLlrLookupTable27_t deepRetryLlrLookupTable27;                  // 0x1AB8 : ECU_REG_1ab8 / Deep Retry LLR lookup Table 27
    DeepRetryLlrLookupTable28_t deepRetryLlrLookupTable28;                  // 0x1ABC : ECU_REG_1abc / Deep Retry LLR lookup Table 28
    DeepRetryLlrLookupTable29_t deepRetryLlrLookupTable29;                  // 0x1AC0 : ECU_REG_1ac0 / Deep Retry LLR lookup Table 29
    DeepRetryLlrLookupTable30_t deepRetryLlrLookupTable30;                  // 0x1AC4 : ECU_REG_1ac4 / Deep Retry LLR lookup Table 30
    DeepRetryLlrLookupTable31_t deepRetryLlrLookupTable31;                  // 0x1AC8 : ECU_REG_1ac8 / Deep Retry LLR lookup Table 31
    DeepRetryLlrLookupTable32_t deepRetryLlrLookupTable32;                  // 0x1ACC : ECU_REG_1acc / Deep Retry LLR lookup Table 32
    DeepRetryLlrLookupTable33_t deepRetryLlrLookupTable33;                  // 0x1AD0 : ECU_REG_1ad0 / Deep Retry LLR lookup Table 33
    DeepRetryLlrLookupTable34_t deepRetryLlrLookupTable34;                  // 0x1AD4 : ECU_REG_1ad4 / Deep Retry LLR lookup Table 34
    DeepRetryLlrLookupTable35_t deepRetryLlrLookupTable35;                  // 0x1AD8 : ECU_REG_1ad8 / Deep Retry LLR lookup Table 35
    DeepRetryLlrLookupTable36_t deepRetryLlrLookupTable36;                  // 0x1ADC : ECU_REG_1adc / Deep Retry LLR lookup Table 36
    DeepRetryLlrLookupTable37_t deepRetryLlrLookupTable37;                  // 0x1AE0 : ECU_REG_1ae0 / Deep Retry LLR lookup Table 37
    DeepRetryLlrLookupTable38_t deepRetryLlrLookupTable38;                  // 0x1AE4 : ECU_REG_1ae4 / Deep Retry LLR lookup Table 38
    DeepRetryLlrLookupTable39_t deepRetryLlrLookupTable39;                  // 0x1AE8 : ECU_REG_1ae8 / Deep Retry LLR lookup Table 39
    DeepRetryLlrLookupTable40_t deepRetryLlrLookupTable40;                  // 0x1AEC : ECU_REG_1aec / Deep Retry LLR lookup Table 40
    DeepRetryLlrLookupTable41_t deepRetryLlrLookupTable41;                  // 0x1AF0 : ECU_REG_1af0 / Deep Retry LLR lookup Table 41
    DeepRetryLlrLookupTable42_t deepRetryLlrLookupTable42;                  // 0x1AF4 : ECU_REG_1af4 / Deep Retry LLR lookup Table 42
    DeepRetryLlrLookupTable43_t deepRetryLlrLookupTable43;                  // 0x1AF8 : ECU_REG_1af8 / Deep Retry LLR lookup Table 43
    DeepRetryLlrLookupTable44_t deepRetryLlrLookupTable44;                  // 0x1AFC : ECU_REG_1afc / Deep Retry LLR lookup Table 44
    DeepRetryLlrLookupTable45_t deepRetryLlrLookupTable45;                  // 0x1B00 : ECU_REG_1b00 / Deep Retry LLR lookup Table 45
    DeepRetryLlrLookupTable46_t deepRetryLlrLookupTable46;                  // 0x1B04 : ECU_REG_1b04 / Deep Retry LLR lookup Table 46
    DeepRetryLlrLookupTable47_t deepRetryLlrLookupTable47;                  // 0x1B08 : ECU_REG_1b08 / Deep Retry LLR lookup Table 47
    DeepRetryLlrLookupTable48_t deepRetryLlrLookupTable48;                  // 0x1B0C : ECU_REG_1b0c / Deep Retry LLR lookup Table 48
    DeepRetryLlrLookupTable49_t deepRetryLlrLookupTable49;                  // 0x1B10 : ECU_REG_1b10 / Deep Retry LLR lookup Table 49
    DeepRetryLlrLookupTable50_t deepRetryLlrLookupTable50;                  // 0x1B14 : ECU_REG_1b14 / Deep Retry LLR lookup Table 50
    DeepRetryLlrLookupTable51_t deepRetryLlrLookupTable51;                  // 0x1B18 : ECU_REG_1b18 / Deep Retry LLR lookup Table 51
    DeepRetryLlrLookupTable52_t deepRetryLlrLookupTable52;                  // 0x1B1C : ECU_REG_1b1c / Deep Retry LLR lookup Table 52
    DeepRetryLlrLookupTable53_t deepRetryLlrLookupTable53;                  // 0x1B20 : ECU_REG_1b20 / Deep Retry LLR lookup Table 53
    DeepRetryLlrLookupTable54_t deepRetryLlrLookupTable54;                  // 0x1B24 : ECU_REG_1b24 / Deep Retry LLR lookup Table 54
    DeepRetryLlrLookupTable55_t deepRetryLlrLookupTable55;                  // 0x1B28 : ECU_REG_1b28 / Deep Retry LLR lookup Table 55
    DeepRetryLlrLookupTable56_t deepRetryLlrLookupTable56;                  // 0x1B2C : ECU_REG_1b2c / Deep Retry LLR lookup Table 56
    DeepRetryLlrLookupTable57_t deepRetryLlrLookupTable57;                  // 0x1B30 : ECU_REG_1b30 / Deep Retry LLR lookup Table 57
    DeepRetryLlrLookupTable58_t deepRetryLlrLookupTable58;                  // 0x1B34 : ECU_REG_1b34 / Deep Retry LLR lookup Table 58
    DeepRetryLlrLookupTable59_t deepRetryLlrLookupTable59;                  // 0x1B38 : ECU_REG_1b38 / Deep Retry LLR lookup Table 59
    DeepRetryLlrLookupTable60_t deepRetryLlrLookupTable60;                  // 0x1B3C : ECU_REG_1b3c / Deep Retry LLR lookup Table 60
    DeepRetryLlrLookupTable61_t deepRetryLlrLookupTable61;                  // 0x1B40 : ECU_REG_1b40 / Deep Retry LLR lookup Table 61
    DeepRetryLlrLookupTable62_t deepRetryLlrLookupTable62;                  // 0x1B44 : ECU_REG_1b44 / Deep Retry LLR lookup Table 62
    DeepRetryLlrLookupTable63_t deepRetryLlrLookupTable63;                  // 0x1B48 : ECU_REG_1b48 / Deep Retry LLR lookup Table 63
    DeepRetryLlrLookupTable64_t deepRetryLlrLookupTable64;                  // 0x1B4C : ECU_REG_1b4c / Deep Retry LLR lookup Table 64
    DeepRetryLlrLookupTable65_t deepRetryLlrLookupTable65;                  // 0x1B50 : ECU_REG_1b50 / Deep Retry LLR lookup Table 65
    DeepRetryLlrLookupTable66_t deepRetryLlrLookupTable66;                  // 0x1B54 : ECU_REG_1b54 / Deep Retry LLR lookup Table 66
    DeepRetryLlrLookupTable67_t deepRetryLlrLookupTable67;                  // 0x1B58 : ECU_REG_1b58 / Deep Retry LLR lookup Table 67
    DeepRetryLlrLookupTable68_t deepRetryLlrLookupTable68;                  // 0x1B5C : ECU_REG_1b5c / Deep Retry LLR lookup Table 68
    DeepRetryLlrLookupTable69_t deepRetryLlrLookupTable69;                  // 0x1B60 : ECU_REG_1b60 / Deep Retry LLR lookup Table 69
    DeepRetryLlrLookupTable70_t deepRetryLlrLookupTable70;                  // 0x1B64 : ECU_REG_1b64 / Deep Retry LLR lookup Table 70
    DeepRetryLlrLookupTable71_t deepRetryLlrLookupTable71;                  // 0x1B68 : ECU_REG_1b68 / Deep Retry LLR lookup Table 71
    DeepRetryLlrLookupTable72_t deepRetryLlrLookupTable72;                  // 0x1B6C : ECU_REG_1b6c / Deep Retry LLR lookup Table 72
    DeepRetryLlrLookupTable73_t deepRetryLlrLookupTable73;                  // 0x1B70 : ECU_REG_1b70 / Deep Retry LLR lookup Table 73
    DeepRetryLlrLookupTable74_t deepRetryLlrLookupTable74;                  // 0x1B74 : ECU_REG_1b74 / Deep Retry LLR lookup Table 74
    DeepRetryLlrLookupTable75_t deepRetryLlrLookupTable75;                  // 0x1B78 : ECU_REG_1b78 / Deep Retry LLR lookup Table 75
    DeepRetryLlrLookupTable76_t deepRetryLlrLookupTable76;                  // 0x1B7C : ECU_REG_1b7c / Deep Retry LLR lookup Table 76
    DeepRetryLlrLookupTable77_t deepRetryLlrLookupTable77;                  // 0x1B80 : ECU_REG_1b80 / Deep Retry LLR lookup Table 77
    DeepRetryLlrLookupTable78_t deepRetryLlrLookupTable78;                  // 0x1B84 : ECU_REG_1b84 / Deep Retry LLR lookup Table 78
    DeepRetryLlrLookupTable79_t deepRetryLlrLookupTable79;                  // 0x1B88 : ECU_REG_1b88 / Deep Retry LLR lookup Table 79
    DeepRetryLlrLookupTable80_t deepRetryLlrLookupTable80;                  // 0x1B8C : ECU_REG_1b8c / Deep Retry LLR lookup Table 80
    DeepRetryLlrLookupTable81_t deepRetryLlrLookupTable81;                  // 0x1B90 : ECU_REG_1b90 / Deep Retry LLR lookup Table 81
    DeepRetryLlrLookupTable82_t deepRetryLlrLookupTable82;                  // 0x1B94 : ECU_REG_1b94 / Deep Retry LLR lookup Table 82
    DeepRetryLlrLookupTable83_t deepRetryLlrLookupTable83;                  // 0x1B98 : ECU_REG_1b98 / Deep Retry LLR lookup Table 83
    DeepRetryLlrLookupTable84_t deepRetryLlrLookupTable84;                  // 0x1B9C : ECU_REG_1b9c / Deep Retry LLR lookup Table 84
    DeepRetryLlrLookupTable85_t deepRetryLlrLookupTable85;                  // 0x1BA0 : ECU_REG_1ba0 / Deep Retry LLR lookup Table 85
    DeepRetryLlrLookupTable86_t deepRetryLlrLookupTable86;                  // 0x1BA4 : ECU_REG_1ba4 / Deep Retry LLR lookup Table 86
    DeepRetryLlrLookupTable87_t deepRetryLlrLookupTable87;                  // 0x1BA8 : ECU_REG_1ba8 / Deep Retry LLR lookup Table 87
    DeepRetryLlrLookupTable88_t deepRetryLlrLookupTable88;                  // 0x1BAC : ECU_REG_1bac / Deep Retry LLR lookup Table 88
    DeepRetryLlrLookupTable89_t deepRetryLlrLookupTable89;                  // 0x1BB0 : ECU_REG_1bb0 / Deep Retry LLR lookup Table 89
    DeepRetryLlrLookupTable90_t deepRetryLlrLookupTable90;                  // 0x1BB4 : ECU_REG_1bb4 / Deep Retry LLR lookup Table 90
    DeepRetryLlrLookupTable91_t deepRetryLlrLookupTable91;                  // 0x1BB8 : ECU_REG_1bb8 / Deep Retry LLR lookup Table 91
    DeepRetryLlrLookupTable92_t deepRetryLlrLookupTable92;                  // 0x1BBC : ECU_REG_1bbc / Deep Retry LLR lookup Table 92
    DeepRetryLlrLookupTable93_t deepRetryLlrLookupTable93;                  // 0x1BC0 : ECU_REG_1bc0 / Deep Retry LLR lookup Table 93
    DeepRetryLlrLookupTable94_t deepRetryLlrLookupTable94;                  // 0x1BC4 : ECU_REG_1bc4 / Deep Retry LLR lookup Table 94
    DeepRetryLlrLookupTable95_t deepRetryLlrLookupTable95;                  // 0x1BC8 : ECU_REG_1bc8 / Deep Retry LLR lookup Table 95
    DeepRetryLlrLookupTable96_t deepRetryLlrLookupTable96;                  // 0x1BCC : ECU_REG_1bcc / Deep Retry LLR lookup Table 96
    DeepRetryLlrLookupTable97_t deepRetryLlrLookupTable97;                  // 0x1BD0 : ECU_REG_1bd0 / Deep Retry LLR lookup Table 97
    DeepRetryLlrLookupTable98_t deepRetryLlrLookupTable98;                  // 0x1BD4 : ECU_REG_1bd4 / Deep Retry LLR lookup Table 98
    DeepRetryLlrLookupTable99_t deepRetryLlrLookupTable99;                  // 0x1BD8 : ECU_REG_1bd8 / Deep Retry LLR lookup Table 99
    DeepRetryLlrLookupTable100_t deepRetryLlrLookupTable100;                // 0x1BDC : ECU_REG_1bdc / Deep Retry LLR lookup Table 100
    DeepRetryLlrLookupTable101_t deepRetryLlrLookupTable101;                // 0x1BE0 : ECU_REG_1be0 / Deep Retry LLR lookup Table 101
    DeepRetryLlrLookupTable102_t deepRetryLlrLookupTable102;                // 0x1BE4 : ECU_REG_1be4 / Deep Retry LLR lookup Table 102
    DeepRetryLlrLookupTable103_t deepRetryLlrLookupTable103;                // 0x1BE8 : ECU_REG_1be8 / Deep Retry LLR lookup Table 103
    DeepRetryLlrLookupTable104_t deepRetryLlrLookupTable104;                // 0x1BEC : ECU_REG_1bec / Deep Retry LLR lookup Table 104
    DeepRetryLlrLookupTable105_t deepRetryLlrLookupTable105;                // 0x1BF0 : ECU_REG_1bf0 / Deep Retry LLR lookup Table 105
    DeepRetryLlrLookupTable106_t deepRetryLlrLookupTable106;                // 0x1BF4 : ECU_REG_1bf4 / Deep Retry LLR lookup Table 106
    DeepRetryLlrLookupTable107_t deepRetryLlrLookupTable107;                // 0x1BF8 : ECU_REG_1bf8 / Deep Retry LLR lookup Table 107
    DeepRetryLlrLookupTable108_t deepRetryLlrLookupTable108;                // 0x1BFC : ECU_REG_1bfc / Deep Retry LLR lookup Table 108
    DeepRetryLlrLookupTable109_t deepRetryLlrLookupTable109;                // 0x1C00 : ECU_REG_1c00 / Deep Retry LLR lookup Table 109
    DeepRetryLlrLookupTable110_t deepRetryLlrLookupTable110;                // 0x1C04 : ECU_REG_1c04 / Deep Retry LLR lookup Table 110
    DeepRetryLlrLookupTable111_t deepRetryLlrLookupTable111;                // 0x1C08 : ECU_REG_1c08 / Deep Retry LLR lookup Table 111
    DeepRetryLlrLookupTable112_t deepRetryLlrLookupTable112;                // 0x1C0C : ECU_REG_1c0c / Deep Retry LLR lookup Table 112
    DeepRetryLlrLookupTable113_t deepRetryLlrLookupTable113;                // 0x1C10 : ECU_REG_1c10 / Deep Retry LLR lookup Table 113
    DeepRetryLlrLookupTable114_t deepRetryLlrLookupTable114;                // 0x1C14 : ECU_REG_1c14 / Deep Retry LLR lookup Table 114
    DeepRetryLlrLookupTable115_t deepRetryLlrLookupTable115;                // 0x1C18 : ECU_REG_1c18 / Deep Retry LLR lookup Table 115
    DeepRetryLlrLookupTable116_t deepRetryLlrLookupTable116;                // 0x1C1C : ECU_REG_1c1c / Deep Retry LLR lookup Table 116
    DeepRetryLlrLookupTable117_t deepRetryLlrLookupTable117;                // 0x1C20 : ECU_REG_1c20 / Deep Retry LLR lookup Table 117
    DeepRetryLlrLookupTable118_t deepRetryLlrLookupTable118;                // 0x1C24 : ECU_REG_1c24 / Deep Retry LLR lookup Table 118
    DeepRetryLlrLookupTable119_t deepRetryLlrLookupTable119;                // 0x1C28 : ECU_REG_1c28 / Deep Retry LLR lookup Table 119
    DeepRetryLlrLookupTable120_t deepRetryLlrLookupTable120;                // 0x1C2C : ECU_REG_1c2c / Deep Retry LLR lookup Table 120
    DeepRetryLlrLookupTable121_t deepRetryLlrLookupTable121;                // 0x1C30 : ECU_REG_1c30 / Deep Retry LLR lookup Table 121
    DeepRetryLlrLookupTable122_t deepRetryLlrLookupTable122;                // 0x1C34 : ECU_REG_1c34 / Deep Retry LLR lookup Table 122
    DeepRetryLlrLookupTable123_t deepRetryLlrLookupTable123;                // 0x1C38 : ECU_REG_1c38 / Deep Retry LLR lookup Table 123
    DeepRetryLlrLookupTable124_t deepRetryLlrLookupTable124;                // 0x1C3C : ECU_REG_1c3c / Deep Retry LLR lookup Table 124
    DeepRetryLlrLookupTable125_t deepRetryLlrLookupTable125;                // 0x1C40 : ECU_REG_1c40 / Deep Retry LLR lookup Table 125
    DeepRetryLlrLookupTable126_t deepRetryLlrLookupTable126;                // 0x1C44 : ECU_REG_1c44 / Deep Retry LLR lookup Table 126
    DeepRetryLlrLookupTable127_t deepRetryLlrLookupTable127;                // 0x1C48 : ECU_REG_1c48 / Deep Retry LLR lookup Table 127
    DeepRetryLlrLookupTable128_t deepRetryLlrLookupTable128;                // 0x1C4C : ECU_REG_1c4c / Deep Retry LLR lookup Table 128
    DeepRetryLlrLookupTable129_t deepRetryLlrLookupTable129;                // 0x1C50 : ECU_REG_1c50 / Deep Retry LLR lookup Table 129
    DeepRetryLlrLookupTable130_t deepRetryLlrLookupTable130;                // 0x1C54 : ECU_REG_1c54 / Deep Retry LLR lookup Table 130
    DeepRetryLlrLookupTable131_t deepRetryLlrLookupTable131;                // 0x1C58 : ECU_REG_1c58 / Deep Retry LLR lookup Table 131
    DeepRetryLlrLookupTable132_t deepRetryLlrLookupTable132;                // 0x1C5C : ECU_REG_1c5c / Deep Retry LLR lookup Table 132
    DeepRetryLlrLookupTable133_t deepRetryLlrLookupTable133;                // 0x1C60 : ECU_REG_1c60 / Deep Retry LLR lookup Table 133
    DeepRetryLlrLookupTable134_t deepRetryLlrLookupTable134;                // 0x1C64 : ECU_REG_1c64 / Deep Retry LLR lookup Table 134
    DeepRetryLlrLookupTable135_t deepRetryLlrLookupTable135;                // 0x1C68 : ECU_REG_1c68 / Deep Retry LLR lookup Table 135
    DeepRetryLlrLookupTable136_t deepRetryLlrLookupTable136;                // 0x1C6C : ECU_REG_1c6c / Deep Retry LLR lookup Table 136
    DeepRetryLlrLookupTable137_t deepRetryLlrLookupTable137;                // 0x1C70 : ECU_REG_1c70 / Deep Retry LLR lookup Table 137
    DeepRetryLlrLookupTable138_t deepRetryLlrLookupTable138;                // 0x1C74 : ECU_REG_1c74 / Deep Retry LLR lookup Table 138
    DeepRetryLlrLookupTable139_t deepRetryLlrLookupTable139;                // 0x1C78 : ECU_REG_1c78 / Deep Retry LLR lookup Table 139
    DeepRetryLlrLookupTable140_t deepRetryLlrLookupTable140;                // 0x1C7C : ECU_REG_1c7c / Deep Retry LLR lookup Table 140
    DeepRetryLlrLookupTable141_t deepRetryLlrLookupTable141;                // 0x1C80 : ECU_REG_1c80 / Deep Retry LLR lookup Table 141
    DeepRetryLlrLookupTable142_t deepRetryLlrLookupTable142;                // 0x1C84 : ECU_REG_1c84 / Deep Retry LLR lookup Table 142
    DeepRetryLlrLookupTable143_t deepRetryLlrLookupTable143;                // 0x1C88 : ECU_REG_1c88 / Deep Retry LLR lookup Table 143
    DeepRetryLlrLookupTable144_t deepRetryLlrLookupTable144;                // 0x1C8C : ECU_REG_1c8c / Deep Retry LLR lookup Table 144
    DeepRetryLlrLookupTable145_t deepRetryLlrLookupTable145;                // 0x1C90 : ECU_REG_1c90 / Deep Retry LLR lookup Table 145
    DeepRetryLlrLookupTable146_t deepRetryLlrLookupTable146;                // 0x1C94 : ECU_REG_1c94 / Deep Retry LLR lookup Table 146
    DeepRetryLlrLookupTable147_t deepRetryLlrLookupTable147;                // 0x1C98 : ECU_REG_1c98 / Deep Retry LLR lookup Table 147
    DeepRetryLlrLookupTable148_t deepRetryLlrLookupTable148;                // 0x1C9C : ECU_REG_1c9c / Deep Retry LLR lookup Table 148
    DeepRetryLlrLookupTable149_t deepRetryLlrLookupTable149;                // 0x1CA0 : ECU_REG_1ca0 / Deep Retry LLR lookup Table 149
    DeepRetryLlrLookupTable150_t deepRetryLlrLookupTable150;                // 0x1CA4 : ECU_REG_1ca4 / Deep Retry LLR lookup Table 150
    DeepRetryLlrLookupTable151_t deepRetryLlrLookupTable151;                // 0x1CA8 : ECU_REG_1ca8 / Deep Retry LLR lookup Table 151
    DeepRetryLlrLookupTable152_t deepRetryLlrLookupTable152;                // 0x1CAC : ECU_REG_1cac / Deep Retry LLR lookup Table 152
    DeepRetryLlrLookupTable153_t deepRetryLlrLookupTable153;                // 0x1CB0 : ECU_REG_1cb0 / Deep Retry LLR lookup Table 153
    DeepRetryLlrLookupTable154_t deepRetryLlrLookupTable154;                // 0x1CB4 : ECU_REG_1cb4 / Deep Retry LLR lookup Table 154
    DeepRetryLlrLookupTable155_t deepRetryLlrLookupTable155;                // 0x1CB8 : ECU_REG_1cb8 / Deep Retry LLR lookup Table 155
    DeepRetryLlrLookupTable156_t deepRetryLlrLookupTable156;                // 0x1CBC : ECU_REG_1cbc / Deep Retry LLR lookup Table 156
    DeepRetryLlrLookupTable157_t deepRetryLlrLookupTable157;                // 0x1CC0 : ECU_REG_1cc0 / Deep Retry LLR lookup Table 157
    DeepRetryLlrLookupTable158_t deepRetryLlrLookupTable158;                // 0x1CC4 : ECU_REG_1cc4 / Deep Retry LLR lookup Table 158
    DeepRetryLlrLookupTable159_t deepRetryLlrLookupTable159;                // 0x1CC8 : ECU_REG_1cc8 / Deep Retry LLR lookup Table 159
    DeepRetryLlrLookupTable160_t deepRetryLlrLookupTable160;                // 0x1CCC : ECU_REG_1ccc / Deep Retry LLR lookup Table 160
    DeepRetryLlrLookupTable161_t deepRetryLlrLookupTable161;                // 0x1CD0 : ECU_REG_1cd0 / Deep Retry LLR lookup Table 161
    DeepRetryLlrLookupTable162_t deepRetryLlrLookupTable162;                // 0x1CD4 : ECU_REG_1cd4 / Deep Retry LLR lookup Table 162
    DeepRetryLlrLookupTable163_t deepRetryLlrLookupTable163;                // 0x1CD8 : ECU_REG_1cd8 / Deep Retry LLR lookup Table 163
    DeepRetryLlrLookupTable164_t deepRetryLlrLookupTable164;                // 0x1CDC : ECU_REG_1cdc / Deep Retry LLR lookup Table 164
    DeepRetryLlrLookupTable165_t deepRetryLlrLookupTable165;                // 0x1CE0 : ECU_REG_1ce0 / Deep Retry LLR lookup Table 165
    DeepRetryLlrLookupTable166_t deepRetryLlrLookupTable166;                // 0x1CE4 : ECU_REG_1ce4 / Deep Retry LLR lookup Table 166
    DeepRetryLlrLookupTable167_t deepRetryLlrLookupTable167;                // 0x1CE8 : ECU_REG_1ce8 / Deep Retry LLR lookup Table 167
    DeepRetryLlrLookupTable168_t deepRetryLlrLookupTable168;                // 0x1CEC : ECU_REG_1cec / Deep Retry LLR lookup Table 168
    DeepRetryLlrLookupTable169_t deepRetryLlrLookupTable169;                // 0x1CF0 : ECU_REG_1cf0 / Deep Retry LLR lookup Table 169
    DeepRetryLlrLookupTable170_t deepRetryLlrLookupTable170;                // 0x1CF4 : ECU_REG_1cf4 / Deep Retry LLR lookup Table 170
    DeepRetryLlrLookupTable171_t deepRetryLlrLookupTable171;                // 0x1CF8 : ECU_REG_1cf8 / Deep Retry LLR lookup Table 171
    DeepRetryLlrLookupTable172_t deepRetryLlrLookupTable172;                // 0x1CFC : ECU_REG_1cfc / Deep Retry LLR lookup Table 172
    DeepRetryLlrLookupTable173_t deepRetryLlrLookupTable173;                // 0x1D00 : ECU_REG_1d00 / Deep Retry LLR lookup Table 173
    DeepRetryLlrLookupTable174_t deepRetryLlrLookupTable174;                // 0x1D04 : ECU_REG_1d04 / Deep Retry LLR lookup Table 174
    DeepRetryLlrLookupTable175_t deepRetryLlrLookupTable175;                // 0x1D08 : ECU_REG_1d08 / Deep Retry LLR lookup Table 175
    DeepRetryLlrLookupTable176_t deepRetryLlrLookupTable176;                // 0x1D0C : ECU_REG_1d0c / Deep Retry LLR lookup Table 176
    DeepRetryLlrLookupTable177_t deepRetryLlrLookupTable177;                // 0x1D10 : ECU_REG_1d10 / Deep Retry LLR lookup Table 177
    DeepRetryLlrLookupTable178_t deepRetryLlrLookupTable178;                // 0x1D14 : ECU_REG_1d14 / Deep Retry LLR lookup Table 178
    DeepRetryLlrLookupTable179_t deepRetryLlrLookupTable179;                // 0x1D18 : ECU_REG_1d18 / Deep Retry LLR lookup Table 179
    DeepRetryLlrLookupTable180_t deepRetryLlrLookupTable180;                // 0x1D1C : ECU_REG_1d1c / Deep Retry LLR lookup Table 180
    DeepRetryLlrLookupTable181_t deepRetryLlrLookupTable181;                // 0x1D20 : ECU_REG_1d20 / Deep Retry LLR lookup Table 181
    DeepRetryLlrLookupTable182_t deepRetryLlrLookupTable182;                // 0x1D24 : ECU_REG_1d24 / Deep Retry LLR lookup Table 182
    DeepRetryLlrLookupTable183_t deepRetryLlrLookupTable183;                // 0x1D28 : ECU_REG_1d28 / Deep Retry LLR lookup Table 183
    DeepRetryLlrLookupTable184_t deepRetryLlrLookupTable184;                // 0x1D2C : ECU_REG_1d2c / Deep Retry LLR lookup Table 184
    DeepRetryLlrLookupTable185_t deepRetryLlrLookupTable185;                // 0x1D30 : ECU_REG_1d30 / Deep Retry LLR lookup Table 185
    DeepRetryLlrLookupTable186_t deepRetryLlrLookupTable186;                // 0x1D34 : ECU_REG_1d34 / Deep Retry LLR lookup Table 186
    DeepRetryLlrLookupTable187_t deepRetryLlrLookupTable187;                // 0x1D38 : ECU_REG_1d38 / Deep Retry LLR lookup Table 187
    DeepRetryLlrLookupTable188_t deepRetryLlrLookupTable188;                // 0x1D3C : ECU_REG_1d3c / Deep Retry LLR lookup Table 188
    DeepRetryLlrLookupTable189_t deepRetryLlrLookupTable189;                // 0x1D40 : ECU_REG_1d40 / Deep Retry LLR lookup Table 189
    DeepRetryLlrLookupTable190_t deepRetryLlrLookupTable190;                // 0x1D44 : ECU_REG_1d44 / Deep Retry LLR lookup Table 190
    DeepRetryLlrLookupTable191_t deepRetryLlrLookupTable191;                // 0x1D48 : ECU_REG_1d48 / Deep Retry LLR lookup Table 191
    DeepRetryLlrLookupTable192_t deepRetryLlrLookupTable192;                // 0x1D4C : ECU_REG_1d4c / Deep Retry LLR lookup Table 192
    DeepRetryLlrLookupTable193_t deepRetryLlrLookupTable193;                // 0x1D50 : ECU_REG_1d50 / Deep Retry LLR lookup Table 193
    DeepRetryLlrLookupTable194_t deepRetryLlrLookupTable194;                // 0x1D54 : ECU_REG_1d54 / Deep Retry LLR lookup Table 194
    DeepRetryLlrLookupTable195_t deepRetryLlrLookupTable195;                // 0x1D58 : ECU_REG_1d58 / Deep Retry LLR lookup Table 195
    DeepRetryLlrLookupTable196_t deepRetryLlrLookupTable196;                // 0x1D5C : ECU_REG_1d5c / Deep Retry LLR lookup Table 196
    DeepRetryLlrLookupTable197_t deepRetryLlrLookupTable197;                // 0x1D60 : ECU_REG_1d60 / Deep Retry LLR lookup Table 197
    DeepRetryLlrLookupTable198_t deepRetryLlrLookupTable198;                // 0x1D64 : ECU_REG_1d64 / Deep Retry LLR lookup Table 198
    DeepRetryLlrLookupTable199_t deepRetryLlrLookupTable199;                // 0x1D68 : ECU_REG_1d68 / Deep Retry LLR lookup Table 199
    DeepRetryLlrLookupTable200_t deepRetryLlrLookupTable200;                // 0x1D6C : ECU_REG_1d6c / Deep Retry LLR lookup Table 200
    DeepRetryLlrLookupTable201_t deepRetryLlrLookupTable201;                // 0x1D70 : ECU_REG_1d70 / Deep Retry LLR lookup Table 201
    DeepRetryLlrLookupTable202_t deepRetryLlrLookupTable202;                // 0x1D74 : ECU_REG_1d74 / Deep Retry LLR lookup Table 202
    DeepRetryLlrLookupTable203_t deepRetryLlrLookupTable203;                // 0x1D78 : ECU_REG_1d78 / Deep Retry LLR lookup Table 203
    DeepRetryLlrLookupTable204_t deepRetryLlrLookupTable204;                // 0x1D7C : ECU_REG_1d7c / Deep Retry LLR lookup Table 204
    DeepRetryLlrLookupTable205_t deepRetryLlrLookupTable205;                // 0x1D80 : ECU_REG_1d80 / Deep Retry LLR lookup Table 205
    DeepRetryLlrLookupTable206_t deepRetryLlrLookupTable206;                // 0x1D84 : ECU_REG_1d84 / Deep Retry LLR lookup Table 206
    DeepRetryLlrLookupTable207_t deepRetryLlrLookupTable207;                // 0x1D88 : ECU_REG_1d88 / Deep Retry LLR lookup Table 207
    DeepRetryLlrLookupTable208_t deepRetryLlrLookupTable208;                // 0x1D8C : ECU_REG_1d8c / Deep Retry LLR lookup Table 208
    DeepRetryLlrLookupTable209_t deepRetryLlrLookupTable209;                // 0x1D90 : ECU_REG_1d90 / Deep Retry LLR lookup Table 209
    DeepRetryLlrLookupTable210_t deepRetryLlrLookupTable210;                // 0x1D94 : ECU_REG_1d94 / Deep Retry LLR lookup Table 210
    DeepRetryLlrLookupTable211_t deepRetryLlrLookupTable211;                // 0x1D98 : ECU_REG_1d98 / Deep Retry LLR lookup Table 211
    DeepRetryLlrLookupTable212_t deepRetryLlrLookupTable212;                // 0x1D9C : ECU_REG_1d9c / Deep Retry LLR lookup Table 212
    DeepRetryLlrLookupTable213_t deepRetryLlrLookupTable213;                // 0x1DA0 : ECU_REG_1da0 / Deep Retry LLR lookup Table 213
    DeepRetryLlrLookupTable214_t deepRetryLlrLookupTable214;                // 0x1DA4 : ECU_REG_1da4 / Deep Retry LLR lookup Table 214
    DeepRetryLlrLookupTable215_t deepRetryLlrLookupTable215;                // 0x1DA8 : ECU_REG_1da8 / Deep Retry LLR lookup Table 215
    DeepRetryLlrLookupTable216_t deepRetryLlrLookupTable216;                // 0x1DAC : ECU_REG_1dac / Deep Retry LLR lookup Table 216
    DeepRetryLlrLookupTable217_t deepRetryLlrLookupTable217;                // 0x1DB0 : ECU_REG_1db0 / Deep Retry LLR lookup Table 217
    DeepRetryLlrLookupTable218_t deepRetryLlrLookupTable218;                // 0x1DB4 : ECU_REG_1db4 / Deep Retry LLR lookup Table 218
    DeepRetryLlrLookupTable219_t deepRetryLlrLookupTable219;                // 0x1DB8 : ECU_REG_1db8 / Deep Retry LLR lookup Table 219
    DeepRetryLlrLookupTable220_t deepRetryLlrLookupTable220;                // 0x1DBC : ECU_REG_1dbc / Deep Retry LLR lookup Table 220
    DeepRetryLlrLookupTable221_t deepRetryLlrLookupTable221;                // 0x1DC0 : ECU_REG_1dc0 / Deep Retry LLR lookup Table 221
    DeepRetryLlrLookupTable222_t deepRetryLlrLookupTable222;                // 0x1DC4 : ECU_REG_1dc4 / Deep Retry LLR lookup Table 222
    DeepRetryLlrLookupTable223_t deepRetryLlrLookupTable223;                // 0x1DC8 : ECU_REG_1dc8 / Deep Retry LLR lookup Table 223
    DeepRetryLlrLookupTable224_t deepRetryLlrLookupTable224;                // 0x1DCC : ECU_REG_1dcc / Deep Retry LLR lookup Table 224
    DeepRetryLlrLookupTable225_t deepRetryLlrLookupTable225;                // 0x1DD0 : ECU_REG_1dd0 / Deep Retry LLR lookup Table 225
    DeepRetryLlrLookupTable226_t deepRetryLlrLookupTable226;                // 0x1DD4 : ECU_REG_1dd4 / Deep Retry LLR lookup Table 226
    DeepRetryLlrLookupTable227_t deepRetryLlrLookupTable227;                // 0x1DD8 : ECU_REG_1dd8 / Deep Retry LLR lookup Table 227
    DeepRetryLlrLookupTable228_t deepRetryLlrLookupTable228;                // 0x1DDC : ECU_REG_1ddc / Deep Retry LLR lookup Table 228
    DeepRetryLlrLookupTable229_t deepRetryLlrLookupTable229;                // 0x1DE0 : ECU_REG_1de0 / Deep Retry LLR lookup Table 229
    DeepRetryLlrLookupTable230_t deepRetryLlrLookupTable230;                // 0x1DE4 : ECU_REG_1de4 / Deep Retry LLR lookup Table 230
    DeepRetryLlrLookupTable231_t deepRetryLlrLookupTable231;                // 0x1DE8 : ECU_REG_1de8 / Deep Retry LLR lookup Table 231
    DeepRetryLlrLookupTable232_t deepRetryLlrLookupTable232;                // 0x1DEC : ECU_REG_1dec / Deep Retry LLR lookup Table 232
    DeepRetryLlrLookupTable233_t deepRetryLlrLookupTable233;                // 0x1DF0 : ECU_REG_1df0 / Deep Retry LLR lookup Table 233
    DeepRetryLlrLookupTable234_t deepRetryLlrLookupTable234;                // 0x1DF4 : ECU_REG_1df4 / Deep Retry LLR lookup Table 234
    DeepRetryLlrLookupTable235_t deepRetryLlrLookupTable235;                // 0x1DF8 : ECU_REG_1df8 / Deep Retry LLR lookup Table 235
    DeepRetryLlrLookupTable236_t deepRetryLlrLookupTable236;                // 0x1DFC : ECU_REG_1dfc / Deep Retry LLR lookup Table 236
    DeepRetryLlrLookupTable237_t deepRetryLlrLookupTable237;                // 0x1E00 : ECU_REG_1e00 / Deep Retry LLR lookup Table 237
    DeepRetryLlrLookupTable238_t deepRetryLlrLookupTable238;                // 0x1E04 : ECU_REG_1e04 / Deep Retry LLR lookup Table 238
    DeepRetryLlrLookupTable239_t deepRetryLlrLookupTable239;                // 0x1E08 : ECU_REG_1e08 / Deep Retry LLR lookup Table 239
    DeepRetryLlrLookupTable240_t deepRetryLlrLookupTable240;                // 0x1E0C : ECU_REG_1e0c / Deep Retry LLR lookup Table 240
    DeepRetryLlrLookupTable241_t deepRetryLlrLookupTable241;                // 0x1E10 : ECU_REG_1e10 / Deep Retry LLR lookup Table 241
    DeepRetryLlrLookupTable242_t deepRetryLlrLookupTable242;                // 0x1E14 : ECU_REG_1e14 / Deep Retry LLR lookup Table 242
    DeepRetryLlrLookupTable243_t deepRetryLlrLookupTable243;                // 0x1E18 : ECU_REG_1e18 / Deep Retry LLR lookup Table 243
    DeepRetryLlrLookupTable244_t deepRetryLlrLookupTable244;                // 0x1E1C : ECU_REG_1e1c / Deep Retry LLR lookup Table 244
    DeepRetryLlrLookupTable245_t deepRetryLlrLookupTable245;                // 0x1E20 : ECU_REG_1e20 / Deep Retry LLR lookup Table 245
    DeepRetryLlrLookupTable246_t deepRetryLlrLookupTable246;                // 0x1E24 : ECU_REG_1e24 / Deep Retry LLR lookup Table 246
    DeepRetryLlrLookupTable247_t deepRetryLlrLookupTable247;                // 0x1E28 : ECU_REG_1e28 / Deep Retry LLR lookup Table 247
    DeepRetryLlrLookupTable248_t deepRetryLlrLookupTable248;                // 0x1E2C : ECU_REG_1e2c / Deep Retry LLR lookup Table 248
    DeepRetryLlrLookupTable249_t deepRetryLlrLookupTable249;                // 0x1E30 : ECU_REG_1e30 / Deep Retry LLR lookup Table 249
    DeepRetryLlrLookupTable250_t deepRetryLlrLookupTable250;                // 0x1E34 : ECU_REG_1e34 / Deep Retry LLR lookup Table 250
    DeepRetryLlrLookupTable251_t deepRetryLlrLookupTable251;                // 0x1E38 : ECU_REG_1e38 / Deep Retry LLR lookup Table 251
    DeepRetryLlrLookupTable252_t deepRetryLlrLookupTable252;                // 0x1E3C : ECU_REG_1e3c / Deep Retry LLR lookup Table 252
    DeepRetryLlrLookupTable253_t deepRetryLlrLookupTable253;                // 0x1E40 : ECU_REG_1e40 / Deep Retry LLR lookup Table 253
    DeepRetryLlrLookupTable254_t deepRetryLlrLookupTable254;                // 0x1E44 : ECU_REG_1e44 / Deep Retry LLR lookup Table 254
    DeepRetryLlrLookupTable255_t deepRetryLlrLookupTable255;                // 0x1E48 : ECU_REG_1e48 / Deep Retry LLR lookup Table 255
    DeepRetryLlrLookupTable256_t deepRetryLlrLookupTable256;                // 0x1E4C : ECU_REG_1e4c / Deep Retry LLR lookup Table 256
    DeepRetryLlrLookupTable257_t deepRetryLlrLookupTable257;                // 0x1E50 : ECU_REG_1e50 / Deep Retry LLR lookup Table 257
    DeepRetryLlrLookupTable258_t deepRetryLlrLookupTable258;                // 0x1E54 : ECU_REG_1e54 / Deep Retry LLR lookup Table 258
    DeepRetryLlrLookupTable259_t deepRetryLlrLookupTable259;                // 0x1E58 : ECU_REG_1e58 / Deep Retry LLR lookup Table 259
    DeepRetryLlrLookupTable260_t deepRetryLlrLookupTable260;                // 0x1E5C : ECU_REG_1e5c / Deep Retry LLR lookup Table 260
    DeepRetryLlrLookupTable261_t deepRetryLlrLookupTable261;                // 0x1E60 : ECU_REG_1e60 / Deep Retry LLR lookup Table 261
    DeepRetryLlrLookupTable262_t deepRetryLlrLookupTable262;                // 0x1E64 : ECU_REG_1e64 / Deep Retry LLR lookup Table 262
    DeepRetryLlrLookupTable263_t deepRetryLlrLookupTable263;                // 0x1E68 : ECU_REG_1e68 / Deep Retry LLR lookup Table 263
    DeepRetryLlrLookupTable264_t deepRetryLlrLookupTable264;                // 0x1E6C : ECU_REG_1e6c / Deep Retry LLR lookup Table 264
    DeepRetryLlrLookupTable265_t deepRetryLlrLookupTable265;                // 0x1E70 : ECU_REG_1e70 / Deep Retry LLR lookup Table 265
    DeepRetryLlrLookupTable266_t deepRetryLlrLookupTable266;                // 0x1E74 : ECU_REG_1e74 / Deep Retry LLR lookup Table 266
    DeepRetryLlrLookupTable267_t deepRetryLlrLookupTable267;                // 0x1E78 : ECU_REG_1e78 / Deep Retry LLR lookup Table 267
    DeepRetryLlrLookupTable268_t deepRetryLlrLookupTable268;                // 0x1E7C : ECU_REG_1e7c / Deep Retry LLR lookup Table 268
    DeepRetryLlrLookupTable269_t deepRetryLlrLookupTable269;                // 0x1E80 : ECU_REG_1e80 / Deep Retry LLR lookup Table 269
    DeepRetryLlrLookupTable270_t deepRetryLlrLookupTable270;                // 0x1E84 : ECU_REG_1e84 / Deep Retry LLR lookup Table 270
    DeepRetryLlrLookupTable271_t deepRetryLlrLookupTable271;                // 0x1E88 : ECU_REG_1e88 / Deep Retry LLR lookup Table 271
    DeepRetryLlrLookupTable272_t deepRetryLlrLookupTable272;                // 0x1E8C : ECU_REG_1e8c / Deep Retry LLR lookup Table 272
    DeepRetryLlrLookupTable273_t deepRetryLlrLookupTable273;                // 0x1E90 : ECU_REG_1e90 / Deep Retry LLR lookup Table 273
    DeepRetryLlrLookupTable274_t deepRetryLlrLookupTable274;                // 0x1E94 : ECU_REG_1e94 / Deep Retry LLR lookup Table 274
    DeepRetryLlrLookupTable275_t deepRetryLlrLookupTable275;                // 0x1E98 : ECU_REG_1e98 / Deep Retry LLR lookup Table 275
    DeepRetryLlrLookupTable276_t deepRetryLlrLookupTable276;                // 0x1E9C : ECU_REG_1e9c / Deep Retry LLR lookup Table 276
    DeepRetryLlrLookupTable277_t deepRetryLlrLookupTable277;                // 0x1EA0 : ECU_REG_1ea0 / Deep Retry LLR lookup Table 277
    DeepRetryLlrLookupTable278_t deepRetryLlrLookupTable278;                // 0x1EA4 : ECU_REG_1ea4 / Deep Retry LLR lookup Table 278
    DeepRetryLlrLookupTable279_t deepRetryLlrLookupTable279;                // 0x1EA8 : ECU_REG_1ea8 / Deep Retry LLR lookup Table 279
    DeepRetryLlrLookupTable280_t deepRetryLlrLookupTable280;                // 0x1EAC : ECU_REG_1eac / Deep Retry LLR lookup Table 280
    DeepRetryLlrLookupTable281_t deepRetryLlrLookupTable281;                // 0x1EB0 : ECU_REG_1eb0 / Deep Retry LLR lookup Table 281
    DeepRetryLlrLookupTable282_t deepRetryLlrLookupTable282;                // 0x1EB4 : ECU_REG_1eb4 / Deep Retry LLR lookup Table 282
    DeepRetryLlrLookupTable283_t deepRetryLlrLookupTable283;                // 0x1EB8 : ECU_REG_1eb8 / Deep Retry LLR lookup Table 283
    DeepRetryLlrLookupTable284_t deepRetryLlrLookupTable284;                // 0x1EBC : ECU_REG_1ebc / Deep Retry LLR lookup Table 284
    DeepRetryLlrLookupTable285_t deepRetryLlrLookupTable285;                // 0x1EC0 : ECU_REG_1ec0 / Deep Retry LLR lookup Table 285
    DeepRetryLlrLookupTable286_t deepRetryLlrLookupTable286;                // 0x1EC4 : ECU_REG_1ec4 / Deep Retry LLR lookup Table 286
    DeepRetryLlrLookupTable287_t deepRetryLlrLookupTable287;                // 0x1EC8 : ECU_REG_1ec8 / Deep Retry LLR lookup Table 287
    DeepRetryLlrLookupTable288_t deepRetryLlrLookupTable288;                // 0x1ECC : ECU_REG_1ecc / Deep Retry LLR lookup Table 288
    DeepRetryLlrLookupTable289_t deepRetryLlrLookupTable289;                // 0x1ED0 : ECU_REG_1ed0 / Deep Retry LLR lookup Table 289
    DeepRetryLlrLookupTable290_t deepRetryLlrLookupTable290;                // 0x1ED4 : ECU_REG_1ed4 / Deep Retry LLR lookup Table 290
    DeepRetryLlrLookupTable291_t deepRetryLlrLookupTable291;                // 0x1ED8 : ECU_REG_1ed8 / Deep Retry LLR lookup Table 291
    DeepRetryLlrLookupTable292_t deepRetryLlrLookupTable292;                // 0x1EDC : ECU_REG_1edc / Deep Retry LLR lookup Table 292
    DeepRetryLlrLookupTable293_t deepRetryLlrLookupTable293;                // 0x1EE0 : ECU_REG_1ee0 / Deep Retry LLR lookup Table 293
    DeepRetryLlrLookupTable294_t deepRetryLlrLookupTable294;                // 0x1EE4 : ECU_REG_1ee4 / Deep Retry LLR lookup Table 294
    DeepRetryLlrLookupTable295_t deepRetryLlrLookupTable295;                // 0x1EE8 : ECU_REG_1ee8 / Deep Retry LLR lookup Table 295
    DeepRetryLlrLookupTable296_t deepRetryLlrLookupTable296;                // 0x1EEC : ECU_REG_1eec / Deep Retry LLR lookup Table 296
    DeepRetryLlrLookupTable297_t deepRetryLlrLookupTable297;                // 0x1EF0 : ECU_REG_1ef0 / Deep Retry LLR lookup Table 297
    DeepRetryLlrLookupTable298_t deepRetryLlrLookupTable298;                // 0x1EF4 : ECU_REG_1ef4 / Deep Retry LLR lookup Table 298
    DeepRetryLlrLookupTable299_t deepRetryLlrLookupTable299;                // 0x1EF8 : ECU_REG_1ef8 / Deep Retry LLR lookup Table 299
    DeepRetryLlrLookupTable300_t deepRetryLlrLookupTable300;                // 0x1EFC : ECU_REG_1efc / Deep Retry LLR lookup Table 300
    DeepRetryLlrLookupTable301_t deepRetryLlrLookupTable301;                // 0x1F00 : ECU_REG_1f00 / Deep Retry LLR lookup Table 301
    DeepRetryLlrLookupTable302_t deepRetryLlrLookupTable302;                // 0x1F04 : ECU_REG_1f04 / Deep Retry LLR lookup Table 302
    DeepRetryLlrLookupTable303_t deepRetryLlrLookupTable303;                // 0x1F08 : ECU_REG_1f08 / Deep Retry LLR lookup Table 303
    DeepRetryLlrLookupTable304_t deepRetryLlrLookupTable304;                // 0x1F0C : ECU_REG_1f0c / Deep Retry LLR lookup Table 304
    DeepRetryLlrLookupTable305_t deepRetryLlrLookupTable305;                // 0x1F10 : ECU_REG_1f10 / Deep Retry LLR lookup Table 305
    DeepRetryLlrLookupTable306_t deepRetryLlrLookupTable306;                // 0x1F14 : ECU_REG_1f14 / Deep Retry LLR lookup Table 306
    DeepRetryLlrLookupTable307_t deepRetryLlrLookupTable307;                // 0x1F18 : ECU_REG_1f18 / Deep Retry LLR lookup Table 307
    DeepRetryLlrLookupTable308_t deepRetryLlrLookupTable308;                // 0x1F1C : ECU_REG_1f1c / Deep Retry LLR lookup Table 308
    DeepRetryLlrLookupTable309_t deepRetryLlrLookupTable309;                // 0x1F20 : ECU_REG_1f20 / Deep Retry LLR lookup Table 309
    DeepRetryLlrLookupTable310_t deepRetryLlrLookupTable310;                // 0x1F24 : ECU_REG_1f24 / Deep Retry LLR lookup Table 310
    DeepRetryLlrLookupTable311_t deepRetryLlrLookupTable311;                // 0x1F28 : ECU_REG_1f28 / Deep Retry LLR lookup Table 311
    DeepRetryLlrLookupTable312_t deepRetryLlrLookupTable312;                // 0x1F2C : ECU_REG_1f2c / Deep Retry LLR lookup Table 312
    DeepRetryLlrLookupTable313_t deepRetryLlrLookupTable313;                // 0x1F30 : ECU_REG_1f30 / Deep Retry LLR lookup Table 313
    DeepRetryLlrLookupTable314_t deepRetryLlrLookupTable314;                // 0x1F34 : ECU_REG_1f34 / Deep Retry LLR lookup Table 314
    DeepRetryLlrLookupTable315_t deepRetryLlrLookupTable315;                // 0x1F38 : ECU_REG_1f38 / Deep Retry LLR lookup Table 315
    DeepRetryLlrLookupTable316_t deepRetryLlrLookupTable316;                // 0x1F3C : ECU_REG_1f3c / Deep Retry LLR lookup Table 316
    DeepRetryLlrLookupTable317_t deepRetryLlrLookupTable317;                // 0x1F40 : ECU_REG_1f40 / Deep Retry LLR lookup Table 317
    DeepRetryLlrLookupTable318_t deepRetryLlrLookupTable318;                // 0x1F44 : ECU_REG_1f44 / Deep Retry LLR lookup Table 318
    DeepRetryLlrLookupTable319_t deepRetryLlrLookupTable319;                // 0x1F48 : ECU_REG_1f48 / Deep Retry LLR lookup Table 319
    DeepRetryLlrLookupTable320_t deepRetryLlrLookupTable320;                // 0x1F4C : ECU_REG_1f4c / Deep Retry LLR lookup Table 320
    DeepRetryLlrLookupTable321_t deepRetryLlrLookupTable321;                // 0x1F50 : ECU_REG_1f50 / Deep Retry LLR lookup Table 321
    DeepRetryLlrLookupTable322_t deepRetryLlrLookupTable322;                // 0x1F54 : ECU_REG_1f54 / Deep Retry LLR lookup Table 322
    DeepRetryLlrLookupTable323_t deepRetryLlrLookupTable323;                // 0x1F58 : ECU_REG_1f58 / Deep Retry LLR lookup Table 323
    DeepRetryLlrLookupTable324_t deepRetryLlrLookupTable324;                // 0x1F5C : ECU_REG_1f5c / Deep Retry LLR lookup Table 324
    DeepRetryLlrLookupTable325_t deepRetryLlrLookupTable325;                // 0x1F60 : ECU_REG_1f60 / Deep Retry LLR lookup Table 325
    DeepRetryLlrLookupTable326_t deepRetryLlrLookupTable326;                // 0x1F64 : ECU_REG_1f64 / Deep Retry LLR lookup Table 326
    DeepRetryLlrLookupTable327_t deepRetryLlrLookupTable327;                // 0x1F68 : ECU_REG_1f68 / Deep Retry LLR lookup Table 327
    DeepRetryLlrLookupTable328_t deepRetryLlrLookupTable328;                // 0x1F6C : ECU_REG_1f6c / Deep Retry LLR lookup Table 328
    DeepRetryLlrLookupTable329_t deepRetryLlrLookupTable329;                // 0x1F70 : ECU_REG_1f70 / Deep Retry LLR lookup Table 329
    DeepRetryLlrLookupTable330_t deepRetryLlrLookupTable330;                // 0x1F74 : ECU_REG_1f74 / Deep Retry LLR lookup Table 330
    DeepRetryLlrLookupTable331_t deepRetryLlrLookupTable331;                // 0x1F78 : ECU_REG_1f78 / Deep Retry LLR lookup Table 331
    DeepRetryLlrLookupTable332_t deepRetryLlrLookupTable332;                // 0x1F7C : ECU_REG_1f7c / Deep Retry LLR lookup Table 332
    DeepRetryLlrLookupTable333_t deepRetryLlrLookupTable333;                // 0x1F80 : ECU_REG_1f80 / Deep Retry LLR lookup Table 333
    DeepRetryLlrLookupTable334_t deepRetryLlrLookupTable334;                // 0x1F84 : ECU_REG_1f84 / Deep Retry LLR lookup Table 334
    DeepRetryLlrLookupTable335_t deepRetryLlrLookupTable335;                // 0x1F88 : ECU_REG_1f88 / Deep Retry LLR lookup Table 335
    DeepRetryLlrLookupTable336_t deepRetryLlrLookupTable336;                // 0x1F8C : ECU_REG_1f8c / Deep Retry LLR lookup Table 336
    DeepRetryLlrLookupTable337_t deepRetryLlrLookupTable337;                // 0x1F90 : ECU_REG_1f90 / Deep Retry LLR lookup Table 337
    DeepRetryLlrLookupTable338_t deepRetryLlrLookupTable338;                // 0x1F94 : ECU_REG_1f94 / Deep Retry LLR lookup Table 338
    DeepRetryLlrLookupTable339_t deepRetryLlrLookupTable339;                // 0x1F98 : ECU_REG_1f98 / Deep Retry LLR lookup Table 339
    DeepRetryLlrLookupTable340_t deepRetryLlrLookupTable340;                // 0x1F9C : ECU_REG_1f9c / Deep Retry LLR lookup Table 340
    DeepRetryLlrLookupTable341_t deepRetryLlrLookupTable341;                // 0x1FA0 : ECU_REG_1fa0 / Deep Retry LLR lookup Table 341
    DeepRetryLlrLookupTable342_t deepRetryLlrLookupTable342;                // 0x1FA4 : ECU_REG_1fa4 / Deep Retry LLR lookup Table 342
    DeepRetryLlrLookupTable343_t deepRetryLlrLookupTable343;                // 0x1FA8 : ECU_REG_1fa8 / Deep Retry LLR lookup Table 343
    DeepRetryLlrLookupTable344_t deepRetryLlrLookupTable344;                // 0x1FAC : ECU_REG_1fac / Deep Retry LLR lookup Table 344
    DeepRetryLlrLookupTable345_t deepRetryLlrLookupTable345;                // 0x1FB0 : ECU_REG_1fb0 / Deep Retry LLR lookup Table 345
    DeepRetryLlrLookupTable346_t deepRetryLlrLookupTable346;                // 0x1FB4 : ECU_REG_1fb4 / Deep Retry LLR lookup Table 346
    DeepRetryLlrLookupTable347_t deepRetryLlrLookupTable347;                // 0x1FB8 : ECU_REG_1fb8 / Deep Retry LLR lookup Table 347
    DeepRetryLlrLookupTable348_t deepRetryLlrLookupTable348;                // 0x1FBC : ECU_REG_1fbc / Deep Retry LLR lookup Table 348
    DeepRetryLlrLookupTable349_t deepRetryLlrLookupTable349;                // 0x1FC0 : ECU_REG_1fc0 / Deep Retry LLR lookup Table 349
    DeepRetryLlrLookupTable350_t deepRetryLlrLookupTable350;                // 0x1FC4 : ECU_REG_1fc4 / Deep Retry LLR lookup Table 350
    DeepRetryLlrLookupTable351_t deepRetryLlrLookupTable351;                // 0x1FC8 : ECU_REG_1fc8 / Deep Retry LLR lookup Table 351
    DeepRetryLlrLookupTable352_t deepRetryLlrLookupTable352;                // 0x1FCC : ECU_REG_1fcc / Deep Retry LLR lookup Table 352
    DeepRetryLlrLookupTable353_t deepRetryLlrLookupTable353;                // 0x1FD0 : ECU_REG_1fd0 / Deep Retry LLR lookup Table 353
    DeepRetryLlrLookupTable354_t deepRetryLlrLookupTable354;                // 0x1FD4 : ECU_REG_1fd4 / Deep Retry LLR lookup Table 354
    DeepRetryLlrLookupTable355_t deepRetryLlrLookupTable355;                // 0x1FD8 : ECU_REG_1fd8 / Deep Retry LLR lookup Table 355
    DeepRetryLlrLookupTable356_t deepRetryLlrLookupTable356;                // 0x1FDC : ECU_REG_1fdc / Deep Retry LLR lookup Table 356
    DeepRetryLlrLookupTable357_t deepRetryLlrLookupTable357;                // 0x1FE0 : ECU_REG_1fe0 / Deep Retry LLR lookup Table 357
    DeepRetryLlrLookupTable358_t deepRetryLlrLookupTable358;                // 0x1FE4 : ECU_REG_1fe4 / Deep Retry LLR lookup Table 358
    DeepRetryLlrLookupTable359_t deepRetryLlrLookupTable359;                // 0x1FE8 : ECU_REG_1fe8 / Deep Retry LLR lookup Table 359
    DeepRetryLlrLookupTable360_t deepRetryLlrLookupTable360;                // 0x1FEC : ECU_REG_1fec / Deep Retry LLR lookup Table 360
    DeepRetryLlrLookupTable361_t deepRetryLlrLookupTable361;                // 0x1FF0 : ECU_REG_1ff0 / Deep Retry LLR lookup Table 361
    DeepRetryLlrLookupTable362_t deepRetryLlrLookupTable362;                // 0x1FF4 : ECU_REG_1ff4 / Deep Retry LLR lookup Table 362
    DeepRetryLlrLookupTable363_t deepRetryLlrLookupTable363;                // 0x1FF8 : ECU_REG_1ff8 / Deep Retry LLR lookup Table 363
    DeepRetryLlrLookupTable364_t deepRetryLlrLookupTable364;                // 0x1FFC : ECU_REG_1ffc / Deep Retry LLR lookup Table 364
    DeepRetryLlrLookupTable365_t deepRetryLlrLookupTable365;                // 0x2000 : ECU_REG_2000 / Deep Retry LLR lookup Table 365
    DeepRetryLlrLookupTable366_t deepRetryLlrLookupTable366;                // 0x2004 : ECU_REG_2004 / Deep Retry LLR lookup Table 366
    DeepRetryLlrLookupTable367_t deepRetryLlrLookupTable367;                // 0x2008 : ECU_REG_2008 / Deep Retry LLR lookup Table 367
    DeepRetryLlrLookupTable368_t deepRetryLlrLookupTable368;                // 0x200C : ECU_REG_200c / Deep Retry LLR lookup Table 368
    DeepRetryLlrLookupTable369_t deepRetryLlrLookupTable369;                // 0x2010 : ECU_REG_2010 / Deep Retry LLR lookup Table 369
    DeepRetryLlrLookupTable370_t deepRetryLlrLookupTable370;                // 0x2014 : ECU_REG_2014 / Deep Retry LLR lookup Table 370
    DeepRetryLlrLookupTable371_t deepRetryLlrLookupTable371;                // 0x2018 : ECU_REG_2018 / Deep Retry LLR lookup Table 371
    DeepRetryLlrLookupTable372_t deepRetryLlrLookupTable372;                // 0x201C : ECU_REG_201c / Deep Retry LLR lookup Table 372
    DeepRetryLlrLookupTable373_t deepRetryLlrLookupTable373;                // 0x2020 : ECU_REG_2020 / Deep Retry LLR lookup Table 373
    DeepRetryLlrLookupTable374_t deepRetryLlrLookupTable374;                // 0x2024 : ECU_REG_2024 / Deep Retry LLR lookup Table 374
    DeepRetryLlrLookupTable375_t deepRetryLlrLookupTable375;                // 0x2028 : ECU_REG_2028 / Deep Retry LLR lookup Table 375
    DeepRetryLlrLookupTable376_t deepRetryLlrLookupTable376;                // 0x202C : ECU_REG_202c / Deep Retry LLR lookup Table 376
    DeepRetryLlrLookupTable377_t deepRetryLlrLookupTable377;                // 0x2030 : ECU_REG_2030 / Deep Retry LLR lookup Table 377
    DeepRetryLlrLookupTable378_t deepRetryLlrLookupTable378;                // 0x2034 : ECU_REG_2034 / Deep Retry LLR lookup Table 378
    DeepRetryLlrLookupTable379_t deepRetryLlrLookupTable379;                // 0x2038 : ECU_REG_2038 / Deep Retry LLR lookup Table 379
    DeepRetryLlrLookupTable380_t deepRetryLlrLookupTable380;                // 0x203C : ECU_REG_203c / Deep Retry LLR lookup Table 380
    DeepRetryLlrLookupTable381_t deepRetryLlrLookupTable381;                // 0x2040 : ECU_REG_2040 / Deep Retry LLR lookup Table 381
    DeepRetryLlrLookupTable382_t deepRetryLlrLookupTable382;                // 0x2044 : ECU_REG_2044 / Deep Retry LLR lookup Table 382
    DeepRetryLlrLookupTable383_t deepRetryLlrLookupTable383;                // 0x2048 : ECU_REG_2048 / Deep Retry LLR lookup Table 383
    DeepRetryLlrLookupTable384_t deepRetryLlrLookupTable384;                // 0x204C : ECU_REG_204c / Deep Retry LLR lookup Table 384
    DeepRetryLlrLookupTable385_t deepRetryLlrLookupTable385;                // 0x2050 : ECU_REG_2050 / Deep Retry LLR lookup Table 385
    DeepRetryLlrLookupTable386_t deepRetryLlrLookupTable386;                // 0x2054 : ECU_REG_2054 / Deep Retry LLR lookup Table 386
    DeepRetryLlrLookupTable387_t deepRetryLlrLookupTable387;                // 0x2058 : ECU_REG_2058 / Deep Retry LLR lookup Table 387
    DeepRetryLlrLookupTable388_t deepRetryLlrLookupTable388;                // 0x205C : ECU_REG_205c / Deep Retry LLR lookup Table 388
    DeepRetryLlrLookupTable389_t deepRetryLlrLookupTable389;                // 0x2060 : ECU_REG_2060 / Deep Retry LLR lookup Table 389
    DeepRetryLlrLookupTable390_t deepRetryLlrLookupTable390;                // 0x2064 : ECU_REG_2064 / Deep Retry LLR lookup Table 390
    DeepRetryLlrLookupTable391_t deepRetryLlrLookupTable391;                // 0x2068 : ECU_REG_2068 / Deep Retry LLR lookup Table 391
    DeepRetryLlrLookupTable392_t deepRetryLlrLookupTable392;                // 0x206C : ECU_REG_206c / Deep Retry LLR lookup Table 392
    DeepRetryLlrLookupTable393_t deepRetryLlrLookupTable393;                // 0x2070 : ECU_REG_2070 / Deep Retry LLR lookup Table 393
    DeepRetryLlrLookupTable394_t deepRetryLlrLookupTable394;                // 0x2074 : ECU_REG_2074 / Deep Retry LLR lookup Table 394
    DeepRetryLlrLookupTable395_t deepRetryLlrLookupTable395;                // 0x2078 : ECU_REG_2078 / Deep Retry LLR lookup Table 395
    DeepRetryLlrLookupTable396_t deepRetryLlrLookupTable396;                // 0x207C : ECU_REG_207c / Deep Retry LLR lookup Table 396
    DeepRetryLlrLookupTable397_t deepRetryLlrLookupTable397;                // 0x2080 : ECU_REG_2080 / Deep Retry LLR lookup Table 397
    DeepRetryLlrLookupTable398_t deepRetryLlrLookupTable398;                // 0x2084 : ECU_REG_2084 / Deep Retry LLR lookup Table 398
    DeepRetryLlrLookupTable399_t deepRetryLlrLookupTable399;                // 0x2088 : ECU_REG_2088 / Deep Retry LLR lookup Table 399
    DeepRetryLlrLookupTable400_t deepRetryLlrLookupTable400;                // 0x208C : ECU_REG_208c / Deep Retry LLR lookup Table 400
    DeepRetryLlrLookupTable401_t deepRetryLlrLookupTable401;                // 0x2090 : ECU_REG_2090 / Deep Retry LLR lookup Table 401
    DeepRetryLlrLookupTable402_t deepRetryLlrLookupTable402;                // 0x2094 : ECU_REG_2094 / Deep Retry LLR lookup Table 402
    DeepRetryLlrLookupTable403_t deepRetryLlrLookupTable403;                // 0x2098 : ECU_REG_2098 / Deep Retry LLR lookup Table 403
    DeepRetryLlrLookupTable404_t deepRetryLlrLookupTable404;                // 0x209C : ECU_REG_209c / Deep Retry LLR lookup Table 404
    DeepRetryLlrLookupTable405_t deepRetryLlrLookupTable405;                // 0x20A0 : ECU_REG_20a0 / Deep Retry LLR lookup Table 405
    DeepRetryLlrLookupTable406_t deepRetryLlrLookupTable406;                // 0x20A4 : ECU_REG_20a4 / Deep Retry LLR lookup Table 406
    DeepRetryLlrLookupTable407_t deepRetryLlrLookupTable407;                // 0x20A8 : ECU_REG_20a8 / Deep Retry LLR lookup Table 407
    DeepRetryLlrLookupTable408_t deepRetryLlrLookupTable408;                // 0x20AC : ECU_REG_20ac / Deep Retry LLR lookup Table 408
    DeepRetryLlrLookupTable409_t deepRetryLlrLookupTable409;                // 0x20B0 : ECU_REG_20b0 / Deep Retry LLR lookup Table 409
    DeepRetryLlrLookupTable410_t deepRetryLlrLookupTable410;                // 0x20B4 : ECU_REG_20b4 / Deep Retry LLR lookup Table 410
    DeepRetryLlrLookupTable411_t deepRetryLlrLookupTable411;                // 0x20B8 : ECU_REG_20b8 / Deep Retry LLR lookup Table 411
    DeepRetryLlrLookupTable412_t deepRetryLlrLookupTable412;                // 0x20BC : ECU_REG_20bc / Deep Retry LLR lookup Table 412
    DeepRetryLlrLookupTable413_t deepRetryLlrLookupTable413;                // 0x20C0 : ECU_REG_20c0 / Deep Retry LLR lookup Table 413
    DeepRetryLlrLookupTable414_t deepRetryLlrLookupTable414;                // 0x20C4 : ECU_REG_20c4 / Deep Retry LLR lookup Table 414
    DeepRetryLlrLookupTable415_t deepRetryLlrLookupTable415;                // 0x20C8 : ECU_REG_20c8 / Deep Retry LLR lookup Table 415
    DeepRetryLlrLookupTable416_t deepRetryLlrLookupTable416;                // 0x20CC : ECU_REG_20cc / Deep Retry LLR lookup Table 416
    DeepRetryLlrLookupTable417_t deepRetryLlrLookupTable417;                // 0x20D0 : ECU_REG_20d0 / Deep Retry LLR lookup Table 417
    DeepRetryLlrLookupTable418_t deepRetryLlrLookupTable418;                // 0x20D4 : ECU_REG_20d4 / Deep Retry LLR lookup Table 418
    DeepRetryLlrLookupTable419_t deepRetryLlrLookupTable419;                // 0x20D8 : ECU_REG_20d8 / Deep Retry LLR lookup Table 419
    DeepRetryLlrLookupTable420_t deepRetryLlrLookupTable420;                // 0x20DC : ECU_REG_20dc / Deep Retry LLR lookup Table 420
    DeepRetryLlrLookupTable421_t deepRetryLlrLookupTable421;                // 0x20E0 : ECU_REG_20e0 / Deep Retry LLR lookup Table 421
    DeepRetryLlrLookupTable422_t deepRetryLlrLookupTable422;                // 0x20E4 : ECU_REG_20e4 / Deep Retry LLR lookup Table 422
    DeepRetryLlrLookupTable423_t deepRetryLlrLookupTable423;                // 0x20E8 : ECU_REG_20e8 / Deep Retry LLR lookup Table 423
    DeepRetryLlrLookupTable424_t deepRetryLlrLookupTable424;                // 0x20EC : ECU_REG_20ec / Deep Retry LLR lookup Table 424
    DeepRetryLlrLookupTable425_t deepRetryLlrLookupTable425;                // 0x20F0 : ECU_REG_20f0 / Deep Retry LLR lookup Table 425
    DeepRetryLlrLookupTable426_t deepRetryLlrLookupTable426;                // 0x20F4 : ECU_REG_20f4 / Deep Retry LLR lookup Table 426
    DeepRetryLlrLookupTable427_t deepRetryLlrLookupTable427;                // 0x20F8 : ECU_REG_20f8 / Deep Retry LLR lookup Table 427
    DeepRetryLlrLookupTable428_t deepRetryLlrLookupTable428;                // 0x20FC : ECU_REG_20fc / Deep Retry LLR lookup Table 428
    DeepRetryLlrLookupTable429_t deepRetryLlrLookupTable429;                // 0x2100 : ECU_REG_2100 / Deep Retry LLR lookup Table 429
    DeepRetryLlrLookupTable430_t deepRetryLlrLookupTable430;                // 0x2104 : ECU_REG_2104 / Deep Retry LLR lookup Table 430
    DeepRetryLlrLookupTable431_t deepRetryLlrLookupTable431;                // 0x2108 : ECU_REG_2108 / Deep Retry LLR lookup Table 431
    DeepRetryLlrLookupTable432_t deepRetryLlrLookupTable432;                // 0x210C : ECU_REG_210c / Deep Retry LLR lookup Table 432
    DeepRetryLlrLookupTable433_t deepRetryLlrLookupTable433;                // 0x2110 : ECU_REG_2110 / Deep Retry LLR lookup Table 433
    DeepRetryLlrLookupTable434_t deepRetryLlrLookupTable434;                // 0x2114 : ECU_REG_2114 / Deep Retry LLR lookup Table 434
    DeepRetryLlrLookupTable435_t deepRetryLlrLookupTable435;                // 0x2118 : ECU_REG_2118 / Deep Retry LLR lookup Table 435
    DeepRetryLlrLookupTable436_t deepRetryLlrLookupTable436;                // 0x211C : ECU_REG_211c / Deep Retry LLR lookup Table 436
    DeepRetryLlrLookupTable437_t deepRetryLlrLookupTable437;                // 0x2120 : ECU_REG_2120 / Deep Retry LLR lookup Table 437
    DeepRetryLlrLookupTable438_t deepRetryLlrLookupTable438;                // 0x2124 : ECU_REG_2124 / Deep Retry LLR lookup Table 438
    DeepRetryLlrLookupTable439_t deepRetryLlrLookupTable439;                // 0x2128 : ECU_REG_2128 / Deep Retry LLR lookup Table 439
    DeepRetryLlrLookupTable440_t deepRetryLlrLookupTable440;                // 0x212C : ECU_REG_212c / Deep Retry LLR lookup Table 440
    DeepRetryLlrLookupTable441_t deepRetryLlrLookupTable441;                // 0x2130 : ECU_REG_2130 / Deep Retry LLR lookup Table 441
    DeepRetryLlrLookupTable442_t deepRetryLlrLookupTable442;                // 0x2134 : ECU_REG_2134 / Deep Retry LLR lookup Table 442
    DeepRetryLlrLookupTable443_t deepRetryLlrLookupTable443;                // 0x2138 : ECU_REG_2138 / Deep Retry LLR lookup Table 443
    DeepRetryLlrLookupTable444_t deepRetryLlrLookupTable444;                // 0x213C : ECU_REG_213c / Deep Retry LLR lookup Table 444
    DeepRetryLlrLookupTable445_t deepRetryLlrLookupTable445;                // 0x2140 : ECU_REG_2140 / Deep Retry LLR lookup Table 445
    DeepRetryLlrLookupTable446_t deepRetryLlrLookupTable446;                // 0x2144 : ECU_REG_2144 / Deep Retry LLR lookup Table 446
    DeepRetryLlrLookupTable447_t deepRetryLlrLookupTable447;                // 0x2148 : ECU_REG_2148 / Deep Retry LLR lookup Table 447
    DeepRetryLlrLookupTable448_t deepRetryLlrLookupTable448;                // 0x214C : ECU_REG_214c / Deep Retry LLR lookup Table 448
    DeepRetryLlrLookupTable449_t deepRetryLlrLookupTable449;                // 0x2150 : ECU_REG_2150 / Deep Retry LLR lookup Table 449
    DeepRetryLlrLookupTable450_t deepRetryLlrLookupTable450;                // 0x2154 : ECU_REG_2154 / Deep Retry LLR lookup Table 450
    DeepRetryLlrLookupTable451_t deepRetryLlrLookupTable451;                // 0x2158 : ECU_REG_2158 / Deep Retry LLR lookup Table 451
    DeepRetryLlrLookupTable452_t deepRetryLlrLookupTable452;                // 0x215C : ECU_REG_215c / Deep Retry LLR lookup Table 452
    DeepRetryLlrLookupTable453_t deepRetryLlrLookupTable453;                // 0x2160 : ECU_REG_2160 / Deep Retry LLR lookup Table 453
    DeepRetryLlrLookupTable454_t deepRetryLlrLookupTable454;                // 0x2164 : ECU_REG_2164 / Deep Retry LLR lookup Table 454
    DeepRetryLlrLookupTable455_t deepRetryLlrLookupTable455;                // 0x2168 : ECU_REG_2168 / Deep Retry LLR lookup Table 455
    DeepRetryLlrLookupTable456_t deepRetryLlrLookupTable456;                // 0x216C : ECU_REG_216c / Deep Retry LLR lookup Table 456
    DeepRetryLlrLookupTable457_t deepRetryLlrLookupTable457;                // 0x2170 : ECU_REG_2170 / Deep Retry LLR lookup Table 457
    DeepRetryLlrLookupTable458_t deepRetryLlrLookupTable458;                // 0x2174 : ECU_REG_2174 / Deep Retry LLR lookup Table 458
    DeepRetryLlrLookupTable459_t deepRetryLlrLookupTable459;                // 0x2178 : ECU_REG_2178 / Deep Retry LLR lookup Table 459
    DeepRetryLlrLookupTable460_t deepRetryLlrLookupTable460;                // 0x217C : ECU_REG_217c / Deep Retry LLR lookup Table 460
    DeepRetryLlrLookupTable461_t deepRetryLlrLookupTable461;                // 0x2180 : ECU_REG_2180 / Deep Retry LLR lookup Table 461
    DeepRetryLlrLookupTable462_t deepRetryLlrLookupTable462;                // 0x2184 : ECU_REG_2184 / Deep Retry LLR lookup Table 462
    DeepRetryLlrLookupTable463_t deepRetryLlrLookupTable463;                // 0x2188 : ECU_REG_2188 / Deep Retry LLR lookup Table 463
    DeepRetryLlrLookupTable464_t deepRetryLlrLookupTable464;                // 0x218C : ECU_REG_218c / Deep Retry LLR lookup Table 464
    DeepRetryLlrLookupTable465_t deepRetryLlrLookupTable465;                // 0x2190 : ECU_REG_2190 / Deep Retry LLR lookup Table 465
    DeepRetryLlrLookupTable466_t deepRetryLlrLookupTable466;                // 0x2194 : ECU_REG_2194 / Deep Retry LLR lookup Table 466
    DeepRetryLlrLookupTable467_t deepRetryLlrLookupTable467;                // 0x2198 : ECU_REG_2198 / Deep Retry LLR lookup Table 467
    DeepRetryLlrLookupTable468_t deepRetryLlrLookupTable468;                // 0x219C : ECU_REG_219c / Deep Retry LLR lookup Table 468
    DeepRetryLlrLookupTable469_t deepRetryLlrLookupTable469;                // 0x21A0 : ECU_REG_21a0 / Deep Retry LLR lookup Table 469
    DeepRetryLlrLookupTable470_t deepRetryLlrLookupTable470;                // 0x21A4 : ECU_REG_21a4 / Deep Retry LLR lookup Table 470
    DeepRetryLlrLookupTable471_t deepRetryLlrLookupTable471;                // 0x21A8 : ECU_REG_21a8 / Deep Retry LLR lookup Table 471
    DeepRetryLlrLookupTable472_t deepRetryLlrLookupTable472;                // 0x21AC : ECU_REG_21ac / Deep Retry LLR lookup Table 472
    DeepRetryLlrLookupTable473_t deepRetryLlrLookupTable473;                // 0x21B0 : ECU_REG_21b0 / Deep Retry LLR lookup Table 473
    DeepRetryLlrLookupTable474_t deepRetryLlrLookupTable474;                // 0x21B4 : ECU_REG_21b4 / Deep Retry LLR lookup Table 474
    DeepRetryLlrLookupTable475_t deepRetryLlrLookupTable475;                // 0x21B8 : ECU_REG_21b8 / Deep Retry LLR lookup Table 475
    DeepRetryLlrLookupTable476_t deepRetryLlrLookupTable476;                // 0x21BC : ECU_REG_21bc / Deep Retry LLR lookup Table 476
    DeepRetryLlrLookupTable477_t deepRetryLlrLookupTable477;                // 0x21C0 : ECU_REG_21c0 / Deep Retry LLR lookup Table 477
    DeepRetryLlrLookupTable478_t deepRetryLlrLookupTable478;                // 0x21C4 : ECU_REG_21c4 / Deep Retry LLR lookup Table 478
    DeepRetryLlrLookupTable479_t deepRetryLlrLookupTable479;                // 0x21C8 : ECU_REG_21c8 / Deep Retry LLR lookup Table 479
    DeepRetryLlrLookupTable480_t deepRetryLlrLookupTable480;                // 0x21CC : ECU_REG_21cc / Deep Retry LLR lookup Table 480
    DeepRetryLlrLookupTable481_t deepRetryLlrLookupTable481;                // 0x21D0 : ECU_REG_21d0 / Deep Retry LLR lookup Table 481
    DeepRetryLlrLookupTable482_t deepRetryLlrLookupTable482;                // 0x21D4 : ECU_REG_21d4 / Deep Retry LLR lookup Table 482
    DeepRetryLlrLookupTable483_t deepRetryLlrLookupTable483;                // 0x21D8 : ECU_REG_21d8 / Deep Retry LLR lookup Table 483
    DeepRetryLlrLookupTable484_t deepRetryLlrLookupTable484;                // 0x21DC : ECU_REG_21dc / Deep Retry LLR lookup Table 484
    DeepRetryLlrLookupTable485_t deepRetryLlrLookupTable485;                // 0x21E0 : ECU_REG_21e0 / Deep Retry LLR lookup Table 485
    DeepRetryLlrLookupTable486_t deepRetryLlrLookupTable486;                // 0x21E4 : ECU_REG_21e4 / Deep Retry LLR lookup Table 486
    DeepRetryLlrLookupTable487_t deepRetryLlrLookupTable487;                // 0x21E8 : ECU_REG_21e8 / Deep Retry LLR lookup Table 487
    DeepRetryLlrLookupTable488_t deepRetryLlrLookupTable488;                // 0x21EC : ECU_REG_21ec / Deep Retry LLR lookup Table 488
    DeepRetryLlrLookupTable489_t deepRetryLlrLookupTable489;                // 0x21F0 : ECU_REG_21f0 / Deep Retry LLR lookup Table 489
    DeepRetryLlrLookupTable490_t deepRetryLlrLookupTable490;                // 0x21F4 : ECU_REG_21f4 / Deep Retry LLR lookup Table 490
    DeepRetryLlrLookupTable491_t deepRetryLlrLookupTable491;                // 0x21F8 : ECU_REG_21f8 / Deep Retry LLR lookup Table 491
    DeepRetryLlrLookupTable492_t deepRetryLlrLookupTable492;                // 0x21FC : ECU_REG_21fc / Deep Retry LLR lookup Table 492
    DeepRetryLlrLookupTable493_t deepRetryLlrLookupTable493;                // 0x2200 : ECU_REG_2200 / Deep Retry LLR lookup Table 493
    DeepRetryLlrLookupTable494_t deepRetryLlrLookupTable494;                // 0x2204 : ECU_REG_2204 / Deep Retry LLR lookup Table 494
    DeepRetryLlrLookupTable495_t deepRetryLlrLookupTable495;                // 0x2208 : ECU_REG_2208 / Deep Retry LLR lookup Table 495
    DeepRetryLlrLookupTable496_t deepRetryLlrLookupTable496;                // 0x220C : ECU_REG_220c / Deep Retry LLR lookup Table 496
    DeepRetryLlrLookupTable497_t deepRetryLlrLookupTable497;                // 0x2210 : ECU_REG_2210 / Deep Retry LLR lookup Table 497
    DeepRetryLlrLookupTable498_t deepRetryLlrLookupTable498;                // 0x2214 : ECU_REG_2214 / Deep Retry LLR lookup Table 498
    DeepRetryLlrLookupTable499_t deepRetryLlrLookupTable499;                // 0x2218 : ECU_REG_2218 / Deep Retry LLR lookup Table 499
    DeepRetryLlrLookupTable500_t deepRetryLlrLookupTable500;                // 0x221C : ECU_REG_221c / Deep Retry LLR lookup Table 500
    DeepRetryLlrLookupTable501_t deepRetryLlrLookupTable501;                // 0x2220 : ECU_REG_2220 / Deep Retry LLR lookup Table 501
    DeepRetryLlrLookupTable502_t deepRetryLlrLookupTable502;                // 0x2224 : ECU_REG_2224 / Deep Retry LLR lookup Table 502
    DeepRetryLlrLookupTable503_t deepRetryLlrLookupTable503;                // 0x2228 : ECU_REG_2228 / Deep Retry LLR lookup Table 503
    DeepRetryLlrLookupTable504_t deepRetryLlrLookupTable504;                // 0x222C : ECU_REG_222c / Deep Retry LLR lookup Table 504
    DeepRetryLlrLookupTable505_t deepRetryLlrLookupTable505;                // 0x2230 : ECU_REG_2230 / Deep Retry LLR lookup Table 505
    DeepRetryLlrLookupTable506_t deepRetryLlrLookupTable506;                // 0x2234 : ECU_REG_2234 / Deep Retry LLR lookup Table 506
    DeepRetryLlrLookupTable507_t deepRetryLlrLookupTable507;                // 0x2238 : ECU_REG_2238 / Deep Retry LLR lookup Table 507
    DeepRetryLlrLookupTable508_t deepRetryLlrLookupTable508;                // 0x223C : ECU_REG_223c / Deep Retry LLR lookup Table 508
    DeepRetryLlrLookupTable509_t deepRetryLlrLookupTable509;                // 0x2240 : ECU_REG_2240 / Deep Retry LLR lookup Table 509
    DeepRetryLlrLookupTable510_t deepRetryLlrLookupTable510;                // 0x2244 : ECU_REG_2244 / Deep Retry LLR lookup Table 510
    DeepRetryLlrLookupTable511_t deepRetryLlrLookupTable511;                // 0x2248 : ECU_REG_2248 / Deep Retry LLR lookup Table 511
    uint32_t deepRetryDecStatusTable0EcuDecDrtDecSttDw0;                    // 0x224C : ECU_REG_224c / Deep Retry DEC Status Table 0
    uint32_t deepRetryDecStatusTable1EcuDecDrtDecSttDw1;                    // 0x2250 : ECU_REG_2250 / Deep Retry DEC Status Table 1
    uint32_t deepRetryDecStatusTable2EcuDecDrtDecSttDw2;                    // 0x2254 : ECU_REG_2254 / Deep Retry DEC Status Table 2
    uint32_t deepRetryDecStatusTable3EcuDecDrtDecSttDw3;                    // 0x2258 : ECU_REG_2258 / Deep Retry DEC Status Table 3
    uint32_t deepRetryDecStatusTable4EcuDecDrtDecSttDw4;                    // 0x225C : ECU_REG_225c / Deep Retry DEC Status Table 4
    uint32_t deepRetryDecStatusTable5EcuDecDrtDecSttDw5;                    // 0x2260 : ECU_REG_2260 / Deep Retry DEC Status Table 5
    uint32_t deepRetryDecStatusTable6EcuDecDrtDecSttDw6;                    // 0x2264 : ECU_REG_2264 / Deep Retry DEC Status Table 6
    uint32_t deepRetryDecStatusTable7EcuDecDrtDecSttDw7;                    // 0x2268 : ECU_REG_2268 / Deep Retry DEC Status Table 7
    uint32_t deepRetryDecStatusTable8EcuDecDrtDecSttDw8;                    // 0x226C : ECU_REG_226c / Deep Retry DEC Status Table 8
    uint32_t deepRetryDecStatusTable9EcuDecDrtDecSttDw9;                    // 0x2270 : ECU_REG_2270 / Deep Retry DEC Status Table 9
    uint32_t deepRetryDecStatusTable10EcuDecDrtDecSttDw10;                  // 0x2274 : ECU_REG_2274 / Deep Retry DEC Status Table 10
    uint32_t deepRetryDecStatusTable11EcuDecDrtDecSttDw11;                  // 0x2278 : ECU_REG_2278 / Deep Retry DEC Status Table 11
    uint32_t deepRetryDecStatusTable12EcuDecDrtDecSttDw12;                  // 0x227C : ECU_REG_227c / Deep Retry DEC Status Table 12
    uint32_t deepRetryDecStatusTable13EcuDecDrtDecSttDw13;                  // 0x2280 : ECU_REG_2280 / Deep Retry DEC Status Table 13
    uint32_t deepRetryDecStatusTable14EcuDecDrtDecSttDw14;                  // 0x2284 : ECU_REG_2284 / Deep Retry DEC Status Table 14
    uint32_t deepRetryDecStatusTable15EcuDecDrtDecSttDw15;                  // 0x2288 : ECU_REG_2288 / Deep Retry DEC Status Table 15
    uint32_t deepRetryDecStatusTable16EcuDecDrtDecSttDw16;                  // 0x228C : ECU_REG_228c / Deep Retry DEC Status Table 16
    uint32_t deepRetryDecStatusTable17EcuDecDrtDecSttDw17;                  // 0x2290 : ECU_REG_2290 / Deep Retry DEC Status Table 17
    uint32_t deepRetryDecStatusTable18EcuDecDrtDecSttDw18;                  // 0x2294 : ECU_REG_2294 / Deep Retry DEC Status Table 18
    uint32_t deepRetryDecStatusTable19EcuDecDrtDecSttDw19;                  // 0x2298 : ECU_REG_2298 / Deep Retry DEC Status Table 19
    uint32_t deepRetryDecStatusTable20EcuDecDrtDecSttDw20;                  // 0x229C : ECU_REG_229c / Deep Retry DEC Status Table 20
    uint32_t deepRetryDecStatusTable21EcuDecDrtDecSttDw21;                  // 0x22A0 : ECU_REG_22a0 / Deep Retry DEC Status Table 21
    uint32_t deepRetryDecStatusTable22EcuDecDrtDecSttDw22;                  // 0x22A4 : ECU_REG_22a4 / Deep Retry DEC Status Table 22
    uint32_t deepRetryDecStatusTable23EcuDecDrtDecSttDw23;                  // 0x22A8 : ECU_REG_22a8 / Deep Retry DEC Status Table 23
    uint32_t deepRetryDecStatusTable24EcuDecDrtDecSttDw24;                  // 0x22AC : ECU_REG_22ac / Deep Retry DEC Status Table 24
    uint32_t deepRetryDecStatusTable25EcuDecDrtDecSttDw25;                  // 0x22B0 : ECU_REG_22b0 / Deep Retry DEC Status Table 25
    uint32_t deepRetryDecStatusTable26EcuDecDrtDecSttDw26;                  // 0x22B4 : ECU_REG_22b4 / Deep Retry DEC Status Table 26
    uint32_t deepRetryDecStatusTable27EcuDecDrtDecSttDw27;                  // 0x22B8 : ECU_REG_22b8 / Deep Retry DEC Status Table 27
    uint32_t deepRetryDecStatusTable28EcuDecDrtDecSttDw28;                  // 0x22BC : ECU_REG_22bc / Deep Retry DEC Status Table 28
    uint32_t deepRetryDecStatusTable29EcuDecDrtDecSttDw29;                  // 0x22C0 : ECU_REG_22c0 / Deep Retry DEC Status Table 29
    uint32_t deepRetryDecStatusTable30EcuDecDrtDecSttDw30;                  // 0x22C4 : ECU_REG_22c4 / Deep Retry DEC Status Table 30
    uint32_t deepRetryDecStatusTable31EcuDecDrtDecSttDw31;                  // 0x22C8 : ECU_REG_22c8 / Deep Retry DEC Status Table 31
    uint32_t deepRetryDecStatusTable32EcuDecDrtDecSttDw32;                  // 0x22CC : ECU_REG_22cc / Deep Retry DEC Status Table 32
    uint32_t deepRetryDecStatusTable33EcuDecDrtDecSttDw33;                  // 0x22D0 : ECU_REG_22d0 / Deep Retry DEC Status Table 33
    uint32_t deepRetryDecStatusTable34EcuDecDrtDecSttDw34;                  // 0x22D4 : ECU_REG_22d4 / Deep Retry DEC Status Table 34
    uint32_t deepRetryDecStatusTable35EcuDecDrtDecSttDw35;                  // 0x22D8 : ECU_REG_22d8 / Deep Retry DEC Status Table 35
    uint32_t deepRetryDecStatusTable36EcuDecDrtDecSttDw36;                  // 0x22DC : ECU_REG_22dc / Deep Retry DEC Status Table 36
    uint32_t deepRetryDecStatusTable37EcuDecDrtDecSttDw37;                  // 0x22E0 : ECU_REG_22e0 / Deep Retry DEC Status Table 37
    uint32_t deepRetryDecStatusTable38EcuDecDrtDecSttDw38;                  // 0x22E4 : ECU_REG_22e4 / Deep Retry DEC Status Table 38
    uint32_t deepRetryDecStatusTable39EcuDecDrtDecSttDw39;                  // 0x22E8 : ECU_REG_22e8 / Deep Retry DEC Status Table 39
    uint32_t deepRetryDecStatusTable40EcuDecDrtDecSttDw40;                  // 0x22EC : ECU_REG_22ec / Deep Retry DEC Status Table 40
    uint32_t deepRetryDecStatusTable41EcuDecDrtDecSttDw41;                  // 0x22F0 : ECU_REG_22f0 / Deep Retry DEC Status Table 41
    uint32_t deepRetryDecStatusTable42EcuDecDrtDecSttDw42;                  // 0x22F4 : ECU_REG_22f4 / Deep Retry DEC Status Table 42
    uint32_t deepRetryDecStatusTable43EcuDecDrtDecSttDw43;                  // 0x22F8 : ECU_REG_22f8 / Deep Retry DEC Status Table 43
    uint32_t deepRetryDecStatusTable44EcuDecDrtDecSttDw44;                  // 0x22FC : ECU_REG_22fc / Deep Retry DEC Status Table 44
    uint32_t deepRetryDecStatusTable45EcuDecDrtDecSttDw45;                  // 0x2300 : ECU_REG_2300 / Deep Retry DEC Status Table 45
    uint32_t deepRetryDecStatusTable46EcuDecDrtDecSttDw46;                  // 0x2304 : ECU_REG_2304 / Deep Retry DEC Status Table 46
    uint32_t deepRetryDecStatusTable47EcuDecDrtDecSttDw47;                  // 0x2308 : ECU_REG_2308 / Deep Retry DEC Status Table 47
    uint32_t deepRetryDecStatusTable48EcuDecDrtDecSttDw48;                  // 0x230C : ECU_REG_230c / Deep Retry DEC Status Table 48
    uint32_t deepRetryDecStatusTable49EcuDecDrtDecSttDw49;                  // 0x2310 : ECU_REG_2310 / Deep Retry DEC Status Table 49
    uint32_t deepRetryDecStatusTable50EcuDecDrtDecSttDw50;                  // 0x2314 : ECU_REG_2314 / Deep Retry DEC Status Table 50
    uint32_t deepRetryDecStatusTable51EcuDecDrtDecSttDw51;                  // 0x2318 : ECU_REG_2318 / Deep Retry DEC Status Table 51
    uint32_t deepRetryDecStatusTable52EcuDecDrtDecSttDw52;                  // 0x231C : ECU_REG_231c / Deep Retry DEC Status Table 52
    uint32_t deepRetryDecStatusTable53EcuDecDrtDecSttDw53;                  // 0x2320 : ECU_REG_2320 / Deep Retry DEC Status Table 53
    uint32_t deepRetryDecStatusTable54EcuDecDrtDecSttDw54;                  // 0x2324 : ECU_REG_2324 / Deep Retry DEC Status Table 54
    uint32_t deepRetryDecStatusTable55EcuDecDrtDecSttDw55;                  // 0x2328 : ECU_REG_2328 / Deep Retry DEC Status Table 55
    uint32_t deepRetryDecStatusTable56EcuDecDrtDecSttDw56;                  // 0x232C : ECU_REG_232c / Deep Retry DEC Status Table 56
    uint32_t deepRetryDecStatusTable57EcuDecDrtDecSttDw57;                  // 0x2330 : ECU_REG_2330 / Deep Retry DEC Status Table 57
    uint32_t deepRetryDecStatusTable58EcuDecDrtDecSttDw58;                  // 0x2334 : ECU_REG_2334 / Deep Retry DEC Status Table 58
    uint32_t deepRetryDecStatusTable59EcuDecDrtDecSttDw59;                  // 0x2338 : ECU_REG_2338 / Deep Retry DEC Status Table 59
    uint32_t deepRetryDecStatusTable60EcuDecDrtDecSttDw60;                  // 0x233C : ECU_REG_233c / Deep Retry DEC Status Table 60
    uint32_t deepRetryDecStatusTable61EcuDecDrtDecSttDw61;                  // 0x2340 : ECU_REG_2340 / Deep Retry DEC Status Table 61
    uint32_t deepRetryDecStatusTable62EcuDecDrtDecSttDw62;                  // 0x2344 : ECU_REG_2344 / Deep Retry DEC Status Table 62
    uint32_t deepRetryDecStatusTable63EcuDecDrtDecSttDw63;                  // 0x2348 : ECU_REG_2348 / Deep Retry DEC Status Table 63
    ReadRetryExternalMemoryPartitionSize_t readRetryExternalMemoryPartitionSize;// 0x234C : ECU_REG_234c / Read Retry External Memory Partition Size
    uint8_t rsvd2350[3248];                                                 // 0x2350 : rsvd_2350 / rsvd_2350
    EcuScsLutCpuAccCtrl_t ecuScsLutCpuAccCtrl;                              // 0x3000 : ECU_REG_3000 / ECU_SCS_LUT_CPU_ACC_CTRL
    uint32_t scramblerSeedMemoryControl1ScrLutCpuAccDin;                    // 0x3004 : ECU_REG_3004 / scrambler seed memory control1
    uint32_t scramblerSeedMemoryControl2ScrLutCpuAccDout;                   // 0x3008 : ECU_REG_3008 / scrambler seed memory control2
    uint8_t rsvd300c[24560];                                                // 0x300C : rsvd_300c / rsvd_300c
    EcuMemCtrl_t ecuMemCtrl;                                                // 0x8FFC : ECU_REG_8FFC / ECU_MEM_CTRL
    EcuTopCtrl_t ecuTopCtrl;                                                // 0x9000 : ECU_REG_9000 / ECU_TOP_CTRL
    EcuIntfCtrl_t ecuIntfCtrl;                                              // 0x9004 : ECU_REG_9004 / ECU_INTF_CTRL
    EcuIntfStt_t ecuIntfStt;                                                // 0x9008 : ECU_REG_9008 / ECU_INTF_STT
    uint8_t rsvd900c[4];                                                    // 0x900C : rsvd_900c / rsvd_900c
    uint32_t ecuTrpCfgSel[4];                                               // 0x9010 : ECU_REG_9010 / ECU_TRP_CFG_SEL_0
    EcuIntfCfg_t ecuIntfCfg;                                                // 0x9020 : ECU_REG_9020 / ECU_INTF_CFG
} Ecu_t;

COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg2)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg4)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg5EcuScrSeedVal)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg6EcuScrSeedMask)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask0EcuXfrMmdCompMsk310)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSepModeCfg1EcuSepModeBaseAddr310)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSepModeCfg2)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSsdErrBaseAddr310EcuRegSsdErrBaseAddr310)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSsdErrBaseAddr3932)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidControlAndStatus0)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg1)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg2)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg3EcuRaidExtBufBaddr310)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg4)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwRrdControlReg)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwllErrorStatus1)==0x154,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwllFetchControlSignals)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter0EcuXferAccOneCnt0)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter1EcuXferAccOneCnt1)==0x1C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter2EcuXferAccOneCnt2)==0x1C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter3EcuXferAccOneCnt3)==0x1CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiIntr1)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiIntr2)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mpeccStatus0)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuScrMcrcDppErrInj)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlDecAcc)==0x80C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlEncAcc)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlEncDataEcuItrEncConfigRwdataIo)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode01ParityLength)==0x818,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode01CodewordLength)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlDecDataEcuItrDecConfigRwdataIo)==0x824,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,idecGlobalConfig0)==0x830,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,idecGlobalConfig1)==0x834,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig0)==0x8C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig1)==0x8C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig2)==0x8C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEncCfg)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlCfg)==0x984,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlRomCodeSize)==0x988,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlExtCodeBaddr310)==0x990,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterIdec1b)==0x994,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterRdecFrt)==0x99C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterRdecDrt)==0x9A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlExtCodeBaddr3932)==0x9A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt0Dw0Aufmt0Dword0)==0xB00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt01Aufmt0Dword1)==0xB04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt02Aufmt0Dword2)==0xB08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt03Aufmt0Dword3)==0xB0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt04Aufmt0Dword4)==0xB10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt05Aufmt0Dword5)==0xB14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt06Aufmt0Dword6)==0xB18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt07Aufmt0Dword7)==0xB1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt08Aufmt0Dword8)==0xB20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt09Aufmt0Dword9)==0xB24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt1Dw0Aufmt1Dword0)==0xB28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt11Aufmt1Dword1)==0xB2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt12Aufmt1Dword2)==0xB30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt13Aufmt1Dword3)==0xB34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt14Aufmt1Dword4)==0xB38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt15Aufmt1Dword5)==0xB3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt16Aufmt1Dword6)==0xB40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt17Aufmt1Dword7)==0xB44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt18Aufmt1Dword8)==0xB48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt19Aufmt1Dword9)==0xB4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt2Dw0Aufmt2Dword0)==0xB50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt21Aufmt2Dword1)==0xB54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt22Aufmt2Dword2)==0xB58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt23Aufmt2Dword3)==0xB5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt24Aufmt2Dword4)==0xB60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt25Aufmt2Dword5)==0xB64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt26Aufmt2Dword6)==0xB68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt27Aufmt2Dword7)==0xB6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt28Aufmt2Dword8)==0xB70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt29Aufmt2Dword9)==0xB74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt3Dw0Aufmt3Dword0)==0xB78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt31Aufmt3Dword1)==0xB7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt32Aufmt3Dword2)==0xB80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt33Aufmt3Dword3)==0xB84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt34Aufmt3Dword4)==0xB88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt35Aufmt3Dword5)==0xB8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt36Aufmt3Dword6)==0xB90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt37Aufmt3Dword7)==0xB94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt38Aufmt3Dword8)==0xB98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt39Aufmt3Dword9)==0xB9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt4Dw0Aufmt4Dword0)==0xBA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt41Aufmt4Dword1)==0xBA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt42Aufmt4Dword2)==0xBA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt43Aufmt4Dword3)==0xBAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt44Aufmt4Dword4)==0xBB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt45Aufmt4Dword5)==0xBB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt46Aufmt4Dword6)==0xBB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt47Aufmt4Dword7)==0xBBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt48Aufmt4Dword8)==0xBC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt49Aufmt4Dword9)==0xBC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt5Dw0Aufmt5Dword0)==0xBC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt51Aufmt5Dword1)==0xBCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt52Aufmt5Dword2)==0xBD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt53Aufmt5Dword3)==0xBD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt54Aufmt5Dword4)==0xBD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt55Aufmt5Dword5)==0xBDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt56Aufmt5Dword6)==0xBE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt57Aufmt5Dword7)==0xBE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt58Aufmt5Dword8)==0xBE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt59Aufmt5Dword9)==0xBEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt6Dw0Aufmt6Dword0)==0xBF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt61Aufmt6Dword1)==0xBF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt62Aufmt6Dword2)==0xBF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt63Aufmt6Dword3)==0xBFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt64Aufmt6Dword4)==0xC00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt65Aufmt6Dword5)==0xC04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt66Aufmt6Dword6)==0xC08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt67Aufmt6Dword7)==0xC0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt68Aufmt6Dword8)==0xC10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt69Aufmt6Dword9)==0xC14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt7Dw0Aufmt7Dword0)==0xC18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt71Aufmt7Dword1)==0xC1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt72Aufmt7Dword2)==0xC20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt73Aufmt7Dword3)==0xC24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt74Aufmt7Dword4)==0xC28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt75Aufmt7Dword5)==0xC2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt76Aufmt7Dword6)==0xC30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt77Aufmt7Dword7)==0xC34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt78Aufmt7Dword8)==0xC38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt79Aufmt7Dword9)==0xC3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt8Dw0Aufmt8Dword0)==0xC40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt81Aufmt8Dword1)==0xC44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt82Aufmt8Dword2)==0xC48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt83Aufmt8Dword3)==0xC4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt84Aufmt8Dword4)==0xC50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt85Aufmt8Dword5)==0xC54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt86Aufmt8Dword6)==0xC58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt87Aufmt8Dword7)==0xC5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt88Aufmt8Dword8)==0xC60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt89Aufmt8Dword9)==0xC64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt9Dw0Aufmt9Dword0)==0xC68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt91Aufmt9Dword1)==0xC6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt92Aufmt9Dword2)==0xC70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt93Aufmt9Dword3)==0xC74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt94Aufmt9Dword4)==0xC78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt95Aufmt9Dword5)==0xC7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt96Aufmt9Dword6)==0xC80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt97Aufmt9Dword7)==0xC84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt98Aufmt9Dword8)==0xC88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt99Aufmt9Dword9)==0xC8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt10Dw0Aufmt10Dword0)==0xC90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt101Aufmt10Dword1)==0xC94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt102Aufmt10Dword2)==0xC98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt103Aufmt10Dword3)==0xC9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt104Aufmt10Dword4)==0xCA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt105Aufmt10Dword5)==0xCA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt106Aufmt10Dword6)==0xCA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt107Aufmt10Dword7)==0xCAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt108Aufmt10Dword8)==0xCB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt109Aufmt10Dword9)==0xCB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt11Dw0Aufmt11Dword0)==0xCB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt111Aufmt11Dword1)==0xCBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt112Aufmt11Dword2)==0xCC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt113Aufmt11Dword3)==0xCC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt114Aufmt11Dword4)==0xCC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt115Aufmt11Dword5)==0xCCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt116Aufmt11Dword6)==0xCD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt117Aufmt11Dword7)==0xCD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt118Aufmt11Dword8)==0xCD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt119Aufmt11Dword9)==0xCDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt12Dw0Aufmt12Dword0)==0xCE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt121Aufmt12Dword1)==0xCE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt122Aufmt12Dword2)==0xCE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt123Aufmt12Dword3)==0xCEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt124Aufmt12Dword4)==0xCF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt125Aufmt12Dword5)==0xCF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt126Aufmt12Dword6)==0xCF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt127Aufmt12Dword7)==0xCFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt128Aufmt12Dword8)==0xD00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt129Aufmt12Dword9)==0xD04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt13Dw0Aufmt13Dword0)==0xD08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt131Aufmt13Dword1)==0xD0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt132Aufmt13Dword2)==0xD10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt133Aufmt13Dword3)==0xD14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt134Aufmt13Dword4)==0xD18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt135Aufmt13Dword5)==0xD1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt136Aufmt13Dword6)==0xD20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt137Aufmt13Dword7)==0xD24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt138Aufmt13Dword8)==0xD28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt139Aufmt13Dword9)==0xD2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt14Dw0Aufmt14Dword0)==0xD30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt141Aufmt14Dword1)==0xD34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt142Aufmt14Dword2)==0xD38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt143Aufmt14Dword3)==0xD3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt144Aufmt14Dword4)==0xD40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt145Aufmt14Dword5)==0xD44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt146Aufmt14Dword6)==0xD48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt147Aufmt14Dword7)==0xD4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt148Aufmt14Dword8)==0xD50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt149Aufmt14Dword9)==0xD54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt15Dw0Aufmt15Dword0)==0xD58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt151Aufmt15Dword1)==0xD5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt152Aufmt15Dword2)==0xD60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt153Aufmt15Dword3)==0xD64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt154Aufmt15Dword4)==0xD68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt155Aufmt15Dword5)==0xD6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt156Aufmt15Dword6)==0xD70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt157Aufmt15Dword7)==0xD74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt158Aufmt15Dword8)==0xD78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt159Aufmt15Dword9)==0xD7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt16Dw0Aufmt16Dword0)==0xD80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt161Aufmt16Dword1)==0xD84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt162Aufmt16Dword2)==0xD88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt163Aufmt16Dword3)==0xD8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt164Aufmt16Dword4)==0xD90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt165Aufmt16Dword5)==0xD94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt166Aufmt16Dword6)==0xD98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt167Aufmt16Dword7)==0xD9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt168Aufmt16Dword8)==0xDA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt169Aufmt16Dword9)==0xDA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt17Dw0Aufmt17Dword0)==0xDA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt171Aufmt17Dword1)==0xDAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt172Aufmt17Dword2)==0xDB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt173Aufmt17Dword3)==0xDB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt174Aufmt17Dword4)==0xDB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt175Aufmt17Dword5)==0xDBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt176Aufmt17Dword6)==0xDC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt177Aufmt17Dword7)==0xDC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt178Aufmt17Dword8)==0xDC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt179Aufmt17Dword9)==0xDCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt18Dw0Aufmt18Dword0)==0xDD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt181Aufmt18Dword1)==0xDD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt182Aufmt18Dword2)==0xDD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt183Aufmt18Dword3)==0xDDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt184Aufmt18Dword4)==0xDE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt185Aufmt18Dword5)==0xDE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt186Aufmt18Dword6)==0xDE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt187Aufmt18Dword7)==0xDEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt188Aufmt18Dword8)==0xDF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt189Aufmt18Dword9)==0xDF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt19Dw0Aufmt19Dword0)==0xDF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt191Aufmt19Dword1)==0xDFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt192Aufmt19Dword2)==0xE00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt193Aufmt19Dword3)==0xE04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt194Aufmt19Dword4)==0xE08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt195Aufmt19Dword5)==0xE0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt196Aufmt19Dword6)==0xE10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt197Aufmt19Dword7)==0xE14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt198Aufmt19Dword8)==0xE18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt199Aufmt19Dword9)==0xE1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt20Dw0Aufmt20Dword0)==0xE20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt201Aufmt20Dword1)==0xE24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt202Aufmt20Dword2)==0xE28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt203Aufmt20Dword3)==0xE2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt204Aufmt20Dword4)==0xE30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt205Aufmt20Dword5)==0xE34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt206Aufmt20Dword6)==0xE38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt207Aufmt20Dword7)==0xE3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt208Aufmt20Dword8)==0xE40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt209Aufmt20Dword9)==0xE44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt21Dw0Aufmt21Dword0)==0xE48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt211Aufmt21Dword1)==0xE4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt212Aufmt21Dword2)==0xE50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt213Aufmt21Dword3)==0xE54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt214Aufmt21Dword4)==0xE58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt215Aufmt21Dword5)==0xE5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt216Aufmt21Dword6)==0xE60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt217Aufmt21Dword7)==0xE64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt218Aufmt21Dword8)==0xE68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt219Aufmt21Dword9)==0xE6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt22Dw0Aufmt22Dword0)==0xE70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt221Aufmt22Dword1)==0xE74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt222Aufmt22Dword2)==0xE78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt223Aufmt22Dword3)==0xE7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt224Aufmt22Dword4)==0xE80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt225Aufmt22Dword5)==0xE84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt226Aufmt22Dword6)==0xE88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt227Aufmt22Dword7)==0xE8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt228Aufmt22Dword8)==0xE90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt229Aufmt22Dword9)==0xE94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt23Dw0Aufmt23Dword0)==0xE98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt231Aufmt23Dword1)==0xE9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt232Aufmt23Dword2)==0xEA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt233Aufmt23Dword3)==0xEA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt234Aufmt23Dword4)==0xEA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt235Aufmt23Dword5)==0xEAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt236Aufmt23Dword6)==0xEB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt237Aufmt23Dword7)==0xEB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt238Aufmt23Dword8)==0xEB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt239Aufmt23Dword9)==0xEBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt24Dw0Aufmt24Dword0)==0xEC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt241Aufmt24Dword1)==0xEC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt242Aufmt24Dword2)==0xEC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt243Aufmt24Dword3)==0xECC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt244Aufmt24Dword4)==0xED0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt245Aufmt24Dword5)==0xED4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt246Aufmt24Dword6)==0xED8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt247Aufmt24Dword7)==0xEDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt248Aufmt24Dword8)==0xEE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt249Aufmt24Dword9)==0xEE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt25Dw0Aufmt25Dword0)==0xEE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt251Aufmt25Dword1)==0xEEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt252Aufmt25Dword2)==0xEF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt253Aufmt25Dword3)==0xEF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt254Aufmt25Dword4)==0xEF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt255Aufmt25Dword5)==0xEFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt256Aufmt25Dword6)==0xF00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt257Aufmt25Dword7)==0xF04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt258Aufmt25Dword8)==0xF08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt259Aufmt25Dword9)==0xF0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt26Dw0Aufmt26Dword0)==0xF10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt261Aufmt26Dword1)==0xF14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt262Aufmt26Dword2)==0xF18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt263Aufmt26Dword3)==0xF1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt264Aufmt26Dword4)==0xF20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt265Aufmt26Dword5)==0xF24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt266Aufmt26Dword6)==0xF28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt267Aufmt26Dword7)==0xF2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt268Aufmt26Dword8)==0xF30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt269Aufmt26Dword9)==0xF34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt27Dw0Aufmt27Dword0)==0xF38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt271Aufmt27Dword1)==0xF3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt272Aufmt27Dword2)==0xF40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt273Aufmt27Dword3)==0xF44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt274Aufmt27Dword4)==0xF48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt275Aufmt27Dword5)==0xF4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt276Aufmt27Dword6)==0xF50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt277Aufmt27Dword7)==0xF54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt278Aufmt27Dword8)==0xF58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt279Aufmt27Dword9)==0xF5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt28Dw0Aufmt28Dword0)==0xF60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt281Aufmt28Dword1)==0xF64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt282Aufmt28Dword2)==0xF68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt283Aufmt28Dword3)==0xF6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt284Aufmt28Dword4)==0xF70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt285Aufmt28Dword5)==0xF74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt286Aufmt28Dword6)==0xF78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt287Aufmt28Dword7)==0xF7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt288Aufmt28Dword8)==0xF80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt289Aufmt28Dword9)==0xF84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt29Dw0Aufmt29Dword0)==0xF88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt291Aufmt29Dword1)==0xF8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt292Aufmt29Dword2)==0xF90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt293Aufmt29Dword3)==0xF94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt294Aufmt29Dword4)==0xF98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt295Aufmt29Dword5)==0xF9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt296Aufmt29Dword6)==0xFA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt297Aufmt29Dword7)==0xFA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt298Aufmt29Dword8)==0xFA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt299Aufmt29Dword9)==0xFAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt30Dw0Aufmt30Dword0)==0xFB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt301Aufmt30Dword1)==0xFB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt302Aufmt30Dword2)==0xFB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt303Aufmt30Dword3)==0xFBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt304Aufmt30Dword4)==0xFC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt305Aufmt30Dword5)==0xFC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt306Aufmt30Dword6)==0xFC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt307Aufmt30Dword7)==0xFCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt308Aufmt30Dword8)==0xFD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt309Aufmt30Dword9)==0xFD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt31Dw0Aufmt31Dword0)==0xFD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt311Aufmt31Dword1)==0xFDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt312Aufmt31Dword2)==0xFE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt313Aufmt31Dword3)==0xFE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt314Aufmt31Dword4)==0xFE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt315Aufmt31Dword5)==0xFEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt316Aufmt31Dword6)==0xFF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt317Aufmt31Dword7)==0xFF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt318Aufmt31Dword8)==0xFF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAufmt319Aufmt31Dword9)==0xFFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCfgRegister)==0x1000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister0EcuDecDrtCmdEtry0)==0x1004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister1EcuDecDrtCmdEtry1)==0x1008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister2EcuDecDrtCmdEtry2)==0x100C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister3EcuDecDrtCmdEtry3)==0x1010,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister4EcuDecDrtCmdEtry4)==0x1014,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister5EcuDecDrtCmdEtry5)==0x1018,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister6EcuDecDrtCmdEtry6)==0x101C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryCommandRegister7EcuDecDrtCmdEtry7)==0x1020,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister0EcuDecDrtSttEtry0)==0x1024,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister1EcuDecDrtSttEtry1)==0x1028,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister2EcuDecDrtSttEtry2)==0x102C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister3EcuDecDrtSttEtry3)==0x1030,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister4EcuDecDrtSttEtry4)==0x1034,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister5EcuDecDrtSttEtry5)==0x1038,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister6EcuDecDrtSttEtry6)==0x103C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryStatusRegister7EcuDecDrtSttEtry7)==0x1040,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,cwmExternalMemoryRegisterLEcuRrtDremBaddrCwmL)==0x1044,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,cwmExternalMemoryRegisterH)==0x1048,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,bimExternalMemoryRegisterLEcuRrtDremBaddrBimL)==0x104C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,bimExternalMemoryRegisterH)==0x1050,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister0)==0x1144,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister1)==0x1148,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister2)==0x114C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister3)==0x1150,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister4)==0x1154,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister5)==0x1158,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister6)==0x115C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister7)==0x1160,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister0)==0x1164,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister1)==0x1168,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister2)==0x116C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister3)==0x1170,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister4)==0x1174,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister5)==0x1178,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister6)==0x117C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister7)==0x1180,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister0)==0x1184,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister1)==0x1188,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister2)==0x118C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister3)==0x1190,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister4)==0x1194,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister5)==0x1198,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister6)==0x119C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister7)==0x11A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable0)==0x1A4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable1)==0x1A50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable2)==0x1A54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable3)==0x1A58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable4)==0x1A5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable5)==0x1A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable6)==0x1A64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable7)==0x1A68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable8)==0x1A6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable9)==0x1A70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable10)==0x1A74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable11)==0x1A78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable12)==0x1A7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable13)==0x1A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable14)==0x1A84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable15)==0x1A88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable16)==0x1A8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable17)==0x1A90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable18)==0x1A94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable19)==0x1A98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable20)==0x1A9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable21)==0x1AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable22)==0x1AA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable23)==0x1AA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable24)==0x1AAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable25)==0x1AB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable26)==0x1AB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable27)==0x1AB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable28)==0x1ABC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable29)==0x1AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable30)==0x1AC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable31)==0x1AC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable32)==0x1ACC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable33)==0x1AD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable34)==0x1AD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable35)==0x1AD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable36)==0x1ADC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable37)==0x1AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable38)==0x1AE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable39)==0x1AE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable40)==0x1AEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable41)==0x1AF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable42)==0x1AF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable43)==0x1AF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable44)==0x1AFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable45)==0x1B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable46)==0x1B04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable47)==0x1B08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable48)==0x1B0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable49)==0x1B10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable50)==0x1B14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable51)==0x1B18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable52)==0x1B1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable53)==0x1B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable54)==0x1B24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable55)==0x1B28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable56)==0x1B2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable57)==0x1B30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable58)==0x1B34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable59)==0x1B38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable60)==0x1B3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable61)==0x1B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable62)==0x1B44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable63)==0x1B48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable64)==0x1B4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable65)==0x1B50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable66)==0x1B54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable67)==0x1B58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable68)==0x1B5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable69)==0x1B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable70)==0x1B64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable71)==0x1B68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable72)==0x1B6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable73)==0x1B70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable74)==0x1B74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable75)==0x1B78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable76)==0x1B7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable77)==0x1B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable78)==0x1B84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable79)==0x1B88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable80)==0x1B8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable81)==0x1B90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable82)==0x1B94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable83)==0x1B98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable84)==0x1B9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable85)==0x1BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable86)==0x1BA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable87)==0x1BA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable88)==0x1BAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable89)==0x1BB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable90)==0x1BB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable91)==0x1BB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable92)==0x1BBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable93)==0x1BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable94)==0x1BC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable95)==0x1BC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable96)==0x1BCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable97)==0x1BD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable98)==0x1BD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable99)==0x1BD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable100)==0x1BDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable101)==0x1BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable102)==0x1BE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable103)==0x1BE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable104)==0x1BEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable105)==0x1BF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable106)==0x1BF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable107)==0x1BF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable108)==0x1BFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable109)==0x1C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable110)==0x1C04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable111)==0x1C08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable112)==0x1C0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable113)==0x1C10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable114)==0x1C14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable115)==0x1C18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable116)==0x1C1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable117)==0x1C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable118)==0x1C24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable119)==0x1C28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable120)==0x1C2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable121)==0x1C30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable122)==0x1C34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable123)==0x1C38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable124)==0x1C3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable125)==0x1C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable126)==0x1C44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable127)==0x1C48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable128)==0x1C4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable129)==0x1C50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable130)==0x1C54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable131)==0x1C58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable132)==0x1C5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable133)==0x1C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable134)==0x1C64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable135)==0x1C68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable136)==0x1C6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable137)==0x1C70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable138)==0x1C74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable139)==0x1C78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable140)==0x1C7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable141)==0x1C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable142)==0x1C84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable143)==0x1C88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable144)==0x1C8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable145)==0x1C90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable146)==0x1C94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable147)==0x1C98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable148)==0x1C9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable149)==0x1CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable150)==0x1CA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable151)==0x1CA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable152)==0x1CAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable153)==0x1CB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable154)==0x1CB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable155)==0x1CB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable156)==0x1CBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable157)==0x1CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable158)==0x1CC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable159)==0x1CC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable160)==0x1CCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable161)==0x1CD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable162)==0x1CD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable163)==0x1CD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable164)==0x1CDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable165)==0x1CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable166)==0x1CE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable167)==0x1CE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable168)==0x1CEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable169)==0x1CF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable170)==0x1CF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable171)==0x1CF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable172)==0x1CFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable173)==0x1D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable174)==0x1D04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable175)==0x1D08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable176)==0x1D0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable177)==0x1D10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable178)==0x1D14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable179)==0x1D18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable180)==0x1D1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable181)==0x1D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable182)==0x1D24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable183)==0x1D28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable184)==0x1D2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable185)==0x1D30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable186)==0x1D34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable187)==0x1D38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable188)==0x1D3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable189)==0x1D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable190)==0x1D44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable191)==0x1D48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable192)==0x1D4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable193)==0x1D50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable194)==0x1D54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable195)==0x1D58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable196)==0x1D5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable197)==0x1D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable198)==0x1D64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable199)==0x1D68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable200)==0x1D6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable201)==0x1D70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable202)==0x1D74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable203)==0x1D78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable204)==0x1D7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable205)==0x1D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable206)==0x1D84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable207)==0x1D88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable208)==0x1D8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable209)==0x1D90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable210)==0x1D94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable211)==0x1D98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable212)==0x1D9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable213)==0x1DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable214)==0x1DA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable215)==0x1DA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable216)==0x1DAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable217)==0x1DB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable218)==0x1DB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable219)==0x1DB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable220)==0x1DBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable221)==0x1DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable222)==0x1DC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable223)==0x1DC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable224)==0x1DCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable225)==0x1DD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable226)==0x1DD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable227)==0x1DD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable228)==0x1DDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable229)==0x1DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable230)==0x1DE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable231)==0x1DE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable232)==0x1DEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable233)==0x1DF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable234)==0x1DF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable235)==0x1DF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable236)==0x1DFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable237)==0x1E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable238)==0x1E04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable239)==0x1E08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable240)==0x1E0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable241)==0x1E10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable242)==0x1E14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable243)==0x1E18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable244)==0x1E1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable245)==0x1E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable246)==0x1E24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable247)==0x1E28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable248)==0x1E2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable249)==0x1E30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable250)==0x1E34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable251)==0x1E38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable252)==0x1E3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable253)==0x1E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable254)==0x1E44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable255)==0x1E48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable256)==0x1E4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable257)==0x1E50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable258)==0x1E54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable259)==0x1E58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable260)==0x1E5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable261)==0x1E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable262)==0x1E64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable263)==0x1E68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable264)==0x1E6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable265)==0x1E70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable266)==0x1E74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable267)==0x1E78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable268)==0x1E7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable269)==0x1E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable270)==0x1E84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable271)==0x1E88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable272)==0x1E8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable273)==0x1E90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable274)==0x1E94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable275)==0x1E98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable276)==0x1E9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable277)==0x1EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable278)==0x1EA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable279)==0x1EA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable280)==0x1EAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable281)==0x1EB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable282)==0x1EB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable283)==0x1EB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable284)==0x1EBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable285)==0x1EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable286)==0x1EC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable287)==0x1EC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable288)==0x1ECC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable289)==0x1ED0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable290)==0x1ED4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable291)==0x1ED8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable292)==0x1EDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable293)==0x1EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable294)==0x1EE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable295)==0x1EE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable296)==0x1EEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable297)==0x1EF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable298)==0x1EF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable299)==0x1EF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable300)==0x1EFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable301)==0x1F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable302)==0x1F04,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable303)==0x1F08,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable304)==0x1F0C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable305)==0x1F10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable306)==0x1F14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable307)==0x1F18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable308)==0x1F1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable309)==0x1F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable310)==0x1F24,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable311)==0x1F28,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable312)==0x1F2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable313)==0x1F30,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable314)==0x1F34,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable315)==0x1F38,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable316)==0x1F3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable317)==0x1F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable318)==0x1F44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable319)==0x1F48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable320)==0x1F4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable321)==0x1F50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable322)==0x1F54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable323)==0x1F58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable324)==0x1F5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable325)==0x1F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable326)==0x1F64,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable327)==0x1F68,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable328)==0x1F6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable329)==0x1F70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable330)==0x1F74,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable331)==0x1F78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable332)==0x1F7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable333)==0x1F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable334)==0x1F84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable335)==0x1F88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable336)==0x1F8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable337)==0x1F90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable338)==0x1F94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable339)==0x1F98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable340)==0x1F9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable341)==0x1FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable342)==0x1FA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable343)==0x1FA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable344)==0x1FAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable345)==0x1FB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable346)==0x1FB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable347)==0x1FB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable348)==0x1FBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable349)==0x1FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable350)==0x1FC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable351)==0x1FC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable352)==0x1FCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable353)==0x1FD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable354)==0x1FD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable355)==0x1FD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable356)==0x1FDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable357)==0x1FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable358)==0x1FE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable359)==0x1FE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable360)==0x1FEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable361)==0x1FF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable362)==0x1FF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable363)==0x1FF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable364)==0x1FFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable365)==0x2000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable366)==0x2004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable367)==0x2008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable368)==0x200C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable369)==0x2010,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable370)==0x2014,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable371)==0x2018,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable372)==0x201C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable373)==0x2020,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable374)==0x2024,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable375)==0x2028,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable376)==0x202C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable377)==0x2030,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable378)==0x2034,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable379)==0x2038,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable380)==0x203C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable381)==0x2040,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable382)==0x2044,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable383)==0x2048,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable384)==0x204C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable385)==0x2050,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable386)==0x2054,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable387)==0x2058,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable388)==0x205C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable389)==0x2060,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable390)==0x2064,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable391)==0x2068,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable392)==0x206C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable393)==0x2070,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable394)==0x2074,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable395)==0x2078,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable396)==0x207C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable397)==0x2080,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable398)==0x2084,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable399)==0x2088,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable400)==0x208C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable401)==0x2090,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable402)==0x2094,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable403)==0x2098,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable404)==0x209C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable405)==0x20A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable406)==0x20A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable407)==0x20A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable408)==0x20AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable409)==0x20B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable410)==0x20B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable411)==0x20B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable412)==0x20BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable413)==0x20C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable414)==0x20C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable415)==0x20C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable416)==0x20CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable417)==0x20D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable418)==0x20D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable419)==0x20D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable420)==0x20DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable421)==0x20E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable422)==0x20E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable423)==0x20E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable424)==0x20EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable425)==0x20F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable426)==0x20F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable427)==0x20F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable428)==0x20FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable429)==0x2100,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable430)==0x2104,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable431)==0x2108,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable432)==0x210C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable433)==0x2110,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable434)==0x2114,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable435)==0x2118,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable436)==0x211C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable437)==0x2120,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable438)==0x2124,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable439)==0x2128,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable440)==0x212C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable441)==0x2130,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable442)==0x2134,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable443)==0x2138,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable444)==0x213C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable445)==0x2140,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable446)==0x2144,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable447)==0x2148,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable448)==0x214C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable449)==0x2150,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable450)==0x2154,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable451)==0x2158,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable452)==0x215C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable453)==0x2160,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable454)==0x2164,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable455)==0x2168,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable456)==0x216C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable457)==0x2170,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable458)==0x2174,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable459)==0x2178,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable460)==0x217C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable461)==0x2180,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable462)==0x2184,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable463)==0x2188,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable464)==0x218C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable465)==0x2190,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable466)==0x2194,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable467)==0x2198,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable468)==0x219C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable469)==0x21A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable470)==0x21A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable471)==0x21A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable472)==0x21AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable473)==0x21B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable474)==0x21B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable475)==0x21B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable476)==0x21BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable477)==0x21C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable478)==0x21C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable479)==0x21C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable480)==0x21CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable481)==0x21D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable482)==0x21D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable483)==0x21D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable484)==0x21DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable485)==0x21E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable486)==0x21E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable487)==0x21E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable488)==0x21EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable489)==0x21F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable490)==0x21F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable491)==0x21F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable492)==0x21FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable493)==0x2200,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable494)==0x2204,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable495)==0x2208,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable496)==0x220C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable497)==0x2210,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable498)==0x2214,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable499)==0x2218,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable500)==0x221C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable501)==0x2220,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable502)==0x2224,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable503)==0x2228,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable504)==0x222C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable505)==0x2230,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable506)==0x2234,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable507)==0x2238,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable508)==0x223C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable509)==0x2240,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable510)==0x2244,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable511)==0x2248,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable0EcuDecDrtDecSttDw0)==0x224C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable1EcuDecDrtDecSttDw1)==0x2250,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable2EcuDecDrtDecSttDw2)==0x2254,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable3EcuDecDrtDecSttDw3)==0x2258,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable4EcuDecDrtDecSttDw4)==0x225C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable5EcuDecDrtDecSttDw5)==0x2260,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable6EcuDecDrtDecSttDw6)==0x2264,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable7EcuDecDrtDecSttDw7)==0x2268,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable8EcuDecDrtDecSttDw8)==0x226C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable9EcuDecDrtDecSttDw9)==0x2270,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable10EcuDecDrtDecSttDw10)==0x2274,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable11EcuDecDrtDecSttDw11)==0x2278,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable12EcuDecDrtDecSttDw12)==0x227C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable13EcuDecDrtDecSttDw13)==0x2280,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable14EcuDecDrtDecSttDw14)==0x2284,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable15EcuDecDrtDecSttDw15)==0x2288,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable16EcuDecDrtDecSttDw16)==0x228C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable17EcuDecDrtDecSttDw17)==0x2290,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable18EcuDecDrtDecSttDw18)==0x2294,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable19EcuDecDrtDecSttDw19)==0x2298,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable20EcuDecDrtDecSttDw20)==0x229C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable21EcuDecDrtDecSttDw21)==0x22A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable22EcuDecDrtDecSttDw22)==0x22A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable23EcuDecDrtDecSttDw23)==0x22A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable24EcuDecDrtDecSttDw24)==0x22AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable25EcuDecDrtDecSttDw25)==0x22B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable26EcuDecDrtDecSttDw26)==0x22B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable27EcuDecDrtDecSttDw27)==0x22B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable28EcuDecDrtDecSttDw28)==0x22BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable29EcuDecDrtDecSttDw29)==0x22C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable30EcuDecDrtDecSttDw30)==0x22C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable31EcuDecDrtDecSttDw31)==0x22C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable32EcuDecDrtDecSttDw32)==0x22CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable33EcuDecDrtDecSttDw33)==0x22D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable34EcuDecDrtDecSttDw34)==0x22D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable35EcuDecDrtDecSttDw35)==0x22D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable36EcuDecDrtDecSttDw36)==0x22DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable37EcuDecDrtDecSttDw37)==0x22E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable38EcuDecDrtDecSttDw38)==0x22E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable39EcuDecDrtDecSttDw39)==0x22E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable40EcuDecDrtDecSttDw40)==0x22EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable41EcuDecDrtDecSttDw41)==0x22F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable42EcuDecDrtDecSttDw42)==0x22F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable43EcuDecDrtDecSttDw43)==0x22F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable44EcuDecDrtDecSttDw44)==0x22FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable45EcuDecDrtDecSttDw45)==0x2300,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable46EcuDecDrtDecSttDw46)==0x2304,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable47EcuDecDrtDecSttDw47)==0x2308,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable48EcuDecDrtDecSttDw48)==0x230C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable49EcuDecDrtDecSttDw49)==0x2310,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable50EcuDecDrtDecSttDw50)==0x2314,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable51EcuDecDrtDecSttDw51)==0x2318,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable52EcuDecDrtDecSttDw52)==0x231C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable53EcuDecDrtDecSttDw53)==0x2320,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable54EcuDecDrtDecSttDw54)==0x2324,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable55EcuDecDrtDecSttDw55)==0x2328,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable56EcuDecDrtDecSttDw56)==0x232C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable57EcuDecDrtDecSttDw57)==0x2330,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable58EcuDecDrtDecSttDw58)==0x2334,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable59EcuDecDrtDecSttDw59)==0x2338,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable60EcuDecDrtDecSttDw60)==0x233C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable61EcuDecDrtDecSttDw61)==0x2340,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable62EcuDecDrtDecSttDw62)==0x2344,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryDecStatusTable63EcuDecDrtDecSttDw63)==0x2348,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,readRetryExternalMemoryPartitionSize)==0x234C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuScsLutCpuAccCtrl)==0x3000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,scramblerSeedMemoryControl1ScrLutCpuAccDin)==0x3004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,scramblerSeedMemoryControl2ScrLutCpuAccDout)==0x3008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuMemCtrl)==0x8FFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTopCtrl)==0x9000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCtrl)==0x9004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfStt)==0x9008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTrpCfgSel)==0x9010,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCfg)==0x9020,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Ecu_t rEcu; ///< 0x17300000
extern volatile Ecu_t rEcuFpp; ///< 0xF7300000
