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
//! @brief NVME_DATM Registers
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
        uint32_t DATM_MON_SEL_1              :9;      ///<BIT [8:0] DATM_MON_SEL_1
        uint32_t RSVD                        :23;     ///<BIT [31:9] RSVD
    } b;
} DatmMonSel1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :8;      ///<BIT [7:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [8] Empty
        uint32_t FULL                        :1;      ///<BIT [9] Full
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} HmbcCpu0ReadCompletionFifoStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :8;      ///<BIT [7:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [8] Empty
        uint32_t FULL                        :1;      ///<BIT [9] Full
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} HmbcCpu0ReadRequestFifoStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_COUNT                    :8;      ///<BIT [7:0] RD_COUNT
        uint32_t RD_EMPTY                    :1;      ///<BIT [8] RD_EMPTY
        uint32_t RD_FULL                     :1;      ///<BIT [9] RD_FULL
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t WR_COUNT                    :8;      ///<BIT [23:16] WR_COUNT
        uint32_t WR_EMPTY                    :1;      ///<BIT [24] WR_EMPTY
        uint32_t WR_FULL                     :1;      ///<BIT [25] WR_FULL
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD2
    } b;
} HmbcDma0CommandFifoStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_COUNT                    :8;      ///<BIT [7:0] RD_COUNT
        uint32_t RD_EMPTY                    :1;      ///<BIT [8] RD_EMPTY
        uint32_t RD_FULL                     :1;      ///<BIT [9] RD_FULL
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t WR_COUNT                    :8;      ///<BIT [23:16] WR_COUNT
        uint32_t WR_EMPTY                    :1;      ///<BIT [24] WR_EMPTY
        uint32_t WR_FULL                     :1;      ///<BIT [25] WR_FULL
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD2
    } b;
} HmbcDma0CompletionFifoStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SGL_READ_REQ_THR            :16;     ///<BIT [15:0] SGL_READ_REQ_THR
        uint32_t META_SGL_READ_REQ_THR       :16;     ///<BIT [31:16] META_SGL_READ_REQ_THR
    } b;
} DatmSglCfg0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :8;      ///<BIT [7:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [8] Empty
        uint32_t FULL                        :1;      ///<BIT [9] Full
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} HmbcCpu0WriteRequestFifoStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :8;      ///<BIT [7:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [8] Empty
        uint32_t FULL                        :1;      ///<BIT [9] Full
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} HmbcCpu0WriteCompletionFifoStatus_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE_MAX_RETRY_CNT            :2;      ///<BIT [1:0] RE_MAX_RETRY_CNT
        uint32_t RE_DUAL_PORT_EN             :1;      ///<BIT [2] RE_DUAL_PORT_EN
        uint32_t DTD_FIFO_EN                 :1;      ///<BIT [3] DTD_FIFO_EN
        uint32_t HWLL_E2E_ERR_MODE           :1;      ///<BIT [4] HWLL_E2E_ERR_MODE
        uint32_t DTD_FIFO_WR_EN              :1;      ///<BIT [5] DTD_FIFO_WR_EN
        uint32_t DTD_FIFO_RD_EN              :1;      ///<BIT [6] DTD_FIFO_RD_EN
        uint32_t RSVD_7_14                   :8;      ///<BIT [14:7] RSVD1
        uint32_t RE_HWLL_PRI_MEM_SEL         :1;      ///<BIT [15] RE_HWLL_PRI_MEM_SEL
        uint32_t RE_DDR_BURST_LEN            :4;      ///<BIT [19:16] RE_DDR_BURST_LEN
        uint32_t RE_DDR_NUM_REQ              :4;      ///<BIT [23:20] RE_DDR_NUM_REQ
        uint32_t RE_PCIE_BURST_LEN           :4;      ///<BIT [27:24] RE_PCIE_BURST_LEN
        uint32_t RE_PCIE_NUM_REQ             :4;      ///<BIT [31:28] RE_PCIE_NUM_REQ
    } b;
} DataManagerConfigRegister0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE_DDR_SPLIT_REQ            :1;      ///<BIT [0] RE_DDR_SPLIT_REQ
        uint32_t RE_PCIE_SPLIT_REQ           :1;      ///<BIT [1] RE_PCIE_SPLIT_REQ
        uint32_t RE_META_STRIP_EN            :1;      ///<BIT [2] RE_META_STRIP_EN
        uint32_t PRPS_NOTIFICATION_EN        :1;      ///<BIT [3] PRPS_NOTIFICATION_EN
        uint32_t PRPS_SINGLE_CMD_EN          :1;      ///<BIT [4] PRPS_SINGLE_CMD_EN
        uint32_t PRPS_SINGLE_CMD_REP_EN      :1;      ///<BIT [5] PRPS_SINGLE_CMD_REP_EN
        uint32_t PRPS_DUAL_PORT_EN           :1;      ///<BIT [6] PRPS_DUAL_PORT_EN
        uint32_t PRPS_DUP_CMD_REP_EN         :1;      ///<BIT [7] PRPS_DUP_CMD_REP_EN
        uint32_t PRPS_MC_SG_EN               :1;      ///<BIT [8] PRPS_MC_SG_EN
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVD
    } b;
} DataManagerConfigRegister1_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRITE_CMD_CH_ENABLE         :4;      ///<BIT [3:0] WRITE_CMD_CH_ENABLE
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] RSVD0
        uint32_t DDR_AXI_MIN_SIZE            :6;      ///<BIT [21:16] DDR_AXI_MIN_SIZE
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t DDR_AXI_MAX_SIZE            :8;      ///<BIT [31:24] DDR_AXI_MAX_SIZE
    } b;
} DataManagerConfigRegister2_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BUF_ADDR_MODE               :1;      ///<BIT [0] BUF_ADDR_MODE
        uint32_t HMBC_INIT_HST_PF_ID         :1;      ///<BIT [1] HMBC_INIT_HST_PF_ID
        uint32_t HMBC_INIT_HST_PID           :1;      ///<BIT [2] HMBC_INIT_HST_PID
        uint32_t HMBC_INIT_CFG_MODE          :1;      ///<BIT [3] HMBC_INIT_CFG_MODE
        uint32_t RSVD_4                      :1;      ///<BIT [4] HMBC_EN
        uint32_t RSVD_5                      :1;      ///<BIT [5] HMBC_MODE
        uint32_t HMBC_INIT_FIN               :1;      ///<BIT [6] HMBC_INIT_FIN
        uint32_t HMBC_MEM_INIT_DONE          :1;      ///<BIT [7] HMBC_MEM_INIT_DONE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD1
    } b;
} DataManagerConfigRegister3_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM_ACMD_ACBM              :8;      ///<BIT [7:0] DATM_ACMD_ACBM
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD0
        uint32_t TD64_BM_MODE                :1;      ///<BIT [16] TD64_BM_MODE
        uint32_t RSVD_17_23                  :7;      ///<BIT [23:17] RSVD1
        uint32_t DATM_WAIT_AU_DATA           :1;      ///<BIT [24] DATM_WAIT_AU_DATA
        uint32_t DATM_WAIT_REQ_ACK           :1;      ///<BIT [25] DATM_WAIT_REQ_ACK
        uint32_t DATM_WAIT_MIN_DATA          :1;      ///<BIT [26] DATM_WAIT_MIN_DATA
        uint32_t RSVD_27_30                  :4;      ///<BIT [30:27] RSVD2
        uint32_t DATM_FCT_ACT_MODE           :1;      ///<BIT [31] DATM_FCT_ACT_MODE
    } b;
} DataManagerControlRegister0_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_ERR_INT_MSK_DPP          :1;      ///<BIT [0] RD_ERR_INT_MSK_DPP
        uint32_t RD_ERR_INT_MSK_MPECC_ERR    :1;      ///<BIT [1] RD_ERR_INT_MSK_MPECC_ERR
        uint32_t RD_ERR_INT_MSK_BCRC_ERR     :1;      ///<BIT [2] RD_ERR_INT_MSK_BCRC_ERR
        uint32_t RD_ERR_INT_MSK_HLBA_MMATCH  :1;      ///<BIT [3] RD_ERR_INT_MSK_HLBA_MMATCH
        uint32_t WR_ERR_INT_MSK_DPP          :1;      ///<BIT [4] WR_ERR_INT_MSK_DPP
        uint32_t WR_ERR_INT_MSK_MPECC_ERR    :1;      ///<BIT [5] WR_ERR_INT_MSK_MPECC_ERR
        uint32_t WR_ERR_INT_MSK_BCRC_ERR     :1;      ///<BIT [6] WR_ERR_INT_MSK_BCRC_ERR
        uint32_t WR_ERR_INT_MSK_HLBA_MMATCH  :1;      ///<BIT [7] WR_ERR_INT_MSK_HLBA_MMATCH
        uint32_t RD_ERR_INT_MSK_E2E          :1;      ///<BIT [8] RD_ERR_INT_MSK_E2E
        uint32_t RD_ERR_INT_MSK_GUARD_ERR    :1;      ///<BIT [9] RD_ERR_INT_MSK_GUARD_ERR
        uint32_t RD_ERR_INT_MSK_LBAT_ERR     :1;      ///<BIT [10] RD_ERR_INT_MSK_LBAT_ERR
        uint32_t RD_ERR_INT_MSK_LBRT_ERR     :1;      ///<BIT [11] RD_ERR_INT_MSK_LBRT_ERR
        uint32_t WR_ERR_INT_MSK_E2E          :1;      ///<BIT [12] WR_ERR_INT_MSK_E2E
        uint32_t WR_ERR_INT_MSK_GUARD_ERR    :1;      ///<BIT [13] WR_ERR_INT_MSK_GUARD_ERR
        uint32_t WR_ERR_INT_MSK_LBAT_ERR     :1;      ///<BIT [14] WR_ERR_INT_MSK_LBAT_ERR
        uint32_t WR_ERR_INT_MSK_LBRT_ERR     :1;      ///<BIT [15] WR_ERR_INT_MSK_LBRT_ERR
        uint32_t WR_ERR_INT_MSK_AES_ERR      :1;      ///<BIT [16] WR_ERR_INT_MSK_AES_ERR
        uint32_t RD_ERR_INT_MSK_LBST_ERR     :1;      ///<BIT [17] RD_ERR_INT_MSK_LBST_ERR
        uint32_t WR_ERR_INT_MSK_LBST_ERR     :1;      ///<BIT [18] WR_ERR_INT_MSK_LBST_ERR
        uint32_t WR_ERR_INT_MSK_DUP_ERR      :1;      ///<BIT [19] WR_ERR_INT_MSK_DUP_ERR
        uint32_t RD_ERR_INT_MSK_DUP_ERR      :1;      ///<BIT [20] RD_ERR_INT_MSK_DUP_ERR
        uint32_t PI_NEW_BYTE_SWAP            :1;      ///<BIT [21] PI_NEW_BYTE_SWAP
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RSVD
    } b;
} DataManagerControlRegister1_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRP_ADDR_FORCEREADPERR      :2;      ///<BIT [1:0] PRP_ADDR_ForceReadPerr
        uint32_t SGL_ADDR_FORCEREADPERR      :2;      ///<BIT [3:2] SGL_ADDR_ForceReadPerr
        uint32_t PRP_ADDR_IGNORREADPERR      :1;      ///<BIT [4] PRP_ADDR_IgnorReadPerr
        uint32_t SGL_ADDR_IGNORREADPERR      :1;      ///<BIT [5] SGL_ADDR_IgnorReadPerr
        uint32_t SGL_WFIFO_FORCEREADPERR     :2;      ///<BIT [7:6] SGL_WFIFO_ForceReadPerr
        uint32_t STC_SRAM_FORCEREADPERR      :2;      ///<BIT [9:8] STC_SRAM_ForceReadPerr
        uint32_t SGL_WFIFO_IGNORREADPERR     :1;      ///<BIT [10] SGL_WFIFO_IgnorReadPerr
        uint32_t RSVD_11                     :1;      ///<BIT [11] RSVD2
        uint32_t STC_SRAM_IGNORREADPERR      :1;      ///<BIT [12] STC_SRAM_IgnorReadPerr
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] RSVD3
        uint32_t RSVD_16_20                  :5;      ///<BIT [20:16] RSVD4
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] RSVD5
        uint32_t RSVD_24_25                  :2;      ///<BIT [25:24] LCE_SRAM_ForceReadPerr
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD6
        uint32_t RSVD_28                     :1;      ///<BIT [28] LCE_SRAM_IgnorReadPerr
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVD7
    } b;
} DataManagerControlRegister2_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STC_SRAM_INITSTART          :1;      ///<BIT [0] STC_SRAM_InitStart
        uint32_t STC_SRAM_INITDONE           :1;      ///<BIT [1] STC_SRAM_InitDone
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVD0
        uint32_t HMD_SRAM_FORCEREADPERR      :2;      ///<BIT [9:8] HMD_SRAM_ForceReadPerr
        uint32_t HMD_SRAM_IGNORREADPERR      :1;      ///<BIT [10] HMD_SRAM_IgnorReadPerr
        uint32_t DDR_RD_DAB_BUF_ERR_INJ      :1;      ///<BIT [11] DDR_RD_DAB_BUF_Err_Inj
        uint32_t DDR_WR_DAB_BUF_ERR_INJ      :1;      ///<BIT [12] DDR_WR_DAB_BUF_Err_Inj
        uint32_t IDS_RD_DAB_BUF_ERR_INJ      :1;      ///<BIT [13] IDS_RD_DAB_BUF_Err_Inj
        uint32_t HMBC_DMA_RD_DAB_BUF_ERR_INJ :1;      ///<BIT [14] HMBC_DMA_RD_DAB_BUF_Err_Inj
        uint32_t HMBC_DMA_WR_DAB_BUF_ERR_INJ :1;      ///<BIT [15] HMBC_DMA_WR_DAB_BUF_Err_Inj
        uint32_t RSVD_16_20                  :5;      ///<BIT [20:16] RSVD1
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RSVD2
    } b;
} DataManagerControlRegister3_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM_ACMD_ATDBM             :8;      ///<BIT [7:0] DATM_ACMD_ATDBM
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DataManagerStatusRegister0_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TD64BM1                     :8;      ///<BIT [7:0] TD64BM1
        uint32_t TD64BM2                     :8;      ///<BIT [15:8] TD64BM2
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} DataManagerStatusRegister1_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM_HCMD_DTDBM             :4;      ///<BIT [3:0] DATM_HCMD_DTDBM
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} DataManagerStatusRegister2_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MS                          :16;     ///<BIT [15:0] MS
        uint32_t LBADS                       :3;      ///<BIT [18:16] LBADS
        uint32_t ALRATIO                     :3;      ///<BIT [21:19] ALRATIO
        uint32_t MPECC_EN                    :1;      ///<BIT [22] MPECC_EN
        uint32_t HLBA_EN                     :1;      ///<BIT [23] HLBA_EN
        uint32_t HLBA_SIZE                   :1;      ///<BIT [24] HLBA_SIZE
        uint32_t HLBA_FIRST                  :1;      ///<BIT [25] HLBA_FIRST
        uint32_t BCRC_EN                     :1;      ///<BIT [26] BCRC_EN
        uint32_t AES_EN                      :1;      ///<BIT [27] AES_EN
        uint32_t BCRC_LBA_EMB_MODE           :2;      ///<BIT [29:28] BCRC_LBA_EMB_MODE
        uint32_t DPP_SEP                     :2;      ///<BIT [31:30] DPP_SEP
    } b;
} LbaFormat_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_RETRY_CNT               :2;      ///<BIT [1:0] MAX_RETRY_CNT
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} PrpSetupEngineCfg_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_CNT                   :4;      ///<BIT [3:0] ERROR_CNT
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} DataManagerErrorInformation_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAUSE                       :8;      ///<BIT [7:0] PAUSE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DatmWriteEngineStatus_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PAUSE_CLR                   :8;      ///<BIT [7:0] PAUSE_CLR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DatmWriteEngineControl_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCALE_FACTOR                :2;      ///<BIT [1:0] SCALE_FACTOR
        uint32_t STEP_SIZE                   :6;      ///<BIT [7:2] STEP_SIZE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DppSeparateModeControlRegister_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_AU_LBA_SKP            :1;      ///<BIT [0] FIRST_AU_LBA_SKP
        uint32_t LAST_AU_LBA_SKP             :1;      ///<BIT [1] LAST_AU_LBA_SKP
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} StreamingControllerControlRegister0_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUB_SEGMENT_BLK_CNT         :16;     ///<BIT [15:0] SUB_SEGMENT_BLK_CNT
        uint32_t SEG_SEL                     :8;      ///<BIT [23:16] SEG_SEL
        uint32_t DW_MODE                     :1;      ///<BIT [24] DW_MODE
        uint32_t RSVD_25_30                  :6;      ///<BIT [30:25] RSVD
        uint32_t NULL_FIX_EN                 :1;      ///<BIT [31] NULL_FIX_EN
    } b;
} DataManagerSsdFetcherCfg_t;

