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
//! @brief UMCTL2_REGS Registers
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

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAR_WADDR_LOG_HIGH          :6;      ///<BIT [5:0] par_waddr_log_high
        uint32_t RSVD_6_27                   :22;     ///<BIT [27:6] Reserved
        uint32_t PAR_WADDR_LOG_PORT_NUM      :4;      ///<BIT [31:28] par_waddr_log_port_num
    } b;
} Ocparstat5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_CS_BIT0             :5;      ///<BIT [4:0] addrmap_cs_bit0
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t ADDRMAP_CS_BIT1             :5;      ///<BIT [12:8] addrmap_cs_bit1
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} Addrmap0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REFRESH_TIMER0_START_VALUE_X32 :12;     ///<BIT [11:0] refresh_timer0_start_value_x32
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t REFRESH_TIMER1_START_VALUE_X32 :12;     ///<BIT [27:16] refresh_timer1_start_value_x32
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Rfshctl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAR_WADDR_ERR_INTR_0        :1;      ///<BIT [0] par_waddr_err_intr_0
        uint32_t PAR_WADDR_ERR_INTR_1        :1;      ///<BIT [1] par_waddr_err_intr_1
        uint32_t PAR_WADDR_ERR_INTR_2        :1;      ///<BIT [2] par_waddr_err_intr_2
        uint32_t PAR_WADDR_ERR_INTR_3        :1;      ///<BIT [3] par_waddr_err_intr_3
        uint32_t PAR_WADDR_ERR_INTR_4        :1;      ///<BIT [4] par_waddr_err_intr_4
        uint32_t PAR_WADDR_ERR_INTR_5        :1;      ///<BIT [5] par_waddr_err_intr_5
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] Reserved
        uint32_t PAR_RADDR_ERR_INTR_0        :1;      ///<BIT [16] par_raddr_err_intr_0
        uint32_t PAR_RADDR_ERR_INTR_1        :1;      ///<BIT [17] par_raddr_err_intr_1
        uint32_t PAR_RADDR_ERR_INTR_2        :1;      ///<BIT [18] par_raddr_err_intr_2
        uint32_t PAR_RADDR_ERR_INTR_3        :1;      ///<BIT [19] par_raddr_err_intr_3
        uint32_t PAR_RADDR_ERR_INTR_4        :1;      ///<BIT [20] par_raddr_err_intr_4
        uint32_t PAR_RADDR_ERR_INTR_5        :1;      ///<BIT [21] par_raddr_err_intr_5
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} Ocparstat0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMR                         :16;     ///<BIT [15:0] emr
        uint32_t MR                          :16;     ///<BIT [31:16] mr
    } b;
} Init3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_ROW_B6              :4;      ///<BIT [3:0] addrmap_row_b6
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ADDRMAP_ROW_B7              :4;      ///<BIT [11:8] addrmap_row_b7
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ADDRMAP_ROW_B8              :4;      ///<BIT [19:16] addrmap_row_b8
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t ADDRMAP_ROW_B9              :4;      ///<BIT [27:24] addrmap_row_b9
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Addrmap10_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDR3                        :1;      ///<BIT [0] ddr3
        uint32_t RSVD_1                      :1;      ///<BIT [1] Reserved
        uint32_t LPDDR2                      :1;      ///<BIT [2] lpddr2
        uint32_t LPDDR3                      :1;      ///<BIT [3] lpddr3
        uint32_t DDR4                        :1;      ///<BIT [4] ddr4
        uint32_t LPDDR4                      :1;      ///<BIT [5] lpddr4
        uint32_t RSVD_6_8                    :3;      ///<BIT [8:6] Reserved
        uint32_t BURSTCHOP                   :1;      ///<BIT [9] burstchop
        uint32_t EN_2T_TIMING_MODE           :1;      ///<BIT [10] en_2t_timing_mode
        uint32_t GEARDOWN_MODE               :1;      ///<BIT [11] geardown_mode
        uint32_t DATA_BUS_WIDTH              :2;      ///<BIT [13:12] data_bus_width
        uint32_t RSVD_14                     :1;      ///<BIT [14] Reserved
        uint32_t DLL_OFF_MODE                :1;      ///<BIT [15] dll_off_mode
        uint32_t BURST_RDWR                  :4;      ///<BIT [19:16] burst_rdwr
        uint32_t ACTIVE_LOGICAL_RANKS        :2;      ///<BIT [21:20] active_logical_ranks
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t ACTIVE_RANKS                :4;      ///<BIT [27:24] active_ranks
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] Reserved
        uint32_t DEVICE_CONFIG               :2;      ///<BIT [31:30] device_config
    } b;
} Mstr_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OPERATING_MODE              :3;      ///<BIT [2:0] operating_mode
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t SELFREF_TYPE                :2;      ///<BIT [5:4] selfref_type
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t SELFREF_STATE               :2;      ///<BIT [9:8] selfref_state
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t SELFREF_CAM_NOT_EMPTY       :1;      ///<BIT [12] selfref_cam_not_empty
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} Stat_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MR_TYPE                     :1;      ///<BIT [0] mr_type
        uint32_t MPR_EN                      :1;      ///<BIT [1] mpr_en
        uint32_t PDA_EN                      :1;      ///<BIT [2] pda_en
        uint32_t SW_INIT_INT                 :1;      ///<BIT [3] sw_init_int
        uint32_t MR_RANK                     :4;      ///<BIT [7:4] mr_rank
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] Reserved
        uint32_t MR_ADDR                     :4;      ///<BIT [15:12] mr_addr
        uint32_t MR_CID                      :2;      ///<BIT [17:16] mr_cid
        uint32_t RSVD_18_29                  :12;     ///<BIT [29:18] Reserved
        uint32_t PBA_MODE                    :1;      ///<BIT [30] pba_mode
        uint32_t MR_WR                       :1;      ///<BIT [31] mr_wr
    } b;
} Mrctrl0_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MR_DATA                     :18;     ///<BIT [17:0] mr_data
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] Reserved
    } b;
} Mrctrl1_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MR_WR_BUSY                  :1;      ///<BIT [0] mr_wr_busy
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] Reserved
        uint32_t PDA_DONE                    :1;      ///<BIT [8] pda_done
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] Reserved
    } b;
} Mrstat_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DERATE_ENABLE               :1;      ///<BIT [0] derate_enable
        uint32_t DERATE_VALUE                :2;      ///<BIT [2:1] derate_value
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t DERATE_BYTE                 :4;      ///<BIT [7:4] derate_byte
        uint32_t RC_DERATE_VALUE             :3;      ///<BIT [10:8] rc_derate_value
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t DERATE_MR4_TUF_DIS          :1;      ///<BIT [12] derate_mr4_tuf_dis
        uint32_t DERATE_MR4_PAUSE_FC         :1;      ///<BIT [13] derate_mr4_pause_fc
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} Derateen_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DERATE_TEMP_LIMIT_INTR_EN   :1;      ///<BIT [0] derate_temp_limit_intr_en
        uint32_t DERATE_TEMP_LIMIT_INTR_CLR  :1;      ///<BIT [1] derate_temp_limit_intr_clr
        uint32_t DERATE_TEMP_LIMIT_INTR_FORCE :1;      ///<BIT [2] derate_temp_limit_intr_force
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} Deratectl_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELFREF_EN                  :1;      ///<BIT [0] selfref_en
        uint32_t POWERDOWN_EN                :1;      ///<BIT [1] powerdown_en
        uint32_t DEEPPOWERDOWN_EN            :1;      ///<BIT [2] deeppowerdown_en
        uint32_t EN_DFI_DRAM_CLK_DISABLE     :1;      ///<BIT [3] en_dfi_dram_clk_disable
        uint32_t MPSM_EN                     :1;      ///<BIT [4] mpsm_en
        uint32_t SELFREF_SW                  :1;      ///<BIT [5] selfref_sw
        uint32_t STAY_IN_SELFREF             :1;      ///<BIT [6] stay_in_selfref
        uint32_t DIS_CAM_DRAIN_SELFREF       :1;      ///<BIT [7] dis_cam_drain_selfref
        uint32_t LPDDR4_SR_ALLOWED           :1;      ///<BIT [8] lpddr4_sr_allowed
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] Reserved
    } b;
} Pwrctl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWERDOWN_TO_X32            :5;      ///<BIT [4:0] powerdown_to_x32
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t T_DPD_X4096                 :8;      ///<BIT [15:8] t_dpd_x4096
        uint32_t SELFREF_TO_X32              :8;      ///<BIT [23:16] selfref_to_x32
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Pwrtmg_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HW_LP_EN                    :1;      ///<BIT [0] hw_lp_en
        uint32_t HW_LP_EXIT_IDLE_EN          :1;      ///<BIT [1] hw_lp_exit_idle_en
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] Reserved
        uint32_t HW_LP_IDLE_X32              :12;     ///<BIT [27:16] hw_lp_idle_x32
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Hwlpctl_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] Reserved
        uint32_t PER_BANK_REFRESH            :1;      ///<BIT [2] per_bank_refresh
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t REFRESH_BURST               :6;      ///<BIT [9:4] refresh_burst
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t REFRESH_TO_X1_X32           :5;      ///<BIT [16:12] refresh_to_x1_x32
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] Reserved
        uint32_t REFRESH_MARGIN              :4;      ///<BIT [23:20] refresh_margin
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Rfshctl0_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REFRESH_TIMER_LR_OFFSET_X32 :11;     ///<BIT [10:0] refresh_timer_lr_offset_x32
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] Reserved
    } b;
} Rfshctl4_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIS_AUTO_REFRESH            :1;      ///<BIT [0] dis_auto_refresh
        uint32_t REFRESH_UPDATE_LEVEL        :1;      ///<BIT [1] refresh_update_level
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] Reserved
        uint32_t REFRESH_MODE                :3;      ///<BIT [6:4] refresh_mode
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] Reserved
    } b;
} Rfshctl3_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_RFC_MIN                   :10;     ///<BIT [9:0] t_rfc_min
        uint32_t RSVD_10_14                  :5;      ///<BIT [14:10] Reserved
        uint32_t LPDDR3_TREFBW_EN            :1;      ///<BIT [15] lpddr3_trefbw_en
        uint32_t T_RFC_NOM_X1_X32            :12;     ///<BIT [27:16] t_rfc_nom_x1_x32
        uint32_t RSVD_28_30                  :3;      ///<BIT [30:28] Reserved
        uint32_t T_RFC_NOM_X1_SEL            :1;      ///<BIT [31] t_rfc_nom_x1_sel
    } b;
} Rfshtmg_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_RFC_MIN_DLR               :8;      ///<BIT [7:0] t_rfc_min_dlr
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] Reserved
        uint32_t T_PBR2PBR                   :8;      ///<BIT [23:16] t_pbr2pbr
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Rfshtmg1_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_MODE                    :3;      ///<BIT [2:0] ecc_mode
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t DIS_SCRUB                   :1;      ///<BIT [4] dis_scrub
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved
    } b;
} Ecccfg0_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATA_POISON_EN              :1;      ///<BIT [0] data_poison_en
        uint32_t DATA_POISON_BIT             :1;      ///<BIT [1] data_poison_bit
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] Reserved
    } b;
} Ecccfg1_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORRECTED_BIT_NUM       :7;      ///<BIT [6:0] ecc_corrected_bit_num
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t ECC_CORRECTED_ERR           :4;      ///<BIT [11:8] ecc_corrected_err
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ECC_UNCORRECTED_ERR         :4;      ///<BIT [19:16] ecc_uncorrected_err
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] Reserved
    } b;
} Eccstat_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORRECTED_ERR_CLR       :1;      ///<BIT [0] ecc_corrected_err_clr
        uint32_t ECC_UNCORRECTED_ERR_CLR     :1;      ///<BIT [1] ecc_uncorrected_err_clr
        uint32_t ECC_CORR_ERR_CNT_CLR        :1;      ///<BIT [2] ecc_corr_err_cnt_clr
        uint32_t ECC_UNCORR_ERR_CNT_CLR      :1;      ///<BIT [3] ecc_uncorr_err_cnt_clr
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ECC_CORRECTED_ERR_INTR_EN   :1;      ///<BIT [8] ecc_corrected_err_intr_en
        uint32_t ECC_UNCORRECTED_ERR_INTR_EN :1;      ///<BIT [9] ecc_uncorrected_err_intr_en
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t ECC_CORRECTED_ERR_INTR_FORCE :1;      ///<BIT [16] ecc_corrected_err_intr_force
        uint32_t ECC_UNCORRECTED_ERR_INTR_FORCE :1;      ///<BIT [17] ecc_uncorrected_err_intr_force
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] Reserved
    } b;
} Eccctl_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORR_ERR_CNT            :16;     ///<BIT [15:0] ecc_corr_err_cnt
        uint32_t ECC_UNCORR_ERR_CNT          :16;     ///<BIT [31:16] ecc_uncorr_err_cnt
    } b;
} Eccerrcnt_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORR_ROW                :18;     ///<BIT [17:0] ecc_corr_row
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t ECC_CORR_RANK               :2;      ///<BIT [25:24] ecc_corr_rank
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} Ecccaddr0_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORR_COL                :12;     ///<BIT [11:0] ecc_corr_col
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ECC_CORR_BANK               :3;      ///<BIT [18:16] ecc_corr_bank
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] Reserved
        uint32_t ECC_CORR_BG                 :2;      ///<BIT [25:24] ecc_corr_bg
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] Reserved
        uint32_t ECC_CORR_CID                :2;      ///<BIT [29:28] ecc_corr_cid
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Ecccaddr1_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORR_SYNDROMES_71_64    :8;      ///<BIT [7:0] ecc_corr_syndromes_71_64
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Ecccsyn2_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_CORR_BIT_MASK_71_64     :8;      ///<BIT [7:0] ecc_corr_bit_mask_71_64
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Eccbitmask2_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_UNCORR_ROW              :18;     ///<BIT [17:0] ecc_uncorr_row
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t ECC_UNCORR_RANK             :2;      ///<BIT [25:24] ecc_uncorr_rank
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} Eccuaddr0_t;

