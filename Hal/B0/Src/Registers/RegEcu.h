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
//! @brief ecu_reg Registers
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
        uint32_t ECU_AXI_CW_ID               :4;      ///<BIT [3:0] ecu_axi_cw_id
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t ECU_AXI_CW_LEN              :8;      ///<BIT [15:8] ecu_axi_cw_len
        uint32_t ECU_AXI_CW_LOCK             :2;      ///<BIT [17:16] ecu_axi_cw_lock
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_AXI_WR_BUFFERABLE       :1;      ///<BIT [19] ecu_axi_wr_bufferable
        uint32_t ECU_AXI_CW_PROT             :3;      ///<BIT [22:20] ecu_axi_cw_prot
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_AXI_CW_MAXRSP           :5;      ///<BIT [28:24] ecu_axi_cw_maxrsp
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiCfg1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_CMD_ETRY_0 :1;      ///<BIT [0] ecu_dec_drt_hist_cmd_etry_0
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryHistogramCommandRegister0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t ECU_HWLL_AXI_CW_LEN         :8;      ///<BIT [15:8] ecu_hwll_axi_cw_len
        uint32_t ECU_HWLL_AXI_CW_LOCK        :2;      ///<BIT [17:16] ecu_hwll_axi_cw_lock
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_HWLL_AXI_WR_BUFFERABLE  :1;      ///<BIT [19] ecu_hwll_axi_wr_bufferable
        uint32_t ECU_HWLL_AXI_CW_PROT        :3;      ///<BIT [22:20] ecu_hwll_axi_cw_prot
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_HWLL_AXI_CW_MAXRSP      :5;      ///<BIT [28:24] ecu_hwll_axi_cw_maxrsp
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiReadCfg5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ETC_AIC_TBL_0           :3;      ///<BIT [2:0] ecu_etc_aic_tbl_0
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t ECU_ETC_AIC_TBL_1           :3;      ///<BIT [6:4] ecu_etc_aic_tbl_1
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_ETC_AIC_TBL_2           :3;      ///<BIT [10:8] ecu_etc_aic_tbl_2
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t ECU_ETC_AIC_TBL_3           :3;      ///<BIT [14:12] ecu_etc_aic_tbl_3
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_ETC_AIC_TBL_4           :3;      ///<BIT [18:16] ecu_etc_aic_tbl_4
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t ECU_ETC_AIC_TBL_5           :3;      ///<BIT [22:20] ecu_etc_aic_tbl_5
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_ETC_AIC_TBL_6           :3;      ///<BIT [26:24] ecu_etc_aic_tbl_6
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t ECU_ETC_AIC_TBL_7           :3;      ///<BIT [30:28] ecu_etc_aic_tbl_7
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuEtcAicTbl07_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_DATA_ETRY_0 :15;     ///<BIT [14:0] ecu_dec_drt_hist_data_etry_0
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DeepRetryHistogramDataRegister0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_HIST_STT_ETRY_0 :2;      ///<BIT [1:0] ecu_dec_drt_hist_stt_etry_0
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} DeepRetryHistogramStatusRegister0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_SOL_THR_0           :11;     ///<BIT [10:0] ecu_dec_sol_thr_0
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t ECU_DEC_SOL_THR_1           :11;     ///<BIT [26:16] ecu_dec_sol_thr_1
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} EcuDecSolThrP0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_LLR_LUT_DW_0    :5;      ///<BIT [4:0] ecu_dec_drt_llr_lut_dw_0
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] rsvd_5_31
    } b;
} DeepRetryLlrLookupTable0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_PARITY_LEN_0        :9;      ///<BIT [8:0] ecu_itr_parity_len_0
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t ECU_ITR_PARITY_LEN_1        :9;      ///<BIT [24:16] ecu_itr_parity_len_1
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} LdpcCode01ParityLength_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DAB_AXI_CW_ID           :4;      ///<BIT [3:0] ecu_dab_axi_cw_id
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t ECU_DAB_AXI_CW_LEN          :8;      ///<BIT [15:8] ecu_dab_axi_cw_len
        uint32_t ECU_DAB_AXI_CW_LOCK         :2;      ///<BIT [17:16] ecu_dab_axi_cw_lock
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t ECU_DAB_AXI_WR_BUFFERABLE   :1;      ///<BIT [19] ecu_dab_axi_wr_bufferable
        uint32_t ECU_DAB_AXI_CW_PROT         :3;      ///<BIT [22:20] ecu_dab_axi_cw_prot
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DAB_AXI_CW_MAXRSP       :5;      ///<BIT [28:24] ecu_dab_axi_cw_maxrsp
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiReadCfg3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_CW_LEN_0            :12;     ///<BIT [11:0] ecu_itr_cw_len_0
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t ECU_ITR_CW_LEN_1            :12;     ///<BIT [27:16] ecu_itr_cw_len_1
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} LdpcCode01CodewordLength_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_17                   :18;     ///<BIT [17:0] rsvd_0_17
        uint32_t ECU_META_AUX_RCVR           :1;      ///<BIT [18] ecu_meta_aux_rcvr
        uint32_t EP_ERR_EN                   :1;      ///<BIT [19] EP_ERR_EN
        uint32_t EOL_ERR_EN                  :1;      ///<BIT [20] EOL_ERR_EN
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} EcuDecCfg_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_29                   :30;     ///<BIT [29:0] rsvd_0_29
        uint32_t ECU_ETC_HRN_EN              :1;      ///<BIT [30] ecu_etc_hrn_en
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuControlAndCfg2_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ETC_FAIRNESS_AU_BDG     :2;      ///<BIT [1:0] ecu_etc_fairness_au_bdg
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} EcuControlAndCfg3_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t ECU_SCR_SEED_MAP_SEL        :1;      ///<BIT [16] ecu_scr_seed_map_sel
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} EcuControlAndCfg4_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_SEP_MODE_BASE_ADDR_39_32 :8;      ///<BIT [7:0] ecu_sep_mode_base_addr_39_32
        uint32_t ECU_SEP_MODE_SCALE_FACTOR   :2;      ///<BIT [9:8] ecu_sep_mode_scale_factor
        uint32_t RSVD_10                     :1;      ///<BIT [10] rsvd_10
        uint32_t ECU_SEP_MODE_STEP_SIZE      :5;      ///<BIT [15:11] ecu_sep_mode_step_size
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} EcuSepModeCfg2_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_REG_SSD_ERR_BASE_ADDR_39_32 :8;      ///<BIT [7:0] ecu_reg_ssd_err_base_addr_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuSsdErrBaseAddr3932_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_EN                 :1;      ///<BIT [0] ecu_raid_en
        uint32_t RSVD_1_4                    :4;      ///<BIT [4:1] rsvd_1_4
        uint32_t ECU_RAID_CFG                :4;      ///<BIT [8:5] ecu_raid_cfg
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} EcuRaidControlAndStatus0_t;

/// @brief 0xD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_INT_BUF_NUM_SLOT   :9;      ///<BIT [8:0] ecu_raid_int_buf_num_slot
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t ECU_RAID_EXT_BUF_NUM_SLOT   :12;     ///<BIT [27:16] ecu_raid_ext_buf_num_slot
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} EcuRaidBufferCfg1_t;

/// @brief 0xD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] rsvd_0_11
        uint32_t ECU_RAID_BUF_SLOT_SIZE      :14;     ///<BIT [25:12] ecu_raid_buf_slot_size
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} EcuRaidBufferCfg2_t;

/// @brief 0xE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_EXT_BUF_BADDR_39_32 :8;      ///<BIT [7:0] ecu_raid_ext_buf_baddr_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuRaidBufferCfg4_t;

/// @brief 0x150
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t ECU_HWLL_ABORT_ON_DEC_ERR   :1;      ///<BIT [7] ecu_hwll_abort_on_dec_err
        uint32_t RSVD_8_21                   :14;     ///<BIT [21:8] rsvd_8_21
        uint32_t ECU_HWLL_ERROR_AVT_PTR      :7;      ///<BIT [28:22] ecu_hwll_error_avt_ptr
        uint32_t ECU_HWLL_PRE_FETCH_Q_EMPTY  :1;      ///<BIT [29] ecu_hwll_pre_fetch_q_empty
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} HwRrdControlReg_t;

/// @brief 0x154
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_HWLL_ERROR_CMD_ID_SAVED :1;      ///<BIT [0] ecu_hwll_error_cmd_id_saved
        uint32_t ECU_HWLL_ERROR_CMD_ID       :9;      ///<BIT [9:1] ecu_hwll_error_cmd_id
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t ECU_HWLL_CLEAN_CMD_ID       :9;      ///<BIT [24:16] ecu_hwll_clean_cmd_id
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} HwllErrorStatus1_t;

/// @brief 0x158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_HWLL_FETCH_ENABLE       :1;      ///<BIT [0] ecu_hwll_fetch_enable
        uint32_t ECU_HWLL_FETCH_RESET        :1;      ///<BIT [1] ecu_hwll_fetch_reset
        uint32_t ECU_HWLL_PENDING_CLEAR      :1;      ///<BIT [2] ecu_hwll_pending_clear
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} HwllFetchControlSignals_t;

/// @brief 0x200
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_AXI0_ID_ERR_INT         :1;      ///<BIT [0] ecu_axi0_id_err_int
        uint32_t ECU_AXI0_PAR_ERR_INT        :1;      ///<BIT [1] ecu_axi0_par_err_int
        uint32_t ECU_AXI0_RD_RESP_ERR_INT    :1;      ///<BIT [2] ecu_axi0_rd_resp_err_int
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t ECU_AXI0_RD_BLEN_ERR_INT    :1;      ///<BIT [4] ecu_axi0_rd_blen_err_int
        uint32_t ECU_AXI0_WR_RESP_ERR_INT    :1;      ///<BIT [5] ecu_axi0_wr_resp_err_int
        uint32_t RSVD_6                      :1;      ///<BIT [6] rsvd_6
        uint32_t ECU_AXI0_WR_ID_ERR_INT      :1;      ///<BIT [7] ecu_axi0_wr_id_err_int
        uint32_t ECU_AXI1_RD_ID_ERR_INT      :1;      ///<BIT [8] ecu_axi1_rd_id_err_int
        uint32_t ECU_AXI1_RD_PAR_ERR_INT     :1;      ///<BIT [9] ecu_axi1_rd_par_err_int
        uint32_t ECU_AXI1_RD_SLAVE_ERR_INT   :1;      ///<BIT [10] ecu_axi1_rd_slave_err_int
        uint32_t ECU_AXI1_RD_DECODE_ERR_INT  :1;      ///<BIT [11] ecu_axi1_rd_decode_err_int
        uint32_t ECU_AXI1_RD_BLEN_ERR_INT    :1;      ///<BIT [12] ecu_axi1_rd_blen_err_int
        uint32_t ECU_AXI1_WR_SLAVE_ERR_INT   :1;      ///<BIT [13] ecu_axi1_wr_slave_err_int
        uint32_t ECU_AXI1_WR_DECODE_ERR_INT  :1;      ///<BIT [14] ecu_axi1_wr_decode_err_int
        uint32_t ECU_AXI1_WR_ID_ERR_INT      :1;      ///<BIT [15] ecu_axi1_wr_id_err_int
        uint32_t ECU_AXI2_RD_ID_ERR_INT      :1;      ///<BIT [16] ecu_axi2_rd_id_err_int
        uint32_t ECU_AXI2_RD_PAR_ERR_INT     :1;      ///<BIT [17] ecu_axi2_rd_par_err_int
        uint32_t ECU_AXI2_RD_SLAVE_ERR_INT   :1;      ///<BIT [18] ecu_axi2_rd_slave_err_int
        uint32_t ECU_AXI2_RD_DECODE_ERR_INT  :1;      ///<BIT [19] ecu_axi2_rd_decode_err_int
        uint32_t ECU_AXI2_RD_BLEN_ERR_INT    :1;      ///<BIT [20] ecu_axi2_rd_blen_err_int
        uint32_t ECU_AXI2_WR_SLAVE_ERR_INT   :1;      ///<BIT [21] ecu_axi2_wr_slave_err_int
        uint32_t ECU_AXI2_WR_DECODE_ERR_INT  :1;      ///<BIT [22] ecu_axi2_wr_decode_err_int
        uint32_t ECU_AXI2_WR_ID_ERR_INT      :1;      ///<BIT [23] ecu_axi2_wr_id_err_int
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} EcuAxiIntr1_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RAID_SWAP_CTRL_ERR_INT  :1;      ///<BIT [0] ecu_raid_swap_ctrl_err_int
        uint32_t ECU_ENC_ECU_LL_DPP_ERR_INT  :1;      ///<BIT [1] ecu_enc_ecu_ll_dpp_err_int
        uint32_t ECU_ENC_LL_ERR_INT          :1;      ///<BIT [2] ecu_enc_ll_err_int
        uint32_t ECU_ENC_AU_ID_DPP_ERR_INT   :1;      ///<BIT [3] ecu_enc_au_id_dpp_err_int
        uint32_t ECU_DEC_CMEM_ERR_INT        :4;      ///<BIT [7:4] ecu_dec_cmem_err_int
        uint32_t ECU_DEC_ECU_LL_DPP_ERR_INT  :1;      ///<BIT [8] ecu_dec_ecu_ll_dpp_err_int
        uint32_t ECU_DEC_LL_ERR_INT          :1;      ///<BIT [9] ecu_dec_ll_err_int
        uint32_t ECU_DEC_AU_ID_DPP_ERR_INT   :1;      ///<BIT [10] ecu_dec_au_id_dpp_err_int
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} EcuAxiIntr2_t;

