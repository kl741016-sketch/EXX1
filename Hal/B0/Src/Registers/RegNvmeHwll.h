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
//! @brief NVME_HWLL Registers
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
        uint32_t ERR_TABLE_0                 :14;     ///<BIT [13:0] ERR_TABLE_0
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD0
        uint32_t ERR_TABLE_1                 :14;     ///<BIT [29:16] ERR_TABLE_1
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVD1
    } b;
} HwllErrTableDw0_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRI_MEM_SIZE                :8;      ///<BIT [7:0] PRI_MEM_SIZE
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD0
        uint32_t SEC_MEM_SIZE                :8;      ///<BIT [23:16] SEC_MEM_SIZE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD1
    } b;
} HwllMemAllocation_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AU_MEM_BLK_SIZE             :16;     ///<BIT [15:0] AU_mem_blk_size
        uint32_t RDDAT_RDY_BM_UPDT           :1;      ///<BIT [16] rddat_rdy_bm_updt
        uint32_t LNK_SEARCH_MODE             :1;      ///<BIT [17] lnk_search_mode
        uint32_t AHB_ACC_ERR_CTRL            :1;      ///<BIT [18] AHB_ACC_ERR_CTRL
        uint32_t HW_HT_RECOVER               :1;      ///<BIT [19] HW_HT_RECOVER
        uint32_t BUF_ADDR_MODE               :1;      ///<BIT [20] BUF_ADDR_MODE
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RSVD2
    } b;
} HwllCfg_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECU_REQ                     :1;      ///<BIT [0] ecu_req
        uint32_t ABT_REQ                     :1;      ///<BIT [1] abt_req
        uint32_t WXFER_DONE                  :1;      ///<BIT [2] wxfer_done
        uint32_t ADR_VLD_REQ_ACK             :1;      ///<BIT [3] adr_vld_req_ack
        uint32_t WXFER_DONE_ACK              :1;      ///<BIT [4] wxfer_done_ack
        uint32_t ABRT_REQ_ACK                :1;      ///<BIT [5] abrt_req_ack
        uint32_t FW_MEM_INIT_REQ             :1;      ///<BIT [6] fw_mem_init_req
        uint32_t FW_MEM_INIT_DONE            :1;      ///<BIT [7] fw_mem_init_done
        uint32_t ECU_ACK_STATUS              :12;     ///<BIT [19:8] ecu_ack_status
        uint32_t ZERO_AU                     :1;      ///<BIT [20] zero_au
        uint32_t RSVD_21_22                  :2;      ///<BIT [22:21] RSVD
        uint32_t LINK_ALLOCATION_EN          :1;      ///<BIT [23] Link_Allocation_En
        uint32_t LINK_ALLOCATION_FW          :8;      ///<BIT [31:24] Link_Allocation_FW
    } b;
} HwllEcuAccCtrl0_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AU_IDX                      :16;     ///<BIT [15:0] au_idx
        uint32_t CMD_IDX                     :9;      ///<BIT [24:16] cmd_idx
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] reserved
    } b;
} HwllEcuAccCtrl1_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ATV_REQ_PTR                 :7;      ///<BIT [6:0] atv_req_ptr
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] reserved
    } b;
} HwllEcuAccCtrl2_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HOST_REQ                    :1;      ///<BIT [0] host_req
        uint32_t HOST_LNKILL_REQ             :1;      ///<BIT [1] host_lnkill_req
        uint32_t HOST_INT_EXT_ADDR           :1;      ///<BIT [2] host_int_ext_addr
        uint32_t HOST_ADR_VLD_REQ_ACK        :1;      ///<BIT [3] host_adr_vld_req_ack
        uint32_t HOST_RXFER_DONE             :1;      ///<BIT [4] host_rxfer_done
        uint32_t HOST_ABRT_REQ               :1;      ///<BIT [5] host_abrt_req
        uint32_t HOST_RXFER_DONE_ACK         :1;      ///<BIT [6] host_rxfer_done_ack
        uint32_t HOST_ABRT_REQ_ACK           :1;      ///<BIT [7] host_abrt_req_ack
        uint32_t HOST_ART_PTR                :2;      ///<BIT [9:8] host_art_ptr
        uint32_t HOST_ACK_STATUS             :3;      ///<BIT [12:10] host_ack_status
        uint32_t HOST_ZERO_AU                :1;      ///<BIT [13] host_zero_au
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] reserved
        uint32_t HOST_MD1_AU_IDX             :16;     ///<BIT [31:16] host_md1_au_idx
    } b;
} HwllHostAccCtrl0_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HOST_AU_IDX                 :16;     ///<BIT [15:0] host_au_idx
        uint32_t HOST_CMD_IDX                :9;      ///<BIT [24:16] host_cmd_idx
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] reserved
    } b;
} HwllHostAccCtrl1_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FW_LNK_VLD_SET              :1;      ///<BIT [0] fw_lnk_vld_set
        uint32_t FW_LNK_VLD_RS               :1;      ///<BIT [1] fw_lnk_vld_rs
        uint32_t FW_LNK_VLD_SET_GNT          :1;      ///<BIT [2] fw_lnk_vld_set_gnt
        uint32_t FW_LNK_VLD_RS_GNT           :1;      ///<BIT [3] fw_lnk_vld_rs_gnt
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVD0
        uint32_t FW_HART_VLD_SET             :1;      ///<BIT [8] fw_hart_vld_set
        uint32_t FW_HART_VLD_RESET           :1;      ///<BIT [9] fw_hart_vld_reset
        uint32_t FW_HART_VLD_SET_GNT         :1;      ///<BIT [10] fw_hart_vld_set_gnt
        uint32_t FW_HART_VLD_RESET_GNT       :1;      ///<BIT [11] fw_hart_vld_reset_gnt
        uint32_t FW_HART_VLD_ADR             :2;      ///<BIT [13:12] fw_hart_vld_adr
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] RSVD1
        uint32_t FW_LNK_VLD_ADR              :7;      ///<BIT [30:24] fw_lnk_vld_adr
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD2
    } b;
} HwllTableCtrl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t ERR_FIFO_PUSH               :1;      ///<BIT [1] err_fifo_push
        uint32_t ERR_FIFO_POP                :1;      ///<BIT [2] err_fifo_pop
        uint32_t ERR_FIFO_FULL               :1;      ///<BIT [3] err_fifo_full
        uint32_t ERR_FIFO_EMPTY              :1;      ///<BIT [4] err_fifo_empty
        uint32_t ERR_FIFO_CNT                :3;      ///<BIT [7:5] err_fifo_cnt
        uint32_t ERR_INTP_EN                 :1;      ///<BIT [8] err_intp_en
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] reserved
    } b;
} HwllErrFifoCtrl_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_ERR_INJ_MODE            :1;      ///<BIT [0] ecc_err_inj_mode
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD0
        uint32_t ECC_BYPASS_HT               :1;      ///<BIT [2] ecc_bypass_ht
        uint32_t ECC_BYPASS_LA               :1;      ///<BIT [3] ecc_bypass_la
        uint32_t RSVD_4                      :1;      ///<BIT [4] RSVD1
        uint32_t ECC_1BIT_EN_HT              :1;      ///<BIT [5] ecc_1bit_en_ht
        uint32_t ECC_1BIT_EN_LA              :1;      ///<BIT [6] ecc_1bit_en_la
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD2
        uint32_t HTMEM_CPU_ACC               :1;      ///<BIT [8] htmem_cpu_acc
        uint32_t LAMEM_CPU_ACC               :1;      ///<BIT [9] lamem_cpu_acc
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD3
    } b;
} HwllMemCfg_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] RSVD0
        uint32_t ERR_INJ_HT                  :2;      ///<BIT [3:2] err_inj_ht
        uint32_t ERR_INJ_LA                  :2;      ///<BIT [5:4] err_inj_la
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] RSVD1
        uint32_t WTC_HT                      :2;      ///<BIT [17:16] wtc_ht
        uint32_t WTC_LA                      :2;      ///<BIT [19:18] wtc_la
        uint32_t RTC_HT                      :2;      ///<BIT [21:20] rtc_ht
        uint32_t RTC_LA                      :2;      ///<BIT [23:22] rtc_la
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD2
    } b;
} HwllMemCtrl_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PDWN                        :2;      ///<BIT [1:0] PDWN
        uint32_t PDLVMC                      :2;      ///<BIT [3:2] PDLVMC
        uint32_t PDFVSSM                     :2;      ///<BIT [5:4] PDFVSSM
        uint32_t BIST_MODE                   :2;      ///<BIT [7:6] BIST_MODE
        uint32_t BIST_RW_SWITCH              :2;      ///<BIT [9:8] BIST_RW_SWITCH
        uint32_t BIST_RUN_STOP               :2;      ///<BIT [11:10] BIST_RUN_STOP
        uint32_t BIST_SOFT_RESET             :2;      ///<BIT [13:12] BIST_SOFT_RESET
        uint32_t BIST_STATUS_EN              :2;      ///<BIT [15:14] BIST_STATUS_EN
        uint32_t BIST_STATUS_CLK             :2;      ///<BIT [17:16] BIST_STATUS_CLK
        uint32_t CLK_CTRL                    :2;      ///<BIT [19:18] CLK_CTRL
        uint32_t EXT_CTRL                    :2;      ///<BIT [21:20] EXT_CTRL
        uint32_t NCE                         :2;      ///<BIT [23:22] NCE
        uint32_t NWRT                        :2;      ///<BIT [25:24] NWRT
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD
    } b;
} HwllMemBistCtrl_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR                       :2;      ///<BIT [1:0] ERROR
        uint32_t FAIL                        :2;      ///<BIT [3:2] FAIL
        uint32_t FINISH                      :2;      ///<BIT [5:4] FINISH
        uint32_t STATUS_OUT                  :2;      ///<BIT [7:6] STATUS_OUT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} HwllMemBistStatus_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HWLL_HTMEM_RAW_RDAT         :16;     ///<BIT [15:0] hwll_htmem_raw_rdat
        uint32_t HWLL_HTMEM_PAR_RDAT         :6;      ///<BIT [21:16] hwll_htmem_par_rdat
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] reserved
    } b;
} HwllHtMemDw0_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HWLL_LAMEM_RAW_RDAT         :3;      ///<BIT [2:0] hwll_lamem_raw_rdat
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] RSVD0
        uint32_t HWLL_LAMEM_PAR_RDAT         :8;      ///<BIT [23:16] hwll_lamem_par_rdat
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD1
    } b;
} HwllLaMemDw1_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT                      :3;      ///<BIT [2:0] Select
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} HwllMonSel_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HART_ADR                    :2;      ///<BIT [1:0] HART_ADR
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} HwllHostArtAdr_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NXT_PTR                     :8;      ///<BIT [7:0] nxt_ptr
        uint32_t RSVD_8_9                    :2;      ///<BIT [9:8] RSVD0
        uint32_t CUR_PTR                     :8;      ///<BIT [17:10] cur_ptr
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD1
        uint32_t PRE_PTR                     :8;      ///<BIT [27:20] pre_ptr
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] RSVD2
        uint32_t LAST_LNK                    :1;      ///<BIT [30] last_lnk
        uint32_t VALID                       :1;      ///<BIT [31] valid
    } b;
} HwllHostArtAcs0_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_IDX                     :9;      ///<BIT [8:0] cmd_idx
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] RSVD0
        uint32_t AU_IDX                      :16;     ///<BIT [31:16] au_idx
    } b;
} HwllHostArtAcs1_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RST_ERR_TABLE_0             :1;      ///<BIT [0] RST_ERR_TABLE_0
        uint32_t RST_ERR_TABLE_1             :1;      ///<BIT [1] RST_ERR_TABLE_1
        uint32_t RST_ERR_TABLE_2             :1;      ///<BIT [2] RST_ERR_TABLE_2
        uint32_t RST_ERR_TABLE_3             :1;      ///<BIT [3] RST_ERR_TABLE_3
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] RSVD0
        uint32_t CMD_IDX                     :9;      ///<BIT [24:16] CMD_IDX
        uint32_t RSVD_25_27                  :3;      ///<BIT [27:25] RSVD1
        uint32_t PORT_IDX                    :1;      ///<BIT [28] PORT_IDX
        uint32_t HW_PORT_ABORT               :1;      ///<BIT [29] HW_PORT_ABORT
        uint32_t HW_CMD_ABORT                :1;      ///<BIT [30] HW_CMD_ABORT
        uint32_t HW_CMD_CLEAR                :1;      ///<BIT [31] HW_CMD_CLEAR
    } b;
} HwllErrCtrl_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HW_CMD_CLEAR_DONE           :1;      ///<BIT [0] HW_CMD_CLEAR_DONE
        uint32_t HW_CMD_ABORT_DONE           :1;      ///<BIT [1] HW_CMD_ABORT_DONE
        uint32_t HW_PORT_ABORT_DONE          :1;      ///<BIT [2] HW_PORT_ABORT_DONE
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} HwllErrStatus_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LINK_ALLOCATION_ECU0        :8;      ///<BIT [7:0] LINK_ALLOCATION_ECU0
        uint32_t ECU0_EN                     :1;      ///<BIT [8] ECU0_EN
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] RSVD0
        uint32_t LINK_ALLOCATION_ECU1        :8;      ///<BIT [23:16] LINK_ALLOCATION_ECU1
        uint32_t ECU1_EN                     :1;      ///<BIT [24] ECU1_EN
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] RSVD1
    } b;
} HwllLinkAllocation0_t;