/// @brief 0xA8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_UNCORR_COL              :12;     ///<BIT [11:0] ecc_uncorr_col
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ECC_UNCORR_BANK             :3;      ///<BIT [18:16] ecc_uncorr_bank
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] Reserved
        uint32_t ECC_UNCORR_BG               :2;      ///<BIT [25:24] ecc_uncorr_bg
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] Reserved
        uint32_t ECC_UNCORR_CID              :2;      ///<BIT [29:28] ecc_uncorr_cid
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Eccuaddr1_t;

/// @brief 0xB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_UNCORR_SYNDROMES_71_64  :8;      ///<BIT [7:0] ecc_uncorr_syndromes_71_64
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Eccusyn2_t;

/// @brief 0xB8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_POISON_COL              :12;     ///<BIT [11:0] ecc_poison_col
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ECC_POISON_CID              :2;      ///<BIT [17:16] ecc_poison_cid
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t ECC_POISON_RANK             :2;      ///<BIT [25:24] ecc_poison_rank
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} Eccpoisonaddr0_t;

/// @brief 0xBC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_POISON_ROW              :18;     ///<BIT [17:0] ecc_poison_row
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t ECC_POISON_BANK             :3;      ///<BIT [26:24] ecc_poison_bank
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t ECC_POISON_BG               :2;      ///<BIT [29:28] ecc_poison_bg
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Eccpoisonaddr1_t;

/// @brief 0xC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_ALERT_ERR_INT_EN        :1;      ///<BIT [0] dfi_alert_err_int_en
        uint32_t DFI_ALERT_ERR_INT_CLR       :1;      ///<BIT [1] dfi_alert_err_int_clr
        uint32_t DFI_ALERT_ERR_CNT_CLR       :1;      ///<BIT [2] dfi_alert_err_cnt_clr
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} Crcparctl0_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PARITY_ENABLE               :1;      ///<BIT [0] parity_enable
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t CRC_ENABLE                  :1;      ///<BIT [4] crc_enable
        uint32_t RSVD_5_6                    :2;      ///<BIT [6:5] Reserved
        uint32_t CRC_INC_DM                  :1;      ///<BIT [7] crc_inc_dm
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] Reserved
        uint32_t CAPARITY_DISABLE_BEFORE_SR  :1;      ///<BIT [12] caparity_disable_before_sr
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} Crcparctl1_t;

/// @brief 0xCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_ALERT_ERR_CNT           :16;     ///<BIT [15:0] dfi_alert_err_cnt
        uint32_t DFI_ALERT_ERR_INT           :1;      ///<BIT [16] dfi_alert_err_int
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] Reserved
    } b;
} Crcparstat_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRE_CKE_X1024               :12;     ///<BIT [11:0] pre_cke_x1024
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t POST_CKE_X1024              :10;     ///<BIT [25:16] post_cke_x1024
        uint32_t RSVD_26_29                  :4;      ///<BIT [29:26] Reserved
        uint32_t SKIP_DRAM_INIT              :2;      ///<BIT [31:30] skip_dram_init
    } b;
} Init0_t;