/// @brief 0x220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_MPECC_ERR_HOST_INDEX :6;      ///<BIT [5:0] ecu_enc_mpecc_err_host_index
        uint32_t ECU_ENC_MPECC_ERR_MORE_THAN_1 :1;      ///<BIT [6] ecu_enc_mpecc_err_more_than_1
        uint32_t RSVD_7_30                   :24;     ///<BIT [30:7] rsvd_7_30
        uint32_t ECU_ENC_MPECC_ERR_DATA_TYPE :1;      ///<BIT [31] ecu_enc_mpecc_err_data_type
    } b;
} MpeccStatus0_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_SCR_DPP_ERR_INJ     :1;      ///<BIT [0] ecu_enc_scr_dpp_err_inj
        uint32_t ECU_ENC_MCRC_DPP_ERR_INJ    :1;      ///<BIT [1] ecu_enc_mcrc_dpp_err_inj
        uint32_t ECU_DEC_SCR_DPP_ERR_INJ     :1;      ///<BIT [2] ecu_dec_scr_dpp_err_inj
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuScrMcrcDppErrInj_t;

/// @brief 0x80C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_DEC_CONFIG_RD_SEL   :3;      ///<BIT [2:0] ecu_itr_dec_config_rd_sel
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t ECU_ITR_DEC_CONFIG_CODESEL_0 :1;      ///<BIT [8] ecu_itr_dec_config_codesel_0
        uint32_t ECU_ITR_DEC_CONFIG_RD_WRB   :1;      ///<BIT [9] ecu_itr_dec_config_rd_wrb
        uint32_t ECU_ITR_DEC_CONFIG_MODE_ON  :1;      ///<BIT [10] ecu_itr_dec_config_mode_on
        uint32_t ECU_ITR_DEC_CONFIG_RDY      :1;      ///<BIT [11] ecu_itr_dec_config_rdy
        uint32_t ECU_ITR_DEC_CONFIG_CODESEL_1 :1;      ///<BIT [12] ecu_itr_dec_config_codesel_1
        uint32_t RSVD_13_14                  :2;      ///<BIT [14:13] rsvd_13_14
        uint32_t ECU_ITR_DEC_CONFIG_INIT     :1;      ///<BIT [15] ecu_itr_dec_config_init
        uint32_t RSVD_16                     :1;      ///<BIT [16] rsvd_16
        uint32_t ECU_ITR_DEC_CFG_CRC_ERROR   :1;      ///<BIT [17] ecu_itr_dec_cfg_crc_error
        uint32_t ECU_ITR_DEC_CFG_AXI_ERROR   :1;      ///<BIT [18] ecu_itr_dec_cfg_axi_error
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
        uint32_t ECU_ITR_ENC_CONFIG_CODESEL_0 :1;      ///<BIT [8] ecu_itr_enc_config_codesel_0
        uint32_t ECU_ITR_ENC_CONFIG_RD_WRB   :1;      ///<BIT [9] ecu_itr_enc_config_rd_wrb
        uint32_t ECU_ITR_ENC_CONFIG_MODE_ON  :1;      ///<BIT [10] ecu_itr_enc_config_mode_on
        uint32_t ECU_ITR_ENC_CONFIG_RDY      :1;      ///<BIT [11] ecu_itr_enc_config_rdy
        uint32_t ECU_ITR_ENC_CONFIG_CODESEL_1 :1;      ///<BIT [12] ecu_itr_enc_config_codesel_1
        uint32_t RSVD_13                     :1;      ///<BIT [13] rsvd_13
        uint32_t ECU_ITR_ENC_CONFIG_BUSY     :1;      ///<BIT [14] ecu_itr_enc_config_busy
        uint32_t ECU_ITR_ENC_CONFIG_INIT     :1;      ///<BIT [15] ecu_itr_enc_config_init
        uint32_t ECU_ITR_ENC_CFG_CRC_ERROR   :1;      ///<BIT [16] ecu_itr_enc_cfg_crc_error
        uint32_t ECU_ITR_ENC_CFG_OVERFLOW_ERROR :1;      ///<BIT [17] ecu_itr_enc_cfg_overflow_error
        uint32_t ECU_ITR_ENC_CFG_AXI_ERROR   :1;      ///<BIT [18] ecu_itr_enc_cfg_axi_error
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} EcuSchDnlEncAcc_t;

/// @brief 0x830
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_IDEC_CPA_TGT_ITER   :4;      ///<BIT [3:0] ecu_dec_idec_cpa_tgt_iter
        uint32_t ECU_DEC_IDEC_CPA_OFFSET     :5;      ///<BIT [8:4] ecu_dec_idec_cpa_offset
        uint32_t ECU_DEC_IDEC_CFG_CPA_EN     :1;      ///<BIT [9] ecu_dec_idec_cfg_cpa_en
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t ECU_ITR_IDEC_ERR_CNT_W_PAR  :1;      ///<BIT [12] ecu_itr_idec_err_cnt_w_par
        uint32_t ECU_ITR_IDEC_KEEP_PAR_1BIT  :1;      ///<BIT [13] ecu_itr_idec_keep_par_1bit
        uint32_t ECU_ITR_IDEC_KEEP_PAR_2BIT  :1;      ///<BIT [14] ecu_itr_idec_keep_par_2bit
        uint32_t ECU_DEC_IDEC_DBG_HALT_SEL   :1;      ///<BIT [15] ecu_dec_idec_dbg_halt_sel
        uint32_t ECU_DEC_IDEC_DBG_CORE_EN    :4;      ///<BIT [19:16] ecu_dec_idec_dbg_core_en
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} IdecGlobalConfig0_t;

/// @brief 0x8C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ITR_RDEC_ERR_CNT_W_PAR      :1;      ///<BIT [0] itr_rdec_err_cnt_w_par
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t ECU_DEC_RDEC_CFG_FRT_EAT_EN :1;      ///<BIT [8] ecu_dec_rdec_cfg_frt_eat_en
        uint32_t ECU_DEC_RDEC_CFG_DRT_EAT_EN :1;      ///<BIT [9] ecu_dec_rdec_cfg_drt_eat_en
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t ECU_DEC_RDEC_LLR_LUT_DW0    :5;      ///<BIT [20:16] ecu_dec_rdec_llr_lut_dw0
        uint32_t ECU_DEC_RDEC_LLR_LUT_DW1    :5;      ///<BIT [25:21] ecu_dec_rdec_llr_lut_dw1
        uint32_t RSVD_26_29                  :4;      ///<BIT [29:26] rsvd_26_29
        uint32_t ECU_DEC_RDEC_DBG_CORE_EN    :2;      ///<BIT [31:30] ecu_dec_rdec_dbg_core_en
    } b;
} RdecGlobalConfig0_t;

/// @brief 0x8C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_RRD_LLR_LUT_DW3     :5;      ///<BIT [4:0] ecu_dec_rrd_llr_lut_dw3
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t ECU_DEC_RRD_LLR_LUT_DW2     :5;      ///<BIT [12:8] ecu_dec_rrd_llr_lut_dw2
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t ECU_DEC_RRD_LLR_LUT_DW1     :5;      ///<BIT [20:16] ecu_dec_rrd_llr_lut_dw1
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t ECU_DEC_RRD_LLR_LUT_DW0     :5;      ///<BIT [28:24] ecu_dec_rrd_llr_lut_dw0
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} RdecGlobalConfig1_t;

/// @brief 0x8C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_RDEC_Q_SCALE_B_DRT  :8;      ///<BIT [7:0] ecu_dec_rdec_q_scale_b_drt
        uint32_t ECU_DEC_RDEC_Q_SCALE_A_DRT  :4;      ///<BIT [11:8] ecu_dec_rdec_q_scale_a_drt
        uint32_t ECU_DEC_RDEC_Q_SCALE_B_RGL  :8;      ///<BIT [19:12] ecu_dec_rdec_q_scale_b_rgl
        uint32_t ECU_DEC_RDEC_Q_SCALE_A_RGL  :4;      ///<BIT [23:20] ecu_dec_rdec_q_scale_a_rgl
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} RdecGlobalConfig2_t;

/// @brief 0x910
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ENC_STAGE1_DBG_CORE_EN  :3;      ///<BIT [2:0] ecu_enc_stage1_dbg_core_en
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuEncCfg_t;

/// @brief 0x984
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_ITR_SCHEDULER_CFG_MODE  :2;      ///<BIT [1:0] ecu_itr_scheduler_cfg_mode
        uint32_t ECU_ITR_SCHEDULER_CFG_CODE_SEL :1;      ///<BIT [2] ecu_itr_scheduler_cfg_code_sel
        uint32_t ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL :1;      ///<BIT [3] ecu_itr_scheduler_cfg_dec_enc_sel
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] rsvd_4_15
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_SZ :16;     ///<BIT [31:16] ecu_ec_core_code_from_axi_sz
    } b;
} EcuSchDnlCfg_t;

/// @brief 0x988
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_SCH_DNL_DEC_ROM_CODE_SIZE :13;     ///<BIT [12:0] ecu_sch_dnl_dec_rom_code_size
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t ECU_SCH_DNL_ENC_ROM_CODE_SIZE :13;     ///<BIT [28:16] ecu_sch_dnl_enc_rom_code_size
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuSchDnlRomCodeSize_t;

/// @brief 0x990
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_15_0 :16;     ///<BIT [15:0] ecu_ec_core_code_from_axi_addr_15_0
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_31_16 :16;     ///<BIT [31:16] ecu_ec_core_code_from_axi_addr_31_16
    } b;
} EcuSchDnlExtCodeBaddr310_t;

/// @brief 0x994
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_0 :7;      ///<BIT [6:0] ecu_dec_max_num_iter_idec_1b_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_1 :7;      ///<BIT [14:8] ecu_dec_max_num_iter_idec_1b_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_2 :7;      ///<BIT [22:16] ecu_dec_max_num_iter_idec_1b_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_IDEC_1B_3 :7;      ///<BIT [30:24] ecu_dec_max_num_iter_idec_1b_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterIdec1b_t;

/// @brief 0x99C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_0 :7;      ///<BIT [6:0] ecu_dec_max_num_iter_rdec_frt_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_1 :7;      ///<BIT [14:8] ecu_dec_max_num_iter_rdec_frt_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_2 :7;      ///<BIT [22:16] ecu_dec_max_num_iter_rdec_frt_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_FRT_3 :7;      ///<BIT [30:24] ecu_dec_max_num_iter_rdec_frt_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterRdecFrt_t;

/// @brief 0x9A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_0 :7;      ///<BIT [6:0] ecu_dec_max_num_iter_rdec_drt_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_1 :7;      ///<BIT [14:8] ecu_dec_max_num_iter_rdec_drt_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_2 :7;      ///<BIT [22:16] ecu_dec_max_num_iter_rdec_drt_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t ECU_DEC_MAX_NUM_ITER_RDEC_DRT_3 :7;      ///<BIT [30:24] ecu_dec_max_num_iter_rdec_drt_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} EcuDecMaxNumIterRdecDrt_t;

/// @brief 0x9A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_EC_CORE_CODE_FROM_AXI_ADDR_39_32 :8;      ///<BIT [7:0] ecu_ec_core_code_from_axi_addr_39_32
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} EcuSchDnlExtCodeBaddr3932_t;