/// @brief 0xDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_SSD_MAX_CNT              :16;     ///<BIT [15:0] RD_SSD_MAX_CNT
        uint32_t WR_SSD_MAX_CNT              :16;     ///<BIT [31:16] WR_SSD_MAX_CNT
    } b;
} SsdListMaximumEntryCount_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ABT                         :1;      ///<BIT [0] ABT
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} DatmAxiAbortControl_t;

/// @brief 0xF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDR_RD_DONE                 :1;      ///<BIT [0] DDR_RD_DONE
        uint32_t DDR_WR_DONE                 :1;      ///<BIT [1] DDR_WR_DONE
        uint32_t SSDF_RD_DONE                :1;      ///<BIT [2] SSDF_RD_DONE
        uint32_t SRAM_RD_DONE                :1;      ///<BIT [3] SRAM_RD_DONE
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} DatmAxiAbortStatus_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVD0
        uint32_t DAB_CW_LEN                  :4;      ///<BIT [7:4] DAB_CW_LEN
        uint32_t DAB_CW_LOCK                 :2;      ///<BIT [9:8] DAB_CW_LOCK
        uint32_t DAB_CW_BUFFERABLE           :1;      ///<BIT [10] DAB_CW_BUFFERABLE
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVD1
        uint32_t DAB_CW_PROT                 :3;      ///<BIT [18:16] DAB_CW_PROT
        uint32_t DAB_CW_MAXRSP               :5;      ///<BIT [23:19] DAB_CW_MAXRSP
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD2
    } b;
} DatmDabWriteCfg_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVD0
        uint32_t DAB_CR_LEN                  :4;      ///<BIT [7:4] DAB_CR_LEN
        uint32_t DAB_CR_LOCK                 :2;      ///<BIT [9:8] DAB_CR_LOCK
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t DAB_CR_PROT                 :3;      ///<BIT [18:16] DAB_CR_PROT
        uint32_t DAB_CR_MAXREQ               :5;      ///<BIT [23:19] DAB_CR_MAXREQ
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD2
    } b;
} DatmDabReadCfg_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM_MON_SEL_0              :9;      ///<BIT [8:0] DATM_MON_SEL_0
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVD
    } b;
} DatmMonSel0_t;