/// @brief 0xD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRE_OCD_X32                 :4;      ///<BIT [3:0] pre_ocd_x32
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t DRAM_RSTN_X1024             :9;      ///<BIT [24:16] dram_rstn_x1024
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] Reserved
    } b;
} Init1_t;

/// @brief 0xD8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MIN_STABLE_CLOCK_X1         :4;      ///<BIT [3:0] min_stable_clock_x1
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t IDLE_AFTER_RESET_X32        :8;      ///<BIT [15:8] idle_after_reset_x32
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} Init2_t;

/// @brief 0xE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_AUTO_INIT_X1024         :10;     ///<BIT [9:0] max_auto_init_x1024
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t DEV_ZQINIT_X32              :8;      ///<BIT [23:16] dev_zqinit_x32
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Init5_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIMM_STAGGER_CS_EN          :1;      ///<BIT [0] dimm_stagger_cs_en
        uint32_t DIMM_ADDR_MIRR_EN           :1;      ///<BIT [1] dimm_addr_mirr_en
        uint32_t DIMM_OUTPUT_INV_EN          :1;      ///<BIT [2] dimm_output_inv_en
        uint32_t MRS_A17_EN                  :1;      ///<BIT [3] mrs_a17_en
        uint32_t MRS_BG1_EN                  :1;      ///<BIT [4] mrs_bg1_en
        uint32_t DIMM_DIS_BG_MIRRORING       :1;      ///<BIT [5] dimm_dis_bg_mirroring
        uint32_t LRDIMM_BCOM_CMD_PROT        :1;      ///<BIT [6] lrdimm_bcom_cmd_prot
        uint32_t RSVD_7_11                   :5;      ///<BIT [11:7] Reserved
        uint32_t RCD_WEAK_DRIVE              :1;      ///<BIT [12] rcd_weak_drive
        uint32_t RCD_A_OUTPUT_DISABLED       :1;      ///<BIT [13] rcd_a_output_disabled
        uint32_t RCD_B_OUTPUT_DISABLED       :1;      ///<BIT [14] rcd_b_output_disabled
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} Dimmctl_t;

/// @brief 0xF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_RANK_RD                 :4;      ///<BIT [3:0] max_rank_rd
        uint32_t DIFF_RANK_RD_GAP            :4;      ///<BIT [7:4] diff_rank_rd_gap
        uint32_t DIFF_RANK_WR_GAP            :4;      ///<BIT [11:8] diff_rank_wr_gap
        uint32_t MAX_RANK_WR                 :4;      ///<BIT [15:12] max_rank_wr
        uint32_t MAX_LOGICAL_RANK_RD         :4;      ///<BIT [19:16] max_logical_rank_rd
        uint32_t MAX_LOGICAL_RANK_WR         :4;      ///<BIT [23:20] max_logical_rank_wr
        uint32_t DIFF_RANK_RD_GAP_MSB        :1;      ///<BIT [24] diff_rank_rd_gap_msb
        uint32_t RSVD_25                     :1;      ///<BIT [25] Reserved
        uint32_t DIFF_RANK_WR_GAP_MSB        :1;      ///<BIT [26] diff_rank_wr_gap_msb
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] Reserved
    } b;
} Rankctl_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_RAS_MIN                   :6;      ///<BIT [5:0] t_ras_min
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t T_RAS_MAX                   :7;      ///<BIT [14:8] t_ras_max
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t T_FAW                       :6;      ///<BIT [21:16] t_faw
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t WR2PRE                      :7;      ///<BIT [30:24] wr2pre
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Dramtmg0_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_RC                        :7;      ///<BIT [6:0] t_rc
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t RD2PRE                      :6;      ///<BIT [13:8] rd2pre
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t T_XP                        :5;      ///<BIT [20:16] t_xp
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} Dramtmg1_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR2RD                       :6;      ///<BIT [5:0] wr2rd
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t RD2WR                       :6;      ///<BIT [13:8] rd2wr
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t READ_LATENCY                :6;      ///<BIT [21:16] read_latency
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t WRITE_LATENCY               :6;      ///<BIT [29:24] write_latency
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Dramtmg2_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_MOD                       :10;     ///<BIT [9:0] t_mod
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t T_MRD                       :6;      ///<BIT [17:12] t_mrd
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] Reserved
        uint32_t T_MRW                       :10;     ///<BIT [29:20] t_mrw
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Dramtmg3_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_RP                        :5;      ///<BIT [4:0] t_rp
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t T_RRD                       :4;      ///<BIT [11:8] t_rrd
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t T_CCD                       :4;      ///<BIT [19:16] t_ccd
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t T_RCD                       :5;      ///<BIT [28:24] t_rcd
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} Dramtmg4_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_CKE                       :5;      ///<BIT [4:0] t_cke
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t T_CKESR                     :6;      ///<BIT [13:8] t_ckesr
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t T_CKSRE                     :4;      ///<BIT [19:16] t_cksre
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t T_CKSRX                     :4;      ///<BIT [27:24] t_cksrx
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Dramtmg5_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_CKCSX                     :4;      ///<BIT [3:0] t_ckcsx
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t T_CKDPDX                    :4;      ///<BIT [19:16] t_ckdpdx
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t T_CKDPDE                    :4;      ///<BIT [27:24] t_ckdpde
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Dramtmg6_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_CKPDX                     :4;      ///<BIT [3:0] t_ckpdx
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t T_CKPDE                     :4;      ///<BIT [11:8] t_ckpde
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Dramtmg7_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_XS_X32                    :7;      ///<BIT [6:0] t_xs_x32
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t T_XS_DLL_X32                :7;      ///<BIT [14:8] t_xs_dll_x32
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t T_XS_ABORT_X32              :7;      ///<BIT [22:16] t_xs_abort_x32
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t T_XS_FAST_X32               :7;      ///<BIT [30:24] t_xs_fast_x32
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Dramtmg8_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR2RD_S                     :6;      ///<BIT [5:0] wr2rd_s
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t T_RRD_S                     :4;      ///<BIT [11:8] t_rrd_s
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t T_CCD_S                     :3;      ///<BIT [18:16] t_ccd_s
        uint32_t RSVD_19_29                  :11;     ///<BIT [29:19] Reserved
        uint32_t DDR4_WR_PREAMBLE            :1;      ///<BIT [30] ddr4_wr_preamble
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Dramtmg9_t;

/// @brief 0x128
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_GEAR_HOLD                 :2;      ///<BIT [1:0] t_gear_hold
        uint32_t T_GEAR_SETUP                :2;      ///<BIT [3:2] t_gear_setup
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t T_CMD_GEAR                  :5;      ///<BIT [12:8] t_cmd_gear
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t T_SYNC_GEAR                 :5;      ///<BIT [20:16] t_sync_gear
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} Dramtmg10_t;

/// @brief 0x12C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_CKMPE                     :5;      ///<BIT [4:0] t_ckmpe
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t T_MPX_S                     :2;      ///<BIT [9:8] t_mpx_s
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t T_MPX_LH                    :5;      ///<BIT [20:16] t_mpx_lh
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t POST_MPSM_GAP_X32           :7;      ///<BIT [30:24] post_mpsm_gap_x32
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Dramtmg11_t;

/// @brief 0x130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_MRD_PDA                   :5;      ///<BIT [4:0] t_mrd_pda
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] Reserved
        uint32_t T_CMDCKE                    :2;      ///<BIT [17:16] t_cmdcke
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t T_WR_MPR                    :6;      ///<BIT [29:24] t_wr_mpr
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Dramtmg12_t;

/// @brief 0x134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_PPD                       :3;      ///<BIT [2:0] t_ppd
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] Reserved
        uint32_t T_CCD_MW                    :6;      ///<BIT [21:16] t_ccd_mw
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t ODTLOFF                     :7;      ///<BIT [30:24] odtloff
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Dramtmg13_t;

/// @brief 0x138
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_XSR                       :12;     ///<BIT [11:0] t_xsr
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Dramtmg14_t;

/// @brief 0x13C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_STAB_X32                  :8;      ///<BIT [7:0] t_stab_x32
        uint32_t RSVD_8_30                   :23;     ///<BIT [30:8] Reserved
        uint32_t EN_DFI_LP_T_STAB            :1;      ///<BIT [31] en_dfi_lp_t_stab
    } b;
} Dramtmg15_t;