/// @brief 0x1000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_DEC_DRT_CFG             :1;      ///<BIT [0] ecu_dec_drt_cfg
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} DeepRetryCfgRegister_t;

/// @brief 0x1048
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RRT_DREM_BADDR_CWM_H    :8;      ///<BIT [7:0] ecu_rrt_drem_baddr_cwm_h
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CwmExternalMemoryRegisterH_t;

/// @brief 0x1050
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RRT_DREM_BADDR_BIM_H    :8;      ///<BIT [7:0] ecu_rrt_drem_baddr_bim_h
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} BimExternalMemoryRegisterH_t;

/// @brief 0x234C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t ECU_RRT_MAX_CW_SIZE         :16;     ///<BIT [31:16] ecu_rrt_max_cw_size
    } b;
} ReadRetryExternalMemoryPartitionSize_t;

/// @brief 0x3000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCR_LUT_CPU_ACC_ADDR        :8;      ///<BIT [7:0] scr_lut_cpu_acc_addr
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t SCR_LUT_CPU_ACC_EN          :1;      ///<BIT [16] scr_lut_cpu_acc_en
        uint32_t SCR_LUT_CPU_ACC_RD0_WR1     :1;      ///<BIT [17] scr_lut_cpu_acc_rd0_wr1
        uint32_t SCR_LUT_CPU_ACC_ADDR_AUTO_INC :1;      ///<BIT [18] scr_lut_cpu_acc_addr_auto_inc
        uint32_t SCR_LUT_CPU_ACC_ID          :3;      ///<BIT [21:19] scr_lut_cpu_acc_id
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] rsvd_22_31
    } b;
} EcuScsLutCpuAccCtrl_t;

/// @brief 0x8FF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RDEC_SRAM_DPP_ERR_INTR  :1;      ///<BIT [0] ecu_rdec_sram_dpp_err_intr
        uint32_t ECU_RAID_SRAM_DPP_ERR_INTR  :1;      ///<BIT [1] ecu_raid_sram_dpp_err_intr
        uint32_t ECU_ROM_DPP_ERR_INTR        :1;      ///<BIT [2] ecu_rom_dpp_err_intr
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntr_t;

/// @brief 0x8FF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_RDEC_SRAM_DPP_ERR_INTR_MSK :1;      ///<BIT [0] ecu_rdec_sram_dpp_err_intr_msk
        uint32_t ECU_RAID_SRAM_DPP_ERR_INTR_MSK :1;      ///<BIT [1] ecu_raid_sram_dpp_err_intr_msk
        uint32_t ECU_ROM_DPP_ERR_INTR_MSK    :1;      ///<BIT [2] ecu_rom_dpp_err_intr_msk
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntrMsk_t;

/// @brief 0x8FFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_MEM_CTRL                :1;      ///<BIT [0] ecu_mem_ctrl
        uint32_t ECU_MEM_CTRL_IERR           :1;      ///<BIT [1] ecu_mem_ctrl_ierr
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] rsvd_2_31
    } b;
} EcuMemCtrl_t;

/// @brief 0x9000
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_TOP_CTRL_RST            :1;      ///<BIT [0] ecu_top_ctrl_rst
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] rsvd_1_31
    } b;
} EcuTopCtrl_t;

/// @brief 0x9004
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CTRL_AXI_ABT       :1;      ///<BIT [0] ecu_intf_ctrl_axi_abt
        uint32_t ECU_INTF_CTRL_HWL_ABT       :1;      ///<BIT [1] ecu_intf_ctrl_hwl_abt
        uint32_t ECU_INTF_CTRL_HRN_ABT       :1;      ///<BIT [2] ecu_intf_ctrl_hrn_abt
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntfCtrl_t;

/// @brief 0x9008
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CTRL_AXI_ABT_DONE  :1;      ///<BIT [0] ecu_intf_ctrl_axi_abt_done
        uint32_t ECU_INTF_CTRL_HWL_ABT_DONE  :1;      ///<BIT [1] ecu_intf_ctrl_hwl_abt_done
        uint32_t ECU_INTF_CTRL_HRN_ABT_DONE  :1;      ///<BIT [2] ecu_intf_ctrl_hrn_abt_done
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} EcuIntfStt_t;

/// @brief 0x9020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_INTF_CFG_AXI_RD_ERR_DIS :2;      ///<BIT [1:0] ecu_intf_cfg_axi_rd_err_dis
        uint32_t ECU_INTF_CFG_AXI_WR_ERR_DIS :2;      ///<BIT [3:2] ecu_intf_cfg_axi_wr_err_dis
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} EcuIntfCfg_t;

