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
//! @brief MCOD_vail Registers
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
        uint32_t SQ_RPTR                     :10;     ///<BIT [9:0] sq_rptr
        uint32_t MCOD_Q0_SQ_RPTR_RSVD        :22;     ///<BIT [31:10] MCOD_q0_sq_rptr_RSVD
    } b;
} McodQ0SqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1D_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1d_col0_dw5
        uint32_t MCOD_TABLE_ROW1D_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1d_col0_dw5_RSVD
    } b;
} McodTableRow1dCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1C_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1c_col0_dw5
        uint32_t MCOD_TABLE_ROW1C_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1c_col0_dw5_RSVD
    } b;
} McodTableRow1cCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1B_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1b_col0_dw5
        uint32_t MCOD_TABLE_ROW1B_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1b_col0_dw5_RSVD
    } b;
} McodTableRow1bCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1F_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1f_col0_dw5
        uint32_t MCOD_TABLE_ROW1F_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1f_col0_dw5_RSVD
    } b;
} McodTableRow1fCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1E_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1e_col0_dw5
        uint32_t MCOD_TABLE_ROW1E_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1e_col0_dw5_RSVD
    } b;
} McodTableRow1eCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_RPTR                     :10;     ///<BIT [9:0] cq_rptr
        uint32_t MCOD_Q0_CQ_RPTR_RSVD        :22;     ///<BIT [31:10] MCOD_q0_cq_rptr_RSVD
    } b;
} McodQ0CqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_SIZE                     :3;      ///<BIT [2:0] sq_size
        uint32_t MCOD_Q0_SQ_SIZE_RSVD        :29;     ///<BIT [31:3] MCOD_q0_sq_size_RSVD
    } b;
} McodQ0SqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_RESET                    :1;      ///<BIT [0] cq_reset
        uint32_t MCOD_Q0_CQ_CTRL_RSVD        :31;     ///<BIT [31:1] MCOD_q0_cq_ctrl_RSVD
    } b;
} McodQ0CqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_WPTR                     :10;     ///<BIT [9:0] cq_wptr
        uint32_t MCOD_Q0_CQ_WPTR_RSVD        :22;     ///<BIT [31:10] MCOD_q0_cq_wptr_RSVD
    } b;
} McodQ0CqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_SIZE                     :3;      ///<BIT [2:0] cq_size
        uint32_t MCOD_Q0_CQ_SIZE_RSVD        :29;     ///<BIT [31:3] MCOD_q0_cq_size_RSVD
    } b;
} McodQ0CqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_WPTR                     :10;     ///<BIT [9:0] sq_wptr
        uint32_t MCOD_Q0_SQ_WPTR_RSVD        :22;     ///<BIT [31:10] MCOD_q0_sq_wptr_RSVD
    } b;
} McodQ0SqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_POSTING_ENABLE           :1;      ///<BIT [0] sq_posting_enable
        uint32_t MCOD_Q0_SQ_CFG_RSVD         :31;     ///<BIT [31:1] MCOD_q0_sq_cfg_RSVD
    } b;
} McodQ0SqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW0_COL0_DW5    :10;     ///<BIT [9:0] mcod_table_row0_col0_dw5
        uint32_t MCOD_TABLE_ROW0_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row0_col0_dw5_RSVD
    } b;
} McodTableRow0Col0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_ROW1A_COL0_DW5   :10;     ///<BIT [9:0] mcod_table_row1a_col0_dw5
        uint32_t MCOD_TABLE_ROW1A_COL0_DW5_RSVD :22;     ///<BIT [31:10] mcod_table_row1a_col0_dw5_RSVD
    } b;
} McodTableRow1aCol0Dw5_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_BASE_ADDR                :18;     ///<BIT [17:0] cq_base_addr
        uint32_t CQ_LOCATION                 :4;      ///<BIT [21:18] cq_location
        uint32_t MCOD_Q0_CQ_BADDR_RSVD       :10;     ///<BIT [31:22] MCOD_q0_cq_baddr_RSVD
    } b;
} McodQ0CqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_POSTING_ENABLE           :1;      ///<BIT [0] cq_posting_enable
        uint32_t MCOD_Q0_CQ_CFG_RSVD         :31;     ///<BIT [31:1] MCOD_q0_cq_cfg_RSVD
    } b;
} McodQ0CqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_RESET                    :1;      ///<BIT [0] sq_reset
        uint32_t MCOD_Q0_SQ_CTRL_RSVD        :31;     ///<BIT [31:1] MCOD_q0_sq_ctrl_RSVD
    } b;
} McodQ0SqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_BASE_ADDR                :18;     ///<BIT [17:0] sq_base_addr
        uint32_t SQ_LOCATION                 :4;      ///<BIT [21:18] sq_location
        uint32_t MCOD_Q0_SQ_BADDR_RSVD       :10;     ///<BIT [31:22] MCOD_q0_sq_baddr_RSVD
    } b;
} McodQ0SqBaddr_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RTSEL                       :2;      ///<BIT [1:0] RTSEL
        uint32_t WTSEL                       :2;      ///<BIT [3:2] WTSEL
        uint32_t MCOD_CONFIG_0_RSVD2         :3;      ///<BIT [6:4] MCOD_CONFIG_0_RSVD2
        uint32_t DYNC_CEB                    :1;      ///<BIT [7] DYNC_CEB
        uint32_t MAX_ROW                     :7;      ///<BIT [14:8] MAX_ROW
        uint32_t MCOD_CONFIG_0_RSVD1         :1;      ///<BIT [15] MCOD_CONFIG_0_RSVD1
        uint32_t RD_DELAY                    :2;      ///<BIT [17:16] RD_DELAY
        uint32_t MCOD_CONFIG_0_RSVD0         :2;      ///<BIT [19:18] MCOD_CONFIG_0_RSVD0
        uint32_t STOP_MCOD                   :1;      ///<BIT [20] STOP_MCOD
        uint32_t DISABLE_ECC                 :1;      ///<BIT [21] DISABLE_ECC
        uint32_t MCOD_RESET                  :1;      ///<BIT [22] MCOD_RESET
        uint32_t CLR_LSBE                    :1;      ///<BIT [23] CLR_LSBE
        uint32_t INC_AEC                     :1;      ///<BIT [24] INC_AEC
        uint32_t DEC_AEC                     :1;      ///<BIT [25] DEC_AEC
        uint32_t CLR_AEC_ERR                 :1;      ///<BIT [26] CLR_AEC_ERR
        uint32_t CLR_AEC                     :1;      ///<BIT [27] CLR_AEC
        uint32_t CLR_SBE                     :1;      ///<BIT [28] CLR_SBE
        uint32_t CLR_DBE                     :1;      ///<BIT [29] CLR_DBE
        uint32_t CLR_LDBE                    :1;      ///<BIT [30] CLR_LDBE
        uint32_t INIT_REQ                    :1;      ///<BIT [31] INIT_REQ
    } b;
} McodConfig0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAGE_MASK                   :8;      ///<BIT [7:0] PAGE_MASK
        uint32_t MCOD_CONFIG_1_RSVD          :24;     ///<BIT [31:8] MCOD_CONFIG_1_RSVD
    } b;
} McodConfig1_t;

/// @brief 0x3C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MP_WORD                     :3;      ///<BIT [2:0] MP_WORD
        uint32_t MP_COL                      :3;      ///<BIT [5:3] MP_COL
        uint32_t MCOD_TABLE_ADDRESS_RSVD     :22;     ///<BIT [27:6] MCOD_TABLE_ADDRESS_RSVD
        uint32_t DEBUG_QUALIFIER             :4;      ///<BIT [31:28] debug_qualifier
    } b;
} McodTableAddress_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MP_SM_RST                   :1;      ///<BIT [0] MP_SM_RST
        uint32_t MCOD_MP_RESET_RSVD4         :2;      ///<BIT [2:1] MCOD_MP_RESET_RSVD4
        uint32_t MP_REQ_RST                  :1;      ///<BIT [3] MP_REQ_RST
        uint32_t MCOD_MP_RESET_RSVD3         :12;     ///<BIT [15:4] MCOD_MP_RESET_RSVD3
        uint32_t MCOD_MP_RESET_RSVD2         :3;      ///<BIT [18:16] MCOD_MP_RESET_RSVD2
        uint32_t MP_ROW_OOB                  :1;      ///<BIT [19] MP_ROW_OOB
        uint32_t MCOD_MP_RESET_RSVD1         :12;     ///<BIT [31:20] MCOD_MP_RESET_RSVD1
    } b;
} McodMpReset_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AEC                         :11;     ///<BIT [10:0] AEC
        uint32_t MCOD_STATUS_6_RSVD2         :3;      ///<BIT [13:11] MCOD_STATUS_6_RSVD2
        uint32_t RSVD_14                     :1;      ///<BIT [14] AEC_UNDER
        uint32_t RSVD_15                     :1;      ///<BIT [15] AEC_OVER
        uint32_t OD_STATE                    :6;      ///<BIT [21:16] OD_STATE
        uint32_t MCOD_STATU_6_RSVD1          :10;     ///<BIT [31:22] MCOD_STATU_6_RSVD1
    } b;
} McodStatus6_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEQ_NUM                     :28;     ///<BIT [27:0] SEQ_NUM
        uint32_t MCOD_SEQ_NUM_RSVD           :4;      ///<BIT [31:28] MCOD_SEQ_NUM_RSVD
    } b;
} McodSeqNum_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_SEARCH_INFO_RSVD       :31;     ///<BIT [30:0] MCOD_SEARCH_INFO_RSVD
        uint32_t INIT_COMPLET                :1;      ///<BIT [31] INIT_COMPLET
    } b;
} McodSearchInfo_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SBE_HIT_0                   :8;      ///<BIT [7:0] SBE_HIT_0
        uint32_t SBE_HIT_1                   :8;      ///<BIT [15:8] SBE_HIT_1
        uint32_t SBE_HIT_2                   :8;      ///<BIT [23:16] SBE_HIT_2
        uint32_t MCOD_SBE_RSVD               :5;      ///<BIT [28:24] MCOD_SBE_RSVD
        uint32_t SBE_FLIP_EN                 :3;      ///<BIT [31:29] sbe_flip_en
    } b;
} McodSbe_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SBE_LHIT_0                  :8;      ///<BIT [7:0] SBE_LHIT_0
        uint32_t SBE_LHIT_1                  :8;      ///<BIT [15:8] SBE_LHIT_1
        uint32_t SBE_LHIT_2                  :8;      ///<BIT [23:16] SBE_LHIT_2
        uint32_t MCOD_SBE_LHIT_RSVD          :8;      ///<BIT [31:24] MCOD_SBE_LHIT_RSVD
    } b;
} McodSbeLhit_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DBE_HIT_0                   :8;      ///<BIT [7:0] DBE_HIT_0
        uint32_t DBE_HIT_1                   :8;      ///<BIT [15:8] DBE_HIT_1
        uint32_t DBE_HIT_2                   :8;      ///<BIT [23:16] DBE_HIT_2
        uint32_t MCOD_DBE_RSVD               :5;      ///<BIT [28:24] MCOD_DBE_RSVD
        uint32_t DBE_FLIP_EN                 :3;      ///<BIT [31:29] dbe_flip_en
    } b;
} McodDbe_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DBE_LHIT_0                  :8;      ///<BIT [7:0] DBE_LHIT_0
        uint32_t DBE_LHIT_1                  :8;      ///<BIT [15:8] DBE_LHIT_1
        uint32_t DBE_LHIT_2                  :8;      ///<BIT [23:16] DBE_LHIT_2
        uint32_t MCOD_DBE_LHIT_RSVD          :8;      ///<BIT [31:24] MCOD_DBE_LHIT_RSVD
    } b;
} McodDbeLhit_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SBE_CNTR                    :16;     ///<BIT [15:0] SBE_CNTR
        uint32_t DBE_CNTR                    :16;     ///<BIT [31:16] DBE_CNTR
    } b;
} McodDbeSbeCnt_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_AEC                     :11;     ///<BIT [10:0] MAX_AEC
        uint32_t MCOD_MAX_CONFIG_RSVD        :5;      ///<BIT [15:11] MCOD_MAX_CONFIG_RSVD
        uint32_t MAX_OC                      :11;     ///<BIT [26:16] MAX_OC
        uint32_t RAND_DELAY                  :3;      ///<BIT [29:27] RAND_DELAY
        uint32_t CHECK_LBA_OVER              :1;      ///<BIT [30] CHECK_LBA_OVER
        uint32_t MCOD_MAX_CONFIG_RSVD0       :1;      ///<BIT [31] MCOD_MAX_CONFIG_RSVD0
    } b;
} McodMaxConfig_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PUDELAY                     :8;      ///<BIT [7:0] PUDELAY
        uint32_t MCOD_RAM_STATUS_RSVD        :24;     ///<BIT [31:8] MCOD_RAM_STATUS_RSVD
    } b;
} McodRamStatus_t;

/// @brief 0x101C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DBE_INTR_MASK               :12;     ///<BIT [11:0] dbe_intr_mask
        uint32_t MCOD_DBE_INTR_MASK_RSVD     :20;     ///<BIT [31:12] MCOD_dbe_intr_mask_RSVD
    } b;
} McodDbeIntrMask_t;

/// @brief 0x1020
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SBE_INTR_MASK               :12;     ///<BIT [11:0] sbe_intr_mask
        uint32_t MCOD_SBE_INTR_MASK_RSVD     :4;      ///<BIT [15:12] MCOD_sbe_intr_mask_RSVD
        uint32_t MCOD_SBE_CNTR_INT           :16;     ///<BIT [31:16] MCOD_SBE_CNTR_INT
    } b;
} McodSbeIntrMask_t;

/// @brief 0x1024
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BUS_INTR_MASK               :24;     ///<BIT [23:0] bus_intr_mask
        uint32_t MCOD_BUS_INTR_MASK_RSVD     :8;      ///<BIT [31:24] MCOD_bus_intr_mask_RSVD
    } b;
} McodBusIntrMask_t;

/// @brief 0x102C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] MCOD_intr_clr_RSVD1
        uint32_t MCOD_BUS_INTR_CLR           :1;      ///<BIT [12] mcod_bus_intr_clr
        uint32_t MCOD_SBE_INTR_CLR           :1;      ///<BIT [13] mcod_sbe_intr_clr
        uint32_t MCOD_DBE_INTR_CLR           :1;      ///<BIT [14] mcod_dbe_intr_clr
        uint32_t MCODC0C0_UNDREG_INTR_CLR    :1;      ///<BIT [15] mcodc0c0_undreg_intr_clr
        uint32_t MCODC0C1_UNDREG_INTR_CLR    :1;      ///<BIT [16] mcodc0c1_undreg_intr_clr
        uint32_t MCODC0C2_UNDREG_INTR_CLR    :1;      ///<BIT [17] mcodc0c2_undreg_intr_clr
        uint32_t MCODC0C3_UNDREG_INTR_CLR    :1;      ///<BIT [18] mcodc0c3_undreg_intr_clr
        uint32_t MCODC1C0_UNDREG_INTR_CLR    :1;      ///<BIT [19] mcodc1c0_undreg_intr_clr
        uint32_t MCODC1C1_UNDREG_INTR_CLR    :1;      ///<BIT [20] mcodc1c1_undreg_intr_clr
        uint32_t MCODC1C2_UNDREG_INTR_CLR    :1;      ///<BIT [21] mcodc1c2_undreg_intr_clr
        uint32_t MCODC1C3_UNDREG_INTR_CLR    :1;      ///<BIT [22] mcodc1c3_undreg_intr_clr
        uint32_t MCODMC0_UNDREG_INTR_CLR     :1;      ///<BIT [23] mcodmc0_undreg_intr_clr
        uint32_t MCODMC1_UNDREG_INTR_CLR     :1;      ///<BIT [24] mcodmc1_undreg_intr_clr
        uint32_t MCOD_INTR_CLR_RSVD0         :7;      ///<BIT [31:25] MCOD_intr_clr_RSVD0
    } b;
} McodIntrClr_t;

/// @brief 0x1030
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] MCOD_intr_status_RSVD1
        uint32_t MCOD_BUS_INTR               :1;      ///<BIT [12] mcod_bus_intr
        uint32_t MCOD_SBE_INTR               :1;      ///<BIT [13] mcod_sbe_intr
        uint32_t MCOD_DBE_INTR               :1;      ///<BIT [14] mcod_dbe_intr
        uint32_t MCODC0C0_UNDREG_INTR        :1;      ///<BIT [15] mcodc0c0_undreg_intr
        uint32_t MCODC0C1_UNDREG_INTR        :1;      ///<BIT [16] mcodc0c1_undreg_intr
        uint32_t MCODC0C2_UNDREG_INTR        :1;      ///<BIT [17] mcodc0c2_undreg_intr
        uint32_t MCODC0C3_UNDREG_INTR        :1;      ///<BIT [18] mcodc0c3_undreg_intr
        uint32_t MCODC1C0_UNDREG_INTR        :1;      ///<BIT [19] mcodc1c0_undreg_intr
        uint32_t MCODC1C1_UNDREG_INTR        :1;      ///<BIT [20] mcodc1c1_undreg_intr
        uint32_t MCODC1C2_UNDREG_INTR        :1;      ///<BIT [21] mcodc1c2_undreg_intr
        uint32_t MCODC1C3_UNDREG_INTR        :1;      ///<BIT [22] mcodc1c3_undreg_intr
        uint32_t MCODMC0_UNDREG_INTR         :1;      ///<BIT [23] mcodmc0_undreg_intr
        uint32_t MCODMC1_UNDREG_INTR         :1;      ///<BIT [24] mcodmc1_undreg_intr
        uint32_t MCOD_INTR_STATUS_RSVD0      :7;      ///<BIT [31:25] MCOD_intr_status_RSVD0
    } b;
} McodIntrStatus_t;

typedef struct
{
    McodConfig0_t mcodConfig0;                                              // 0x0 : MCOD_CONFIG_0 / MCOD_CONFIG_0
    McodConfig1_t mcodConfig1;                                              // 0x4 : MCOD_CONFIG_1 / MCOD_CONFIG_1
    uint8_t rsvd8[24];                                                      // 0x8 : rsvd_8 / rsvd_8
    uint32_t mcodLbaLast0LbaLast0;                                          // 0x20 : MCOD_LBA_LAST_0 / MCOD_LBA_LAST_0
    uint32_t mcodLbaLast1LbaLast1;                                          // 0x24 : MCOD_LBA_LAST_1 / MCOD_LBA_LAST_1
    uint8_t rsvd28[20];                                                     // 0x28 : rsvd_28 / rsvd_28
    McodTableAddress_t mcodTableAddress;                                    // 0x3C : MCOD_TABLE_ADDRESS / MCOD_TABLE_ADDRESS
    uint32_t mcodTableDataData;                                             // 0x40 : MCOD_TABLE_DATA / MCOD_TABLE_DATA
    McodMpReset_t mcodMpReset;                                              // 0x44 : MCOD_MP_RESET / MCOD_MP_RESET
    McodStatus6_t mcodStatus6;                                              // 0x48 : MCOD_STATUS_6 / MCOD_STATUS_6
    McodSeqNum_t mcodSeqNum;                                                // 0x4C : MCOD_SEQ_NUM / MCOD_SEQ_NUM
    uint8_t rsvd50[48];                                                     // 0x50 : rsvd_50 / rsvd_50
    McodSearchInfo_t mcodSearchInfo;                                        // 0x80 : MCOD_SEARCH_INFO / MCOD_SEARCH_INFO
    McodSbe_t mcodSbe;                                                      // 0x84 : MCOD_SBE / MCOD_SBE
    McodSbeLhit_t mcodSbeLhit;                                              // 0x88 : MCOD_SBE_LHIT / MCOD_SBE_LHIT
    McodDbe_t mcodDbe;                                                      // 0x8C : MCOD_DBE / MCOD_DBE
    McodDbeLhit_t mcodDbeLhit;                                              // 0x90 : MCOD_DBE_LHIT / MCOD_DBE_LHIT
    McodDbeSbeCnt_t mcodDbeSbeCnt;                                          // 0x94 : MCOD_DBE_SBE_CNT / MCOD_DBE_SBE_CNT
    uint8_t rsvd98[8];                                                      // 0x98 : rsvd_98 / rsvd_98
    McodMaxConfig_t mcodMaxConfig;                                          // 0xA0 : MCOD_MAX_CONFIG / MCOD_MAX_CONFIG
    uint8_t rsvdA4[8];                                                      // 0xA4 : rsvd_a4 / rsvd_a4
    McodRamStatus_t mcodRamStatus;                                          // 0xAC : MCOD_RAM_STATUS / MCOD_RAM_STATUS
    uint8_t rsvdB0[3948];                                                   // 0xB0 : rsvd_b0 / rsvd_b0
    McodDbeIntrMask_t mcodDbeIntrMask;                                      // 0x101C : MCOD_dbe_intr_mask / MCOD_dbe_intr_mask
    McodSbeIntrMask_t mcodSbeIntrMask;                                      // 0x1020 : MCOD_sbe_intr_mask / MCOD_sbe_intr_mask
    McodBusIntrMask_t mcodBusIntrMask;                                      // 0x1024 : MCOD_bus_intr_mask / MCOD_bus_intr_mask
    uint8_t rsvd1028[4];                                                    // 0x1028 : rsvd_1028 / rsvd_1028
    McodIntrClr_t mcodIntrClr;                                              // 0x102C : MCOD_intr_clr / MCOD_intr_clr
    McodIntrStatus_t mcodIntrStatus;                                        // 0x1030 : MCOD_intr_status / MCOD_intr_status
    uint8_t rsvd1034[4044];                                                 // 0x1034 : rsvd_1034 / rsvd_1034
    McodQ0SqCfg_t mcodQ0SqCfg;                                              // 0x2000 : MCOD_q0_sq_cfg / MCOD_q0_sq_cfg
    McodQ0SqCtrl_t mcodQ0SqCtrl;                                            // 0x2004 : MCOD_q0_sq_ctrl / MCOD_q0_sq_ctrl
    uint8_t rsvd2008[4];                                                    // 0x2008 : rsvd_2008 / rsvd_2008
    McodQ0SqBaddr_t mcodQ0SqBaddr;                                          // 0x200C : MCOD_q0_sq_baddr / MCOD_q0_sq_baddr
    McodQ0SqSize_t mcodQ0SqSize;                                            // 0x2010 : MCOD_q0_sq_size / MCOD_q0_sq_size
    McodQ0SqWptr_t mcodQ0SqWptr;                                            // 0x2014 : MCOD_q0_sq_wptr / MCOD_q0_sq_wptr
    McodQ0SqRptr_t mcodQ0SqRptr;                                            // 0x2018 : MCOD_q0_sq_rptr / MCOD_q0_sq_rptr
    uint8_t rsvd201c[8];                                                    // 0x201C : rsvd_201c / rsvd_201c
    McodQ0CqCfg_t mcodQ0CqCfg;                                              // 0x2024 : MCOD_q0_cq_cfg / MCOD_q0_cq_cfg
    McodQ0CqCtrl_t mcodQ0CqCtrl;                                            // 0x2028 : MCOD_q0_cq_ctrl / MCOD_q0_cq_ctrl
    uint8_t rsvd202c[4];                                                    // 0x202C : rsvd_202c / rsvd_202c
    McodQ0CqBaddr_t mcodQ0CqBaddr;                                          // 0x2030 : MCOD_q0_cq_baddr / MCOD_q0_cq_baddr
    McodQ0CqSize_t mcodQ0CqSize;                                            // 0x2034 : MCOD_q0_cq_size / MCOD_q0_cq_size
    McodQ0CqWptr_t mcodQ0CqWptr;                                            // 0x2038 : MCOD_q0_cq_wptr / MCOD_q0_cq_wptr
    McodQ0CqRptr_t mcodQ0CqRptr;                                            // 0x203C : MCOD_q0_cq_rptr / MCOD_q0_cq_rptr
    uint8_t rsvd2040[64];                                                   // 0x2040 : rsvd_2040 / rsvd_2040
    McodQ0SqCfg_t mcodQ1SqCfg;                                              // 0x2080 : MCOD_q1_sq_cfg / MCOD_q1_sq_cfg
    McodQ0SqCtrl_t mcodQ1SqCtrl;                                            // 0x2084 : MCOD_q1_sq_ctrl / MCOD_q1_sq_ctrl
    uint8_t rsvd2088[4];                                                    // 0x2088 : rsvd_2088 / rsvd_2088
    McodQ0SqBaddr_t mcodQ1SqBaddr;                                          // 0x208C : MCOD_q1_sq_baddr / MCOD_q1_sq_baddr
    McodQ0SqSize_t mcodQ1SqSize;                                            // 0x2090 : MCOD_q1_sq_size / MCOD_q1_sq_size
    McodQ0SqWptr_t mcodQ1SqWptr;                                            // 0x2094 : MCOD_q1_sq_wptr / MCOD_q1_sq_wptr
    McodQ0SqRptr_t mcodQ1SqRptr;                                            // 0x2098 : MCOD_q1_sq_rptr / MCOD_q1_sq_rptr
    uint8_t rsvd209c[8];                                                    // 0x209C : rsvd_209c / rsvd_209c
    McodQ0CqCfg_t mcodQ1CqCfg;                                              // 0x20A4 : MCOD_q1_cq_cfg / MCOD_q1_cq_cfg
    McodQ0CqCtrl_t mcodQ1CqCtrl;                                            // 0x20A8 : MCOD_q1_cq_ctrl / MCOD_q1_cq_ctrl
    uint8_t rsvd20ac[4];                                                    // 0x20AC : rsvd_20ac / rsvd_20ac
    McodQ0CqBaddr_t mcodQ1CqBaddr;                                          // 0x20B0 : MCOD_q1_cq_baddr / MCOD_q1_cq_baddr
    McodQ0CqSize_t mcodQ1CqSize;                                            // 0x20B4 : MCOD_q1_cq_size / MCOD_q1_cq_size
    McodQ0CqWptr_t mcodQ1CqWptr;                                            // 0x20B8 : MCOD_q1_cq_wptr / MCOD_q1_cq_wptr
    McodQ0CqRptr_t mcodQ1CqRptr;                                            // 0x20BC : MCOD_q1_cq_rptr / MCOD_q1_cq_rptr
    uint8_t rsvd20c0[64];                                                   // 0x20C0 : rsvd_20c0 / rsvd_20c0
    McodQ0SqCfg_t mcodQ2SqCfg;                                              // 0x2100 : MCOD_q2_sq_cfg / MCOD_q2_sq_cfg
    McodQ0SqCtrl_t mcodQ2SqCtrl;                                            // 0x2104 : MCOD_q2_sq_ctrl / MCOD_q2_sq_ctrl
    uint8_t rsvd2108[4];                                                    // 0x2108 : rsvd_2108 / rsvd_2108
    McodQ0SqBaddr_t mcodQ2SqBaddr;                                          // 0x210C : MCOD_q2_sq_baddr / MCOD_q2_sq_baddr
    McodQ0SqSize_t mcodQ2SqSize;                                            // 0x2110 : MCOD_q2_sq_size / MCOD_q2_sq_size
    McodQ0SqWptr_t mcodQ2SqWptr;                                            // 0x2114 : MCOD_q2_sq_wptr / MCOD_q2_sq_wptr
    McodQ0SqRptr_t mcodQ2SqRptr;                                            // 0x2118 : MCOD_q2_sq_rptr / MCOD_q2_sq_rptr
    uint8_t rsvd211c[8];                                                    // 0x211C : rsvd_211c / rsvd_211c
    McodQ0CqCfg_t mcodQ2CqCfg;                                              // 0x2124 : MCOD_q2_cq_cfg / MCOD_q2_cq_cfg
    McodQ0CqCtrl_t mcodQ2CqCtrl;                                            // 0x2128 : MCOD_q2_cq_ctrl / MCOD_q2_cq_ctrl
    uint8_t rsvd212c[4];                                                    // 0x212C : rsvd_212c / rsvd_212c
    McodQ0CqBaddr_t mcodQ2CqBaddr;                                          // 0x2130 : MCOD_q2_cq_baddr / MCOD_q2_cq_baddr
    McodQ0CqSize_t mcodQ2CqSize;                                            // 0x2134 : MCOD_q2_cq_size / MCOD_q2_cq_size
    McodQ0CqWptr_t mcodQ2CqWptr;                                            // 0x2138 : MCOD_q2_cq_wptr / MCOD_q2_cq_wptr
    McodQ0CqRptr_t mcodQ2CqRptr;                                            // 0x213C : MCOD_q2_cq_rptr / MCOD_q2_cq_rptr
    uint8_t rsvd2140[64];                                                   // 0x2140 : rsvd_2140 / rsvd_2140
    McodQ0SqCfg_t mcodQ3SqCfg;                                              // 0x2180 : MCOD_q3_sq_cfg / MCOD_q3_sq_cfg
    McodQ0SqCtrl_t mcodQ3SqCtrl;                                            // 0x2184 : MCOD_q3_sq_ctrl / MCOD_q3_sq_ctrl
    uint8_t rsvd2188[4];                                                    // 0x2188 : rsvd_2188 / rsvd_2188
    McodQ0SqBaddr_t mcodQ3SqBaddr;                                          // 0x218C : MCOD_q3_sq_baddr / MCOD_q3_sq_baddr
    McodQ0SqSize_t mcodQ3SqSize;                                            // 0x2190 : MCOD_q3_sq_size / MCOD_q3_sq_size
    McodQ0SqWptr_t mcodQ3SqWptr;                                            // 0x2194 : MCOD_q3_sq_wptr / MCOD_q3_sq_wptr
    McodQ0SqRptr_t mcodQ3SqRptr;                                            // 0x2198 : MCOD_q3_sq_rptr / MCOD_q3_sq_rptr
    uint8_t rsvd219c[8];                                                    // 0x219C : rsvd_219c / rsvd_219c
    McodQ0CqCfg_t mcodQ3CqCfg;                                              // 0x21A4 : MCOD_q3_cq_cfg / MCOD_q3_cq_cfg
    McodQ0CqCtrl_t mcodQ3CqCtrl;                                            // 0x21A8 : MCOD_q3_cq_ctrl / MCOD_q3_cq_ctrl
    uint8_t rsvd21ac[4];                                                    // 0x21AC : rsvd_21ac / rsvd_21ac
    McodQ0CqBaddr_t mcodQ3CqBaddr;                                          // 0x21B0 : MCOD_q3_cq_baddr / MCOD_q3_cq_baddr
    McodQ0CqSize_t mcodQ3CqSize;                                            // 0x21B4 : MCOD_q3_cq_size / MCOD_q3_cq_size
    McodQ0CqWptr_t mcodQ3CqWptr;                                            // 0x21B8 : MCOD_q3_cq_wptr / MCOD_q3_cq_wptr
    McodQ0CqRptr_t mcodQ3CqRptr;                                            // 0x21BC : MCOD_q3_cq_rptr / MCOD_q3_cq_rptr
    uint8_t rsvd21c0[3648];                                                 // 0x21C0 : rsvd_21c0 / rsvd_21c0
    uint32_t mcodTableRow0Col0Dw[5];                                        // 0x3000 : MCOD_table_row0_col0_dw0 / MCOD_table_row0_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col0Dw5;                            // 0x3014 : MCOD_table_row0_col0_dw5 / MCOD_table_row0_col0_dw5
    uint8_t rsvd3018[8];                                                    // 0x3018 : rsvd_3018 / rsvd_3018
    uint32_t mcodTableRow0Col1Dw[5];                                        // 0x3020 : MCOD_table_row0_col1_dw0 / MCOD_table_row0_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col1Dw5;                            // 0x3034 : MCOD_table_row0_col1_dw5 / MCOD_table_row0_col1_dw5
    uint8_t rsvd3038[8];                                                    // 0x3038 : rsvd_3038 / rsvd_3038
    uint32_t mcodTableRow0Col2Dw[5];                                        // 0x3040 : MCOD_table_row0_col2_dw0 / MCOD_table_row0_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col2Dw5;                            // 0x3054 : MCOD_table_row0_col2_dw5 / MCOD_table_row0_col2_dw5
    uint8_t rsvd3058[8];                                                    // 0x3058 : rsvd_3058 / rsvd_3058
    uint32_t mcodTableRow0Col3Dw[5];                                        // 0x3060 : MCOD_table_row0_col3_dw0 / MCOD_table_row0_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col3Dw5;                            // 0x3074 : MCOD_table_row0_col3_dw5 / MCOD_table_row0_col3_dw5
    uint8_t rsvd3078[8];                                                    // 0x3078 : rsvd_3078 / rsvd_3078
    uint32_t mcodTableRow0Col4Dw[5];                                        // 0x3080 : MCOD_table_row0_col4_dw0 / MCOD_table_row0_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col4Dw5;                            // 0x3094 : MCOD_table_row0_col4_dw5 / MCOD_table_row0_col4_dw5
    uint8_t rsvd3098[8];                                                    // 0x3098 : rsvd_3098 / rsvd_3098
    uint32_t mcodTableRow0Col5Dw[5];                                        // 0x30A0 : MCOD_table_row0_col5_dw0 / MCOD_table_row0_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col5Dw5;                            // 0x30B4 : MCOD_table_row0_col5_dw5 / MCOD_table_row0_col5_dw5
    uint8_t rsvd30b8[8];                                                    // 0x30B8 : rsvd_30b8 / rsvd_30b8
    uint32_t mcodTableRow0Col6Dw[5];                                        // 0x30C0 : MCOD_table_row0_col6_dw0 / MCOD_table_row0_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col6Dw5;                            // 0x30D4 : MCOD_table_row0_col6_dw5 / MCOD_table_row0_col6_dw5
    uint8_t rsvd30d8[8];                                                    // 0x30D8 : rsvd_30d8 / rsvd_30d8
    uint32_t mcodTableRow0Col7Dw[5];                                        // 0x30E0 : MCOD_table_row0_col7_dw0 / MCOD_table_row0_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow0Col7Dw5;                            // 0x30F4 : MCOD_table_row0_col7_dw5 / MCOD_table_row0_col7_dw5
    uint8_t rsvd30f8[8];                                                    // 0x30F8 : rsvd_30f8 / rsvd_30f8
    uint32_t mcodTableRow1Col0Dw[5];                                        // 0x3100 : MCOD_table_row1_col0_dw0 / MCOD_table_row1_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col0Dw5;                            // 0x3114 : MCOD_table_row1_col0_dw5 / MCOD_table_row1_col0_dw5
    uint8_t rsvd3118[8];                                                    // 0x3118 : rsvd_3118 / rsvd_3118
    uint32_t mcodTableRow1Col1Dw[5];                                        // 0x3120 : MCOD_table_row1_col1_dw0 / MCOD_table_row1_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col1Dw5;                            // 0x3134 : MCOD_table_row1_col1_dw5 / MCOD_table_row1_col1_dw5
    uint8_t rsvd3138[8];                                                    // 0x3138 : rsvd_3138 / rsvd_3138
    uint32_t mcodTableRow1Col2Dw[5];                                        // 0x3140 : MCOD_table_row1_col2_dw0 / MCOD_table_row1_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col2Dw5;                            // 0x3154 : MCOD_table_row1_col2_dw5 / MCOD_table_row1_col2_dw5
    uint8_t rsvd3158[8];                                                    // 0x3158 : rsvd_3158 / rsvd_3158
    uint32_t mcodTableRow1Col3Dw[5];                                        // 0x3160 : MCOD_table_row1_col3_dw0 / MCOD_table_row1_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col3Dw5;                            // 0x3174 : MCOD_table_row1_col3_dw5 / MCOD_table_row1_col3_dw5
    uint8_t rsvd3178[8];                                                    // 0x3178 : rsvd_3178 / rsvd_3178
    uint32_t mcodTableRow1Col4Dw[5];                                        // 0x3180 : MCOD_table_row1_col4_dw0 / MCOD_table_row1_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col4Dw5;                            // 0x3194 : MCOD_table_row1_col4_dw5 / MCOD_table_row1_col4_dw5
    uint8_t rsvd3198[8];                                                    // 0x3198 : rsvd_3198 / rsvd_3198
    uint32_t mcodTableRow1Col5Dw[5];                                        // 0x31A0 : MCOD_table_row1_col5_dw0 / MCOD_table_row1_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col5Dw5;                            // 0x31B4 : MCOD_table_row1_col5_dw5 / MCOD_table_row1_col5_dw5
    uint8_t rsvd31b8[8];                                                    // 0x31B8 : rsvd_31b8 / rsvd_31b8
    uint32_t mcodTableRow1Col6Dw[5];                                        // 0x31C0 : MCOD_table_row1_col6_dw0 / MCOD_table_row1_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col6Dw5;                            // 0x31D4 : MCOD_table_row1_col6_dw5 / MCOD_table_row1_col6_dw5
    uint8_t rsvd31d8[8];                                                    // 0x31D8 : rsvd_31d8 / rsvd_31d8
    uint32_t mcodTableRow1Col7Dw[5];                                        // 0x31E0 : MCOD_table_row1_col7_dw0 / MCOD_table_row1_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow1Col7Dw5;                            // 0x31F4 : MCOD_table_row1_col7_dw5 / MCOD_table_row1_col7_dw5
    uint8_t rsvd31f8[8];                                                    // 0x31F8 : rsvd_31f8 / rsvd_31f8
    uint32_t mcodTableRow2Col0Dw[5];                                        // 0x3200 : MCOD_table_row2_col0_dw0 / MCOD_table_row2_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col0Dw5;                            // 0x3214 : MCOD_table_row2_col0_dw5 / MCOD_table_row2_col0_dw5
    uint8_t rsvd3218[8];                                                    // 0x3218 : rsvd_3218 / rsvd_3218
    uint32_t mcodTableRow2Col1Dw[5];                                        // 0x3220 : MCOD_table_row2_col1_dw0 / MCOD_table_row2_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col1Dw5;                            // 0x3234 : MCOD_table_row2_col1_dw5 / MCOD_table_row2_col1_dw5
    uint8_t rsvd3238[8];                                                    // 0x3238 : rsvd_3238 / rsvd_3238
    uint32_t mcodTableRow2Col2Dw[5];                                        // 0x3240 : MCOD_table_row2_col2_dw0 / MCOD_table_row2_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col2Dw5;                            // 0x3254 : MCOD_table_row2_col2_dw5 / MCOD_table_row2_col2_dw5
    uint8_t rsvd3258[8];                                                    // 0x3258 : rsvd_3258 / rsvd_3258
    uint32_t mcodTableRow2Col3Dw[5];                                        // 0x3260 : MCOD_table_row2_col3_dw0 / MCOD_table_row2_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col3Dw5;                            // 0x3274 : MCOD_table_row2_col3_dw5 / MCOD_table_row2_col3_dw5
    uint8_t rsvd3278[8];                                                    // 0x3278 : rsvd_3278 / rsvd_3278
    uint32_t mcodTableRow2Col4Dw[5];                                        // 0x3280 : MCOD_table_row2_col4_dw0 / MCOD_table_row2_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col4Dw5;                            // 0x3294 : MCOD_table_row2_col4_dw5 / MCOD_table_row2_col4_dw5
    uint8_t rsvd3298[8];                                                    // 0x3298 : rsvd_3298 / rsvd_3298
    uint32_t mcodTableRow2Col5Dw[5];                                        // 0x32A0 : MCOD_table_row2_col5_dw0 / MCOD_table_row2_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col5Dw5;                            // 0x32B4 : MCOD_table_row2_col5_dw5 / MCOD_table_row2_col5_dw5
    uint8_t rsvd32b8[8];                                                    // 0x32B8 : rsvd_32b8 / rsvd_32b8
    uint32_t mcodTableRow2Col6Dw[5];                                        // 0x32C0 : MCOD_table_row2_col6_dw0 / MCOD_table_row2_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col6Dw5;                            // 0x32D4 : MCOD_table_row2_col6_dw5 / MCOD_table_row2_col6_dw5
    uint8_t rsvd32d8[8];                                                    // 0x32D8 : rsvd_32d8 / rsvd_32d8
    uint32_t mcodTableRow2Col7Dw[5];                                        // 0x32E0 : MCOD_table_row2_col7_dw0 / MCOD_table_row2_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow2Col7Dw5;                            // 0x32F4 : MCOD_table_row2_col7_dw5 / MCOD_table_row2_col7_dw5
    uint8_t rsvd32f8[8];                                                    // 0x32F8 : rsvd_32f8 / rsvd_32f8
    uint32_t mcodTableRow3Col0Dw[5];                                        // 0x3300 : MCOD_table_row3_col0_dw0 / MCOD_table_row3_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col0Dw5;                            // 0x3314 : MCOD_table_row3_col0_dw5 / MCOD_table_row3_col0_dw5
    uint8_t rsvd3318[8];                                                    // 0x3318 : rsvd_3318 / rsvd_3318
    uint32_t mcodTableRow3Col1Dw[5];                                        // 0x3320 : MCOD_table_row3_col1_dw0 / MCOD_table_row3_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col1Dw5;                            // 0x3334 : MCOD_table_row3_col1_dw5 / MCOD_table_row3_col1_dw5
    uint8_t rsvd3338[8];                                                    // 0x3338 : rsvd_3338 / rsvd_3338
    uint32_t mcodTableRow3Col2Dw[5];                                        // 0x3340 : MCOD_table_row3_col2_dw0 / MCOD_table_row3_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col2Dw5;                            // 0x3354 : MCOD_table_row3_col2_dw5 / MCOD_table_row3_col2_dw5
    uint8_t rsvd3358[8];                                                    // 0x3358 : rsvd_3358 / rsvd_3358
    uint32_t mcodTableRow3Col3Dw[5];                                        // 0x3360 : MCOD_table_row3_col3_dw0 / MCOD_table_row3_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col3Dw5;                            // 0x3374 : MCOD_table_row3_col3_dw5 / MCOD_table_row3_col3_dw5
    uint8_t rsvd3378[8];                                                    // 0x3378 : rsvd_3378 / rsvd_3378
    uint32_t mcodTableRow3Col4Dw[5];                                        // 0x3380 : MCOD_table_row3_col4_dw0 / MCOD_table_row3_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col4Dw5;                            // 0x3394 : MCOD_table_row3_col4_dw5 / MCOD_table_row3_col4_dw5
    uint8_t rsvd3398[8];                                                    // 0x3398 : rsvd_3398 / rsvd_3398
    uint32_t mcodTableRow3Col5Dw[5];                                        // 0x33A0 : MCOD_table_row3_col5_dw0 / MCOD_table_row3_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col5Dw5;                            // 0x33B4 : MCOD_table_row3_col5_dw5 / MCOD_table_row3_col5_dw5
    uint8_t rsvd33b8[8];                                                    // 0x33B8 : rsvd_33b8 / rsvd_33b8
    uint32_t mcodTableRow3Col6Dw[5];                                        // 0x33C0 : MCOD_table_row3_col6_dw0 / MCOD_table_row3_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col6Dw5;                            // 0x33D4 : MCOD_table_row3_col6_dw5 / MCOD_table_row3_col6_dw5
    uint8_t rsvd33d8[8];                                                    // 0x33D8 : rsvd_33d8 / rsvd_33d8
    uint32_t mcodTableRow3Col7Dw[5];                                        // 0x33E0 : MCOD_table_row3_col7_dw0 / MCOD_table_row3_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow3Col7Dw5;                            // 0x33F4 : MCOD_table_row3_col7_dw5 / MCOD_table_row3_col7_dw5
    uint8_t rsvd33f8[8];                                                    // 0x33F8 : rsvd_33f8 / rsvd_33f8
    uint32_t mcodTableRow4Col0Dw[5];                                        // 0x3400 : MCOD_table_row4_col0_dw0 / MCOD_table_row4_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col0Dw5;                            // 0x3414 : MCOD_table_row4_col0_dw5 / MCOD_table_row4_col0_dw5
    uint8_t rsvd3418[8];                                                    // 0x3418 : rsvd_3418 / rsvd_3418
    uint32_t mcodTableRow4Col1Dw[5];                                        // 0x3420 : MCOD_table_row4_col1_dw0 / MCOD_table_row4_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col1Dw5;                            // 0x3434 : MCOD_table_row4_col1_dw5 / MCOD_table_row4_col1_dw5
    uint8_t rsvd3438[8];                                                    // 0x3438 : rsvd_3438 / rsvd_3438
    uint32_t mcodTableRow4Col2Dw[5];                                        // 0x3440 : MCOD_table_row4_col2_dw0 / MCOD_table_row4_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col2Dw5;                            // 0x3454 : MCOD_table_row4_col2_dw5 / MCOD_table_row4_col2_dw5
    uint8_t rsvd3458[8];                                                    // 0x3458 : rsvd_3458 / rsvd_3458
    uint32_t mcodTableRow4Col3Dw[5];                                        // 0x3460 : MCOD_table_row4_col3_dw0 / MCOD_table_row4_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col3Dw5;                            // 0x3474 : MCOD_table_row4_col3_dw5 / MCOD_table_row4_col3_dw5
    uint8_t rsvd3478[8];                                                    // 0x3478 : rsvd_3478 / rsvd_3478
    uint32_t mcodTableRow4Col4Dw[5];                                        // 0x3480 : MCOD_table_row4_col4_dw0 / MCOD_table_row4_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col4Dw5;                            // 0x3494 : MCOD_table_row4_col4_dw5 / MCOD_table_row4_col4_dw5
    uint8_t rsvd3498[8];                                                    // 0x3498 : rsvd_3498 / rsvd_3498
    uint32_t mcodTableRow4Col5Dw[5];                                        // 0x34A0 : MCOD_table_row4_col5_dw0 / MCOD_table_row4_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col5Dw5;                            // 0x34B4 : MCOD_table_row4_col5_dw5 / MCOD_table_row4_col5_dw5
    uint8_t rsvd34b8[8];                                                    // 0x34B8 : rsvd_34b8 / rsvd_34b8
    uint32_t mcodTableRow4Col6Dw[5];                                        // 0x34C0 : MCOD_table_row4_col6_dw0 / MCOD_table_row4_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col6Dw5;                            // 0x34D4 : MCOD_table_row4_col6_dw5 / MCOD_table_row4_col6_dw5
    uint8_t rsvd34d8[8];                                                    // 0x34D8 : rsvd_34d8 / rsvd_34d8
    uint32_t mcodTableRow4Col7Dw[5];                                        // 0x34E0 : MCOD_table_row4_col7_dw0 / MCOD_table_row4_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow4Col7Dw5;                            // 0x34F4 : MCOD_table_row4_col7_dw5 / MCOD_table_row4_col7_dw5
    uint8_t rsvd34f8[8];                                                    // 0x34F8 : rsvd_34f8 / rsvd_34f8
    uint32_t mcodTableRow5Col0Dw[5];                                        // 0x3500 : MCOD_table_row5_col0_dw0 / MCOD_table_row5_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col0Dw5;                            // 0x3514 : MCOD_table_row5_col0_dw5 / MCOD_table_row5_col0_dw5
    uint8_t rsvd3518[8];                                                    // 0x3518 : rsvd_3518 / rsvd_3518
    uint32_t mcodTableRow5Col1Dw[5];                                        // 0x3520 : MCOD_table_row5_col1_dw0 / MCOD_table_row5_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col1Dw5;                            // 0x3534 : MCOD_table_row5_col1_dw5 / MCOD_table_row5_col1_dw5
    uint8_t rsvd3538[8];                                                    // 0x3538 : rsvd_3538 / rsvd_3538
    uint32_t mcodTableRow5Col2Dw[5];                                        // 0x3540 : MCOD_table_row5_col2_dw0 / MCOD_table_row5_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col2Dw5;                            // 0x3554 : MCOD_table_row5_col2_dw5 / MCOD_table_row5_col2_dw5
    uint8_t rsvd3558[8];                                                    // 0x3558 : rsvd_3558 / rsvd_3558
    uint32_t mcodTableRow5Col3Dw[5];                                        // 0x3560 : MCOD_table_row5_col3_dw0 / MCOD_table_row5_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col3Dw5;                            // 0x3574 : MCOD_table_row5_col3_dw5 / MCOD_table_row5_col3_dw5
    uint8_t rsvd3578[8];                                                    // 0x3578 : rsvd_3578 / rsvd_3578
    uint32_t mcodTableRow5Col4Dw[5];                                        // 0x3580 : MCOD_table_row5_col4_dw0 / MCOD_table_row5_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col4Dw5;                            // 0x3594 : MCOD_table_row5_col4_dw5 / MCOD_table_row5_col4_dw5
    uint8_t rsvd3598[8];                                                    // 0x3598 : rsvd_3598 / rsvd_3598
    uint32_t mcodTableRow5Col5Dw[5];                                        // 0x35A0 : MCOD_table_row5_col5_dw0 / MCOD_table_row5_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col5Dw5;                            // 0x35B4 : MCOD_table_row5_col5_dw5 / MCOD_table_row5_col5_dw5
    uint8_t rsvd35b8[8];                                                    // 0x35B8 : rsvd_35b8 / rsvd_35b8
    uint32_t mcodTableRow5Col6Dw[5];                                        // 0x35C0 : MCOD_table_row5_col6_dw0 / MCOD_table_row5_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col6Dw5;                            // 0x35D4 : MCOD_table_row5_col6_dw5 / MCOD_table_row5_col6_dw5
    uint8_t rsvd35d8[8];                                                    // 0x35D8 : rsvd_35d8 / rsvd_35d8
    uint32_t mcodTableRow5Col7Dw[5];                                        // 0x35E0 : MCOD_table_row5_col7_dw0 / MCOD_table_row5_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow5Col7Dw5;                            // 0x35F4 : MCOD_table_row5_col7_dw5 / MCOD_table_row5_col7_dw5
    uint8_t rsvd35f8[8];                                                    // 0x35F8 : rsvd_35f8 / rsvd_35f8
    uint32_t mcodTableRow6Col0Dw[5];                                        // 0x3600 : MCOD_table_row6_col0_dw0 / MCOD_table_row6_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col0Dw5;                            // 0x3614 : MCOD_table_row6_col0_dw5 / MCOD_table_row6_col0_dw5
    uint8_t rsvd3618[8];                                                    // 0x3618 : rsvd_3618 / rsvd_3618
    uint32_t mcodTableRow6Col1Dw[5];                                        // 0x3620 : MCOD_table_row6_col1_dw0 / MCOD_table_row6_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col1Dw5;                            // 0x3634 : MCOD_table_row6_col1_dw5 / MCOD_table_row6_col1_dw5
    uint8_t rsvd3638[8];                                                    // 0x3638 : rsvd_3638 / rsvd_3638
    uint32_t mcodTableRow6Col2Dw[5];                                        // 0x3640 : MCOD_table_row6_col2_dw0 / MCOD_table_row6_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col2Dw5;                            // 0x3654 : MCOD_table_row6_col2_dw5 / MCOD_table_row6_col2_dw5
    uint8_t rsvd3658[8];                                                    // 0x3658 : rsvd_3658 / rsvd_3658
    uint32_t mcodTableRow6Col3Dw[5];                                        // 0x3660 : MCOD_table_row6_col3_dw0 / MCOD_table_row6_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col3Dw5;                            // 0x3674 : MCOD_table_row6_col3_dw5 / MCOD_table_row6_col3_dw5
    uint8_t rsvd3678[8];                                                    // 0x3678 : rsvd_3678 / rsvd_3678
    uint32_t mcodTableRow6Col4Dw[5];                                        // 0x3680 : MCOD_table_row6_col4_dw0 / MCOD_table_row6_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col4Dw5;                            // 0x3694 : MCOD_table_row6_col4_dw5 / MCOD_table_row6_col4_dw5
    uint8_t rsvd3698[8];                                                    // 0x3698 : rsvd_3698 / rsvd_3698
    uint32_t mcodTableRow6Col5Dw[5];                                        // 0x36A0 : MCOD_table_row6_col5_dw0 / MCOD_table_row6_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col5Dw5;                            // 0x36B4 : MCOD_table_row6_col5_dw5 / MCOD_table_row6_col5_dw5
    uint8_t rsvd36b8[8];                                                    // 0x36B8 : rsvd_36b8 / rsvd_36b8
    uint32_t mcodTableRow6Col6Dw[5];                                        // 0x36C0 : MCOD_table_row6_col6_dw0 / MCOD_table_row6_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col6Dw5;                            // 0x36D4 : MCOD_table_row6_col6_dw5 / MCOD_table_row6_col6_dw5
    uint8_t rsvd36d8[8];                                                    // 0x36D8 : rsvd_36d8 / rsvd_36d8
    uint32_t mcodTableRow6Col7Dw[5];                                        // 0x36E0 : MCOD_table_row6_col7_dw0 / MCOD_table_row6_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow6Col7Dw5;                            // 0x36F4 : MCOD_table_row6_col7_dw5 / MCOD_table_row6_col7_dw5
    uint8_t rsvd36f8[8];                                                    // 0x36F8 : rsvd_36f8 / rsvd_36f8
    uint32_t mcodTableRow7Col0Dw[5];                                        // 0x3700 : MCOD_table_row7_col0_dw0 / MCOD_table_row7_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col0Dw5;                            // 0x3714 : MCOD_table_row7_col0_dw5 / MCOD_table_row7_col0_dw5
    uint8_t rsvd3718[8];                                                    // 0x3718 : rsvd_3718 / rsvd_3718
    uint32_t mcodTableRow7Col1Dw[5];                                        // 0x3720 : MCOD_table_row7_col1_dw0 / MCOD_table_row7_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col1Dw5;                            // 0x3734 : MCOD_table_row7_col1_dw5 / MCOD_table_row7_col1_dw5
    uint8_t rsvd3738[8];                                                    // 0x3738 : rsvd_3738 / rsvd_3738
    uint32_t mcodTableRow7Col2Dw[5];                                        // 0x3740 : MCOD_table_row7_col2_dw0 / MCOD_table_row7_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col2Dw5;                            // 0x3754 : MCOD_table_row7_col2_dw5 / MCOD_table_row7_col2_dw5
    uint8_t rsvd3758[8];                                                    // 0x3758 : rsvd_3758 / rsvd_3758
    uint32_t mcodTableRow7Col3Dw[5];                                        // 0x3760 : MCOD_table_row7_col3_dw0 / MCOD_table_row7_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col3Dw5;                            // 0x3774 : MCOD_table_row7_col3_dw5 / MCOD_table_row7_col3_dw5
    uint8_t rsvd3778[8];                                                    // 0x3778 : rsvd_3778 / rsvd_3778
    uint32_t mcodTableRow7Col4Dw[5];                                        // 0x3780 : MCOD_table_row7_col4_dw0 / MCOD_table_row7_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col4Dw5;                            // 0x3794 : MCOD_table_row7_col4_dw5 / MCOD_table_row7_col4_dw5
    uint8_t rsvd3798[8];                                                    // 0x3798 : rsvd_3798 / rsvd_3798
    uint32_t mcodTableRow7Col5Dw[5];                                        // 0x37A0 : MCOD_table_row7_col5_dw0 / MCOD_table_row7_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col5Dw5;                            // 0x37B4 : MCOD_table_row7_col5_dw5 / MCOD_table_row7_col5_dw5
    uint8_t rsvd37b8[8];                                                    // 0x37B8 : rsvd_37b8 / rsvd_37b8
    uint32_t mcodTableRow7Col6Dw[5];                                        // 0x37C0 : MCOD_table_row7_col6_dw0 / MCOD_table_row7_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col6Dw5;                            // 0x37D4 : MCOD_table_row7_col6_dw5 / MCOD_table_row7_col6_dw5
    uint8_t rsvd37d8[8];                                                    // 0x37D8 : rsvd_37d8 / rsvd_37d8
    uint32_t mcodTableRow7Col7Dw[5];                                        // 0x37E0 : MCOD_table_row7_col7_dw0 / MCOD_table_row7_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow7Col7Dw5;                            // 0x37F4 : MCOD_table_row7_col7_dw5 / MCOD_table_row7_col7_dw5
    uint8_t rsvd37f8[8];                                                    // 0x37F8 : rsvd_37f8 / rsvd_37f8
    uint32_t mcodTableRow8Col0Dw[5];                                        // 0x3800 : MCOD_table_row8_col0_dw0 / MCOD_table_row8_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col0Dw5;                            // 0x3814 : MCOD_table_row8_col0_dw5 / MCOD_table_row8_col0_dw5
    uint8_t rsvd3818[8];                                                    // 0x3818 : rsvd_3818 / rsvd_3818
    uint32_t mcodTableRow8Col1Dw[5];                                        // 0x3820 : MCOD_table_row8_col1_dw0 / MCOD_table_row8_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col1Dw5;                            // 0x3834 : MCOD_table_row8_col1_dw5 / MCOD_table_row8_col1_dw5
    uint8_t rsvd3838[8];                                                    // 0x3838 : rsvd_3838 / rsvd_3838
    uint32_t mcodTableRow8Col2Dw[5];                                        // 0x3840 : MCOD_table_row8_col2_dw0 / MCOD_table_row8_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col2Dw5;                            // 0x3854 : MCOD_table_row8_col2_dw5 / MCOD_table_row8_col2_dw5
    uint8_t rsvd3858[8];                                                    // 0x3858 : rsvd_3858 / rsvd_3858
    uint32_t mcodTableRow8Col3Dw[5];                                        // 0x3860 : MCOD_table_row8_col3_dw0 / MCOD_table_row8_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col3Dw5;                            // 0x3874 : MCOD_table_row8_col3_dw5 / MCOD_table_row8_col3_dw5
    uint8_t rsvd3878[8];                                                    // 0x3878 : rsvd_3878 / rsvd_3878
    uint32_t mcodTableRow8Col4Dw[5];                                        // 0x3880 : MCOD_table_row8_col4_dw0 / MCOD_table_row8_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col4Dw5;                            // 0x3894 : MCOD_table_row8_col4_dw5 / MCOD_table_row8_col4_dw5
    uint8_t rsvd3898[8];                                                    // 0x3898 : rsvd_3898 / rsvd_3898
    uint32_t mcodTableRow8Col5Dw[5];                                        // 0x38A0 : MCOD_table_row8_col5_dw0 / MCOD_table_row8_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col5Dw5;                            // 0x38B4 : MCOD_table_row8_col5_dw5 / MCOD_table_row8_col5_dw5
    uint8_t rsvd38b8[8];                                                    // 0x38B8 : rsvd_38b8 / rsvd_38b8
    uint32_t mcodTableRow8Col6Dw[5];                                        // 0x38C0 : MCOD_table_row8_col6_dw0 / MCOD_table_row8_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col6Dw5;                            // 0x38D4 : MCOD_table_row8_col6_dw5 / MCOD_table_row8_col6_dw5
    uint8_t rsvd38d8[8];                                                    // 0x38D8 : rsvd_38d8 / rsvd_38d8
    uint32_t mcodTableRow8Col7Dw[5];                                        // 0x38E0 : MCOD_table_row8_col7_dw0 / MCOD_table_row8_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow8Col7Dw5;                            // 0x38F4 : MCOD_table_row8_col7_dw5 / MCOD_table_row8_col7_dw5
    uint8_t rsvd38f8[8];                                                    // 0x38F8 : rsvd_38f8 / rsvd_38f8
    uint32_t mcodTableRow9Col0Dw[5];                                        // 0x3900 : MCOD_table_row9_col0_dw0 / MCOD_table_row9_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col0Dw5;                            // 0x3914 : MCOD_table_row9_col0_dw5 / MCOD_table_row9_col0_dw5
    uint8_t rsvd3918[8];                                                    // 0x3918 : rsvd_3918 / rsvd_3918
    uint32_t mcodTableRow9Col1Dw[5];                                        // 0x3920 : MCOD_table_row9_col1_dw0 / MCOD_table_row9_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col1Dw5;                            // 0x3934 : MCOD_table_row9_col1_dw5 / MCOD_table_row9_col1_dw5
    uint8_t rsvd3938[8];                                                    // 0x3938 : rsvd_3938 / rsvd_3938
    uint32_t mcodTableRow9Col2Dw[5];                                        // 0x3940 : MCOD_table_row9_col2_dw0 / MCOD_table_row9_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col2Dw5;                            // 0x3954 : MCOD_table_row9_col2_dw5 / MCOD_table_row9_col2_dw5
    uint8_t rsvd3958[8];                                                    // 0x3958 : rsvd_3958 / rsvd_3958
    uint32_t mcodTableRow9Col3Dw[5];                                        // 0x3960 : MCOD_table_row9_col3_dw0 / MCOD_table_row9_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col3Dw5;                            // 0x3974 : MCOD_table_row9_col3_dw5 / MCOD_table_row9_col3_dw5
    uint8_t rsvd3978[8];                                                    // 0x3978 : rsvd_3978 / rsvd_3978
    uint32_t mcodTableRow9Col4Dw[5];                                        // 0x3980 : MCOD_table_row9_col4_dw0 / MCOD_table_row9_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col4Dw5;                            // 0x3994 : MCOD_table_row9_col4_dw5 / MCOD_table_row9_col4_dw5
    uint8_t rsvd3998[8];                                                    // 0x3998 : rsvd_3998 / rsvd_3998
    uint32_t mcodTableRow9Col5Dw[5];                                        // 0x39A0 : MCOD_table_row9_col5_dw0 / MCOD_table_row9_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col5Dw5;                            // 0x39B4 : MCOD_table_row9_col5_dw5 / MCOD_table_row9_col5_dw5
    uint8_t rsvd39b8[8];                                                    // 0x39B8 : rsvd_39b8 / rsvd_39b8
    uint32_t mcodTableRow9Col6Dw[5];                                        // 0x39C0 : MCOD_table_row9_col6_dw0 / MCOD_table_row9_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col6Dw5;                            // 0x39D4 : MCOD_table_row9_col6_dw5 / MCOD_table_row9_col6_dw5
    uint8_t rsvd39d8[8];                                                    // 0x39D8 : rsvd_39d8 / rsvd_39d8
    uint32_t mcodTableRow9Col7Dw[5];                                        // 0x39E0 : MCOD_table_row9_col7_dw0 / MCOD_table_row9_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow9Col7Dw5;                            // 0x39F4 : MCOD_table_row9_col7_dw5 / MCOD_table_row9_col7_dw5
    uint8_t rsvd39f8[8];                                                    // 0x39F8 : rsvd_39f8 / rsvd_39f8
    uint32_t mcodTableRowaCol0Dw[5];                                        // 0x3A00 : MCOD_table_rowa_col0_dw0 / MCOD_table_rowa_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol0Dw5;                           // 0x3A14 : MCOD_table_rowa_col0_dw5 / MCOD_table_rowa_col0_dw5
    uint8_t rsvd3a18[8];                                                    // 0x3A18 : rsvd_3a18 / rsvd_3a18
    uint32_t mcodTableRowaCol1Dw[5];                                        // 0x3A20 : MCOD_table_rowa_col1_dw0 / MCOD_table_rowa_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol1Dw5;                           // 0x3A34 : MCOD_table_rowa_col1_dw5 / MCOD_table_rowa_col1_dw5
    uint8_t rsvd3a38[8];                                                    // 0x3A38 : rsvd_3a38 / rsvd_3a38
    uint32_t mcodTableRowaCol2Dw[5];                                        // 0x3A40 : MCOD_table_rowa_col2_dw0 / MCOD_table_rowa_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol2Dw5;                           // 0x3A54 : MCOD_table_rowa_col2_dw5 / MCOD_table_rowa_col2_dw5
    uint8_t rsvd3a58[8];                                                    // 0x3A58 : rsvd_3a58 / rsvd_3a58
    uint32_t mcodTableRowaCol3Dw[5];                                        // 0x3A60 : MCOD_table_rowa_col3_dw0 / MCOD_table_rowa_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol3Dw5;                           // 0x3A74 : MCOD_table_rowa_col3_dw5 / MCOD_table_rowa_col3_dw5
    uint8_t rsvd3a78[8];                                                    // 0x3A78 : rsvd_3a78 / rsvd_3a78
    uint32_t mcodTableRowaCol4Dw[5];                                        // 0x3A80 : MCOD_table_rowa_col4_dw0 / MCOD_table_rowa_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol4Dw5;                           // 0x3A94 : MCOD_table_rowa_col4_dw5 / MCOD_table_rowa_col4_dw5
    uint8_t rsvd3a98[8];                                                    // 0x3A98 : rsvd_3a98 / rsvd_3a98
    uint32_t mcodTableRowaCol5Dw[5];                                        // 0x3AA0 : MCOD_table_rowa_col5_dw0 / MCOD_table_rowa_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol5Dw5;                           // 0x3AB4 : MCOD_table_rowa_col5_dw5 / MCOD_table_rowa_col5_dw5
    uint8_t rsvd3ab8[8];                                                    // 0x3AB8 : rsvd_3ab8 / rsvd_3ab8
    uint32_t mcodTableRowaCol6Dw[5];                                        // 0x3AC0 : MCOD_table_rowa_col6_dw0 / MCOD_table_rowa_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol6Dw5;                           // 0x3AD4 : MCOD_table_rowa_col6_dw5 / MCOD_table_rowa_col6_dw5
    uint8_t rsvd3ad8[8];                                                    // 0x3AD8 : rsvd_3ad8 / rsvd_3ad8
    uint32_t mcodTableRowaCol7Dw[5];                                        // 0x3AE0 : MCOD_table_rowa_col7_dw0 / MCOD_table_rowa_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRowaCol7Dw5;                           // 0x3AF4 : MCOD_table_rowa_col7_dw5 / MCOD_table_rowa_col7_dw5
    uint8_t rsvd3af8[8];                                                    // 0x3AF8 : rsvd_3af8 / rsvd_3af8
    uint32_t mcodTableRowbCol0Dw[5];                                        // 0x3B00 : MCOD_table_rowb_col0_dw0 / MCOD_table_rowb_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol0Dw5;                           // 0x3B14 : MCOD_table_rowb_col0_dw5 / MCOD_table_rowb_col0_dw5
    uint8_t rsvd3b18[8];                                                    // 0x3B18 : rsvd_3b18 / rsvd_3b18
    uint32_t mcodTableRowbCol1Dw[5];                                        // 0x3B20 : MCOD_table_rowb_col1_dw0 / MCOD_table_rowb_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol1Dw5;                           // 0x3B34 : MCOD_table_rowb_col1_dw5 / MCOD_table_rowb_col1_dw5
    uint8_t rsvd3b38[8];                                                    // 0x3B38 : rsvd_3b38 / rsvd_3b38
    uint32_t mcodTableRowbCol2Dw[5];                                        // 0x3B40 : MCOD_table_rowb_col2_dw0 / MCOD_table_rowb_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol2Dw5;                           // 0x3B54 : MCOD_table_rowb_col2_dw5 / MCOD_table_rowb_col2_dw5
    uint8_t rsvd3b58[8];                                                    // 0x3B58 : rsvd_3b58 / rsvd_3b58
    uint32_t mcodTableRowbCol3Dw[5];                                        // 0x3B60 : MCOD_table_rowb_col3_dw0 / MCOD_table_rowb_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol3Dw5;                           // 0x3B74 : MCOD_table_rowb_col3_dw5 / MCOD_table_rowb_col3_dw5
    uint8_t rsvd3b78[8];                                                    // 0x3B78 : rsvd_3b78 / rsvd_3b78
    uint32_t mcodTableRowbCol4Dw[5];                                        // 0x3B80 : MCOD_table_rowb_col4_dw0 / MCOD_table_rowb_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol4Dw5;                           // 0x3B94 : MCOD_table_rowb_col4_dw5 / MCOD_table_rowb_col4_dw5
    uint8_t rsvd3b98[8];                                                    // 0x3B98 : rsvd_3b98 / rsvd_3b98
    uint32_t mcodTableRowbCol5Dw[5];                                        // 0x3BA0 : MCOD_table_rowb_col5_dw0 / MCOD_table_rowb_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol5Dw5;                           // 0x3BB4 : MCOD_table_rowb_col5_dw5 / MCOD_table_rowb_col5_dw5
    uint8_t rsvd3bb8[8];                                                    // 0x3BB8 : rsvd_3bb8 / rsvd_3bb8
    uint32_t mcodTableRowbCol6Dw[5];                                        // 0x3BC0 : MCOD_table_rowb_col6_dw0 / MCOD_table_rowb_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol6Dw5;                           // 0x3BD4 : MCOD_table_rowb_col6_dw5 / MCOD_table_rowb_col6_dw5
    uint8_t rsvd3bd8[8];                                                    // 0x3BD8 : rsvd_3bd8 / rsvd_3bd8
    uint32_t mcodTableRowbCol7Dw[5];                                        // 0x3BE0 : MCOD_table_rowb_col7_dw0 / MCOD_table_rowb_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRowbCol7Dw5;                           // 0x3BF4 : MCOD_table_rowb_col7_dw5 / MCOD_table_rowb_col7_dw5
    uint8_t rsvd3bf8[8];                                                    // 0x3BF8 : rsvd_3bf8 / rsvd_3bf8
    uint32_t mcodTableRowcCol0Dw[5];                                        // 0x3C00 : MCOD_table_rowc_col0_dw0 / MCOD_table_rowc_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol0Dw5;                           // 0x3C14 : MCOD_table_rowc_col0_dw5 / MCOD_table_rowc_col0_dw5
    uint8_t rsvd3c18[8];                                                    // 0x3C18 : rsvd_3c18 / rsvd_3c18
    uint32_t mcodTableRowcCol1Dw[5];                                        // 0x3C20 : MCOD_table_rowc_col1_dw0 / MCOD_table_rowc_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol1Dw5;                           // 0x3C34 : MCOD_table_rowc_col1_dw5 / MCOD_table_rowc_col1_dw5
    uint8_t rsvd3c38[8];                                                    // 0x3C38 : rsvd_3c38 / rsvd_3c38
    uint32_t mcodTableRowcCol2Dw[5];                                        // 0x3C40 : MCOD_table_rowc_col2_dw0 / MCOD_table_rowc_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol2Dw5;                           // 0x3C54 : MCOD_table_rowc_col2_dw5 / MCOD_table_rowc_col2_dw5
    uint8_t rsvd3c58[8];                                                    // 0x3C58 : rsvd_3c58 / rsvd_3c58
    uint32_t mcodTableRowcCol3Dw[5];                                        // 0x3C60 : MCOD_table_rowc_col3_dw0 / MCOD_table_rowc_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol3Dw5;                           // 0x3C74 : MCOD_table_rowc_col3_dw5 / MCOD_table_rowc_col3_dw5
    uint8_t rsvd3c78[8];                                                    // 0x3C78 : rsvd_3c78 / rsvd_3c78
    uint32_t mcodTableRowcCol4Dw[5];                                        // 0x3C80 : MCOD_table_rowc_col4_dw0 / MCOD_table_rowc_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol4Dw5;                           // 0x3C94 : MCOD_table_rowc_col4_dw5 / MCOD_table_rowc_col4_dw5
    uint8_t rsvd3c98[8];                                                    // 0x3C98 : rsvd_3c98 / rsvd_3c98
    uint32_t mcodTableRowcCol5Dw[5];                                        // 0x3CA0 : MCOD_table_rowc_col5_dw0 / MCOD_table_rowc_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol5Dw5;                           // 0x3CB4 : MCOD_table_rowc_col5_dw5 / MCOD_table_rowc_col5_dw5
    uint8_t rsvd3cb8[8];                                                    // 0x3CB8 : rsvd_3cb8 / rsvd_3cb8
    uint32_t mcodTableRowcCol6Dw[5];                                        // 0x3CC0 : MCOD_table_rowc_col6_dw0 / MCOD_table_rowc_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol6Dw5;                           // 0x3CD4 : MCOD_table_rowc_col6_dw5 / MCOD_table_rowc_col6_dw5
    uint8_t rsvd3cd8[8];                                                    // 0x3CD8 : rsvd_3cd8 / rsvd_3cd8
    uint32_t mcodTableRowcCol7Dw[5];                                        // 0x3CE0 : MCOD_table_rowc_col7_dw0 / MCOD_table_rowc_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRowcCol7Dw5;                           // 0x3CF4 : MCOD_table_rowc_col7_dw5 / MCOD_table_rowc_col7_dw5
    uint8_t rsvd3cf8[8];                                                    // 0x3CF8 : rsvd_3cf8 / rsvd_3cf8
    uint32_t mcodTableRowdCol0Dw[5];                                        // 0x3D00 : MCOD_table_rowd_col0_dw0 / MCOD_table_rowd_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol0Dw5;                           // 0x3D14 : MCOD_table_rowd_col0_dw5 / MCOD_table_rowd_col0_dw5
    uint8_t rsvd3d18[8];                                                    // 0x3D18 : rsvd_3d18 / rsvd_3d18
    uint32_t mcodTableRowdCol1Dw[5];                                        // 0x3D20 : MCOD_table_rowd_col1_dw0 / MCOD_table_rowd_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol1Dw5;                           // 0x3D34 : MCOD_table_rowd_col1_dw5 / MCOD_table_rowd_col1_dw5
    uint8_t rsvd3d38[8];                                                    // 0x3D38 : rsvd_3d38 / rsvd_3d38
    uint32_t mcodTableRowdCol2Dw[5];                                        // 0x3D40 : MCOD_table_rowd_col2_dw0 / MCOD_table_rowd_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol2Dw5;                           // 0x3D54 : MCOD_table_rowd_col2_dw5 / MCOD_table_rowd_col2_dw5
    uint8_t rsvd3d58[8];                                                    // 0x3D58 : rsvd_3d58 / rsvd_3d58
    uint32_t mcodTableRowdCol3Dw[5];                                        // 0x3D60 : MCOD_table_rowd_col3_dw0 / MCOD_table_rowd_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol3Dw5;                           // 0x3D74 : MCOD_table_rowd_col3_dw5 / MCOD_table_rowd_col3_dw5
    uint8_t rsvd3d78[8];                                                    // 0x3D78 : rsvd_3d78 / rsvd_3d78
    uint32_t mcodTableRowdCol4Dw[5];                                        // 0x3D80 : MCOD_table_rowd_col4_dw0 / MCOD_table_rowd_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol4Dw5;                           // 0x3D94 : MCOD_table_rowd_col4_dw5 / MCOD_table_rowd_col4_dw5
    uint8_t rsvd3d98[8];                                                    // 0x3D98 : rsvd_3d98 / rsvd_3d98
    uint32_t mcodTableRowdCol5Dw[5];                                        // 0x3DA0 : MCOD_table_rowd_col5_dw0 / MCOD_table_rowd_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol5Dw5;                           // 0x3DB4 : MCOD_table_rowd_col5_dw5 / MCOD_table_rowd_col5_dw5
    uint8_t rsvd3db8[8];                                                    // 0x3DB8 : rsvd_3db8 / rsvd_3db8
    uint32_t mcodTableRowdCol6Dw[5];                                        // 0x3DC0 : MCOD_table_rowd_col6_dw0 / MCOD_table_rowd_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol6Dw5;                           // 0x3DD4 : MCOD_table_rowd_col6_dw5 / MCOD_table_rowd_col6_dw5
    uint8_t rsvd3dd8[8];                                                    // 0x3DD8 : rsvd_3dd8 / rsvd_3dd8
    uint32_t mcodTableRowdCol7Dw[5];                                        // 0x3DE0 : MCOD_table_rowd_col7_dw0 / MCOD_table_rowd_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRowdCol7Dw5;                           // 0x3DF4 : MCOD_table_rowd_col7_dw5 / MCOD_table_rowd_col7_dw5
    uint8_t rsvd3df8[8];                                                    // 0x3DF8 : rsvd_3df8 / rsvd_3df8
    uint32_t mcodTableRoweCol0Dw[5];                                        // 0x3E00 : MCOD_table_rowe_col0_dw0 / MCOD_table_rowe_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol0Dw5;                           // 0x3E14 : MCOD_table_rowe_col0_dw5 / MCOD_table_rowe_col0_dw5
    uint8_t rsvd3e18[8];                                                    // 0x3E18 : rsvd_3e18 / rsvd_3e18
    uint32_t mcodTableRoweCol1Dw[5];                                        // 0x3E20 : MCOD_table_rowe_col1_dw0 / MCOD_table_rowe_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol1Dw5;                           // 0x3E34 : MCOD_table_rowe_col1_dw5 / MCOD_table_rowe_col1_dw5
    uint8_t rsvd3e38[8];                                                    // 0x3E38 : rsvd_3e38 / rsvd_3e38
    uint32_t mcodTableRoweCol2Dw[5];                                        // 0x3E40 : MCOD_table_rowe_col2_dw0 / MCOD_table_rowe_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol2Dw5;                           // 0x3E54 : MCOD_table_rowe_col2_dw5 / MCOD_table_rowe_col2_dw5
    uint8_t rsvd3e58[8];                                                    // 0x3E58 : rsvd_3e58 / rsvd_3e58
    uint32_t mcodTableRoweCol3Dw[5];                                        // 0x3E60 : MCOD_table_rowe_col3_dw0 / MCOD_table_rowe_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol3Dw5;                           // 0x3E74 : MCOD_table_rowe_col3_dw5 / MCOD_table_rowe_col3_dw5
    uint8_t rsvd3e78[8];                                                    // 0x3E78 : rsvd_3e78 / rsvd_3e78
    uint32_t mcodTableRoweCol4Dw[5];                                        // 0x3E80 : MCOD_table_rowe_col4_dw0 / MCOD_table_rowe_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol4Dw5;                           // 0x3E94 : MCOD_table_rowe_col4_dw5 / MCOD_table_rowe_col4_dw5
    uint8_t rsvd3e98[8];                                                    // 0x3E98 : rsvd_3e98 / rsvd_3e98
    uint32_t mcodTableRoweCol5Dw[5];                                        // 0x3EA0 : MCOD_table_rowe_col5_dw0 / MCOD_table_rowe_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol5Dw5;                           // 0x3EB4 : MCOD_table_rowe_col5_dw5 / MCOD_table_rowe_col5_dw5
    uint8_t rsvd3eb8[8];                                                    // 0x3EB8 : rsvd_3eb8 / rsvd_3eb8
    uint32_t mcodTableRoweCol6Dw[5];                                        // 0x3EC0 : MCOD_table_rowe_col6_dw0 / MCOD_table_rowe_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol6Dw5;                           // 0x3ED4 : MCOD_table_rowe_col6_dw5 / MCOD_table_rowe_col6_dw5
    uint8_t rsvd3ed8[8];                                                    // 0x3ED8 : rsvd_3ed8 / rsvd_3ed8
    uint32_t mcodTableRoweCol7Dw[5];                                        // 0x3EE0 : MCOD_table_rowe_col7_dw0 / MCOD_table_rowe_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRoweCol7Dw5;                           // 0x3EF4 : MCOD_table_rowe_col7_dw5 / MCOD_table_rowe_col7_dw5
    uint8_t rsvd3ef8[8];                                                    // 0x3EF8 : rsvd_3ef8 / rsvd_3ef8
    uint32_t mcodTableRowfCol0Dw[5];                                        // 0x3F00 : MCOD_table_rowf_col0_dw0 / MCOD_table_rowf_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol0Dw5;                           // 0x3F14 : MCOD_table_rowf_col0_dw5 / MCOD_table_rowf_col0_dw5
    uint8_t rsvd3f18[8];                                                    // 0x3F18 : rsvd_3f18 / rsvd_3f18
    uint32_t mcodTableRowfCol1Dw[5];                                        // 0x3F20 : MCOD_table_rowf_col1_dw0 / MCOD_table_rowf_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol1Dw5;                           // 0x3F34 : MCOD_table_rowf_col1_dw5 / MCOD_table_rowf_col1_dw5
    uint8_t rsvd3f38[8];                                                    // 0x3F38 : rsvd_3f38 / rsvd_3f38
    uint32_t mcodTableRowfCol2Dw[5];                                        // 0x3F40 : MCOD_table_rowf_col2_dw0 / MCOD_table_rowf_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol2Dw5;                           // 0x3F54 : MCOD_table_rowf_col2_dw5 / MCOD_table_rowf_col2_dw5
    uint8_t rsvd3f58[8];                                                    // 0x3F58 : rsvd_3f58 / rsvd_3f58
    uint32_t mcodTableRowfCol3Dw[5];                                        // 0x3F60 : MCOD_table_rowf_col3_dw0 / MCOD_table_rowf_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol3Dw5;                           // 0x3F74 : MCOD_table_rowf_col3_dw5 / MCOD_table_rowf_col3_dw5
    uint8_t rsvd3f78[8];                                                    // 0x3F78 : rsvd_3f78 / rsvd_3f78
    uint32_t mcodTableRowfCol4Dw[5];                                        // 0x3F80 : MCOD_table_rowf_col4_dw0 / MCOD_table_rowf_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol4Dw5;                           // 0x3F94 : MCOD_table_rowf_col4_dw5 / MCOD_table_rowf_col4_dw5
    uint8_t rsvd3f98[8];                                                    // 0x3F98 : rsvd_3f98 / rsvd_3f98
    uint32_t mcodTableRowfCol5Dw[5];                                        // 0x3FA0 : MCOD_table_rowf_col5_dw0 / MCOD_table_rowf_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol5Dw5;                           // 0x3FB4 : MCOD_table_rowf_col5_dw5 / MCOD_table_rowf_col5_dw5
    uint8_t rsvd3fb8[8];                                                    // 0x3FB8 : rsvd_3fb8 / rsvd_3fb8
    uint32_t mcodTableRowfCol6Dw[5];                                        // 0x3FC0 : MCOD_table_rowf_col6_dw0 / MCOD_table_rowf_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol6Dw5;                           // 0x3FD4 : MCOD_table_rowf_col6_dw5 / MCOD_table_rowf_col6_dw5
    uint8_t rsvd3fd8[8];                                                    // 0x3FD8 : rsvd_3fd8 / rsvd_3fd8
    uint32_t mcodTableRowfCol7Dw[5];                                        // 0x3FE0 : MCOD_table_rowf_col7_dw0 / MCOD_table_rowf_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRowfCol7Dw5;                           // 0x3FF4 : MCOD_table_rowf_col7_dw5 / MCOD_table_rowf_col7_dw5
    uint8_t rsvd3ff8[8];                                                    // 0x3FF8 : rsvd_3ff8 / rsvd_3ff8
    uint32_t mcodTableRow10Col0Dw[5];                                       // 0x4000 : MCOD_table_row10_col0_dw0 / MCOD_table_row10_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col0Dw5;                           // 0x4014 : MCOD_table_row10_col0_dw5 / MCOD_table_row10_col0_dw5
    uint8_t rsvd4018[8];                                                    // 0x4018 : rsvd_4018 / rsvd_4018
    uint32_t mcodTableRow10Col1Dw[5];                                       // 0x4020 : MCOD_table_row10_col1_dw0 / MCOD_table_row10_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col1Dw5;                           // 0x4034 : MCOD_table_row10_col1_dw5 / MCOD_table_row10_col1_dw5
    uint8_t rsvd4038[8];                                                    // 0x4038 : rsvd_4038 / rsvd_4038
    uint32_t mcodTableRow10Col2Dw[5];                                       // 0x4040 : MCOD_table_row10_col2_dw0 / MCOD_table_row10_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col2Dw5;                           // 0x4054 : MCOD_table_row10_col2_dw5 / MCOD_table_row10_col2_dw5
    uint8_t rsvd4058[8];                                                    // 0x4058 : rsvd_4058 / rsvd_4058
    uint32_t mcodTableRow10Col3Dw[5];                                       // 0x4060 : MCOD_table_row10_col3_dw0 / MCOD_table_row10_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col3Dw5;                           // 0x4074 : MCOD_table_row10_col3_dw5 / MCOD_table_row10_col3_dw5
    uint8_t rsvd4078[8];                                                    // 0x4078 : rsvd_4078 / rsvd_4078
    uint32_t mcodTableRow10Col4Dw[5];                                       // 0x4080 : MCOD_table_row10_col4_dw0 / MCOD_table_row10_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col4Dw5;                           // 0x4094 : MCOD_table_row10_col4_dw5 / MCOD_table_row10_col4_dw5
    uint8_t rsvd4098[8];                                                    // 0x4098 : rsvd_4098 / rsvd_4098
    uint32_t mcodTableRow10Col5Dw[5];                                       // 0x40A0 : MCOD_table_row10_col5_dw0 / MCOD_table_row10_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col5Dw5;                           // 0x40B4 : MCOD_table_row10_col5_dw5 / MCOD_table_row10_col5_dw5
    uint8_t rsvd40b8[8];                                                    // 0x40B8 : rsvd_40b8 / rsvd_40b8
    uint32_t mcodTableRow10Col6Dw[5];                                       // 0x40C0 : MCOD_table_row10_col6_dw0 / MCOD_table_row10_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col6Dw5;                           // 0x40D4 : MCOD_table_row10_col6_dw5 / MCOD_table_row10_col6_dw5
    uint8_t rsvd40d8[8];                                                    // 0x40D8 : rsvd_40d8 / rsvd_40d8
    uint32_t mcodTableRow10Col7Dw[5];                                       // 0x40E0 : MCOD_table_row10_col7_dw0 / MCOD_table_row10_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow10Col7Dw5;                           // 0x40F4 : MCOD_table_row10_col7_dw5 / MCOD_table_row10_col7_dw5
    uint8_t rsvd40f8[8];                                                    // 0x40F8 : rsvd_40f8 / rsvd_40f8
    uint32_t mcodTableRow11Col0Dw[5];                                       // 0x4100 : MCOD_table_row11_col0_dw0 / MCOD_table_row11_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col0Dw5;                           // 0x4114 : MCOD_table_row11_col0_dw5 / MCOD_table_row11_col0_dw5
    uint8_t rsvd4118[8];                                                    // 0x4118 : rsvd_4118 / rsvd_4118
    uint32_t mcodTableRow11Col1Dw[5];                                       // 0x4120 : MCOD_table_row11_col1_dw0 / MCOD_table_row11_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col1Dw5;                           // 0x4134 : MCOD_table_row11_col1_dw5 / MCOD_table_row11_col1_dw5
    uint8_t rsvd4138[8];                                                    // 0x4138 : rsvd_4138 / rsvd_4138
    uint32_t mcodTableRow11Col2Dw[5];                                       // 0x4140 : MCOD_table_row11_col2_dw0 / MCOD_table_row11_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col2Dw5;                           // 0x4154 : MCOD_table_row11_col2_dw5 / MCOD_table_row11_col2_dw5
    uint8_t rsvd4158[8];                                                    // 0x4158 : rsvd_4158 / rsvd_4158
    uint32_t mcodTableRow11Col3Dw[5];                                       // 0x4160 : MCOD_table_row11_col3_dw0 / MCOD_table_row11_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col3Dw5;                           // 0x4174 : MCOD_table_row11_col3_dw5 / MCOD_table_row11_col3_dw5
    uint8_t rsvd4178[8];                                                    // 0x4178 : rsvd_4178 / rsvd_4178
    uint32_t mcodTableRow11Col4Dw[5];                                       // 0x4180 : MCOD_table_row11_col4_dw0 / MCOD_table_row11_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col4Dw5;                           // 0x4194 : MCOD_table_row11_col4_dw5 / MCOD_table_row11_col4_dw5
    uint8_t rsvd4198[8];                                                    // 0x4198 : rsvd_4198 / rsvd_4198
    uint32_t mcodTableRow11Col5Dw[5];                                       // 0x41A0 : MCOD_table_row11_col5_dw0 / MCOD_table_row11_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col5Dw5;                           // 0x41B4 : MCOD_table_row11_col5_dw5 / MCOD_table_row11_col5_dw5
    uint8_t rsvd41b8[8];                                                    // 0x41B8 : rsvd_41b8 / rsvd_41b8
    uint32_t mcodTableRow11Col6Dw[5];                                       // 0x41C0 : MCOD_table_row11_col6_dw0 / MCOD_table_row11_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col6Dw5;                           // 0x41D4 : MCOD_table_row11_col6_dw5 / MCOD_table_row11_col6_dw5
    uint8_t rsvd41d8[8];                                                    // 0x41D8 : rsvd_41d8 / rsvd_41d8
    uint32_t mcodTableRow11Col7Dw[5];                                       // 0x41E0 : MCOD_table_row11_col7_dw0 / MCOD_table_row11_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow11Col7Dw5;                           // 0x41F4 : MCOD_table_row11_col7_dw5 / MCOD_table_row11_col7_dw5
    uint8_t rsvd41f8[8];                                                    // 0x41F8 : rsvd_41f8 / rsvd_41f8
    uint32_t mcodTableRow12Col0Dw[5];                                       // 0x4200 : MCOD_table_row12_col0_dw0 / MCOD_table_row12_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col0Dw5;                           // 0x4214 : MCOD_table_row12_col0_dw5 / MCOD_table_row12_col0_dw5
    uint8_t rsvd4218[8];                                                    // 0x4218 : rsvd_4218 / rsvd_4218
    uint32_t mcodTableRow12Col1Dw[5];                                       // 0x4220 : MCOD_table_row12_col1_dw0 / MCOD_table_row12_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col1Dw5;                           // 0x4234 : MCOD_table_row12_col1_dw5 / MCOD_table_row12_col1_dw5
    uint8_t rsvd4238[8];                                                    // 0x4238 : rsvd_4238 / rsvd_4238
    uint32_t mcodTableRow12Col2Dw[5];                                       // 0x4240 : MCOD_table_row12_col2_dw0 / MCOD_table_row12_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col2Dw5;                           // 0x4254 : MCOD_table_row12_col2_dw5 / MCOD_table_row12_col2_dw5
    uint8_t rsvd4258[8];                                                    // 0x4258 : rsvd_4258 / rsvd_4258
    uint32_t mcodTableRow12Col3Dw[5];                                       // 0x4260 : MCOD_table_row12_col3_dw0 / MCOD_table_row12_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col3Dw5;                           // 0x4274 : MCOD_table_row12_col3_dw5 / MCOD_table_row12_col3_dw5
    uint8_t rsvd4278[8];                                                    // 0x4278 : rsvd_4278 / rsvd_4278
    uint32_t mcodTableRow12Col4Dw[5];                                       // 0x4280 : MCOD_table_row12_col4_dw0 / MCOD_table_row12_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col4Dw5;                           // 0x4294 : MCOD_table_row12_col4_dw5 / MCOD_table_row12_col4_dw5
    uint8_t rsvd4298[8];                                                    // 0x4298 : rsvd_4298 / rsvd_4298
    uint32_t mcodTableRow12Col5Dw[5];                                       // 0x42A0 : MCOD_table_row12_col5_dw0 / MCOD_table_row12_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col5Dw5;                           // 0x42B4 : MCOD_table_row12_col5_dw5 / MCOD_table_row12_col5_dw5
    uint8_t rsvd42b8[8];                                                    // 0x42B8 : rsvd_42b8 / rsvd_42b8
    uint32_t mcodTableRow12Col6Dw[5];                                       // 0x42C0 : MCOD_table_row12_col6_dw0 / MCOD_table_row12_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col6Dw5;                           // 0x42D4 : MCOD_table_row12_col6_dw5 / MCOD_table_row12_col6_dw5
    uint8_t rsvd42d8[8];                                                    // 0x42D8 : rsvd_42d8 / rsvd_42d8
    uint32_t mcodTableRow12Col7Dw[5];                                       // 0x42E0 : MCOD_table_row12_col7_dw0 / MCOD_table_row12_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow12Col7Dw5;                           // 0x42F4 : MCOD_table_row12_col7_dw5 / MCOD_table_row12_col7_dw5
    uint8_t rsvd42f8[8];                                                    // 0x42F8 : rsvd_42f8 / rsvd_42f8
    uint32_t mcodTableRow13Col0Dw[5];                                       // 0x4300 : MCOD_table_row13_col0_dw0 / MCOD_table_row13_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col0Dw5;                           // 0x4314 : MCOD_table_row13_col0_dw5 / MCOD_table_row13_col0_dw5
    uint8_t rsvd4318[8];                                                    // 0x4318 : rsvd_4318 / rsvd_4318
    uint32_t mcodTableRow13Col1Dw[5];                                       // 0x4320 : MCOD_table_row13_col1_dw0 / MCOD_table_row13_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col1Dw5;                           // 0x4334 : MCOD_table_row13_col1_dw5 / MCOD_table_row13_col1_dw5
    uint8_t rsvd4338[8];                                                    // 0x4338 : rsvd_4338 / rsvd_4338
    uint32_t mcodTableRow13Col2Dw[5];                                       // 0x4340 : MCOD_table_row13_col2_dw0 / MCOD_table_row13_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col2Dw5;                           // 0x4354 : MCOD_table_row13_col2_dw5 / MCOD_table_row13_col2_dw5
    uint8_t rsvd4358[8];                                                    // 0x4358 : rsvd_4358 / rsvd_4358
    uint32_t mcodTableRow13Col3Dw[5];                                       // 0x4360 : MCOD_table_row13_col3_dw0 / MCOD_table_row13_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col3Dw5;                           // 0x4374 : MCOD_table_row13_col3_dw5 / MCOD_table_row13_col3_dw5
    uint8_t rsvd4378[8];                                                    // 0x4378 : rsvd_4378 / rsvd_4378
    uint32_t mcodTableRow13Col4Dw[5];                                       // 0x4380 : MCOD_table_row13_col4_dw0 / MCOD_table_row13_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col4Dw5;                           // 0x4394 : MCOD_table_row13_col4_dw5 / MCOD_table_row13_col4_dw5
    uint8_t rsvd4398[8];                                                    // 0x4398 : rsvd_4398 / rsvd_4398
    uint32_t mcodTableRow13Col5Dw[5];                                       // 0x43A0 : MCOD_table_row13_col5_dw0 / MCOD_table_row13_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col5Dw5;                           // 0x43B4 : MCOD_table_row13_col5_dw5 / MCOD_table_row13_col5_dw5
    uint8_t rsvd43b8[8];                                                    // 0x43B8 : rsvd_43b8 / rsvd_43b8
    uint32_t mcodTableRow13Col6Dw[5];                                       // 0x43C0 : MCOD_table_row13_col6_dw0 / MCOD_table_row13_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col6Dw5;                           // 0x43D4 : MCOD_table_row13_col6_dw5 / MCOD_table_row13_col6_dw5
    uint8_t rsvd43d8[8];                                                    // 0x43D8 : rsvd_43d8 / rsvd_43d8
    uint32_t mcodTableRow13Col7Dw[5];                                       // 0x43E0 : MCOD_table_row13_col7_dw0 / MCOD_table_row13_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow13Col7Dw5;                           // 0x43F4 : MCOD_table_row13_col7_dw5 / MCOD_table_row13_col7_dw5
    uint8_t rsvd43f8[8];                                                    // 0x43F8 : rsvd_43f8 / rsvd_43f8
    uint32_t mcodTableRow14Col0Dw[5];                                       // 0x4400 : MCOD_table_row14_col0_dw0 / MCOD_table_row14_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col0Dw5;                           // 0x4414 : MCOD_table_row14_col0_dw5 / MCOD_table_row14_col0_dw5
    uint8_t rsvd4418[8];                                                    // 0x4418 : rsvd_4418 / rsvd_4418
    uint32_t mcodTableRow14Col1Dw[5];                                       // 0x4420 : MCOD_table_row14_col1_dw0 / MCOD_table_row14_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col1Dw5;                           // 0x4434 : MCOD_table_row14_col1_dw5 / MCOD_table_row14_col1_dw5
    uint8_t rsvd4438[8];                                                    // 0x4438 : rsvd_4438 / rsvd_4438
    uint32_t mcodTableRow14Col2Dw[5];                                       // 0x4440 : MCOD_table_row14_col2_dw0 / MCOD_table_row14_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col2Dw5;                           // 0x4454 : MCOD_table_row14_col2_dw5 / MCOD_table_row14_col2_dw5
    uint8_t rsvd4458[8];                                                    // 0x4458 : rsvd_4458 / rsvd_4458
    uint32_t mcodTableRow14Col3Dw[5];                                       // 0x4460 : MCOD_table_row14_col3_dw0 / MCOD_table_row14_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col3Dw5;                           // 0x4474 : MCOD_table_row14_col3_dw5 / MCOD_table_row14_col3_dw5
    uint8_t rsvd4478[8];                                                    // 0x4478 : rsvd_4478 / rsvd_4478
    uint32_t mcodTableRow14Col4Dw[5];                                       // 0x4480 : MCOD_table_row14_col4_dw0 / MCOD_table_row14_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col4Dw5;                           // 0x4494 : MCOD_table_row14_col4_dw5 / MCOD_table_row14_col4_dw5
    uint8_t rsvd4498[8];                                                    // 0x4498 : rsvd_4498 / rsvd_4498
    uint32_t mcodTableRow14Col5Dw[5];                                       // 0x44A0 : MCOD_table_row14_col5_dw0 / MCOD_table_row14_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col5Dw5;                           // 0x44B4 : MCOD_table_row14_col5_dw5 / MCOD_table_row14_col5_dw5
    uint8_t rsvd44b8[8];                                                    // 0x44B8 : rsvd_44b8 / rsvd_44b8
    uint32_t mcodTableRow14Col6Dw[5];                                       // 0x44C0 : MCOD_table_row14_col6_dw0 / MCOD_table_row14_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col6Dw5;                           // 0x44D4 : MCOD_table_row14_col6_dw5 / MCOD_table_row14_col6_dw5
    uint8_t rsvd44d8[8];                                                    // 0x44D8 : rsvd_44d8 / rsvd_44d8
    uint32_t mcodTableRow14Col7Dw[5];                                       // 0x44E0 : MCOD_table_row14_col7_dw0 / MCOD_table_row14_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow14Col7Dw5;                           // 0x44F4 : MCOD_table_row14_col7_dw5 / MCOD_table_row14_col7_dw5
    uint8_t rsvd44f8[8];                                                    // 0x44F8 : rsvd_44f8 / rsvd_44f8
    uint32_t mcodTableRow15Col0Dw[5];                                       // 0x4500 : MCOD_table_row15_col0_dw0 / MCOD_table_row15_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col0Dw5;                           // 0x4514 : MCOD_table_row15_col0_dw5 / MCOD_table_row15_col0_dw5
    uint8_t rsvd4518[8];                                                    // 0x4518 : rsvd_4518 / rsvd_4518
    uint32_t mcodTableRow15Col1Dw[5];                                       // 0x4520 : MCOD_table_row15_col1_dw0 / MCOD_table_row15_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col1Dw5;                           // 0x4534 : MCOD_table_row15_col1_dw5 / MCOD_table_row15_col1_dw5
    uint8_t rsvd4538[8];                                                    // 0x4538 : rsvd_4538 / rsvd_4538
    uint32_t mcodTableRow15Col2Dw[5];                                       // 0x4540 : MCOD_table_row15_col2_dw0 / MCOD_table_row15_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col2Dw5;                           // 0x4554 : MCOD_table_row15_col2_dw5 / MCOD_table_row15_col2_dw5
    uint8_t rsvd4558[8];                                                    // 0x4558 : rsvd_4558 / rsvd_4558
    uint32_t mcodTableRow15Col3Dw[5];                                       // 0x4560 : MCOD_table_row15_col3_dw0 / MCOD_table_row15_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col3Dw5;                           // 0x4574 : MCOD_table_row15_col3_dw5 / MCOD_table_row15_col3_dw5
    uint8_t rsvd4578[8];                                                    // 0x4578 : rsvd_4578 / rsvd_4578
    uint32_t mcodTableRow15Col4Dw[5];                                       // 0x4580 : MCOD_table_row15_col4_dw0 / MCOD_table_row15_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col4Dw5;                           // 0x4594 : MCOD_table_row15_col4_dw5 / MCOD_table_row15_col4_dw5
    uint8_t rsvd4598[8];                                                    // 0x4598 : rsvd_4598 / rsvd_4598
    uint32_t mcodTableRow15Col5Dw[5];                                       // 0x45A0 : MCOD_table_row15_col5_dw0 / MCOD_table_row15_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col5Dw5;                           // 0x45B4 : MCOD_table_row15_col5_dw5 / MCOD_table_row15_col5_dw5
    uint8_t rsvd45b8[8];                                                    // 0x45B8 : rsvd_45b8 / rsvd_45b8
    uint32_t mcodTableRow15Col6Dw[5];                                       // 0x45C0 : MCOD_table_row15_col6_dw0 / MCOD_table_row15_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col6Dw5;                           // 0x45D4 : MCOD_table_row15_col6_dw5 / MCOD_table_row15_col6_dw5
    uint8_t rsvd45d8[8];                                                    // 0x45D8 : rsvd_45d8 / rsvd_45d8
    uint32_t mcodTableRow15Col7Dw[5];                                       // 0x45E0 : MCOD_table_row15_col7_dw0 / MCOD_table_row15_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow15Col7Dw5;                           // 0x45F4 : MCOD_table_row15_col7_dw5 / MCOD_table_row15_col7_dw5
    uint8_t rsvd45f8[8];                                                    // 0x45F8 : rsvd_45f8 / rsvd_45f8
    uint32_t mcodTableRow16Col0Dw[5];                                       // 0x4600 : MCOD_table_row16_col0_dw0 / MCOD_table_row16_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col0Dw5;                           // 0x4614 : MCOD_table_row16_col0_dw5 / MCOD_table_row16_col0_dw5
    uint8_t rsvd4618[8];                                                    // 0x4618 : rsvd_4618 / rsvd_4618
    uint32_t mcodTableRow16Col1Dw[5];                                       // 0x4620 : MCOD_table_row16_col1_dw0 / MCOD_table_row16_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col1Dw5;                           // 0x4634 : MCOD_table_row16_col1_dw5 / MCOD_table_row16_col1_dw5
    uint8_t rsvd4638[8];                                                    // 0x4638 : rsvd_4638 / rsvd_4638
    uint32_t mcodTableRow16Col2Dw[5];                                       // 0x4640 : MCOD_table_row16_col2_dw0 / MCOD_table_row16_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col2Dw5;                           // 0x4654 : MCOD_table_row16_col2_dw5 / MCOD_table_row16_col2_dw5
    uint8_t rsvd4658[8];                                                    // 0x4658 : rsvd_4658 / rsvd_4658
    uint32_t mcodTableRow16Col3Dw[5];                                       // 0x4660 : MCOD_table_row16_col3_dw0 / MCOD_table_row16_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col3Dw5;                           // 0x4674 : MCOD_table_row16_col3_dw5 / MCOD_table_row16_col3_dw5
    uint8_t rsvd4678[8];                                                    // 0x4678 : rsvd_4678 / rsvd_4678
    uint32_t mcodTableRow16Col4Dw[5];                                       // 0x4680 : MCOD_table_row16_col4_dw0 / MCOD_table_row16_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col4Dw5;                           // 0x4694 : MCOD_table_row16_col4_dw5 / MCOD_table_row16_col4_dw5
    uint8_t rsvd4698[8];                                                    // 0x4698 : rsvd_4698 / rsvd_4698
    uint32_t mcodTableRow16Col5Dw[5];                                       // 0x46A0 : MCOD_table_row16_col5_dw0 / MCOD_table_row16_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col5Dw5;                           // 0x46B4 : MCOD_table_row16_col5_dw5 / MCOD_table_row16_col5_dw5
    uint8_t rsvd46b8[8];                                                    // 0x46B8 : rsvd_46b8 / rsvd_46b8
    uint32_t mcodTableRow16Col6Dw[5];                                       // 0x46C0 : MCOD_table_row16_col6_dw0 / MCOD_table_row16_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col6Dw5;                           // 0x46D4 : MCOD_table_row16_col6_dw5 / MCOD_table_row16_col6_dw5
    uint8_t rsvd46d8[8];                                                    // 0x46D8 : rsvd_46d8 / rsvd_46d8
    uint32_t mcodTableRow16Col7Dw[5];                                       // 0x46E0 : MCOD_table_row16_col7_dw0 / MCOD_table_row16_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow16Col7Dw5;                           // 0x46F4 : MCOD_table_row16_col7_dw5 / MCOD_table_row16_col7_dw5
    uint8_t rsvd46f8[8];                                                    // 0x46F8 : rsvd_46f8 / rsvd_46f8
    uint32_t mcodTableRow17Col0Dw[5];                                       // 0x4700 : MCOD_table_row17_col0_dw0 / MCOD_table_row17_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col0Dw5;                           // 0x4714 : MCOD_table_row17_col0_dw5 / MCOD_table_row17_col0_dw5
    uint8_t rsvd4718[8];                                                    // 0x4718 : rsvd_4718 / rsvd_4718
    uint32_t mcodTableRow17Col1Dw[5];                                       // 0x4720 : MCOD_table_row17_col1_dw0 / MCOD_table_row17_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col1Dw5;                           // 0x4734 : MCOD_table_row17_col1_dw5 / MCOD_table_row17_col1_dw5
    uint8_t rsvd4738[8];                                                    // 0x4738 : rsvd_4738 / rsvd_4738
    uint32_t mcodTableRow17Col2Dw[5];                                       // 0x4740 : MCOD_table_row17_col2_dw0 / MCOD_table_row17_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col2Dw5;                           // 0x4754 : MCOD_table_row17_col2_dw5 / MCOD_table_row17_col2_dw5
    uint8_t rsvd4758[8];                                                    // 0x4758 : rsvd_4758 / rsvd_4758
    uint32_t mcodTableRow17Col3Dw[5];                                       // 0x4760 : MCOD_table_row17_col3_dw0 / MCOD_table_row17_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col3Dw5;                           // 0x4774 : MCOD_table_row17_col3_dw5 / MCOD_table_row17_col3_dw5
    uint8_t rsvd4778[8];                                                    // 0x4778 : rsvd_4778 / rsvd_4778
    uint32_t mcodTableRow17Col4Dw[5];                                       // 0x4780 : MCOD_table_row17_col4_dw0 / MCOD_table_row17_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col4Dw5;                           // 0x4794 : MCOD_table_row17_col4_dw5 / MCOD_table_row17_col4_dw5
    uint8_t rsvd4798[8];                                                    // 0x4798 : rsvd_4798 / rsvd_4798
    uint32_t mcodTableRow17Col5Dw[5];                                       // 0x47A0 : MCOD_table_row17_col5_dw0 / MCOD_table_row17_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col5Dw5;                           // 0x47B4 : MCOD_table_row17_col5_dw5 / MCOD_table_row17_col5_dw5
    uint8_t rsvd47b8[8];                                                    // 0x47B8 : rsvd_47b8 / rsvd_47b8
    uint32_t mcodTableRow17Col6Dw[5];                                       // 0x47C0 : MCOD_table_row17_col6_dw0 / MCOD_table_row17_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col6Dw5;                           // 0x47D4 : MCOD_table_row17_col6_dw5 / MCOD_table_row17_col6_dw5
    uint8_t rsvd47d8[8];                                                    // 0x47D8 : rsvd_47d8 / rsvd_47d8
    uint32_t mcodTableRow17Col7Dw[5];                                       // 0x47E0 : MCOD_table_row17_col7_dw0 / MCOD_table_row17_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow17Col7Dw5;                           // 0x47F4 : MCOD_table_row17_col7_dw5 / MCOD_table_row17_col7_dw5
    uint8_t rsvd47f8[8];                                                    // 0x47F8 : rsvd_47f8 / rsvd_47f8
    uint32_t mcodTableRow18Col0Dw[5];                                       // 0x4800 : MCOD_table_row18_col0_dw0 / MCOD_table_row18_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col0Dw5;                           // 0x4814 : MCOD_table_row18_col0_dw5 / MCOD_table_row18_col0_dw5
    uint8_t rsvd4818[8];                                                    // 0x4818 : rsvd_4818 / rsvd_4818
    uint32_t mcodTableRow18Col1Dw[5];                                       // 0x4820 : MCOD_table_row18_col1_dw0 / MCOD_table_row18_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col1Dw5;                           // 0x4834 : MCOD_table_row18_col1_dw5 / MCOD_table_row18_col1_dw5
    uint8_t rsvd4838[8];                                                    // 0x4838 : rsvd_4838 / rsvd_4838
    uint32_t mcodTableRow18Col2Dw[5];                                       // 0x4840 : MCOD_table_row18_col2_dw0 / MCOD_table_row18_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col2Dw5;                           // 0x4854 : MCOD_table_row18_col2_dw5 / MCOD_table_row18_col2_dw5
    uint8_t rsvd4858[8];                                                    // 0x4858 : rsvd_4858 / rsvd_4858
    uint32_t mcodTableRow18Col3Dw[5];                                       // 0x4860 : MCOD_table_row18_col3_dw0 / MCOD_table_row18_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col3Dw5;                           // 0x4874 : MCOD_table_row18_col3_dw5 / MCOD_table_row18_col3_dw5
    uint8_t rsvd4878[8];                                                    // 0x4878 : rsvd_4878 / rsvd_4878
    uint32_t mcodTableRow18Col4Dw[5];                                       // 0x4880 : MCOD_table_row18_col4_dw0 / MCOD_table_row18_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col4Dw5;                           // 0x4894 : MCOD_table_row18_col4_dw5 / MCOD_table_row18_col4_dw5
    uint8_t rsvd4898[8];                                                    // 0x4898 : rsvd_4898 / rsvd_4898
    uint32_t mcodTableRow18Col5Dw[5];                                       // 0x48A0 : MCOD_table_row18_col5_dw0 / MCOD_table_row18_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col5Dw5;                           // 0x48B4 : MCOD_table_row18_col5_dw5 / MCOD_table_row18_col5_dw5
    uint8_t rsvd48b8[8];                                                    // 0x48B8 : rsvd_48b8 / rsvd_48b8
    uint32_t mcodTableRow18Col6Dw[5];                                       // 0x48C0 : MCOD_table_row18_col6_dw0 / MCOD_table_row18_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col6Dw5;                           // 0x48D4 : MCOD_table_row18_col6_dw5 / MCOD_table_row18_col6_dw5
    uint8_t rsvd48d8[8];                                                    // 0x48D8 : rsvd_48d8 / rsvd_48d8
    uint32_t mcodTableRow18Col7Dw[5];                                       // 0x48E0 : MCOD_table_row18_col7_dw0 / MCOD_table_row18_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow18Col7Dw5;                           // 0x48F4 : MCOD_table_row18_col7_dw5 / MCOD_table_row18_col7_dw5
    uint8_t rsvd48f8[8];                                                    // 0x48F8 : rsvd_48f8 / rsvd_48f8
    uint32_t mcodTableRow19Col0Dw[5];                                       // 0x4900 : MCOD_table_row19_col0_dw0 / MCOD_table_row19_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col0Dw5;                           // 0x4914 : MCOD_table_row19_col0_dw5 / MCOD_table_row19_col0_dw5
    uint8_t rsvd4918[8];                                                    // 0x4918 : rsvd_4918 / rsvd_4918
    uint32_t mcodTableRow19Col1Dw[5];                                       // 0x4920 : MCOD_table_row19_col1_dw0 / MCOD_table_row19_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col1Dw5;                           // 0x4934 : MCOD_table_row19_col1_dw5 / MCOD_table_row19_col1_dw5
    uint8_t rsvd4938[8];                                                    // 0x4938 : rsvd_4938 / rsvd_4938
    uint32_t mcodTableRow19Col2Dw[5];                                       // 0x4940 : MCOD_table_row19_col2_dw0 / MCOD_table_row19_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col2Dw5;                           // 0x4954 : MCOD_table_row19_col2_dw5 / MCOD_table_row19_col2_dw5
    uint8_t rsvd4958[8];                                                    // 0x4958 : rsvd_4958 / rsvd_4958
    uint32_t mcodTableRow19Col3Dw[5];                                       // 0x4960 : MCOD_table_row19_col3_dw0 / MCOD_table_row19_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col3Dw5;                           // 0x4974 : MCOD_table_row19_col3_dw5 / MCOD_table_row19_col3_dw5
    uint8_t rsvd4978[8];                                                    // 0x4978 : rsvd_4978 / rsvd_4978
    uint32_t mcodTableRow19Col4Dw[5];                                       // 0x4980 : MCOD_table_row19_col4_dw0 / MCOD_table_row19_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col4Dw5;                           // 0x4994 : MCOD_table_row19_col4_dw5 / MCOD_table_row19_col4_dw5
    uint8_t rsvd4998[8];                                                    // 0x4998 : rsvd_4998 / rsvd_4998
    uint32_t mcodTableRow19Col5Dw[5];                                       // 0x49A0 : MCOD_table_row19_col5_dw0 / MCOD_table_row19_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col5Dw5;                           // 0x49B4 : MCOD_table_row19_col5_dw5 / MCOD_table_row19_col5_dw5
    uint8_t rsvd49b8[8];                                                    // 0x49B8 : rsvd_49b8 / rsvd_49b8
    uint32_t mcodTableRow19Col6Dw[5];                                       // 0x49C0 : MCOD_table_row19_col6_dw0 / MCOD_table_row19_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col6Dw5;                           // 0x49D4 : MCOD_table_row19_col6_dw5 / MCOD_table_row19_col6_dw5
    uint8_t rsvd49d8[8];                                                    // 0x49D8 : rsvd_49d8 / rsvd_49d8
    uint32_t mcodTableRow19Col7Dw[5];                                       // 0x49E0 : MCOD_table_row19_col7_dw0 / MCOD_table_row19_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow19Col7Dw5;                           // 0x49F4 : MCOD_table_row19_col7_dw5 / MCOD_table_row19_col7_dw5
    uint8_t rsvd49f8[8];                                                    // 0x49F8 : rsvd_49f8 / rsvd_49f8
    uint32_t mcodTableRow1aCol0Dw[5];                                       // 0x4A00 : MCOD_table_row1a_col0_dw0 / MCOD_table_row1a_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol0Dw5;                          // 0x4A14 : MCOD_table_row1a_col0_dw5 / MCOD_table_row1a_col0_dw5
    uint8_t rsvd4a18[8];                                                    // 0x4A18 : rsvd_4a18 / rsvd_4a18
    uint32_t mcodTableRow1aCol1Dw[5];                                       // 0x4A20 : MCOD_table_row1a_col1_dw0 / MCOD_table_row1a_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol1Dw5;                          // 0x4A34 : MCOD_table_row1a_col1_dw5 / MCOD_table_row1a_col1_dw5
    uint8_t rsvd4a38[8];                                                    // 0x4A38 : rsvd_4a38 / rsvd_4a38
    uint32_t mcodTableRow1aCol2Dw[5];                                       // 0x4A40 : MCOD_table_row1a_col2_dw0 / MCOD_table_row1a_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol2Dw5;                          // 0x4A54 : MCOD_table_row1a_col2_dw5 / MCOD_table_row1a_col2_dw5
    uint8_t rsvd4a58[8];                                                    // 0x4A58 : rsvd_4a58 / rsvd_4a58
    uint32_t mcodTableRow1aCol3Dw[5];                                       // 0x4A60 : MCOD_table_row1a_col3_dw0 / MCOD_table_row1a_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol3Dw5;                          // 0x4A74 : MCOD_table_row1a_col3_dw5 / MCOD_table_row1a_col3_dw5
    uint8_t rsvd4a78[8];                                                    // 0x4A78 : rsvd_4a78 / rsvd_4a78
    uint32_t mcodTableRow1aCol4Dw[5];                                       // 0x4A80 : MCOD_table_row1a_col4_dw0 / MCOD_table_row1a_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol4Dw5;                          // 0x4A94 : MCOD_table_row1a_col4_dw5 / MCOD_table_row1a_col4_dw5
    uint8_t rsvd4a98[8];                                                    // 0x4A98 : rsvd_4a98 / rsvd_4a98
    uint32_t mcodTableRow1aCol5Dw[5];                                       // 0x4AA0 : MCOD_table_row1a_col5_dw0 / MCOD_table_row1a_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol5Dw5;                          // 0x4AB4 : MCOD_table_row1a_col5_dw5 / MCOD_table_row1a_col5_dw5
    uint8_t rsvd4ab8[8];                                                    // 0x4AB8 : rsvd_4ab8 / rsvd_4ab8
    uint32_t mcodTableRow1aCol6Dw[5];                                       // 0x4AC0 : MCOD_table_row1a_col6_dw0 / MCOD_table_row1a_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol6Dw5;                          // 0x4AD4 : MCOD_table_row1a_col6_dw5 / MCOD_table_row1a_col6_dw5
    uint8_t rsvd4ad8[8];                                                    // 0x4AD8 : rsvd_4ad8 / rsvd_4ad8
    uint32_t mcodTableRow1aCol7Dw[5];                                       // 0x4AE0 : MCOD_table_row1a_col7_dw0 / MCOD_table_row1a_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow1aCol7Dw5;                          // 0x4AF4 : MCOD_table_row1a_col7_dw5 / MCOD_table_row1a_col7_dw5
    uint8_t rsvd4af8[8];                                                    // 0x4AF8 : rsvd_4af8 / rsvd_4af8
    uint32_t mcodTableRow1bCol0Dw[5];                                       // 0x4B00 : MCOD_table_row1b_col0_dw0 / MCOD_table_row1b_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol0Dw5;                          // 0x4B14 : MCOD_table_row1b_col0_dw5 / MCOD_table_row1b_col0_dw5
    uint8_t rsvd4b18[8];                                                    // 0x4B18 : rsvd_4b18 / rsvd_4b18
    uint32_t mcodTableRow1bCol1Dw[5];                                       // 0x4B20 : MCOD_table_row1b_col1_dw0 / MCOD_table_row1b_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol1Dw5;                          // 0x4B34 : MCOD_table_row1b_col1_dw5 / MCOD_table_row1b_col1_dw5
    uint8_t rsvd4b38[8];                                                    // 0x4B38 : rsvd_4b38 / rsvd_4b38
    uint32_t mcodTableRow1bCol2Dw[5];                                       // 0x4B40 : MCOD_table_row1b_col2_dw0 / MCOD_table_row1b_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol2Dw5;                          // 0x4B54 : MCOD_table_row1b_col2_dw5 / MCOD_table_row1b_col2_dw5
    uint8_t rsvd4b58[8];                                                    // 0x4B58 : rsvd_4b58 / rsvd_4b58
    uint32_t mcodTableRow1bCol3Dw[5];                                       // 0x4B60 : MCOD_table_row1b_col3_dw0 / MCOD_table_row1b_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol3Dw5;                          // 0x4B74 : MCOD_table_row1b_col3_dw5 / MCOD_table_row1b_col3_dw5
    uint8_t rsvd4b78[8];                                                    // 0x4B78 : rsvd_4b78 / rsvd_4b78
    uint32_t mcodTableRow1bCol4Dw[5];                                       // 0x4B80 : MCOD_table_row1b_col4_dw0 / MCOD_table_row1b_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol4Dw5;                          // 0x4B94 : MCOD_table_row1b_col4_dw5 / MCOD_table_row1b_col4_dw5
    uint8_t rsvd4b98[8];                                                    // 0x4B98 : rsvd_4b98 / rsvd_4b98
    uint32_t mcodTableRow1bCol5Dw[5];                                       // 0x4BA0 : MCOD_table_row1b_col5_dw0 / MCOD_table_row1b_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol5Dw5;                          // 0x4BB4 : MCOD_table_row1b_col5_dw5 / MCOD_table_row1b_col5_dw5
    uint8_t rsvd4bb8[8];                                                    // 0x4BB8 : rsvd_4bb8 / rsvd_4bb8
    uint32_t mcodTableRow1bCol6Dw[5];                                       // 0x4BC0 : MCOD_table_row1b_col6_dw0 / MCOD_table_row1b_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol6Dw5;                          // 0x4BD4 : MCOD_table_row1b_col6_dw5 / MCOD_table_row1b_col6_dw5
    uint8_t rsvd4bd8[8];                                                    // 0x4BD8 : rsvd_4bd8 / rsvd_4bd8
    uint32_t mcodTableRow1bCol7Dw[5];                                       // 0x4BE0 : MCOD_table_row1b_col7_dw0 / MCOD_table_row1b_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow1bCol7Dw5;                          // 0x4BF4 : MCOD_table_row1b_col7_dw5 / MCOD_table_row1b_col7_dw5
    uint8_t rsvd4bf8[8];                                                    // 0x4BF8 : rsvd_4bf8 / rsvd_4bf8
    uint32_t mcodTableRow1cCol0Dw[5];                                       // 0x4C00 : MCOD_table_row1c_col0_dw0 / MCOD_table_row1c_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol0Dw5;                          // 0x4C14 : MCOD_table_row1c_col0_dw5 / MCOD_table_row1c_col0_dw5
    uint8_t rsvd4c18[8];                                                    // 0x4C18 : rsvd_4c18 / rsvd_4c18
    uint32_t mcodTableRow1cCol1Dw[5];                                       // 0x4C20 : MCOD_table_row1c_col1_dw0 / MCOD_table_row1c_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol1Dw5;                          // 0x4C34 : MCOD_table_row1c_col1_dw5 / MCOD_table_row1c_col1_dw5
    uint8_t rsvd4c38[8];                                                    // 0x4C38 : rsvd_4c38 / rsvd_4c38
    uint32_t mcodTableRow1cCol2Dw[5];                                       // 0x4C40 : MCOD_table_row1c_col2_dw0 / MCOD_table_row1c_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol2Dw5;                          // 0x4C54 : MCOD_table_row1c_col2_dw5 / MCOD_table_row1c_col2_dw5
    uint8_t rsvd4c58[8];                                                    // 0x4C58 : rsvd_4c58 / rsvd_4c58
    uint32_t mcodTableRow1cCol3Dw[5];                                       // 0x4C60 : MCOD_table_row1c_col3_dw0 / MCOD_table_row1c_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol3Dw5;                          // 0x4C74 : MCOD_table_row1c_col3_dw5 / MCOD_table_row1c_col3_dw5
    uint8_t rsvd4c78[8];                                                    // 0x4C78 : rsvd_4c78 / rsvd_4c78
    uint32_t mcodTableRow1cCol4Dw[5];                                       // 0x4C80 : MCOD_table_row1c_col4_dw0 / MCOD_table_row1c_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol4Dw5;                          // 0x4C94 : MCOD_table_row1c_col4_dw5 / MCOD_table_row1c_col4_dw5
    uint8_t rsvd4c98[8];                                                    // 0x4C98 : rsvd_4c98 / rsvd_4c98
    uint32_t mcodTableRow1cCol5Dw[5];                                       // 0x4CA0 : MCOD_table_row1c_col5_dw0 / MCOD_table_row1c_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol5Dw5;                          // 0x4CB4 : MCOD_table_row1c_col5_dw5 / MCOD_table_row1c_col5_dw5
    uint8_t rsvd4cb8[8];                                                    // 0x4CB8 : rsvd_4cb8 / rsvd_4cb8
    uint32_t mcodTableRow1cCol6Dw[5];                                       // 0x4CC0 : MCOD_table_row1c_col6_dw0 / MCOD_table_row1c_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol6Dw5;                          // 0x4CD4 : MCOD_table_row1c_col6_dw5 / MCOD_table_row1c_col6_dw5
    uint8_t rsvd4cd8[8];                                                    // 0x4CD8 : rsvd_4cd8 / rsvd_4cd8
    uint32_t mcodTableRow1cCol7Dw[5];                                       // 0x4CE0 : MCOD_table_row1c_col7_dw0 / MCOD_table_row1c_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow1cCol7Dw5;                          // 0x4CF4 : MCOD_table_row1c_col7_dw5 / MCOD_table_row1c_col7_dw5
    uint8_t rsvd4cf8[8];                                                    // 0x4CF8 : rsvd_4cf8 / rsvd_4cf8
    uint32_t mcodTableRow1dCol0Dw[5];                                       // 0x4D00 : MCOD_table_row1d_col0_dw0 / MCOD_table_row1d_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol0Dw5;                          // 0x4D14 : MCOD_table_row1d_col0_dw5 / MCOD_table_row1d_col0_dw5
    uint8_t rsvd4d18[8];                                                    // 0x4D18 : rsvd_4d18 / rsvd_4d18
    uint32_t mcodTableRow1dCol1Dw[5];                                       // 0x4D20 : MCOD_table_row1d_col1_dw0 / MCOD_table_row1d_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol1Dw5;                          // 0x4D34 : MCOD_table_row1d_col1_dw5 / MCOD_table_row1d_col1_dw5
    uint8_t rsvd4d38[8];                                                    // 0x4D38 : rsvd_4d38 / rsvd_4d38
    uint32_t mcodTableRow1dCol2Dw[5];                                       // 0x4D40 : MCOD_table_row1d_col2_dw0 / MCOD_table_row1d_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol2Dw5;                          // 0x4D54 : MCOD_table_row1d_col2_dw5 / MCOD_table_row1d_col2_dw5
    uint8_t rsvd4d58[8];                                                    // 0x4D58 : rsvd_4d58 / rsvd_4d58
    uint32_t mcodTableRow1dCol3Dw[5];                                       // 0x4D60 : MCOD_table_row1d_col3_dw0 / MCOD_table_row1d_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol3Dw5;                          // 0x4D74 : MCOD_table_row1d_col3_dw5 / MCOD_table_row1d_col3_dw5
    uint8_t rsvd4d78[8];                                                    // 0x4D78 : rsvd_4d78 / rsvd_4d78
    uint32_t mcodTableRow1dCol4Dw[5];                                       // 0x4D80 : MCOD_table_row1d_col4_dw0 / MCOD_table_row1d_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol4Dw5;                          // 0x4D94 : MCOD_table_row1d_col4_dw5 / MCOD_table_row1d_col4_dw5
    uint8_t rsvd4d98[8];                                                    // 0x4D98 : rsvd_4d98 / rsvd_4d98
    uint32_t mcodTableRow1dCol5Dw[5];                                       // 0x4DA0 : MCOD_table_row1d_col5_dw0 / MCOD_table_row1d_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol5Dw5;                          // 0x4DB4 : MCOD_table_row1d_col5_dw5 / MCOD_table_row1d_col5_dw5
    uint8_t rsvd4db8[8];                                                    // 0x4DB8 : rsvd_4db8 / rsvd_4db8
    uint32_t mcodTableRow1dCol6Dw[5];                                       // 0x4DC0 : MCOD_table_row1d_col6_dw0 / MCOD_table_row1d_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol6Dw5;                          // 0x4DD4 : MCOD_table_row1d_col6_dw5 / MCOD_table_row1d_col6_dw5
    uint8_t rsvd4dd8[8];                                                    // 0x4DD8 : rsvd_4dd8 / rsvd_4dd8
    uint32_t mcodTableRow1dCol7Dw[5];                                       // 0x4DE0 : MCOD_table_row1d_col7_dw0 / MCOD_table_row1d_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow1dCol7Dw5;                          // 0x4DF4 : MCOD_table_row1d_col7_dw5 / MCOD_table_row1d_col7_dw5
    uint8_t rsvd4df8[8];                                                    // 0x4DF8 : rsvd_4df8 / rsvd_4df8
    uint32_t mcodTableRow1eCol0Dw[5];                                       // 0x4E00 : MCOD_table_row1e_col0_dw0 / MCOD_table_row1e_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol0Dw5;                          // 0x4E14 : MCOD_table_row1e_col0_dw5 / MCOD_table_row1e_col0_dw5
    uint8_t rsvd4e18[8];                                                    // 0x4E18 : rsvd_4e18 / rsvd_4e18
    uint32_t mcodTableRow1eCol1Dw[5];                                       // 0x4E20 : MCOD_table_row1e_col1_dw0 / MCOD_table_row1e_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol1Dw5;                          // 0x4E34 : MCOD_table_row1e_col1_dw5 / MCOD_table_row1e_col1_dw5
    uint8_t rsvd4e38[8];                                                    // 0x4E38 : rsvd_4e38 / rsvd_4e38
    uint32_t mcodTableRow1eCol2Dw[5];                                       // 0x4E40 : MCOD_table_row1e_col2_dw0 / MCOD_table_row1e_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol2Dw5;                          // 0x4E54 : MCOD_table_row1e_col2_dw5 / MCOD_table_row1e_col2_dw5
    uint8_t rsvd4e58[8];                                                    // 0x4E58 : rsvd_4e58 / rsvd_4e58
    uint32_t mcodTableRow1eCol3Dw[5];                                       // 0x4E60 : MCOD_table_row1e_col3_dw0 / MCOD_table_row1e_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol3Dw5;                          // 0x4E74 : MCOD_table_row1e_col3_dw5 / MCOD_table_row1e_col3_dw5
    uint8_t rsvd4e78[8];                                                    // 0x4E78 : rsvd_4e78 / rsvd_4e78
    uint32_t mcodTableRow1eCol4Dw[5];                                       // 0x4E80 : MCOD_table_row1e_col4_dw0 / MCOD_table_row1e_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol4Dw5;                          // 0x4E94 : MCOD_table_row1e_col4_dw5 / MCOD_table_row1e_col4_dw5
    uint8_t rsvd4e98[8];                                                    // 0x4E98 : rsvd_4e98 / rsvd_4e98
    uint32_t mcodTableRow1eCol5Dw[5];                                       // 0x4EA0 : MCOD_table_row1e_col5_dw0 / MCOD_table_row1e_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol5Dw5;                          // 0x4EB4 : MCOD_table_row1e_col5_dw5 / MCOD_table_row1e_col5_dw5
    uint8_t rsvd4eb8[8];                                                    // 0x4EB8 : rsvd_4eb8 / rsvd_4eb8
    uint32_t mcodTableRow1eCol6Dw[5];                                       // 0x4EC0 : MCOD_table_row1e_col6_dw0 / MCOD_table_row1e_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol6Dw5;                          // 0x4ED4 : MCOD_table_row1e_col6_dw5 / MCOD_table_row1e_col6_dw5
    uint8_t rsvd4ed8[8];                                                    // 0x4ED8 : rsvd_4ed8 / rsvd_4ed8
    uint32_t mcodTableRow1eCol7Dw[5];                                       // 0x4EE0 : MCOD_table_row1e_col7_dw0 / MCOD_table_row1e_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow1eCol7Dw5;                          // 0x4EF4 : MCOD_table_row1e_col7_dw5 / MCOD_table_row1e_col7_dw5
    uint8_t rsvd4ef8[8];                                                    // 0x4EF8 : rsvd_4ef8 / rsvd_4ef8
    uint32_t mcodTableRow1fCol0Dw[5];                                       // 0x4F00 : MCOD_table_row1f_col0_dw0 / MCOD_table_row1f_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol0Dw5;                          // 0x4F14 : MCOD_table_row1f_col0_dw5 / MCOD_table_row1f_col0_dw5
    uint8_t rsvd4f18[8];                                                    // 0x4F18 : rsvd_4f18 / rsvd_4f18
    uint32_t mcodTableRow1fCol1Dw[5];                                       // 0x4F20 : MCOD_table_row1f_col1_dw0 / MCOD_table_row1f_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol1Dw5;                          // 0x4F34 : MCOD_table_row1f_col1_dw5 / MCOD_table_row1f_col1_dw5
    uint8_t rsvd4f38[8];                                                    // 0x4F38 : rsvd_4f38 / rsvd_4f38
    uint32_t mcodTableRow1fCol2Dw[5];                                       // 0x4F40 : MCOD_table_row1f_col2_dw0 / MCOD_table_row1f_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol2Dw5;                          // 0x4F54 : MCOD_table_row1f_col2_dw5 / MCOD_table_row1f_col2_dw5
    uint8_t rsvd4f58[8];                                                    // 0x4F58 : rsvd_4f58 / rsvd_4f58
    uint32_t mcodTableRow1fCol3Dw[5];                                       // 0x4F60 : MCOD_table_row1f_col3_dw0 / MCOD_table_row1f_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol3Dw5;                          // 0x4F74 : MCOD_table_row1f_col3_dw5 / MCOD_table_row1f_col3_dw5
    uint8_t rsvd4f78[8];                                                    // 0x4F78 : rsvd_4f78 / rsvd_4f78
    uint32_t mcodTableRow1fCol4Dw[5];                                       // 0x4F80 : MCOD_table_row1f_col4_dw0 / MCOD_table_row1f_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol4Dw5;                          // 0x4F94 : MCOD_table_row1f_col4_dw5 / MCOD_table_row1f_col4_dw5
    uint8_t rsvd4f98[8];                                                    // 0x4F98 : rsvd_4f98 / rsvd_4f98
    uint32_t mcodTableRow1fCol5Dw[5];                                       // 0x4FA0 : MCOD_table_row1f_col5_dw0 / MCOD_table_row1f_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol5Dw5;                          // 0x4FB4 : MCOD_table_row1f_col5_dw5 / MCOD_table_row1f_col5_dw5
    uint8_t rsvd4fb8[8];                                                    // 0x4FB8 : rsvd_4fb8 / rsvd_4fb8
    uint32_t mcodTableRow1fCol6Dw[5];                                       // 0x4FC0 : MCOD_table_row1f_col6_dw0 / MCOD_table_row1f_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol6Dw5;                          // 0x4FD4 : MCOD_table_row1f_col6_dw5 / MCOD_table_row1f_col6_dw5
    uint8_t rsvd4fd8[8];                                                    // 0x4FD8 : rsvd_4fd8 / rsvd_4fd8
    uint32_t mcodTableRow1fCol7Dw[5];                                       // 0x4FE0 : MCOD_table_row1f_col7_dw0 / MCOD_table_row1f_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow1fCol7Dw5;                          // 0x4FF4 : MCOD_table_row1f_col7_dw5 / MCOD_table_row1f_col7_dw5
    uint8_t rsvd4ff8[8];                                                    // 0x4FF8 : rsvd_4ff8 / rsvd_4ff8
    uint32_t mcodTableRow20Col0Dw[5];                                       // 0x5000 : MCOD_table_row20_col0_dw0 / MCOD_table_row20_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col0Dw5;                           // 0x5014 : MCOD_table_row20_col0_dw5 / MCOD_table_row20_col0_dw5
    uint8_t rsvd5018[8];                                                    // 0x5018 : rsvd_5018 / rsvd_5018
    uint32_t mcodTableRow20Col1Dw[5];                                       // 0x5020 : MCOD_table_row20_col1_dw0 / MCOD_table_row20_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col1Dw5;                           // 0x5034 : MCOD_table_row20_col1_dw5 / MCOD_table_row20_col1_dw5
    uint8_t rsvd5038[8];                                                    // 0x5038 : rsvd_5038 / rsvd_5038
    uint32_t mcodTableRow20Col2Dw[5];                                       // 0x5040 : MCOD_table_row20_col2_dw0 / MCOD_table_row20_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col2Dw5;                           // 0x5054 : MCOD_table_row20_col2_dw5 / MCOD_table_row20_col2_dw5
    uint8_t rsvd5058[8];                                                    // 0x5058 : rsvd_5058 / rsvd_5058
    uint32_t mcodTableRow20Col3Dw[5];                                       // 0x5060 : MCOD_table_row20_col3_dw0 / MCOD_table_row20_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col3Dw5;                           // 0x5074 : MCOD_table_row20_col3_dw5 / MCOD_table_row20_col3_dw5
    uint8_t rsvd5078[8];                                                    // 0x5078 : rsvd_5078 / rsvd_5078
    uint32_t mcodTableRow20Col4Dw[5];                                       // 0x5080 : MCOD_table_row20_col4_dw0 / MCOD_table_row20_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col4Dw5;                           // 0x5094 : MCOD_table_row20_col4_dw5 / MCOD_table_row20_col4_dw5
    uint8_t rsvd5098[8];                                                    // 0x5098 : rsvd_5098 / rsvd_5098
    uint32_t mcodTableRow20Col5Dw[5];                                       // 0x50A0 : MCOD_table_row20_col5_dw0 / MCOD_table_row20_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col5Dw5;                           // 0x50B4 : MCOD_table_row20_col5_dw5 / MCOD_table_row20_col5_dw5
    uint8_t rsvd50b8[8];                                                    // 0x50B8 : rsvd_50b8 / rsvd_50b8
    uint32_t mcodTableRow20Col6Dw[5];                                       // 0x50C0 : MCOD_table_row20_col6_dw0 / MCOD_table_row20_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col6Dw5;                           // 0x50D4 : MCOD_table_row20_col6_dw5 / MCOD_table_row20_col6_dw5
    uint8_t rsvd50d8[8];                                                    // 0x50D8 : rsvd_50d8 / rsvd_50d8
    uint32_t mcodTableRow20Col7Dw[5];                                       // 0x50E0 : MCOD_table_row20_col7_dw0 / MCOD_table_row20_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow20Col7Dw5;                           // 0x50F4 : MCOD_table_row20_col7_dw5 / MCOD_table_row20_col7_dw5
    uint8_t rsvd50f8[8];                                                    // 0x50F8 : rsvd_50f8 / rsvd_50f8
    uint32_t mcodTableRow21Col0Dw[5];                                       // 0x5100 : MCOD_table_row21_col0_dw0 / MCOD_table_row21_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col0Dw5;                           // 0x5114 : MCOD_table_row21_col0_dw5 / MCOD_table_row21_col0_dw5
    uint8_t rsvd5118[8];                                                    // 0x5118 : rsvd_5118 / rsvd_5118
    uint32_t mcodTableRow21Col1Dw[5];                                       // 0x5120 : MCOD_table_row21_col1_dw0 / MCOD_table_row21_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col1Dw5;                           // 0x5134 : MCOD_table_row21_col1_dw5 / MCOD_table_row21_col1_dw5
    uint8_t rsvd5138[8];                                                    // 0x5138 : rsvd_5138 / rsvd_5138
    uint32_t mcodTableRow21Col2Dw[5];                                       // 0x5140 : MCOD_table_row21_col2_dw0 / MCOD_table_row21_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col2Dw5;                           // 0x5154 : MCOD_table_row21_col2_dw5 / MCOD_table_row21_col2_dw5
    uint8_t rsvd5158[8];                                                    // 0x5158 : rsvd_5158 / rsvd_5158
    uint32_t mcodTableRow21Col3Dw[5];                                       // 0x5160 : MCOD_table_row21_col3_dw0 / MCOD_table_row21_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col3Dw5;                           // 0x5174 : MCOD_table_row21_col3_dw5 / MCOD_table_row21_col3_dw5
    uint8_t rsvd5178[8];                                                    // 0x5178 : rsvd_5178 / rsvd_5178
    uint32_t mcodTableRow21Col4Dw[5];                                       // 0x5180 : MCOD_table_row21_col4_dw0 / MCOD_table_row21_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col4Dw5;                           // 0x5194 : MCOD_table_row21_col4_dw5 / MCOD_table_row21_col4_dw5
    uint8_t rsvd5198[8];                                                    // 0x5198 : rsvd_5198 / rsvd_5198
    uint32_t mcodTableRow21Col5Dw[5];                                       // 0x51A0 : MCOD_table_row21_col5_dw0 / MCOD_table_row21_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col5Dw5;                           // 0x51B4 : MCOD_table_row21_col5_dw5 / MCOD_table_row21_col5_dw5
    uint8_t rsvd51b8[8];                                                    // 0x51B8 : rsvd_51b8 / rsvd_51b8
    uint32_t mcodTableRow21Col6Dw[5];                                       // 0x51C0 : MCOD_table_row21_col6_dw0 / MCOD_table_row21_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col6Dw5;                           // 0x51D4 : MCOD_table_row21_col6_dw5 / MCOD_table_row21_col6_dw5
    uint8_t rsvd51d8[8];                                                    // 0x51D8 : rsvd_51d8 / rsvd_51d8
    uint32_t mcodTableRow21Col7Dw[5];                                       // 0x51E0 : MCOD_table_row21_col7_dw0 / MCOD_table_row21_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow21Col7Dw5;                           // 0x51F4 : MCOD_table_row21_col7_dw5 / MCOD_table_row21_col7_dw5
    uint8_t rsvd51f8[8];                                                    // 0x51F8 : rsvd_51f8 / rsvd_51f8
    uint32_t mcodTableRow22Col0Dw[5];                                       // 0x5200 : MCOD_table_row22_col0_dw0 / MCOD_table_row22_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col0Dw5;                           // 0x5214 : MCOD_table_row22_col0_dw5 / MCOD_table_row22_col0_dw5
    uint8_t rsvd5218[8];                                                    // 0x5218 : rsvd_5218 / rsvd_5218
    uint32_t mcodTableRow22Col1Dw[5];                                       // 0x5220 : MCOD_table_row22_col1_dw0 / MCOD_table_row22_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col1Dw5;                           // 0x5234 : MCOD_table_row22_col1_dw5 / MCOD_table_row22_col1_dw5
    uint8_t rsvd5238[8];                                                    // 0x5238 : rsvd_5238 / rsvd_5238
    uint32_t mcodTableRow22Col2Dw[5];                                       // 0x5240 : MCOD_table_row22_col2_dw0 / MCOD_table_row22_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col2Dw5;                           // 0x5254 : MCOD_table_row22_col2_dw5 / MCOD_table_row22_col2_dw5
    uint8_t rsvd5258[8];                                                    // 0x5258 : rsvd_5258 / rsvd_5258
    uint32_t mcodTableRow22Col3Dw[5];                                       // 0x5260 : MCOD_table_row22_col3_dw0 / MCOD_table_row22_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col3Dw5;                           // 0x5274 : MCOD_table_row22_col3_dw5 / MCOD_table_row22_col3_dw5
    uint8_t rsvd5278[8];                                                    // 0x5278 : rsvd_5278 / rsvd_5278
    uint32_t mcodTableRow22Col4Dw[5];                                       // 0x5280 : MCOD_table_row22_col4_dw0 / MCOD_table_row22_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col4Dw5;                           // 0x5294 : MCOD_table_row22_col4_dw5 / MCOD_table_row22_col4_dw5
    uint8_t rsvd5298[8];                                                    // 0x5298 : rsvd_5298 / rsvd_5298
    uint32_t mcodTableRow22Col5Dw[5];                                       // 0x52A0 : MCOD_table_row22_col5_dw0 / MCOD_table_row22_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col5Dw5;                           // 0x52B4 : MCOD_table_row22_col5_dw5 / MCOD_table_row22_col5_dw5
    uint8_t rsvd52b8[8];                                                    // 0x52B8 : rsvd_52b8 / rsvd_52b8
    uint32_t mcodTableRow22Col6Dw[5];                                       // 0x52C0 : MCOD_table_row22_col6_dw0 / MCOD_table_row22_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col6Dw5;                           // 0x52D4 : MCOD_table_row22_col6_dw5 / MCOD_table_row22_col6_dw5
    uint8_t rsvd52d8[8];                                                    // 0x52D8 : rsvd_52d8 / rsvd_52d8
    uint32_t mcodTableRow22Col7Dw[5];                                       // 0x52E0 : MCOD_table_row22_col7_dw0 / MCOD_table_row22_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow22Col7Dw5;                           // 0x52F4 : MCOD_table_row22_col7_dw5 / MCOD_table_row22_col7_dw5
    uint8_t rsvd52f8[8];                                                    // 0x52F8 : rsvd_52f8 / rsvd_52f8
    uint32_t mcodTableRow23Col0Dw[5];                                       // 0x5300 : MCOD_table_row23_col0_dw0 / MCOD_table_row23_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col0Dw5;                           // 0x5314 : MCOD_table_row23_col0_dw5 / MCOD_table_row23_col0_dw5
    uint8_t rsvd5318[8];                                                    // 0x5318 : rsvd_5318 / rsvd_5318
    uint32_t mcodTableRow23Col1Dw[5];                                       // 0x5320 : MCOD_table_row23_col1_dw0 / MCOD_table_row23_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col1Dw5;                           // 0x5334 : MCOD_table_row23_col1_dw5 / MCOD_table_row23_col1_dw5
    uint8_t rsvd5338[8];                                                    // 0x5338 : rsvd_5338 / rsvd_5338
    uint32_t mcodTableRow23Col2Dw[5];                                       // 0x5340 : MCOD_table_row23_col2_dw0 / MCOD_table_row23_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col2Dw5;                           // 0x5354 : MCOD_table_row23_col2_dw5 / MCOD_table_row23_col2_dw5
    uint8_t rsvd5358[8];                                                    // 0x5358 : rsvd_5358 / rsvd_5358
    uint32_t mcodTableRow23Col3Dw[5];                                       // 0x5360 : MCOD_table_row23_col3_dw0 / MCOD_table_row23_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col3Dw5;                           // 0x5374 : MCOD_table_row23_col3_dw5 / MCOD_table_row23_col3_dw5
    uint8_t rsvd5378[8];                                                    // 0x5378 : rsvd_5378 / rsvd_5378
    uint32_t mcodTableRow23Col4Dw[5];                                       // 0x5380 : MCOD_table_row23_col4_dw0 / MCOD_table_row23_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col4Dw5;                           // 0x5394 : MCOD_table_row23_col4_dw5 / MCOD_table_row23_col4_dw5
    uint8_t rsvd5398[8];                                                    // 0x5398 : rsvd_5398 / rsvd_5398
    uint32_t mcodTableRow23Col5Dw[5];                                       // 0x53A0 : MCOD_table_row23_col5_dw0 / MCOD_table_row23_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col5Dw5;                           // 0x53B4 : MCOD_table_row23_col5_dw5 / MCOD_table_row23_col5_dw5
    uint8_t rsvd53b8[8];                                                    // 0x53B8 : rsvd_53b8 / rsvd_53b8
    uint32_t mcodTableRow23Col6Dw[5];                                       // 0x53C0 : MCOD_table_row23_col6_dw0 / MCOD_table_row23_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col6Dw5;                           // 0x53D4 : MCOD_table_row23_col6_dw5 / MCOD_table_row23_col6_dw5
    uint8_t rsvd53d8[8];                                                    // 0x53D8 : rsvd_53d8 / rsvd_53d8
    uint32_t mcodTableRow23Col7Dw[5];                                       // 0x53E0 : MCOD_table_row23_col7_dw0 / MCOD_table_row23_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow23Col7Dw5;                           // 0x53F4 : MCOD_table_row23_col7_dw5 / MCOD_table_row23_col7_dw5
    uint8_t rsvd53f8[8];                                                    // 0x53F8 : rsvd_53f8 / rsvd_53f8
    uint32_t mcodTableRow24Col0Dw[5];                                       // 0x5400 : MCOD_table_row24_col0_dw0 / MCOD_table_row24_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col0Dw5;                           // 0x5414 : MCOD_table_row24_col0_dw5 / MCOD_table_row24_col0_dw5
    uint8_t rsvd5418[8];                                                    // 0x5418 : rsvd_5418 / rsvd_5418
    uint32_t mcodTableRow24Col1Dw[5];                                       // 0x5420 : MCOD_table_row24_col1_dw0 / MCOD_table_row24_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col1Dw5;                           // 0x5434 : MCOD_table_row24_col1_dw5 / MCOD_table_row24_col1_dw5
    uint8_t rsvd5438[8];                                                    // 0x5438 : rsvd_5438 / rsvd_5438
    uint32_t mcodTableRow24Col2Dw[5];                                       // 0x5440 : MCOD_table_row24_col2_dw0 / MCOD_table_row24_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col2Dw5;                           // 0x5454 : MCOD_table_row24_col2_dw5 / MCOD_table_row24_col2_dw5
    uint8_t rsvd5458[8];                                                    // 0x5458 : rsvd_5458 / rsvd_5458
    uint32_t mcodTableRow24Col3Dw[5];                                       // 0x5460 : MCOD_table_row24_col3_dw0 / MCOD_table_row24_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col3Dw5;                           // 0x5474 : MCOD_table_row24_col3_dw5 / MCOD_table_row24_col3_dw5
    uint8_t rsvd5478[8];                                                    // 0x5478 : rsvd_5478 / rsvd_5478
    uint32_t mcodTableRow24Col4Dw[5];                                       // 0x5480 : MCOD_table_row24_col4_dw0 / MCOD_table_row24_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col4Dw5;                           // 0x5494 : MCOD_table_row24_col4_dw5 / MCOD_table_row24_col4_dw5
    uint8_t rsvd5498[8];                                                    // 0x5498 : rsvd_5498 / rsvd_5498
    uint32_t mcodTableRow24Col5Dw[5];                                       // 0x54A0 : MCOD_table_row24_col5_dw0 / MCOD_table_row24_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col5Dw5;                           // 0x54B4 : MCOD_table_row24_col5_dw5 / MCOD_table_row24_col5_dw5
    uint8_t rsvd54b8[8];                                                    // 0x54B8 : rsvd_54b8 / rsvd_54b8
    uint32_t mcodTableRow24Col6Dw[5];                                       // 0x54C0 : MCOD_table_row24_col6_dw0 / MCOD_table_row24_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col6Dw5;                           // 0x54D4 : MCOD_table_row24_col6_dw5 / MCOD_table_row24_col6_dw5
    uint8_t rsvd54d8[8];                                                    // 0x54D8 : rsvd_54d8 / rsvd_54d8
    uint32_t mcodTableRow24Col7Dw[5];                                       // 0x54E0 : MCOD_table_row24_col7_dw0 / MCOD_table_row24_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow24Col7Dw5;                           // 0x54F4 : MCOD_table_row24_col7_dw5 / MCOD_table_row24_col7_dw5
    uint8_t rsvd54f8[8];                                                    // 0x54F8 : rsvd_54f8 / rsvd_54f8
    uint32_t mcodTableRow25Col0Dw[5];                                       // 0x5500 : MCOD_table_row25_col0_dw0 / MCOD_table_row25_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col0Dw5;                           // 0x5514 : MCOD_table_row25_col0_dw5 / MCOD_table_row25_col0_dw5
    uint8_t rsvd5518[8];                                                    // 0x5518 : rsvd_5518 / rsvd_5518
    uint32_t mcodTableRow25Col1Dw[5];                                       // 0x5520 : MCOD_table_row25_col1_dw0 / MCOD_table_row25_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col1Dw5;                           // 0x5534 : MCOD_table_row25_col1_dw5 / MCOD_table_row25_col1_dw5
    uint8_t rsvd5538[8];                                                    // 0x5538 : rsvd_5538 / rsvd_5538
    uint32_t mcodTableRow25Col2Dw[5];                                       // 0x5540 : MCOD_table_row25_col2_dw0 / MCOD_table_row25_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col2Dw5;                           // 0x5554 : MCOD_table_row25_col2_dw5 / MCOD_table_row25_col2_dw5
    uint8_t rsvd5558[8];                                                    // 0x5558 : rsvd_5558 / rsvd_5558
    uint32_t mcodTableRow25Col3Dw[5];                                       // 0x5560 : MCOD_table_row25_col3_dw0 / MCOD_table_row25_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col3Dw5;                           // 0x5574 : MCOD_table_row25_col3_dw5 / MCOD_table_row25_col3_dw5
    uint8_t rsvd5578[8];                                                    // 0x5578 : rsvd_5578 / rsvd_5578
    uint32_t mcodTableRow25Col4Dw[5];                                       // 0x5580 : MCOD_table_row25_col4_dw0 / MCOD_table_row25_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col4Dw5;                           // 0x5594 : MCOD_table_row25_col4_dw5 / MCOD_table_row25_col4_dw5
    uint8_t rsvd5598[8];                                                    // 0x5598 : rsvd_5598 / rsvd_5598
    uint32_t mcodTableRow25Col5Dw[5];                                       // 0x55A0 : MCOD_table_row25_col5_dw0 / MCOD_table_row25_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col5Dw5;                           // 0x55B4 : MCOD_table_row25_col5_dw5 / MCOD_table_row25_col5_dw5
    uint8_t rsvd55b8[8];                                                    // 0x55B8 : rsvd_55b8 / rsvd_55b8
    uint32_t mcodTableRow25Col6Dw[5];                                       // 0x55C0 : MCOD_table_row25_col6_dw0 / MCOD_table_row25_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col6Dw5;                           // 0x55D4 : MCOD_table_row25_col6_dw5 / MCOD_table_row25_col6_dw5
    uint8_t rsvd55d8[8];                                                    // 0x55D8 : rsvd_55d8 / rsvd_55d8
    uint32_t mcodTableRow25Col7Dw[5];                                       // 0x55E0 : MCOD_table_row25_col7_dw0 / MCOD_table_row25_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow25Col7Dw5;                           // 0x55F4 : MCOD_table_row25_col7_dw5 / MCOD_table_row25_col7_dw5
    uint8_t rsvd55f8[8];                                                    // 0x55F8 : rsvd_55f8 / rsvd_55f8
    uint32_t mcodTableRow26Col0Dw[5];                                       // 0x5600 : MCOD_table_row26_col0_dw0 / MCOD_table_row26_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col0Dw5;                           // 0x5614 : MCOD_table_row26_col0_dw5 / MCOD_table_row26_col0_dw5
    uint8_t rsvd5618[8];                                                    // 0x5618 : rsvd_5618 / rsvd_5618
    uint32_t mcodTableRow26Col1Dw[5];                                       // 0x5620 : MCOD_table_row26_col1_dw0 / MCOD_table_row26_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col1Dw5;                           // 0x5634 : MCOD_table_row26_col1_dw5 / MCOD_table_row26_col1_dw5
    uint8_t rsvd5638[8];                                                    // 0x5638 : rsvd_5638 / rsvd_5638
    uint32_t mcodTableRow26Col2Dw[5];                                       // 0x5640 : MCOD_table_row26_col2_dw0 / MCOD_table_row26_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col2Dw5;                           // 0x5654 : MCOD_table_row26_col2_dw5 / MCOD_table_row26_col2_dw5
    uint8_t rsvd5658[8];                                                    // 0x5658 : rsvd_5658 / rsvd_5658
    uint32_t mcodTableRow26Col3Dw[5];                                       // 0x5660 : MCOD_table_row26_col3_dw0 / MCOD_table_row26_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col3Dw5;                           // 0x5674 : MCOD_table_row26_col3_dw5 / MCOD_table_row26_col3_dw5
    uint8_t rsvd5678[8];                                                    // 0x5678 : rsvd_5678 / rsvd_5678
    uint32_t mcodTableRow26Col4Dw[5];                                       // 0x5680 : MCOD_table_row26_col4_dw0 / MCOD_table_row26_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col4Dw5;                           // 0x5694 : MCOD_table_row26_col4_dw5 / MCOD_table_row26_col4_dw5
    uint8_t rsvd5698[8];                                                    // 0x5698 : rsvd_5698 / rsvd_5698
    uint32_t mcodTableRow26Col5Dw[5];                                       // 0x56A0 : MCOD_table_row26_col5_dw0 / MCOD_table_row26_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col5Dw5;                           // 0x56B4 : MCOD_table_row26_col5_dw5 / MCOD_table_row26_col5_dw5
    uint8_t rsvd56b8[8];                                                    // 0x56B8 : rsvd_56b8 / rsvd_56b8
    uint32_t mcodTableRow26Col6Dw[5];                                       // 0x56C0 : MCOD_table_row26_col6_dw0 / MCOD_table_row26_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col6Dw5;                           // 0x56D4 : MCOD_table_row26_col6_dw5 / MCOD_table_row26_col6_dw5
    uint8_t rsvd56d8[8];                                                    // 0x56D8 : rsvd_56d8 / rsvd_56d8
    uint32_t mcodTableRow26Col7Dw[5];                                       // 0x56E0 : MCOD_table_row26_col7_dw0 / MCOD_table_row26_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow26Col7Dw5;                           // 0x56F4 : MCOD_table_row26_col7_dw5 / MCOD_table_row26_col7_dw5
    uint8_t rsvd56f8[8];                                                    // 0x56F8 : rsvd_56f8 / rsvd_56f8
    uint32_t mcodTableRow27Col0Dw[5];                                       // 0x5700 : MCOD_table_row27_col0_dw0 / MCOD_table_row27_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col0Dw5;                           // 0x5714 : MCOD_table_row27_col0_dw5 / MCOD_table_row27_col0_dw5
    uint8_t rsvd5718[8];                                                    // 0x5718 : rsvd_5718 / rsvd_5718
    uint32_t mcodTableRow27Col1Dw[5];                                       // 0x5720 : MCOD_table_row27_col1_dw0 / MCOD_table_row27_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col1Dw5;                           // 0x5734 : MCOD_table_row27_col1_dw5 / MCOD_table_row27_col1_dw5
    uint8_t rsvd5738[8];                                                    // 0x5738 : rsvd_5738 / rsvd_5738
    uint32_t mcodTableRow27Col2Dw[5];                                       // 0x5740 : MCOD_table_row27_col2_dw0 / MCOD_table_row27_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col2Dw5;                           // 0x5754 : MCOD_table_row27_col2_dw5 / MCOD_table_row27_col2_dw5
    uint8_t rsvd5758[8];                                                    // 0x5758 : rsvd_5758 / rsvd_5758
    uint32_t mcodTableRow27Col3Dw[5];                                       // 0x5760 : MCOD_table_row27_col3_dw0 / MCOD_table_row27_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col3Dw5;                           // 0x5774 : MCOD_table_row27_col3_dw5 / MCOD_table_row27_col3_dw5
    uint8_t rsvd5778[8];                                                    // 0x5778 : rsvd_5778 / rsvd_5778
    uint32_t mcodTableRow27Col4Dw[5];                                       // 0x5780 : MCOD_table_row27_col4_dw0 / MCOD_table_row27_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col4Dw5;                           // 0x5794 : MCOD_table_row27_col4_dw5 / MCOD_table_row27_col4_dw5
    uint8_t rsvd5798[8];                                                    // 0x5798 : rsvd_5798 / rsvd_5798
    uint32_t mcodTableRow27Col5Dw[5];                                       // 0x57A0 : MCOD_table_row27_col5_dw0 / MCOD_table_row27_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col5Dw5;                           // 0x57B4 : MCOD_table_row27_col5_dw5 / MCOD_table_row27_col5_dw5
    uint8_t rsvd57b8[8];                                                    // 0x57B8 : rsvd_57b8 / rsvd_57b8
    uint32_t mcodTableRow27Col6Dw[5];                                       // 0x57C0 : MCOD_table_row27_col6_dw0 / MCOD_table_row27_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col6Dw5;                           // 0x57D4 : MCOD_table_row27_col6_dw5 / MCOD_table_row27_col6_dw5
    uint8_t rsvd57d8[8];                                                    // 0x57D8 : rsvd_57d8 / rsvd_57d8
    uint32_t mcodTableRow27Col7Dw[5];                                       // 0x57E0 : MCOD_table_row27_col7_dw0 / MCOD_table_row27_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow27Col7Dw5;                           // 0x57F4 : MCOD_table_row27_col7_dw5 / MCOD_table_row27_col7_dw5
    uint8_t rsvd57f8[8];                                                    // 0x57F8 : rsvd_57f8 / rsvd_57f8
    uint32_t mcodTableRow28Col0Dw[5];                                       // 0x5800 : MCOD_table_row28_col0_dw0 / MCOD_table_row28_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col0Dw5;                           // 0x5814 : MCOD_table_row28_col0_dw5 / MCOD_table_row28_col0_dw5
    uint8_t rsvd5818[8];                                                    // 0x5818 : rsvd_5818 / rsvd_5818
    uint32_t mcodTableRow28Col1Dw[5];                                       // 0x5820 : MCOD_table_row28_col1_dw0 / MCOD_table_row28_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col1Dw5;                           // 0x5834 : MCOD_table_row28_col1_dw5 / MCOD_table_row28_col1_dw5
    uint8_t rsvd5838[8];                                                    // 0x5838 : rsvd_5838 / rsvd_5838
    uint32_t mcodTableRow28Col2Dw[5];                                       // 0x5840 : MCOD_table_row28_col2_dw0 / MCOD_table_row28_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col2Dw5;                           // 0x5854 : MCOD_table_row28_col2_dw5 / MCOD_table_row28_col2_dw5
    uint8_t rsvd5858[8];                                                    // 0x5858 : rsvd_5858 / rsvd_5858
    uint32_t mcodTableRow28Col3Dw[5];                                       // 0x5860 : MCOD_table_row28_col3_dw0 / MCOD_table_row28_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col3Dw5;                           // 0x5874 : MCOD_table_row28_col3_dw5 / MCOD_table_row28_col3_dw5
    uint8_t rsvd5878[8];                                                    // 0x5878 : rsvd_5878 / rsvd_5878
    uint32_t mcodTableRow28Col4Dw[5];                                       // 0x5880 : MCOD_table_row28_col4_dw0 / MCOD_table_row28_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col4Dw5;                           // 0x5894 : MCOD_table_row28_col4_dw5 / MCOD_table_row28_col4_dw5
    uint8_t rsvd5898[8];                                                    // 0x5898 : rsvd_5898 / rsvd_5898
    uint32_t mcodTableRow28Col5Dw[5];                                       // 0x58A0 : MCOD_table_row28_col5_dw0 / MCOD_table_row28_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col5Dw5;                           // 0x58B4 : MCOD_table_row28_col5_dw5 / MCOD_table_row28_col5_dw5
    uint8_t rsvd58b8[8];                                                    // 0x58B8 : rsvd_58b8 / rsvd_58b8
    uint32_t mcodTableRow28Col6Dw[5];                                       // 0x58C0 : MCOD_table_row28_col6_dw0 / MCOD_table_row28_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col6Dw5;                           // 0x58D4 : MCOD_table_row28_col6_dw5 / MCOD_table_row28_col6_dw5
    uint8_t rsvd58d8[8];                                                    // 0x58D8 : rsvd_58d8 / rsvd_58d8
    uint32_t mcodTableRow28Col7Dw[5];                                       // 0x58E0 : MCOD_table_row28_col7_dw0 / MCOD_table_row28_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow28Col7Dw5;                           // 0x58F4 : MCOD_table_row28_col7_dw5 / MCOD_table_row28_col7_dw5
    uint8_t rsvd58f8[8];                                                    // 0x58F8 : rsvd_58f8 / rsvd_58f8
    uint32_t mcodTableRow29Col0Dw[5];                                       // 0x5900 : MCOD_table_row29_col0_dw0 / MCOD_table_row29_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col0Dw5;                           // 0x5914 : MCOD_table_row29_col0_dw5 / MCOD_table_row29_col0_dw5
    uint8_t rsvd5918[8];                                                    // 0x5918 : rsvd_5918 / rsvd_5918
    uint32_t mcodTableRow29Col1Dw[5];                                       // 0x5920 : MCOD_table_row29_col1_dw0 / MCOD_table_row29_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col1Dw5;                           // 0x5934 : MCOD_table_row29_col1_dw5 / MCOD_table_row29_col1_dw5
    uint8_t rsvd5938[8];                                                    // 0x5938 : rsvd_5938 / rsvd_5938
    uint32_t mcodTableRow29Col2Dw[5];                                       // 0x5940 : MCOD_table_row29_col2_dw0 / MCOD_table_row29_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col2Dw5;                           // 0x5954 : MCOD_table_row29_col2_dw5 / MCOD_table_row29_col2_dw5
    uint8_t rsvd5958[8];                                                    // 0x5958 : rsvd_5958 / rsvd_5958
    uint32_t mcodTableRow29Col3Dw[5];                                       // 0x5960 : MCOD_table_row29_col3_dw0 / MCOD_table_row29_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col3Dw5;                           // 0x5974 : MCOD_table_row29_col3_dw5 / MCOD_table_row29_col3_dw5
    uint8_t rsvd5978[8];                                                    // 0x5978 : rsvd_5978 / rsvd_5978
    uint32_t mcodTableRow29Col4Dw[5];                                       // 0x5980 : MCOD_table_row29_col4_dw0 / MCOD_table_row29_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col4Dw5;                           // 0x5994 : MCOD_table_row29_col4_dw5 / MCOD_table_row29_col4_dw5
    uint8_t rsvd5998[8];                                                    // 0x5998 : rsvd_5998 / rsvd_5998
    uint32_t mcodTableRow29Col5Dw[5];                                       // 0x59A0 : MCOD_table_row29_col5_dw0 / MCOD_table_row29_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col5Dw5;                           // 0x59B4 : MCOD_table_row29_col5_dw5 / MCOD_table_row29_col5_dw5
    uint8_t rsvd59b8[8];                                                    // 0x59B8 : rsvd_59b8 / rsvd_59b8
    uint32_t mcodTableRow29Col6Dw[5];                                       // 0x59C0 : MCOD_table_row29_col6_dw0 / MCOD_table_row29_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col6Dw5;                           // 0x59D4 : MCOD_table_row29_col6_dw5 / MCOD_table_row29_col6_dw5
    uint8_t rsvd59d8[8];                                                    // 0x59D8 : rsvd_59d8 / rsvd_59d8
    uint32_t mcodTableRow29Col7Dw[5];                                       // 0x59E0 : MCOD_table_row29_col7_dw0 / MCOD_table_row29_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow29Col7Dw5;                           // 0x59F4 : MCOD_table_row29_col7_dw5 / MCOD_table_row29_col7_dw5
    uint8_t rsvd59f8[8];                                                    // 0x59F8 : rsvd_59f8 / rsvd_59f8
    uint32_t mcodTableRow2aCol0Dw[5];                                       // 0x5A00 : MCOD_table_row2a_col0_dw0 / MCOD_table_row2a_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol0Dw5;                          // 0x5A14 : MCOD_table_row2a_col0_dw5 / MCOD_table_row2a_col0_dw5
    uint8_t rsvd5a18[8];                                                    // 0x5A18 : rsvd_5a18 / rsvd_5a18
    uint32_t mcodTableRow2aCol1Dw[5];                                       // 0x5A20 : MCOD_table_row2a_col1_dw0 / MCOD_table_row2a_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol1Dw5;                          // 0x5A34 : MCOD_table_row2a_col1_dw5 / MCOD_table_row2a_col1_dw5
    uint8_t rsvd5a38[8];                                                    // 0x5A38 : rsvd_5a38 / rsvd_5a38
    uint32_t mcodTableRow2aCol2Dw[5];                                       // 0x5A40 : MCOD_table_row2a_col2_dw0 / MCOD_table_row2a_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol2Dw5;                          // 0x5A54 : MCOD_table_row2a_col2_dw5 / MCOD_table_row2a_col2_dw5
    uint8_t rsvd5a58[8];                                                    // 0x5A58 : rsvd_5a58 / rsvd_5a58
    uint32_t mcodTableRow2aCol3Dw[5];                                       // 0x5A60 : MCOD_table_row2a_col3_dw0 / MCOD_table_row2a_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol3Dw5;                          // 0x5A74 : MCOD_table_row2a_col3_dw5 / MCOD_table_row2a_col3_dw5
    uint8_t rsvd5a78[8];                                                    // 0x5A78 : rsvd_5a78 / rsvd_5a78
    uint32_t mcodTableRow2aCol4Dw[5];                                       // 0x5A80 : MCOD_table_row2a_col4_dw0 / MCOD_table_row2a_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol4Dw5;                          // 0x5A94 : MCOD_table_row2a_col4_dw5 / MCOD_table_row2a_col4_dw5
    uint8_t rsvd5a98[8];                                                    // 0x5A98 : rsvd_5a98 / rsvd_5a98
    uint32_t mcodTableRow2aCol5Dw[5];                                       // 0x5AA0 : MCOD_table_row2a_col5_dw0 / MCOD_table_row2a_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol5Dw5;                          // 0x5AB4 : MCOD_table_row2a_col5_dw5 / MCOD_table_row2a_col5_dw5
    uint8_t rsvd5ab8[8];                                                    // 0x5AB8 : rsvd_5ab8 / rsvd_5ab8
    uint32_t mcodTableRow2aCol6Dw[5];                                       // 0x5AC0 : MCOD_table_row2a_col6_dw0 / MCOD_table_row2a_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol6Dw5;                          // 0x5AD4 : MCOD_table_row2a_col6_dw5 / MCOD_table_row2a_col6_dw5
    uint8_t rsvd5ad8[8];                                                    // 0x5AD8 : rsvd_5ad8 / rsvd_5ad8
    uint32_t mcodTableRow2aCol7Dw[5];                                       // 0x5AE0 : MCOD_table_row2a_col7_dw0 / MCOD_table_row2a_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow2aCol7Dw5;                          // 0x5AF4 : MCOD_table_row2a_col7_dw5 / MCOD_table_row2a_col7_dw5
    uint8_t rsvd5af8[8];                                                    // 0x5AF8 : rsvd_5af8 / rsvd_5af8
    uint32_t mcodTableRow2bCol0Dw[5];                                       // 0x5B00 : MCOD_table_row2b_col0_dw0 / MCOD_table_row2b_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol0Dw5;                          // 0x5B14 : MCOD_table_row2b_col0_dw5 / MCOD_table_row2b_col0_dw5
    uint8_t rsvd5b18[8];                                                    // 0x5B18 : rsvd_5b18 / rsvd_5b18
    uint32_t mcodTableRow2bCol1Dw[5];                                       // 0x5B20 : MCOD_table_row2b_col1_dw0 / MCOD_table_row2b_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol1Dw5;                          // 0x5B34 : MCOD_table_row2b_col1_dw5 / MCOD_table_row2b_col1_dw5
    uint8_t rsvd5b38[8];                                                    // 0x5B38 : rsvd_5b38 / rsvd_5b38
    uint32_t mcodTableRow2bCol2Dw[5];                                       // 0x5B40 : MCOD_table_row2b_col2_dw0 / MCOD_table_row2b_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol2Dw5;                          // 0x5B54 : MCOD_table_row2b_col2_dw5 / MCOD_table_row2b_col2_dw5
    uint8_t rsvd5b58[8];                                                    // 0x5B58 : rsvd_5b58 / rsvd_5b58
    uint32_t mcodTableRow2bCol3Dw[5];                                       // 0x5B60 : MCOD_table_row2b_col3_dw0 / MCOD_table_row2b_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol3Dw5;                          // 0x5B74 : MCOD_table_row2b_col3_dw5 / MCOD_table_row2b_col3_dw5
    uint8_t rsvd5b78[8];                                                    // 0x5B78 : rsvd_5b78 / rsvd_5b78
    uint32_t mcodTableRow2bCol4Dw[5];                                       // 0x5B80 : MCOD_table_row2b_col4_dw0 / MCOD_table_row2b_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol4Dw5;                          // 0x5B94 : MCOD_table_row2b_col4_dw5 / MCOD_table_row2b_col4_dw5
    uint8_t rsvd5b98[8];                                                    // 0x5B98 : rsvd_5b98 / rsvd_5b98
    uint32_t mcodTableRow2bCol5Dw[5];                                       // 0x5BA0 : MCOD_table_row2b_col5_dw0 / MCOD_table_row2b_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol5Dw5;                          // 0x5BB4 : MCOD_table_row2b_col5_dw5 / MCOD_table_row2b_col5_dw5
    uint8_t rsvd5bb8[8];                                                    // 0x5BB8 : rsvd_5bb8 / rsvd_5bb8
    uint32_t mcodTableRow2bCol6Dw[5];                                       // 0x5BC0 : MCOD_table_row2b_col6_dw0 / MCOD_table_row2b_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol6Dw5;                          // 0x5BD4 : MCOD_table_row2b_col6_dw5 / MCOD_table_row2b_col6_dw5
    uint8_t rsvd5bd8[8];                                                    // 0x5BD8 : rsvd_5bd8 / rsvd_5bd8
    uint32_t mcodTableRow2bCol7Dw[5];                                       // 0x5BE0 : MCOD_table_row2b_col7_dw0 / MCOD_table_row2b_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow2bCol7Dw5;                          // 0x5BF4 : MCOD_table_row2b_col7_dw5 / MCOD_table_row2b_col7_dw5
    uint8_t rsvd5bf8[8];                                                    // 0x5BF8 : rsvd_5bf8 / rsvd_5bf8
    uint32_t mcodTableRow2cCol0Dw[5];                                       // 0x5C00 : MCOD_table_row2c_col0_dw0 / MCOD_table_row2c_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol0Dw5;                          // 0x5C14 : MCOD_table_row2c_col0_dw5 / MCOD_table_row2c_col0_dw5
    uint8_t rsvd5c18[8];                                                    // 0x5C18 : rsvd_5c18 / rsvd_5c18
    uint32_t mcodTableRow2cCol1Dw[5];                                       // 0x5C20 : MCOD_table_row2c_col1_dw0 / MCOD_table_row2c_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol1Dw5;                          // 0x5C34 : MCOD_table_row2c_col1_dw5 / MCOD_table_row2c_col1_dw5
    uint8_t rsvd5c38[8];                                                    // 0x5C38 : rsvd_5c38 / rsvd_5c38
    uint32_t mcodTableRow2cCol2Dw[5];                                       // 0x5C40 : MCOD_table_row2c_col2_dw0 / MCOD_table_row2c_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol2Dw5;                          // 0x5C54 : MCOD_table_row2c_col2_dw5 / MCOD_table_row2c_col2_dw5
    uint8_t rsvd5c58[8];                                                    // 0x5C58 : rsvd_5c58 / rsvd_5c58
    uint32_t mcodTableRow2cCol3Dw[5];                                       // 0x5C60 : MCOD_table_row2c_col3_dw0 / MCOD_table_row2c_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol3Dw5;                          // 0x5C74 : MCOD_table_row2c_col3_dw5 / MCOD_table_row2c_col3_dw5
    uint8_t rsvd5c78[8];                                                    // 0x5C78 : rsvd_5c78 / rsvd_5c78
    uint32_t mcodTableRow2cCol4Dw[5];                                       // 0x5C80 : MCOD_table_row2c_col4_dw0 / MCOD_table_row2c_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol4Dw5;                          // 0x5C94 : MCOD_table_row2c_col4_dw5 / MCOD_table_row2c_col4_dw5
    uint8_t rsvd5c98[8];                                                    // 0x5C98 : rsvd_5c98 / rsvd_5c98
    uint32_t mcodTableRow2cCol5Dw[5];                                       // 0x5CA0 : MCOD_table_row2c_col5_dw0 / MCOD_table_row2c_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol5Dw5;                          // 0x5CB4 : MCOD_table_row2c_col5_dw5 / MCOD_table_row2c_col5_dw5
    uint8_t rsvd5cb8[8];                                                    // 0x5CB8 : rsvd_5cb8 / rsvd_5cb8
    uint32_t mcodTableRow2cCol6Dw[5];                                       // 0x5CC0 : MCOD_table_row2c_col6_dw0 / MCOD_table_row2c_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol6Dw5;                          // 0x5CD4 : MCOD_table_row2c_col6_dw5 / MCOD_table_row2c_col6_dw5
    uint8_t rsvd5cd8[8];                                                    // 0x5CD8 : rsvd_5cd8 / rsvd_5cd8
    uint32_t mcodTableRow2cCol7Dw[5];                                       // 0x5CE0 : MCOD_table_row2c_col7_dw0 / MCOD_table_row2c_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow2cCol7Dw5;                          // 0x5CF4 : MCOD_table_row2c_col7_dw5 / MCOD_table_row2c_col7_dw5
    uint8_t rsvd5cf8[8];                                                    // 0x5CF8 : rsvd_5cf8 / rsvd_5cf8
    uint32_t mcodTableRow2dCol0Dw[5];                                       // 0x5D00 : MCOD_table_row2d_col0_dw0 / MCOD_table_row2d_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol0Dw5;                          // 0x5D14 : MCOD_table_row2d_col0_dw5 / MCOD_table_row2d_col0_dw5
    uint8_t rsvd5d18[8];                                                    // 0x5D18 : rsvd_5d18 / rsvd_5d18
    uint32_t mcodTableRow2dCol1Dw[5];                                       // 0x5D20 : MCOD_table_row2d_col1_dw0 / MCOD_table_row2d_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol1Dw5;                          // 0x5D34 : MCOD_table_row2d_col1_dw5 / MCOD_table_row2d_col1_dw5
    uint8_t rsvd5d38[8];                                                    // 0x5D38 : rsvd_5d38 / rsvd_5d38
    uint32_t mcodTableRow2dCol2Dw[5];                                       // 0x5D40 : MCOD_table_row2d_col2_dw0 / MCOD_table_row2d_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol2Dw5;                          // 0x5D54 : MCOD_table_row2d_col2_dw5 / MCOD_table_row2d_col2_dw5
    uint8_t rsvd5d58[8];                                                    // 0x5D58 : rsvd_5d58 / rsvd_5d58
    uint32_t mcodTableRow2dCol3Dw[5];                                       // 0x5D60 : MCOD_table_row2d_col3_dw0 / MCOD_table_row2d_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol3Dw5;                          // 0x5D74 : MCOD_table_row2d_col3_dw5 / MCOD_table_row2d_col3_dw5
    uint8_t rsvd5d78[8];                                                    // 0x5D78 : rsvd_5d78 / rsvd_5d78
    uint32_t mcodTableRow2dCol4Dw[5];                                       // 0x5D80 : MCOD_table_row2d_col4_dw0 / MCOD_table_row2d_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol4Dw5;                          // 0x5D94 : MCOD_table_row2d_col4_dw5 / MCOD_table_row2d_col4_dw5
    uint8_t rsvd5d98[8];                                                    // 0x5D98 : rsvd_5d98 / rsvd_5d98
    uint32_t mcodTableRow2dCol5Dw[5];                                       // 0x5DA0 : MCOD_table_row2d_col5_dw0 / MCOD_table_row2d_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol5Dw5;                          // 0x5DB4 : MCOD_table_row2d_col5_dw5 / MCOD_table_row2d_col5_dw5
    uint8_t rsvd5db8[8];                                                    // 0x5DB8 : rsvd_5db8 / rsvd_5db8
    uint32_t mcodTableRow2dCol6Dw[5];                                       // 0x5DC0 : MCOD_table_row2d_col6_dw0 / MCOD_table_row2d_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol6Dw5;                          // 0x5DD4 : MCOD_table_row2d_col6_dw5 / MCOD_table_row2d_col6_dw5
    uint8_t rsvd5dd8[8];                                                    // 0x5DD8 : rsvd_5dd8 / rsvd_5dd8
    uint32_t mcodTableRow2dCol7Dw[5];                                       // 0x5DE0 : MCOD_table_row2d_col7_dw0 / MCOD_table_row2d_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow2dCol7Dw5;                          // 0x5DF4 : MCOD_table_row2d_col7_dw5 / MCOD_table_row2d_col7_dw5
    uint8_t rsvd5df8[8];                                                    // 0x5DF8 : rsvd_5df8 / rsvd_5df8
    uint32_t mcodTableRow2eCol0Dw[5];                                       // 0x5E00 : MCOD_table_row2e_col0_dw0 / MCOD_table_row2e_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol0Dw5;                          // 0x5E14 : MCOD_table_row2e_col0_dw5 / MCOD_table_row2e_col0_dw5
    uint8_t rsvd5e18[8];                                                    // 0x5E18 : rsvd_5e18 / rsvd_5e18
    uint32_t mcodTableRow2eCol1Dw[5];                                       // 0x5E20 : MCOD_table_row2e_col1_dw0 / MCOD_table_row2e_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol1Dw5;                          // 0x5E34 : MCOD_table_row2e_col1_dw5 / MCOD_table_row2e_col1_dw5
    uint8_t rsvd5e38[8];                                                    // 0x5E38 : rsvd_5e38 / rsvd_5e38
    uint32_t mcodTableRow2eCol2Dw[5];                                       // 0x5E40 : MCOD_table_row2e_col2_dw0 / MCOD_table_row2e_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol2Dw5;                          // 0x5E54 : MCOD_table_row2e_col2_dw5 / MCOD_table_row2e_col2_dw5
    uint8_t rsvd5e58[8];                                                    // 0x5E58 : rsvd_5e58 / rsvd_5e58
    uint32_t mcodTableRow2eCol3Dw[5];                                       // 0x5E60 : MCOD_table_row2e_col3_dw0 / MCOD_table_row2e_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol3Dw5;                          // 0x5E74 : MCOD_table_row2e_col3_dw5 / MCOD_table_row2e_col3_dw5
    uint8_t rsvd5e78[8];                                                    // 0x5E78 : rsvd_5e78 / rsvd_5e78
    uint32_t mcodTableRow2eCol4Dw[5];                                       // 0x5E80 : MCOD_table_row2e_col4_dw0 / MCOD_table_row2e_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol4Dw5;                          // 0x5E94 : MCOD_table_row2e_col4_dw5 / MCOD_table_row2e_col4_dw5
    uint8_t rsvd5e98[8];                                                    // 0x5E98 : rsvd_5e98 / rsvd_5e98
    uint32_t mcodTableRow2eCol5Dw[5];                                       // 0x5EA0 : MCOD_table_row2e_col5_dw0 / MCOD_table_row2e_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol5Dw5;                          // 0x5EB4 : MCOD_table_row2e_col5_dw5 / MCOD_table_row2e_col5_dw5
    uint8_t rsvd5eb8[8];                                                    // 0x5EB8 : rsvd_5eb8 / rsvd_5eb8
    uint32_t mcodTableRow2eCol6Dw[5];                                       // 0x5EC0 : MCOD_table_row2e_col6_dw0 / MCOD_table_row2e_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol6Dw5;                          // 0x5ED4 : MCOD_table_row2e_col6_dw5 / MCOD_table_row2e_col6_dw5
    uint8_t rsvd5ed8[8];                                                    // 0x5ED8 : rsvd_5ed8 / rsvd_5ed8
    uint32_t mcodTableRow2eCol7Dw[5];                                       // 0x5EE0 : MCOD_table_row2e_col7_dw0 / MCOD_table_row2e_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow2eCol7Dw5;                          // 0x5EF4 : MCOD_table_row2e_col7_dw5 / MCOD_table_row2e_col7_dw5
    uint8_t rsvd5ef8[8];                                                    // 0x5EF8 : rsvd_5ef8 / rsvd_5ef8
    uint32_t mcodTableRow2fCol0Dw[5];                                       // 0x5F00 : MCOD_table_row2f_col0_dw0 / MCOD_table_row2f_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol0Dw5;                          // 0x5F14 : MCOD_table_row2f_col0_dw5 / MCOD_table_row2f_col0_dw5
    uint8_t rsvd5f18[8];                                                    // 0x5F18 : rsvd_5f18 / rsvd_5f18
    uint32_t mcodTableRow2fCol1Dw[5];                                       // 0x5F20 : MCOD_table_row2f_col1_dw0 / MCOD_table_row2f_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol1Dw5;                          // 0x5F34 : MCOD_table_row2f_col1_dw5 / MCOD_table_row2f_col1_dw5
    uint8_t rsvd5f38[8];                                                    // 0x5F38 : rsvd_5f38 / rsvd_5f38
    uint32_t mcodTableRow2fCol2Dw[5];                                       // 0x5F40 : MCOD_table_row2f_col2_dw0 / MCOD_table_row2f_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol2Dw5;                          // 0x5F54 : MCOD_table_row2f_col2_dw5 / MCOD_table_row2f_col2_dw5
    uint8_t rsvd5f58[8];                                                    // 0x5F58 : rsvd_5f58 / rsvd_5f58
    uint32_t mcodTableRow2fCol3Dw[5];                                       // 0x5F60 : MCOD_table_row2f_col3_dw0 / MCOD_table_row2f_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol3Dw5;                          // 0x5F74 : MCOD_table_row2f_col3_dw5 / MCOD_table_row2f_col3_dw5
    uint8_t rsvd5f78[8];                                                    // 0x5F78 : rsvd_5f78 / rsvd_5f78
    uint32_t mcodTableRow2fCol4Dw[5];                                       // 0x5F80 : MCOD_table_row2f_col4_dw0 / MCOD_table_row2f_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol4Dw5;                          // 0x5F94 : MCOD_table_row2f_col4_dw5 / MCOD_table_row2f_col4_dw5
    uint8_t rsvd5f98[8];                                                    // 0x5F98 : rsvd_5f98 / rsvd_5f98
    uint32_t mcodTableRow2fCol5Dw[5];                                       // 0x5FA0 : MCOD_table_row2f_col5_dw0 / MCOD_table_row2f_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol5Dw5;                          // 0x5FB4 : MCOD_table_row2f_col5_dw5 / MCOD_table_row2f_col5_dw5
    uint8_t rsvd5fb8[8];                                                    // 0x5FB8 : rsvd_5fb8 / rsvd_5fb8
    uint32_t mcodTableRow2fCol6Dw[5];                                       // 0x5FC0 : MCOD_table_row2f_col6_dw0 / MCOD_table_row2f_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol6Dw5;                          // 0x5FD4 : MCOD_table_row2f_col6_dw5 / MCOD_table_row2f_col6_dw5
    uint8_t rsvd5fd8[8];                                                    // 0x5FD8 : rsvd_5fd8 / rsvd_5fd8
    uint32_t mcodTableRow2fCol7Dw[5];                                       // 0x5FE0 : MCOD_table_row2f_col7_dw0 / MCOD_table_row2f_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow2fCol7Dw5;                          // 0x5FF4 : MCOD_table_row2f_col7_dw5 / MCOD_table_row2f_col7_dw5
    uint8_t rsvd5ff8[8];                                                    // 0x5FF8 : rsvd_5ff8 / rsvd_5ff8
    uint32_t mcodTableRow30Col0Dw[5];                                       // 0x6000 : MCOD_table_row30_col0_dw0 / MCOD_table_row30_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col0Dw5;                           // 0x6014 : MCOD_table_row30_col0_dw5 / MCOD_table_row30_col0_dw5
    uint8_t rsvd6018[8];                                                    // 0x6018 : rsvd_6018 / rsvd_6018
    uint32_t mcodTableRow30Col1Dw[5];                                       // 0x6020 : MCOD_table_row30_col1_dw0 / MCOD_table_row30_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col1Dw5;                           // 0x6034 : MCOD_table_row30_col1_dw5 / MCOD_table_row30_col1_dw5
    uint8_t rsvd6038[8];                                                    // 0x6038 : rsvd_6038 / rsvd_6038
    uint32_t mcodTableRow30Col2Dw[5];                                       // 0x6040 : MCOD_table_row30_col2_dw0 / MCOD_table_row30_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col2Dw5;                           // 0x6054 : MCOD_table_row30_col2_dw5 / MCOD_table_row30_col2_dw5
    uint8_t rsvd6058[8];                                                    // 0x6058 : rsvd_6058 / rsvd_6058
    uint32_t mcodTableRow30Col3Dw[5];                                       // 0x6060 : MCOD_table_row30_col3_dw0 / MCOD_table_row30_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col3Dw5;                           // 0x6074 : MCOD_table_row30_col3_dw5 / MCOD_table_row30_col3_dw5
    uint8_t rsvd6078[8];                                                    // 0x6078 : rsvd_6078 / rsvd_6078
    uint32_t mcodTableRow30Col4Dw[5];                                       // 0x6080 : MCOD_table_row30_col4_dw0 / MCOD_table_row30_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col4Dw5;                           // 0x6094 : MCOD_table_row30_col4_dw5 / MCOD_table_row30_col4_dw5
    uint8_t rsvd6098[8];                                                    // 0x6098 : rsvd_6098 / rsvd_6098
    uint32_t mcodTableRow30Col5Dw[5];                                       // 0x60A0 : MCOD_table_row30_col5_dw0 / MCOD_table_row30_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col5Dw5;                           // 0x60B4 : MCOD_table_row30_col5_dw5 / MCOD_table_row30_col5_dw5
    uint8_t rsvd60b8[8];                                                    // 0x60B8 : rsvd_60b8 / rsvd_60b8
    uint32_t mcodTableRow30Col6Dw[5];                                       // 0x60C0 : MCOD_table_row30_col6_dw0 / MCOD_table_row30_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col6Dw5;                           // 0x60D4 : MCOD_table_row30_col6_dw5 / MCOD_table_row30_col6_dw5
    uint8_t rsvd60d8[8];                                                    // 0x60D8 : rsvd_60d8 / rsvd_60d8
    uint32_t mcodTableRow30Col7Dw[5];                                       // 0x60E0 : MCOD_table_row30_col7_dw0 / MCOD_table_row30_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow30Col7Dw5;                           // 0x60F4 : MCOD_table_row30_col7_dw5 / MCOD_table_row30_col7_dw5
    uint8_t rsvd60f8[8];                                                    // 0x60F8 : rsvd_60f8 / rsvd_60f8
    uint32_t mcodTableRow31Col0Dw[5];                                       // 0x6100 : MCOD_table_row31_col0_dw0 / MCOD_table_row31_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col0Dw5;                           // 0x6114 : MCOD_table_row31_col0_dw5 / MCOD_table_row31_col0_dw5
    uint8_t rsvd6118[8];                                                    // 0x6118 : rsvd_6118 / rsvd_6118
    uint32_t mcodTableRow31Col1Dw[5];                                       // 0x6120 : MCOD_table_row31_col1_dw0 / MCOD_table_row31_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col1Dw5;                           // 0x6134 : MCOD_table_row31_col1_dw5 / MCOD_table_row31_col1_dw5
    uint8_t rsvd6138[8];                                                    // 0x6138 : rsvd_6138 / rsvd_6138
    uint32_t mcodTableRow31Col2Dw[5];                                       // 0x6140 : MCOD_table_row31_col2_dw0 / MCOD_table_row31_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col2Dw5;                           // 0x6154 : MCOD_table_row31_col2_dw5 / MCOD_table_row31_col2_dw5
    uint8_t rsvd6158[8];                                                    // 0x6158 : rsvd_6158 / rsvd_6158
    uint32_t mcodTableRow31Col3Dw[5];                                       // 0x6160 : MCOD_table_row31_col3_dw0 / MCOD_table_row31_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col3Dw5;                           // 0x6174 : MCOD_table_row31_col3_dw5 / MCOD_table_row31_col3_dw5
    uint8_t rsvd6178[8];                                                    // 0x6178 : rsvd_6178 / rsvd_6178
    uint32_t mcodTableRow31Col4Dw[5];                                       // 0x6180 : MCOD_table_row31_col4_dw0 / MCOD_table_row31_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col4Dw5;                           // 0x6194 : MCOD_table_row31_col4_dw5 / MCOD_table_row31_col4_dw5
    uint8_t rsvd6198[8];                                                    // 0x6198 : rsvd_6198 / rsvd_6198
    uint32_t mcodTableRow31Col5Dw[5];                                       // 0x61A0 : MCOD_table_row31_col5_dw0 / MCOD_table_row31_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col5Dw5;                           // 0x61B4 : MCOD_table_row31_col5_dw5 / MCOD_table_row31_col5_dw5
    uint8_t rsvd61b8[8];                                                    // 0x61B8 : rsvd_61b8 / rsvd_61b8
    uint32_t mcodTableRow31Col6Dw[5];                                       // 0x61C0 : MCOD_table_row31_col6_dw0 / MCOD_table_row31_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col6Dw5;                           // 0x61D4 : MCOD_table_row31_col6_dw5 / MCOD_table_row31_col6_dw5
    uint8_t rsvd61d8[8];                                                    // 0x61D8 : rsvd_61d8 / rsvd_61d8
    uint32_t mcodTableRow31Col7Dw[5];                                       // 0x61E0 : MCOD_table_row31_col7_dw0 / MCOD_table_row31_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow31Col7Dw5;                           // 0x61F4 : MCOD_table_row31_col7_dw5 / MCOD_table_row31_col7_dw5
    uint8_t rsvd61f8[8];                                                    // 0x61F8 : rsvd_61f8 / rsvd_61f8
    uint32_t mcodTableRow32Col0Dw[5];                                       // 0x6200 : MCOD_table_row32_col0_dw0 / MCOD_table_row32_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col0Dw5;                           // 0x6214 : MCOD_table_row32_col0_dw5 / MCOD_table_row32_col0_dw5
    uint8_t rsvd6218[8];                                                    // 0x6218 : rsvd_6218 / rsvd_6218
    uint32_t mcodTableRow32Col1Dw[5];                                       // 0x6220 : MCOD_table_row32_col1_dw0 / MCOD_table_row32_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col1Dw5;                           // 0x6234 : MCOD_table_row32_col1_dw5 / MCOD_table_row32_col1_dw5
    uint8_t rsvd6238[8];                                                    // 0x6238 : rsvd_6238 / rsvd_6238
    uint32_t mcodTableRow32Col2Dw[5];                                       // 0x6240 : MCOD_table_row32_col2_dw0 / MCOD_table_row32_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col2Dw5;                           // 0x6254 : MCOD_table_row32_col2_dw5 / MCOD_table_row32_col2_dw5
    uint8_t rsvd6258[8];                                                    // 0x6258 : rsvd_6258 / rsvd_6258
    uint32_t mcodTableRow32Col3Dw[5];                                       // 0x6260 : MCOD_table_row32_col3_dw0 / MCOD_table_row32_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col3Dw5;                           // 0x6274 : MCOD_table_row32_col3_dw5 / MCOD_table_row32_col3_dw5
    uint8_t rsvd6278[8];                                                    // 0x6278 : rsvd_6278 / rsvd_6278
    uint32_t mcodTableRow32Col4Dw[5];                                       // 0x6280 : MCOD_table_row32_col4_dw0 / MCOD_table_row32_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col4Dw5;                           // 0x6294 : MCOD_table_row32_col4_dw5 / MCOD_table_row32_col4_dw5
    uint8_t rsvd6298[8];                                                    // 0x6298 : rsvd_6298 / rsvd_6298
    uint32_t mcodTableRow32Col5Dw[5];                                       // 0x62A0 : MCOD_table_row32_col5_dw0 / MCOD_table_row32_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col5Dw5;                           // 0x62B4 : MCOD_table_row32_col5_dw5 / MCOD_table_row32_col5_dw5
    uint8_t rsvd62b8[8];                                                    // 0x62B8 : rsvd_62b8 / rsvd_62b8
    uint32_t mcodTableRow32Col6Dw[5];                                       // 0x62C0 : MCOD_table_row32_col6_dw0 / MCOD_table_row32_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col6Dw5;                           // 0x62D4 : MCOD_table_row32_col6_dw5 / MCOD_table_row32_col6_dw5
    uint8_t rsvd62d8[8];                                                    // 0x62D8 : rsvd_62d8 / rsvd_62d8
    uint32_t mcodTableRow32Col7Dw[5];                                       // 0x62E0 : MCOD_table_row32_col7_dw0 / MCOD_table_row32_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow32Col7Dw5;                           // 0x62F4 : MCOD_table_row32_col7_dw5 / MCOD_table_row32_col7_dw5
    uint8_t rsvd62f8[8];                                                    // 0x62F8 : rsvd_62f8 / rsvd_62f8
    uint32_t mcodTableRow33Col0Dw[5];                                       // 0x6300 : MCOD_table_row33_col0_dw0 / MCOD_table_row33_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col0Dw5;                           // 0x6314 : MCOD_table_row33_col0_dw5 / MCOD_table_row33_col0_dw5
    uint8_t rsvd6318[8];                                                    // 0x6318 : rsvd_6318 / rsvd_6318
    uint32_t mcodTableRow33Col1Dw[5];                                       // 0x6320 : MCOD_table_row33_col1_dw0 / MCOD_table_row33_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col1Dw5;                           // 0x6334 : MCOD_table_row33_col1_dw5 / MCOD_table_row33_col1_dw5
    uint8_t rsvd6338[8];                                                    // 0x6338 : rsvd_6338 / rsvd_6338
    uint32_t mcodTableRow33Col2Dw[5];                                       // 0x6340 : MCOD_table_row33_col2_dw0 / MCOD_table_row33_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col2Dw5;                           // 0x6354 : MCOD_table_row33_col2_dw5 / MCOD_table_row33_col2_dw5
    uint8_t rsvd6358[8];                                                    // 0x6358 : rsvd_6358 / rsvd_6358
    uint32_t mcodTableRow33Col3Dw[5];                                       // 0x6360 : MCOD_table_row33_col3_dw0 / MCOD_table_row33_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col3Dw5;                           // 0x6374 : MCOD_table_row33_col3_dw5 / MCOD_table_row33_col3_dw5
    uint8_t rsvd6378[8];                                                    // 0x6378 : rsvd_6378 / rsvd_6378
    uint32_t mcodTableRow33Col4Dw[5];                                       // 0x6380 : MCOD_table_row33_col4_dw0 / MCOD_table_row33_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col4Dw5;                           // 0x6394 : MCOD_table_row33_col4_dw5 / MCOD_table_row33_col4_dw5
    uint8_t rsvd6398[8];                                                    // 0x6398 : rsvd_6398 / rsvd_6398
    uint32_t mcodTableRow33Col5Dw[5];                                       // 0x63A0 : MCOD_table_row33_col5_dw0 / MCOD_table_row33_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col5Dw5;                           // 0x63B4 : MCOD_table_row33_col5_dw5 / MCOD_table_row33_col5_dw5
    uint8_t rsvd63b8[8];                                                    // 0x63B8 : rsvd_63b8 / rsvd_63b8
    uint32_t mcodTableRow33Col6Dw[5];                                       // 0x63C0 : MCOD_table_row33_col6_dw0 / MCOD_table_row33_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col6Dw5;                           // 0x63D4 : MCOD_table_row33_col6_dw5 / MCOD_table_row33_col6_dw5
    uint8_t rsvd63d8[8];                                                    // 0x63D8 : rsvd_63d8 / rsvd_63d8
    uint32_t mcodTableRow33Col7Dw[5];                                       // 0x63E0 : MCOD_table_row33_col7_dw0 / MCOD_table_row33_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow33Col7Dw5;                           // 0x63F4 : MCOD_table_row33_col7_dw5 / MCOD_table_row33_col7_dw5
    uint8_t rsvd63f8[8];                                                    // 0x63F8 : rsvd_63f8 / rsvd_63f8
    uint32_t mcodTableRow34Col0Dw[5];                                       // 0x6400 : MCOD_table_row34_col0_dw0 / MCOD_table_row34_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col0Dw5;                           // 0x6414 : MCOD_table_row34_col0_dw5 / MCOD_table_row34_col0_dw5
    uint8_t rsvd6418[8];                                                    // 0x6418 : rsvd_6418 / rsvd_6418
    uint32_t mcodTableRow34Col1Dw[5];                                       // 0x6420 : MCOD_table_row34_col1_dw0 / MCOD_table_row34_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col1Dw5;                           // 0x6434 : MCOD_table_row34_col1_dw5 / MCOD_table_row34_col1_dw5
    uint8_t rsvd6438[8];                                                    // 0x6438 : rsvd_6438 / rsvd_6438
    uint32_t mcodTableRow34Col2Dw[5];                                       // 0x6440 : MCOD_table_row34_col2_dw0 / MCOD_table_row34_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col2Dw5;                           // 0x6454 : MCOD_table_row34_col2_dw5 / MCOD_table_row34_col2_dw5
    uint8_t rsvd6458[8];                                                    // 0x6458 : rsvd_6458 / rsvd_6458
    uint32_t mcodTableRow34Col3Dw[5];                                       // 0x6460 : MCOD_table_row34_col3_dw0 / MCOD_table_row34_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col3Dw5;                           // 0x6474 : MCOD_table_row34_col3_dw5 / MCOD_table_row34_col3_dw5
    uint8_t rsvd6478[8];                                                    // 0x6478 : rsvd_6478 / rsvd_6478
    uint32_t mcodTableRow34Col4Dw[5];                                       // 0x6480 : MCOD_table_row34_col4_dw0 / MCOD_table_row34_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col4Dw5;                           // 0x6494 : MCOD_table_row34_col4_dw5 / MCOD_table_row34_col4_dw5
    uint8_t rsvd6498[8];                                                    // 0x6498 : rsvd_6498 / rsvd_6498
    uint32_t mcodTableRow34Col5Dw[5];                                       // 0x64A0 : MCOD_table_row34_col5_dw0 / MCOD_table_row34_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col5Dw5;                           // 0x64B4 : MCOD_table_row34_col5_dw5 / MCOD_table_row34_col5_dw5
    uint8_t rsvd64b8[8];                                                    // 0x64B8 : rsvd_64b8 / rsvd_64b8
    uint32_t mcodTableRow34Col6Dw[5];                                       // 0x64C0 : MCOD_table_row34_col6_dw0 / MCOD_table_row34_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col6Dw5;                           // 0x64D4 : MCOD_table_row34_col6_dw5 / MCOD_table_row34_col6_dw5
    uint8_t rsvd64d8[8];                                                    // 0x64D8 : rsvd_64d8 / rsvd_64d8
    uint32_t mcodTableRow34Col7Dw[5];                                       // 0x64E0 : MCOD_table_row34_col7_dw0 / MCOD_table_row34_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow34Col7Dw5;                           // 0x64F4 : MCOD_table_row34_col7_dw5 / MCOD_table_row34_col7_dw5
    uint8_t rsvd64f8[8];                                                    // 0x64F8 : rsvd_64f8 / rsvd_64f8
    uint32_t mcodTableRow35Col0Dw[5];                                       // 0x6500 : MCOD_table_row35_col0_dw0 / MCOD_table_row35_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col0Dw5;                           // 0x6514 : MCOD_table_row35_col0_dw5 / MCOD_table_row35_col0_dw5
    uint8_t rsvd6518[8];                                                    // 0x6518 : rsvd_6518 / rsvd_6518
    uint32_t mcodTableRow35Col1Dw[5];                                       // 0x6520 : MCOD_table_row35_col1_dw0 / MCOD_table_row35_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col1Dw5;                           // 0x6534 : MCOD_table_row35_col1_dw5 / MCOD_table_row35_col1_dw5
    uint8_t rsvd6538[8];                                                    // 0x6538 : rsvd_6538 / rsvd_6538
    uint32_t mcodTableRow35Col2Dw[5];                                       // 0x6540 : MCOD_table_row35_col2_dw0 / MCOD_table_row35_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col2Dw5;                           // 0x6554 : MCOD_table_row35_col2_dw5 / MCOD_table_row35_col2_dw5
    uint8_t rsvd6558[8];                                                    // 0x6558 : rsvd_6558 / rsvd_6558
    uint32_t mcodTableRow35Col3Dw[5];                                       // 0x6560 : MCOD_table_row35_col3_dw0 / MCOD_table_row35_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col3Dw5;                           // 0x6574 : MCOD_table_row35_col3_dw5 / MCOD_table_row35_col3_dw5
    uint8_t rsvd6578[8];                                                    // 0x6578 : rsvd_6578 / rsvd_6578
    uint32_t mcodTableRow35Col4Dw[5];                                       // 0x6580 : MCOD_table_row35_col4_dw0 / MCOD_table_row35_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col4Dw5;                           // 0x6594 : MCOD_table_row35_col4_dw5 / MCOD_table_row35_col4_dw5
    uint8_t rsvd6598[8];                                                    // 0x6598 : rsvd_6598 / rsvd_6598
    uint32_t mcodTableRow35Col5Dw[5];                                       // 0x65A0 : MCOD_table_row35_col5_dw0 / MCOD_table_row35_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col5Dw5;                           // 0x65B4 : MCOD_table_row35_col5_dw5 / MCOD_table_row35_col5_dw5
    uint8_t rsvd65b8[8];                                                    // 0x65B8 : rsvd_65b8 / rsvd_65b8
    uint32_t mcodTableRow35Col6Dw[5];                                       // 0x65C0 : MCOD_table_row35_col6_dw0 / MCOD_table_row35_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col6Dw5;                           // 0x65D4 : MCOD_table_row35_col6_dw5 / MCOD_table_row35_col6_dw5
    uint8_t rsvd65d8[8];                                                    // 0x65D8 : rsvd_65d8 / rsvd_65d8
    uint32_t mcodTableRow35Col7Dw[5];                                       // 0x65E0 : MCOD_table_row35_col7_dw0 / MCOD_table_row35_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow35Col7Dw5;                           // 0x65F4 : MCOD_table_row35_col7_dw5 / MCOD_table_row35_col7_dw5
    uint8_t rsvd65f8[8];                                                    // 0x65F8 : rsvd_65f8 / rsvd_65f8
    uint32_t mcodTableRow36Col0Dw[5];                                       // 0x6600 : MCOD_table_row36_col0_dw0 / MCOD_table_row36_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col0Dw5;                           // 0x6614 : MCOD_table_row36_col0_dw5 / MCOD_table_row36_col0_dw5
    uint8_t rsvd6618[8];                                                    // 0x6618 : rsvd_6618 / rsvd_6618
    uint32_t mcodTableRow36Col1Dw[5];                                       // 0x6620 : MCOD_table_row36_col1_dw0 / MCOD_table_row36_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col1Dw5;                           // 0x6634 : MCOD_table_row36_col1_dw5 / MCOD_table_row36_col1_dw5
    uint8_t rsvd6638[8];                                                    // 0x6638 : rsvd_6638 / rsvd_6638
    uint32_t mcodTableRow36Col2Dw[5];                                       // 0x6640 : MCOD_table_row36_col2_dw0 / MCOD_table_row36_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col2Dw5;                           // 0x6654 : MCOD_table_row36_col2_dw5 / MCOD_table_row36_col2_dw5
    uint8_t rsvd6658[8];                                                    // 0x6658 : rsvd_6658 / rsvd_6658
    uint32_t mcodTableRow36Col3Dw[5];                                       // 0x6660 : MCOD_table_row36_col3_dw0 / MCOD_table_row36_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col3Dw5;                           // 0x6674 : MCOD_table_row36_col3_dw5 / MCOD_table_row36_col3_dw5
    uint8_t rsvd6678[8];                                                    // 0x6678 : rsvd_6678 / rsvd_6678
    uint32_t mcodTableRow36Col4Dw[5];                                       // 0x6680 : MCOD_table_row36_col4_dw0 / MCOD_table_row36_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col4Dw5;                           // 0x6694 : MCOD_table_row36_col4_dw5 / MCOD_table_row36_col4_dw5
    uint8_t rsvd6698[8];                                                    // 0x6698 : rsvd_6698 / rsvd_6698
    uint32_t mcodTableRow36Col5Dw[5];                                       // 0x66A0 : MCOD_table_row36_col5_dw0 / MCOD_table_row36_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col5Dw5;                           // 0x66B4 : MCOD_table_row36_col5_dw5 / MCOD_table_row36_col5_dw5
    uint8_t rsvd66b8[8];                                                    // 0x66B8 : rsvd_66b8 / rsvd_66b8
    uint32_t mcodTableRow36Col6Dw[5];                                       // 0x66C0 : MCOD_table_row36_col6_dw0 / MCOD_table_row36_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col6Dw5;                           // 0x66D4 : MCOD_table_row36_col6_dw5 / MCOD_table_row36_col6_dw5
    uint8_t rsvd66d8[8];                                                    // 0x66D8 : rsvd_66d8 / rsvd_66d8
    uint32_t mcodTableRow36Col7Dw[5];                                       // 0x66E0 : MCOD_table_row36_col7_dw0 / MCOD_table_row36_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow36Col7Dw5;                           // 0x66F4 : MCOD_table_row36_col7_dw5 / MCOD_table_row36_col7_dw5
    uint8_t rsvd66f8[8];                                                    // 0x66F8 : rsvd_66f8 / rsvd_66f8
    uint32_t mcodTableRow37Col0Dw[5];                                       // 0x6700 : MCOD_table_row37_col0_dw0 / MCOD_table_row37_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col0Dw5;                           // 0x6714 : MCOD_table_row37_col0_dw5 / MCOD_table_row37_col0_dw5
    uint8_t rsvd6718[8];                                                    // 0x6718 : rsvd_6718 / rsvd_6718
    uint32_t mcodTableRow37Col1Dw[5];                                       // 0x6720 : MCOD_table_row37_col1_dw0 / MCOD_table_row37_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col1Dw5;                           // 0x6734 : MCOD_table_row37_col1_dw5 / MCOD_table_row37_col1_dw5
    uint8_t rsvd6738[8];                                                    // 0x6738 : rsvd_6738 / rsvd_6738
    uint32_t mcodTableRow37Col2Dw[5];                                       // 0x6740 : MCOD_table_row37_col2_dw0 / MCOD_table_row37_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col2Dw5;                           // 0x6754 : MCOD_table_row37_col2_dw5 / MCOD_table_row37_col2_dw5
    uint8_t rsvd6758[8];                                                    // 0x6758 : rsvd_6758 / rsvd_6758
    uint32_t mcodTableRow37Col3Dw[5];                                       // 0x6760 : MCOD_table_row37_col3_dw0 / MCOD_table_row37_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col3Dw5;                           // 0x6774 : MCOD_table_row37_col3_dw5 / MCOD_table_row37_col3_dw5
    uint8_t rsvd6778[8];                                                    // 0x6778 : rsvd_6778 / rsvd_6778
    uint32_t mcodTableRow37Col4Dw[5];                                       // 0x6780 : MCOD_table_row37_col4_dw0 / MCOD_table_row37_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col4Dw5;                           // 0x6794 : MCOD_table_row37_col4_dw5 / MCOD_table_row37_col4_dw5
    uint8_t rsvd6798[8];                                                    // 0x6798 : rsvd_6798 / rsvd_6798
    uint32_t mcodTableRow37Col5Dw[5];                                       // 0x67A0 : MCOD_table_row37_col5_dw0 / MCOD_table_row37_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col5Dw5;                           // 0x67B4 : MCOD_table_row37_col5_dw5 / MCOD_table_row37_col5_dw5
    uint8_t rsvd67b8[8];                                                    // 0x67B8 : rsvd_67b8 / rsvd_67b8
    uint32_t mcodTableRow37Col6Dw[5];                                       // 0x67C0 : MCOD_table_row37_col6_dw0 / MCOD_table_row37_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col6Dw5;                           // 0x67D4 : MCOD_table_row37_col6_dw5 / MCOD_table_row37_col6_dw5
    uint8_t rsvd67d8[8];                                                    // 0x67D8 : rsvd_67d8 / rsvd_67d8
    uint32_t mcodTableRow37Col7Dw[5];                                       // 0x67E0 : MCOD_table_row37_col7_dw0 / MCOD_table_row37_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow37Col7Dw5;                           // 0x67F4 : MCOD_table_row37_col7_dw5 / MCOD_table_row37_col7_dw5
    uint8_t rsvd67f8[8];                                                    // 0x67F8 : rsvd_67f8 / rsvd_67f8
    uint32_t mcodTableRow38Col0Dw[5];                                       // 0x6800 : MCOD_table_row38_col0_dw0 / MCOD_table_row38_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col0Dw5;                           // 0x6814 : MCOD_table_row38_col0_dw5 / MCOD_table_row38_col0_dw5
    uint8_t rsvd6818[8];                                                    // 0x6818 : rsvd_6818 / rsvd_6818
    uint32_t mcodTableRow38Col1Dw[5];                                       // 0x6820 : MCOD_table_row38_col1_dw0 / MCOD_table_row38_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col1Dw5;                           // 0x6834 : MCOD_table_row38_col1_dw5 / MCOD_table_row38_col1_dw5
    uint8_t rsvd6838[8];                                                    // 0x6838 : rsvd_6838 / rsvd_6838
    uint32_t mcodTableRow38Col2Dw[5];                                       // 0x6840 : MCOD_table_row38_col2_dw0 / MCOD_table_row38_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col2Dw5;                           // 0x6854 : MCOD_table_row38_col2_dw5 / MCOD_table_row38_col2_dw5
    uint8_t rsvd6858[8];                                                    // 0x6858 : rsvd_6858 / rsvd_6858
    uint32_t mcodTableRow38Col3Dw[5];                                       // 0x6860 : MCOD_table_row38_col3_dw0 / MCOD_table_row38_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col3Dw5;                           // 0x6874 : MCOD_table_row38_col3_dw5 / MCOD_table_row38_col3_dw5
    uint8_t rsvd6878[8];                                                    // 0x6878 : rsvd_6878 / rsvd_6878
    uint32_t mcodTableRow38Col4Dw[5];                                       // 0x6880 : MCOD_table_row38_col4_dw0 / MCOD_table_row38_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col4Dw5;                           // 0x6894 : MCOD_table_row38_col4_dw5 / MCOD_table_row38_col4_dw5
    uint8_t rsvd6898[8];                                                    // 0x6898 : rsvd_6898 / rsvd_6898
    uint32_t mcodTableRow38Col5Dw[5];                                       // 0x68A0 : MCOD_table_row38_col5_dw0 / MCOD_table_row38_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col5Dw5;                           // 0x68B4 : MCOD_table_row38_col5_dw5 / MCOD_table_row38_col5_dw5
    uint8_t rsvd68b8[8];                                                    // 0x68B8 : rsvd_68b8 / rsvd_68b8
    uint32_t mcodTableRow38Col6Dw[5];                                       // 0x68C0 : MCOD_table_row38_col6_dw0 / MCOD_table_row38_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col6Dw5;                           // 0x68D4 : MCOD_table_row38_col6_dw5 / MCOD_table_row38_col6_dw5
    uint8_t rsvd68d8[8];                                                    // 0x68D8 : rsvd_68d8 / rsvd_68d8
    uint32_t mcodTableRow38Col7Dw[5];                                       // 0x68E0 : MCOD_table_row38_col7_dw0 / MCOD_table_row38_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow38Col7Dw5;                           // 0x68F4 : MCOD_table_row38_col7_dw5 / MCOD_table_row38_col7_dw5
    uint8_t rsvd68f8[8];                                                    // 0x68F8 : rsvd_68f8 / rsvd_68f8
    uint32_t mcodTableRow39Col0Dw[5];                                       // 0x6900 : MCOD_table_row39_col0_dw0 / MCOD_table_row39_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col0Dw5;                           // 0x6914 : MCOD_table_row39_col0_dw5 / MCOD_table_row39_col0_dw5
    uint8_t rsvd6918[8];                                                    // 0x6918 : rsvd_6918 / rsvd_6918
    uint32_t mcodTableRow39Col1Dw[5];                                       // 0x6920 : MCOD_table_row39_col1_dw0 / MCOD_table_row39_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col1Dw5;                           // 0x6934 : MCOD_table_row39_col1_dw5 / MCOD_table_row39_col1_dw5
    uint8_t rsvd6938[8];                                                    // 0x6938 : rsvd_6938 / rsvd_6938
    uint32_t mcodTableRow39Col2Dw[5];                                       // 0x6940 : MCOD_table_row39_col2_dw0 / MCOD_table_row39_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col2Dw5;                           // 0x6954 : MCOD_table_row39_col2_dw5 / MCOD_table_row39_col2_dw5
    uint8_t rsvd6958[8];                                                    // 0x6958 : rsvd_6958 / rsvd_6958
    uint32_t mcodTableRow39Col3Dw[5];                                       // 0x6960 : MCOD_table_row39_col3_dw0 / MCOD_table_row39_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col3Dw5;                           // 0x6974 : MCOD_table_row39_col3_dw5 / MCOD_table_row39_col3_dw5
    uint8_t rsvd6978[8];                                                    // 0x6978 : rsvd_6978 / rsvd_6978
    uint32_t mcodTableRow39Col4Dw[5];                                       // 0x6980 : MCOD_table_row39_col4_dw0 / MCOD_table_row39_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col4Dw5;                           // 0x6994 : MCOD_table_row39_col4_dw5 / MCOD_table_row39_col4_dw5
    uint8_t rsvd6998[8];                                                    // 0x6998 : rsvd_6998 / rsvd_6998
    uint32_t mcodTableRow39Col5Dw[5];                                       // 0x69A0 : MCOD_table_row39_col5_dw0 / MCOD_table_row39_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col5Dw5;                           // 0x69B4 : MCOD_table_row39_col5_dw5 / MCOD_table_row39_col5_dw5
    uint8_t rsvd69b8[8];                                                    // 0x69B8 : rsvd_69b8 / rsvd_69b8
    uint32_t mcodTableRow39Col6Dw[5];                                       // 0x69C0 : MCOD_table_row39_col6_dw0 / MCOD_table_row39_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col6Dw5;                           // 0x69D4 : MCOD_table_row39_col6_dw5 / MCOD_table_row39_col6_dw5
    uint8_t rsvd69d8[8];                                                    // 0x69D8 : rsvd_69d8 / rsvd_69d8
    uint32_t mcodTableRow39Col7Dw[5];                                       // 0x69E0 : MCOD_table_row39_col7_dw0 / MCOD_table_row39_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow39Col7Dw5;                           // 0x69F4 : MCOD_table_row39_col7_dw5 / MCOD_table_row39_col7_dw5
    uint8_t rsvd69f8[8];                                                    // 0x69F8 : rsvd_69f8 / rsvd_69f8
    uint32_t mcodTableRow3aCol0Dw[5];                                       // 0x6A00 : MCOD_table_row3a_col0_dw0 / MCOD_table_row3a_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol0Dw5;                          // 0x6A14 : MCOD_table_row3a_col0_dw5 / MCOD_table_row3a_col0_dw5
    uint8_t rsvd6a18[8];                                                    // 0x6A18 : rsvd_6a18 / rsvd_6a18
    uint32_t mcodTableRow3aCol1Dw[5];                                       // 0x6A20 : MCOD_table_row3a_col1_dw0 / MCOD_table_row3a_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol1Dw5;                          // 0x6A34 : MCOD_table_row3a_col1_dw5 / MCOD_table_row3a_col1_dw5
    uint8_t rsvd6a38[8];                                                    // 0x6A38 : rsvd_6a38 / rsvd_6a38
    uint32_t mcodTableRow3aCol2Dw[5];                                       // 0x6A40 : MCOD_table_row3a_col2_dw0 / MCOD_table_row3a_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol2Dw5;                          // 0x6A54 : MCOD_table_row3a_col2_dw5 / MCOD_table_row3a_col2_dw5
    uint8_t rsvd6a58[8];                                                    // 0x6A58 : rsvd_6a58 / rsvd_6a58
    uint32_t mcodTableRow3aCol3Dw[5];                                       // 0x6A60 : MCOD_table_row3a_col3_dw0 / MCOD_table_row3a_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol3Dw5;                          // 0x6A74 : MCOD_table_row3a_col3_dw5 / MCOD_table_row3a_col3_dw5
    uint8_t rsvd6a78[8];                                                    // 0x6A78 : rsvd_6a78 / rsvd_6a78
    uint32_t mcodTableRow3aCol4Dw[5];                                       // 0x6A80 : MCOD_table_row3a_col4_dw0 / MCOD_table_row3a_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol4Dw5;                          // 0x6A94 : MCOD_table_row3a_col4_dw5 / MCOD_table_row3a_col4_dw5
    uint8_t rsvd6a98[8];                                                    // 0x6A98 : rsvd_6a98 / rsvd_6a98
    uint32_t mcodTableRow3aCol5Dw[5];                                       // 0x6AA0 : MCOD_table_row3a_col5_dw0 / MCOD_table_row3a_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol5Dw5;                          // 0x6AB4 : MCOD_table_row3a_col5_dw5 / MCOD_table_row3a_col5_dw5
    uint8_t rsvd6ab8[8];                                                    // 0x6AB8 : rsvd_6ab8 / rsvd_6ab8
    uint32_t mcodTableRow3aCol6Dw[5];                                       // 0x6AC0 : MCOD_table_row3a_col6_dw0 / MCOD_table_row3a_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol6Dw5;                          // 0x6AD4 : MCOD_table_row3a_col6_dw5 / MCOD_table_row3a_col6_dw5
    uint8_t rsvd6ad8[8];                                                    // 0x6AD8 : rsvd_6ad8 / rsvd_6ad8
    uint32_t mcodTableRow3aCol7Dw[5];                                       // 0x6AE0 : MCOD_table_row3a_col7_dw0 / MCOD_table_row3a_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow3aCol7Dw5;                          // 0x6AF4 : MCOD_table_row3a_col7_dw5 / MCOD_table_row3a_col7_dw5
    uint8_t rsvd6af8[8];                                                    // 0x6AF8 : rsvd_6af8 / rsvd_6af8
    uint32_t mcodTableRow3bCol0Dw[5];                                       // 0x6B00 : MCOD_table_row3b_col0_dw0 / MCOD_table_row3b_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol0Dw5;                          // 0x6B14 : MCOD_table_row3b_col0_dw5 / MCOD_table_row3b_col0_dw5
    uint8_t rsvd6b18[8];                                                    // 0x6B18 : rsvd_6b18 / rsvd_6b18
    uint32_t mcodTableRow3bCol1Dw[5];                                       // 0x6B20 : MCOD_table_row3b_col1_dw0 / MCOD_table_row3b_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol1Dw5;                          // 0x6B34 : MCOD_table_row3b_col1_dw5 / MCOD_table_row3b_col1_dw5
    uint8_t rsvd6b38[8];                                                    // 0x6B38 : rsvd_6b38 / rsvd_6b38
    uint32_t mcodTableRow3bCol2Dw[5];                                       // 0x6B40 : MCOD_table_row3b_col2_dw0 / MCOD_table_row3b_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol2Dw5;                          // 0x6B54 : MCOD_table_row3b_col2_dw5 / MCOD_table_row3b_col2_dw5
    uint8_t rsvd6b58[8];                                                    // 0x6B58 : rsvd_6b58 / rsvd_6b58
    uint32_t mcodTableRow3bCol3Dw[5];                                       // 0x6B60 : MCOD_table_row3b_col3_dw0 / MCOD_table_row3b_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol3Dw5;                          // 0x6B74 : MCOD_table_row3b_col3_dw5 / MCOD_table_row3b_col3_dw5
    uint8_t rsvd6b78[8];                                                    // 0x6B78 : rsvd_6b78 / rsvd_6b78
    uint32_t mcodTableRow3bCol4Dw[5];                                       // 0x6B80 : MCOD_table_row3b_col4_dw0 / MCOD_table_row3b_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol4Dw5;                          // 0x6B94 : MCOD_table_row3b_col4_dw5 / MCOD_table_row3b_col4_dw5
    uint8_t rsvd6b98[8];                                                    // 0x6B98 : rsvd_6b98 / rsvd_6b98
    uint32_t mcodTableRow3bCol5Dw[5];                                       // 0x6BA0 : MCOD_table_row3b_col5_dw0 / MCOD_table_row3b_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol5Dw5;                          // 0x6BB4 : MCOD_table_row3b_col5_dw5 / MCOD_table_row3b_col5_dw5
    uint8_t rsvd6bb8[8];                                                    // 0x6BB8 : rsvd_6bb8 / rsvd_6bb8
    uint32_t mcodTableRow3bCol6Dw[5];                                       // 0x6BC0 : MCOD_table_row3b_col6_dw0 / MCOD_table_row3b_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol6Dw5;                          // 0x6BD4 : MCOD_table_row3b_col6_dw5 / MCOD_table_row3b_col6_dw5
    uint8_t rsvd6bd8[8];                                                    // 0x6BD8 : rsvd_6bd8 / rsvd_6bd8
    uint32_t mcodTableRow3bCol7Dw[5];                                       // 0x6BE0 : MCOD_table_row3b_col7_dw0 / MCOD_table_row3b_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow3bCol7Dw5;                          // 0x6BF4 : MCOD_table_row3b_col7_dw5 / MCOD_table_row3b_col7_dw5
    uint8_t rsvd6bf8[8];                                                    // 0x6BF8 : rsvd_6bf8 / rsvd_6bf8
    uint32_t mcodTableRow3cCol0Dw[5];                                       // 0x6C00 : MCOD_table_row3c_col0_dw0 / MCOD_table_row3c_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol0Dw5;                          // 0x6C14 : MCOD_table_row3c_col0_dw5 / MCOD_table_row3c_col0_dw5
    uint8_t rsvd6c18[8];                                                    // 0x6C18 : rsvd_6c18 / rsvd_6c18
    uint32_t mcodTableRow3cCol1Dw[5];                                       // 0x6C20 : MCOD_table_row3c_col1_dw0 / MCOD_table_row3c_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol1Dw5;                          // 0x6C34 : MCOD_table_row3c_col1_dw5 / MCOD_table_row3c_col1_dw5
    uint8_t rsvd6c38[8];                                                    // 0x6C38 : rsvd_6c38 / rsvd_6c38
    uint32_t mcodTableRow3cCol2Dw[5];                                       // 0x6C40 : MCOD_table_row3c_col2_dw0 / MCOD_table_row3c_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol2Dw5;                          // 0x6C54 : MCOD_table_row3c_col2_dw5 / MCOD_table_row3c_col2_dw5
    uint8_t rsvd6c58[8];                                                    // 0x6C58 : rsvd_6c58 / rsvd_6c58
    uint32_t mcodTableRow3cCol3Dw[5];                                       // 0x6C60 : MCOD_table_row3c_col3_dw0 / MCOD_table_row3c_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol3Dw5;                          // 0x6C74 : MCOD_table_row3c_col3_dw5 / MCOD_table_row3c_col3_dw5
    uint8_t rsvd6c78[8];                                                    // 0x6C78 : rsvd_6c78 / rsvd_6c78
    uint32_t mcodTableRow3cCol4Dw[5];                                       // 0x6C80 : MCOD_table_row3c_col4_dw0 / MCOD_table_row3c_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol4Dw5;                          // 0x6C94 : MCOD_table_row3c_col4_dw5 / MCOD_table_row3c_col4_dw5
    uint8_t rsvd6c98[8];                                                    // 0x6C98 : rsvd_6c98 / rsvd_6c98
    uint32_t mcodTableRow3cCol5Dw[5];                                       // 0x6CA0 : MCOD_table_row3c_col5_dw0 / MCOD_table_row3c_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol5Dw5;                          // 0x6CB4 : MCOD_table_row3c_col5_dw5 / MCOD_table_row3c_col5_dw5
    uint8_t rsvd6cb8[8];                                                    // 0x6CB8 : rsvd_6cb8 / rsvd_6cb8
    uint32_t mcodTableRow3cCol6Dw[5];                                       // 0x6CC0 : MCOD_table_row3c_col6_dw0 / MCOD_table_row3c_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol6Dw5;                          // 0x6CD4 : MCOD_table_row3c_col6_dw5 / MCOD_table_row3c_col6_dw5
    uint8_t rsvd6cd8[8];                                                    // 0x6CD8 : rsvd_6cd8 / rsvd_6cd8
    uint32_t mcodTableRow3cCol7Dw[5];                                       // 0x6CE0 : MCOD_table_row3c_col7_dw0 / MCOD_table_row3c_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow3cCol7Dw5;                          // 0x6CF4 : MCOD_table_row3c_col7_dw5 / MCOD_table_row3c_col7_dw5
    uint8_t rsvd6cf8[8];                                                    // 0x6CF8 : rsvd_6cf8 / rsvd_6cf8
    uint32_t mcodTableRow3dCol0Dw[5];                                       // 0x6D00 : MCOD_table_row3d_col0_dw0 / MCOD_table_row3d_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol0Dw5;                          // 0x6D14 : MCOD_table_row3d_col0_dw5 / MCOD_table_row3d_col0_dw5
    uint8_t rsvd6d18[8];                                                    // 0x6D18 : rsvd_6d18 / rsvd_6d18
    uint32_t mcodTableRow3dCol1Dw[5];                                       // 0x6D20 : MCOD_table_row3d_col1_dw0 / MCOD_table_row3d_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol1Dw5;                          // 0x6D34 : MCOD_table_row3d_col1_dw5 / MCOD_table_row3d_col1_dw5
    uint8_t rsvd6d38[8];                                                    // 0x6D38 : rsvd_6d38 / rsvd_6d38
    uint32_t mcodTableRow3dCol2Dw[5];                                       // 0x6D40 : MCOD_table_row3d_col2_dw0 / MCOD_table_row3d_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol2Dw5;                          // 0x6D54 : MCOD_table_row3d_col2_dw5 / MCOD_table_row3d_col2_dw5
    uint8_t rsvd6d58[8];                                                    // 0x6D58 : rsvd_6d58 / rsvd_6d58
    uint32_t mcodTableRow3dCol3Dw[5];                                       // 0x6D60 : MCOD_table_row3d_col3_dw0 / MCOD_table_row3d_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol3Dw5;                          // 0x6D74 : MCOD_table_row3d_col3_dw5 / MCOD_table_row3d_col3_dw5
    uint8_t rsvd6d78[8];                                                    // 0x6D78 : rsvd_6d78 / rsvd_6d78
    uint32_t mcodTableRow3dCol4Dw[5];                                       // 0x6D80 : MCOD_table_row3d_col4_dw0 / MCOD_table_row3d_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol4Dw5;                          // 0x6D94 : MCOD_table_row3d_col4_dw5 / MCOD_table_row3d_col4_dw5
    uint8_t rsvd6d98[8];                                                    // 0x6D98 : rsvd_6d98 / rsvd_6d98
    uint32_t mcodTableRow3dCol5Dw[5];                                       // 0x6DA0 : MCOD_table_row3d_col5_dw0 / MCOD_table_row3d_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol5Dw5;                          // 0x6DB4 : MCOD_table_row3d_col5_dw5 / MCOD_table_row3d_col5_dw5
    uint8_t rsvd6db8[8];                                                    // 0x6DB8 : rsvd_6db8 / rsvd_6db8
    uint32_t mcodTableRow3dCol6Dw[5];                                       // 0x6DC0 : MCOD_table_row3d_col6_dw0 / MCOD_table_row3d_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol6Dw5;                          // 0x6DD4 : MCOD_table_row3d_col6_dw5 / MCOD_table_row3d_col6_dw5
    uint8_t rsvd6dd8[8];                                                    // 0x6DD8 : rsvd_6dd8 / rsvd_6dd8
    uint32_t mcodTableRow3dCol7Dw[5];                                       // 0x6DE0 : MCOD_table_row3d_col7_dw0 / MCOD_table_row3d_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow3dCol7Dw5;                          // 0x6DF4 : MCOD_table_row3d_col7_dw5 / MCOD_table_row3d_col7_dw5
    uint8_t rsvd6df8[8];                                                    // 0x6DF8 : rsvd_6df8 / rsvd_6df8
    uint32_t mcodTableRow3eCol0Dw[5];                                       // 0x6E00 : MCOD_table_row3e_col0_dw0 / MCOD_table_row3e_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol0Dw5;                          // 0x6E14 : MCOD_table_row3e_col0_dw5 / MCOD_table_row3e_col0_dw5
    uint8_t rsvd6e18[8];                                                    // 0x6E18 : rsvd_6e18 / rsvd_6e18
    uint32_t mcodTableRow3eCol1Dw[5];                                       // 0x6E20 : MCOD_table_row3e_col1_dw0 / MCOD_table_row3e_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol1Dw5;                          // 0x6E34 : MCOD_table_row3e_col1_dw5 / MCOD_table_row3e_col1_dw5
    uint8_t rsvd6e38[8];                                                    // 0x6E38 : rsvd_6e38 / rsvd_6e38
    uint32_t mcodTableRow3eCol2Dw[5];                                       // 0x6E40 : MCOD_table_row3e_col2_dw0 / MCOD_table_row3e_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol2Dw5;                          // 0x6E54 : MCOD_table_row3e_col2_dw5 / MCOD_table_row3e_col2_dw5
    uint8_t rsvd6e58[8];                                                    // 0x6E58 : rsvd_6e58 / rsvd_6e58
    uint32_t mcodTableRow3eCol3Dw[5];                                       // 0x6E60 : MCOD_table_row3e_col3_dw0 / MCOD_table_row3e_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol3Dw5;                          // 0x6E74 : MCOD_table_row3e_col3_dw5 / MCOD_table_row3e_col3_dw5
    uint8_t rsvd6e78[8];                                                    // 0x6E78 : rsvd_6e78 / rsvd_6e78
    uint32_t mcodTableRow3eCol4Dw[5];                                       // 0x6E80 : MCOD_table_row3e_col4_dw0 / MCOD_table_row3e_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol4Dw5;                          // 0x6E94 : MCOD_table_row3e_col4_dw5 / MCOD_table_row3e_col4_dw5
    uint8_t rsvd6e98[8];                                                    // 0x6E98 : rsvd_6e98 / rsvd_6e98
    uint32_t mcodTableRow3eCol5Dw[5];                                       // 0x6EA0 : MCOD_table_row3e_col5_dw0 / MCOD_table_row3e_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol5Dw5;                          // 0x6EB4 : MCOD_table_row3e_col5_dw5 / MCOD_table_row3e_col5_dw5
    uint8_t rsvd6eb8[8];                                                    // 0x6EB8 : rsvd_6eb8 / rsvd_6eb8
    uint32_t mcodTableRow3eCol6Dw[5];                                       // 0x6EC0 : MCOD_table_row3e_col6_dw0 / MCOD_table_row3e_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol6Dw5;                          // 0x6ED4 : MCOD_table_row3e_col6_dw5 / MCOD_table_row3e_col6_dw5
    uint8_t rsvd6ed8[8];                                                    // 0x6ED8 : rsvd_6ed8 / rsvd_6ed8
    uint32_t mcodTableRow3eCol7Dw[5];                                       // 0x6EE0 : MCOD_table_row3e_col7_dw0 / MCOD_table_row3e_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow3eCol7Dw5;                          // 0x6EF4 : MCOD_table_row3e_col7_dw5 / MCOD_table_row3e_col7_dw5
    uint8_t rsvd6ef8[8];                                                    // 0x6EF8 : rsvd_6ef8 / rsvd_6ef8
    uint32_t mcodTableRow3fCol0Dw[5];                                       // 0x6F00 : MCOD_table_row3f_col0_dw0 / MCOD_table_row3f_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol0Dw5;                          // 0x6F14 : MCOD_table_row3f_col0_dw5 / MCOD_table_row3f_col0_dw5
    uint8_t rsvd6f18[8];                                                    // 0x6F18 : rsvd_6f18 / rsvd_6f18
    uint32_t mcodTableRow3fCol1Dw[5];                                       // 0x6F20 : MCOD_table_row3f_col1_dw0 / MCOD_table_row3f_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol1Dw5;                          // 0x6F34 : MCOD_table_row3f_col1_dw5 / MCOD_table_row3f_col1_dw5
    uint8_t rsvd6f38[8];                                                    // 0x6F38 : rsvd_6f38 / rsvd_6f38
    uint32_t mcodTableRow3fCol2Dw[5];                                       // 0x6F40 : MCOD_table_row3f_col2_dw0 / MCOD_table_row3f_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol2Dw5;                          // 0x6F54 : MCOD_table_row3f_col2_dw5 / MCOD_table_row3f_col2_dw5
    uint8_t rsvd6f58[8];                                                    // 0x6F58 : rsvd_6f58 / rsvd_6f58
    uint32_t mcodTableRow3fCol3Dw[5];                                       // 0x6F60 : MCOD_table_row3f_col3_dw0 / MCOD_table_row3f_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol3Dw5;                          // 0x6F74 : MCOD_table_row3f_col3_dw5 / MCOD_table_row3f_col3_dw5
    uint8_t rsvd6f78[8];                                                    // 0x6F78 : rsvd_6f78 / rsvd_6f78
    uint32_t mcodTableRow3fCol4Dw[5];                                       // 0x6F80 : MCOD_table_row3f_col4_dw0 / MCOD_table_row3f_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol4Dw5;                          // 0x6F94 : MCOD_table_row3f_col4_dw5 / MCOD_table_row3f_col4_dw5
    uint8_t rsvd6f98[8];                                                    // 0x6F98 : rsvd_6f98 / rsvd_6f98
    uint32_t mcodTableRow3fCol5Dw[5];                                       // 0x6FA0 : MCOD_table_row3f_col5_dw0 / MCOD_table_row3f_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol5Dw5;                          // 0x6FB4 : MCOD_table_row3f_col5_dw5 / MCOD_table_row3f_col5_dw5
    uint8_t rsvd6fb8[8];                                                    // 0x6FB8 : rsvd_6fb8 / rsvd_6fb8
    uint32_t mcodTableRow3fCol6Dw[5];                                       // 0x6FC0 : MCOD_table_row3f_col6_dw0 / MCOD_table_row3f_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol6Dw5;                          // 0x6FD4 : MCOD_table_row3f_col6_dw5 / MCOD_table_row3f_col6_dw5
    uint8_t rsvd6fd8[8];                                                    // 0x6FD8 : rsvd_6fd8 / rsvd_6fd8
    uint32_t mcodTableRow3fCol7Dw[5];                                       // 0x6FE0 : MCOD_table_row3f_col7_dw0 / MCOD_table_row3f_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow3fCol7Dw5;                          // 0x6FF4 : MCOD_table_row3f_col7_dw5 / MCOD_table_row3f_col7_dw5
    uint8_t rsvd6ff8[8];                                                    // 0x6FF8 : rsvd_6ff8 / rsvd_6ff8
    uint32_t mcodTableRow40Col0Dw[5];                                       // 0x7000 : MCOD_table_row40_col0_dw0 / MCOD_table_row40_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col0Dw5;                           // 0x7014 : MCOD_table_row40_col0_dw5 / MCOD_table_row40_col0_dw5
    uint8_t rsvd7018[8];                                                    // 0x7018 : rsvd_7018 / rsvd_7018
    uint32_t mcodTableRow40Col1Dw[5];                                       // 0x7020 : MCOD_table_row40_col1_dw0 / MCOD_table_row40_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col1Dw5;                           // 0x7034 : MCOD_table_row40_col1_dw5 / MCOD_table_row40_col1_dw5
    uint8_t rsvd7038[8];                                                    // 0x7038 : rsvd_7038 / rsvd_7038
    uint32_t mcodTableRow40Col2Dw[5];                                       // 0x7040 : MCOD_table_row40_col2_dw0 / MCOD_table_row40_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col2Dw5;                           // 0x7054 : MCOD_table_row40_col2_dw5 / MCOD_table_row40_col2_dw5
    uint8_t rsvd7058[8];                                                    // 0x7058 : rsvd_7058 / rsvd_7058
    uint32_t mcodTableRow40Col3Dw[5];                                       // 0x7060 : MCOD_table_row40_col3_dw0 / MCOD_table_row40_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col3Dw5;                           // 0x7074 : MCOD_table_row40_col3_dw5 / MCOD_table_row40_col3_dw5
    uint8_t rsvd7078[8];                                                    // 0x7078 : rsvd_7078 / rsvd_7078
    uint32_t mcodTableRow40Col4Dw[5];                                       // 0x7080 : MCOD_table_row40_col4_dw0 / MCOD_table_row40_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col4Dw5;                           // 0x7094 : MCOD_table_row40_col4_dw5 / MCOD_table_row40_col4_dw5
    uint8_t rsvd7098[8];                                                    // 0x7098 : rsvd_7098 / rsvd_7098
    uint32_t mcodTableRow40Col5Dw[5];                                       // 0x70A0 : MCOD_table_row40_col5_dw0 / MCOD_table_row40_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col5Dw5;                           // 0x70B4 : MCOD_table_row40_col5_dw5 / MCOD_table_row40_col5_dw5
    uint8_t rsvd70b8[8];                                                    // 0x70B8 : rsvd_70b8 / rsvd_70b8
    uint32_t mcodTableRow40Col6Dw[5];                                       // 0x70C0 : MCOD_table_row40_col6_dw0 / MCOD_table_row40_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col6Dw5;                           // 0x70D4 : MCOD_table_row40_col6_dw5 / MCOD_table_row40_col6_dw5
    uint8_t rsvd70d8[8];                                                    // 0x70D8 : rsvd_70d8 / rsvd_70d8
    uint32_t mcodTableRow40Col7Dw[5];                                       // 0x70E0 : MCOD_table_row40_col7_dw0 / MCOD_table_row40_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow40Col7Dw5;                           // 0x70F4 : MCOD_table_row40_col7_dw5 / MCOD_table_row40_col7_dw5
    uint8_t rsvd70f8[8];                                                    // 0x70F8 : rsvd_70f8 / rsvd_70f8
    uint32_t mcodTableRow41Col0Dw[5];                                       // 0x7100 : MCOD_table_row41_col0_dw0 / MCOD_table_row41_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col0Dw5;                           // 0x7114 : MCOD_table_row41_col0_dw5 / MCOD_table_row41_col0_dw5
    uint8_t rsvd7118[8];                                                    // 0x7118 : rsvd_7118 / rsvd_7118
    uint32_t mcodTableRow41Col1Dw[5];                                       // 0x7120 : MCOD_table_row41_col1_dw0 / MCOD_table_row41_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col1Dw5;                           // 0x7134 : MCOD_table_row41_col1_dw5 / MCOD_table_row41_col1_dw5
    uint8_t rsvd7138[8];                                                    // 0x7138 : rsvd_7138 / rsvd_7138
    uint32_t mcodTableRow41Col2Dw[5];                                       // 0x7140 : MCOD_table_row41_col2_dw0 / MCOD_table_row41_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col2Dw5;                           // 0x7154 : MCOD_table_row41_col2_dw5 / MCOD_table_row41_col2_dw5
    uint8_t rsvd7158[8];                                                    // 0x7158 : rsvd_7158 / rsvd_7158
    uint32_t mcodTableRow41Col3Dw[5];                                       // 0x7160 : MCOD_table_row41_col3_dw0 / MCOD_table_row41_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col3Dw5;                           // 0x7174 : MCOD_table_row41_col3_dw5 / MCOD_table_row41_col3_dw5
    uint8_t rsvd7178[8];                                                    // 0x7178 : rsvd_7178 / rsvd_7178
    uint32_t mcodTableRow41Col4Dw[5];                                       // 0x7180 : MCOD_table_row41_col4_dw0 / MCOD_table_row41_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col4Dw5;                           // 0x7194 : MCOD_table_row41_col4_dw5 / MCOD_table_row41_col4_dw5
    uint8_t rsvd7198[8];                                                    // 0x7198 : rsvd_7198 / rsvd_7198
    uint32_t mcodTableRow41Col5Dw[5];                                       // 0x71A0 : MCOD_table_row41_col5_dw0 / MCOD_table_row41_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col5Dw5;                           // 0x71B4 : MCOD_table_row41_col5_dw5 / MCOD_table_row41_col5_dw5
    uint8_t rsvd71b8[8];                                                    // 0x71B8 : rsvd_71b8 / rsvd_71b8
    uint32_t mcodTableRow41Col6Dw[5];                                       // 0x71C0 : MCOD_table_row41_col6_dw0 / MCOD_table_row41_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col6Dw5;                           // 0x71D4 : MCOD_table_row41_col6_dw5 / MCOD_table_row41_col6_dw5
    uint8_t rsvd71d8[8];                                                    // 0x71D8 : rsvd_71d8 / rsvd_71d8
    uint32_t mcodTableRow41Col7Dw[5];                                       // 0x71E0 : MCOD_table_row41_col7_dw0 / MCOD_table_row41_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow41Col7Dw5;                           // 0x71F4 : MCOD_table_row41_col7_dw5 / MCOD_table_row41_col7_dw5
    uint8_t rsvd71f8[8];                                                    // 0x71F8 : rsvd_71f8 / rsvd_71f8
    uint32_t mcodTableRow42Col0Dw[5];                                       // 0x7200 : MCOD_table_row42_col0_dw0 / MCOD_table_row42_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col0Dw5;                           // 0x7214 : MCOD_table_row42_col0_dw5 / MCOD_table_row42_col0_dw5
    uint8_t rsvd7218[8];                                                    // 0x7218 : rsvd_7218 / rsvd_7218
    uint32_t mcodTableRow42Col1Dw[5];                                       // 0x7220 : MCOD_table_row42_col1_dw0 / MCOD_table_row42_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col1Dw5;                           // 0x7234 : MCOD_table_row42_col1_dw5 / MCOD_table_row42_col1_dw5
    uint8_t rsvd7238[8];                                                    // 0x7238 : rsvd_7238 / rsvd_7238
    uint32_t mcodTableRow42Col2Dw[5];                                       // 0x7240 : MCOD_table_row42_col2_dw0 / MCOD_table_row42_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col2Dw5;                           // 0x7254 : MCOD_table_row42_col2_dw5 / MCOD_table_row42_col2_dw5
    uint8_t rsvd7258[8];                                                    // 0x7258 : rsvd_7258 / rsvd_7258
    uint32_t mcodTableRow42Col3Dw[5];                                       // 0x7260 : MCOD_table_row42_col3_dw0 / MCOD_table_row42_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col3Dw5;                           // 0x7274 : MCOD_table_row42_col3_dw5 / MCOD_table_row42_col3_dw5
    uint8_t rsvd7278[8];                                                    // 0x7278 : rsvd_7278 / rsvd_7278
    uint32_t mcodTableRow42Col4Dw[5];                                       // 0x7280 : MCOD_table_row42_col4_dw0 / MCOD_table_row42_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col4Dw5;                           // 0x7294 : MCOD_table_row42_col4_dw5 / MCOD_table_row42_col4_dw5
    uint8_t rsvd7298[8];                                                    // 0x7298 : rsvd_7298 / rsvd_7298
    uint32_t mcodTableRow42Col5Dw[5];                                       // 0x72A0 : MCOD_table_row42_col5_dw0 / MCOD_table_row42_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col5Dw5;                           // 0x72B4 : MCOD_table_row42_col5_dw5 / MCOD_table_row42_col5_dw5
    uint8_t rsvd72b8[8];                                                    // 0x72B8 : rsvd_72b8 / rsvd_72b8
    uint32_t mcodTableRow42Col6Dw[5];                                       // 0x72C0 : MCOD_table_row42_col6_dw0 / MCOD_table_row42_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col6Dw5;                           // 0x72D4 : MCOD_table_row42_col6_dw5 / MCOD_table_row42_col6_dw5
    uint8_t rsvd72d8[8];                                                    // 0x72D8 : rsvd_72d8 / rsvd_72d8
    uint32_t mcodTableRow42Col7Dw[5];                                       // 0x72E0 : MCOD_table_row42_col7_dw0 / MCOD_table_row42_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow42Col7Dw5;                           // 0x72F4 : MCOD_table_row42_col7_dw5 / MCOD_table_row42_col7_dw5
    uint8_t rsvd72f8[8];                                                    // 0x72F8 : rsvd_72f8 / rsvd_72f8
    uint32_t mcodTableRow43Col0Dw[5];                                       // 0x7300 : MCOD_table_row43_col0_dw0 / MCOD_table_row43_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col0Dw5;                           // 0x7314 : MCOD_table_row43_col0_dw5 / MCOD_table_row43_col0_dw5
    uint8_t rsvd7318[8];                                                    // 0x7318 : rsvd_7318 / rsvd_7318
    uint32_t mcodTableRow43Col1Dw[5];                                       // 0x7320 : MCOD_table_row43_col1_dw0 / MCOD_table_row43_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col1Dw5;                           // 0x7334 : MCOD_table_row43_col1_dw5 / MCOD_table_row43_col1_dw5
    uint8_t rsvd7338[8];                                                    // 0x7338 : rsvd_7338 / rsvd_7338
    uint32_t mcodTableRow43Col2Dw[5];                                       // 0x7340 : MCOD_table_row43_col2_dw0 / MCOD_table_row43_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col2Dw5;                           // 0x7354 : MCOD_table_row43_col2_dw5 / MCOD_table_row43_col2_dw5
    uint8_t rsvd7358[8];                                                    // 0x7358 : rsvd_7358 / rsvd_7358
    uint32_t mcodTableRow43Col3Dw[5];                                       // 0x7360 : MCOD_table_row43_col3_dw0 / MCOD_table_row43_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col3Dw5;                           // 0x7374 : MCOD_table_row43_col3_dw5 / MCOD_table_row43_col3_dw5
    uint8_t rsvd7378[8];                                                    // 0x7378 : rsvd_7378 / rsvd_7378
    uint32_t mcodTableRow43Col4Dw[5];                                       // 0x7380 : MCOD_table_row43_col4_dw0 / MCOD_table_row43_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col4Dw5;                           // 0x7394 : MCOD_table_row43_col4_dw5 / MCOD_table_row43_col4_dw5
    uint8_t rsvd7398[8];                                                    // 0x7398 : rsvd_7398 / rsvd_7398
    uint32_t mcodTableRow43Col5Dw[5];                                       // 0x73A0 : MCOD_table_row43_col5_dw0 / MCOD_table_row43_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col5Dw5;                           // 0x73B4 : MCOD_table_row43_col5_dw5 / MCOD_table_row43_col5_dw5
    uint8_t rsvd73b8[8];                                                    // 0x73B8 : rsvd_73b8 / rsvd_73b8
    uint32_t mcodTableRow43Col6Dw[5];                                       // 0x73C0 : MCOD_table_row43_col6_dw0 / MCOD_table_row43_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col6Dw5;                           // 0x73D4 : MCOD_table_row43_col6_dw5 / MCOD_table_row43_col6_dw5
    uint8_t rsvd73d8[8];                                                    // 0x73D8 : rsvd_73d8 / rsvd_73d8
    uint32_t mcodTableRow43Col7Dw[5];                                       // 0x73E0 : MCOD_table_row43_col7_dw0 / MCOD_table_row43_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow43Col7Dw5;                           // 0x73F4 : MCOD_table_row43_col7_dw5 / MCOD_table_row43_col7_dw5
    uint8_t rsvd73f8[8];                                                    // 0x73F8 : rsvd_73f8 / rsvd_73f8
    uint32_t mcodTableRow44Col0Dw[5];                                       // 0x7400 : MCOD_table_row44_col0_dw0 / MCOD_table_row44_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col0Dw5;                           // 0x7414 : MCOD_table_row44_col0_dw5 / MCOD_table_row44_col0_dw5
    uint8_t rsvd7418[8];                                                    // 0x7418 : rsvd_7418 / rsvd_7418
    uint32_t mcodTableRow44Col1Dw[5];                                       // 0x7420 : MCOD_table_row44_col1_dw0 / MCOD_table_row44_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col1Dw5;                           // 0x7434 : MCOD_table_row44_col1_dw5 / MCOD_table_row44_col1_dw5
    uint8_t rsvd7438[8];                                                    // 0x7438 : rsvd_7438 / rsvd_7438
    uint32_t mcodTableRow44Col2Dw[5];                                       // 0x7440 : MCOD_table_row44_col2_dw0 / MCOD_table_row44_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col2Dw5;                           // 0x7454 : MCOD_table_row44_col2_dw5 / MCOD_table_row44_col2_dw5
    uint8_t rsvd7458[8];                                                    // 0x7458 : rsvd_7458 / rsvd_7458
    uint32_t mcodTableRow44Col3Dw[5];                                       // 0x7460 : MCOD_table_row44_col3_dw0 / MCOD_table_row44_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col3Dw5;                           // 0x7474 : MCOD_table_row44_col3_dw5 / MCOD_table_row44_col3_dw5
    uint8_t rsvd7478[8];                                                    // 0x7478 : rsvd_7478 / rsvd_7478
    uint32_t mcodTableRow44Col4Dw[5];                                       // 0x7480 : MCOD_table_row44_col4_dw0 / MCOD_table_row44_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col4Dw5;                           // 0x7494 : MCOD_table_row44_col4_dw5 / MCOD_table_row44_col4_dw5
    uint8_t rsvd7498[8];                                                    // 0x7498 : rsvd_7498 / rsvd_7498
    uint32_t mcodTableRow44Col5Dw[5];                                       // 0x74A0 : MCOD_table_row44_col5_dw0 / MCOD_table_row44_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col5Dw5;                           // 0x74B4 : MCOD_table_row44_col5_dw5 / MCOD_table_row44_col5_dw5
    uint8_t rsvd74b8[8];                                                    // 0x74B8 : rsvd_74b8 / rsvd_74b8
    uint32_t mcodTableRow44Col6Dw[5];                                       // 0x74C0 : MCOD_table_row44_col6_dw0 / MCOD_table_row44_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col6Dw5;                           // 0x74D4 : MCOD_table_row44_col6_dw5 / MCOD_table_row44_col6_dw5
    uint8_t rsvd74d8[8];                                                    // 0x74D8 : rsvd_74d8 / rsvd_74d8
    uint32_t mcodTableRow44Col7Dw[5];                                       // 0x74E0 : MCOD_table_row44_col7_dw0 / MCOD_table_row44_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow44Col7Dw5;                           // 0x74F4 : MCOD_table_row44_col7_dw5 / MCOD_table_row44_col7_dw5
    uint8_t rsvd74f8[8];                                                    // 0x74F8 : rsvd_74f8 / rsvd_74f8
    uint32_t mcodTableRow45Col0Dw[5];                                       // 0x7500 : MCOD_table_row45_col0_dw0 / MCOD_table_row45_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col0Dw5;                           // 0x7514 : MCOD_table_row45_col0_dw5 / MCOD_table_row45_col0_dw5
    uint8_t rsvd7518[8];                                                    // 0x7518 : rsvd_7518 / rsvd_7518
    uint32_t mcodTableRow45Col1Dw[5];                                       // 0x7520 : MCOD_table_row45_col1_dw0 / MCOD_table_row45_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col1Dw5;                           // 0x7534 : MCOD_table_row45_col1_dw5 / MCOD_table_row45_col1_dw5
    uint8_t rsvd7538[8];                                                    // 0x7538 : rsvd_7538 / rsvd_7538
    uint32_t mcodTableRow45Col2Dw[5];                                       // 0x7540 : MCOD_table_row45_col2_dw0 / MCOD_table_row45_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col2Dw5;                           // 0x7554 : MCOD_table_row45_col2_dw5 / MCOD_table_row45_col2_dw5
    uint8_t rsvd7558[8];                                                    // 0x7558 : rsvd_7558 / rsvd_7558
    uint32_t mcodTableRow45Col3Dw[5];                                       // 0x7560 : MCOD_table_row45_col3_dw0 / MCOD_table_row45_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col3Dw5;                           // 0x7574 : MCOD_table_row45_col3_dw5 / MCOD_table_row45_col3_dw5
    uint8_t rsvd7578[8];                                                    // 0x7578 : rsvd_7578 / rsvd_7578
    uint32_t mcodTableRow45Col4Dw[5];                                       // 0x7580 : MCOD_table_row45_col4_dw0 / MCOD_table_row45_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col4Dw5;                           // 0x7594 : MCOD_table_row45_col4_dw5 / MCOD_table_row45_col4_dw5
    uint8_t rsvd7598[8];                                                    // 0x7598 : rsvd_7598 / rsvd_7598
    uint32_t mcodTableRow45Col5Dw[5];                                       // 0x75A0 : MCOD_table_row45_col5_dw0 / MCOD_table_row45_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col5Dw5;                           // 0x75B4 : MCOD_table_row45_col5_dw5 / MCOD_table_row45_col5_dw5
    uint8_t rsvd75b8[8];                                                    // 0x75B8 : rsvd_75b8 / rsvd_75b8
    uint32_t mcodTableRow45Col6Dw[5];                                       // 0x75C0 : MCOD_table_row45_col6_dw0 / MCOD_table_row45_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col6Dw5;                           // 0x75D4 : MCOD_table_row45_col6_dw5 / MCOD_table_row45_col6_dw5
    uint8_t rsvd75d8[8];                                                    // 0x75D8 : rsvd_75d8 / rsvd_75d8
    uint32_t mcodTableRow45Col7Dw[5];                                       // 0x75E0 : MCOD_table_row45_col7_dw0 / MCOD_table_row45_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow45Col7Dw5;                           // 0x75F4 : MCOD_table_row45_col7_dw5 / MCOD_table_row45_col7_dw5
    uint8_t rsvd75f8[8];                                                    // 0x75F8 : rsvd_75f8 / rsvd_75f8
    uint32_t mcodTableRow46Col0Dw[5];                                       // 0x7600 : MCOD_table_row46_col0_dw0 / MCOD_table_row46_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col0Dw5;                           // 0x7614 : MCOD_table_row46_col0_dw5 / MCOD_table_row46_col0_dw5
    uint8_t rsvd7618[8];                                                    // 0x7618 : rsvd_7618 / rsvd_7618
    uint32_t mcodTableRow46Col1Dw[5];                                       // 0x7620 : MCOD_table_row46_col1_dw0 / MCOD_table_row46_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col1Dw5;                           // 0x7634 : MCOD_table_row46_col1_dw5 / MCOD_table_row46_col1_dw5
    uint8_t rsvd7638[8];                                                    // 0x7638 : rsvd_7638 / rsvd_7638
    uint32_t mcodTableRow46Col2Dw[5];                                       // 0x7640 : MCOD_table_row46_col2_dw0 / MCOD_table_row46_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col2Dw5;                           // 0x7654 : MCOD_table_row46_col2_dw5 / MCOD_table_row46_col2_dw5
    uint8_t rsvd7658[8];                                                    // 0x7658 : rsvd_7658 / rsvd_7658
    uint32_t mcodTableRow46Col3Dw[5];                                       // 0x7660 : MCOD_table_row46_col3_dw0 / MCOD_table_row46_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col3Dw5;                           // 0x7674 : MCOD_table_row46_col3_dw5 / MCOD_table_row46_col3_dw5
    uint8_t rsvd7678[8];                                                    // 0x7678 : rsvd_7678 / rsvd_7678
    uint32_t mcodTableRow46Col4Dw[5];                                       // 0x7680 : MCOD_table_row46_col4_dw0 / MCOD_table_row46_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col4Dw5;                           // 0x7694 : MCOD_table_row46_col4_dw5 / MCOD_table_row46_col4_dw5
    uint8_t rsvd7698[8];                                                    // 0x7698 : rsvd_7698 / rsvd_7698
    uint32_t mcodTableRow46Col5Dw[5];                                       // 0x76A0 : MCOD_table_row46_col5_dw0 / MCOD_table_row46_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col5Dw5;                           // 0x76B4 : MCOD_table_row46_col5_dw5 / MCOD_table_row46_col5_dw5
    uint8_t rsvd76b8[8];                                                    // 0x76B8 : rsvd_76b8 / rsvd_76b8
    uint32_t mcodTableRow46Col6Dw[5];                                       // 0x76C0 : MCOD_table_row46_col6_dw0 / MCOD_table_row46_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col6Dw5;                           // 0x76D4 : MCOD_table_row46_col6_dw5 / MCOD_table_row46_col6_dw5
    uint8_t rsvd76d8[8];                                                    // 0x76D8 : rsvd_76d8 / rsvd_76d8
    uint32_t mcodTableRow46Col7Dw[5];                                       // 0x76E0 : MCOD_table_row46_col7_dw0 / MCOD_table_row46_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow46Col7Dw5;                           // 0x76F4 : MCOD_table_row46_col7_dw5 / MCOD_table_row46_col7_dw5
    uint8_t rsvd76f8[8];                                                    // 0x76F8 : rsvd_76f8 / rsvd_76f8
    uint32_t mcodTableRow47Col0Dw[5];                                       // 0x7700 : MCOD_table_row47_col0_dw0 / MCOD_table_row47_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col0Dw5;                           // 0x7714 : MCOD_table_row47_col0_dw5 / MCOD_table_row47_col0_dw5
    uint8_t rsvd7718[8];                                                    // 0x7718 : rsvd_7718 / rsvd_7718
    uint32_t mcodTableRow47Col1Dw[5];                                       // 0x7720 : MCOD_table_row47_col1_dw0 / MCOD_table_row47_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col1Dw5;                           // 0x7734 : MCOD_table_row47_col1_dw5 / MCOD_table_row47_col1_dw5
    uint8_t rsvd7738[8];                                                    // 0x7738 : rsvd_7738 / rsvd_7738
    uint32_t mcodTableRow47Col2Dw[5];                                       // 0x7740 : MCOD_table_row47_col2_dw0 / MCOD_table_row47_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col2Dw5;                           // 0x7754 : MCOD_table_row47_col2_dw5 / MCOD_table_row47_col2_dw5
    uint8_t rsvd7758[8];                                                    // 0x7758 : rsvd_7758 / rsvd_7758
    uint32_t mcodTableRow47Col3Dw[5];                                       // 0x7760 : MCOD_table_row47_col3_dw0 / MCOD_table_row47_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col3Dw5;                           // 0x7774 : MCOD_table_row47_col3_dw5 / MCOD_table_row47_col3_dw5
    uint8_t rsvd7778[8];                                                    // 0x7778 : rsvd_7778 / rsvd_7778
    uint32_t mcodTableRow47Col4Dw[5];                                       // 0x7780 : MCOD_table_row47_col4_dw0 / MCOD_table_row47_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col4Dw5;                           // 0x7794 : MCOD_table_row47_col4_dw5 / MCOD_table_row47_col4_dw5
    uint8_t rsvd7798[8];                                                    // 0x7798 : rsvd_7798 / rsvd_7798
    uint32_t mcodTableRow47Col5Dw[5];                                       // 0x77A0 : MCOD_table_row47_col5_dw0 / MCOD_table_row47_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col5Dw5;                           // 0x77B4 : MCOD_table_row47_col5_dw5 / MCOD_table_row47_col5_dw5
    uint8_t rsvd77b8[8];                                                    // 0x77B8 : rsvd_77b8 / rsvd_77b8
    uint32_t mcodTableRow47Col6Dw[5];                                       // 0x77C0 : MCOD_table_row47_col6_dw0 / MCOD_table_row47_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col6Dw5;                           // 0x77D4 : MCOD_table_row47_col6_dw5 / MCOD_table_row47_col6_dw5
    uint8_t rsvd77d8[8];                                                    // 0x77D8 : rsvd_77d8 / rsvd_77d8
    uint32_t mcodTableRow47Col7Dw[5];                                       // 0x77E0 : MCOD_table_row47_col7_dw0 / MCOD_table_row47_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow47Col7Dw5;                           // 0x77F4 : MCOD_table_row47_col7_dw5 / MCOD_table_row47_col7_dw5
    uint8_t rsvd77f8[8];                                                    // 0x77F8 : rsvd_77f8 / rsvd_77f8
    uint32_t mcodTableRow48Col0Dw[5];                                       // 0x7800 : MCOD_table_row48_col0_dw0 / MCOD_table_row48_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col0Dw5;                           // 0x7814 : MCOD_table_row48_col0_dw5 / MCOD_table_row48_col0_dw5
    uint8_t rsvd7818[8];                                                    // 0x7818 : rsvd_7818 / rsvd_7818
    uint32_t mcodTableRow48Col1Dw[5];                                       // 0x7820 : MCOD_table_row48_col1_dw0 / MCOD_table_row48_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col1Dw5;                           // 0x7834 : MCOD_table_row48_col1_dw5 / MCOD_table_row48_col1_dw5
    uint8_t rsvd7838[8];                                                    // 0x7838 : rsvd_7838 / rsvd_7838
    uint32_t mcodTableRow48Col2Dw[5];                                       // 0x7840 : MCOD_table_row48_col2_dw0 / MCOD_table_row48_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col2Dw5;                           // 0x7854 : MCOD_table_row48_col2_dw5 / MCOD_table_row48_col2_dw5
    uint8_t rsvd7858[8];                                                    // 0x7858 : rsvd_7858 / rsvd_7858
    uint32_t mcodTableRow48Col3Dw[5];                                       // 0x7860 : MCOD_table_row48_col3_dw0 / MCOD_table_row48_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col3Dw5;                           // 0x7874 : MCOD_table_row48_col3_dw5 / MCOD_table_row48_col3_dw5
    uint8_t rsvd7878[8];                                                    // 0x7878 : rsvd_7878 / rsvd_7878
    uint32_t mcodTableRow48Col4Dw[5];                                       // 0x7880 : MCOD_table_row48_col4_dw0 / MCOD_table_row48_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col4Dw5;                           // 0x7894 : MCOD_table_row48_col4_dw5 / MCOD_table_row48_col4_dw5
    uint8_t rsvd7898[8];                                                    // 0x7898 : rsvd_7898 / rsvd_7898
    uint32_t mcodTableRow48Col5Dw[5];                                       // 0x78A0 : MCOD_table_row48_col5_dw0 / MCOD_table_row48_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col5Dw5;                           // 0x78B4 : MCOD_table_row48_col5_dw5 / MCOD_table_row48_col5_dw5
    uint8_t rsvd78b8[8];                                                    // 0x78B8 : rsvd_78b8 / rsvd_78b8
    uint32_t mcodTableRow48Col6Dw[5];                                       // 0x78C0 : MCOD_table_row48_col6_dw0 / MCOD_table_row48_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col6Dw5;                           // 0x78D4 : MCOD_table_row48_col6_dw5 / MCOD_table_row48_col6_dw5
    uint8_t rsvd78d8[8];                                                    // 0x78D8 : rsvd_78d8 / rsvd_78d8
    uint32_t mcodTableRow48Col7Dw[5];                                       // 0x78E0 : MCOD_table_row48_col7_dw0 / MCOD_table_row48_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow48Col7Dw5;                           // 0x78F4 : MCOD_table_row48_col7_dw5 / MCOD_table_row48_col7_dw5
    uint8_t rsvd78f8[8];                                                    // 0x78F8 : rsvd_78f8 / rsvd_78f8
    uint32_t mcodTableRow49Col0Dw[5];                                       // 0x7900 : MCOD_table_row49_col0_dw0 / MCOD_table_row49_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col0Dw5;                           // 0x7914 : MCOD_table_row49_col0_dw5 / MCOD_table_row49_col0_dw5
    uint8_t rsvd7918[8];                                                    // 0x7918 : rsvd_7918 / rsvd_7918
    uint32_t mcodTableRow49Col1Dw[5];                                       // 0x7920 : MCOD_table_row49_col1_dw0 / MCOD_table_row49_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col1Dw5;                           // 0x7934 : MCOD_table_row49_col1_dw5 / MCOD_table_row49_col1_dw5
    uint8_t rsvd7938[8];                                                    // 0x7938 : rsvd_7938 / rsvd_7938
    uint32_t mcodTableRow49Col2Dw[5];                                       // 0x7940 : MCOD_table_row49_col2_dw0 / MCOD_table_row49_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col2Dw5;                           // 0x7954 : MCOD_table_row49_col2_dw5 / MCOD_table_row49_col2_dw5
    uint8_t rsvd7958[8];                                                    // 0x7958 : rsvd_7958 / rsvd_7958
    uint32_t mcodTableRow49Col3Dw[5];                                       // 0x7960 : MCOD_table_row49_col3_dw0 / MCOD_table_row49_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col3Dw5;                           // 0x7974 : MCOD_table_row49_col3_dw5 / MCOD_table_row49_col3_dw5
    uint8_t rsvd7978[8];                                                    // 0x7978 : rsvd_7978 / rsvd_7978
    uint32_t mcodTableRow49Col4Dw[5];                                       // 0x7980 : MCOD_table_row49_col4_dw0 / MCOD_table_row49_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col4Dw5;                           // 0x7994 : MCOD_table_row49_col4_dw5 / MCOD_table_row49_col4_dw5
    uint8_t rsvd7998[8];                                                    // 0x7998 : rsvd_7998 / rsvd_7998
    uint32_t mcodTableRow49Col5Dw[5];                                       // 0x79A0 : MCOD_table_row49_col5_dw0 / MCOD_table_row49_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col5Dw5;                           // 0x79B4 : MCOD_table_row49_col5_dw5 / MCOD_table_row49_col5_dw5
    uint8_t rsvd79b8[8];                                                    // 0x79B8 : rsvd_79b8 / rsvd_79b8
    uint32_t mcodTableRow49Col6Dw[5];                                       // 0x79C0 : MCOD_table_row49_col6_dw0 / MCOD_table_row49_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col6Dw5;                           // 0x79D4 : MCOD_table_row49_col6_dw5 / MCOD_table_row49_col6_dw5
    uint8_t rsvd79d8[8];                                                    // 0x79D8 : rsvd_79d8 / rsvd_79d8
    uint32_t mcodTableRow49Col7Dw[5];                                       // 0x79E0 : MCOD_table_row49_col7_dw0 / MCOD_table_row49_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow49Col7Dw5;                           // 0x79F4 : MCOD_table_row49_col7_dw5 / MCOD_table_row49_col7_dw5
    uint8_t rsvd79f8[8];                                                    // 0x79F8 : rsvd_79f8 / rsvd_79f8
    uint32_t mcodTableRow4aCol0Dw[5];                                       // 0x7A00 : MCOD_table_row4a_col0_dw0 / MCOD_table_row4a_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol0Dw5;                          // 0x7A14 : MCOD_table_row4a_col0_dw5 / MCOD_table_row4a_col0_dw5
    uint8_t rsvd7a18[8];                                                    // 0x7A18 : rsvd_7a18 / rsvd_7a18
    uint32_t mcodTableRow4aCol1Dw[5];                                       // 0x7A20 : MCOD_table_row4a_col1_dw0 / MCOD_table_row4a_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol1Dw5;                          // 0x7A34 : MCOD_table_row4a_col1_dw5 / MCOD_table_row4a_col1_dw5
    uint8_t rsvd7a38[8];                                                    // 0x7A38 : rsvd_7a38 / rsvd_7a38
    uint32_t mcodTableRow4aCol2Dw[5];                                       // 0x7A40 : MCOD_table_row4a_col2_dw0 / MCOD_table_row4a_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol2Dw5;                          // 0x7A54 : MCOD_table_row4a_col2_dw5 / MCOD_table_row4a_col2_dw5
    uint8_t rsvd7a58[8];                                                    // 0x7A58 : rsvd_7a58 / rsvd_7a58
    uint32_t mcodTableRow4aCol3Dw[5];                                       // 0x7A60 : MCOD_table_row4a_col3_dw0 / MCOD_table_row4a_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol3Dw5;                          // 0x7A74 : MCOD_table_row4a_col3_dw5 / MCOD_table_row4a_col3_dw5
    uint8_t rsvd7a78[8];                                                    // 0x7A78 : rsvd_7a78 / rsvd_7a78
    uint32_t mcodTableRow4aCol4Dw[5];                                       // 0x7A80 : MCOD_table_row4a_col4_dw0 / MCOD_table_row4a_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol4Dw5;                          // 0x7A94 : MCOD_table_row4a_col4_dw5 / MCOD_table_row4a_col4_dw5
    uint8_t rsvd7a98[8];                                                    // 0x7A98 : rsvd_7a98 / rsvd_7a98
    uint32_t mcodTableRow4aCol5Dw[5];                                       // 0x7AA0 : MCOD_table_row4a_col5_dw0 / MCOD_table_row4a_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol5Dw5;                          // 0x7AB4 : MCOD_table_row4a_col5_dw5 / MCOD_table_row4a_col5_dw5
    uint8_t rsvd7ab8[8];                                                    // 0x7AB8 : rsvd_7ab8 / rsvd_7ab8
    uint32_t mcodTableRow4aCol6Dw[5];                                       // 0x7AC0 : MCOD_table_row4a_col6_dw0 / MCOD_table_row4a_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol6Dw5;                          // 0x7AD4 : MCOD_table_row4a_col6_dw5 / MCOD_table_row4a_col6_dw5
    uint8_t rsvd7ad8[8];                                                    // 0x7AD8 : rsvd_7ad8 / rsvd_7ad8
    uint32_t mcodTableRow4aCol7Dw[5];                                       // 0x7AE0 : MCOD_table_row4a_col7_dw0 / MCOD_table_row4a_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow4aCol7Dw5;                          // 0x7AF4 : MCOD_table_row4a_col7_dw5 / MCOD_table_row4a_col7_dw5
    uint8_t rsvd7af8[8];                                                    // 0x7AF8 : rsvd_7af8 / rsvd_7af8
    uint32_t mcodTableRow4bCol0Dw[5];                                       // 0x7B00 : MCOD_table_row4b_col0_dw0 / MCOD_table_row4b_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol0Dw5;                          // 0x7B14 : MCOD_table_row4b_col0_dw5 / MCOD_table_row4b_col0_dw5
    uint8_t rsvd7b18[8];                                                    // 0x7B18 : rsvd_7b18 / rsvd_7b18
    uint32_t mcodTableRow4bCol1Dw[5];                                       // 0x7B20 : MCOD_table_row4b_col1_dw0 / MCOD_table_row4b_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol1Dw5;                          // 0x7B34 : MCOD_table_row4b_col1_dw5 / MCOD_table_row4b_col1_dw5
    uint8_t rsvd7b38[8];                                                    // 0x7B38 : rsvd_7b38 / rsvd_7b38
    uint32_t mcodTableRow4bCol2Dw[5];                                       // 0x7B40 : MCOD_table_row4b_col2_dw0 / MCOD_table_row4b_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol2Dw5;                          // 0x7B54 : MCOD_table_row4b_col2_dw5 / MCOD_table_row4b_col2_dw5
    uint8_t rsvd7b58[8];                                                    // 0x7B58 : rsvd_7b58 / rsvd_7b58
    uint32_t mcodTableRow4bCol3Dw[5];                                       // 0x7B60 : MCOD_table_row4b_col3_dw0 / MCOD_table_row4b_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol3Dw5;                          // 0x7B74 : MCOD_table_row4b_col3_dw5 / MCOD_table_row4b_col3_dw5
    uint8_t rsvd7b78[8];                                                    // 0x7B78 : rsvd_7b78 / rsvd_7b78
    uint32_t mcodTableRow4bCol4Dw[5];                                       // 0x7B80 : MCOD_table_row4b_col4_dw0 / MCOD_table_row4b_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol4Dw5;                          // 0x7B94 : MCOD_table_row4b_col4_dw5 / MCOD_table_row4b_col4_dw5
    uint8_t rsvd7b98[8];                                                    // 0x7B98 : rsvd_7b98 / rsvd_7b98
    uint32_t mcodTableRow4bCol5Dw[5];                                       // 0x7BA0 : MCOD_table_row4b_col5_dw0 / MCOD_table_row4b_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol5Dw5;                          // 0x7BB4 : MCOD_table_row4b_col5_dw5 / MCOD_table_row4b_col5_dw5
    uint8_t rsvd7bb8[8];                                                    // 0x7BB8 : rsvd_7bb8 / rsvd_7bb8
    uint32_t mcodTableRow4bCol6Dw[5];                                       // 0x7BC0 : MCOD_table_row4b_col6_dw0 / MCOD_table_row4b_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol6Dw5;                          // 0x7BD4 : MCOD_table_row4b_col6_dw5 / MCOD_table_row4b_col6_dw5
    uint8_t rsvd7bd8[8];                                                    // 0x7BD8 : rsvd_7bd8 / rsvd_7bd8
    uint32_t mcodTableRow4bCol7Dw[5];                                       // 0x7BE0 : MCOD_table_row4b_col7_dw0 / MCOD_table_row4b_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow4bCol7Dw5;                          // 0x7BF4 : MCOD_table_row4b_col7_dw5 / MCOD_table_row4b_col7_dw5
    uint8_t rsvd7bf8[8];                                                    // 0x7BF8 : rsvd_7bf8 / rsvd_7bf8
    uint32_t mcodTableRow4cCol0Dw[5];                                       // 0x7C00 : MCOD_table_row4c_col0_dw0 / MCOD_table_row4c_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol0Dw5;                          // 0x7C14 : MCOD_table_row4c_col0_dw5 / MCOD_table_row4c_col0_dw5
    uint8_t rsvd7c18[8];                                                    // 0x7C18 : rsvd_7c18 / rsvd_7c18
    uint32_t mcodTableRow4cCol1Dw[5];                                       // 0x7C20 : MCOD_table_row4c_col1_dw0 / MCOD_table_row4c_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol1Dw5;                          // 0x7C34 : MCOD_table_row4c_col1_dw5 / MCOD_table_row4c_col1_dw5
    uint8_t rsvd7c38[8];                                                    // 0x7C38 : rsvd_7c38 / rsvd_7c38
    uint32_t mcodTableRow4cCol2Dw[5];                                       // 0x7C40 : MCOD_table_row4c_col2_dw0 / MCOD_table_row4c_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol2Dw5;                          // 0x7C54 : MCOD_table_row4c_col2_dw5 / MCOD_table_row4c_col2_dw5
    uint8_t rsvd7c58[8];                                                    // 0x7C58 : rsvd_7c58 / rsvd_7c58
    uint32_t mcodTableRow4cCol3Dw[5];                                       // 0x7C60 : MCOD_table_row4c_col3_dw0 / MCOD_table_row4c_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol3Dw5;                          // 0x7C74 : MCOD_table_row4c_col3_dw5 / MCOD_table_row4c_col3_dw5
    uint8_t rsvd7c78[8];                                                    // 0x7C78 : rsvd_7c78 / rsvd_7c78
    uint32_t mcodTableRow4cCol4Dw[5];                                       // 0x7C80 : MCOD_table_row4c_col4_dw0 / MCOD_table_row4c_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol4Dw5;                          // 0x7C94 : MCOD_table_row4c_col4_dw5 / MCOD_table_row4c_col4_dw5
    uint8_t rsvd7c98[8];                                                    // 0x7C98 : rsvd_7c98 / rsvd_7c98
    uint32_t mcodTableRow4cCol5Dw[5];                                       // 0x7CA0 : MCOD_table_row4c_col5_dw0 / MCOD_table_row4c_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol5Dw5;                          // 0x7CB4 : MCOD_table_row4c_col5_dw5 / MCOD_table_row4c_col5_dw5
    uint8_t rsvd7cb8[8];                                                    // 0x7CB8 : rsvd_7cb8 / rsvd_7cb8
    uint32_t mcodTableRow4cCol6Dw[5];                                       // 0x7CC0 : MCOD_table_row4c_col6_dw0 / MCOD_table_row4c_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol6Dw5;                          // 0x7CD4 : MCOD_table_row4c_col6_dw5 / MCOD_table_row4c_col6_dw5
    uint8_t rsvd7cd8[8];                                                    // 0x7CD8 : rsvd_7cd8 / rsvd_7cd8
    uint32_t mcodTableRow4cCol7Dw[5];                                       // 0x7CE0 : MCOD_table_row4c_col7_dw0 / MCOD_table_row4c_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow4cCol7Dw5;                          // 0x7CF4 : MCOD_table_row4c_col7_dw5 / MCOD_table_row4c_col7_dw5
    uint8_t rsvd7cf8[8];                                                    // 0x7CF8 : rsvd_7cf8 / rsvd_7cf8
    uint32_t mcodTableRow4dCol0Dw[5];                                       // 0x7D00 : MCOD_table_row4d_col0_dw0 / MCOD_table_row4d_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol0Dw5;                          // 0x7D14 : MCOD_table_row4d_col0_dw5 / MCOD_table_row4d_col0_dw5
    uint8_t rsvd7d18[8];                                                    // 0x7D18 : rsvd_7d18 / rsvd_7d18
    uint32_t mcodTableRow4dCol1Dw[5];                                       // 0x7D20 : MCOD_table_row4d_col1_dw0 / MCOD_table_row4d_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol1Dw5;                          // 0x7D34 : MCOD_table_row4d_col1_dw5 / MCOD_table_row4d_col1_dw5
    uint8_t rsvd7d38[8];                                                    // 0x7D38 : rsvd_7d38 / rsvd_7d38
    uint32_t mcodTableRow4dCol2Dw[5];                                       // 0x7D40 : MCOD_table_row4d_col2_dw0 / MCOD_table_row4d_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol2Dw5;                          // 0x7D54 : MCOD_table_row4d_col2_dw5 / MCOD_table_row4d_col2_dw5
    uint8_t rsvd7d58[8];                                                    // 0x7D58 : rsvd_7d58 / rsvd_7d58
    uint32_t mcodTableRow4dCol3Dw[5];                                       // 0x7D60 : MCOD_table_row4d_col3_dw0 / MCOD_table_row4d_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol3Dw5;                          // 0x7D74 : MCOD_table_row4d_col3_dw5 / MCOD_table_row4d_col3_dw5
    uint8_t rsvd7d78[8];                                                    // 0x7D78 : rsvd_7d78 / rsvd_7d78
    uint32_t mcodTableRow4dCol4Dw[5];                                       // 0x7D80 : MCOD_table_row4d_col4_dw0 / MCOD_table_row4d_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol4Dw5;                          // 0x7D94 : MCOD_table_row4d_col4_dw5 / MCOD_table_row4d_col4_dw5
    uint8_t rsvd7d98[8];                                                    // 0x7D98 : rsvd_7d98 / rsvd_7d98
    uint32_t mcodTableRow4dCol5Dw[5];                                       // 0x7DA0 : MCOD_table_row4d_col5_dw0 / MCOD_table_row4d_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol5Dw5;                          // 0x7DB4 : MCOD_table_row4d_col5_dw5 / MCOD_table_row4d_col5_dw5
    uint8_t rsvd7db8[8];                                                    // 0x7DB8 : rsvd_7db8 / rsvd_7db8
    uint32_t mcodTableRow4dCol6Dw[5];                                       // 0x7DC0 : MCOD_table_row4d_col6_dw0 / MCOD_table_row4d_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol6Dw5;                          // 0x7DD4 : MCOD_table_row4d_col6_dw5 / MCOD_table_row4d_col6_dw5
    uint8_t rsvd7dd8[8];                                                    // 0x7DD8 : rsvd_7dd8 / rsvd_7dd8
    uint32_t mcodTableRow4dCol7Dw[5];                                       // 0x7DE0 : MCOD_table_row4d_col7_dw0 / MCOD_table_row4d_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow4dCol7Dw5;                          // 0x7DF4 : MCOD_table_row4d_col7_dw5 / MCOD_table_row4d_col7_dw5
    uint8_t rsvd7df8[8];                                                    // 0x7DF8 : rsvd_7df8 / rsvd_7df8
    uint32_t mcodTableRow4eCol0Dw[5];                                       // 0x7E00 : MCOD_table_row4e_col0_dw0 / MCOD_table_row4e_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol0Dw5;                          // 0x7E14 : MCOD_table_row4e_col0_dw5 / MCOD_table_row4e_col0_dw5
    uint8_t rsvd7e18[8];                                                    // 0x7E18 : rsvd_7e18 / rsvd_7e18
    uint32_t mcodTableRow4eCol1Dw[5];                                       // 0x7E20 : MCOD_table_row4e_col1_dw0 / MCOD_table_row4e_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol1Dw5;                          // 0x7E34 : MCOD_table_row4e_col1_dw5 / MCOD_table_row4e_col1_dw5
    uint8_t rsvd7e38[8];                                                    // 0x7E38 : rsvd_7e38 / rsvd_7e38
    uint32_t mcodTableRow4eCol2Dw[5];                                       // 0x7E40 : MCOD_table_row4e_col2_dw0 / MCOD_table_row4e_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol2Dw5;                          // 0x7E54 : MCOD_table_row4e_col2_dw5 / MCOD_table_row4e_col2_dw5
    uint8_t rsvd7e58[8];                                                    // 0x7E58 : rsvd_7e58 / rsvd_7e58
    uint32_t mcodTableRow4eCol3Dw[5];                                       // 0x7E60 : MCOD_table_row4e_col3_dw0 / MCOD_table_row4e_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol3Dw5;                          // 0x7E74 : MCOD_table_row4e_col3_dw5 / MCOD_table_row4e_col3_dw5
    uint8_t rsvd7e78[8];                                                    // 0x7E78 : rsvd_7e78 / rsvd_7e78
    uint32_t mcodTableRow4eCol4Dw[5];                                       // 0x7E80 : MCOD_table_row4e_col4_dw0 / MCOD_table_row4e_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol4Dw5;                          // 0x7E94 : MCOD_table_row4e_col4_dw5 / MCOD_table_row4e_col4_dw5
    uint8_t rsvd7e98[8];                                                    // 0x7E98 : rsvd_7e98 / rsvd_7e98
    uint32_t mcodTableRow4eCol5Dw[5];                                       // 0x7EA0 : MCOD_table_row4e_col5_dw0 / MCOD_table_row4e_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol5Dw5;                          // 0x7EB4 : MCOD_table_row4e_col5_dw5 / MCOD_table_row4e_col5_dw5
    uint8_t rsvd7eb8[8];                                                    // 0x7EB8 : rsvd_7eb8 / rsvd_7eb8
    uint32_t mcodTableRow4eCol6Dw[5];                                       // 0x7EC0 : MCOD_table_row4e_col6_dw0 / MCOD_table_row4e_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol6Dw5;                          // 0x7ED4 : MCOD_table_row4e_col6_dw5 / MCOD_table_row4e_col6_dw5
    uint8_t rsvd7ed8[8];                                                    // 0x7ED8 : rsvd_7ed8 / rsvd_7ed8
    uint32_t mcodTableRow4eCol7Dw[5];                                       // 0x7EE0 : MCOD_table_row4e_col7_dw0 / MCOD_table_row4e_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow4eCol7Dw5;                          // 0x7EF4 : MCOD_table_row4e_col7_dw5 / MCOD_table_row4e_col7_dw5
    uint8_t rsvd7ef8[8];                                                    // 0x7EF8 : rsvd_7ef8 / rsvd_7ef8
    uint32_t mcodTableRow4fCol0Dw[5];                                       // 0x7F00 : MCOD_table_row4f_col0_dw0 / MCOD_table_row4f_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol0Dw5;                          // 0x7F14 : MCOD_table_row4f_col0_dw5 / MCOD_table_row4f_col0_dw5
    uint8_t rsvd7f18[8];                                                    // 0x7F18 : rsvd_7f18 / rsvd_7f18
    uint32_t mcodTableRow4fCol1Dw[5];                                       // 0x7F20 : MCOD_table_row4f_col1_dw0 / MCOD_table_row4f_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol1Dw5;                          // 0x7F34 : MCOD_table_row4f_col1_dw5 / MCOD_table_row4f_col1_dw5
    uint8_t rsvd7f38[8];                                                    // 0x7F38 : rsvd_7f38 / rsvd_7f38
    uint32_t mcodTableRow4fCol2Dw[5];                                       // 0x7F40 : MCOD_table_row4f_col2_dw0 / MCOD_table_row4f_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol2Dw5;                          // 0x7F54 : MCOD_table_row4f_col2_dw5 / MCOD_table_row4f_col2_dw5
    uint8_t rsvd7f58[8];                                                    // 0x7F58 : rsvd_7f58 / rsvd_7f58
    uint32_t mcodTableRow4fCol3Dw[5];                                       // 0x7F60 : MCOD_table_row4f_col3_dw0 / MCOD_table_row4f_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol3Dw5;                          // 0x7F74 : MCOD_table_row4f_col3_dw5 / MCOD_table_row4f_col3_dw5
    uint8_t rsvd7f78[8];                                                    // 0x7F78 : rsvd_7f78 / rsvd_7f78
    uint32_t mcodTableRow4fCol4Dw[5];                                       // 0x7F80 : MCOD_table_row4f_col4_dw0 / MCOD_table_row4f_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol4Dw5;                          // 0x7F94 : MCOD_table_row4f_col4_dw5 / MCOD_table_row4f_col4_dw5
    uint8_t rsvd7f98[8];                                                    // 0x7F98 : rsvd_7f98 / rsvd_7f98
    uint32_t mcodTableRow4fCol5Dw[5];                                       // 0x7FA0 : MCOD_table_row4f_col5_dw0 / MCOD_table_row4f_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol5Dw5;                          // 0x7FB4 : MCOD_table_row4f_col5_dw5 / MCOD_table_row4f_col5_dw5
    uint8_t rsvd7fb8[8];                                                    // 0x7FB8 : rsvd_7fb8 / rsvd_7fb8
    uint32_t mcodTableRow4fCol6Dw[5];                                       // 0x7FC0 : MCOD_table_row4f_col6_dw0 / MCOD_table_row4f_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol6Dw5;                          // 0x7FD4 : MCOD_table_row4f_col6_dw5 / MCOD_table_row4f_col6_dw5
    uint8_t rsvd7fd8[8];                                                    // 0x7FD8 : rsvd_7fd8 / rsvd_7fd8
    uint32_t mcodTableRow4fCol7Dw[5];                                       // 0x7FE0 : MCOD_table_row4f_col7_dw0 / MCOD_table_row4f_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow4fCol7Dw5;                          // 0x7FF4 : MCOD_table_row4f_col7_dw5 / MCOD_table_row4f_col7_dw5
    uint8_t rsvd7ff8[8];                                                    // 0x7FF8 : rsvd_7ff8 / rsvd_7ff8
    uint32_t mcodTableRow50Col0Dw[5];                                       // 0x8000 : MCOD_table_row50_col0_dw0 / MCOD_table_row50_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col0Dw5;                           // 0x8014 : MCOD_table_row50_col0_dw5 / MCOD_table_row50_col0_dw5
    uint8_t rsvd8018[8];                                                    // 0x8018 : rsvd_8018 / rsvd_8018
    uint32_t mcodTableRow50Col1Dw[5];                                       // 0x8020 : MCOD_table_row50_col1_dw0 / MCOD_table_row50_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col1Dw5;                           // 0x8034 : MCOD_table_row50_col1_dw5 / MCOD_table_row50_col1_dw5
    uint8_t rsvd8038[8];                                                    // 0x8038 : rsvd_8038 / rsvd_8038
    uint32_t mcodTableRow50Col2Dw[5];                                       // 0x8040 : MCOD_table_row50_col2_dw0 / MCOD_table_row50_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col2Dw5;                           // 0x8054 : MCOD_table_row50_col2_dw5 / MCOD_table_row50_col2_dw5
    uint8_t rsvd8058[8];                                                    // 0x8058 : rsvd_8058 / rsvd_8058
    uint32_t mcodTableRow50Col3Dw[5];                                       // 0x8060 : MCOD_table_row50_col3_dw0 / MCOD_table_row50_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col3Dw5;                           // 0x8074 : MCOD_table_row50_col3_dw5 / MCOD_table_row50_col3_dw5
    uint8_t rsvd8078[8];                                                    // 0x8078 : rsvd_8078 / rsvd_8078
    uint32_t mcodTableRow50Col4Dw[5];                                       // 0x8080 : MCOD_table_row50_col4_dw0 / MCOD_table_row50_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col4Dw5;                           // 0x8094 : MCOD_table_row50_col4_dw5 / MCOD_table_row50_col4_dw5
    uint8_t rsvd8098[8];                                                    // 0x8098 : rsvd_8098 / rsvd_8098
    uint32_t mcodTableRow50Col5Dw[5];                                       // 0x80A0 : MCOD_table_row50_col5_dw0 / MCOD_table_row50_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col5Dw5;                           // 0x80B4 : MCOD_table_row50_col5_dw5 / MCOD_table_row50_col5_dw5
    uint8_t rsvd80b8[8];                                                    // 0x80B8 : rsvd_80b8 / rsvd_80b8
    uint32_t mcodTableRow50Col6Dw[5];                                       // 0x80C0 : MCOD_table_row50_col6_dw0 / MCOD_table_row50_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col6Dw5;                           // 0x80D4 : MCOD_table_row50_col6_dw5 / MCOD_table_row50_col6_dw5
    uint8_t rsvd80d8[8];                                                    // 0x80D8 : rsvd_80d8 / rsvd_80d8
    uint32_t mcodTableRow50Col7Dw[5];                                       // 0x80E0 : MCOD_table_row50_col7_dw0 / MCOD_table_row50_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow50Col7Dw5;                           // 0x80F4 : MCOD_table_row50_col7_dw5 / MCOD_table_row50_col7_dw5
    uint8_t rsvd80f8[8];                                                    // 0x80F8 : rsvd_80f8 / rsvd_80f8
    uint32_t mcodTableRow51Col0Dw[5];                                       // 0x8100 : MCOD_table_row51_col0_dw0 / MCOD_table_row51_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col0Dw5;                           // 0x8114 : MCOD_table_row51_col0_dw5 / MCOD_table_row51_col0_dw5
    uint8_t rsvd8118[8];                                                    // 0x8118 : rsvd_8118 / rsvd_8118
    uint32_t mcodTableRow51Col1Dw[5];                                       // 0x8120 : MCOD_table_row51_col1_dw0 / MCOD_table_row51_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col1Dw5;                           // 0x8134 : MCOD_table_row51_col1_dw5 / MCOD_table_row51_col1_dw5
    uint8_t rsvd8138[8];                                                    // 0x8138 : rsvd_8138 / rsvd_8138
    uint32_t mcodTableRow51Col2Dw[5];                                       // 0x8140 : MCOD_table_row51_col2_dw0 / MCOD_table_row51_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col2Dw5;                           // 0x8154 : MCOD_table_row51_col2_dw5 / MCOD_table_row51_col2_dw5
    uint8_t rsvd8158[8];                                                    // 0x8158 : rsvd_8158 / rsvd_8158
    uint32_t mcodTableRow51Col3Dw[5];                                       // 0x8160 : MCOD_table_row51_col3_dw0 / MCOD_table_row51_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col3Dw5;                           // 0x8174 : MCOD_table_row51_col3_dw5 / MCOD_table_row51_col3_dw5
    uint8_t rsvd8178[8];                                                    // 0x8178 : rsvd_8178 / rsvd_8178
    uint32_t mcodTableRow51Col4Dw[5];                                       // 0x8180 : MCOD_table_row51_col4_dw0 / MCOD_table_row51_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col4Dw5;                           // 0x8194 : MCOD_table_row51_col4_dw5 / MCOD_table_row51_col4_dw5
    uint8_t rsvd8198[8];                                                    // 0x8198 : rsvd_8198 / rsvd_8198
    uint32_t mcodTableRow51Col5Dw[5];                                       // 0x81A0 : MCOD_table_row51_col5_dw0 / MCOD_table_row51_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col5Dw5;                           // 0x81B4 : MCOD_table_row51_col5_dw5 / MCOD_table_row51_col5_dw5
    uint8_t rsvd81b8[8];                                                    // 0x81B8 : rsvd_81b8 / rsvd_81b8
    uint32_t mcodTableRow51Col6Dw[5];                                       // 0x81C0 : MCOD_table_row51_col6_dw0 / MCOD_table_row51_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col6Dw5;                           // 0x81D4 : MCOD_table_row51_col6_dw5 / MCOD_table_row51_col6_dw5
    uint8_t rsvd81d8[8];                                                    // 0x81D8 : rsvd_81d8 / rsvd_81d8
    uint32_t mcodTableRow51Col7Dw[5];                                       // 0x81E0 : MCOD_table_row51_col7_dw0 / MCOD_table_row51_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow51Col7Dw5;                           // 0x81F4 : MCOD_table_row51_col7_dw5 / MCOD_table_row51_col7_dw5
    uint8_t rsvd81f8[8];                                                    // 0x81F8 : rsvd_81f8 / rsvd_81f8
    uint32_t mcodTableRow52Col0Dw[5];                                       // 0x8200 : MCOD_table_row52_col0_dw0 / MCOD_table_row52_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col0Dw5;                           // 0x8214 : MCOD_table_row52_col0_dw5 / MCOD_table_row52_col0_dw5
    uint8_t rsvd8218[8];                                                    // 0x8218 : rsvd_8218 / rsvd_8218
    uint32_t mcodTableRow52Col1Dw[5];                                       // 0x8220 : MCOD_table_row52_col1_dw0 / MCOD_table_row52_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col1Dw5;                           // 0x8234 : MCOD_table_row52_col1_dw5 / MCOD_table_row52_col1_dw5
    uint8_t rsvd8238[8];                                                    // 0x8238 : rsvd_8238 / rsvd_8238
    uint32_t mcodTableRow52Col2Dw[5];                                       // 0x8240 : MCOD_table_row52_col2_dw0 / MCOD_table_row52_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col2Dw5;                           // 0x8254 : MCOD_table_row52_col2_dw5 / MCOD_table_row52_col2_dw5
    uint8_t rsvd8258[8];                                                    // 0x8258 : rsvd_8258 / rsvd_8258
    uint32_t mcodTableRow52Col3Dw[5];                                       // 0x8260 : MCOD_table_row52_col3_dw0 / MCOD_table_row52_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col3Dw5;                           // 0x8274 : MCOD_table_row52_col3_dw5 / MCOD_table_row52_col3_dw5
    uint8_t rsvd8278[8];                                                    // 0x8278 : rsvd_8278 / rsvd_8278
    uint32_t mcodTableRow52Col4Dw[5];                                       // 0x8280 : MCOD_table_row52_col4_dw0 / MCOD_table_row52_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col4Dw5;                           // 0x8294 : MCOD_table_row52_col4_dw5 / MCOD_table_row52_col4_dw5
    uint8_t rsvd8298[8];                                                    // 0x8298 : rsvd_8298 / rsvd_8298
    uint32_t mcodTableRow52Col5Dw[5];                                       // 0x82A0 : MCOD_table_row52_col5_dw0 / MCOD_table_row52_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col5Dw5;                           // 0x82B4 : MCOD_table_row52_col5_dw5 / MCOD_table_row52_col5_dw5
    uint8_t rsvd82b8[8];                                                    // 0x82B8 : rsvd_82b8 / rsvd_82b8
    uint32_t mcodTableRow52Col6Dw[5];                                       // 0x82C0 : MCOD_table_row52_col6_dw0 / MCOD_table_row52_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col6Dw5;                           // 0x82D4 : MCOD_table_row52_col6_dw5 / MCOD_table_row52_col6_dw5
    uint8_t rsvd82d8[8];                                                    // 0x82D8 : rsvd_82d8 / rsvd_82d8
    uint32_t mcodTableRow52Col7Dw[5];                                       // 0x82E0 : MCOD_table_row52_col7_dw0 / MCOD_table_row52_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow52Col7Dw5;                           // 0x82F4 : MCOD_table_row52_col7_dw5 / MCOD_table_row52_col7_dw5
    uint8_t rsvd82f8[8];                                                    // 0x82F8 : rsvd_82f8 / rsvd_82f8
    uint32_t mcodTableRow53Col0Dw[5];                                       // 0x8300 : MCOD_table_row53_col0_dw0 / MCOD_table_row53_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col0Dw5;                           // 0x8314 : MCOD_table_row53_col0_dw5 / MCOD_table_row53_col0_dw5
    uint8_t rsvd8318[8];                                                    // 0x8318 : rsvd_8318 / rsvd_8318
    uint32_t mcodTableRow53Col1Dw[5];                                       // 0x8320 : MCOD_table_row53_col1_dw0 / MCOD_table_row53_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col1Dw5;                           // 0x8334 : MCOD_table_row53_col1_dw5 / MCOD_table_row53_col1_dw5
    uint8_t rsvd8338[8];                                                    // 0x8338 : rsvd_8338 / rsvd_8338
    uint32_t mcodTableRow53Col2Dw[5];                                       // 0x8340 : MCOD_table_row53_col2_dw0 / MCOD_table_row53_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col2Dw5;                           // 0x8354 : MCOD_table_row53_col2_dw5 / MCOD_table_row53_col2_dw5
    uint8_t rsvd8358[8];                                                    // 0x8358 : rsvd_8358 / rsvd_8358
    uint32_t mcodTableRow53Col3Dw[5];                                       // 0x8360 : MCOD_table_row53_col3_dw0 / MCOD_table_row53_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col3Dw5;                           // 0x8374 : MCOD_table_row53_col3_dw5 / MCOD_table_row53_col3_dw5
    uint8_t rsvd8378[8];                                                    // 0x8378 : rsvd_8378 / rsvd_8378
    uint32_t mcodTableRow53Col4Dw[5];                                       // 0x8380 : MCOD_table_row53_col4_dw0 / MCOD_table_row53_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col4Dw5;                           // 0x8394 : MCOD_table_row53_col4_dw5 / MCOD_table_row53_col4_dw5
    uint8_t rsvd8398[8];                                                    // 0x8398 : rsvd_8398 / rsvd_8398
    uint32_t mcodTableRow53Col5Dw[5];                                       // 0x83A0 : MCOD_table_row53_col5_dw0 / MCOD_table_row53_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col5Dw5;                           // 0x83B4 : MCOD_table_row53_col5_dw5 / MCOD_table_row53_col5_dw5
    uint8_t rsvd83b8[8];                                                    // 0x83B8 : rsvd_83b8 / rsvd_83b8
    uint32_t mcodTableRow53Col6Dw[5];                                       // 0x83C0 : MCOD_table_row53_col6_dw0 / MCOD_table_row53_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col6Dw5;                           // 0x83D4 : MCOD_table_row53_col6_dw5 / MCOD_table_row53_col6_dw5
    uint8_t rsvd83d8[8];                                                    // 0x83D8 : rsvd_83d8 / rsvd_83d8
    uint32_t mcodTableRow53Col7Dw[5];                                       // 0x83E0 : MCOD_table_row53_col7_dw0 / MCOD_table_row53_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow53Col7Dw5;                           // 0x83F4 : MCOD_table_row53_col7_dw5 / MCOD_table_row53_col7_dw5
    uint8_t rsvd83f8[8];                                                    // 0x83F8 : rsvd_83f8 / rsvd_83f8
    uint32_t mcodTableRow54Col0Dw[5];                                       // 0x8400 : MCOD_table_row54_col0_dw0 / MCOD_table_row54_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col0Dw5;                           // 0x8414 : MCOD_table_row54_col0_dw5 / MCOD_table_row54_col0_dw5
    uint8_t rsvd8418[8];                                                    // 0x8418 : rsvd_8418 / rsvd_8418
    uint32_t mcodTableRow54Col1Dw[5];                                       // 0x8420 : MCOD_table_row54_col1_dw0 / MCOD_table_row54_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col1Dw5;                           // 0x8434 : MCOD_table_row54_col1_dw5 / MCOD_table_row54_col1_dw5
    uint8_t rsvd8438[8];                                                    // 0x8438 : rsvd_8438 / rsvd_8438
    uint32_t mcodTableRow54Col2Dw[5];                                       // 0x8440 : MCOD_table_row54_col2_dw0 / MCOD_table_row54_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col2Dw5;                           // 0x8454 : MCOD_table_row54_col2_dw5 / MCOD_table_row54_col2_dw5
    uint8_t rsvd8458[8];                                                    // 0x8458 : rsvd_8458 / rsvd_8458
    uint32_t mcodTableRow54Col3Dw[5];                                       // 0x8460 : MCOD_table_row54_col3_dw0 / MCOD_table_row54_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col3Dw5;                           // 0x8474 : MCOD_table_row54_col3_dw5 / MCOD_table_row54_col3_dw5
    uint8_t rsvd8478[8];                                                    // 0x8478 : rsvd_8478 / rsvd_8478
    uint32_t mcodTableRow54Col4Dw[5];                                       // 0x8480 : MCOD_table_row54_col4_dw0 / MCOD_table_row54_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col4Dw5;                           // 0x8494 : MCOD_table_row54_col4_dw5 / MCOD_table_row54_col4_dw5
    uint8_t rsvd8498[8];                                                    // 0x8498 : rsvd_8498 / rsvd_8498
    uint32_t mcodTableRow54Col5Dw[5];                                       // 0x84A0 : MCOD_table_row54_col5_dw0 / MCOD_table_row54_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col5Dw5;                           // 0x84B4 : MCOD_table_row54_col5_dw5 / MCOD_table_row54_col5_dw5
    uint8_t rsvd84b8[8];                                                    // 0x84B8 : rsvd_84b8 / rsvd_84b8
    uint32_t mcodTableRow54Col6Dw[5];                                       // 0x84C0 : MCOD_table_row54_col6_dw0 / MCOD_table_row54_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col6Dw5;                           // 0x84D4 : MCOD_table_row54_col6_dw5 / MCOD_table_row54_col6_dw5
    uint8_t rsvd84d8[8];                                                    // 0x84D8 : rsvd_84d8 / rsvd_84d8
    uint32_t mcodTableRow54Col7Dw[5];                                       // 0x84E0 : MCOD_table_row54_col7_dw0 / MCOD_table_row54_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow54Col7Dw5;                           // 0x84F4 : MCOD_table_row54_col7_dw5 / MCOD_table_row54_col7_dw5
    uint8_t rsvd84f8[8];                                                    // 0x84F8 : rsvd_84f8 / rsvd_84f8
    uint32_t mcodTableRow55Col0Dw[5];                                       // 0x8500 : MCOD_table_row55_col0_dw0 / MCOD_table_row55_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col0Dw5;                           // 0x8514 : MCOD_table_row55_col0_dw5 / MCOD_table_row55_col0_dw5
    uint8_t rsvd8518[8];                                                    // 0x8518 : rsvd_8518 / rsvd_8518
    uint32_t mcodTableRow55Col1Dw[5];                                       // 0x8520 : MCOD_table_row55_col1_dw0 / MCOD_table_row55_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col1Dw5;                           // 0x8534 : MCOD_table_row55_col1_dw5 / MCOD_table_row55_col1_dw5
    uint8_t rsvd8538[8];                                                    // 0x8538 : rsvd_8538 / rsvd_8538
    uint32_t mcodTableRow55Col2Dw[5];                                       // 0x8540 : MCOD_table_row55_col2_dw0 / MCOD_table_row55_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col2Dw5;                           // 0x8554 : MCOD_table_row55_col2_dw5 / MCOD_table_row55_col2_dw5
    uint8_t rsvd8558[8];                                                    // 0x8558 : rsvd_8558 / rsvd_8558
    uint32_t mcodTableRow55Col3Dw[5];                                       // 0x8560 : MCOD_table_row55_col3_dw0 / MCOD_table_row55_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col3Dw5;                           // 0x8574 : MCOD_table_row55_col3_dw5 / MCOD_table_row55_col3_dw5
    uint8_t rsvd8578[8];                                                    // 0x8578 : rsvd_8578 / rsvd_8578
    uint32_t mcodTableRow55Col4Dw[5];                                       // 0x8580 : MCOD_table_row55_col4_dw0 / MCOD_table_row55_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col4Dw5;                           // 0x8594 : MCOD_table_row55_col4_dw5 / MCOD_table_row55_col4_dw5
    uint8_t rsvd8598[8];                                                    // 0x8598 : rsvd_8598 / rsvd_8598
    uint32_t mcodTableRow55Col5Dw[5];                                       // 0x85A0 : MCOD_table_row55_col5_dw0 / MCOD_table_row55_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col5Dw5;                           // 0x85B4 : MCOD_table_row55_col5_dw5 / MCOD_table_row55_col5_dw5
    uint8_t rsvd85b8[8];                                                    // 0x85B8 : rsvd_85b8 / rsvd_85b8
    uint32_t mcodTableRow55Col6Dw[5];                                       // 0x85C0 : MCOD_table_row55_col6_dw0 / MCOD_table_row55_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col6Dw5;                           // 0x85D4 : MCOD_table_row55_col6_dw5 / MCOD_table_row55_col6_dw5
    uint8_t rsvd85d8[8];                                                    // 0x85D8 : rsvd_85d8 / rsvd_85d8
    uint32_t mcodTableRow55Col7Dw[5];                                       // 0x85E0 : MCOD_table_row55_col7_dw0 / MCOD_table_row55_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow55Col7Dw5;                           // 0x85F4 : MCOD_table_row55_col7_dw5 / MCOD_table_row55_col7_dw5
    uint8_t rsvd85f8[8];                                                    // 0x85F8 : rsvd_85f8 / rsvd_85f8
    uint32_t mcodTableRow56Col0Dw[5];                                       // 0x8600 : MCOD_table_row56_col0_dw0 / MCOD_table_row56_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col0Dw5;                           // 0x8614 : MCOD_table_row56_col0_dw5 / MCOD_table_row56_col0_dw5
    uint8_t rsvd8618[8];                                                    // 0x8618 : rsvd_8618 / rsvd_8618
    uint32_t mcodTableRow56Col1Dw[5];                                       // 0x8620 : MCOD_table_row56_col1_dw0 / MCOD_table_row56_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col1Dw5;                           // 0x8634 : MCOD_table_row56_col1_dw5 / MCOD_table_row56_col1_dw5
    uint8_t rsvd8638[8];                                                    // 0x8638 : rsvd_8638 / rsvd_8638
    uint32_t mcodTableRow56Col2Dw[5];                                       // 0x8640 : MCOD_table_row56_col2_dw0 / MCOD_table_row56_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col2Dw5;                           // 0x8654 : MCOD_table_row56_col2_dw5 / MCOD_table_row56_col2_dw5
    uint8_t rsvd8658[8];                                                    // 0x8658 : rsvd_8658 / rsvd_8658
    uint32_t mcodTableRow56Col3Dw[5];                                       // 0x8660 : MCOD_table_row56_col3_dw0 / MCOD_table_row56_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col3Dw5;                           // 0x8674 : MCOD_table_row56_col3_dw5 / MCOD_table_row56_col3_dw5
    uint8_t rsvd8678[8];                                                    // 0x8678 : rsvd_8678 / rsvd_8678
    uint32_t mcodTableRow56Col4Dw[5];                                       // 0x8680 : MCOD_table_row56_col4_dw0 / MCOD_table_row56_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col4Dw5;                           // 0x8694 : MCOD_table_row56_col4_dw5 / MCOD_table_row56_col4_dw5
    uint8_t rsvd8698[8];                                                    // 0x8698 : rsvd_8698 / rsvd_8698
    uint32_t mcodTableRow56Col5Dw[5];                                       // 0x86A0 : MCOD_table_row56_col5_dw0 / MCOD_table_row56_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col5Dw5;                           // 0x86B4 : MCOD_table_row56_col5_dw5 / MCOD_table_row56_col5_dw5
    uint8_t rsvd86b8[8];                                                    // 0x86B8 : rsvd_86b8 / rsvd_86b8
    uint32_t mcodTableRow56Col6Dw[5];                                       // 0x86C0 : MCOD_table_row56_col6_dw0 / MCOD_table_row56_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col6Dw5;                           // 0x86D4 : MCOD_table_row56_col6_dw5 / MCOD_table_row56_col6_dw5
    uint8_t rsvd86d8[8];                                                    // 0x86D8 : rsvd_86d8 / rsvd_86d8
    uint32_t mcodTableRow56Col7Dw[5];                                       // 0x86E0 : MCOD_table_row56_col7_dw0 / MCOD_table_row56_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow56Col7Dw5;                           // 0x86F4 : MCOD_table_row56_col7_dw5 / MCOD_table_row56_col7_dw5
    uint8_t rsvd86f8[8];                                                    // 0x86F8 : rsvd_86f8 / rsvd_86f8
    uint32_t mcodTableRow57Col0Dw[5];                                       // 0x8700 : MCOD_table_row57_col0_dw0 / MCOD_table_row57_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col0Dw5;                           // 0x8714 : MCOD_table_row57_col0_dw5 / MCOD_table_row57_col0_dw5
    uint8_t rsvd8718[8];                                                    // 0x8718 : rsvd_8718 / rsvd_8718
    uint32_t mcodTableRow57Col1Dw[5];                                       // 0x8720 : MCOD_table_row57_col1_dw0 / MCOD_table_row57_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col1Dw5;                           // 0x8734 : MCOD_table_row57_col1_dw5 / MCOD_table_row57_col1_dw5
    uint8_t rsvd8738[8];                                                    // 0x8738 : rsvd_8738 / rsvd_8738
    uint32_t mcodTableRow57Col2Dw[5];                                       // 0x8740 : MCOD_table_row57_col2_dw0 / MCOD_table_row57_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col2Dw5;                           // 0x8754 : MCOD_table_row57_col2_dw5 / MCOD_table_row57_col2_dw5
    uint8_t rsvd8758[8];                                                    // 0x8758 : rsvd_8758 / rsvd_8758
    uint32_t mcodTableRow57Col3Dw[5];                                       // 0x8760 : MCOD_table_row57_col3_dw0 / MCOD_table_row57_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col3Dw5;                           // 0x8774 : MCOD_table_row57_col3_dw5 / MCOD_table_row57_col3_dw5
    uint8_t rsvd8778[8];                                                    // 0x8778 : rsvd_8778 / rsvd_8778
    uint32_t mcodTableRow57Col4Dw[5];                                       // 0x8780 : MCOD_table_row57_col4_dw0 / MCOD_table_row57_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col4Dw5;                           // 0x8794 : MCOD_table_row57_col4_dw5 / MCOD_table_row57_col4_dw5
    uint8_t rsvd8798[8];                                                    // 0x8798 : rsvd_8798 / rsvd_8798
    uint32_t mcodTableRow57Col5Dw[5];                                       // 0x87A0 : MCOD_table_row57_col5_dw0 / MCOD_table_row57_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col5Dw5;                           // 0x87B4 : MCOD_table_row57_col5_dw5 / MCOD_table_row57_col5_dw5
    uint8_t rsvd87b8[8];                                                    // 0x87B8 : rsvd_87b8 / rsvd_87b8
    uint32_t mcodTableRow57Col6Dw[5];                                       // 0x87C0 : MCOD_table_row57_col6_dw0 / MCOD_table_row57_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col6Dw5;                           // 0x87D4 : MCOD_table_row57_col6_dw5 / MCOD_table_row57_col6_dw5
    uint8_t rsvd87d8[8];                                                    // 0x87D8 : rsvd_87d8 / rsvd_87d8
    uint32_t mcodTableRow57Col7Dw[5];                                       // 0x87E0 : MCOD_table_row57_col7_dw0 / MCOD_table_row57_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow57Col7Dw5;                           // 0x87F4 : MCOD_table_row57_col7_dw5 / MCOD_table_row57_col7_dw5
    uint8_t rsvd87f8[8];                                                    // 0x87F8 : rsvd_87f8 / rsvd_87f8
    uint32_t mcodTableRow58Col0Dw[5];                                       // 0x8800 : MCOD_table_row58_col0_dw0 / MCOD_table_row58_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col0Dw5;                           // 0x8814 : MCOD_table_row58_col0_dw5 / MCOD_table_row58_col0_dw5
    uint8_t rsvd8818[8];                                                    // 0x8818 : rsvd_8818 / rsvd_8818
    uint32_t mcodTableRow58Col1Dw[5];                                       // 0x8820 : MCOD_table_row58_col1_dw0 / MCOD_table_row58_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col1Dw5;                           // 0x8834 : MCOD_table_row58_col1_dw5 / MCOD_table_row58_col1_dw5
    uint8_t rsvd8838[8];                                                    // 0x8838 : rsvd_8838 / rsvd_8838
    uint32_t mcodTableRow58Col2Dw[5];                                       // 0x8840 : MCOD_table_row58_col2_dw0 / MCOD_table_row58_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col2Dw5;                           // 0x8854 : MCOD_table_row58_col2_dw5 / MCOD_table_row58_col2_dw5
    uint8_t rsvd8858[8];                                                    // 0x8858 : rsvd_8858 / rsvd_8858
    uint32_t mcodTableRow58Col3Dw[5];                                       // 0x8860 : MCOD_table_row58_col3_dw0 / MCOD_table_row58_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col3Dw5;                           // 0x8874 : MCOD_table_row58_col3_dw5 / MCOD_table_row58_col3_dw5
    uint8_t rsvd8878[8];                                                    // 0x8878 : rsvd_8878 / rsvd_8878
    uint32_t mcodTableRow58Col4Dw[5];                                       // 0x8880 : MCOD_table_row58_col4_dw0 / MCOD_table_row58_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col4Dw5;                           // 0x8894 : MCOD_table_row58_col4_dw5 / MCOD_table_row58_col4_dw5
    uint8_t rsvd8898[8];                                                    // 0x8898 : rsvd_8898 / rsvd_8898
    uint32_t mcodTableRow58Col5Dw[5];                                       // 0x88A0 : MCOD_table_row58_col5_dw0 / MCOD_table_row58_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col5Dw5;                           // 0x88B4 : MCOD_table_row58_col5_dw5 / MCOD_table_row58_col5_dw5
    uint8_t rsvd88b8[8];                                                    // 0x88B8 : rsvd_88b8 / rsvd_88b8
    uint32_t mcodTableRow58Col6Dw[5];                                       // 0x88C0 : MCOD_table_row58_col6_dw0 / MCOD_table_row58_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col6Dw5;                           // 0x88D4 : MCOD_table_row58_col6_dw5 / MCOD_table_row58_col6_dw5
    uint8_t rsvd88d8[8];                                                    // 0x88D8 : rsvd_88d8 / rsvd_88d8
    uint32_t mcodTableRow58Col7Dw[5];                                       // 0x88E0 : MCOD_table_row58_col7_dw0 / MCOD_table_row58_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow58Col7Dw5;                           // 0x88F4 : MCOD_table_row58_col7_dw5 / MCOD_table_row58_col7_dw5
    uint8_t rsvd88f8[8];                                                    // 0x88F8 : rsvd_88f8 / rsvd_88f8
    uint32_t mcodTableRow59Col0Dw[5];                                       // 0x8900 : MCOD_table_row59_col0_dw0 / MCOD_table_row59_col0_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col0Dw5;                           // 0x8914 : MCOD_table_row59_col0_dw5 / MCOD_table_row59_col0_dw5
    uint8_t rsvd8918[8];                                                    // 0x8918 : rsvd_8918 / rsvd_8918
    uint32_t mcodTableRow59Col1Dw[5];                                       // 0x8920 : MCOD_table_row59_col1_dw0 / MCOD_table_row59_col1_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col1Dw5;                           // 0x8934 : MCOD_table_row59_col1_dw5 / MCOD_table_row59_col1_dw5
    uint8_t rsvd8938[8];                                                    // 0x8938 : rsvd_8938 / rsvd_8938
    uint32_t mcodTableRow59Col2Dw[5];                                       // 0x8940 : MCOD_table_row59_col2_dw0 / MCOD_table_row59_col2_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col2Dw5;                           // 0x8954 : MCOD_table_row59_col2_dw5 / MCOD_table_row59_col2_dw5
    uint8_t rsvd8958[8];                                                    // 0x8958 : rsvd_8958 / rsvd_8958
    uint32_t mcodTableRow59Col3Dw[5];                                       // 0x8960 : MCOD_table_row59_col3_dw0 / MCOD_table_row59_col3_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col3Dw5;                           // 0x8974 : MCOD_table_row59_col3_dw5 / MCOD_table_row59_col3_dw5
    uint8_t rsvd8978[8];                                                    // 0x8978 : rsvd_8978 / rsvd_8978
    uint32_t mcodTableRow59Col4Dw[5];                                       // 0x8980 : MCOD_table_row59_col4_dw0 / MCOD_table_row59_col4_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col4Dw5;                           // 0x8994 : MCOD_table_row59_col4_dw5 / MCOD_table_row59_col4_dw5
    uint8_t rsvd8998[8];                                                    // 0x8998 : rsvd_8998 / rsvd_8998
    uint32_t mcodTableRow59Col5Dw[5];                                       // 0x89A0 : MCOD_table_row59_col5_dw0 / MCOD_table_row59_col5_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col5Dw5;                           // 0x89B4 : MCOD_table_row59_col5_dw5 / MCOD_table_row59_col5_dw5
    uint8_t rsvd89b8[8];                                                    // 0x89B8 : rsvd_89b8 / rsvd_89b8
    uint32_t mcodTableRow59Col6Dw[5];                                       // 0x89C0 : MCOD_table_row59_col6_dw0 / MCOD_table_row59_col6_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col6Dw5;                           // 0x89D4 : MCOD_table_row59_col6_dw5 / MCOD_table_row59_col6_dw5
    uint8_t rsvd89d8[8];                                                    // 0x89D8 : rsvd_89d8 / rsvd_89d8
    uint32_t mcodTableRow59Col7Dw[5];                                       // 0x89E0 : MCOD_table_row59_col7_dw0 / MCOD_table_row59_col7_dw0
    McodTableRow0Col0Dw5_t mcodTableRow59Col7Dw5;                           // 0x89F4 : MCOD_table_row59_col7_dw5 / MCOD_table_row59_col7_dw5
    uint8_t rsvd89f8[8];                                                    // 0x89F8 : rsvd_89f8 / rsvd_89f8
    uint32_t mcodTableRow5aCol0Dw[5];                                       // 0x8A00 : MCOD_table_row5a_col0_dw0 / MCOD_table_row5a_col0_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol0Dw5;                          // 0x8A14 : MCOD_table_row5a_col0_dw5 / MCOD_table_row5a_col0_dw5
    uint8_t rsvd8a18[8];                                                    // 0x8A18 : rsvd_8a18 / rsvd_8a18
    uint32_t mcodTableRow5aCol1Dw[5];                                       // 0x8A20 : MCOD_table_row5a_col1_dw0 / MCOD_table_row5a_col1_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol1Dw5;                          // 0x8A34 : MCOD_table_row5a_col1_dw5 / MCOD_table_row5a_col1_dw5
    uint8_t rsvd8a38[8];                                                    // 0x8A38 : rsvd_8a38 / rsvd_8a38
    uint32_t mcodTableRow5aCol2Dw[5];                                       // 0x8A40 : MCOD_table_row5a_col2_dw0 / MCOD_table_row5a_col2_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol2Dw5;                          // 0x8A54 : MCOD_table_row5a_col2_dw5 / MCOD_table_row5a_col2_dw5
    uint8_t rsvd8a58[8];                                                    // 0x8A58 : rsvd_8a58 / rsvd_8a58
    uint32_t mcodTableRow5aCol3Dw[5];                                       // 0x8A60 : MCOD_table_row5a_col3_dw0 / MCOD_table_row5a_col3_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol3Dw5;                          // 0x8A74 : MCOD_table_row5a_col3_dw5 / MCOD_table_row5a_col3_dw5
    uint8_t rsvd8a78[8];                                                    // 0x8A78 : rsvd_8a78 / rsvd_8a78
    uint32_t mcodTableRow5aCol4Dw[5];                                       // 0x8A80 : MCOD_table_row5a_col4_dw0 / MCOD_table_row5a_col4_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol4Dw5;                          // 0x8A94 : MCOD_table_row5a_col4_dw5 / MCOD_table_row5a_col4_dw5
    uint8_t rsvd8a98[8];                                                    // 0x8A98 : rsvd_8a98 / rsvd_8a98
    uint32_t mcodTableRow5aCol5Dw[5];                                       // 0x8AA0 : MCOD_table_row5a_col5_dw0 / MCOD_table_row5a_col5_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol5Dw5;                          // 0x8AB4 : MCOD_table_row5a_col5_dw5 / MCOD_table_row5a_col5_dw5
    uint8_t rsvd8ab8[8];                                                    // 0x8AB8 : rsvd_8ab8 / rsvd_8ab8
    uint32_t mcodTableRow5aCol6Dw[5];                                       // 0x8AC0 : MCOD_table_row5a_col6_dw0 / MCOD_table_row5a_col6_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol6Dw5;                          // 0x8AD4 : MCOD_table_row5a_col6_dw5 / MCOD_table_row5a_col6_dw5
    uint8_t rsvd8ad8[8];                                                    // 0x8AD8 : rsvd_8ad8 / rsvd_8ad8
    uint32_t mcodTableRow5aCol7Dw[5];                                       // 0x8AE0 : MCOD_table_row5a_col7_dw0 / MCOD_table_row5a_col7_dw0
    McodTableRow1aCol0Dw5_t mcodTableRow5aCol7Dw5;                          // 0x8AF4 : MCOD_table_row5a_col7_dw5 / MCOD_table_row5a_col7_dw5
    uint8_t rsvd8af8[8];                                                    // 0x8AF8 : rsvd_8af8 / rsvd_8af8
    uint32_t mcodTableRow5bCol0Dw[5];                                       // 0x8B00 : MCOD_table_row5b_col0_dw0 / MCOD_table_row5b_col0_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol0Dw5;                          // 0x8B14 : MCOD_table_row5b_col0_dw5 / MCOD_table_row5b_col0_dw5
    uint8_t rsvd8b18[8];                                                    // 0x8B18 : rsvd_8b18 / rsvd_8b18
    uint32_t mcodTableRow5bCol1Dw[5];                                       // 0x8B20 : MCOD_table_row5b_col1_dw0 / MCOD_table_row5b_col1_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol1Dw5;                          // 0x8B34 : MCOD_table_row5b_col1_dw5 / MCOD_table_row5b_col1_dw5
    uint8_t rsvd8b38[8];                                                    // 0x8B38 : rsvd_8b38 / rsvd_8b38
    uint32_t mcodTableRow5bCol2Dw[5];                                       // 0x8B40 : MCOD_table_row5b_col2_dw0 / MCOD_table_row5b_col2_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol2Dw5;                          // 0x8B54 : MCOD_table_row5b_col2_dw5 / MCOD_table_row5b_col2_dw5
    uint8_t rsvd8b58[8];                                                    // 0x8B58 : rsvd_8b58 / rsvd_8b58
    uint32_t mcodTableRow5bCol3Dw[5];                                       // 0x8B60 : MCOD_table_row5b_col3_dw0 / MCOD_table_row5b_col3_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol3Dw5;                          // 0x8B74 : MCOD_table_row5b_col3_dw5 / MCOD_table_row5b_col3_dw5
    uint8_t rsvd8b78[8];                                                    // 0x8B78 : rsvd_8b78 / rsvd_8b78
    uint32_t mcodTableRow5bCol4Dw[5];                                       // 0x8B80 : MCOD_table_row5b_col4_dw0 / MCOD_table_row5b_col4_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol4Dw5;                          // 0x8B94 : MCOD_table_row5b_col4_dw5 / MCOD_table_row5b_col4_dw5
    uint8_t rsvd8b98[8];                                                    // 0x8B98 : rsvd_8b98 / rsvd_8b98
    uint32_t mcodTableRow5bCol5Dw[5];                                       // 0x8BA0 : MCOD_table_row5b_col5_dw0 / MCOD_table_row5b_col5_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol5Dw5;                          // 0x8BB4 : MCOD_table_row5b_col5_dw5 / MCOD_table_row5b_col5_dw5
    uint8_t rsvd8bb8[8];                                                    // 0x8BB8 : rsvd_8bb8 / rsvd_8bb8
    uint32_t mcodTableRow5bCol6Dw[5];                                       // 0x8BC0 : MCOD_table_row5b_col6_dw0 / MCOD_table_row5b_col6_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol6Dw5;                          // 0x8BD4 : MCOD_table_row5b_col6_dw5 / MCOD_table_row5b_col6_dw5
    uint8_t rsvd8bd8[8];                                                    // 0x8BD8 : rsvd_8bd8 / rsvd_8bd8
    uint32_t mcodTableRow5bCol7Dw[5];                                       // 0x8BE0 : MCOD_table_row5b_col7_dw0 / MCOD_table_row5b_col7_dw0
    McodTableRow1bCol0Dw5_t mcodTableRow5bCol7Dw5;                          // 0x8BF4 : MCOD_table_row5b_col7_dw5 / MCOD_table_row5b_col7_dw5
    uint8_t rsvd8bf8[8];                                                    // 0x8BF8 : rsvd_8bf8 / rsvd_8bf8
    uint32_t mcodTableRow5cCol0Dw[5];                                       // 0x8C00 : MCOD_table_row5c_col0_dw0 / MCOD_table_row5c_col0_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol0Dw5;                          // 0x8C14 : MCOD_table_row5c_col0_dw5 / MCOD_table_row5c_col0_dw5
    uint8_t rsvd8c18[8];                                                    // 0x8C18 : rsvd_8c18 / rsvd_8c18
    uint32_t mcodTableRow5cCol1Dw[5];                                       // 0x8C20 : MCOD_table_row5c_col1_dw0 / MCOD_table_row5c_col1_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol1Dw5;                          // 0x8C34 : MCOD_table_row5c_col1_dw5 / MCOD_table_row5c_col1_dw5
    uint8_t rsvd8c38[8];                                                    // 0x8C38 : rsvd_8c38 / rsvd_8c38
    uint32_t mcodTableRow5cCol2Dw[5];                                       // 0x8C40 : MCOD_table_row5c_col2_dw0 / MCOD_table_row5c_col2_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol2Dw5;                          // 0x8C54 : MCOD_table_row5c_col2_dw5 / MCOD_table_row5c_col2_dw5
    uint8_t rsvd8c58[8];                                                    // 0x8C58 : rsvd_8c58 / rsvd_8c58
    uint32_t mcodTableRow5cCol3Dw[5];                                       // 0x8C60 : MCOD_table_row5c_col3_dw0 / MCOD_table_row5c_col3_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol3Dw5;                          // 0x8C74 : MCOD_table_row5c_col3_dw5 / MCOD_table_row5c_col3_dw5
    uint8_t rsvd8c78[8];                                                    // 0x8C78 : rsvd_8c78 / rsvd_8c78
    uint32_t mcodTableRow5cCol4Dw[5];                                       // 0x8C80 : MCOD_table_row5c_col4_dw0 / MCOD_table_row5c_col4_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol4Dw5;                          // 0x8C94 : MCOD_table_row5c_col4_dw5 / MCOD_table_row5c_col4_dw5
    uint8_t rsvd8c98[8];                                                    // 0x8C98 : rsvd_8c98 / rsvd_8c98
    uint32_t mcodTableRow5cCol5Dw[5];                                       // 0x8CA0 : MCOD_table_row5c_col5_dw0 / MCOD_table_row5c_col5_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol5Dw5;                          // 0x8CB4 : MCOD_table_row5c_col5_dw5 / MCOD_table_row5c_col5_dw5
    uint8_t rsvd8cb8[8];                                                    // 0x8CB8 : rsvd_8cb8 / rsvd_8cb8
    uint32_t mcodTableRow5cCol6Dw[5];                                       // 0x8CC0 : MCOD_table_row5c_col6_dw0 / MCOD_table_row5c_col6_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol6Dw5;                          // 0x8CD4 : MCOD_table_row5c_col6_dw5 / MCOD_table_row5c_col6_dw5
    uint8_t rsvd8cd8[8];                                                    // 0x8CD8 : rsvd_8cd8 / rsvd_8cd8
    uint32_t mcodTableRow5cCol7Dw[5];                                       // 0x8CE0 : MCOD_table_row5c_col7_dw0 / MCOD_table_row5c_col7_dw0
    McodTableRow1cCol0Dw5_t mcodTableRow5cCol7Dw5;                          // 0x8CF4 : MCOD_table_row5c_col7_dw5 / MCOD_table_row5c_col7_dw5
    uint8_t rsvd8cf8[8];                                                    // 0x8CF8 : rsvd_8cf8 / rsvd_8cf8
    uint32_t mcodTableRow5dCol0Dw[5];                                       // 0x8D00 : MCOD_table_row5d_col0_dw0 / MCOD_table_row5d_col0_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol0Dw5;                          // 0x8D14 : MCOD_table_row5d_col0_dw5 / MCOD_table_row5d_col0_dw5
    uint8_t rsvd8d18[8];                                                    // 0x8D18 : rsvd_8d18 / rsvd_8d18
    uint32_t mcodTableRow5dCol1Dw[5];                                       // 0x8D20 : MCOD_table_row5d_col1_dw0 / MCOD_table_row5d_col1_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol1Dw5;                          // 0x8D34 : MCOD_table_row5d_col1_dw5 / MCOD_table_row5d_col1_dw5
    uint8_t rsvd8d38[8];                                                    // 0x8D38 : rsvd_8d38 / rsvd_8d38
    uint32_t mcodTableRow5dCol2Dw[5];                                       // 0x8D40 : MCOD_table_row5d_col2_dw0 / MCOD_table_row5d_col2_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol2Dw5;                          // 0x8D54 : MCOD_table_row5d_col2_dw5 / MCOD_table_row5d_col2_dw5
    uint8_t rsvd8d58[8];                                                    // 0x8D58 : rsvd_8d58 / rsvd_8d58
    uint32_t mcodTableRow5dCol3Dw[5];                                       // 0x8D60 : MCOD_table_row5d_col3_dw0 / MCOD_table_row5d_col3_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol3Dw5;                          // 0x8D74 : MCOD_table_row5d_col3_dw5 / MCOD_table_row5d_col3_dw5
    uint8_t rsvd8d78[8];                                                    // 0x8D78 : rsvd_8d78 / rsvd_8d78
    uint32_t mcodTableRow5dCol4Dw[5];                                       // 0x8D80 : MCOD_table_row5d_col4_dw0 / MCOD_table_row5d_col4_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol4Dw5;                          // 0x8D94 : MCOD_table_row5d_col4_dw5 / MCOD_table_row5d_col4_dw5
    uint8_t rsvd8d98[8];                                                    // 0x8D98 : rsvd_8d98 / rsvd_8d98
    uint32_t mcodTableRow5dCol5Dw[5];                                       // 0x8DA0 : MCOD_table_row5d_col5_dw0 / MCOD_table_row5d_col5_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol5Dw5;                          // 0x8DB4 : MCOD_table_row5d_col5_dw5 / MCOD_table_row5d_col5_dw5
    uint8_t rsvd8db8[8];                                                    // 0x8DB8 : rsvd_8db8 / rsvd_8db8
    uint32_t mcodTableRow5dCol6Dw[5];                                       // 0x8DC0 : MCOD_table_row5d_col6_dw0 / MCOD_table_row5d_col6_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol6Dw5;                          // 0x8DD4 : MCOD_table_row5d_col6_dw5 / MCOD_table_row5d_col6_dw5
    uint8_t rsvd8dd8[8];                                                    // 0x8DD8 : rsvd_8dd8 / rsvd_8dd8
    uint32_t mcodTableRow5dCol7Dw[5];                                       // 0x8DE0 : MCOD_table_row5d_col7_dw0 / MCOD_table_row5d_col7_dw0
    McodTableRow1dCol0Dw5_t mcodTableRow5dCol7Dw5;                          // 0x8DF4 : MCOD_table_row5d_col7_dw5 / MCOD_table_row5d_col7_dw5
    uint8_t rsvd8df8[8];                                                    // 0x8DF8 : rsvd_8df8 / rsvd_8df8
    uint32_t mcodTableRow5eCol0Dw[5];                                       // 0x8E00 : MCOD_table_row5e_col0_dw0 / MCOD_table_row5e_col0_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol0Dw5;                          // 0x8E14 : MCOD_table_row5e_col0_dw5 / MCOD_table_row5e_col0_dw5
    uint8_t rsvd8e18[8];                                                    // 0x8E18 : rsvd_8e18 / rsvd_8e18
    uint32_t mcodTableRow5eCol1Dw[5];                                       // 0x8E20 : MCOD_table_row5e_col1_dw0 / MCOD_table_row5e_col1_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol1Dw5;                          // 0x8E34 : MCOD_table_row5e_col1_dw5 / MCOD_table_row5e_col1_dw5
    uint8_t rsvd8e38[8];                                                    // 0x8E38 : rsvd_8e38 / rsvd_8e38
    uint32_t mcodTableRow5eCol2Dw[5];                                       // 0x8E40 : MCOD_table_row5e_col2_dw0 / MCOD_table_row5e_col2_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol2Dw5;                          // 0x8E54 : MCOD_table_row5e_col2_dw5 / MCOD_table_row5e_col2_dw5
    uint8_t rsvd8e58[8];                                                    // 0x8E58 : rsvd_8e58 / rsvd_8e58
    uint32_t mcodTableRow5eCol3Dw[5];                                       // 0x8E60 : MCOD_table_row5e_col3_dw0 / MCOD_table_row5e_col3_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol3Dw5;                          // 0x8E74 : MCOD_table_row5e_col3_dw5 / MCOD_table_row5e_col3_dw5
    uint8_t rsvd8e78[8];                                                    // 0x8E78 : rsvd_8e78 / rsvd_8e78
    uint32_t mcodTableRow5eCol4Dw[5];                                       // 0x8E80 : MCOD_table_row5e_col4_dw0 / MCOD_table_row5e_col4_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol4Dw5;                          // 0x8E94 : MCOD_table_row5e_col4_dw5 / MCOD_table_row5e_col4_dw5
    uint8_t rsvd8e98[8];                                                    // 0x8E98 : rsvd_8e98 / rsvd_8e98
    uint32_t mcodTableRow5eCol5Dw[5];                                       // 0x8EA0 : MCOD_table_row5e_col5_dw0 / MCOD_table_row5e_col5_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol5Dw5;                          // 0x8EB4 : MCOD_table_row5e_col5_dw5 / MCOD_table_row5e_col5_dw5
    uint8_t rsvd8eb8[8];                                                    // 0x8EB8 : rsvd_8eb8 / rsvd_8eb8
    uint32_t mcodTableRow5eCol6Dw[5];                                       // 0x8EC0 : MCOD_table_row5e_col6_dw0 / MCOD_table_row5e_col6_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol6Dw5;                          // 0x8ED4 : MCOD_table_row5e_col6_dw5 / MCOD_table_row5e_col6_dw5
    uint8_t rsvd8ed8[8];                                                    // 0x8ED8 : rsvd_8ed8 / rsvd_8ed8
    uint32_t mcodTableRow5eCol7Dw[5];                                       // 0x8EE0 : MCOD_table_row5e_col7_dw0 / MCOD_table_row5e_col7_dw0
    McodTableRow1eCol0Dw5_t mcodTableRow5eCol7Dw5;                          // 0x8EF4 : MCOD_table_row5e_col7_dw5 / MCOD_table_row5e_col7_dw5
    uint8_t rsvd8ef8[8];                                                    // 0x8EF8 : rsvd_8ef8 / rsvd_8ef8
    uint32_t mcodTableRow5fCol0Dw[5];                                       // 0x8F00 : MCOD_table_row5f_col0_dw0 / MCOD_table_row5f_col0_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol0Dw5;                          // 0x8F14 : MCOD_table_row5f_col0_dw5 / MCOD_table_row5f_col0_dw5
    uint8_t rsvd8f18[8];                                                    // 0x8F18 : rsvd_8f18 / rsvd_8f18
    uint32_t mcodTableRow5fCol1Dw[5];                                       // 0x8F20 : MCOD_table_row5f_col1_dw0 / MCOD_table_row5f_col1_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol1Dw5;                          // 0x8F34 : MCOD_table_row5f_col1_dw5 / MCOD_table_row5f_col1_dw5
    uint8_t rsvd8f38[8];                                                    // 0x8F38 : rsvd_8f38 / rsvd_8f38
    uint32_t mcodTableRow5fCol2Dw[5];                                       // 0x8F40 : MCOD_table_row5f_col2_dw0 / MCOD_table_row5f_col2_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol2Dw5;                          // 0x8F54 : MCOD_table_row5f_col2_dw5 / MCOD_table_row5f_col2_dw5
    uint8_t rsvd8f58[8];                                                    // 0x8F58 : rsvd_8f58 / rsvd_8f58
    uint32_t mcodTableRow5fCol3Dw[5];                                       // 0x8F60 : MCOD_table_row5f_col3_dw0 / MCOD_table_row5f_col3_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol3Dw5;                          // 0x8F74 : MCOD_table_row5f_col3_dw5 / MCOD_table_row5f_col3_dw5
    uint8_t rsvd8f78[8];                                                    // 0x8F78 : rsvd_8f78 / rsvd_8f78
    uint32_t mcodTableRow5fCol4Dw[5];                                       // 0x8F80 : MCOD_table_row5f_col4_dw0 / MCOD_table_row5f_col4_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol4Dw5;                          // 0x8F94 : MCOD_table_row5f_col4_dw5 / MCOD_table_row5f_col4_dw5
    uint8_t rsvd8f98[8];                                                    // 0x8F98 : rsvd_8f98 / rsvd_8f98
    uint32_t mcodTableRow5fCol5Dw[5];                                       // 0x8FA0 : MCOD_table_row5f_col5_dw0 / MCOD_table_row5f_col5_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol5Dw5;                          // 0x8FB4 : MCOD_table_row5f_col5_dw5 / MCOD_table_row5f_col5_dw5
    uint8_t rsvd8fb8[8];                                                    // 0x8FB8 : rsvd_8fb8 / rsvd_8fb8
    uint32_t mcodTableRow5fCol6Dw[5];                                       // 0x8FC0 : MCOD_table_row5f_col6_dw0 / MCOD_table_row5f_col6_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol6Dw5;                          // 0x8FD4 : MCOD_table_row5f_col6_dw5 / MCOD_table_row5f_col6_dw5
    uint8_t rsvd8fd8[8];                                                    // 0x8FD8 : rsvd_8fd8 / rsvd_8fd8
    uint32_t mcodTableRow5fCol7Dw[5];                                       // 0x8FE0 : MCOD_table_row5f_col7_dw0 / MCOD_table_row5f_col7_dw0
    McodTableRow1fCol0Dw5_t mcodTableRow5fCol7Dw5;                          // 0x8FF4 : MCOD_table_row5f_col7_dw5 / MCOD_table_row5f_col7_dw5
} Mcod_t;

COMPILE_ASSERT(offsetof(Mcod_t,mcodConfig0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodConfig1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodLbaLast0LbaLast0)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodLbaLast1LbaLast1)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableAddress)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableDataData)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodMpReset)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodStatus6)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodSeqNum)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodSearchInfo)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodSbe)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodSbeLhit)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodDbe)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodDbeLhit)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodDbeSbeCnt)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodMaxConfig)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodRamStatus)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodDbeIntrMask)==0x101C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodSbeIntrMask)==0x1020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodBusIntrMask)==0x1024,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodIntrClr)==0x102C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodIntrStatus)==0x1030,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col0Dw)==0x3000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col1Dw)==0x3020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col2Dw)==0x3040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col3Dw)==0x3060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col4Dw)==0x3080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col5Dw)==0x30A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col6Dw)==0x30C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow0Col7Dw)==0x30E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col0Dw)==0x3100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col1Dw)==0x3120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col2Dw)==0x3140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col3Dw)==0x3160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col4Dw)==0x3180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col5Dw)==0x31A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col6Dw)==0x31C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1Col7Dw)==0x31E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col0Dw)==0x3200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col1Dw)==0x3220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col2Dw)==0x3240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col3Dw)==0x3260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col4Dw)==0x3280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col5Dw)==0x32A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col6Dw)==0x32C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2Col7Dw)==0x32E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col0Dw)==0x3300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col1Dw)==0x3320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col2Dw)==0x3340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col3Dw)==0x3360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col4Dw)==0x3380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col5Dw)==0x33A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col6Dw)==0x33C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3Col7Dw)==0x33E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col0Dw)==0x3400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col1Dw)==0x3420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col2Dw)==0x3440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col3Dw)==0x3460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col4Dw)==0x3480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col5Dw)==0x34A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col6Dw)==0x34C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4Col7Dw)==0x34E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col0Dw)==0x3500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col1Dw)==0x3520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col2Dw)==0x3540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col3Dw)==0x3560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col4Dw)==0x3580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col5Dw)==0x35A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col6Dw)==0x35C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5Col7Dw)==0x35E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col0Dw)==0x3600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col1Dw)==0x3620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col2Dw)==0x3640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col3Dw)==0x3660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col4Dw)==0x3680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col5Dw)==0x36A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col6Dw)==0x36C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow6Col7Dw)==0x36E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col0Dw)==0x3700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col1Dw)==0x3720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col2Dw)==0x3740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col3Dw)==0x3760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col4Dw)==0x3780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col5Dw)==0x37A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col6Dw)==0x37C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow7Col7Dw)==0x37E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col0Dw)==0x3800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col1Dw)==0x3820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col2Dw)==0x3840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col3Dw)==0x3860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col4Dw)==0x3880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col5Dw)==0x38A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col6Dw)==0x38C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow8Col7Dw)==0x38E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col0Dw)==0x3900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col1Dw)==0x3920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col2Dw)==0x3940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col3Dw)==0x3960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col4Dw)==0x3980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col5Dw)==0x39A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col6Dw)==0x39C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow9Col7Dw)==0x39E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol0Dw)==0x3A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol1Dw)==0x3A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol2Dw)==0x3A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol3Dw)==0x3A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol4Dw)==0x3A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol5Dw)==0x3AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol6Dw)==0x3AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowaCol7Dw)==0x3AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol0Dw)==0x3B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol1Dw)==0x3B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol2Dw)==0x3B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol3Dw)==0x3B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol4Dw)==0x3B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol5Dw)==0x3BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol6Dw)==0x3BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowbCol7Dw)==0x3BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol0Dw)==0x3C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol1Dw)==0x3C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol2Dw)==0x3C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol3Dw)==0x3C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol4Dw)==0x3C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol5Dw)==0x3CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol6Dw)==0x3CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowcCol7Dw)==0x3CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol0Dw)==0x3D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol1Dw)==0x3D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol2Dw)==0x3D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol3Dw)==0x3D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol4Dw)==0x3D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol5Dw)==0x3DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol6Dw)==0x3DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowdCol7Dw)==0x3DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol0Dw)==0x3E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol1Dw)==0x3E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol2Dw)==0x3E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol3Dw)==0x3E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol4Dw)==0x3E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol5Dw)==0x3EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol6Dw)==0x3EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRoweCol7Dw)==0x3EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol0Dw)==0x3F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol1Dw)==0x3F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol2Dw)==0x3F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol3Dw)==0x3F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol4Dw)==0x3F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol5Dw)==0x3FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol6Dw)==0x3FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRowfCol7Dw)==0x3FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col0Dw)==0x4000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col1Dw)==0x4020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col2Dw)==0x4040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col3Dw)==0x4060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col4Dw)==0x4080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col5Dw)==0x40A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col6Dw)==0x40C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow10Col7Dw)==0x40E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col0Dw)==0x4100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col1Dw)==0x4120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col2Dw)==0x4140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col3Dw)==0x4160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col4Dw)==0x4180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col5Dw)==0x41A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col6Dw)==0x41C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow11Col7Dw)==0x41E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col0Dw)==0x4200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col1Dw)==0x4220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col2Dw)==0x4240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col3Dw)==0x4260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col4Dw)==0x4280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col5Dw)==0x42A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col6Dw)==0x42C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow12Col7Dw)==0x42E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col0Dw)==0x4300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col1Dw)==0x4320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col2Dw)==0x4340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col3Dw)==0x4360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col4Dw)==0x4380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col5Dw)==0x43A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col6Dw)==0x43C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow13Col7Dw)==0x43E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col0Dw)==0x4400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col1Dw)==0x4420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col2Dw)==0x4440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col3Dw)==0x4460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col4Dw)==0x4480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col5Dw)==0x44A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col6Dw)==0x44C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow14Col7Dw)==0x44E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col0Dw)==0x4500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col1Dw)==0x4520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col2Dw)==0x4540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col3Dw)==0x4560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col4Dw)==0x4580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col5Dw)==0x45A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col6Dw)==0x45C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow15Col7Dw)==0x45E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col0Dw)==0x4600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col1Dw)==0x4620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col2Dw)==0x4640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col3Dw)==0x4660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col4Dw)==0x4680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col5Dw)==0x46A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col6Dw)==0x46C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow16Col7Dw)==0x46E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col0Dw)==0x4700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col1Dw)==0x4720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col2Dw)==0x4740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col3Dw)==0x4760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col4Dw)==0x4780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col5Dw)==0x47A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col6Dw)==0x47C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow17Col7Dw)==0x47E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col0Dw)==0x4800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col1Dw)==0x4820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col2Dw)==0x4840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col3Dw)==0x4860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col4Dw)==0x4880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col5Dw)==0x48A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col6Dw)==0x48C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow18Col7Dw)==0x48E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col0Dw)==0x4900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col1Dw)==0x4920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col2Dw)==0x4940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col3Dw)==0x4960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col4Dw)==0x4980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col5Dw)==0x49A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col6Dw)==0x49C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow19Col7Dw)==0x49E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol0Dw)==0x4A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol1Dw)==0x4A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol2Dw)==0x4A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol3Dw)==0x4A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol4Dw)==0x4A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol5Dw)==0x4AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol6Dw)==0x4AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1aCol7Dw)==0x4AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol0Dw)==0x4B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol1Dw)==0x4B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol2Dw)==0x4B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol3Dw)==0x4B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol4Dw)==0x4B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol5Dw)==0x4BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol6Dw)==0x4BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1bCol7Dw)==0x4BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol0Dw)==0x4C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol1Dw)==0x4C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol2Dw)==0x4C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol3Dw)==0x4C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol4Dw)==0x4C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol5Dw)==0x4CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol6Dw)==0x4CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1cCol7Dw)==0x4CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol0Dw)==0x4D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol1Dw)==0x4D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol2Dw)==0x4D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol3Dw)==0x4D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol4Dw)==0x4D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol5Dw)==0x4DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol6Dw)==0x4DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1dCol7Dw)==0x4DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol0Dw)==0x4E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol1Dw)==0x4E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol2Dw)==0x4E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol3Dw)==0x4E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol4Dw)==0x4E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol5Dw)==0x4EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol6Dw)==0x4EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1eCol7Dw)==0x4EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol0Dw)==0x4F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol1Dw)==0x4F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol2Dw)==0x4F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol3Dw)==0x4F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol4Dw)==0x4F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol5Dw)==0x4FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol6Dw)==0x4FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow1fCol7Dw)==0x4FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col0Dw)==0x5000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col1Dw)==0x5020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col2Dw)==0x5040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col3Dw)==0x5060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col4Dw)==0x5080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col5Dw)==0x50A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col6Dw)==0x50C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow20Col7Dw)==0x50E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col0Dw)==0x5100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col1Dw)==0x5120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col2Dw)==0x5140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col3Dw)==0x5160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col4Dw)==0x5180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col5Dw)==0x51A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col6Dw)==0x51C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow21Col7Dw)==0x51E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col0Dw)==0x5200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col1Dw)==0x5220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col2Dw)==0x5240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col3Dw)==0x5260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col4Dw)==0x5280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col5Dw)==0x52A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col6Dw)==0x52C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow22Col7Dw)==0x52E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col0Dw)==0x5300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col1Dw)==0x5320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col2Dw)==0x5340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col3Dw)==0x5360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col4Dw)==0x5380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col5Dw)==0x53A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col6Dw)==0x53C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow23Col7Dw)==0x53E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col0Dw)==0x5400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col1Dw)==0x5420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col2Dw)==0x5440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col3Dw)==0x5460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col4Dw)==0x5480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col5Dw)==0x54A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col6Dw)==0x54C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow24Col7Dw)==0x54E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col0Dw)==0x5500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col1Dw)==0x5520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col2Dw)==0x5540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col3Dw)==0x5560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col4Dw)==0x5580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col5Dw)==0x55A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col6Dw)==0x55C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow25Col7Dw)==0x55E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col0Dw)==0x5600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col1Dw)==0x5620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col2Dw)==0x5640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col3Dw)==0x5660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col4Dw)==0x5680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col5Dw)==0x56A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col6Dw)==0x56C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow26Col7Dw)==0x56E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col0Dw)==0x5700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col1Dw)==0x5720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col2Dw)==0x5740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col3Dw)==0x5760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col4Dw)==0x5780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col5Dw)==0x57A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col6Dw)==0x57C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow27Col7Dw)==0x57E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col0Dw)==0x5800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col1Dw)==0x5820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col2Dw)==0x5840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col3Dw)==0x5860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col4Dw)==0x5880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col5Dw)==0x58A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col6Dw)==0x58C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow28Col7Dw)==0x58E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col0Dw)==0x5900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col1Dw)==0x5920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col2Dw)==0x5940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col3Dw)==0x5960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col4Dw)==0x5980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col5Dw)==0x59A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col6Dw)==0x59C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow29Col7Dw)==0x59E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol0Dw)==0x5A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol1Dw)==0x5A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol2Dw)==0x5A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol3Dw)==0x5A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol4Dw)==0x5A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol5Dw)==0x5AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol6Dw)==0x5AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2aCol7Dw)==0x5AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol0Dw)==0x5B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol1Dw)==0x5B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol2Dw)==0x5B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol3Dw)==0x5B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol4Dw)==0x5B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol5Dw)==0x5BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol6Dw)==0x5BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2bCol7Dw)==0x5BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol0Dw)==0x5C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol1Dw)==0x5C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol2Dw)==0x5C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol3Dw)==0x5C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol4Dw)==0x5C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol5Dw)==0x5CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol6Dw)==0x5CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2cCol7Dw)==0x5CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol0Dw)==0x5D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol1Dw)==0x5D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol2Dw)==0x5D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol3Dw)==0x5D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol4Dw)==0x5D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol5Dw)==0x5DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol6Dw)==0x5DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2dCol7Dw)==0x5DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol0Dw)==0x5E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol1Dw)==0x5E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol2Dw)==0x5E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol3Dw)==0x5E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol4Dw)==0x5E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol5Dw)==0x5EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol6Dw)==0x5EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2eCol7Dw)==0x5EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol0Dw)==0x5F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol1Dw)==0x5F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol2Dw)==0x5F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol3Dw)==0x5F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol4Dw)==0x5F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol5Dw)==0x5FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol6Dw)==0x5FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow2fCol7Dw)==0x5FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col0Dw)==0x6000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col1Dw)==0x6020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col2Dw)==0x6040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col3Dw)==0x6060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col4Dw)==0x6080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col5Dw)==0x60A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col6Dw)==0x60C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow30Col7Dw)==0x60E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col0Dw)==0x6100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col1Dw)==0x6120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col2Dw)==0x6140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col3Dw)==0x6160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col4Dw)==0x6180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col5Dw)==0x61A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col6Dw)==0x61C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow31Col7Dw)==0x61E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col0Dw)==0x6200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col1Dw)==0x6220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col2Dw)==0x6240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col3Dw)==0x6260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col4Dw)==0x6280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col5Dw)==0x62A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col6Dw)==0x62C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow32Col7Dw)==0x62E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col0Dw)==0x6300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col1Dw)==0x6320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col2Dw)==0x6340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col3Dw)==0x6360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col4Dw)==0x6380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col5Dw)==0x63A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col6Dw)==0x63C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow33Col7Dw)==0x63E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col0Dw)==0x6400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col1Dw)==0x6420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col2Dw)==0x6440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col3Dw)==0x6460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col4Dw)==0x6480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col5Dw)==0x64A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col6Dw)==0x64C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow34Col7Dw)==0x64E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col0Dw)==0x6500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col1Dw)==0x6520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col2Dw)==0x6540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col3Dw)==0x6560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col4Dw)==0x6580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col5Dw)==0x65A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col6Dw)==0x65C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow35Col7Dw)==0x65E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col0Dw)==0x6600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col1Dw)==0x6620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col2Dw)==0x6640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col3Dw)==0x6660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col4Dw)==0x6680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col5Dw)==0x66A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col6Dw)==0x66C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow36Col7Dw)==0x66E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col0Dw)==0x6700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col1Dw)==0x6720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col2Dw)==0x6740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col3Dw)==0x6760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col4Dw)==0x6780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col5Dw)==0x67A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col6Dw)==0x67C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow37Col7Dw)==0x67E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col0Dw)==0x6800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col1Dw)==0x6820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col2Dw)==0x6840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col3Dw)==0x6860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col4Dw)==0x6880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col5Dw)==0x68A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col6Dw)==0x68C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow38Col7Dw)==0x68E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col0Dw)==0x6900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col1Dw)==0x6920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col2Dw)==0x6940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col3Dw)==0x6960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col4Dw)==0x6980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col5Dw)==0x69A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col6Dw)==0x69C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow39Col7Dw)==0x69E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol0Dw)==0x6A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol1Dw)==0x6A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol2Dw)==0x6A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol3Dw)==0x6A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol4Dw)==0x6A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol5Dw)==0x6AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol6Dw)==0x6AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3aCol7Dw)==0x6AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol0Dw)==0x6B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol1Dw)==0x6B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol2Dw)==0x6B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol3Dw)==0x6B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol4Dw)==0x6B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol5Dw)==0x6BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol6Dw)==0x6BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3bCol7Dw)==0x6BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol0Dw)==0x6C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol1Dw)==0x6C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol2Dw)==0x6C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol3Dw)==0x6C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol4Dw)==0x6C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol5Dw)==0x6CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol6Dw)==0x6CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3cCol7Dw)==0x6CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol0Dw)==0x6D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol1Dw)==0x6D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol2Dw)==0x6D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol3Dw)==0x6D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol4Dw)==0x6D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol5Dw)==0x6DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol6Dw)==0x6DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3dCol7Dw)==0x6DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol0Dw)==0x6E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol1Dw)==0x6E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol2Dw)==0x6E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol3Dw)==0x6E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol4Dw)==0x6E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol5Dw)==0x6EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol6Dw)==0x6EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3eCol7Dw)==0x6EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol0Dw)==0x6F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol1Dw)==0x6F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol2Dw)==0x6F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol3Dw)==0x6F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol4Dw)==0x6F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol5Dw)==0x6FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol6Dw)==0x6FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow3fCol7Dw)==0x6FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col0Dw)==0x7000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col1Dw)==0x7020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col2Dw)==0x7040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col3Dw)==0x7060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col4Dw)==0x7080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col5Dw)==0x70A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col6Dw)==0x70C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow40Col7Dw)==0x70E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col0Dw)==0x7100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col1Dw)==0x7120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col2Dw)==0x7140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col3Dw)==0x7160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col4Dw)==0x7180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col5Dw)==0x71A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col6Dw)==0x71C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow41Col7Dw)==0x71E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col0Dw)==0x7200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col1Dw)==0x7220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col2Dw)==0x7240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col3Dw)==0x7260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col4Dw)==0x7280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col5Dw)==0x72A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col6Dw)==0x72C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow42Col7Dw)==0x72E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col0Dw)==0x7300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col1Dw)==0x7320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col2Dw)==0x7340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col3Dw)==0x7360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col4Dw)==0x7380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col5Dw)==0x73A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col6Dw)==0x73C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow43Col7Dw)==0x73E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col0Dw)==0x7400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col1Dw)==0x7420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col2Dw)==0x7440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col3Dw)==0x7460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col4Dw)==0x7480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col5Dw)==0x74A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col6Dw)==0x74C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow44Col7Dw)==0x74E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col0Dw)==0x7500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col1Dw)==0x7520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col2Dw)==0x7540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col3Dw)==0x7560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col4Dw)==0x7580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col5Dw)==0x75A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col6Dw)==0x75C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow45Col7Dw)==0x75E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col0Dw)==0x7600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col1Dw)==0x7620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col2Dw)==0x7640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col3Dw)==0x7660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col4Dw)==0x7680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col5Dw)==0x76A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col6Dw)==0x76C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow46Col7Dw)==0x76E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col0Dw)==0x7700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col1Dw)==0x7720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col2Dw)==0x7740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col3Dw)==0x7760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col4Dw)==0x7780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col5Dw)==0x77A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col6Dw)==0x77C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow47Col7Dw)==0x77E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col0Dw)==0x7800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col1Dw)==0x7820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col2Dw)==0x7840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col3Dw)==0x7860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col4Dw)==0x7880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col5Dw)==0x78A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col6Dw)==0x78C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow48Col7Dw)==0x78E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col0Dw)==0x7900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col1Dw)==0x7920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col2Dw)==0x7940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col3Dw)==0x7960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col4Dw)==0x7980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col5Dw)==0x79A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col6Dw)==0x79C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow49Col7Dw)==0x79E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol0Dw)==0x7A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol1Dw)==0x7A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol2Dw)==0x7A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol3Dw)==0x7A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol4Dw)==0x7A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol5Dw)==0x7AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol6Dw)==0x7AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4aCol7Dw)==0x7AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol0Dw)==0x7B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol1Dw)==0x7B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol2Dw)==0x7B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol3Dw)==0x7B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol4Dw)==0x7B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol5Dw)==0x7BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol6Dw)==0x7BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4bCol7Dw)==0x7BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol0Dw)==0x7C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol1Dw)==0x7C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol2Dw)==0x7C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol3Dw)==0x7C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol4Dw)==0x7C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol5Dw)==0x7CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol6Dw)==0x7CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4cCol7Dw)==0x7CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol0Dw)==0x7D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol1Dw)==0x7D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol2Dw)==0x7D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol3Dw)==0x7D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol4Dw)==0x7D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol5Dw)==0x7DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol6Dw)==0x7DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4dCol7Dw)==0x7DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol0Dw)==0x7E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol1Dw)==0x7E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol2Dw)==0x7E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol3Dw)==0x7E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol4Dw)==0x7E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol5Dw)==0x7EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol6Dw)==0x7EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4eCol7Dw)==0x7EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol0Dw)==0x7F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol1Dw)==0x7F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol2Dw)==0x7F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol3Dw)==0x7F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol4Dw)==0x7F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol5Dw)==0x7FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol6Dw)==0x7FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow4fCol7Dw)==0x7FE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col0Dw)==0x8000,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col1Dw)==0x8020,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col2Dw)==0x8040,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col3Dw)==0x8060,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col4Dw)==0x8080,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col5Dw)==0x80A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col6Dw)==0x80C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow50Col7Dw)==0x80E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col0Dw)==0x8100,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col1Dw)==0x8120,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col2Dw)==0x8140,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col3Dw)==0x8160,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col4Dw)==0x8180,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col5Dw)==0x81A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col6Dw)==0x81C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow51Col7Dw)==0x81E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col0Dw)==0x8200,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col1Dw)==0x8220,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col2Dw)==0x8240,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col3Dw)==0x8260,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col4Dw)==0x8280,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col5Dw)==0x82A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col6Dw)==0x82C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow52Col7Dw)==0x82E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col0Dw)==0x8300,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col1Dw)==0x8320,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col2Dw)==0x8340,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col3Dw)==0x8360,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col4Dw)==0x8380,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col5Dw)==0x83A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col6Dw)==0x83C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow53Col7Dw)==0x83E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col0Dw)==0x8400,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col1Dw)==0x8420,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col2Dw)==0x8440,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col3Dw)==0x8460,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col4Dw)==0x8480,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col5Dw)==0x84A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col6Dw)==0x84C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow54Col7Dw)==0x84E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col0Dw)==0x8500,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col1Dw)==0x8520,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col2Dw)==0x8540,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col3Dw)==0x8560,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col4Dw)==0x8580,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col5Dw)==0x85A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col6Dw)==0x85C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow55Col7Dw)==0x85E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col0Dw)==0x8600,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col1Dw)==0x8620,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col2Dw)==0x8640,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col3Dw)==0x8660,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col4Dw)==0x8680,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col5Dw)==0x86A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col6Dw)==0x86C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow56Col7Dw)==0x86E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col0Dw)==0x8700,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col1Dw)==0x8720,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col2Dw)==0x8740,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col3Dw)==0x8760,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col4Dw)==0x8780,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col5Dw)==0x87A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col6Dw)==0x87C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow57Col7Dw)==0x87E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col0Dw)==0x8800,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col1Dw)==0x8820,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col2Dw)==0x8840,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col3Dw)==0x8860,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col4Dw)==0x8880,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col5Dw)==0x88A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col6Dw)==0x88C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow58Col7Dw)==0x88E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col0Dw)==0x8900,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col1Dw)==0x8920,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col2Dw)==0x8940,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col3Dw)==0x8960,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col4Dw)==0x8980,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col5Dw)==0x89A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col6Dw)==0x89C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow59Col7Dw)==0x89E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol0Dw)==0x8A00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol1Dw)==0x8A20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol2Dw)==0x8A40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol3Dw)==0x8A60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol4Dw)==0x8A80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol5Dw)==0x8AA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol6Dw)==0x8AC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5aCol7Dw)==0x8AE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol0Dw)==0x8B00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol1Dw)==0x8B20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol2Dw)==0x8B40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol3Dw)==0x8B60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol4Dw)==0x8B80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol5Dw)==0x8BA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol6Dw)==0x8BC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5bCol7Dw)==0x8BE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol0Dw)==0x8C00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol1Dw)==0x8C20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol2Dw)==0x8C40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol3Dw)==0x8C60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol4Dw)==0x8C80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol5Dw)==0x8CA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol6Dw)==0x8CC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5cCol7Dw)==0x8CE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol0Dw)==0x8D00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol1Dw)==0x8D20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol2Dw)==0x8D40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol3Dw)==0x8D60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol4Dw)==0x8D80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol5Dw)==0x8DA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol6Dw)==0x8DC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5dCol7Dw)==0x8DE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol0Dw)==0x8E00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol1Dw)==0x8E20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol2Dw)==0x8E40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol3Dw)==0x8E60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol4Dw)==0x8E80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol5Dw)==0x8EA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol6Dw)==0x8EC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5eCol7Dw)==0x8EE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol0Dw)==0x8F00,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol1Dw)==0x8F20,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol2Dw)==0x8F40,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol3Dw)==0x8F60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol4Dw)==0x8F80,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol5Dw)==0x8FA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol6Dw)==0x8FC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcod_t,mcodTableRow5fCol7Dw)==0x8FE0,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Mcod_t rMcod; ///< 0xF3100000