/// @brief 0x140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_CCD_DLR                   :3;      ///<BIT [2:0] t_ccd_dlr
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] Reserved
        uint32_t T_RRD_DLR                   :3;      ///<BIT [10:8] t_rrd_dlr
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] Reserved
        uint32_t T_FAW_DLR                   :5;      ///<BIT [20:16] t_faw_dlr
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} Dramtmg16_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_ZQ_SHORT_NOP              :10;     ///<BIT [9:0] t_zq_short_nop
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t T_ZQ_LONG_NOP               :11;     ///<BIT [26:16] t_zq_long_nop
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t DIS_MPSMX_ZQCL              :1;      ///<BIT [28] dis_mpsmx_zqcl
        uint32_t ZQ_RESISTOR_SHARED          :1;      ///<BIT [29] zq_resistor_shared
        uint32_t DIS_SRX_ZQCL                :1;      ///<BIT [30] dis_srx_zqcl
        uint32_t DIS_AUTO_ZQ                 :1;      ///<BIT [31] dis_auto_zq
    } b;
} Zqctl0_t;

/// @brief 0x184
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_ZQ_SHORT_INTERVAL_X1024   :20;     ///<BIT [19:0] t_zq_short_interval_x1024
        uint32_t T_ZQ_RESET_NOP              :10;     ///<BIT [29:20] t_zq_reset_nop
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Zqctl1_t;

/// @brief 0x188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZQ_RESET                    :1;      ///<BIT [0] zq_reset
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Zqctl2_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZQ_RESET_BUSY               :1;      ///<BIT [0] zq_reset_busy
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Zqstat_t;

/// @brief 0x190
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_TPHY_WRLAT              :6;      ///<BIT [5:0] dfi_tphy_wrlat
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t DFI_TPHY_WRDATA             :6;      ///<BIT [13:8] dfi_tphy_wrdata
        uint32_t RSVD_14                     :1;      ///<BIT [14] Reserved
        uint32_t DFI_WRDATA_USE_DFI_PHY_CLK  :1;      ///<BIT [15] dfi_wrdata_use_dfi_phy_clk
        uint32_t DFI_T_RDDATA_EN             :7;      ///<BIT [22:16] dfi_t_rddata_en
        uint32_t DFI_RDDATA_USE_DFI_PHY_CLK  :1;      ///<BIT [23] dfi_rddata_use_dfi_phy_clk
        uint32_t DFI_T_CTRL_DELAY            :5;      ///<BIT [28:24] dfi_t_ctrl_delay
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} Dfitmg0_t;

/// @brief 0x194
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_T_DRAM_CLK_ENABLE       :5;      ///<BIT [4:0] dfi_t_dram_clk_enable
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t DFI_T_DRAM_CLK_DISABLE      :5;      ///<BIT [12:8] dfi_t_dram_clk_disable
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t DFI_T_WRDATA_DELAY          :5;      ///<BIT [20:16] dfi_t_wrdata_delay
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t DFI_T_PARIN_LAT             :2;      ///<BIT [25:24] dfi_t_parin_lat
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] Reserved
        uint32_t DFI_T_CMD_LAT               :4;      ///<BIT [31:28] dfi_t_cmd_lat
    } b;
} Dfitmg1_t;

/// @brief 0x198
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_LP_EN_PD                :1;      ///<BIT [0] dfi_lp_en_pd
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t DFI_LP_WAKEUP_PD            :4;      ///<BIT [7:4] dfi_lp_wakeup_pd
        uint32_t DFI_LP_EN_SR                :1;      ///<BIT [8] dfi_lp_en_sr
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] Reserved
        uint32_t DFI_LP_WAKEUP_SR            :4;      ///<BIT [15:12] dfi_lp_wakeup_sr
        uint32_t DFI_LP_EN_DPD               :1;      ///<BIT [16] dfi_lp_en_dpd
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] Reserved
        uint32_t DFI_LP_WAKEUP_DPD           :4;      ///<BIT [23:20] dfi_lp_wakeup_dpd
        uint32_t DFI_TLP_RESP                :5;      ///<BIT [28:24] dfi_tlp_resp
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} Dfilpcfg0_t;

/// @brief 0x19C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_LP_EN_MPSM              :1;      ///<BIT [0] dfi_lp_en_mpsm
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t DFI_LP_WAKEUP_MPSM          :4;      ///<BIT [7:4] dfi_lp_wakeup_mpsm
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Dfilpcfg1_t;

/// @brief 0x1A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_T_CTRLUP_MIN            :10;     ///<BIT [9:0] dfi_t_ctrlup_min
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t DFI_T_CTRLUP_MAX            :10;     ///<BIT [25:16] dfi_t_ctrlup_max
        uint32_t RSVD_26_28                  :3;      ///<BIT [28:26] Reserved
        uint32_t CTRLUPD_PRE_SRX             :1;      ///<BIT [29] ctrlupd_pre_srx
        uint32_t DIS_AUTO_CTRLUPD_SRX        :1;      ///<BIT [30] dis_auto_ctrlupd_srx
        uint32_t DIS_AUTO_CTRLUPD            :1;      ///<BIT [31] dis_auto_ctrlupd
    } b;
} Dfiupd0_t;

/// @brief 0x1A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_T_CTRLUPD_INTERVAL_MAX_X1024 :8;      ///<BIT [7:0] dfi_t_ctrlupd_interval_max_x1024
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] Reserved
        uint32_t DFI_T_CTRLUPD_INTERVAL_MIN_X1024 :8;      ///<BIT [23:16] dfi_t_ctrlupd_interval_min_x1024
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] Reserved
    } b;
} Dfiupd1_t;

/// @brief 0x1A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_30                   :31;     ///<BIT [30:0] Reserved
        uint32_t DFI_PHYUPD_EN               :1;      ///<BIT [31] dfi_phyupd_en
    } b;
} Dfiupd2_t;

/// @brief 0x1B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_INIT_COMPLETE_EN        :1;      ///<BIT [0] dfi_init_complete_en
        uint32_t PHY_DBI_MODE                :1;      ///<BIT [1] phy_dbi_mode
        uint32_t DFI_DATA_CS_POLARITY        :1;      ///<BIT [2] dfi_data_cs_polarity
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t CTL_IDLE_EN                 :1;      ///<BIT [4] ctl_idle_en
        uint32_t DFI_INIT_START              :1;      ///<BIT [5] dfi_init_start
        uint32_t DIS_DYN_ADR_TRI             :1;      ///<BIT [6] dis_dyn_adr_tri
        uint32_t LP_OPTIMIZED_WRITE          :1;      ///<BIT [7] lp_optimized_write
        uint32_t DFI_FREQUENCY               :5;      ///<BIT [12:8] dfi_frequency
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] Reserved
    } b;
} Dfimisc_t;

/// @brief 0x1B4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_TPHY_WRCSLAT            :6;      ///<BIT [5:0] dfi_tphy_wrcslat
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t DFI_TPHY_RDCSLAT            :7;      ///<BIT [14:8] dfi_tphy_rdcslat
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} Dfitmg2_t;

/// @brief 0x1B8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_T_GEARDOWN_DELAY        :5;      ///<BIT [4:0] dfi_t_geardown_delay
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved
    } b;
} Dfitmg3_t;

/// @brief 0x1BC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_INIT_COMPLETE           :1;      ///<BIT [0] dfi_init_complete
        uint32_t DFI_LP_ACK                  :1;      ///<BIT [1] dfi_lp_ack
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] Reserved
    } b;
} Dfistat_t;

/// @brief 0x1C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DM_EN                       :1;      ///<BIT [0] dm_en
        uint32_t WR_DBI_EN                   :1;      ///<BIT [1] wr_dbi_en
        uint32_t RD_DBI_EN                   :1;      ///<BIT [2] rd_dbi_en
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} Dbictl_t;

/// @brief 0x1C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_PHYMSTR_EN              :1;      ///<BIT [0] dfi_phymstr_en
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Dfiphymstr_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_BANK_B0             :6;      ///<BIT [5:0] addrmap_bank_b0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t ADDRMAP_BANK_B1             :6;      ///<BIT [13:8] addrmap_bank_b1
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t ADDRMAP_BANK_B2             :6;      ///<BIT [21:16] addrmap_bank_b2
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} Addrmap1_t;

/// @brief 0x208
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_COL_B2              :4;      ///<BIT [3:0] addrmap_col_b2
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ADDRMAP_COL_B3              :5;      ///<BIT [12:8] addrmap_col_b3
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t ADDRMAP_COL_B4              :4;      ///<BIT [19:16] addrmap_col_b4
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t ADDRMAP_COL_B5              :4;      ///<BIT [27:24] addrmap_col_b5
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Addrmap2_t;

/// @brief 0x20C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_COL_B6              :5;      ///<BIT [4:0] addrmap_col_b6
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t ADDRMAP_COL_B7              :5;      ///<BIT [12:8] addrmap_col_b7
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t ADDRMAP_COL_B8              :5;      ///<BIT [20:16] addrmap_col_b8
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t ADDRMAP_COL_B9              :5;      ///<BIT [28:24] addrmap_col_b9
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} Addrmap3_t;