typedef struct
{
    uint8_t rsvd0[4];                                                       // 0x0 : rsvd_0 / rsvd_0
    EcuDecCfg_t ecuDecCfg;                                                  // 0x4 : ECU_DEC_CFG
    EcuControlAndCfg2_t ecuControlAndCfg2;                                  // 0x8 : ECU Control and Configuration 2
    EcuControlAndCfg3_t ecuControlAndCfg3;                                  // 0xC : ECU Control and Configuration 3
    EcuControlAndCfg4_t ecuControlAndCfg4;                                  // 0x10 : ECU Control and Configuration 4
    uint32_t ecuControlAndCfg5EcuScrSeedVal;                                // 0x14 : ECU Control and Configuration 5
    uint32_t ecuControlAndCfg6EcuScrSeedMask;                               // 0x18 : ECU Control and Configuration 6
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    EcuEtcAicTbl07_t ecuEtcAicTbl07[8];                                     // 0x20 : ECU_ETC_AIC_TBL 0_7
    uint32_t mediaMetadataComparisonMask0EcuXfrMmdCompMsk310;               // 0x40 : Media Metadata Comparison Mask 0
    uint32_t mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332;              // 0x44 : Media Metadata Comparison Mask 1
    uint32_t mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564;              // 0x48 : Media Metadata Comparison Mask 2
    uint8_t rsvd4c[36];                                                     // 0x4C : rsvd_4c / rsvd_4c
    EcuAxiCfg1_t ecuAxiCfg1[2];                                             // 0x70 : ECU AXI Configuration 1
    EcuAxiReadCfg3_t ecuAxiReadCfg3[2];                                     // 0x78 : ECU AXI Read Configuration 3
    EcuAxiReadCfg5_t ecuAxiReadCfg5[2];                                     // 0x80 : ECU AXI Read Configuration 5
    uint8_t rsvd88[12];                                                     // 0x88 : rsvd_88 / rsvd_88
    uint32_t ecuSepModeCfg1EcuSepModeBaseAddr310;                           // 0x94 : ECU SEP MODE Configuration 1
    EcuSepModeCfg2_t ecuSepModeCfg2;                                        // 0x98 : ECU SEP MODE Configuration 2
    uint8_t rsvd9c[40];                                                     // 0x9C : rsvd_9c / rsvd_9c
    uint32_t ecuSsdErrBaseAddr310EcuRegSsdErrBaseAddr310;                   // 0xC4 : ECU_REG_SSD_ERR_BASE_ADDR_31_0
    EcuSsdErrBaseAddr3932_t ecuSsdErrBaseAddr3932;                          // 0xC8 : ECU_REG_SSD_ERR_BASE_ADDR_39_32
    uint8_t rsvdCc[4];                                                      // 0xCC : rsvd_cc / rsvd_cc
    EcuRaidControlAndStatus0_t ecuRaidControlAndStatus0;                    // 0xD0 : ECU RAID Control and Status 0
    EcuRaidBufferCfg1_t ecuRaidBufferCfg1;                                  // 0xD4 : ECU RAID Buffer Configuration 1
    EcuRaidBufferCfg2_t ecuRaidBufferCfg2;                                  // 0xD8 : ECU RAID Buffer Configuration 2
    uint32_t ecuRaidBufferCfg3EcuRaidExtBufBaddr310;                        // 0xDC : ECU RAID Buffer Configuration 3
    EcuRaidBufferCfg4_t ecuRaidBufferCfg4;                                  // 0xE0 : ECU RAID Buffer Configuration 4
    uint8_t rsvdE4[108];                                                    // 0xE4 : rsvd_e4 / rsvd_e4
    HwRrdControlReg_t hwRrdControlReg;                                      // 0x150 : HW RRD Control Reg
    HwllErrorStatus1_t hwllErrorStatus1;                                    // 0x154 : HWLL Error Status 1
    HwllFetchControlSignals_t hwllFetchControlSignals;                      // 0x158 : HWLL Fetch Control Signals
    uint8_t rsvd15c[100];                                                   // 0x15C : rsvd_15c / rsvd_15c
    uint32_t n1sAccumulationCounter0EcuXferAccOneCnt0;                      // 0x1C0 : 1s Accumulation Counter 0
    uint32_t n1sAccumulationCounter1EcuXferAccOneCnt1;                      // 0x1C4 : 1s Accumulation Counter 1
    uint32_t n1sAccumulationCounter2EcuXferAccOneCnt2;                      // 0x1C8 : 1s Accumulation Counter 2
    uint32_t n1sAccumulationCounter3EcuXferAccOneCnt3;                      // 0x1CC : 1s Accumulation Counter 3
    uint8_t rsvd1d0[48];                                                    // 0x1D0 : rsvd_1d0 / rsvd_1d0
    EcuAxiIntr1_t ecuAxiIntr1;                                              // 0x200 : ECU AXI Interrupt 1
    EcuAxiIntr2_t ecuAxiIntr2;                                              // 0x204 : ECU AXI Interrupt 2
    uint8_t rsvd208[24];                                                    // 0x208 : rsvd_208 / rsvd_208
    MpeccStatus0_t mpeccStatus0;                                            // 0x220 : MPECC Status 0
    uint8_t rsvd224[220];                                                   // 0x224 : rsvd_224 / rsvd_224
    EcuScrMcrcDppErrInj_t ecuScrMcrcDppErrInj;                              // 0x300 : ECU_SCR_MCRC_DPP_ERR_INJ
    uint8_t rsvd304[1288];                                                  // 0x304 : rsvd_304 / rsvd_304
    EcuSchDnlDecAcc_t ecuSchDnlDecAcc;                                      // 0x80C : ECU_SCH_DNL_DEC_ACC
    EcuSchDnlEncAcc_t ecuSchDnlEncAcc;                                      // 0x810 : ECU_SCH_DNL_ENC_ACC
    uint32_t ecuSchDnlEncDataEcuItrEncConfigRwdataIo;                       // 0x814 : ECU_SCH_DNL_ENC_DATA
    LdpcCode01ParityLength_t ldpcCode01ParityLength;                        // 0x818 : LDPC code 0, 1 parity length
    LdpcCode01CodewordLength_t ldpcCode01CodewordLength;                    // 0x81C : LDPC code 0, 1 codeword length
    uint8_t rsvd820[4];                                                     // 0x820 : rsvd_820 / rsvd_820
    uint32_t ecuSchDnlDecDataEcuItrDecConfigRwdataIo;                       // 0x824 : ECU_SCH_DNL_DEC_DATA
    EcuDecSolThrP0_t ecuDecSolThrP0[2];                                     // 0x828 : ECU_DEC_SOL_THR_P0
    IdecGlobalConfig0_t idecGlobalConfig0;                                  // 0x830 : IDEC global config 0
    uint8_t rsvd834[140];                                                   // 0x834 : rsvd_834 / rsvd_834
    RdecGlobalConfig0_t rdecGlobalConfig0;                                  // 0x8C0 : RDEC global config 0
    RdecGlobalConfig1_t rdecGlobalConfig1;                                  // 0x8C4 : RDEC global config 1
    RdecGlobalConfig2_t rdecGlobalConfig2;                                  // 0x8C8 : RDEC global config 2
    uint8_t rsvd8cc[68];                                                    // 0x8CC : rsvd_8cc / rsvd_8cc
    EcuEncCfg_t ecuEncCfg;                                                  // 0x910 : ECU_ENC_CFG
    uint8_t rsvd914[28];                                                    // 0x914 : rsvd_914 / rsvd_914
    LdpcCode01ParityLength_t ldpcCode23ParityLength;                        // 0x930 : LDPC code 2, 3 parity length
    LdpcCode01CodewordLength_t ldpcCode23CodewordLength;                    // 0x934 : LDPC code 2, 3 codeword length
    uint8_t rsvd938[76];                                                    // 0x938 : rsvd_938 / rsvd_938
    EcuSchDnlCfg_t ecuSchDnlCfg;                                            // 0x984 : ECU_SCH_DNL_CFG
    EcuSchDnlRomCodeSize_t ecuSchDnlRomCodeSize;                            // 0x988 : ECU_SCH_DNL_ROM_CODE_SIZE
    uint8_t rsvd98c[4];                                                     // 0x98C : rsvd_98c / rsvd_98c
    EcuSchDnlExtCodeBaddr310_t ecuSchDnlExtCodeBaddr310;                    // 0x990 : ECU_SCH_DNL_EXT_CODE_BADDR_31_0
    EcuDecMaxNumIterIdec1b_t ecuDecMaxNumIterIdec1b;                        // 0x994 : ECU_DEC_MAX_NUM_ITER_IDEC_1B
    uint8_t rsvd998[4];                                                     // 0x998 : rsvd_998 / rsvd_998
    EcuDecMaxNumIterRdecFrt_t ecuDecMaxNumIterRdecFrt;                      // 0x99C : ECU_DEC_MAX_NUM_ITER_RDEC_FRT
    EcuDecMaxNumIterRdecDrt_t ecuDecMaxNumIterRdecDrt;                      // 0x9A0 : ECU_DEC_MAX_NUM_ITER_RDEC_DRT
    EcuSchDnlExtCodeBaddr3932_t ecuSchDnlExtCodeBaddr3932;                  // 0x9A4 : ECU_SCH_DNL_EXT_CODE_BADDR_39_32
    uint8_t rsvd9a8[344];                                                   // 0x9A8 : rsvd_9a8 / rsvd_9a8
    uint32_t ecuAufmt0Dw0Aufmt0Dword0;                                      // 0xB00 : ECU_AUFMT_0_DW0
    uint32_t ecuAufmt01Aufmt0Dword1;                                        // 0xB04 : ECU_AUFMT_0_1
    uint32_t ecuAufmt02Aufmt0Dword2;                                        // 0xB08 : ECU_AUFMT_0_2
    uint32_t ecuAufmt03Aufmt0Dword3;                                        // 0xB0C : ECU_AUFMT_0_3
    uint32_t ecuAufmt04Aufmt0Dword4;                                        // 0xB10 : ECU_AUFMT_0_4
    uint32_t ecuAufmt05Aufmt0Dword5;                                        // 0xB14 : ECU_AUFMT_0_5
    uint32_t ecuAufmt06Aufmt0Dword6;                                        // 0xB18 : ECU_AUFMT_0_6
    uint32_t ecuAufmt07Aufmt0Dword7;                                        // 0xB1C : ECU_AUFMT_0_7
    uint32_t ecuAufmt08Aufmt0Dword8;                                        // 0xB20 : ECU_AUFMT_0_8
    uint32_t ecuAufmt09Aufmt0Dword9;                                        // 0xB24 : ECU_AUFMT_0_9
    uint32_t ecuAufmt1Dw0Aufmt1Dword0;                                      // 0xB28 : ECU_AUFMT_1_DW0
    uint32_t ecuAufmt11Aufmt1Dword1;                                        // 0xB2C : ECU_AUFMT_1_1
    uint32_t ecuAufmt12Aufmt1Dword2;                                        // 0xB30 : ECU_AUFMT_1_2
    uint32_t ecuAufmt13Aufmt1Dword3;                                        // 0xB34 : ECU_AUFMT_1_3
    uint32_t ecuAufmt14Aufmt1Dword4;                                        // 0xB38 : ECU_AUFMT_1_4
    uint32_t ecuAufmt15Aufmt1Dword5;                                        // 0xB3C : ECU_AUFMT_1_5
    uint32_t ecuAufmt16Aufmt1Dword6;                                        // 0xB40 : ECU_AUFMT_1_6
    uint32_t ecuAufmt17Aufmt1Dword7;                                        // 0xB44 : ECU_AUFMT_1_7
    uint32_t ecuAufmt18Aufmt1Dword8;                                        // 0xB48 : ECU_AUFMT_1_8
    uint32_t ecuAufmt19Aufmt1Dword9;                                        // 0xB4C : ECU_AUFMT_1_9
    uint32_t ecuAufmt2Dw0Aufmt2Dword0;                                      // 0xB50 : ECU_AUFMT_2_DW0
    uint32_t ecuAufmt21Aufmt2Dword1;                                        // 0xB54 : ECU_AUFMT_2_1
    uint32_t ecuAufmt22Aufmt2Dword2;                                        // 0xB58 : ECU_AUFMT_2_2
    uint32_t ecuAufmt23Aufmt2Dword3;                                        // 0xB5C : ECU_AUFMT_2_3
    uint32_t ecuAufmt24Aufmt2Dword4;                                        // 0xB60 : ECU_AUFMT_2_4
    uint32_t ecuAufmt25Aufmt2Dword5;                                        // 0xB64 : ECU_AUFMT_2_5
    uint32_t ecuAufmt26Aufmt2Dword6;                                        // 0xB68 : ECU_AUFMT_2_6
    uint32_t ecuAufmt27Aufmt2Dword7;                                        // 0xB6C : ECU_AUFMT_2_7
    uint32_t ecuAufmt28Aufmt2Dword8;                                        // 0xB70 : ECU_AUFMT_2_8
    uint32_t ecuAufmt29Aufmt2Dword9;                                        // 0xB74 : ECU_AUFMT_2_9
    uint32_t ecuAufmt3Dw0Aufmt3Dword0;                                      // 0xB78 : ECU_AUFMT_3_DW0
    uint32_t ecuAufmt31Aufmt3Dword1;                                        // 0xB7C : ECU_AUFMT_3_1
    uint32_t ecuAufmt32Aufmt3Dword2;                                        // 0xB80 : ECU_AUFMT_3_2
    uint32_t ecuAufmt33Aufmt3Dword3;                                        // 0xB84 : ECU_AUFMT_3_3
    uint32_t ecuAufmt34Aufmt3Dword4;                                        // 0xB88 : ECU_AUFMT_3_4
    uint32_t ecuAufmt35Aufmt3Dword5;                                        // 0xB8C : ECU_AUFMT_3_5
    uint32_t ecuAufmt36Aufmt3Dword6;                                        // 0xB90 : ECU_AUFMT_3_6
    uint32_t ecuAufmt37Aufmt3Dword7;                                        // 0xB94 : ECU_AUFMT_3_7
    uint32_t ecuAufmt38Aufmt3Dword8;                                        // 0xB98 : ECU_AUFMT_3_8
    uint32_t ecuAufmt39Aufmt3Dword9;                                        // 0xB9C : ECU_AUFMT_3_9
    uint32_t ecuAufmt4Dw0Aufmt4Dword0;                                      // 0xBA0 : ECU_AUFMT_4_DW0
    uint32_t ecuAufmt41Aufmt4Dword1;                                        // 0xBA4 : ECU_AUFMT_4_1
    uint32_t ecuAufmt42Aufmt4Dword2;                                        // 0xBA8 : ECU_AUFMT_4_2
    uint32_t ecuAufmt43Aufmt4Dword3;                                        // 0xBAC : ECU_AUFMT_4_3
    uint32_t ecuAufmt44Aufmt4Dword4;                                        // 0xBB0 : ECU_AUFMT_4_4
    uint32_t ecuAufmt45Aufmt4Dword5;                                        // 0xBB4 : ECU_AUFMT_4_5
    uint32_t ecuAufmt46Aufmt4Dword6;                                        // 0xBB8 : ECU_AUFMT_4_6
    uint32_t ecuAufmt47Aufmt4Dword7;                                        // 0xBBC : ECU_AUFMT_4_7
    uint32_t ecuAufmt48Aufmt4Dword8;                                        // 0xBC0 : ECU_AUFMT_4_8
    uint32_t ecuAufmt49Aufmt4Dword9;                                        // 0xBC4 : ECU_AUFMT_4_9
    uint32_t ecuAufmt5Dw0Aufmt5Dword0;                                      // 0xBC8 : ECU_AUFMT_5_DW0
    uint32_t ecuAufmt51Aufmt5Dword1;                                        // 0xBCC : ECU_AUFMT_5_1
    uint32_t ecuAufmt52Aufmt5Dword2;                                        // 0xBD0 : ECU_AUFMT_5_2
    uint32_t ecuAufmt53Aufmt5Dword3;                                        // 0xBD4 : ECU_AUFMT_5_3
    uint32_t ecuAufmt54Aufmt5Dword4;                                        // 0xBD8 : ECU_AUFMT_5_4
    uint32_t ecuAufmt55Aufmt5Dword5;                                        // 0xBDC : ECU_AUFMT_5_5
    uint32_t ecuAufmt56Aufmt5Dword6;                                        // 0xBE0 : ECU_AUFMT_5_6
    uint32_t ecuAufmt57Aufmt5Dword7;                                        // 0xBE4 : ECU_AUFMT_5_7
    uint32_t ecuAufmt58Aufmt5Dword8;                                        // 0xBE8 : ECU_AUFMT_5_8
    uint32_t ecuAufmt59Aufmt5Dword9;                                        // 0xBEC : ECU_AUFMT_5_9
    uint32_t ecuAufmt6Dw0Aufmt6Dword0;                                      // 0xBF0 : ECU_AUFMT_6_DW0
    uint32_t ecuAufmt61Aufmt6Dword1;                                        // 0xBF4 : ECU_AUFMT_6_1
    uint32_t ecuAufmt62Aufmt6Dword2;                                        // 0xBF8 : ECU_AUFMT_6_2
    uint32_t ecuAufmt63Aufmt6Dword3;                                        // 0xBFC : ECU_AUFMT_6_3
    uint32_t ecuAufmt64Aufmt6Dword4;                                        // 0xC00 : ECU_AUFMT_6_4
    uint32_t ecuAufmt65Aufmt6Dword5;                                        // 0xC04 : ECU_AUFMT_6_5
    uint32_t ecuAufmt66Aufmt6Dword6;                                        // 0xC08 : ECU_AUFMT_6_6
    uint32_t ecuAufmt67Aufmt6Dword7;                                        // 0xC0C : ECU_AUFMT_6_7
    uint32_t ecuAufmt68Aufmt6Dword8;                                        // 0xC10 : ECU_AUFMT_6_8
    uint32_t ecuAufmt69Aufmt6Dword9;                                        // 0xC14 : ECU_AUFMT_6_9
    uint32_t ecuAufmt7Dw0Aufmt7Dword0;                                      // 0xC18 : ECU_AUFMT_7_DW0
    uint32_t ecuAufmt71Aufmt7Dword1;                                        // 0xC1C : ECU_AUFMT_7_1
    uint32_t ecuAufmt72Aufmt7Dword2;                                        // 0xC20 : ECU_AUFMT_7_2
    uint32_t ecuAufmt73Aufmt7Dword3;                                        // 0xC24 : ECU_AUFMT_7_3
    uint32_t ecuAufmt74Aufmt7Dword4;                                        // 0xC28 : ECU_AUFMT_7_4
    uint32_t ecuAufmt75Aufmt7Dword5;                                        // 0xC2C : ECU_AUFMT_7_5
    uint32_t ecuAufmt76Aufmt7Dword6;                                        // 0xC30 : ECU_AUFMT_7_6
    uint32_t ecuAufmt77Aufmt7Dword7;                                        // 0xC34 : ECU_AUFMT_7_7
    uint32_t ecuAufmt78Aufmt7Dword8;                                        // 0xC38 : ECU_AUFMT_7_8
    uint32_t ecuAufmt79Aufmt7Dword9;                                        // 0xC3C : ECU_AUFMT_7_9
    uint32_t ecuAufmt8Dw0Aufmt8Dword0;                                      // 0xC40 : ECU_AUFMT_8_DW0
    uint32_t ecuAufmt81Aufmt8Dword1;                                        // 0xC44 : ECU_AUFMT_8_1
    uint32_t ecuAufmt82Aufmt8Dword2;                                        // 0xC48 : ECU_AUFMT_8_2
    uint32_t ecuAufmt83Aufmt8Dword3;                                        // 0xC4C : ECU_AUFMT_8_3
    uint32_t ecuAufmt84Aufmt8Dword4;                                        // 0xC50 : ECU_AUFMT_8_4
    uint32_t ecuAufmt85Aufmt8Dword5;                                        // 0xC54 : ECU_AUFMT_8_5
    uint32_t ecuAufmt86Aufmt8Dword6;                                        // 0xC58 : ECU_AUFMT_8_6
    uint32_t ecuAufmt87Aufmt8Dword7;                                        // 0xC5C : ECU_AUFMT_8_7
    uint32_t ecuAufmt88Aufmt8Dword8;                                        // 0xC60 : ECU_AUFMT_8_8
    uint32_t ecuAufmt89Aufmt8Dword9;                                        // 0xC64 : ECU_AUFMT_8_9
    uint32_t ecuAufmt9Dw0Aufmt9Dword0;                                      // 0xC68 : ECU_AUFMT_9_DW0
    uint32_t ecuAufmt91Aufmt9Dword1;                                        // 0xC6C : ECU_AUFMT_9_1
    uint32_t ecuAufmt92Aufmt9Dword2;                                        // 0xC70 : ECU_AUFMT_9_2
    uint32_t ecuAufmt93Aufmt9Dword3;                                        // 0xC74 : ECU_AUFMT_9_3
    uint32_t ecuAufmt94Aufmt9Dword4;                                        // 0xC78 : ECU_AUFMT_9_4
    uint32_t ecuAufmt95Aufmt9Dword5;                                        // 0xC7C : ECU_AUFMT_9_5
    uint32_t ecuAufmt96Aufmt9Dword6;                                        // 0xC80 : ECU_AUFMT_9_6
    uint32_t ecuAufmt97Aufmt9Dword7;                                        // 0xC84 : ECU_AUFMT_9_7
    uint32_t ecuAufmt98Aufmt9Dword8;                                        // 0xC88 : ECU_AUFMT_9_8
    uint32_t ecuAufmt99Aufmt9Dword9;                                        // 0xC8C : ECU_AUFMT_9_9
    uint32_t ecuAufmt10Dw0Aufmt10Dword0;                                    // 0xC90 : ECU_AUFMT_10_DW0
    uint32_t ecuAufmt101Aufmt10Dword1;                                      // 0xC94 : ECU_AUFMT_10_1
    uint32_t ecuAufmt102Aufmt10Dword2;                                      // 0xC98 : ECU_AUFMT_10_2
    uint32_t ecuAufmt103Aufmt10Dword3;                                      // 0xC9C : ECU_AUFMT_10_3
    uint32_t ecuAufmt104Aufmt10Dword4;                                      // 0xCA0 : ECU_AUFMT_10_4
    uint32_t ecuAufmt105Aufmt10Dword5;                                      // 0xCA4 : ECU_AUFMT_10_5
    uint32_t ecuAufmt106Aufmt10Dword6;                                      // 0xCA8 : ECU_AUFMT_10_6
    uint32_t ecuAufmt107Aufmt10Dword7;                                      // 0xCAC : ECU_AUFMT_10_7
    uint32_t ecuAufmt108Aufmt10Dword8;                                      // 0xCB0 : ECU_AUFMT_10_8
    uint32_t ecuAufmt109Aufmt10Dword9;                                      // 0xCB4 : ECU_AUFMT_10_9
    uint32_t ecuAufmt11Dw0Aufmt11Dword0;                                    // 0xCB8 : ECU_AUFMT_11_DW0
    uint32_t ecuAufmt111Aufmt11Dword1;                                      // 0xCBC : ECU_AUFMT_11_1
    uint32_t ecuAufmt112Aufmt11Dword2;                                      // 0xCC0 : ECU_AUFMT_11_2
    uint32_t ecuAufmt113Aufmt11Dword3;                                      // 0xCC4 : ECU_AUFMT_11_3
    uint32_t ecuAufmt114Aufmt11Dword4;                                      // 0xCC8 : ECU_AUFMT_11_4
    uint32_t ecuAufmt115Aufmt11Dword5;                                      // 0xCCC : ECU_AUFMT_11_5
    uint32_t ecuAufmt116Aufmt11Dword6;                                      // 0xCD0 : ECU_AUFMT_11_6
    uint32_t ecuAufmt117Aufmt11Dword7;                                      // 0xCD4 : ECU_AUFMT_11_7
    uint32_t ecuAufmt118Aufmt11Dword8;                                      // 0xCD8 : ECU_AUFMT_11_8
    uint32_t ecuAufmt119Aufmt11Dword9;                                      // 0xCDC : ECU_AUFMT_11_9
    uint32_t ecuAufmt12Dw0Aufmt12Dword0;                                    // 0xCE0 : ECU_AUFMT_12_DW0
    uint32_t ecuAufmt121Aufmt12Dword1;                                      // 0xCE4 : ECU_AUFMT_12_1
    uint32_t ecuAufmt122Aufmt12Dword2;                                      // 0xCE8 : ECU_AUFMT_12_2
    uint32_t ecuAufmt123Aufmt12Dword3;                                      // 0xCEC : ECU_AUFMT_12_3
    uint32_t ecuAufmt124Aufmt12Dword4;                                      // 0xCF0 : ECU_AUFMT_12_4
    uint32_t ecuAufmt125Aufmt12Dword5;                                      // 0xCF4 : ECU_AUFMT_12_5
    uint32_t ecuAufmt126Aufmt12Dword6;                                      // 0xCF8 : ECU_AUFMT_12_6
    uint32_t ecuAufmt127Aufmt12Dword7;                                      // 0xCFC : ECU_AUFMT_12_7
    uint32_t ecuAufmt128Aufmt12Dword8;                                      // 0xD00 : ECU_AUFMT_12_8
    uint32_t ecuAufmt129Aufmt12Dword9;                                      // 0xD04 : ECU_AUFMT_12_9
    uint32_t ecuAufmt13Dw0Aufmt13Dword0;                                    // 0xD08 : ECU_AUFMT_13_DW0
    uint32_t ecuAufmt131Aufmt13Dword1;                                      // 0xD0C : ECU_AUFMT_13_1
    uint32_t ecuAufmt132Aufmt13Dword2;                                      // 0xD10 : ECU_AUFMT_13_2
    uint32_t ecuAufmt133Aufmt13Dword3;                                      // 0xD14 : ECU_AUFMT_13_3
    uint32_t ecuAufmt134Aufmt13Dword4;                                      // 0xD18 : ECU_AUFMT_13_4
    uint32_t ecuAufmt135Aufmt13Dword5;                                      // 0xD1C : ECU_AUFMT_13_5
    uint32_t ecuAufmt136Aufmt13Dword6;                                      // 0xD20 : ECU_AUFMT_13_6
    uint32_t ecuAufmt137Aufmt13Dword7;                                      // 0xD24 : ECU_AUFMT_13_7
    uint32_t ecuAufmt138Aufmt13Dword8;                                      // 0xD28 : ECU_AUFMT_13_8
    uint32_t ecuAufmt139Aufmt13Dword9;                                      // 0xD2C : ECU_AUFMT_13_9
    uint32_t ecuAufmt14Dw0Aufmt14Dword0;                                    // 0xD30 : ECU_AUFMT_14_DW0
    uint32_t ecuAufmt141Aufmt14Dword1;                                      // 0xD34 : ECU_AUFMT_14_1
    uint32_t ecuAufmt142Aufmt14Dword2;                                      // 0xD38 : ECU_AUFMT_14_2
    uint32_t ecuAufmt143Aufmt14Dword3;                                      // 0xD3C : ECU_AUFMT_14_3
    uint32_t ecuAufmt144Aufmt14Dword4;                                      // 0xD40 : ECU_AUFMT_14_4
    uint32_t ecuAufmt145Aufmt14Dword5;                                      // 0xD44 : ECU_AUFMT_14_5
    uint32_t ecuAufmt146Aufmt14Dword6;                                      // 0xD48 : ECU_AUFMT_14_6
    uint32_t ecuAufmt147Aufmt14Dword7;                                      // 0xD4C : ECU_AUFMT_14_7
    uint32_t ecuAufmt148Aufmt14Dword8;                                      // 0xD50 : ECU_AUFMT_14_8
    uint32_t ecuAufmt149Aufmt14Dword9;                                      // 0xD54 : ECU_AUFMT_14_9
    uint32_t ecuAufmt15Dw0Aufmt15Dword0;                                    // 0xD58 : ECU_AUFMT_15_DW0
    uint32_t ecuAufmt151Aufmt15Dword1;                                      // 0xD5C : ECU_AUFMT_15_1
    uint32_t ecuAufmt152Aufmt15Dword2;                                      // 0xD60 : ECU_AUFMT_15_2
    uint32_t ecuAufmt153Aufmt15Dword3;                                      // 0xD64 : ECU_AUFMT_15_3
    uint32_t ecuAufmt154Aufmt15Dword4;                                      // 0xD68 : ECU_AUFMT_15_4
    uint32_t ecuAufmt155Aufmt15Dword5;                                      // 0xD6C : ECU_AUFMT_15_5
    uint32_t ecuAufmt156Aufmt15Dword6;                                      // 0xD70 : ECU_AUFMT_15_6
    uint32_t ecuAufmt157Aufmt15Dword7;                                      // 0xD74 : ECU_AUFMT_15_7
    uint32_t ecuAufmt158Aufmt15Dword8;                                      // 0xD78 : ECU_AUFMT_15_8
    uint32_t ecuAufmt159Aufmt15Dword9;                                      // 0xD7C : ECU_AUFMT_15_9
    uint32_t ecuAufmt16Dw0Aufmt16Dword0;                                    // 0xD80 : ECU_AUFMT_16_DW0
    uint32_t ecuAufmt161Aufmt16Dword1;                                      // 0xD84 : ECU_AUFMT_16_1
    uint32_t ecuAufmt162Aufmt16Dword2;                                      // 0xD88 : ECU_AUFMT_16_2
    uint32_t ecuAufmt163Aufmt16Dword3;                                      // 0xD8C : ECU_AUFMT_16_3
    uint32_t ecuAufmt164Aufmt16Dword4;                                      // 0xD90 : ECU_AUFMT_16_4
    uint32_t ecuAufmt165Aufmt16Dword5;                                      // 0xD94 : ECU_AUFMT_16_5
    uint32_t ecuAufmt166Aufmt16Dword6;                                      // 0xD98 : ECU_AUFMT_16_6
    uint32_t ecuAufmt167Aufmt16Dword7;                                      // 0xD9C : ECU_AUFMT_16_7
    uint32_t ecuAufmt168Aufmt16Dword8;                                      // 0xDA0 : ECU_AUFMT_16_8
    uint32_t ecuAufmt169Aufmt16Dword9;                                      // 0xDA4 : ECU_AUFMT_16_9
    uint32_t ecuAufmt17Dw0Aufmt17Dword0;                                    // 0xDA8 : ECU_AUFMT_17_DW0
    uint32_t ecuAufmt171Aufmt17Dword1;                                      // 0xDAC : ECU_AUFMT_17_1
    uint32_t ecuAufmt172Aufmt17Dword2;                                      // 0xDB0 : ECU_AUFMT_17_2
    uint32_t ecuAufmt173Aufmt17Dword3;                                      // 0xDB4 : ECU_AUFMT_17_3
    uint32_t ecuAufmt174Aufmt17Dword4;                                      // 0xDB8 : ECU_AUFMT_17_4
    uint32_t ecuAufmt175Aufmt17Dword5;                                      // 0xDBC : ECU_AUFMT_17_5
    uint32_t ecuAufmt176Aufmt17Dword6;                                      // 0xDC0 : ECU_AUFMT_17_6
    uint32_t ecuAufmt177Aufmt17Dword7;                                      // 0xDC4 : ECU_AUFMT_17_7
    uint32_t ecuAufmt178Aufmt17Dword8;                                      // 0xDC8 : ECU_AUFMT_17_8
    uint32_t ecuAufmt179Aufmt17Dword9;                                      // 0xDCC : ECU_AUFMT_17_9
    uint32_t ecuAufmt18Dw0Aufmt18Dword0;                                    // 0xDD0 : ECU_AUFMT_18_DW0
    uint32_t ecuAufmt181Aufmt18Dword1;                                      // 0xDD4 : ECU_AUFMT_18_1
    uint32_t ecuAufmt182Aufmt18Dword2;                                      // 0xDD8 : ECU_AUFMT_18_2
    uint32_t ecuAufmt183Aufmt18Dword3;                                      // 0xDDC : ECU_AUFMT_18_3
    uint32_t ecuAufmt184Aufmt18Dword4;                                      // 0xDE0 : ECU_AUFMT_18_4
    uint32_t ecuAufmt185Aufmt18Dword5;                                      // 0xDE4 : ECU_AUFMT_18_5
    uint32_t ecuAufmt186Aufmt18Dword6;                                      // 0xDE8 : ECU_AUFMT_18_6
    uint32_t ecuAufmt187Aufmt18Dword7;                                      // 0xDEC : ECU_AUFMT_18_7
    uint32_t ecuAufmt188Aufmt18Dword8;                                      // 0xDF0 : ECU_AUFMT_18_8
    uint32_t ecuAufmt189Aufmt18Dword9;                                      // 0xDF4 : ECU_AUFMT_18_9
    uint32_t ecuAufmt19Dw0Aufmt19Dword0;                                    // 0xDF8 : ECU_AUFMT_19_DW0
    uint32_t ecuAufmt191Aufmt19Dword1;                                      // 0xDFC : ECU_AUFMT_19_1
    uint32_t ecuAufmt192Aufmt19Dword2;                                      // 0xE00 : ECU_AUFMT_19_2
    uint32_t ecuAufmt193Aufmt19Dword3;                                      // 0xE04 : ECU_AUFMT_19_3
    uint32_t ecuAufmt194Aufmt19Dword4;                                      // 0xE08 : ECU_AUFMT_19_4
    uint32_t ecuAufmt195Aufmt19Dword5;                                      // 0xE0C : ECU_AUFMT_19_5
    uint32_t ecuAufmt196Aufmt19Dword6;                                      // 0xE10 : ECU_AUFMT_19_6
    uint32_t ecuAufmt197Aufmt19Dword7;                                      // 0xE14 : ECU_AUFMT_19_7
    uint32_t ecuAufmt198Aufmt19Dword8;                                      // 0xE18 : ECU_AUFMT_19_8
    uint32_t ecuAufmt199Aufmt19Dword9;                                      // 0xE1C : ECU_AUFMT_19_9
    uint32_t ecuAufmt20Dw0Aufmt20Dword0;                                    // 0xE20 : ECU_AUFMT_20_DW0
    uint32_t ecuAufmt201Aufmt20Dword1;                                      // 0xE24 : ECU_AUFMT_20_1
    uint32_t ecuAufmt202Aufmt20Dword2;                                      // 0xE28 : ECU_AUFMT_20_2
    uint32_t ecuAufmt203Aufmt20Dword3;                                      // 0xE2C : ECU_AUFMT_20_3
    uint32_t ecuAufmt204Aufmt20Dword4;                                      // 0xE30 : ECU_AUFMT_20_4
    uint32_t ecuAufmt205Aufmt20Dword5;                                      // 0xE34 : ECU_AUFMT_20_5
    uint32_t ecuAufmt206Aufmt20Dword6;                                      // 0xE38 : ECU_AUFMT_20_6
    uint32_t ecuAufmt207Aufmt20Dword7;                                      // 0xE3C : ECU_AUFMT_20_7
    uint32_t ecuAufmt208Aufmt20Dword8;                                      // 0xE40 : ECU_AUFMT_20_8
    uint32_t ecuAufmt209Aufmt20Dword9;                                      // 0xE44 : ECU_AUFMT_20_9
    uint32_t ecuAufmt21Dw0Aufmt21Dword0;                                    // 0xE48 : ECU_AUFMT_21_DW0
    uint32_t ecuAufmt211Aufmt21Dword1;                                      // 0xE4C : ECU_AUFMT_21_1
    uint32_t ecuAufmt212Aufmt21Dword2;                                      // 0xE50 : ECU_AUFMT_21_2
    uint32_t ecuAufmt213Aufmt21Dword3;                                      // 0xE54 : ECU_AUFMT_21_3
    uint32_t ecuAufmt214Aufmt21Dword4;                                      // 0xE58 : ECU_AUFMT_21_4
    uint32_t ecuAufmt215Aufmt21Dword5;                                      // 0xE5C : ECU_AUFMT_21_5
    uint32_t ecuAufmt216Aufmt21Dword6;                                      // 0xE60 : ECU_AUFMT_21_6
    uint32_t ecuAufmt217Aufmt21Dword7;                                      // 0xE64 : ECU_AUFMT_21_7
    uint32_t ecuAufmt218Aufmt21Dword8;                                      // 0xE68 : ECU_AUFMT_21_8
    uint32_t ecuAufmt219Aufmt21Dword9;                                      // 0xE6C : ECU_AUFMT_21_9
    uint32_t ecuAufmt22Dw0Aufmt22Dword0;                                    // 0xE70 : ECU_AUFMT_22_DW0
    uint32_t ecuAufmt221Aufmt22Dword1;                                      // 0xE74 : ECU_AUFMT_22_1
    uint32_t ecuAufmt222Aufmt22Dword2;                                      // 0xE78 : ECU_AUFMT_22_2
    uint32_t ecuAufmt223Aufmt22Dword3;                                      // 0xE7C : ECU_AUFMT_22_3
    uint32_t ecuAufmt224Aufmt22Dword4;                                      // 0xE80 : ECU_AUFMT_22_4
    uint32_t ecuAufmt225Aufmt22Dword5;                                      // 0xE84 : ECU_AUFMT_22_5
    uint32_t ecuAufmt226Aufmt22Dword6;                                      // 0xE88 : ECU_AUFMT_22_6
    uint32_t ecuAufmt227Aufmt22Dword7;                                      // 0xE8C : ECU_AUFMT_22_7
    uint32_t ecuAufmt228Aufmt22Dword8;                                      // 0xE90 : ECU_AUFMT_22_8
    uint32_t ecuAufmt229Aufmt22Dword9;                                      // 0xE94 : ECU_AUFMT_22_9
    uint32_t ecuAufmt23Dw0Aufmt23Dword0;                                    // 0xE98 : ECU_AUFMT_23_DW0
    uint32_t ecuAufmt231Aufmt23Dword1;                                      // 0xE9C : ECU_AUFMT_23_1
    uint32_t ecuAufmt232Aufmt23Dword2;                                      // 0xEA0 : ECU_AUFMT_23_2
    uint32_t ecuAufmt233Aufmt23Dword3;                                      // 0xEA4 : ECU_AUFMT_23_3
    uint32_t ecuAufmt234Aufmt23Dword4;                                      // 0xEA8 : ECU_AUFMT_23_4
    uint32_t ecuAufmt235Aufmt23Dword5;                                      // 0xEAC : ECU_AUFMT_23_5
    uint32_t ecuAufmt236Aufmt23Dword6;                                      // 0xEB0 : ECU_AUFMT_23_6
    uint32_t ecuAufmt237Aufmt23Dword7;                                      // 0xEB4 : ECU_AUFMT_23_7
    uint32_t ecuAufmt238Aufmt23Dword8;                                      // 0xEB8 : ECU_AUFMT_23_8
    uint32_t ecuAufmt239Aufmt23Dword9;                                      // 0xEBC : ECU_AUFMT_23_9
    uint32_t ecuAufmt24Dw0Aufmt24Dword0;                                    // 0xEC0 : ECU_AUFMT_24_DW0
    uint32_t ecuAufmt241Aufmt24Dword1;                                      // 0xEC4 : ECU_AUFMT_24_1
    uint32_t ecuAufmt242Aufmt24Dword2;                                      // 0xEC8 : ECU_AUFMT_24_2
    uint32_t ecuAufmt243Aufmt24Dword3;                                      // 0xECC : ECU_AUFMT_24_3
    uint32_t ecuAufmt244Aufmt24Dword4;                                      // 0xED0 : ECU_AUFMT_24_4
    uint32_t ecuAufmt245Aufmt24Dword5;                                      // 0xED4 : ECU_AUFMT_24_5
    uint32_t ecuAufmt246Aufmt24Dword6;                                      // 0xED8 : ECU_AUFMT_24_6
    uint32_t ecuAufmt247Aufmt24Dword7;                                      // 0xEDC : ECU_AUFMT_24_7
    uint32_t ecuAufmt248Aufmt24Dword8;                                      // 0xEE0 : ECU_AUFMT_24_8
    uint32_t ecuAufmt249Aufmt24Dword9;                                      // 0xEE4 : ECU_AUFMT_24_9
    uint32_t ecuAufmt25Dw0Aufmt25Dword0;                                    // 0xEE8 : ECU_AUFMT_25_DW0
    uint32_t ecuAufmt251Aufmt25Dword1;                                      // 0xEEC : ECU_AUFMT_25_1
    uint32_t ecuAufmt252Aufmt25Dword2;                                      // 0xEF0 : ECU_AUFMT_25_2
    uint32_t ecuAufmt253Aufmt25Dword3;                                      // 0xEF4 : ECU_AUFMT_25_3
    uint32_t ecuAufmt254Aufmt25Dword4;                                      // 0xEF8 : ECU_AUFMT_25_4
    uint32_t ecuAufmt255Aufmt25Dword5;                                      // 0xEFC : ECU_AUFMT_25_5
    uint32_t ecuAufmt256Aufmt25Dword6;                                      // 0xF00 : ECU_AUFMT_25_6
    uint32_t ecuAufmt257Aufmt25Dword7;                                      // 0xF04 : ECU_AUFMT_25_7
    uint32_t ecuAufmt258Aufmt25Dword8;                                      // 0xF08 : ECU_AUFMT_25_8
    uint32_t ecuAufmt259Aufmt25Dword9;                                      // 0xF0C : ECU_AUFMT_25_9
    uint32_t ecuAufmt26Dw0Aufmt26Dword0;                                    // 0xF10 : ECU_AUFMT_26_DW0
    uint32_t ecuAufmt261Aufmt26Dword1;                                      // 0xF14 : ECU_AUFMT_26_1
    uint32_t ecuAufmt262Aufmt26Dword2;                                      // 0xF18 : ECU_AUFMT_26_2
    uint32_t ecuAufmt263Aufmt26Dword3;                                      // 0xF1C : ECU_AUFMT_26_3
    uint32_t ecuAufmt264Aufmt26Dword4;                                      // 0xF20 : ECU_AUFMT_26_4
    uint32_t ecuAufmt265Aufmt26Dword5;                                      // 0xF24 : ECU_AUFMT_26_5
    uint32_t ecuAufmt266Aufmt26Dword6;                                      // 0xF28 : ECU_AUFMT_26_6
    uint32_t ecuAufmt267Aufmt26Dword7;                                      // 0xF2C : ECU_AUFMT_26_7
    uint32_t ecuAufmt268Aufmt26Dword8;                                      // 0xF30 : ECU_AUFMT_26_8
    uint32_t ecuAufmt269Aufmt26Dword9;                                      // 0xF34 : ECU_AUFMT_26_9
    uint32_t ecuAufmt27Dw0Aufmt27Dword0;                                    // 0xF38 : ECU_AUFMT_27_DW0
    uint32_t ecuAufmt271Aufmt27Dword1;                                      // 0xF3C : ECU_AUFMT_27_1
    uint32_t ecuAufmt272Aufmt27Dword2;                                      // 0xF40 : ECU_AUFMT_27_2
    uint32_t ecuAufmt273Aufmt27Dword3;                                      // 0xF44 : ECU_AUFMT_27_3
    uint32_t ecuAufmt274Aufmt27Dword4;                                      // 0xF48 : ECU_AUFMT_27_4
    uint32_t ecuAufmt275Aufmt27Dword5;                                      // 0xF4C : ECU_AUFMT_27_5
    uint32_t ecuAufmt276Aufmt27Dword6;                                      // 0xF50 : ECU_AUFMT_27_6
    uint32_t ecuAufmt277Aufmt27Dword7;                                      // 0xF54 : ECU_AUFMT_27_7
    uint32_t ecuAufmt278Aufmt27Dword8;                                      // 0xF58 : ECU_AUFMT_27_8
    uint32_t ecuAufmt279Aufmt27Dword9;                                      // 0xF5C : ECU_AUFMT_27_9
    uint32_t ecuAufmt28Dw0Aufmt28Dword0;                                    // 0xF60 : ECU_AUFMT_28_DW0
    uint32_t ecuAufmt281Aufmt28Dword1;                                      // 0xF64 : ECU_AUFMT_28_1
    uint32_t ecuAufmt282Aufmt28Dword2;                                      // 0xF68 : ECU_AUFMT_28_2
    uint32_t ecuAufmt283Aufmt28Dword3;                                      // 0xF6C : ECU_AUFMT_28_3
    uint32_t ecuAufmt284Aufmt28Dword4;                                      // 0xF70 : ECU_AUFMT_28_4
    uint32_t ecuAufmt285Aufmt28Dword5;                                      // 0xF74 : ECU_AUFMT_28_5
    uint32_t ecuAufmt286Aufmt28Dword6;                                      // 0xF78 : ECU_AUFMT_28_6
    uint32_t ecuAufmt287Aufmt28Dword7;                                      // 0xF7C : ECU_AUFMT_28_7
    uint32_t ecuAufmt288Aufmt28Dword8;                                      // 0xF80 : ECU_AUFMT_28_8
    uint32_t ecuAufmt289Aufmt28Dword9;                                      // 0xF84 : ECU_AUFMT_28_9
    uint32_t ecuAufmt29Dw0Aufmt29Dword0;                                    // 0xF88 : ECU_AUFMT_29_DW0
    uint32_t ecuAufmt291Aufmt29Dword1;                                      // 0xF8C : ECU_AUFMT_29_1
    uint32_t ecuAufmt292Aufmt29Dword2;                                      // 0xF90 : ECU_AUFMT_29_2
    uint32_t ecuAufmt293Aufmt29Dword3;                                      // 0xF94 : ECU_AUFMT_29_3
    uint32_t ecuAufmt294Aufmt29Dword4;                                      // 0xF98 : ECU_AUFMT_29_4
    uint32_t ecuAufmt295Aufmt29Dword5;                                      // 0xF9C : ECU_AUFMT_29_5
    uint32_t ecuAufmt296Aufmt29Dword6;                                      // 0xFA0 : ECU_AUFMT_29_6
    uint32_t ecuAufmt297Aufmt29Dword7;                                      // 0xFA4 : ECU_AUFMT_29_7
    uint32_t ecuAufmt298Aufmt29Dword8;                                      // 0xFA8 : ECU_AUFMT_29_8
    uint32_t ecuAufmt299Aufmt29Dword9;                                      // 0xFAC : ECU_AUFMT_29_9
    uint32_t ecuAufmt30Dw0Aufmt30Dword0;                                    // 0xFB0 : ECU_AUFMT_30_DW0
    uint32_t ecuAufmt301Aufmt30Dword1;                                      // 0xFB4 : ECU_AUFMT_30_1
    uint32_t ecuAufmt302Aufmt30Dword2;                                      // 0xFB8 : ECU_AUFMT_30_2
    uint32_t ecuAufmt303Aufmt30Dword3;                                      // 0xFBC : ECU_AUFMT_30_3
    uint32_t ecuAufmt304Aufmt30Dword4;                                      // 0xFC0 : ECU_AUFMT_30_4
    uint32_t ecuAufmt305Aufmt30Dword5;                                      // 0xFC4 : ECU_AUFMT_30_5
    uint32_t ecuAufmt306Aufmt30Dword6;                                      // 0xFC8 : ECU_AUFMT_30_6
    uint32_t ecuAufmt307Aufmt30Dword7;                                      // 0xFCC : ECU_AUFMT_30_7
    uint32_t ecuAufmt308Aufmt30Dword8;                                      // 0xFD0 : ECU_AUFMT_30_8
    uint32_t ecuAufmt309Aufmt30Dword9;                                      // 0xFD4 : ECU_AUFMT_30_9
    uint32_t ecuAufmt31Dw0Aufmt31Dword0;                                    // 0xFD8 : ECU_AUFMT_31_DW0
    uint32_t ecuAufmt311Aufmt31Dword1;                                      // 0xFDC : ECU_AUFMT_31_1
    uint32_t ecuAufmt312Aufmt31Dword2;                                      // 0xFE0 : ECU_AUFMT_31_2
    uint32_t ecuAufmt313Aufmt31Dword3;                                      // 0xFE4 : ECU_AUFMT_31_3
    uint32_t ecuAufmt314Aufmt31Dword4;                                      // 0xFE8 : ECU_AUFMT_31_4
    uint32_t ecuAufmt315Aufmt31Dword5;                                      // 0xFEC : ECU_AUFMT_31_5
    uint32_t ecuAufmt316Aufmt31Dword6;                                      // 0xFF0 : ECU_AUFMT_31_6
    uint32_t ecuAufmt317Aufmt31Dword7;                                      // 0xFF4 : ECU_AUFMT_31_7
    uint32_t ecuAufmt318Aufmt31Dword8;                                      // 0xFF8 : ECU_AUFMT_31_8
    uint32_t ecuAufmt319Aufmt31Dword9;                                      // 0xFFC : ECU_AUFMT_31_9
    DeepRetryCfgRegister_t deepRetryCfgRegister;                            // 0x1000 : Deep Retry CFG Register
    uint32_t deepRetryCommandRegister0EcuDecDrtCmdEtry0;                    // 0x1004 : Deep Retry Command Register 0
    uint32_t deepRetryCommandRegister1EcuDecDrtCmdEtry1;                    // 0x1008 : Deep Retry Command Register 1
    uint32_t deepRetryCommandRegister2EcuDecDrtCmdEtry2;                    // 0x100C : Deep Retry Command Register 2
    uint32_t deepRetryCommandRegister3EcuDecDrtCmdEtry3;                    // 0x1010 : Deep Retry Command Register 3
    uint32_t deepRetryCommandRegister4EcuDecDrtCmdEtry4;                    // 0x1014 : Deep Retry Command Register 4
    uint32_t deepRetryCommandRegister5EcuDecDrtCmdEtry5;                    // 0x1018 : Deep Retry Command Register 5
    uint32_t deepRetryCommandRegister6EcuDecDrtCmdEtry6;                    // 0x101C : Deep Retry Command Register 6
    uint32_t deepRetryCommandRegister7EcuDecDrtCmdEtry7;                    // 0x1020 : Deep Retry Command Register 7
    uint32_t deepRetryStatusRegister0EcuDecDrtSttEtry0;                     // 0x1024 : Deep Retry Status Register 0
    uint32_t deepRetryStatusRegister1EcuDecDrtSttEtry1;                     // 0x1028 : Deep Retry Status Register 1
    uint32_t deepRetryStatusRegister2EcuDecDrtSttEtry2;                     // 0x102C : Deep Retry Status Register 2
    uint32_t deepRetryStatusRegister3EcuDecDrtSttEtry3;                     // 0x1030 : Deep Retry Status Register 3
    uint32_t deepRetryStatusRegister4EcuDecDrtSttEtry4;                     // 0x1034 : Deep Retry Status Register 4
    uint32_t deepRetryStatusRegister5EcuDecDrtSttEtry5;                     // 0x1038 : Deep Retry Status Register 5
    uint32_t deepRetryStatusRegister6EcuDecDrtSttEtry6;                     // 0x103C : Deep Retry Status Register 6
    uint32_t deepRetryStatusRegister7EcuDecDrtSttEtry7;                     // 0x1040 : Deep Retry Status Register 7
    uint32_t cwmExternalMemoryRegisterLEcuRrtDremBaddrCwmL;                 // 0x1044 : CWM External Memory Register L
    CwmExternalMemoryRegisterH_t cwmExternalMemoryRegisterH;                // 0x1048 : CWM External Memory Register H
    uint32_t bimExternalMemoryRegisterLEcuRrtDremBaddrBimL;                 // 0x104C : BIM External Memory Register L
    BimExternalMemoryRegisterH_t bimExternalMemoryRegisterH;                // 0x1050 : BIM External Memory Register H
    uint8_t rsvd1054[240];                                                  // 0x1054 : rsvd_1054 / rsvd_1054
    DeepRetryHistogramCommandRegister0_t deepRetryHistogramCommandRegister0[8];// 0x1144 : Deep Retry Histogram Command Register 0
    DeepRetryHistogramStatusRegister0_t deepRetryHistogramStatusRegister0[8];// 0x1164 : Deep Retry Histogram Status Register 0
    DeepRetryHistogramDataRegister0_t deepRetryHistogramDataRegister0[8];   // 0x1184 : Deep Retry Histogram Data Register 0
    uint8_t rsvd11a4[2216];                                                 // 0x11A4 : rsvd_11a4 / rsvd_11a4
    DeepRetryLlrLookupTable0_t deepRetryLlrLookupTable0[64];                // 0x1A4C : Deep Retry LLR lookup Table 0
    uint8_t rsvd1b4c[1792];                                                 // 0x1B4C : rsvd_1b4c / rsvd_1b4c
    uint32_t deepRetryDecStatusTable0EcuDecDrtDecSttDw0;                    // 0x224C : Deep Retry DEC Status Table 0
    uint32_t deepRetryDecStatusTable1EcuDecDrtDecSttDw1;                    // 0x2250 : Deep Retry DEC Status Table 1
    uint32_t deepRetryDecStatusTable2EcuDecDrtDecSttDw2;                    // 0x2254 : Deep Retry DEC Status Table 2
    uint32_t deepRetryDecStatusTable3EcuDecDrtDecSttDw3;                    // 0x2258 : Deep Retry DEC Status Table 3
    uint32_t deepRetryDecStatusTable4EcuDecDrtDecSttDw4;                    // 0x225C : Deep Retry DEC Status Table 4
    uint32_t deepRetryDecStatusTable5EcuDecDrtDecSttDw5;                    // 0x2260 : Deep Retry DEC Status Table 5
    uint32_t deepRetryDecStatusTable6EcuDecDrtDecSttDw6;                    // 0x2264 : Deep Retry DEC Status Table 6
    uint32_t deepRetryDecStatusTable7EcuDecDrtDecSttDw7;                    // 0x2268 : Deep Retry DEC Status Table 7
    uint32_t deepRetryDecStatusTable8EcuDecDrtDecSttDw8;                    // 0x226C : Deep Retry DEC Status Table 8
    uint32_t deepRetryDecStatusTable9EcuDecDrtDecSttDw9;                    // 0x2270 : Deep Retry DEC Status Table 9
    uint32_t deepRetryDecStatusTable10EcuDecDrtDecSttDw10;                  // 0x2274 : Deep Retry DEC Status Table 10
    uint32_t deepRetryDecStatusTable11EcuDecDrtDecSttDw11;                  // 0x2278 : Deep Retry DEC Status Table 11
    uint32_t deepRetryDecStatusTable12EcuDecDrtDecSttDw12;                  // 0x227C : Deep Retry DEC Status Table 12
    uint32_t deepRetryDecStatusTable13EcuDecDrtDecSttDw13;                  // 0x2280 : Deep Retry DEC Status Table 13
    uint32_t deepRetryDecStatusTable14EcuDecDrtDecSttDw14;                  // 0x2284 : Deep Retry DEC Status Table 14
    uint32_t deepRetryDecStatusTable15EcuDecDrtDecSttDw15;                  // 0x2288 : Deep Retry DEC Status Table 15
    uint32_t deepRetryDecStatusTable16EcuDecDrtDecSttDw16;                  // 0x228C : Deep Retry DEC Status Table 16
    uint32_t deepRetryDecStatusTable17EcuDecDrtDecSttDw17;                  // 0x2290 : Deep Retry DEC Status Table 17
    uint32_t deepRetryDecStatusTable18EcuDecDrtDecSttDw18;                  // 0x2294 : Deep Retry DEC Status Table 18
    uint32_t deepRetryDecStatusTable19EcuDecDrtDecSttDw19;                  // 0x2298 : Deep Retry DEC Status Table 19
    uint32_t deepRetryDecStatusTable20EcuDecDrtDecSttDw20;                  // 0x229C : Deep Retry DEC Status Table 20
    uint32_t deepRetryDecStatusTable21EcuDecDrtDecSttDw21;                  // 0x22A0 : Deep Retry DEC Status Table 21
    uint32_t deepRetryDecStatusTable22EcuDecDrtDecSttDw22;                  // 0x22A4 : Deep Retry DEC Status Table 22
    uint32_t deepRetryDecStatusTable23EcuDecDrtDecSttDw23;                  // 0x22A8 : Deep Retry DEC Status Table 23
    uint32_t deepRetryDecStatusTable24EcuDecDrtDecSttDw24;                  // 0x22AC : Deep Retry DEC Status Table 24
    uint32_t deepRetryDecStatusTable25EcuDecDrtDecSttDw25;                  // 0x22B0 : Deep Retry DEC Status Table 25
    uint32_t deepRetryDecStatusTable26EcuDecDrtDecSttDw26;                  // 0x22B4 : Deep Retry DEC Status Table 26
    uint32_t deepRetryDecStatusTable27EcuDecDrtDecSttDw27;                  // 0x22B8 : Deep Retry DEC Status Table 27
    uint32_t deepRetryDecStatusTable28EcuDecDrtDecSttDw28;                  // 0x22BC : Deep Retry DEC Status Table 28
    uint32_t deepRetryDecStatusTable29EcuDecDrtDecSttDw29;                  // 0x22C0 : Deep Retry DEC Status Table 29
    uint32_t deepRetryDecStatusTable30EcuDecDrtDecSttDw30;                  // 0x22C4 : Deep Retry DEC Status Table 30
    uint32_t deepRetryDecStatusTable31EcuDecDrtDecSttDw31;                  // 0x22C8 : Deep Retry DEC Status Table 31
    uint32_t deepRetryDecStatusTable32EcuDecDrtDecSttDw32;                  // 0x22CC : Deep Retry DEC Status Table 32
    uint32_t deepRetryDecStatusTable33EcuDecDrtDecSttDw33;                  // 0x22D0 : Deep Retry DEC Status Table 33
    uint32_t deepRetryDecStatusTable34EcuDecDrtDecSttDw34;                  // 0x22D4 : Deep Retry DEC Status Table 34
    uint32_t deepRetryDecStatusTable35EcuDecDrtDecSttDw35;                  // 0x22D8 : Deep Retry DEC Status Table 35
    uint32_t deepRetryDecStatusTable36EcuDecDrtDecSttDw36;                  // 0x22DC : Deep Retry DEC Status Table 36
    uint32_t deepRetryDecStatusTable37EcuDecDrtDecSttDw37;                  // 0x22E0 : Deep Retry DEC Status Table 37
    uint32_t deepRetryDecStatusTable38EcuDecDrtDecSttDw38;                  // 0x22E4 : Deep Retry DEC Status Table 38
    uint32_t deepRetryDecStatusTable39EcuDecDrtDecSttDw39;                  // 0x22E8 : Deep Retry DEC Status Table 39
    uint32_t deepRetryDecStatusTable40EcuDecDrtDecSttDw40;                  // 0x22EC : Deep Retry DEC Status Table 40
    uint32_t deepRetryDecStatusTable41EcuDecDrtDecSttDw41;                  // 0x22F0 : Deep Retry DEC Status Table 41
    uint32_t deepRetryDecStatusTable42EcuDecDrtDecSttDw42;                  // 0x22F4 : Deep Retry DEC Status Table 42
    uint32_t deepRetryDecStatusTable43EcuDecDrtDecSttDw43;                  // 0x22F8 : Deep Retry DEC Status Table 43
    uint32_t deepRetryDecStatusTable44EcuDecDrtDecSttDw44;                  // 0x22FC : Deep Retry DEC Status Table 44
    uint32_t deepRetryDecStatusTable45EcuDecDrtDecSttDw45;                  // 0x2300 : Deep Retry DEC Status Table 45
    uint32_t deepRetryDecStatusTable46EcuDecDrtDecSttDw46;                  // 0x2304 : Deep Retry DEC Status Table 46
    uint32_t deepRetryDecStatusTable47EcuDecDrtDecSttDw47;                  // 0x2308 : Deep Retry DEC Status Table 47
    uint32_t deepRetryDecStatusTable48EcuDecDrtDecSttDw48;                  // 0x230C : Deep Retry DEC Status Table 48
    uint32_t deepRetryDecStatusTable49EcuDecDrtDecSttDw49;                  // 0x2310 : Deep Retry DEC Status Table 49
    uint32_t deepRetryDecStatusTable50EcuDecDrtDecSttDw50;                  // 0x2314 : Deep Retry DEC Status Table 50
    uint32_t deepRetryDecStatusTable51EcuDecDrtDecSttDw51;                  // 0x2318 : Deep Retry DEC Status Table 51
    uint32_t deepRetryDecStatusTable52EcuDecDrtDecSttDw52;                  // 0x231C : Deep Retry DEC Status Table 52
    uint32_t deepRetryDecStatusTable53EcuDecDrtDecSttDw53;                  // 0x2320 : Deep Retry DEC Status Table 53
    uint32_t deepRetryDecStatusTable54EcuDecDrtDecSttDw54;                  // 0x2324 : Deep Retry DEC Status Table 54
    uint32_t deepRetryDecStatusTable55EcuDecDrtDecSttDw55;                  // 0x2328 : Deep Retry DEC Status Table 55
    uint32_t deepRetryDecStatusTable56EcuDecDrtDecSttDw56;                  // 0x232C : Deep Retry DEC Status Table 56
    uint32_t deepRetryDecStatusTable57EcuDecDrtDecSttDw57;                  // 0x2330 : Deep Retry DEC Status Table 57
    uint32_t deepRetryDecStatusTable58EcuDecDrtDecSttDw58;                  // 0x2334 : Deep Retry DEC Status Table 58
    uint32_t deepRetryDecStatusTable59EcuDecDrtDecSttDw59;                  // 0x2338 : Deep Retry DEC Status Table 59
    uint32_t deepRetryDecStatusTable60EcuDecDrtDecSttDw60;                  // 0x233C : Deep Retry DEC Status Table 60
    uint32_t deepRetryDecStatusTable61EcuDecDrtDecSttDw61;                  // 0x2340 : Deep Retry DEC Status Table 61
    uint32_t deepRetryDecStatusTable62EcuDecDrtDecSttDw62;                  // 0x2344 : Deep Retry DEC Status Table 62
    uint32_t deepRetryDecStatusTable63EcuDecDrtDecSttDw63;                  // 0x2348 : Deep Retry DEC Status Table 63
    ReadRetryExternalMemoryPartitionSize_t readRetryExternalMemoryPartitionSize;// 0x234C : Read Retry External Memory Partition Size
    uint8_t rsvd2350[3248];                                                 // 0x2350 : rsvd_2350 / rsvd_2350
    EcuScsLutCpuAccCtrl_t ecuScsLutCpuAccCtrl;                              // 0x3000 : ECU_SCS_LUT_CPU_ACC_CTRL
    uint32_t scramblerSeedMemoryControl1ScrLutCpuAccDin;                    // 0x3004 : scrambler seed memory control1
    uint32_t scramblerSeedMemoryControl2ScrLutCpuAccDout;                   // 0x3008 : scrambler seed memory control2
    uint8_t rsvd300c[24552];                                                // 0x300C : rsvd_300c / rsvd_300c
    EcuIntr_t ecuIntr;                                                      // 0x8FF4 : ECU_INTR
    EcuIntrMsk_t ecuIntrMsk;                                                // 0x8FF8 : ECU_INTR_MSK
    EcuMemCtrl_t ecuMemCtrl;                                                // 0x8FFC : ECU_MEM_CTRL
    EcuTopCtrl_t ecuTopCtrl;                                                // 0x9000 : ECU_TOP_CTRL
    EcuIntfCtrl_t ecuIntfCtrl;                                              // 0x9004 : ECU_INTF_CTRL
    EcuIntfStt_t ecuIntfStt;                                                // 0x9008 : ECU_INTF_STT
    uint8_t rsvd900c[4];                                                    // 0x900C : rsvd_900c / rsvd_900c
    uint32_t ecuTrpCfgSel[4];                                               // 0x9010 : ECU_TRP_CFG_SEL_0
    EcuIntfCfg_t ecuIntfCfg;                                                // 0x9020 : ECU_INTF_CFG
    uint8_t rsvd9024[28620];                                                // 0x9024 : rsvd_9024 / rsvd_9024
    uint32_t ecuEndRsvd0Rsvd;                                               // 0xFFF0 : ECU_END_REG_RSVD_0
    uint32_t ecuEndRsvd1Rsvd;                                               // 0xFFF4 : ECU_END_REG_RSVD_1
    uint32_t ecuEndRsvd2Rsvd;                                               // 0xFFF8 : ECU_END_REG_RSVD_2
    uint32_t ecuEndRsvd3Rsvd;                                               // 0xFFFC : ECU_END_REG_RSVD_3
} Ecu_t;