/// @brief 0x128
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_Q_SEL                  :4;      ///<BIT [3:0] PCIE_Q_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} DatmWePcieDebugControl_t;

/// @brief 0x12C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXI_Q_SEL                   :4;      ///<BIT [3:0] AXI_Q_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} DatmWeAxiWriteDebugControl_t;

/// @brief 0x130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :10;     ///<BIT [9:0] Counter
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} DatmPrpCnt_t;

/// @brief 0x134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :7;      ///<BIT [6:0] Counter
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} DatmUrgentPrpCnt_t;

/// @brief 0x140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RMT_PRP_AV_LC_EN            :1;      ///<BIT [0] RMT_PRP_AV_LC_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} DatmDcCfg_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START                       :1;      ///<BIT [0] Start
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] RSVD
        uint32_t FID                         :9;      ///<BIT [16:8] FID
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD1
    } b;
} HmbcTableInitializationStart_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] Done
        uint32_t RSVD_1                      :1;      ///<BIT [1] ErrSt
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} HmbcTableInitializationDone_t;

/// @brief 0x1C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_INDEX                   :2;      ///<BIT [1:0] CMD_INDEX
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} DatmHmbCmdFifoWrPort_t;

/// @brief 0x1C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIFO_EMPTY                  :1;      ///<BIT [0] FIFO_EMPTY
        uint32_t FIFO_FULL                   :1;      ///<BIT [1] FIFO_FULL
        uint32_t FIFO_CNT                    :3;      ///<BIT [4:2] FIFO_CNT
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD
    } b;
} DatmHmbCmdFifoStatus_t;

/// @brief 0x1E8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_INDEX                   :8;      ///<BIT [7:0] CMD_INDEX
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DatmCmdDeactivationFifoWrPort_t;

/// @brief 0x1EC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIFO_EMPTY                  :1;      ///<BIT [0] FIFO_EMPTY
        uint32_t FIFO_FULL                   :1;      ///<BIT [1] FIFO_FULL
        uint32_t FIFO_CNT                    :5;      ///<BIT [6:2] FIFO_CNT
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} DatmCmdDeactivationFifoStatus_t;

/// @brief 0x1F0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LC_MODE                     :1;      ///<BIT [0] LC_MODE
        uint32_t LC_MAX_NUM_PRP              :15;     ///<BIT [15:1] LC_MAX_NUM_PRP
        uint32_t LC_THRESHOLD                :8;      ///<BIT [23:16] LC_THRESHOLD
        uint32_t LC_MAX_CMD_NUM              :8;      ///<BIT [31:24] LC_MAX_CMD_NUM
    } b;
} DatmLcCfg0_t;

/// @brief 0x1F8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_23                   :24;     ///<BIT [23:0] RSVD
        uint32_t LC_MAX_PKTM_REQ_SIZE        :8;      ///<BIT [31:24] LC_MAX_PKTM_REQ_SIZE
    } b;
} DatmLcCfg1_t;

/// @brief 0x210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] RSVD
        uint32_t SGL_WRD_PKTM_THR            :5;      ///<BIT [11:7] SGL_WRD_PKTM_THR
        uint32_t HMA_OFFSET                  :12;     ///<BIT [23:12] HMA_OFFSET
        uint32_t MAX_HMA_NUM_IN_DDR          :8;      ///<BIT [31:24] MAX_HMA_NUM_IN_DDR
    } b;
} DatmSglCfg2_t;

/// @brief 0x218
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] RSVD
        uint32_t META_HMA_OFFSET             :12;     ///<BIT [23:12] META_HMA_OFFSET
        uint32_t MAX_META_HMA_NUM_IN_DDR     :8;      ///<BIT [31:24] MAX_META_HMA_NUM_IN_DDR
    } b;
} DatmSglCfg3_t;

/// @brief 0x228
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_CNT                   :4;      ///<BIT [3:0] ERROR_CNT
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} MpeccSyndromeErrorInformation_t;

/// @brief 0x238
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] DATM_HMBC_CMEM_BURST_LEN
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] DATM_HMBC_PCIE_BURST_LEN
        uint32_t RSVD_16                     :1;      ///<BIT [16] DATM_HMBC_CMEM_SPLIT_REQ
        uint32_t RSVD_17                     :1;      ///<BIT [17] DATM_HMBC_PCIE_SPLIT_REQ
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] DATM_HMBC_DMA_DU_SIZE
        uint32_t DATM_HMBC_PROT_EN           :1;      ///<BIT [20] DATM_HMBC_PROT_EN
        uint32_t DATM_HMBC_RS8_CFG_CPU       :3;      ///<BIT [23:21] DATM_HMBC_RS8_CFG_CPU
        uint32_t DATM_HMBC_RS8_CFG_DMA       :3;      ///<BIT [26:24] DATM_HMBC_RS8_CFG_DMA
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVD2
    } b;
} HmbcDatapathCfg_t;