/// @brief 0x218
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_ROW_B12             :4;      ///<BIT [3:0] addrmap_row_b12
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ADDRMAP_ROW_B13             :4;      ///<BIT [11:8] addrmap_row_b13
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t ADDRMAP_ROW_B14             :4;      ///<BIT [19:16] addrmap_row_b14
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] Reserved
        uint32_t ADDRMAP_ROW_B15             :4;      ///<BIT [27:24] addrmap_row_b15
        uint32_t RSVD_28                     :1;      ///<BIT [28] Reserved
        uint32_t LPDDR4_3GB_6GB_12GB         :2;      ///<BIT [30:29] lpddr4_3gb_6gb_12gb
        uint32_t LPDDR3_6GB_12GB             :1;      ///<BIT [31] lpddr3_6gb_12gb
    } b;
} Addrmap6_t;

/// @brief 0x21C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_ROW_B16             :4;      ///<BIT [3:0] addrmap_row_b16
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ADDRMAP_ROW_B17             :4;      ///<BIT [11:8] addrmap_row_b17
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Addrmap7_t;

/// @brief 0x220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_BG_B0               :6;      ///<BIT [5:0] addrmap_bg_b0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t ADDRMAP_BG_B1               :6;      ///<BIT [13:8] addrmap_bg_b1
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} Addrmap8_t;

/// @brief 0x22C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRMAP_ROW_B10             :4;      ///<BIT [3:0] addrmap_row_b10
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t ADDRMAP_CID_B0              :5;      ///<BIT [12:8] addrmap_cid_b0
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] Reserved
        uint32_t ADDRMAP_CID_B1              :5;      ///<BIT [20:16] addrmap_cid_b1
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} Addrmap11_t;

/// @brief 0x240
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] Reserved
        uint32_t RD_ODT_DELAY                :5;      ///<BIT [6:2] rd_odt_delay
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t RD_ODT_HOLD                 :4;      ///<BIT [11:8] rd_odt_hold
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t WR_ODT_DELAY                :5;      ///<BIT [20:16] wr_odt_delay
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t WR_ODT_HOLD                 :4;      ///<BIT [27:24] wr_odt_hold
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] Reserved
    } b;
} Odtcfg_t;

/// @brief 0x244
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANK0_WR_ODT                :4;      ///<BIT [3:0] rank0_wr_odt
        uint32_t RANK0_RD_ODT                :4;      ///<BIT [7:4] rank0_rd_odt
        uint32_t RANK1_WR_ODT                :4;      ///<BIT [11:8] rank1_wr_odt
        uint32_t RANK1_RD_ODT                :4;      ///<BIT [15:12] rank1_rd_odt
        uint32_t RANK2_WR_ODT                :4;      ///<BIT [19:16] rank2_wr_odt
        uint32_t RANK2_RD_ODT                :4;      ///<BIT [23:20] rank2_rd_odt
        uint32_t RANK3_WR_ODT                :4;      ///<BIT [27:24] rank3_wr_odt
        uint32_t RANK3_RD_ODT                :4;      ///<BIT [31:28] rank3_rd_odt
    } b;
} Odtmap_t;

/// @brief 0x250
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] Reserved
        uint32_t PREFER_WRITE                :1;      ///<BIT [1] prefer_write
        uint32_t PAGECLOSE                   :1;      ///<BIT [2] pageclose
        uint32_t RSVD_3_6                    :4;      ///<BIT [6:3] Reserved
        uint32_t AUTOPRE_RMW                 :1;      ///<BIT [7] autopre_rmw
        uint32_t LPR_NUM_ENTRIES             :5;      ///<BIT [12:8] lpr_num_entries
        uint32_t RSVD_13_14                  :2;      ///<BIT [14:13] Reserved
        uint32_t LPDDR4_OPT_ACT_TIMING       :1;      ///<BIT [15] lpddr4_opt_act_timing
        uint32_t GO2CRITICAL_HYSTERESIS      :8;      ///<BIT [23:16] go2critical_hysteresis
        uint32_t RDWR_IDLE_GAP               :7;      ///<BIT [30:24] rdwr_idle_gap
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} Sched_t;

/// @brief 0x254
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAGECLOSE_TIMER             :8;      ///<BIT [7:0] pageclose_timer
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Sched1_t;

/// @brief 0x25C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HPR_MAX_STARVE              :16;     ///<BIT [15:0] hpr_max_starve
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] Reserved
        uint32_t HPR_XACT_RUN_LENGTH         :8;      ///<BIT [31:24] hpr_xact_run_length
    } b;
} Perfhpr1_t;

/// @brief 0x264
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LPR_MAX_STARVE              :16;     ///<BIT [15:0] lpr_max_starve
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] Reserved
        uint32_t LPR_XACT_RUN_LENGTH         :8;      ///<BIT [31:24] lpr_xact_run_length
    } b;
} Perflpr1_t;

/// @brief 0x26C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W_MAX_STARVE                :16;     ///<BIT [15:0] w_max_starve
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] Reserved
        uint32_t W_XACT_RUN_LENGTH           :8;      ///<BIT [31:24] w_xact_run_length
    } b;
} Perfwr1_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIS_WC                      :1;      ///<BIT [0] dis_wc
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t DIS_COLLISION_PAGE_OPT      :1;      ///<BIT [4] dis_collision_page_opt
        uint32_t RSVD_5                      :1;      ///<BIT [5] Reserved
        uint32_t DIS_MAX_RANK_RD_OPT         :1;      ///<BIT [6] dis_max_rank_rd_opt
        uint32_t DIS_MAX_RANK_WR_OPT         :1;      ///<BIT [7] dis_max_rank_wr_opt
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Dbg0_t;

/// @brief 0x304
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DIS_DQ                      :1;      ///<BIT [0] dis_dq
        uint32_t DIS_HIF                     :1;      ///<BIT [1] dis_hif
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] Reserved
    } b;
} Dbg1_t;

/// @brief 0x308
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DBG_HPR_Q_DEPTH             :6;      ///<BIT [5:0] dbg_hpr_q_depth
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t DBG_LPR_Q_DEPTH             :6;      ///<BIT [13:8] dbg_lpr_q_depth
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t DBG_W_Q_DEPTH               :6;      ///<BIT [21:16] dbg_w_q_depth
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t DBG_STALL                   :1;      ///<BIT [24] dbg_stall
        uint32_t DBG_RD_Q_EMPTY              :1;      ///<BIT [25] dbg_rd_q_empty
        uint32_t DBG_WR_Q_EMPTY              :1;      ///<BIT [26] dbg_wr_q_empty
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t RD_DATA_PIPELINE_EMPTY      :1;      ///<BIT [28] rd_data_pipeline_empty
        uint32_t WR_DATA_PIPELINE_EMPTY      :1;      ///<BIT [29] wr_data_pipeline_empty
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] Reserved
    } b;
} Dbgcam_t;

/// @brief 0x30C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANK0_REFRESH               :1;      ///<BIT [0] rank0_refresh
        uint32_t RANK1_REFRESH               :1;      ///<BIT [1] rank1_refresh
        uint32_t RANK2_REFRESH               :1;      ///<BIT [2] rank2_refresh
        uint32_t RANK3_REFRESH               :1;      ///<BIT [3] rank3_refresh
        uint32_t ZQ_CALIB_SHORT              :1;      ///<BIT [4] zq_calib_short
        uint32_t CTRLUPD                     :1;      ///<BIT [5] ctrlupd
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t RANK4_REFRESH               :1;      ///<BIT [8] rank4_refresh
        uint32_t RANK5_REFRESH               :1;      ///<BIT [9] rank5_refresh
        uint32_t RANK6_REFRESH               :1;      ///<BIT [10] rank6_refresh
        uint32_t RANK7_REFRESH               :1;      ///<BIT [11] rank7_refresh
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Dbgcmd_t;

/// @brief 0x310
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RANK0_REFRESH_BUSY          :1;      ///<BIT [0] rank0_refresh_busy
        uint32_t RANK1_REFRESH_BUSY          :1;      ///<BIT [1] rank1_refresh_busy
        uint32_t RANK2_REFRESH_BUSY          :1;      ///<BIT [2] rank2_refresh_busy
        uint32_t RANK3_REFRESH_BUSY          :1;      ///<BIT [3] rank3_refresh_busy
        uint32_t ZQ_CALIB_SHORT_BUSY         :1;      ///<BIT [4] zq_calib_short_busy
        uint32_t CTRLUPD_BUSY                :1;      ///<BIT [5] ctrlupd_busy
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] Reserved
        uint32_t RANK4_REFRESH_BUSY          :1;      ///<BIT [8] rank4_refresh_busy
        uint32_t RANK5_REFRESH_BUSY          :1;      ///<BIT [9] rank5_refresh_busy
        uint32_t RANK6_REFRESH_BUSY          :1;      ///<BIT [10] rank6_refresh_busy
        uint32_t RANK7_REFRESH_BUSY          :1;      ///<BIT [11] rank7_refresh_busy
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Dbgstat_t;