COMPILE_ASSERT(offsetof(Ecu_t,ecuDecCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg2)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg4)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg5EcuScrSeedVal)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg6EcuScrSeedMask)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEtcAicTbl07)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask0EcuXfrMmdCompMsk310)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiCfg1)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiReadCfg3)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiReadCfg5)==0x80,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecSolThrP0)==0x828,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,idecGlobalConfig0)==0x830,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig0)==0x8C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig1)==0x8C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig2)==0x8C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEncCfg)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode23ParityLength)==0x930,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode23CodewordLength)==0x934,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister0)==0x1164,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister0)==0x1184,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable0)==0x1A4C,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntr)==0x8FF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntrMsk)==0x8FF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuMemCtrl)==0x8FFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTopCtrl)==0x9000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCtrl)==0x9004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfStt)==0x9008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTrpCfgSel)==0x9010,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCfg)==0x9020,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd0Rsvd)==0xFFF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd1Rsvd)==0xFFF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd2Rsvd)==0xFFF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd3Rsvd)==0xFFFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg2)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg4)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg5EcuScrSeedVal)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuControlAndCfg6EcuScrSeedMask)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd1c)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEtcAicTbl07)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask0EcuXfrMmdCompMsk310)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd4c)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiCfg1)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiReadCfg3)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiReadCfg5)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd88)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSepModeCfg1EcuSepModeBaseAddr310)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSepModeCfg2)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd9c)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSsdErrBaseAddr310EcuRegSsdErrBaseAddr310)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSsdErrBaseAddr3932)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvdCc)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidControlAndStatus0)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg1)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg2)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg3EcuRaidExtBufBaddr310)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuRaidBufferCfg4)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvdE4)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwRrdControlReg)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwllErrorStatus1)==0x154,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,hwllFetchControlSignals)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd15c)==0x15C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter0EcuXferAccOneCnt0)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter1EcuXferAccOneCnt1)==0x1C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter2EcuXferAccOneCnt2)==0x1C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,n1sAccumulationCounter3EcuXferAccOneCnt3)==0x1CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd1d0)==0x1D0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiIntr1)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuAxiIntr2)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd208)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,mpeccStatus0)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd224)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuScrMcrcDppErrInj)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd304)==0x304,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlDecAcc)==0x80C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlEncAcc)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlEncDataEcuItrEncConfigRwdataIo)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode01ParityLength)==0x818,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode01CodewordLength)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd820)==0x820,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlDecDataEcuItrDecConfigRwdataIo)==0x824,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecSolThrP0)==0x828,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,idecGlobalConfig0)==0x830,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd834)==0x834,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig0)==0x8C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig1)==0x8C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rdecGlobalConfig2)==0x8C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd8cc)==0x8CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEncCfg)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd914)==0x914,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode23ParityLength)==0x930,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ldpcCode23CodewordLength)==0x934,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd938)==0x938,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlCfg)==0x984,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlRomCodeSize)==0x988,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd98c)==0x98C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlExtCodeBaddr310)==0x990,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterIdec1b)==0x994,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd998)==0x998,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterRdecFrt)==0x99C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuDecMaxNumIterRdecDrt)==0x9A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuSchDnlExtCodeBaddr3932)==0x9A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd9a8)==0x9A8,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Ecu_t,rsvd1054)==0x1054,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramCommandRegister0)==0x1144,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramStatusRegister0)==0x1164,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryHistogramDataRegister0)==0x1184,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd11a4)==0x11A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,deepRetryLlrLookupTable0)==0x1A4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd1b4c)==0x1B4C,"check register structure offset");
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
COMPILE_ASSERT(offsetof(Ecu_t,rsvd2350)==0x2350,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuScsLutCpuAccCtrl)==0x3000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,scramblerSeedMemoryControl1ScrLutCpuAccDin)==0x3004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,scramblerSeedMemoryControl2ScrLutCpuAccDout)==0x3008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd300c)==0x300C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntr)==0x8FF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntrMsk)==0x8FF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuMemCtrl)==0x8FFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTopCtrl)==0x9000,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCtrl)==0x9004,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfStt)==0x9008,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd900c)==0x900C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuTrpCfgSel)==0x9010,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuIntfCfg)==0x9020,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,rsvd9024)==0x9024,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd0Rsvd)==0xFFF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd1Rsvd)==0xFFF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd2Rsvd)==0xFFF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ecu_t,ecuEndRsvd3Rsvd)==0xFFFC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Ecu_t rEcu; ///< 0x17300000
extern volatile Ecu_t rEcuFpp; ///< 0xF7300000