typedef struct
{
    uint32_t lnkAvalbS[4];                                                  // 0x0 : LNK_AVALB_S0 / LNK_AVALB_S0
    uint32_t hwllPriMemBaddr;                                               // 0x10 : HWLL_PRI_MEM_BADDR / HWLL_PRI_MEM_BADDR
    uint32_t hwllSecMemBaddr;                                               // 0x14 : HWLL_SEC_MEM_BADDR / HWLL_SEC_MEM_BADDR
    uint32_t hwllEcuAccAddr;                                                // 0x18 : HWLL_ECU_ACC_ADDR / HWLL_ECU_ACC_ADDR
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    HwllMemAllocation_t hwllMemAllocation;                                  // 0x20 : HWLL_MEM_ALLOCATION / HWLL_MEM_ALLOCATION
    HwllCfg_t hwllCfg;                                                      // 0x24 : HWLL_CFG / HWLL_CFG
    HwllEcuAccCtrl0_t hwllEcuAccCtrl0;                                      // 0x28 : HWLL_ECU_ACC_CTRL0 / HWLL_ECU_ACC_CTRL0
    HwllEcuAccCtrl1_t hwllEcuAccCtrl1;                                      // 0x2C : HWLL_ECU_ACC_CTRL1 / HWLL_ECU_ACC_CTRL1
    HwllEcuAccCtrl2_t hwllEcuAccCtrl2;                                      // 0x30 : HWLL_ECU_ACC_CTRL2 / HWLL_ECU_ACC_CTRL2
    HwllHostAccCtrl0_t hwllHostAccCtrl0;                                    // 0x34 : HWLL_HOST_ACC_CTRL0 / HWLL_HOST_ACC_CTRL0
    HwllHostAccCtrl1_t hwllHostAccCtrl1;                                    // 0x38 : HWLL_HOST_ACC_CTRL1 / HWLL_HOST_ACC_CTRL1
    uint32_t hwllHostAccAddr;                                               // 0x3C : HWLL_HOST_ACC_ADDR / HWLL_HOST_ACC_ADDR
    HwllTableCtrl_t hwllTableCtrl;                                          // 0x40 : HWLL_TABLE_CTRL / HWLL_TABLE_CTRL
    uint32_t hwllErrFifoDw[2];                                              // 0x44 : HWLL_ERR_FIFO_DW0 / HWLL_ERR_FIFO_DW0
    HwllErrFifoCtrl_t hwllErrFifoCtrl;                                      // 0x4C : HWLL_ERR_FIFO_CTRL / HWLL_ERR_FIFO_CTRL
    HwllMemCfg_t hwllMemCfg;                                                // 0x50 : HWLL_MEM_CFG / HWLL_MEM_CFG
    HwllMemCtrl_t hwllMemCtrl;                                              // 0x54 : HWLL_MEM_CTRL / HWLL_MEM_CTRL
    HwllMemBistCtrl_t hwllMemBistCtrl;                                      // 0x58 : HWLL_MEM_BIST_CTRL / HWLL_MEM_BIST_CTRL
    HwllMemBistStatus_t hwllMemBistStatus;                                  // 0x5C : HWLL_MEM_BIST_STATUS / HWLL_MEM_BIST_STATUS
    HwllHtMemDw0_t hwllHtMemDw0;                                            // 0x60 : HWLL_HT_MEM_DW0 / HWLL_HT_MEM_DW0
    uint32_t hwllLaMemDw0;                                                  // 0x64 : HWLL_LA_MEM_DW0 / HWLL_LA_MEM_DW0
    HwllLaMemDw1_t hwllLaMemDw1;                                            // 0x68 : HWLL_LA_MEM_DW1 / HWLL_LA_MEM_DW1
    uint8_t rsvd6c[4];                                                      // 0x6C : rsvd_6c / rsvd_6c
    HwllMonSel_t hwllMonSel;                                                // 0x70 : HWLL_MON_SEL / HWLL_MON_SEL
    uint8_t rsvd74[12];                                                     // 0x74 : rsvd_74 / rsvd_74
    HwllHostArtAdr_t hwllHostArtAdr;                                        // 0x80 : HWLL_HOST_ART_ADDR / HWLL_HOST_ART_ADR
    HwllHostArtAcs0_t hwllHostArtAcs0;                                      // 0x84 : HWLL_HOST_ART_ACS0 / HWLL_HOST_ART_ACS0
    HwllHostArtAcs1_t hwllHostArtAcs1;                                      // 0x88 : HWLL_HOST_ART_ACS1 / HWLL_HOST_ART_ACS1
    uint8_t rsvd8c[4];                                                      // 0x8C : rsvd_8c / rsvd_8c
    HwllErrCtrl_t hwllErrCtrl;                                              // 0x90 : HWLL_ERR_CTRL / HWLL_ERR_CTRL
    HwllErrStatus_t hwllErrStatus;                                          // 0x94 : HWLL_ERR_STATUS / HWLL_ERR_STATUS
    HwllErrTableDw0_t hwllErrTableDw0[2];                                   // 0x98 : HWLL_ERR_TABLE_DW0 / HWLL_ERR_TABLE_DW0
    HwllLinkAllocation0_t hwllLinkAllocation0;                              // 0xA0 : HWLL_LINK_ALLOCATION0 / HWLL_LINK_ALLOCATION0
} NvmeHwll_t;

COMPILE_ASSERT(offsetof(NvmeHwll_t,lnkAvalbS)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllPriMemBaddr)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllSecMemBaddr)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllEcuAccAddr)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMemAllocation)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllCfg)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllEcuAccCtrl0)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllEcuAccCtrl1)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllEcuAccCtrl2)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostAccCtrl0)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostAccCtrl1)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostAccAddr)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllTableCtrl)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllErrFifoDw)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllErrFifoCtrl)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMemCfg)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMemCtrl)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMemBistCtrl)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMemBistStatus)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHtMemDw0)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllLaMemDw0)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllLaMemDw1)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllMonSel)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostArtAdr)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostArtAcs0)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllHostArtAcs1)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllErrCtrl)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllErrStatus)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeHwll_t,hwllLinkAllocation0)==0xA0,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeHwll_t rNvmeHwll; ///< 0x10119000