/// @brief 0x320
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_DONE                     :1;      ///<BIT [0] sw_done
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Swctl_t;

/// @brief 0x324
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_DONE_ACK                 :1;      ///<BIT [0] sw_done_ack
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Swstat_t;

/// @brief 0x328
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SW_STATIC_UNLOCK            :1;      ///<BIT [0] sw_static_unlock
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Swctlstatic_t;

/// @brief 0x330
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OC_PARITY_EN                :1;      ///<BIT [0] oc_parity_en
        uint32_t OC_PARITY_TYPE              :1;      ///<BIT [1] oc_parity_type
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] Reserved
        uint32_t PAR_WDATA_ERR_INTR_EN       :1;      ///<BIT [4] par_wdata_err_intr_en
        uint32_t PAR_WDATA_SLVERR_EN         :1;      ///<BIT [5] par_wdata_slverr_en
        uint32_t PAR_WDATA_ERR_INTR_CLR      :1;      ///<BIT [6] par_wdata_err_intr_clr
        uint32_t PAR_WDATA_ERR_INTR_FORCE    :1;      ///<BIT [7] par_wdata_err_intr_force
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] Reserved
        uint32_t PAR_RDATA_SLVERR_EN         :1;      ///<BIT [12] par_rdata_slverr_en
        uint32_t PAR_RDATA_ERR_INTR_EN       :1;      ///<BIT [13] par_rdata_err_intr_en
        uint32_t PAR_RDATA_ERR_INTR_CLR      :1;      ///<BIT [14] par_rdata_err_intr_clr
        uint32_t PAR_RDATA_ERR_INTR_FORCE    :1;      ///<BIT [15] par_rdata_err_intr_force
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] Reserved
        uint32_t PAR_ADDR_SLVERR_EN          :1;      ///<BIT [20] par_addr_slverr_en
        uint32_t PAR_WADDR_ERR_INTR_EN       :1;      ///<BIT [21] par_waddr_err_intr_en
        uint32_t PAR_WADDR_ERR_INTR_CLR      :1;      ///<BIT [22] par_waddr_err_intr_clr
        uint32_t PAR_RADDR_ERR_INTR_EN       :1;      ///<BIT [23] par_raddr_err_intr_en
        uint32_t PAR_RADDR_ERR_INTR_CLR      :1;      ///<BIT [24] par_raddr_err_intr_clr
        uint32_t PAR_WADDR_ERR_INTR_FORCE    :1;      ///<BIT [25] par_waddr_err_intr_force
        uint32_t PAR_RADDR_ERR_INTR_FORCE    :1;      ///<BIT [26] par_raddr_err_intr_force
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] Reserved
    } b;
} Ocparcfg0_t;

/// @brief 0x334
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAR_POISON_EN               :1;      ///<BIT [0] par_poison_en
        uint32_t RSVD_1                      :1;      ///<BIT [1] Reserved
        uint32_t PAR_POISON_LOC_RD_DFI       :1;      ///<BIT [2] par_poison_loc_rd_dfi
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t PAR_POISON_LOC_RD_PORT      :4;      ///<BIT [7:4] par_poison_loc_rd_port
        uint32_t PAR_POISON_LOC_WR_PORT      :4;      ///<BIT [11:8] par_poison_loc_wr_port
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t PAR_POISON_BYTE_NUM         :5;      ///<BIT [20:16] par_poison_byte_num
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] Reserved
    } b;
} Ocparcfg1_t;

/// @brief 0x340
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAR_WDATA_OUT_ERR_INTR      :1;      ///<BIT [0] par_wdata_out_err_intr
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] Reserved
        uint32_t PAR_RDATA_LOG_PORT_NUM      :4;      ///<BIT [11:8] par_rdata_log_port_num
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] Reserved
    } b;
} Ocparstat2_t;

/// @brief 0x36C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_POISON_SLVERR_EN         :1;      ///<BIT [0] wr_poison_slverr_en
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t WR_POISON_INTR_EN           :1;      ///<BIT [4] wr_poison_intr_en
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t WR_POISON_INTR_CLR          :1;      ///<BIT [8] wr_poison_intr_clr
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] Reserved
        uint32_t RD_POISON_SLVERR_EN         :1;      ///<BIT [16] rd_poison_slverr_en
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] Reserved
        uint32_t RD_POISON_INTR_EN           :1;      ///<BIT [20] rd_poison_intr_en
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] Reserved
        uint32_t RD_POISON_INTR_CLR          :1;      ///<BIT [24] rd_poison_intr_clr
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] Reserved
    } b;
} Poisoncfg_t;

/// @brief 0x370
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_POISON_INTR_0            :1;      ///<BIT [0] wr_poison_intr_0
        uint32_t WR_POISON_INTR_1            :1;      ///<BIT [1] wr_poison_intr_1
        uint32_t WR_POISON_INTR_2            :1;      ///<BIT [2] wr_poison_intr_2
        uint32_t WR_POISON_INTR_3            :1;      ///<BIT [3] wr_poison_intr_3
        uint32_t WR_POISON_INTR_4            :1;      ///<BIT [4] wr_poison_intr_4
        uint32_t WR_POISON_INTR_5            :1;      ///<BIT [5] wr_poison_intr_5
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] Reserved
        uint32_t RD_POISON_INTR_0            :1;      ///<BIT [16] rd_poison_intr_0
        uint32_t RD_POISON_INTR_1            :1;      ///<BIT [17] rd_poison_intr_1
        uint32_t RD_POISON_INTR_2            :1;      ///<BIT [18] rd_poison_intr_2
        uint32_t RD_POISON_INTR_3            :1;      ///<BIT [19] rd_poison_intr_3
        uint32_t RD_POISON_INTR_4            :1;      ///<BIT [20] rd_poison_intr_4
        uint32_t RD_POISON_INTR_5            :1;      ///<BIT [21] rd_poison_intr_5
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} Poisonstat_t;

/// @brief 0x374
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_SYNDROME_SEL            :3;      ///<BIT [2:0] ecc_syndrome_sel
        uint32_t ECC_ERR_SYMBOL_SEL          :2;      ///<BIT [4:3] ecc_err_symbol_sel
        uint32_t ECC_POISON_BEATS_SEL        :4;      ///<BIT [8:5] ecc_poison_beats_sel
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] Reserved
    } b;
} Adveccindex_t;

/// @brief 0x384
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_POISON_DATA_71_64       :8;      ///<BIT [7:0] ecc_poison_data_71_64
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} Eccpoisonpat2_t;

/// @brief 0x3F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DERATE_TEMP_LIMIT_INTR      :1;      ///<BIT [0] derate_temp_limit_intr
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Deratestat_t;