/// @brief 0x32C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :8;      ///<BIT [7:0] COUNT
        uint32_t EMPTY                       :1;      ///<BIT [8] EMPTY
        uint32_t FULL                        :1;      ///<BIT [9] FULL
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD1
    } b;
} HmbcReadErrorFifoStatus_t;

/// @brief 0x380
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MS6B                        :6;      ///<BIT [5:0] MS6B
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD
    } b;
} DppSeparateModeBaseAddressMsb_t;

/// @brief 0x3A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STM                         :8;      ///<BIT [7:0] STM
        uint32_t STS                         :7;      ///<BIT [14:8] STS
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVD15
        uint32_t GS                          :2;      ///<BIT [17:16] GS
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVD
    } b;
} LbaFormatExt_t;

typedef struct
{
    DataManagerConfigRegister0_t dataManagerConfigRegister0;                // 0x0 : DATM_CFG0 / Data Manager Config Register 0
    DataManagerConfigRegister1_t dataManagerConfigRegister1;                // 0x4 : DATM_CFG1 / Data Manager Config Register 1
    DataManagerConfigRegister2_t dataManagerConfigRegister2;                // 0x8 : DATM_CFG2 / Data Manager Config Register 2
    DataManagerConfigRegister3_t dataManagerConfigRegister3;                // 0xC : DATM_CFG3 / Data Manager Config Register 3
    DataManagerControlRegister0_t dataManagerControlRegister0;              // 0x10 : DATM_CTRL0 / Data Manager Control Register 0
    DataManagerControlRegister1_t dataManagerControlRegister1;              // 0x14 : DATM_CTRL1 / Data Manager Control Register 1
    DataManagerControlRegister2_t dataManagerControlRegister2;              // 0x18 : DATM_CTRL2 / Data Manager Control Register 2
    DataManagerControlRegister3_t dataManagerControlRegister3;              // 0x1C : DATM_CTRL3 / Data Manager Control Register 3
    DataManagerStatusRegister0_t dataManagerStatusRegister0;                // 0x20 : DATM_STS0 / Data Manager Status Register 0
    DataManagerStatusRegister1_t dataManagerStatusRegister1;                // 0x24 : DATM_STS1 / Data Manager Status Register 1
    DataManagerStatusRegister2_t dataManagerStatusRegister2;                // 0x28 : DATM_STS2 / Data Manager Status Register 2
    uint8_t rsvd2c[20];                                                     // 0x2C : rsvd_2c / rsvd_2c
    LbaFormat_t lbaFormat[16];                                              // 0x40 : DATM_LBAF0 / LBA Format 0
    PrpSetupEngineCfg_t prpSetupEngineCfg;                                  // 0x80 : DATM_PRPS_CFG / PRP Setup Engine Configuration
    DataManagerErrorInformation_t dataManagerErrorInformation;              // 0x84 : DATM_ERROR_INFO / Data Manager Error Information
    uint32_t dataManagerErrorMessage1stDw;                                  // 0x88 : DATM_ERROR_MSG1 / Data Manager Error Message 1st DW
    uint32_t dataManagerErrorMessage2ndDw;                                  // 0x8C : DATM_ERROR_MSG2 / Data Manager Error Message 2nd DW
    DatmWriteEngineStatus_t datmWriteEngineStatus;                          // 0x90 : DATM_WE_STAT / DATM Write Engine Status
    DatmWriteEngineControl_t datmWriteEngineControl;                        // 0x94 : DATM_WE_CTRL / DATM Write Engine Control
    uint8_t rsvd98[8];                                                      // 0x98 : rsvd_98 / rsvd_98
    uint32_t dppSeparateModeBaseAddress;                                    // 0xA0 : DATM_DPP_SEP_BASE_ADDR / DPP Separate Mode Base Address
    DppSeparateModeControlRegister_t dppSeparateModeControlRegister;        // 0xA4 : DATM_DPP_SEP_CTRL / DPP Separate Mode Control Register
    uint8_t rsvdA8[8];                                                      // 0xA8 : rsvd_a8 / rsvd_a8
    StreamingControllerControlRegister0_t streamingControllerControlRegister0;// 0xB0 : DATM_STRM_CTRL0 / Streaming Controller Control Register 0
    uint8_t rsvdB4[28];                                                     // 0xB4 : rsvd_b4 / rsvd_b4
    DataManagerSsdFetcherCfg_t dataManagerSsdFetcherCfg;                    // 0xD0 : DATM_SSD_CFG0 / Data Manager SSD Fetcher Configuration
    uint32_t writeCmdSsdBaseAddress;                                        // 0xD4 : DATM_SSD_WRITE_CMD_BASE_ADDR / Write CMD SSD Base Address
    uint32_t readCmdSsdBaseAddress;                                         // 0xD8 : DATM_SSD_READ_CMD_BASE_ADDR / Read CMD SSD Base Address
    SsdListMaximumEntryCount_t ssdListMaximumEntryCount;                    // 0xDC : DATM_SSD_MAX_CNT / SSD List Maximum Entry Count
    uint32_t dataManagerCurrentSegmentSsdPointer;                           // 0xE0 : DATM_SSD_CURR_PTR / Data Manager Current Segment SSD Pointer
    uint32_t dataManagerCurrentSegmentSsdOffset;                            // 0xE4 : DATM_SSD_CURR_OFF / Data Manager Current Segment SSD Offset
    uint32_t dataManagerSetSsdPointer;                                      // 0xE8 : DATM_SSD_SET_PTR / Data Manager Set SSD Pointer
    uint32_t dataManagerSetSsdOffset;                                       // 0xEC : DATM_SSD_SET_OFF / Data Manager Set SSD Offset
    DatmAxiAbortControl_t datmAxiAbortControl;                              // 0xF0 : DATM_AXI_ABT_CTRL / DATM AXI Abort Control
    DatmAxiAbortStatus_t datmAxiAbortStatus;                                // 0xF4 : DATM_AXI_ABT_STAT / DATM AXI Abort Status
    uint8_t rsvdF8[8];                                                      // 0xF8 : rsvd_f8 / rsvd_f8
    uint32_t datmReadCommandCount;                                          // 0x100 : DATM_RD_CMD_CNT / DATM Read Command Count
    uint32_t datmReadDataCount;                                             // 0x104 : DATM_RD_DATA_CNT / DATM Read Data Count
    uint32_t datmWriteCommandCount;                                         // 0x108 : DATM_WR_CMD_CNT / DATM Write Command Count
    uint32_t datmWriteDataCount;                                            // 0x10C : DATM_WR_DATA_CNT / DATM Write Data Count
    DatmDabWriteCfg_t datmDabWriteCfg;                                      // 0x110 : DATM_DAB_WR_CFG / DATM DAB Write Configuration
    DatmDabReadCfg_t datmDabReadCfg;                                        // 0x114 : DATM_DAB_RD_CFG / DATM DAB Read Configuration
    uint8_t rsvd118[8];                                                     // 0x118 : rsvd_118 / rsvd_118
    DatmMonSel0_t datmMonSel0;                                              // 0x120 : DATM_MON_SEL_0 / DATM_MON_SEL_0
    DatmMonSel1_t datmMonSel1;                                              // 0x124 : DATM_MON_SEL_1 / DATM_MON_SEL_1
    DatmWePcieDebugControl_t datmWePcieDebugControl;                        // 0x128 : DATM_WE_PCIE_CTRL / DATM WE PCIe Debug Control
    DatmWeAxiWriteDebugControl_t datmWeAxiWriteDebugControl;                // 0x12C : DATM_WE_AXI_WR_CTRL / DATM WE AXI Write Debug Control
    DatmPrpCnt_t datmPrpCnt;                                                // 0x130 : DATM_PRP_CNT / DATM_PRP_CNT
    DatmUrgentPrpCnt_t datmUrgentPrpCnt;                                    // 0x134 : DATM_URGENT_PRP_CNT / DATM_URGENT_PRP_CNT
    DatmMonSel1_t datmMonSel2[2];                                           // 0x138 : DATM_MON_SEL_2 / DATM_MON_SEL_2
    DatmDcCfg_t datmDcCfg;                                                  // 0x140 : DATM_DC_CFG / DATM_DC_CFG
    uint32_t datmDcRmtFctAddr;                                              // 0x144 : DATM_DC_RMT_FCT_ADDR / DATM_DC_RMT_FCT_ADDR
    uint8_t rsvd148[8];                                                     // 0x148 : rsvd_148 / rsvd_148
    uint32_t datmDcPrpCcFifoAddr;                                           // 0x150 : DATM_DC_PRP_CC_FIFO_ADDR / DATM_DC_PRP_CC_FIFO_ADDR
    uint32_t datmDcHwllEcuReqAddr;                                          // 0x154 : DATM_DC_HWLL_ECU_REQ_ADDR / DATM_DC_HWLL_ECU_REQ_ADDR
    uint32_t datmDcHwllTxDoneAddr;                                          // 0x158 : DATM_DC_HWLL_TX_DONE_ADDR / DATM_DC_HWLL_TX_DONE_ADDR
    uint8_t rsvd15c[28];                                                    // 0x15C : rsvd_15c / rsvd_15c
    uint32_t hostMemoryBufferAxiBaseAddress;                                // 0x178 : DATM_HMBC_HMB_BA / Host Memory Buffer AXI Base Address
    uint32_t hostMemoryBufferSize;                                          // 0x17C : DATM_HMBC_HMB_SIZE / Host Memory Buffer Size
    HmbcTableInitializationStart_t hmbcTableInitializationStart;            // 0x180 : DATM_HMBC_INIT_START / HMBC Table Initialization Start
    uint32_t hostMemoryDescListLowerAddress;                                // 0x184 : DATM_HMBC_INIT_HMDLLA / Host Memory Descriptor List Lower Address
    uint32_t hostMemoryDescListUpperAddress;                                // 0x188 : DATM_HMBC_INIT_HMDLUA / Host Memory Descriptor List Upper Address
    HmbcTableInitializationDone_t hmbcTableInitializationDone;              // 0x18C : DATM_HMBC_INIT_DONE / HMBC Table Initialization Done
    HmbcCpu0WriteRequestFifoStatus_t hmbcCpu0WriteRequestFifoStatus;        // 0x190 : DATM_HMBC_CPU_WR_REQ_FIFO_STATUS / HMBC CPU0 Write Request FIFO Status
    uint32_t hmbcCpu0WriteRequestFifoWriteData;                             // 0x194 : DATM_HMBC_CPU_WR_REQ_FIFO_DATA / HMBC CPU0 Write Request FIFO Write Data
    uint32_t hmbcCpu0WriteRequestFifoWriteAddress;                          // 0x198 : DATM_HMBC_CPU_WR_REQ_FIFO_ADDR / HMBC CPU0 Write Request FIFO Write Address
    uint32_t hmbcCpu0WriteRequestFifoWriteRequestId;                        // 0x19C : DATM_HMBC_CPU_WR_REQ_FIFO_REQ_ID / HMBC CPU0 Write Request FIFO Write Request ID
    HmbcCpu0WriteCompletionFifoStatus_t hmbcCpu0WriteCompletionFifoStatus;  // 0x1A0 : DATM_HMBC_CPU_WR_CMPL_FIFO_STATUS / HMBC CPU0 Write Completion FIFO Status
    uint32_t hmbcCpu0WriteCompletionFifoCompletionInfoEntry;                // 0x1A4 : DATM_HMBC_CPU_WR_CMPL_FIFO_INFO / HMBC CPU0 Write Completion FIFO Completion Info Entry
    HmbcCpu0ReadRequestFifoStatus_t hmbcCpu0ReadRequestFifoStatus;          // 0x1A8 : DATM_HMBC_CPU_RD_REQ_FIFO_STATUS / HMBC CPU0 Read Request FIFO Status
    uint32_t hmbcCpu0ReadRequestFifoReadAddress;                            // 0x1AC : DATM_HMBC_CPU_RD_REQ_FIFO_ADDR / HMBC CPU0 Read Request FIFO Read Address
    uint32_t hmbcCpu0ReadRequestFifoWritePort;                              // 0x1B0 : DATM_HMBC_CPU_RD_REQ_FIFO_REQ_ID / HMBC CPU0 Read Request FIFO Write Port
    HmbcCpu0ReadCompletionFifoStatus_t hmbcCpu0ReadCompletionFifoStatus;    // 0x1B4 : DATM_HMBC_CPU_RD_CMPL_FIFO_STATUS / HMBC CPU0 Read Completion FIFO Status
    uint32_t hmbcCpu0ReadCompletionFifoReadData;                            // 0x1B8 : DATM_HMBC_CPU_RD_CMPL_FIFO_DATA / HMBC CPU0 Read Completion FIFO Read Data
    uint32_t hmbcCpu0ReadCompletionFifoCompletionInfoEntry;                 // 0x1BC : DATM_HMBC_CPU_RD_CMPL_FIFO_INFO / HMBC CPU0 Read Completion FIFO Completion Info Entry
    DatmHmbCmdFifoWrPort_t datmHmbCmdFifoWrPort;                            // 0x1C0 : DATM_HMB_CMD_FIFO_WR_PORT / DATM_HMB_CMD_FIFO_WR_PORT
    DatmHmbCmdFifoStatus_t datmHmbCmdFifoStatus;                            // 0x1C4 : DATM_HMB_CMD_FIFO_STATUS / DATM_HMB_CMD_FIFO_STATUS
    uint32_t hmbcHostMemoryDescListEntryCount;                              // 0x1C8 : DATM_HMBC_INIT_HMDLEC / HMBC Host Memory Descriptor List Entry Count
    uint32_t hmbcHostMemoryDescListAxiBaseAddress;                          // 0x1CC : DATM_HMBC_INIT_HMDLBA / HMBC Host Memory Descriptor List AXI Base Address
    uint8_t rsvd1d0[8];                                                     // 0x1D0 : rsvd_1d0 / rsvd_1d0
    uint32_t datmPrpatIndirectAccessWriteData;                              // 0x1D8 : DATM_PRPAT_IND_ACC_WDATA / DATM PRPAT indirect access write data
    uint8_t rsvd1dc[12];                                                    // 0x1DC : rsvd_1dc / rsvd_1dc
    DatmCmdDeactivationFifoWrPort_t datmCmdDeactivationFifoWrPort;          // 0x1E8 : DATM_CMD_DEACTIVATION_FIFO_WR_PORT / DATM_CMD_DEACTIVATION_FIFO_WR_PORT
    DatmCmdDeactivationFifoStatus_t datmCmdDeactivationFifoStatus;          // 0x1EC : DATM_CMD_DEACTIVATION_FIFO_STATUS / DATM_CMD_DEACTIVATION_FIFO_STATUS
    DatmLcCfg0_t datmLcCfg0;                                                // 0x1F0 : DATM_LC_CFG0 / DATM_LC_CFG0
    uint32_t datmLcPrpBaseAddr;                                             // 0x1F4 : DATM_LC_PRP_BASE_ADDR / DATM_LC_PRP_BASE_ADDR
    DatmLcCfg1_t datmLcCfg1;                                                // 0x1F8 : DATM_LC_CFG1 / DATM_LC_CFG1
    uint8_t rsvd1fc[8];                                                     // 0x1FC : rsvd_1fc / rsvd_1fc
    uint32_t datmSglBaseAddr;                                               // 0x204 : DATM_SGL_BASE_ADDR / DATM_SGL_BASE_ADDR
    DatmSglCfg0_t datmSglCfg0[2];                                           // 0x208 : DATM_SGL_CFG0 / DATM_SGL_CFG0
    DatmSglCfg2_t datmSglCfg2;                                              // 0x210 : DATM_SGL_CFG2 / DATM_SGL_CFG2
    uint32_t datmMetaSglBaseAddr;                                           // 0x214 : DATM_META_SGL_BASE_ADDR / DATM_META_SGL_BASE_ADDR
    DatmSglCfg3_t datmSglCfg3;                                              // 0x218 : DATM_SGL_CFG3 / DATM_SGL_CFG3
    uint8_t rsvd21c[4];                                                     // 0x21C : rsvd_21c / rsvd_21c
    uint32_t datmZcPi[2];                                                   // 0x220 : DATM_ZC_PI0 / DATM_ZC_PI0
    MpeccSyndromeErrorInformation_t mpeccSyndromeErrorInformation;          // 0x228 : DATM_MPECC_ERR_INFO / MPECC Syndrome Error Information
    uint32_t dataManagerMpeccErrorMessage1stDw;                             // 0x22C : DATM_MPECC_ERR_MSG1 / Data Manager MPECC Error Message 1st DW
    uint32_t dataManagerMpeccErrorMessage2ndDw;                             // 0x230 : DATM_MPECC_ERR_MSG2 / Data Manager MPECC Error Message 2nd DW
    uint32_t dataManagerMpeccErrorMessage3rdDw;                             // 0x234 : DATM_MPECC_ERR_MSG3 / Data Manager MPECC Error Message 3rd DW
    HmbcDatapathCfg_t hmbcDatapathCfg;                                      // 0x238 : DATM_HMBC_DP_CFG / HMBC Datapath Configuration
    uint8_t rsvd23c[4];                                                     // 0x23C : rsvd_23c / rsvd_23c
    HmbcCpu0WriteRequestFifoStatus_t hmbcCpu1WriteRequestFifoStatus;        // 0x240 : DATM_HMBC_CPU1_WR_REQ_FIFO_STATUS / HMBC CPU1 Write Request FIFO Status
    uint32_t hmbcCpu1WriteRequestFifoWriteData;                             // 0x244 : DATM_HMBC_CPU1_WR_REQ_FIFO_DATA / HMBC CPU1 Write Request FIFO Write Data
    uint32_t hmbcCpu1WriteRequestFifoWriteAddress;                          // 0x248 : DATM_HMBC_CPU1_WR_REQ_FIFO_ADDR / HMBC CPU1 Write Request FIFO Write Address
    uint32_t hmbcCpu1WriteRequestFifoWriteRequestId;                        // 0x24C : DATM_HMBC_CPU1_WR_REQ_FIFO_REQ_ID / HMBC CPU1 Write Request FIFO Write Request ID
    HmbcCpu0WriteCompletionFifoStatus_t hmbcCpu1WriteCompletionFifoStatus;  // 0x250 : DATM_HMBC_CPU1_WR_CMPL_FIFO_STATUS / HMBC CPU1 Write Completion FIFO Status
    uint32_t hmbcCpu1WriteCompletionFifoCompletionInfoEntry;                // 0x254 : DATM_HMBC_CPU1_WR_CMPL_FIFO_INFO / HMBC CPU1 Write Completion FIFO Completion Info Entry
    HmbcCpu0ReadRequestFifoStatus_t hmbcCpu1ReadRequestFifoStatus;          // 0x258 : DATM_HMBC_CPU1_RD_REQ_FIFO_STATUS / HMBC CPU1 Read Request FIFO Status
    uint32_t hmbcCpu1ReadRequestFifoReadAddress;                            // 0x25C : DATM_HMBC_CPU1_RD_REQ_FIFO_ADDR / HMBC CPU1 Read Request FIFO Read Address
    uint32_t hmbcCpu1ReadRequestFifoWritePort;                              // 0x260 : DATM_HMBC_CPU1_RD_REQ_FIFO_REQ_ID / HMBC CPU1 Read Request FIFO Write Port
    HmbcCpu0ReadCompletionFifoStatus_t hmbcCpu1ReadCompletionFifoStatus;    // 0x264 : DATM_HMBC_CPU1_RD_CMPL_FIFO_STATUS / HMBC CPU1 Read Completion FIFO Status
    uint32_t hmbcCpu1ReadCompletionFifoReadData;                            // 0x268 : DATM_HMBC_CPU1_RD_CMPL_FIFO_DATA / HMBC CPU1 Read Completion FIFO Read Data
    uint32_t hmbcCpu1ReadCompletionFifoCompletionInfoEntry;                 // 0x26C : DATM_HMBC_CPU1_RD_CMPL_FIFO_INFO / HMBC CPU1 Read Completion FIFO Completion Info Entry
    HmbcCpu0WriteRequestFifoStatus_t hmbcCpu2WriteRequestFifoStatus;        // 0x270 : DATM_HMBC_CPU2_WR_REQ_FIFO_STATUS / HMBC CPU2 Write Request FIFO Status
    uint32_t hmbcCpu2WriteRequestFifoWriteData;                             // 0x274 : DATM_HMBC_CPU2_WR_REQ_FIFO_DATA / HMBC CPU2 Write Request FIFO Write Data
    uint32_t hmbcCpu2WriteRequestFifoWriteAddress;                          // 0x278 : DATM_HMBC_CPU2_WR_REQ_FIFO_ADDR / HMBC CPU2 Write Request FIFO Write Address
    uint32_t hmbcCpu2WriteRequestFifoWriteRequestId;                        // 0x27C : DATM_HMBC_CPU2_WR_REQ_FIFO_REQ_ID / HMBC CPU2 Write Request FIFO Write Request ID
    HmbcCpu0WriteCompletionFifoStatus_t hmbcCpu2WriteCompletionFifoStatus;  // 0x280 : DATM_HMBC_CPU2_WR_CMPL_FIFO_STATUS / HMBC CPU2 Write Completion FIFO Status
    uint32_t hmbcCpu2WriteCompletionFifoCompletionInfoEntry;                // 0x284 : DATM_HMBC_CPU2_WR_CMPL_FIFO_INFO / HMBC CPU2 Write Completion FIFO Completion Info Entry
    HmbcCpu0ReadRequestFifoStatus_t hmbcCpu2ReadRequestFifoStatus;          // 0x288 : DATM_HMBC_CPU2_RD_REQ_FIFO_STATUS / HMBC CPU2 Read Request FIFO Status
    uint32_t hmbcCpu2ReadRequestFifoReadAddress;                            // 0x28C : DATM_HMBC_CPU2_RD_REQ_FIFO_ADDR / HMBC CPU2 Read Request FIFO Read Address
    uint32_t hmbcCpu2ReadRequestFifoWritePort;                              // 0x290 : DATM_HMBC_CPU2_RD_REQ_FIFO_REQ_ID / HMBC CPU2 Read Request FIFO Write Port
    HmbcCpu0ReadCompletionFifoStatus_t hmbcCpu2ReadCompletionFifoStatus;    // 0x294 : DATM_HMBC_CPU2_RD_CMPL_FIFO_STATUS / HMBC CPU2 Read Completion FIFO Status
    uint32_t hmbcCpu2ReadCompletionFifoReadData;                            // 0x298 : DATM_HMBC_CPU2_RD_CMPL_FIFO_DATA / HMBC CPU2 Read Completion FIFO Read Data
    uint32_t hmbcCpu2ReadCompletionFifoCompletionInfoEntry;                 // 0x29C : DATM_HMBC_CPU2_RD_CMPL_FIFO_INFO / HMBC CPU2 Read Completion FIFO Completion Info Entry
    HmbcDma0CommandFifoStatus_t hmbcDma0CommandFifoStatus;                  // 0x2A0 : DATM_HMBC_DMA0_CMD_FIFO_STATUS / HMBC DMA0 Command FIFO Status
    uint32_t hmbcDma0CommandDw0CommandFifoWritePort;                        // 0x2A4 : DATM_HMBC_DMA0_CMD_DW0 / HMBC DMA0 Command DW0 / Command FIFO Write Port
    uint32_t hmbcDma0CommandDw[3];                                          // 0x2A8 : DATM_HMBC_DMA0_CMD_DW1 / HMBC DMA0 Command DW1
    HmbcDma0CompletionFifoStatus_t hmbcDma0CompletionFifoStatus;            // 0x2B4 : DATM_HMBC_DMA0_CMPL_FIFO_STATUS / HMBC DMA0 Completion FIFO Status
    uint32_t hmbcDma0ReadCompletionFifoInfo;                                // 0x2B8 : DATM_HMBC_DMA0_RD_CMPL_FIFO_INFO / HMBC DMA0 Read Completion FIFO Info
    uint32_t hmbcDma0WriteCompletionFifoInfo;                               // 0x2BC : DATM_HMBC_DMA0_WR_CMPL_FIFO_INFO / HMBC DMA0 Write Completion FIFO Info
    HmbcDma0CommandFifoStatus_t hmbcDma1CommandFifoStatus;                  // 0x2C0 : DATM_HMBC_DMA1_CMD_FIFO_STATUS / HMBC DMA1 Command FIFO Status
    uint32_t hmbcDma1CommandDw0CommandFifoWritePort;                        // 0x2C4 : DATM_HMBC_DMA1_CMD_DW0 / HMBC DMA1 Command DW0 / Command FIFO Write Port
    uint32_t hmbcDma1CommandDw[3];                                          // 0x2C8 : DATM_HMBC_DMA1_CMD_DW1 / HMBC DMA1 Command DW1
    HmbcDma0CompletionFifoStatus_t hmbcDma1CompletionFifoStatus;            // 0x2D4 : DATM_HMBC_DMA1_CMPL_FIFO_STATUS / HMBC DMA1 Completion FIFO Status
    uint32_t hmbcDma1ReadCompletionFifoInfo;                                // 0x2D8 : DATM_HMBC_DMA1_RD_CMPL_FIFO_INFO / HMBC DMA1 Read Completion FIFO Info
    uint32_t hmbcDma1WriteCompletionFifoInfo;                               // 0x2DC : DATM_HMBC_DMA1_WR_CMPL_FIFO_INFO / HMBC DMA1 Write Completion FIFO Info
    HmbcDma0CommandFifoStatus_t hmbcDma2CommandFifoStatus;                  // 0x2E0 : DATM_HMBC_DMA2_CMD_FIFO_STATUS / HMBC DMA2 Command FIFO Status
    uint32_t hmbcDma2CommandDw0CommandFifoWritePort;                        // 0x2E4 : DATM_HMBC_DMA2_CMD_DW0 / HMBC DMA2 Command DW0 / Command FIFO Write Port
    uint32_t hmbcDma2CommandDw[3];                                          // 0x2E8 : DATM_HMBC_DMA2_CMD_DW1 / HMBC DMA2 Command DW1
    HmbcDma0CompletionFifoStatus_t hmbcDma2CompletionFifoStatus;            // 0x2F4 : DATM_HMBC_DMA2_CMPL_FIFO_STATUS / HMBC DMA2 Completion FIFO Status
    uint32_t hmbcDma2ReadCompletionFifoInfo;                                // 0x2F8 : DATM_HMBC_DMA2_RD_CMPL_FIFO_INFO / HMBC DMA2 Read Completion FIFO Info
    uint32_t hmbcDma2WriteCompletionFifoInfo;                               // 0x2FC : DATM_HMBC_DMA2_WR_CMPL_FIFO_INFO / HMBC DMA2 Write Completion FIFO Info
    uint32_t hmbcReadDataDw0WithParityError;                                // 0x300 : DATM_HMBC_RD_ERR_DW0 / HMBC Read Data DW0 with Parity Error
    uint32_t hmbcReadDataDw1WithParityError;                                // 0x304 : DATM_HMBC_RD_ERR_DW1 / HMBC Read Data DW1 with Parity Error
    uint32_t hmbcReadDataDw2WithParityError;                                // 0x308 : DATM_HMBC_RD_ERR_DW2 / HMBC Read Data DW2 with Parity Error
    uint32_t hmbcReadDataDw3WithParityError;                                // 0x30C : DATM_HMBC_RD_ERR_DW3 / HMBC Read Data DW3 with Parity Error
    uint32_t hmbcReadDataDw4WithParityError;                                // 0x310 : DATM_HMBC_RD_ERR_DW4 / HMBC Read Data DW4 with Parity Error
    uint32_t hmbcReadDataDw5WithParityError;                                // 0x314 : DATM_HMBC_RD_ERR_DW5 / HMBC Read Data DW5 with Parity Error
    uint32_t hmbcReadDataDw6WithParityError;                                // 0x318 : DATM_HMBC_RD_ERR_DW6 / HMBC Read Data DW6 with Parity Error
    uint32_t hmbcReadDataDw7WithParityError;                                // 0x31C : DATM_HMBC_RD_ERR_DW7 / HMBC Read Data DW7 with Parity Error
    uint8_t rsvd320[8];                                                     // 0x320 : rsvd_320 / rsvd_320
    uint32_t hmbcReadDataErrorSyndrome;                                     // 0x328 : DATM_HMBC_RD_ERR_SYND / HMBC Read Data Error Syndrome
    HmbcReadErrorFifoStatus_t hmbcReadErrorFifoStatus;                      // 0x32C : DATM_HMBC_RD_ERR_FIFO_STATUS / HMBC Read Error FIFO Status
    HmbcCpu0WriteRequestFifoStatus_t hmbcCpu3WriteRequestFifoStatus;        // 0x330 : DATM_HMBC_CPU3_WR_REQ_FIFO_STATUS / HMBC CPU3 Write Request FIFO Status
    uint32_t hmbcCpu3WriteRequestFifoWriteData;                             // 0x334 : DATM_HMBC_CPU3_WR_REQ_FIFO_DATA / HMBC CPU3 Write Request FIFO Write Data
    uint32_t hmbcCpu3WriteRequestFifoWriteAddress;                          // 0x338 : DATM_HMBC_CPU3_WR_REQ_FIFO_ADDR / HMBC CPU3 Write Request FIFO Write Address
    uint32_t hmbcCpu3WriteRequestFifoWriteRequestId;                        // 0x33C : DATM_HMBC_CPU3_WR_REQ_FIFO_REQ_ID / HMBC CPU3 Write Request FIFO Write Request ID
    HmbcCpu0WriteCompletionFifoStatus_t hmbcCpu3WriteCompletionFifoStatus;  // 0x340 : DATM_HMBC_CPU3_WR_CMPL_FIFO_STATUS / HMBC CPU3 Write Completion FIFO Status
    uint32_t hmbcCpu3WriteCompletionFifoCompletionInfoEntry;                // 0x344 : DATM_HMBC_CPU3_WR_CMPL_FIFO_INFO / HMBC CPU3 Write Completion FIFO Completion Info Entry
    HmbcCpu0ReadRequestFifoStatus_t hmbcCpu3ReadRequestFifoStatus;          // 0x348 : DATM_HMBC_CPU3_RD_REQ_FIFO_STATUS / HMBC CPU3 Read Request FIFO Status
    uint32_t hmbcCpu3ReadRequestFifoReadAddress;                            // 0x34C : DATM_HMBC_CPU3_RD_REQ_FIFO_ADDR / HMBC CPU3 Read Request FIFO Read Address
    uint32_t hmbcCpu3ReadRequestFifoWritePort;                              // 0x350 : DATM_HMBC_CPU3_RD_REQ_FIFO_REQ_ID / HMBC CPU3 Read Request FIFO Write Port
    HmbcCpu0ReadCompletionFifoStatus_t hmbcCpu3ReadCompletionFifoStatus;    // 0x354 : DATM_HMBC_CPU3_RD_CMPL_FIFO_STATUS / HMBC CPU3 Read Completion FIFO Status
    uint32_t hmbcCpu3ReadCompletionFifoReadData;                            // 0x358 : DATM_HMBC_CPU3_RD_CMPL_FIFO_DATA / HMBC CPU3 Read Completion FIFO Read Data
    uint32_t hmbcCpu3ReadCompletionFifoCompletionInfoEntry;                 // 0x35C : DATM_HMBC_CPU3_RD_CMPL_FIFO_INFO / HMBC CPU3 Read Completion FIFO Completion Info Entry
    HmbcDma0CommandFifoStatus_t hmbcDma3CommandFifoStatus;                  // 0x360 : DATM_HMBC_DMA3_CMD_FIFO_STATUS / HMBC DMA3 Command FIFO Status
    uint32_t hmbcDma3CommandDw0CommandFifoWritePort;                        // 0x364 : DATM_HMBC_DMA3_CMD_DW0 / HMBC DMA3 Command DW0 / Command FIFO Write Port
    uint32_t hmbcDma3CommandDw[3];                                          // 0x368 : DATM_HMBC_DMA3_CMD_DW1 / HMBC DMA3 Command DW1
    HmbcDma0CompletionFifoStatus_t hmbcDma3CompletionFifoStatus;            // 0x374 : DATM_HMBC_DMA3_CMPL_FIFO_STATUS / HMBC DMA3 Completion FIFO Status
    uint32_t hmbcDma3ReadCompletionFifoInfo;                                // 0x378 : DATM_HMBC_DMA3_RD_CMPL_FIFO_INFO / HMBC DMA3 Read Completion FIFO Info
    uint32_t hmbcDma3WriteCompletionFifoInfo;                               // 0x37C : DATM_HMBC_DMA3_WR_CMPL_FIFO_INFO / HMBC DMA3 Write Completion FIFO Info
    DppSeparateModeBaseAddressMsb_t dppSeparateModeBaseAddressMsb;          // 0x380 : DATM_DPP_SEP_BASE_ADDR_MSB / DPP Separate Mode Base Address MSB
    uint8_t rsvd384[28];                                                    // 0x384 : rsvd_384 / rsvd_384
    LbaFormatExt_t lbaFormatExt[16];                                        // 0x3A0 : DATM_LBAF_EXT0 / LBA Format Ext 0
    uint32_t datmZcPi23[2];                                                 // 0x3E0 : DATM_ZC_PI2 / DATM_ZC_PI2
} NvmeDatm_t;

COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerConfigRegister0)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerConfigRegister1)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerConfigRegister2)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerConfigRegister3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerControlRegister0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerControlRegister1)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerControlRegister2)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerControlRegister3)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerStatusRegister0)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerStatusRegister1)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerStatusRegister2)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,lbaFormat)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,prpSetupEngineCfg)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerErrorInformation)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerErrorMessage1stDw)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerErrorMessage2ndDw)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWriteEngineStatus)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWriteEngineControl)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dppSeparateModeBaseAddress)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dppSeparateModeControlRegister)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,streamingControllerControlRegister0)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerSsdFetcherCfg)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,writeCmdSsdBaseAddress)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,readCmdSsdBaseAddress)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,ssdListMaximumEntryCount)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerCurrentSegmentSsdPointer)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerCurrentSegmentSsdOffset)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerSetSsdPointer)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerSetSsdOffset)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmAxiAbortControl)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmAxiAbortStatus)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmReadCommandCount)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmReadDataCount)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWriteCommandCount)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWriteDataCount)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDabWriteCfg)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDabReadCfg)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmMonSel0)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWePcieDebugControl)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmWeAxiWriteDebugControl)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmPrpCnt)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmUrgentPrpCnt)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDcCfg)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDcRmtFctAddr)==0x144,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDcPrpCcFifoAddr)==0x150,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDcHwllEcuReqAddr)==0x154,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmDcHwllTxDoneAddr)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hostMemoryBufferAxiBaseAddress)==0x178,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hostMemoryBufferSize)==0x17C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcTableInitializationStart)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hostMemoryDescListLowerAddress)==0x184,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hostMemoryDescListUpperAddress)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcTableInitializationDone)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0WriteRequestFifoWriteData)==0x194,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0WriteRequestFifoWriteAddress)==0x198,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0WriteRequestFifoWriteRequestId)==0x19C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0WriteCompletionFifoCompletionInfoEntry)==0x1A4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0ReadRequestFifoReadAddress)==0x1AC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0ReadRequestFifoWritePort)==0x1B0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0ReadCompletionFifoReadData)==0x1B8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu0ReadCompletionFifoCompletionInfoEntry)==0x1BC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmHmbCmdFifoWrPort)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmHmbCmdFifoStatus)==0x1C4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcHostMemoryDescListEntryCount)==0x1C8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcHostMemoryDescListAxiBaseAddress)==0x1CC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmPrpatIndirectAccessWriteData)==0x1D8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmCmdDeactivationFifoWrPort)==0x1E8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmCmdDeactivationFifoStatus)==0x1EC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmLcCfg0)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmLcPrpBaseAddr)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmLcCfg1)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmSglBaseAddr)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmSglCfg2)==0x210,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmMetaSglBaseAddr)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmSglCfg3)==0x218,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmZcPi)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,mpeccSyndromeErrorInformation)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerMpeccErrorMessage1stDw)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerMpeccErrorMessage2ndDw)==0x230,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dataManagerMpeccErrorMessage3rdDw)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDatapathCfg)==0x238,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1WriteRequestFifoWriteData)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1WriteRequestFifoWriteAddress)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1WriteRequestFifoWriteRequestId)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1WriteCompletionFifoCompletionInfoEntry)==0x254,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1ReadRequestFifoReadAddress)==0x25C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1ReadRequestFifoWritePort)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1ReadCompletionFifoReadData)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu1ReadCompletionFifoCompletionInfoEntry)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2WriteRequestFifoWriteData)==0x274,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2WriteRequestFifoWriteAddress)==0x278,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2WriteRequestFifoWriteRequestId)==0x27C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2WriteCompletionFifoCompletionInfoEntry)==0x284,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2ReadRequestFifoReadAddress)==0x28C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2ReadRequestFifoWritePort)==0x290,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2ReadCompletionFifoReadData)==0x298,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu2ReadCompletionFifoCompletionInfoEntry)==0x29C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma0CommandDw0CommandFifoWritePort)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma0CommandDw)==0x2A8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma0ReadCompletionFifoInfo)==0x2B8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma0WriteCompletionFifoInfo)==0x2BC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma1CommandDw0CommandFifoWritePort)==0x2C4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma1CommandDw)==0x2C8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma1ReadCompletionFifoInfo)==0x2D8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma1WriteCompletionFifoInfo)==0x2DC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma2CommandDw0CommandFifoWritePort)==0x2E4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma2CommandDw)==0x2E8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma2ReadCompletionFifoInfo)==0x2F8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma2WriteCompletionFifoInfo)==0x2FC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw0WithParityError)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw1WithParityError)==0x304,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw2WithParityError)==0x308,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw3WithParityError)==0x30C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw4WithParityError)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw5WithParityError)==0x314,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw6WithParityError)==0x318,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataDw7WithParityError)==0x31C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadDataErrorSyndrome)==0x328,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcReadErrorFifoStatus)==0x32C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3WriteRequestFifoWriteData)==0x334,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3WriteRequestFifoWriteAddress)==0x338,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3WriteRequestFifoWriteRequestId)==0x33C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3WriteCompletionFifoCompletionInfoEntry)==0x344,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3ReadRequestFifoReadAddress)==0x34C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3ReadRequestFifoWritePort)==0x350,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3ReadCompletionFifoReadData)==0x358,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcCpu3ReadCompletionFifoCompletionInfoEntry)==0x35C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma3CommandDw0CommandFifoWritePort)==0x364,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma3CommandDw)==0x368,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma3ReadCompletionFifoInfo)==0x378,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,hmbcDma3WriteCompletionFifoInfo)==0x37C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,dppSeparateModeBaseAddressMsb)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,lbaFormatExt)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeDatm_t,datmZcPi23)==0x3E0,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeDatm_t rNvmeDatm; ///< 0x15011000
extern volatile NvmeDatm_t rNvmeDatmFpp; ///< 0xF5011000