typedef struct
{
    Mstr_t mstr;                                                            // 0x0 : MSTR / MSTR
    Stat_t stat;                                                            // 0x4 : STAT / STAT
    uint8_t rsvd8[8];                                                       // 0x8 : rsvd_8 / rsvd_8
    Mrctrl0_t mrctrl0;                                                      // 0x10 : MRCTRL0 / MRCTRL0
    Mrctrl1_t mrctrl1;                                                      // 0x14 : MRCTRL1 / MRCTRL1
    Mrstat_t mrstat;                                                        // 0x18 : MRSTAT / MRSTAT
    uint32_t mrctrl2MrDeviceSel;                                            // 0x1C : MRCTRL2 / MRCTRL2
    Derateen_t derateen;                                                    // 0x20 : DERATEEN / DERATEEN
    uint32_t derateintMr4ReadInterval;                                      // 0x24 : DERATEINT / DERATEINT
    uint8_t rsvd28[4];                                                      // 0x28 : rsvd_28 / rsvd_28
    Deratectl_t deratectl;                                                  // 0x2C : DERATECTL / DERATECTL
    Pwrctl_t pwrctl;                                                        // 0x30 : PWRCTL / PWRCTL
    Pwrtmg_t pwrtmg;                                                        // 0x34 : PWRTMG / PWRTMG
    Hwlpctl_t hwlpctl;                                                      // 0x38 : HWLPCTL / HWLPCTL
    uint8_t rsvd3c[20];                                                     // 0x3C : rsvd_3c / rsvd_3c
    Rfshctl0_t rfshctl0;                                                    // 0x50 : RFSHCTL0 / RFSHCTL0
    Rfshctl1_t rfshctl1[2];                                                 // 0x54 : RFSHCTL1 / RFSHCTL1
    Rfshctl4_t rfshctl4;                                                    // 0x5C : RFSHCTL4 / RFSHCTL4
    Rfshctl3_t rfshctl3;                                                    // 0x60 : RFSHCTL3 / RFSHCTL3
    Rfshtmg_t rfshtmg;                                                      // 0x64 : RFSHTMG / RFSHTMG
    Rfshtmg1_t rfshtmg1;                                                    // 0x68 : RFSHTMG1 / RFSHTMG1
    uint8_t rsvd6c[4];                                                      // 0x6C : rsvd_6c / rsvd_6c
    Ecccfg0_t ecccfg0;                                                      // 0x70 : ECCCFG0 / ECCCFG0
    Ecccfg1_t ecccfg1;                                                      // 0x74 : ECCCFG1 / ECCCFG1
    Eccstat_t eccstat;                                                      // 0x78 : ECCSTAT / ECCSTAT
    Eccctl_t eccctl;                                                        // 0x7C : ECCCTL / ECCCTL
    Eccerrcnt_t eccerrcnt;                                                  // 0x80 : ECCERRCNT / ECCERRCNT
    Ecccaddr0_t ecccaddr0;                                                  // 0x84 : ECCCADDR0 / ECCCADDR0
    Ecccaddr1_t ecccaddr1;                                                  // 0x88 : ECCCADDR1 / ECCCADDR1
    uint32_t ecccsyn0EccCorrSyndromes310;                                   // 0x8C : ECCCSYN0 / ECCCSYN0
    uint32_t ecccsyn1EccCorrSyndromes6332;                                  // 0x90 : ECCCSYN1 / ECCCSYN1
    Ecccsyn2_t ecccsyn2;                                                    // 0x94 : ECCCSYN2 / ECCCSYN2
    uint32_t eccbitmask0EccCorrBitMask310;                                  // 0x98 : ECCBITMASK0 / ECCBITMASK0
    uint32_t eccbitmask1EccCorrBitMask6332;                                 // 0x9C : ECCBITMASK1 / ECCBITMASK1
    Eccbitmask2_t eccbitmask2;                                              // 0xA0 : ECCBITMASK2 / ECCBITMASK2
    Eccuaddr0_t eccuaddr0;                                                  // 0xA4 : ECCUADDR0 / ECCUADDR0
    Eccuaddr1_t eccuaddr1;                                                  // 0xA8 : ECCUADDR1 / ECCUADDR1
    uint32_t eccusyn0EccUncorrSyndromes310;                                 // 0xAC : ECCUSYN0 / ECCUSYN0
    uint32_t eccusyn1EccUncorrSyndromes6332;                                // 0xB0 : ECCUSYN1 / ECCUSYN1
    Eccusyn2_t eccusyn2;                                                    // 0xB4 : ECCUSYN2 / ECCUSYN2
    Eccpoisonaddr0_t eccpoisonaddr0;                                        // 0xB8 : ECCPOISONADDR0 / ECCPOISONADDR0
    Eccpoisonaddr1_t eccpoisonaddr1;                                        // 0xBC : ECCPOISONADDR1 / ECCPOISONADDR1
    Crcparctl0_t crcparctl0;                                                // 0xC0 : CRCPARCTL0 / CRCPARCTL0
    Crcparctl1_t crcparctl1;                                                // 0xC4 : CRCPARCTL1 / CRCPARCTL1
    uint8_t rsvdC8[4];                                                      // 0xC8 : rsvd_c8 / rsvd_c8
    Crcparstat_t crcparstat;                                                // 0xCC : CRCPARSTAT / CRCPARSTAT
    Init0_t init0;                                                          // 0xD0 : INIT0 / INIT0
    Init1_t init1;                                                          // 0xD4 : INIT1 / INIT1
    Init2_t init2;                                                          // 0xD8 : INIT2 / INIT2
    Init3_t init3[2];                                                       // 0xDC : INIT3 / INIT3
    Init5_t init5;                                                          // 0xE4 : INIT5 / INIT5
    Init3_t init6[2];                                                       // 0xE8 : INIT6 / INIT6
    Dimmctl_t dimmctl;                                                      // 0xF0 : DIMMCTL / DIMMCTL
    Rankctl_t rankctl;                                                      // 0xF4 : RANKCTL / RANKCTL
    uint8_t rsvdF8[8];                                                      // 0xF8 : rsvd_f8 / rsvd_f8
    Dramtmg0_t dramtmg0;                                                    // 0x100 : DRAMTMG0 / DRAMTMG0
    Dramtmg1_t dramtmg1;                                                    // 0x104 : DRAMTMG1 / DRAMTMG1
    Dramtmg2_t dramtmg2;                                                    // 0x108 : DRAMTMG2 / DRAMTMG2
    Dramtmg3_t dramtmg3;                                                    // 0x10C : DRAMTMG3 / DRAMTMG3
    Dramtmg4_t dramtmg4;                                                    // 0x110 : DRAMTMG4 / DRAMTMG4
    Dramtmg5_t dramtmg5;                                                    // 0x114 : DRAMTMG5 / DRAMTMG5
    Dramtmg6_t dramtmg6;                                                    // 0x118 : DRAMTMG6 / DRAMTMG6
    Dramtmg7_t dramtmg7;                                                    // 0x11C : DRAMTMG7 / DRAMTMG7
    Dramtmg8_t dramtmg8;                                                    // 0x120 : DRAMTMG8 / DRAMTMG8
    Dramtmg9_t dramtmg9;                                                    // 0x124 : DRAMTMG9 / DRAMTMG9
    Dramtmg10_t dramtmg10;                                                  // 0x128 : DRAMTMG10 / DRAMTMG10
    Dramtmg11_t dramtmg11;                                                  // 0x12C : DRAMTMG11 / DRAMTMG11
    Dramtmg12_t dramtmg12;                                                  // 0x130 : DRAMTMG12 / DRAMTMG12
    Dramtmg13_t dramtmg13;                                                  // 0x134 : DRAMTMG13 / DRAMTMG13
    Dramtmg14_t dramtmg14;                                                  // 0x138 : DRAMTMG14 / DRAMTMG14
    Dramtmg15_t dramtmg15;                                                  // 0x13C : DRAMTMG15 / DRAMTMG15
    Dramtmg16_t dramtmg16;                                                  // 0x140 : DRAMTMG16 / DRAMTMG16
    uint8_t rsvd144[60];                                                    // 0x144 : rsvd_144 / rsvd_144
    Zqctl0_t zqctl0;                                                        // 0x180 : ZQCTL0 / ZQCTL0
    Zqctl1_t zqctl1;                                                        // 0x184 : ZQCTL1 / ZQCTL1
    Zqctl2_t zqctl2;                                                        // 0x188 : ZQCTL2 / ZQCTL2
    Zqstat_t zqstat;                                                        // 0x18C : ZQSTAT / ZQSTAT
    Dfitmg0_t dfitmg0;                                                      // 0x190 : DFITMG0 / DFITMG0
    Dfitmg1_t dfitmg1;                                                      // 0x194 : DFITMG1 / DFITMG1
    Dfilpcfg0_t dfilpcfg0;                                                  // 0x198 : DFILPCFG0 / DFILPCFG0
    Dfilpcfg1_t dfilpcfg1;                                                  // 0x19C : DFILPCFG1 / DFILPCFG1
    Dfiupd0_t dfiupd0;                                                      // 0x1A0 : DFIUPD0 / DFIUPD0
    Dfiupd1_t dfiupd1;                                                      // 0x1A4 : DFIUPD1 / DFIUPD1
    Dfiupd2_t dfiupd2;                                                      // 0x1A8 : DFIUPD2 / DFIUPD2
    uint8_t rsvd1ac[4];                                                     // 0x1AC : rsvd_1ac / rsvd_1ac
    Dfimisc_t dfimisc;                                                      // 0x1B0 : DFIMISC / DFIMISC
    Dfitmg2_t dfitmg2;                                                      // 0x1B4 : DFITMG2 / DFITMG2
    Dfitmg3_t dfitmg3;                                                      // 0x1B8 : DFITMG3 / DFITMG3
    Dfistat_t dfistat;                                                      // 0x1BC : DFISTAT / DFISTAT
    Dbictl_t dbictl;                                                        // 0x1C0 : DBICTL / DBICTL
    Dfiphymstr_t dfiphymstr;                                                // 0x1C4 : DFIPHYMSTR / DFIPHYMSTR
    uint8_t rsvd1c8[56];                                                    // 0x1C8 : rsvd_1c8 / rsvd_1c8
    Addrmap0_t addrmap0;                                                    // 0x200 : ADDRMAP0 / ADDRMAP0
    Addrmap1_t addrmap1;                                                    // 0x204 : ADDRMAP1 / ADDRMAP1
    Addrmap2_t addrmap2;                                                    // 0x208 : ADDRMAP2 / ADDRMAP2
    Addrmap3_t addrmap3;                                                    // 0x20C : ADDRMAP3 / ADDRMAP3
    Addrmap0_t addrmap4;                                                    // 0x210 : ADDRMAP4 / ADDRMAP4
    Addrmap10_t addrmap5;                                                   // 0x214 : ADDRMAP5 / ADDRMAP5
    Addrmap6_t addrmap6;                                                    // 0x218 : ADDRMAP6 / ADDRMAP6
    Addrmap7_t addrmap7;                                                    // 0x21C : ADDRMAP7 / ADDRMAP7
    Addrmap8_t addrmap8;                                                    // 0x220 : ADDRMAP8 / ADDRMAP8
    Addrmap10_t addrmap9[2];                                                // 0x224 : ADDRMAP9 / ADDRMAP9
    Addrmap11_t addrmap11;                                                  // 0x22C : ADDRMAP11 / ADDRMAP11
    uint8_t rsvd230[16];                                                    // 0x230 : rsvd_230 / rsvd_230
    Odtcfg_t odtcfg;                                                        // 0x240 : ODTCFG / ODTCFG
    Odtmap_t odtmap;                                                        // 0x244 : ODTMAP / ODTMAP
    uint8_t rsvd248[8];                                                     // 0x248 : rsvd_248 / rsvd_248
    Sched_t sched;                                                          // 0x250 : SCHED / SCHED
    Sched1_t sched1;                                                        // 0x254 : SCHED1 / SCHED1
    uint8_t rsvd258[4];                                                     // 0x258 : rsvd_258 / rsvd_258
    Perfhpr1_t perfhpr1;                                                    // 0x25C : PERFHPR1 / PERFHPR1
    uint8_t rsvd260[4];                                                     // 0x260 : rsvd_260 / rsvd_260
    Perflpr1_t perflpr1;                                                    // 0x264 : PERFLPR1 / PERFLPR1
    uint8_t rsvd268[4];                                                     // 0x268 : rsvd_268 / rsvd_268
    Perfwr1_t perfwr1;                                                      // 0x26C : PERFWR1 / PERFWR1
    uint8_t rsvd270[144];                                                   // 0x270 : rsvd_270 / rsvd_270
    Dbg0_t dbg0;                                                            // 0x300 : DBG0 / DBG0
    Dbg1_t dbg1;                                                            // 0x304 : DBG1 / DBG1
    Dbgcam_t dbgcam;                                                        // 0x308 : DBGCAM / DBGCAM
    Dbgcmd_t dbgcmd;                                                        // 0x30C : DBGCMD / DBGCMD
    Dbgstat_t dbgstat;                                                      // 0x310 : DBGSTAT / DBGSTAT
    uint8_t rsvd314[12];                                                    // 0x314 : rsvd_314 / rsvd_314
    Swctl_t swctl;                                                          // 0x320 : SWCTL / SWCTL
    Swstat_t swstat;                                                        // 0x324 : SWSTAT / SWSTAT
    Swctlstatic_t swctlstatic;                                              // 0x328 : SWCTLSTATIC / SWCTLSTATIC
    uint8_t rsvd32c[4];                                                     // 0x32C : rsvd_32c / rsvd_32c
    Ocparcfg0_t ocparcfg0;                                                  // 0x330 : OCPARCFG0 / OCPARCFG0
    Ocparcfg1_t ocparcfg1;                                                  // 0x334 : OCPARCFG1 / OCPARCFG1
    Ocparstat0_t ocparstat0[2];                                             // 0x338 : OCPARSTAT0 / OCPARSTAT0
    Ocparstat2_t ocparstat2;                                                // 0x340 : OCPARSTAT2 / OCPARSTAT2
    uint32_t ocparstat3ParRdataLogByteNum;                                  // 0x344 : OCPARSTAT3 / OCPARSTAT3
    uint32_t ocparstat4ParWaddrLogLow;                                      // 0x348 : OCPARSTAT4 / OCPARSTAT4
    Ocparstat5_t ocparstat5;                                                // 0x34C : OCPARSTAT5 / OCPARSTAT5
    uint32_t ocparstat6ParRaddrLogLow;                                      // 0x350 : OCPARSTAT6 / OCPARSTAT6
    Ocparstat5_t ocparstat7;                                                // 0x354 : OCPARSTAT7 / OCPARSTAT7
    uint8_t rsvd358[20];                                                    // 0x358 : rsvd_358 / rsvd_358
    Poisoncfg_t poisoncfg;                                                  // 0x36C : POISONCFG / POISONCFG
    Poisonstat_t poisonstat;                                                // 0x370 : POISONSTAT / POISONSTAT
    Adveccindex_t adveccindex;                                              // 0x374 : ADVECCINDEX / ADVECCINDEX
    uint8_t rsvd378[4];                                                     // 0x378 : rsvd_378 / rsvd_378
    uint32_t eccpoisonpat0EccPoisonData310;                                 // 0x37C : ECCPOISONPAT0 / ECCPOISONPAT0
    uint32_t eccpoisonpat1EccPoisonData6332;                                // 0x380 : ECCPOISONPAT1 / ECCPOISONPAT1
    Eccpoisonpat2_t eccpoisonpat2;                                          // 0x384 : ECCPOISONPAT2 / ECCPOISONPAT2
    uint8_t rsvd388[104];                                                   // 0x388 : rsvd_388 / rsvd_388
    Deratestat_t deratestat;                                                // 0x3F0 : DERATESTAT / DERATESTAT
} Umctl2_t;

COMPILE_ASSERT(offsetof(Umctl2_t,mstr)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,stat)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,mrctrl0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,mrctrl1)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,mrstat)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,mrctrl2MrDeviceSel)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,derateen)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,derateintMr4ReadInterval)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,deratectl)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,pwrctl)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,pwrtmg)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,hwlpctl)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rfshctl0)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rfshctl4)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rfshctl3)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rfshtmg)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rfshtmg1)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccfg0)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccfg1)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccstat)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccctl)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccerrcnt)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccaddr0)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccaddr1)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccsyn0EccCorrSyndromes310)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccsyn1EccCorrSyndromes6332)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ecccsyn2)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccbitmask0EccCorrBitMask310)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccbitmask1EccCorrBitMask6332)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccbitmask2)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccuaddr0)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccuaddr1)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccusyn0EccUncorrSyndromes310)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccusyn1EccUncorrSyndromes6332)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccusyn2)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccpoisonaddr0)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccpoisonaddr1)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,crcparctl0)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,crcparctl1)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,crcparstat)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,init0)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,init1)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,init2)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,init5)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dimmctl)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,rankctl)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg0)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg1)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg2)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg3)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg4)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg5)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg6)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg7)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg8)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg9)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg10)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg11)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg12)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg13)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg14)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg15)==0x13C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dramtmg16)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,zqctl0)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,zqctl1)==0x184,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,zqctl2)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,zqstat)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfitmg0)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfitmg1)==0x194,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfilpcfg0)==0x198,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfilpcfg1)==0x19C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfiupd0)==0x1A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfiupd1)==0x1A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfiupd2)==0x1A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfimisc)==0x1B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfitmg2)==0x1B4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfitmg3)==0x1B8,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfistat)==0x1BC,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbictl)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dfiphymstr)==0x1C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap1)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap2)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap3)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap6)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap7)==0x21C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap8)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,addrmap11)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,odtcfg)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,odtmap)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,sched)==0x250,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,sched1)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,perfhpr1)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,perflpr1)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,perfwr1)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbg0)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbg1)==0x304,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbgcam)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbgcmd)==0x30C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,dbgstat)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,swctl)==0x320,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,swstat)==0x324,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,swctlstatic)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparcfg0)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparcfg1)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparstat2)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparstat3ParRdataLogByteNum)==0x344,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparstat4ParWaddrLogLow)==0x348,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,ocparstat6ParRaddrLogLow)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,poisoncfg)==0x36C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,poisonstat)==0x370,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,adveccindex)==0x374,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccpoisonpat0EccPoisonData310)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccpoisonpat1EccPoisonData6332)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,eccpoisonpat2)==0x384,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2_t,deratestat)==0x3F0,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Umctl2_t rUmctl2; ///< 0x11000000
