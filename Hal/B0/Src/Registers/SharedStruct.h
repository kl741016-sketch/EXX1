#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//
//! @file
//! @brief Common Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SysTypes.h"

//-----------------------------------------------------------------------------
// Register structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_MODE_CLEAR            :1;      ///<BIT [0] ERROR_MODE_CLEAR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVDP_1
    } b;
} PciePfX2RasdpErrorModeClearOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_ACTIVE_STATE_LINK_PM_CONTROL :2;      ///<BIT [1:0] PCIE_CAP_ACTIVE_STATE_LINK_PM_CONTROL
        uint32_t RSVD_2                      :1;      ///<BIT [2] RSVDP_2
        uint32_t PCIE_CAP_RCB                :1;      ///<BIT [3] PCIE_CAP_RCB
        uint32_t PCIE_CAP_LINK_DISABLE       :1;      ///<BIT [4] PCIE_CAP_LINK_DISABLE
        uint32_t PCIE_CAP_RETRAIN_LINK       :1;      ///<BIT [5] PCIE_CAP_RETRAIN_LINK
        uint32_t PCIE_CAP_COMMON_CLK_CONFIG  :1;      ///<BIT [6] PCIE_CAP_COMMON_CLK_CONFIG
        uint32_t PCIE_CAP_EXTENDED_SYNCH     :1;      ///<BIT [7] PCIE_CAP_EXTENDED_SYNCH
        uint32_t PCIE_CAP_EN_CLK_POWER_MAN   :1;      ///<BIT [8] PCIE_CAP_EN_CLK_POWER_MAN
        uint32_t PCIE_CAP_HW_AUTO_WIDTH_DISABLE :1;      ///<BIT [9] PCIE_CAP_HW_AUTO_WIDTH_DISABLE
        uint32_t PCIE_CAP_LINK_BW_MAN_INT_EN :1;      ///<BIT [10] PCIE_CAP_LINK_BW_MAN_INT_EN
        uint32_t PCIE_CAP_LINK_AUTO_BW_INT_EN :1;      ///<BIT [11] PCIE_CAP_LINK_AUTO_BW_INT_EN
        uint32_t RSVD_12_13                  :2;      ///<BIT [13:12] RSVDP_12
        uint32_t PCIE_CAP_DRS_SIGNALING_CONTROL :2;      ///<BIT [15:14] PCIE_CAP_DRS_SIGNALING_CONTROL
        uint32_t PCIE_CAP_LINK_SPEED         :4;      ///<BIT [19:16] PCIE_CAP_LINK_SPEED
        uint32_t PCIE_CAP_NEGO_LINK_WIDTH    :6;      ///<BIT [25:20] PCIE_CAP_NEGO_LINK_WIDTH
        uint32_t RSVD_26                     :1;      ///<BIT [26] RSVDP_26
        uint32_t PCIE_CAP_LINK_TRAINING      :1;      ///<BIT [27] PCIE_CAP_LINK_TRAINING
        uint32_t PCIE_CAP_SLOT_CLK_CONFIG    :1;      ///<BIT [28] PCIE_CAP_SLOT_CLK_CONFIG
        uint32_t PCIE_CAP_DLL_ACTIVE         :1;      ///<BIT [29] PCIE_CAP_DLL_ACTIVE
        uint32_t PCIE_CAP_LINK_BW_MAN_STATUS :1;      ///<BIT [30] PCIE_CAP_LINK_BW_MAN_STATUS
        uint32_t PCIE_CAP_LINK_AUTO_BW_STATUS :1;      ///<BIT [31] PCIE_CAP_LINK_AUTO_BW_STATUS
    } b;
} PciePfX2LinkControlLinkStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_MAX_PAYLOAD_SIZE   :3;      ///<BIT [2:0] PCIE_CAP_MAX_PAYLOAD_SIZE
        uint32_t PCIE_CAP_PHANTOM_FUNC_SUPPORT :2;      ///<BIT [4:3] PCIE_CAP_PHANTOM_FUNC_SUPPORT
        uint32_t PCIE_CAP_EXT_TAG_SUPP       :1;      ///<BIT [5] PCIE_CAP_EXT_TAG_SUPP
        uint32_t PCIE_CAP_EP_L0S_ACCPT_LATENCY :3;      ///<BIT [8:6] PCIE_CAP_EP_L0S_ACCPT_LATENCY
        uint32_t PCIE_CAP_EP_L1_ACCPT_LATENCY :3;      ///<BIT [11:9] PCIE_CAP_EP_L1_ACCPT_LATENCY
        uint32_t RSVD_12_14                  :3;      ///<BIT [14:12] RSVDP_12
        uint32_t PCIE_CAP_ROLE_BASED_ERR_REPORT :1;      ///<BIT [15] PCIE_CAP_ROLE_BASED_ERR_REPORT
        uint32_t RSVD_16_17                  :2;      ///<BIT [17:16] RSVDP_16
        uint32_t PCIE_CAP_CAP_SLOT_PWR_LMT_VALUE :8;      ///<BIT [25:18] PCIE_CAP_CAP_SLOT_PWR_LMT_VALUE
        uint32_t PCIE_CAP_CAP_SLOT_PWR_LMT_SCALE :2;      ///<BIT [27:26] PCIE_CAP_CAP_SLOT_PWR_LMT_SCALE
        uint32_t PCIE_CAP_FLR_CAP            :1;      ///<BIT [28] PCIE_CAP_FLR_CAP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2DeviceCapabilities_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_TLP_FC_CREDIT_NON_RETURN :1;      ///<BIT [0] RX_TLP_FC_CREDIT_NON_RETURN
        uint32_t TX_RETRY_BUFFER_NE          :1;      ///<BIT [1] TX_RETRY_BUFFER_NE
        uint32_t RX_QUEUE_NON_EMPTY          :1;      ///<BIT [2] RX_QUEUE_NON_EMPTY
        uint32_t RX_QUEUE_OVERFLOW           :1;      ///<BIT [3] RX_QUEUE_OVERFLOW
        uint32_t RSVD_4_12                   :9;      ///<BIT [12:4] RSVDP_4
        uint32_t RX_SERIALIZATION_Q_NON_EMPTY :1;      ///<BIT [13] RX_SERIALIZATION_Q_NON_EMPTY
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] Reserved
        uint32_t TIMER_MOD_FLOW_CONTROL      :13;     ///<BIT [28:16] TIMER_MOD_FLOW_CONTROL
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] RSVDP_29
        uint32_t TIMER_MOD_FLOW_CONTROL_EN   :1;      ///<BIT [31] TIMER_MOD_FLOW_CONTROL_EN
    } b;
} PciePfX2QueueStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LNR_EXT_CAP_ID              :16;     ///<BIT [15:0] LNR_EXT_CAP_ID
        uint32_t LNR_CAP_VERSION             :4;      ///<BIT [19:16] LNR_CAP_VERSION
        uint32_t LNR_NEXT_OFFSET             :12;     ///<BIT [31:20] LNR_NEXT_OFFSET
    } b;
} PciePfX2LnrExtCapHdrOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_FS_SPKLEN              :8;      ///<BIT [7:0] I2C0_FS_SPKLEN
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} I2cSsAndFsSpikeSuppressionLimitPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_PBA_BIR            :3;      ///<BIT [2:0] PCI_MSIX_PBA_BIR
        uint32_t PCI_MSIX_PBA_OFFSET         :29;     ///<BIT [31:3] PCI_MSIX_PBA_OFFSET
    } b;
} PciePfMaskX2ShadowMsixPbaOffset_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RASDES_TBA_WTC              :2;      ///<BIT [1:0] RASDES_TBA_WTC
        uint32_t RASDES_TBA_RTC              :2;      ///<BIT [3:2] RASDES_TBA_RTC
        uint32_t RASDES_TBA_KP               :3;      ///<BIT [6:4] RASDES_TBA_KP
        uint32_t MCPL_SB_RAM_WTSEL           :2;      ///<BIT [8:7] MCPL_SB_RAM_WTSEL
        uint32_t MCPL_SB_RAM_RTSEL           :2;      ///<BIT [10:9] MCPL_SB_RAM_RTSEL
        uint32_t MCPL_SB_RAM_MTSEL           :2;      ///<BIT [12:11] MCPL_SB_RAM_MTSEL
        uint32_t MCPL_A2C_CDC_RAM_WTC        :2;      ///<BIT [14:13] MCPL_A2C_CDC_RAM_WTC
        uint32_t MCPL_A2C_CDC_RAM_RTC        :2;      ///<BIT [16:15] MCPL_A2C_CDC_RAM_RTC
        uint32_t MCPL_A2C_CDC_RAM_KP         :3;      ///<BIT [19:17] MCPL_A2C_CDC_RAM_KP
        uint32_t WREQ_C2A_CDC_WTC            :2;      ///<BIT [21:20] WREQ_C2A_CDC_WTC
        uint32_t WREQ_C2A_CDC_RTC            :2;      ///<BIT [23:22] WREQ_C2A_CDC_RTC
        uint32_t WREQ_C2A_CDC_KP             :3;      ///<BIT [26:24] WREQ_C2A_CDC_KP
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] reserved
    } b;
} PcieX2AssistMemoryRtcWtcReg2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_M_RX_UNDER             :1;      ///<BIT [0] I2C0_M_RX_UNDER
        uint32_t I2C0_M_RX_OVER              :1;      ///<BIT [1] I2C0_M_RX_OVER
        uint32_t I2C0_M_RX_FULL              :1;      ///<BIT [2] I2C0_M_RX_FULL
        uint32_t I2C0_M_TX_OVER              :1;      ///<BIT [3] I2C0_M_TX_OVER
        uint32_t I2C0_M_TX_EMPTY             :1;      ///<BIT [4] I2C0_M_TX_EMPTY
        uint32_t I2C0_M_RD_REQ               :1;      ///<BIT [5] I2C0_M_RD_REQ
        uint32_t I2C0_M_TX_ABRT              :1;      ///<BIT [6] I2C0_M_TX_ABRT
        uint32_t I2C0_M_RX_DONE              :1;      ///<BIT [7] I2C0_M_RX_DONE
        uint32_t I2C0_M_ACTIVITY             :1;      ///<BIT [8] I2C0_M_ACTIVITY
        uint32_t I2C0_M_STOP_DET             :1;      ///<BIT [9] I2C0_M_STOP_DET
        uint32_t I2C0_M_START_DET            :1;      ///<BIT [10] I2C0_M_START_DET
        uint32_t I2C0_M_GEN_CALL             :1;      ///<BIT [11] I2C0_M_GEN_CALL
        uint32_t I2C0_M_RESTART_DET          :1;      ///<BIT [12] I2C0_M_RESTART_DET
        uint32_t I2C0_M_MST_ON_HOLD          :1;      ///<BIT [13] I2C0_M_MST_ON_HOLD
        uint32_t I2C0_M_SCL_STUCK_AT_LOW     :1;      ///<BIT [14] I2C0_M_SCL_STUCK_AT_LOW
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] reserved
    } b;
} I2cIntrMaskPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSTR_RD_CNT                 :10;     ///<BIT [9:0] MSTR_RD_CNT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t MSTR_WR_CNT                 :10;     ///<BIT [25:16] MSTR_WR_CNT
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} PcieX2AssistAxiMasterPedingRequestCount_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SLV_RD_CNT                  :10;     ///<BIT [9:0] SLV_RD_CNT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] Reserved
        uint32_t SLV_WR_CNT                  :10;     ///<BIT [25:16] SLV_WR_CNT
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} PcieX2AssistAxiSlavePedingRequestCount_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVDP_0
        uint32_t AX_SNP_EN                   :1;      ///<BIT [1] AX_SNP_EN
        uint32_t RSVD_2                      :1;      ///<BIT [2] RSVDP_2
        uint32_t AX_MSTR_ORDR_P_EVENT_SEL    :2;      ///<BIT [4:3] AX_MSTR_ORDR_P_EVENT_SEL
        uint32_t RSVD_5_6                    :2;      ///<BIT [6:5] RSVDP_5
        uint32_t AX_MSTR_ZEROLREAD_FW        :1;      ///<BIT [7] AX_MSTR_ZEROLREAD_FW
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2AmbaOrderingCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAM_ADDR_UNCORR_ERROR       :27;     ///<BIT [26:0] RAM_ADDR_UNCORR_ERROR
        uint32_t RSVD_27                     :1;      ///<BIT [27] RSVDP_27
        uint32_t RAM_INDEX_UNCORR_ERROR      :4;      ///<BIT [31:28] RAM_INDEX_UNCORR_ERROR
    } b;
} PciePfX2RasdpRamAddrUncorrErrorOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UNCORR_COUNTER              :8;      ///<BIT [7:0] UNCORR_COUNTER
        uint32_t RSVD_8_19                   :12;     ///<BIT [19:8] RSVDP_8
        uint32_t UNCORR_COUNTER_SELECTED_REGION :4;      ///<BIT [23:20] UNCORR_COUNTER_SELECTED_REGION
        uint32_t UNCORR_COUNTER_SELECTED     :8;      ///<BIT [31:24] UNCORR_COUNTER_SELECTED
    } b;
} PciePfX2RasdpUncorrCountReportOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLR_PF_ACTIVE_EN            :1;      ///<BIT [0] FLR_PF_ACTIVE_EN
        uint32_t CFG_LINK_EQ_REQ_INT_STATUS_EN :1;      ///<BIT [1] CFG_LINK_EQ_REQ_INT_STATUS_EN
        uint32_t CFG_BUS_MASTER_EN_INT_EN    :1;      ///<BIT [2] CFG_BUS_MASTER_EN_INT_EN
        uint32_t LINK_REQ_RST_NOT_EN         :1;      ///<BIT [3] LINK_REQ_RST_NOT_EN
        uint32_t RADM_PM_TURNOFF_EN          :1;      ///<BIT [4] RADM_PM_TURNOFF_EN
        uint32_t D3HOT_EXIT_EN               :1;      ///<BIT [5] D3HOT_EXIT_EN
        uint32_t D3HOT_ENTER_EN              :1;      ///<BIT [6] D3HOT_ENTER_EN
        uint32_t VPD_EN                      :1;      ///<BIT [7] VPD_EN
        uint32_t ERROR_EN                    :1;      ///<BIT [8] ERROR_EN
        uint32_t FLR_VF_EN                   :1;      ///<BIT [9] FLR_VF_EN
        uint32_t DPA_SUBSTATE_UPDATE_INT_EN  :1;      ///<BIT [10] DPA_SUBSTATE_UPDATE_INT_EN
        uint32_t SMLH_REQ_RST_NOT_EN         :1;      ///<BIT [11] SMLH_REQ_RST_NOT_EN
        uint32_t LTSSM_HR_DB_DET_EN          :1;      ///<BIT [12] LTSSM_HR_DB_DET_EN
        uint32_t RSVD_13                     :1;      ///<BIT [13] reserved
        uint32_t RADM_VENDOR_MSG_EN          :1;      ///<BIT [14] RADM_VENDOR_MSG_EN
        uint32_t PM_L1_ENTRY_STARTED_EN      :1;      ///<BIT [15] PM_L1_ENTRY_STARTED_EN
        uint32_t CII_INT_MATCH0_EN           :1;      ///<BIT [16] CII_INT_MATCH0_EN
        uint32_t CII_INT_MATCH1_EN           :1;      ///<BIT [17] CII_INT_MATCH1_EN
        uint32_t CII_INT_MATCH2_EN           :1;      ///<BIT [18] CII_INT_MATCH2_EN
        uint32_t CII_INT_MATCH3_EN           :1;      ///<BIT [19] CII_INT_MATCH3_EN
        uint32_t CII_INT_MATCH4_EN           :1;      ///<BIT [20] CII_INT_MATCH4_EN
        uint32_t CII_INT_MATCH5_EN           :1;      ///<BIT [21] CII_INT_MATCH5_EN
        uint32_t CII_INT_MATCH6_EN           :1;      ///<BIT [22] CII_INT_MATCH6_EN
        uint32_t CII_INT_MATCH7_EN           :1;      ///<BIT [23] CII_INT_MATCH7_EN
        uint32_t PWR_BUDGET_EN               :1;      ///<BIT [24] PWR_BUDGET_EN
        uint32_t LTSSM_L2_EXIT_EN            :1;      ///<BIT [25] LTSSM_L2_EXIT_EN
        uint32_t LTSSM_L1_2_EXIT_EN          :1;      ///<BIT [26] LTSSM_L1_2_EXIT_EN
        uint32_t LTSSM_L1_2_ENTER_EN         :1;      ///<BIT [27] LTSSM_L1_2_ENTER_EN
        uint32_t LTSSM_L1_1_EXIT_EN          :1;      ///<BIT [28] LTSSM_L1_1_EXIT_EN
        uint32_t LTSSM_L1_1_ENTER_EN         :1;      ///<BIT [29] LTSSM_L1_1_ENTER_EN
        uint32_t LTSSM_L1_EXIT_EN            :1;      ///<BIT [30] LTSSM_L1_EXIT_EN
        uint32_t LTSSM_L1_ENTER_EN           :1;      ///<BIT [31] LTSSM_L1_ENTER_EN
    } b;
} PcieX2AssistPcieCoreIntrEnable_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AMBA_ERROR_RESPONSE_GLOBAL  :1;      ///<BIT [0] AMBA_ERROR_RESPONSE_GLOBAL
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVDP_1
        uint32_t AMBA_ERROR_RESPONSE_VENDORID :1;      ///<BIT [2] AMBA_ERROR_RESPONSE_VENDORID
        uint32_t AMBA_ERROR_RESPONSE_CRS     :2;      ///<BIT [4:3] AMBA_ERROR_RESPONSE_CRS
        uint32_t RSVD_5_9                    :5;      ///<BIT [9:5] RSVDP_5
        uint32_t AMBA_ERROR_RESPONSE_MAP     :6;      ///<BIT [15:10] AMBA_ERROR_RESPONSE_MAP
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2AmbaErrorResponseDefaultOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_INTR               :1;      ///<BIT [0] I2C0_CLR_INTR
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearCombinedAndIndividualIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W0_INTR_ID                  :8;      ///<BIT [7:0] W0_INTR_ID
        uint32_t W1_INTR_ID                  :8;      ///<BIT [15:8] W1_INTR_ID
        uint32_t W2_INTR_ID                  :8;      ///<BIT [23:16] W2_INTR_ID
        uint32_t W3_INTR_ID                  :8;      ///<BIT [31:24] W3_INTR_ID
    } b;
} WdtX32IntrW3w0Id_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AUX_CLK_FREQ                :10;     ///<BIT [9:0] AUX_CLK_FREQ
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVDP_10
    } b;
} PciePfX2AuxClkFreqOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GEN3_ZRXDC_NONCOMPL         :1;      ///<BIT [0] GEN3_ZRXDC_NONCOMPL
        uint32_t NO_SEED_VALUE_CHANGE        :1;      ///<BIT [1] NO_SEED_VALUE_CHANGE
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t DISABLE_SCRAMBLER_GEN_3     :1;      ///<BIT [8] DISABLE_SCRAMBLER_GEN_3
        uint32_t EQ_PHASE_2_3                :1;      ///<BIT [9] EQ_PHASE_2_3
        uint32_t EQ_EIEOS_CNT                :1;      ///<BIT [10] EQ_EIEOS_CNT
        uint32_t EQ_REDO                     :1;      ///<BIT [11] EQ_REDO
        uint32_t RXEQ_PH01_EN                :1;      ///<BIT [12] RXEQ_PH01_EN
        uint32_t RXEQ_RGRDLESS_RXTS          :1;      ///<BIT [13] RXEQ_RGRDLESS_RXTS
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVDP_14
        uint32_t GEN3_EQUALIZATION_DISABLE   :1;      ///<BIT [16] GEN3_EQUALIZATION_DISABLE
        uint32_t GEN3_DLLP_XMT_DELAY_DISABLE :1;      ///<BIT [17] GEN3_DLLP_XMT_DELAY_DISABLE
        uint32_t GEN3_DC_BALANCE_DISABLE     :1;      ///<BIT [18] GEN3_DC_BALANCE_DISABLE
        uint32_t RSVD_19_20                  :2;      ///<BIT [20:19] RSVDP_19
        uint32_t AUTO_EQ_DISABLE             :1;      ///<BIT [21] AUTO_EQ_DISABLE
        uint32_t USP_SEND_8GT_EQ_TS2_DISABLE :1;      ///<BIT [22] USP_SEND_8GT_EQ_TS2_DISABLE
        uint32_t GEN3_EQ_INVREQ_EVAL_DIFF_DISABLE :1;      ///<BIT [23] GEN3_EQ_INVREQ_EVAL_DIFF_DISABLE
        uint32_t RATE_SHADOW_SEL             :2;      ///<BIT [25:24] RATE_SHADOW_SEL
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVDP_26
    } b;
} PciePfX2Gen3RelatedOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_PBA_BIR            :3;      ///<BIT [2:0] PCI_MSIX_PBA_BIR
        uint32_t PCI_MSIX_PBA_OFFSET         :29;     ///<BIT [31:3] PCI_MSIX_PBA_OFFSET
    } b;
} PciePfX2MsixPbaOffset_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_PROT_DISABLE_TX       :1;      ///<BIT [0] ERROR_PROT_DISABLE_TX
        uint32_t ERROR_PROT_DISABLE_AXI_BRIDGE_MASTER :1;      ///<BIT [1] ERROR_PROT_DISABLE_AXI_BRIDGE_MASTER
        uint32_t ERROR_PROT_DISABLE_AXI_BRIDGE_OUTBOUND :1;      ///<BIT [2] ERROR_PROT_DISABLE_AXI_BRIDGE_OUTBOUND
        uint32_t ERROR_PROT_DISABLE_DMA_WRITE :1;      ///<BIT [3] ERROR_PROT_DISABLE_DMA_WRITE
        uint32_t ERROR_PROT_DISABLE_LAYER2_TX :1;      ///<BIT [4] ERROR_PROT_DISABLE_LAYER2_TX
        uint32_t ERROR_PROT_DISABLE_LAYER3_TX :1;      ///<BIT [5] ERROR_PROT_DISABLE_LAYER3_TX
        uint32_t ERROR_PROT_DISABLE_ADM_TX   :1;      ///<BIT [6] ERROR_PROT_DISABLE_ADM_TX
        uint32_t ERROR_PROT_DISABLE_CXS_TX   :1;      ///<BIT [7] ERROR_PROT_DISABLE_CXS_TX
        uint32_t ERROR_PROT_DISABLE_DTIM_TX  :1;      ///<BIT [8] ERROR_PROT_DISABLE_DTIM_TX
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] RSVDP_9
        uint32_t ERROR_PROT_DISABLE_RX       :1;      ///<BIT [16] ERROR_PROT_DISABLE_RX
        uint32_t ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_COMPLETION :1;      ///<BIT [17] ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_COMPLETION
        uint32_t ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_REQUEST :1;      ///<BIT [18] ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_REQUEST
        uint32_t ERROR_PROT_DISABLE_DMA_READ :1;      ///<BIT [19] ERROR_PROT_DISABLE_DMA_READ
        uint32_t ERROR_PROT_DISABLE_LAYER2_RX :1;      ///<BIT [20] ERROR_PROT_DISABLE_LAYER2_RX
        uint32_t ERROR_PROT_DISABLE_LAYER3_RX :1;      ///<BIT [21] ERROR_PROT_DISABLE_LAYER3_RX
        uint32_t ERROR_PROT_DISABLE_ADM_RX   :1;      ///<BIT [22] ERROR_PROT_DISABLE_ADM_RX
        uint32_t ERROR_PROT_DISABLE_CXS_RX   :1;      ///<BIT [23] ERROR_PROT_DISABLE_CXS_RX
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2RasdpErrorProtCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PB_PCIE_EXTENDED_CAP_ID     :16;     ///<BIT [15:0] PB_PCIE_EXTENDED_CAP_ID
        uint32_t PB_CAP_VERSION              :4;      ///<BIT [19:16] PB_CAP_VERSION
        uint32_t PB_NEXT_OFFSET              :12;     ///<BIT [31:20] PB_NEXT_OFFSET
    } b;
} PciePfX2PbBase_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROM_BAR_ENABLED             :1;      ///<BIT [0] ROM_BAR_ENABLED
        uint32_t ROM_MASK                    :31;     ///<BIT [31:1] ROM_MASK
    } b;
} PciePfMaskX2ExpRomBarMask_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_TYPE0_BAR0_ENABLED      :1;      ///<BIT [0] PCI_TYPE0_BAR0_ENABLED
        uint32_t PCI_TYPE0_BAR0_MASK         :31;     ///<BIT [31:1] PCI_TYPE0_BAR0_MASK
    } b;
} PciePfMaskX2Bar0Mask_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INT_LINE                    :8;      ///<BIT [7:0] INT_LINE
        uint32_t INT_PIN                     :8;      ///<BIT [15:8] INT_PIN
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2MaxLatencyMinGrantIntrPinIntrLine_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UPPR_LIMIT_ADDR_RW          :5;      ///<BIT [4:0] UPPR_LIMIT_ADDR_RW
        uint32_t UPPR_LIMIT_ADDR_HW          :27;     ///<BIT [31:5] UPPR_LIMIT_ADDR_HW
    } b;
} PcieIatuX2IatuUpprLimitAddrOffOutbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAD_DLLP_EN                 :1;      ///<BIT [0] BAD_DLLP_EN
        uint32_t BAD_TLP_EN                  :1;      ///<BIT [1] BAD_TLP_EN
        uint32_t RCV_ERR_EN                  :1;      ///<BIT [2] RCV_ERR_EN
        uint32_t REPLAY_TIMEOUT_EN           :1;      ///<BIT [3] REPLAY_TIMEOUT_EN
        uint32_t REPLAY_ROLLOVER_EN          :1;      ///<BIT [4] REPLAY_ROLLOVER_EN
        uint32_t FC_PROT_EN                  :1;      ///<BIT [5] FC_PROT_EN
        uint32_t DLLP_PROT_EN                :1;      ///<BIT [6] DLLP_PROT_EN
        uint32_t CPL_TIMEOUT_EN              :1;      ///<BIT [7] CPL_TIMEOUT_EN
        uint32_t QOVERFLOW_EN                :1;      ///<BIT [8] QOVERFLOW_EN
        uint32_t UNEXP_CPL_EN                :1;      ///<BIT [9] UNEXP_CPL_EN
        uint32_t CPL_UR_EN                   :1;      ///<BIT [10] CPL_UR_EN
        uint32_t CPL_CA_EN                   :1;      ///<BIT [11] CPL_CA_EN
        uint32_t RCVD_REQ_CA_EN              :1;      ///<BIT [12] RCVD_REQ_CA_EN
        uint32_t RCVD_REQ_UR_EN              :1;      ///<BIT [13] RCVD_REQ_UR_EN
        uint32_t ECRC_EN                     :1;      ///<BIT [14] ECRC_EN
        uint32_t MALFORMED_TLP_EN            :1;      ///<BIT [15] MALFORMED_TLP_EN
        uint32_t CPL_POISONED_EN             :1;      ///<BIT [16] CPL_POISONED_EN
        uint32_t WREQ_POISONED_EN            :1;      ///<BIT [17] WREQ_POISONED_EN
        uint32_t SLV_DP_ERR_EN               :1;      ///<BIT [18] SLV_DP_ERR_EN
        uint32_t MSTR_DP_ERR_EN              :1;      ///<BIT [19] MSTR_DP_ERR_EN
        uint32_t APP_PARITY_ERR_EN           :3;      ///<BIT [22:20] APP_PARITY_ERR_EN
        uint32_t ADV_ERR_EN                  :1;      ///<BIT [23] ADV_ERR_EN
        uint32_t SENT_NF_ERR_EN              :1;      ///<BIT [24] SENT_NF_ERR_EN
        uint32_t SENT_F_ERR_EN               :1;      ///<BIT [25] SENT_F_ERR_EN
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] reserved
    } b;
} PcieX2AssistErrorStatusIntrEnable_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_NACK                   :1;      ///<BIT [0] I2C0_NACK
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} I2cGenerateSlvDataNackPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L1SUB_T_POWER_OFF           :2;      ///<BIT [1:0] L1SUB_T_POWER_OFF
        uint32_t L1SUB_T_L1_2                :4;      ///<BIT [5:2] L1SUB_T_L1_2
        uint32_t L1SUB_T_PCLKACK             :2;      ///<BIT [7:6] L1SUB_T_PCLKACK
        uint32_t L1SUB_LOW_POWER_CLOCK_SWITCH_MODE :1;      ///<BIT [8] L1SUB_LOW_POWER_CLOCK_SWITCH_MODE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVDP_9
    } b;
} PciePfX2L1SubstatesOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_APB_DATA_WIDTH         :2;      ///<BIT [1:0] I2C0_APB_DATA_WIDTH
        uint32_t I2C0_MAX_SPEED_MODE         :2;      ///<BIT [3:2] I2C0_MAX_SPEED_MODE
        uint32_t I2C0_HC_COUNT_VALUES        :1;      ///<BIT [4] I2C0_HC_COUNT_VALUES
        uint32_t I2C0_INTR_IO                :1;      ///<BIT [5] I2C0_INTR_IO
        uint32_t I2C0_HAS_DMA                :1;      ///<BIT [6] I2C0_HAS_DMA
        uint32_t I2C0_ADD_ENCODED_PARAMS     :1;      ///<BIT [7] I2C0_ADD_ENCODED_PARAMS
        uint32_t I2C0_RX_BUFFER_DEPTH        :8;      ///<BIT [15:8] I2C0_RX_BUFFER_DEPTH
        uint32_t I2C0_TX_BUFFER_DEPTH        :8;      ///<BIT [23:16] I2C0_TX_BUFFER_DEPTH
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] reserved
    } b;
} ComponentParameter1Port0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_ERR_STATUS               :1;      ///<BIT [0] RX_ERR_STATUS
        uint32_t RSVD_1_5                    :5;      ///<BIT [5:1] RSVDP_1
        uint32_t BAD_TLP_STATUS              :1;      ///<BIT [6] BAD_TLP_STATUS
        uint32_t BAD_DLLP_STATUS             :1;      ///<BIT [7] BAD_DLLP_STATUS
        uint32_t REPLAY_NO_ROLEOVER_STATUS   :1;      ///<BIT [8] REPLAY_NO_ROLEOVER_STATUS
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] RSVDP_9
        uint32_t RPL_TIMER_TIMEOUT_STATUS    :1;      ///<BIT [12] RPL_TIMER_TIMEOUT_STATUS
        uint32_t ADVISORY_NON_FATAL_ERR_STATUS :1;      ///<BIT [13] ADVISORY_NON_FATAL_ERR_STATUS
        uint32_t CORRECTED_INT_ERR_STATUS    :1;      ///<BIT [14] CORRECTED_INT_ERR_STATUS
        uint32_t HEADER_LOG_OVERFLOW_STATUS  :1;      ///<BIT [15] HEADER_LOG_OVERFLOW_STATUS
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2CorrErrStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APP_L1SUB_DISABLE           :1;      ///<BIT [0] APP_L1SUB_DISABLE
        uint32_t APP_L1_PWR_OFF_EN           :1;      ///<BIT [1] APP_L1_PWR_OFF_EN
        uint32_t APP_DBI_RO_WR_DISABLE       :1;      ///<BIT [2] APP_DBI_RO_WR_DISABLE
        uint32_t APP_RAS_DES_SD_HOLD_LTSSM   :1;      ///<BIT [3] APP_RAS_DES_SD_HOLD_LTSSM
        uint32_t APP_MARGINING_READY         :1;      ///<BIT [4] APP_MARGINING_READY
        uint32_t APP_MARGINING_SOFTWARE_READY :1;      ///<BIT [5] APP_MARGINING_SOFTWARE_READY
        uint32_t APP_RAS_DES_TBA_CTRL        :2;      ///<BIT [7:6] APP_RAS_DES_TBA_CTRL
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] Reserved
        uint32_t PM_L1SUB_STATE              :3;      ///<BIT [18:16] PM_L1SUB_STATE
        uint32_t PM_MASTER_STATE             :5;      ///<BIT [23:19] PM_MASTER_STATE
        uint32_t PM_SLAVE_STATE              :5;      ///<BIT [28:24] PM_SLAVE_STATE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] Reserved
    } b;
} PcieX2AssistMiscellaneousStatus2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TPH_REQ_NO_ST_MODE          :1;      ///<BIT [0] TPH_REQ_NO_ST_MODE
        uint32_t TPH_REQ_CAP_INT_VEC         :1;      ///<BIT [1] TPH_REQ_CAP_INT_VEC
        uint32_t TPH_REQ_DEVICE_SPEC         :1;      ///<BIT [2] TPH_REQ_DEVICE_SPEC
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVDP_3
        uint32_t TPH_REQ_EXTENDED_TPH        :1;      ///<BIT [8] TPH_REQ_EXTENDED_TPH
        uint32_t TPH_REQ_CAP_ST_TABLE_LOC_0  :1;      ///<BIT [9] TPH_REQ_CAP_ST_TABLE_LOC_0
        uint32_t TPH_REQ_CAP_ST_TABLE_LOC_1  :1;      ///<BIT [10] TPH_REQ_CAP_ST_TABLE_LOC_1
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVDP_11
        uint32_t TPH_REQ_CAP_ST_TABLE_SIZE   :11;     ///<BIT [26:16] TPH_REQ_CAP_ST_TABLE_SIZE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2TphReqCap_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ6_COUNT                 :8;      ///<BIT [7:0] EINJ6_COUNT
        uint32_t EINJ6_INVERTED_CONTROL      :1;      ///<BIT [8] EINJ6_INVERTED_CONTROL
        uint32_t EINJ6_PACKET_TYPE           :3;      ///<BIT [11:9] EINJ6_PACKET_TYPE
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVDP_12
    } b;
} PciePfX2Einj6Tlp_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUBSTATE_STATUS             :5;      ///<BIT [4:0] SUBSTATE_STATUS
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVDP_5
        uint32_t SUBSTATE_CONTROL_EN         :1;      ///<BIT [8] SUBSTATE_CONTROL_EN
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] RSVDP_9
        uint32_t SUBSTATE_CONTROL            :5;      ///<BIT [20:16] SUBSTATE_CONTROL
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RSVDP_21
    } b;
} PciePfX2DpaStatusCntrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ3_COUNT                 :8;      ///<BIT [7:0] EINJ3_COUNT
        uint32_t EINJ3_SYMBOL_TYPE           :3;      ///<BIT [10:8] EINJ3_SYMBOL_TYPE
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] RSVDP_11
    } b;
} PciePfX2Einj3Symbol_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CPL_TIMEOUT_RANGE  :4;      ///<BIT [3:0] PCIE_CAP_CPL_TIMEOUT_RANGE
        uint32_t PCIE_CAP_CPL_TIMEOUT_DISABLE_SUPPORT :1;      ///<BIT [4] PCIE_CAP_CPL_TIMEOUT_DISABLE_SUPPORT
        uint32_t PCIE_CAP_ARI_FORWARD_SUPPORT :1;      ///<BIT [5] PCIE_CAP_ARI_FORWARD_SUPPORT
        uint32_t PCIE_CAP_ATOMIC_ROUTING_SUPP :1;      ///<BIT [6] PCIE_CAP_ATOMIC_ROUTING_SUPP
        uint32_t PCIE_CAP_32_ATOMIC_CPL_SUPP :1;      ///<BIT [7] PCIE_CAP_32_ATOMIC_CPL_SUPP
        uint32_t PCIE_CAP_64_ATOMIC_CPL_SUPP :1;      ///<BIT [8] PCIE_CAP_64_ATOMIC_CPL_SUPP
        uint32_t PCIE_CAP_128_CAS_CPL_SUPP   :1;      ///<BIT [9] PCIE_CAP_128_CAS_CPL_SUPP
        uint32_t PCIE_CAP_NO_RO_EN_PR2PR_PAR :1;      ///<BIT [10] PCIE_CAP_NO_RO_EN_PR2PR_PAR
        uint32_t PCIE_CAP_LTR_SUPP           :1;      ///<BIT [11] PCIE_CAP_LTR_SUPP
        uint32_t PCIE_CAP_TPH_CMPLT_SUPPORT_0 :1;      ///<BIT [12] PCIE_CAP_TPH_CMPLT_SUPPORT_0
        uint32_t PCIE_CAP_TPH_CMPLT_SUPPORT_1 :1;      ///<BIT [13] PCIE_CAP_TPH_CMPLT_SUPPORT_1
        uint32_t PCIE_CAP2_LN_SYS_CLS        :2;      ///<BIT [15:14] PCIE_CAP2_LN_SYS_CLS
        uint32_t PCIE_CAP2_10_BIT_TAG_COMP_SUPPORT :1;      ///<BIT [16] PCIE_CAP2_10_BIT_TAG_COMP_SUPPORT
        uint32_t PCIE_CAP2_10_BIT_TAG_REQ_SUPPORT :1;      ///<BIT [17] PCIE_CAP2_10_BIT_TAG_REQ_SUPPORT
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] Reserved
        uint32_t RSVD_24_30                  :7;      ///<BIT [30:24] RSVDP_24
        uint32_t PCIE_CAP_FRS_SUPPORTED      :1;      ///<BIT [31] PCIE_CAP_FRS_SUPPORTED
    } b;
} PciePfX2DeviceCapabilities2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_RX_UNDER           :1;      ///<BIT [0] I2C0_CLR_RX_UNDER
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearRxUnderIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAM_ADDR_CORR_ERROR         :27;     ///<BIT [26:0] RAM_ADDR_CORR_ERROR
        uint32_t RSVD_27                     :1;      ///<BIT [27] RSVDP_27
        uint32_t RAM_INDEX_CORR_ERROR        :4;      ///<BIT [31:28] RAM_INDEX_CORR_ERROR
    } b;
} PciePfX2RasdpRamAddrCorrErrorOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT_COUNTER_CLEAR         :2;      ///<BIT [1:0] EVENT_COUNTER_CLEAR
        uint32_t EVENT_COUNTER_ENABLE        :3;      ///<BIT [4:2] EVENT_COUNTER_ENABLE
        uint32_t RSVD_5_6                    :2;      ///<BIT [6:5] RSVDP_5
        uint32_t EVENT_COUNTER_STATUS        :1;      ///<BIT [7] EVENT_COUNTER_STATUS
        uint32_t EVENT_COUNTER_LANE_SELECT   :4;      ///<BIT [11:8] EVENT_COUNTER_LANE_SELECT
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] RSVDP_12
        uint32_t EVENT_COUNTER_EVENT_SELECT  :12;     ///<BIT [27:16] EVENT_COUNTER_EVENT_SELECT
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_28
    } b;
} PciePfX2EventCounterControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_11                   :12;     ///<BIT [11:0] CFG_AXIMSTR_MSG_ADDR_LOW_RESERVED
        uint32_t CFG_AXIMSTR_MSG_ADDR_LOW    :20;     ///<BIT [31:12] CFG_AXIMSTR_MSG_ADDR_LOW
    } b;
} PciePfX2AxiMstrMsgAddrLowOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t T_POWER_ON_SCALE            :2;      ///<BIT [1:0] T_POWER_ON_SCALE
        uint32_t RSVD_2                      :1;      ///<BIT [2] RSVDP_2
        uint32_t T_POWER_ON_VALUE            :5;      ///<BIT [7:3] T_POWER_ON_VALUE
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2L1subControl2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SNOOP_LATENCY_VALUE         :10;     ///<BIT [9:0] SNOOP_LATENCY_VALUE
        uint32_t SNOOP_LATENCY_SCALE         :3;      ///<BIT [12:10] SNOOP_LATENCY_SCALE
        uint32_t RSVD_13_14                  :2;      ///<BIT [14:13] RSVDP_13
        uint32_t SNOOP_LATENCY_REQUIRE       :1;      ///<BIT [15] SNOOP_LATENCY_REQUIRE
        uint32_t NO_SNOOP_LATENCY_VALUE      :10;     ///<BIT [25:16] NO_SNOOP_LATENCY_VALUE
        uint32_t NO_SNOOP_LATENCY_SCALE      :3;      ///<BIT [28:26] NO_SNOOP_LATENCY_SCALE
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] RSVDP_29
        uint32_t NO_SNOOP_LATENCY_REQUIRE    :1;      ///<BIT [31] NO_SNOOP_LATENCY_REQUIRE
    } b;
} PciePfX2PlLtrLatencyOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ1_COUNT                 :8;      ///<BIT [7:0] EINJ1_COUNT
        uint32_t EINJ1_SEQNUM_TYPE           :1;      ///<BIT [8] EINJ1_SEQNUM_TYPE
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] RSVDP_9
        uint32_t EINJ1_BAD_SEQNUM            :13;     ///<BIT [28:16] EINJ1_BAD_SEQNUM
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2Einj1Seqnum_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VC0_P_DATA_CREDIT           :12;     ///<BIT [11:0] VC0_P_DATA_CREDIT
        uint32_t VC0_P_HEADER_CREDIT         :8;      ///<BIT [19:12] VC0_P_HEADER_CREDIT
        uint32_t RSVD_20                     :1;      ///<BIT [20] RESERVED4
        uint32_t VC0_P_TLP_Q_MODE            :3;      ///<BIT [23:21] VC0_P_TLP_Q_MODE
        uint32_t VC0_P_HDR_SCALE             :2;      ///<BIT [25:24] VC0_P_HDR_SCALE
        uint32_t VC0_P_DATA_SCALE            :2;      ///<BIT [27:26] VC0_P_DATA_SCALE
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] RESERVED5
        uint32_t TLP_TYPE_ORDERING_VC0       :1;      ///<BIT [30] TLP_TYPE_ORDERING_VC0
        uint32_t VC_ORDERING_RX_Q            :1;      ///<BIT [31] VC_ORDERING_RX_Q
    } b;
} PciePfX2Vc0PRxQCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TPH_REQ_NO_ST_MODE          :1;      ///<BIT [0] TPH_REQ_NO_ST_MODE
        uint32_t TPH_REQ_CAP_INT_VEC         :1;      ///<BIT [1] TPH_REQ_CAP_INT_VEC
        uint32_t TPH_REQ_DEVICE_SPEC         :1;      ///<BIT [2] TPH_REQ_DEVICE_SPEC
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVDP_3
        uint32_t TPH_REQ_EXTENDED_TPH        :1;      ///<BIT [8] TPH_REQ_EXTENDED_TPH
        uint32_t TPH_REQ_CAP_ST_TABLE_LOC_0  :1;      ///<BIT [9] TPH_REQ_CAP_ST_TABLE_LOC_0
        uint32_t TPH_REQ_CAP_ST_TABLE_LOC_1  :1;      ///<BIT [10] TPH_REQ_CAP_ST_TABLE_LOC_1
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVDP_11
        uint32_t TPH_REQ_CAP_ST_TABLE_SIZE   :11;     ///<BIT [26:16] TPH_REQ_CAP_ST_TABLE_SIZE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfMaskX2ShadowTphReqCap_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RCVD_WREQ_POISONED_CNT      :8;      ///<BIT [7:0] RCVD_WREQ_POISONED_CNT
        uint32_t RCVD_CPL_POISONED_CNT       :8;      ///<BIT [15:8] RCVD_CPL_POISONED_CNT
        uint32_t MLF_TLP_ERR_CNT             :8;      ///<BIT [23:16] MLF_TLP_ERR_CNT
        uint32_t ECRC_ERR_CNT                :8;      ///<BIT [31:24] ECRC_ERR_CNT
    } b;
} PcieX2AssistPcieCoreErrorCount0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVDP_0
        uint32_t PCIE_CAP_SUPPORT_LINK_SPEED_VECTOR :7;      ///<BIT [7:1] PCIE_CAP_SUPPORT_LINK_SPEED_VECTOR
        uint32_t PCIE_CAP_CROSS_LINK_SUPPORT :1;      ///<BIT [8] PCIE_CAP_CROSS_LINK_SUPPORT
        uint32_t RSVD_9_22                   :14;     ///<BIT [22:9] RSVDP_9
        uint32_t PCIE_CAP_RETIMER_PRE_DET_SUPPORT :1;      ///<BIT [23] PCIE_CAP_RETIMER_PRE_DET_SUPPORT
        uint32_t PCIE_CAP_TWO_RETIMERS_PRE_DET_SUPPORT :1;      ///<BIT [24] PCIE_CAP_TWO_RETIMERS_PRE_DET_SUPPORT
        uint32_t RSVD_25_30                  :6;      ///<BIT [30:25] RSVDP_25
        uint32_t DRS_SUPPORTED               :1;      ///<BIT [31] DRS_SUPPORTED
    } b;
} PciePfX2LinkCapabilities2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWER_STATE                 :2;      ///<BIT [1:0] POWER_STATE
        uint32_t RSVD_2                      :1;      ///<BIT [2] RSVDP_2
        uint32_t NO_SOFT_RST                 :1;      ///<BIT [3] NO_SOFT_RST
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVDP_4
        uint32_t PME_ENABLE                  :1;      ///<BIT [8] PME_ENABLE
        uint32_t DATA_SELECT                 :4;      ///<BIT [12:9] DATA_SELECT
        uint32_t DATA_SCALE                  :2;      ///<BIT [14:13] DATA_SCALE
        uint32_t PME_STATUS                  :1;      ///<BIT [15] PME_STATUS
        uint32_t RSVD_16_21                  :6;      ///<BIT [21:16] RSVDP_16
        uint32_t B2_B3_SUPPORT               :1;      ///<BIT [22] B2_B3_SUPPORT
        uint32_t BUS_PWR_CLK_CON_EN          :1;      ///<BIT [23] BUS_PWR_CLK_CON_EN
        uint32_t DATA_REG_ADD_INFO           :8;      ///<BIT [31:24] DATA_REG_ADD_INFO
    } b;
} PciePfX2ConStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L1_2_PCIPM_EN               :1;      ///<BIT [0] L1_2_PCIPM_EN
        uint32_t L1_1_PCIPM_EN               :1;      ///<BIT [1] L1_1_PCIPM_EN
        uint32_t L1_2_ASPM_EN                :1;      ///<BIT [2] L1_2_ASPM_EN
        uint32_t L1_1_ASPM_EN                :1;      ///<BIT [3] L1_1_ASPM_EN
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVDP_4
        uint32_t T_COMMON_MODE               :8;      ///<BIT [15:8] T_COMMON_MODE
        uint32_t L1_2_TH_VAL                 :10;     ///<BIT [25:16] L1_2_TH_VAL
        uint32_t RSVD_26_28                  :3;      ///<BIT [28:26] RSVDP_26
        uint32_t L1_2_TH_SCA                 :3;      ///<BIT [31:29] L1_2_TH_SCA
    } b;
} PciePfX2L1subControl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] Reserved
        uint32_t CFG_MSTR_ARCACHE_MODE       :4;      ///<BIT [6:3] CFG_MSTR_ARCACHE_MODE
        uint32_t RSVD_7_10                   :4;      ///<BIT [10:7] Reserved
        uint32_t CFG_MSTR_AWCACHE_MODE       :4;      ///<BIT [14:11] CFG_MSTR_AWCACHE_MODE
        uint32_t RSVD_15_18                  :4;      ///<BIT [18:15] Reserved
        uint32_t CFG_MSTR_ARCACHE_VALUE      :4;      ///<BIT [22:19] CFG_MSTR_ARCACHE_VALUE
        uint32_t RSVD_23_26                  :4;      ///<BIT [26:23] Reserved
        uint32_t CFG_MSTR_AWCACHE_VALUE      :4;      ///<BIT [30:27] CFG_MSTR_AWCACHE_VALUE
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} PciePfX2CoherencyControl3Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_MEMTYPE_VALUE           :1;      ///<BIT [0] CFG_MEMTYPE_VALUE
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVDP_1
        uint32_t CFG_MEMTYPE_BOUNDARY_LOW_ADDR :30;     ///<BIT [31:2] CFG_MEMTYPE_BOUNDARY_LOW_ADDR
    } b;
} PciePfX2CoherencyControl1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UPPR_LIMIT_ADDR_RW          :5;      ///<BIT [4:0] UPPR_LIMIT_ADDR_RW
        uint32_t UPPR_LIMIT_ADDR_HW          :27;     ///<BIT [31:5] UPPR_LIMIT_ADDR_HW
    } b;
} PcieIatuX2IatuUpprLimitAddrOffInbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_MODE_EN               :1;      ///<BIT [0] ERROR_MODE_EN
        uint32_t AUTO_LINK_DOWN_EN           :1;      ///<BIT [1] AUTO_LINK_DOWN_EN
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_2
    } b;
} PciePfX2RasdpErrorModeEnOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCE_LOCAL_TX_PRE_CURSOR   :6;      ///<BIT [5:0] FORCE_LOCAL_TX_PRE_CURSOR
        uint32_t FORCE_LOCAL_TX_CURSOR       :6;      ///<BIT [11:6] FORCE_LOCAL_TX_CURSOR
        uint32_t FORCE_LOCAL_TX_POST_CURSOR  :6;      ///<BIT [17:12] FORCE_LOCAL_TX_POST_CURSOR
        uint32_t FORCE_LOCAL_RX_HINT         :3;      ///<BIT [20:18] FORCE_LOCAL_RX_HINT
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] RSVDP_21
        uint32_t FORCE_LOCAL_TX_PRESET       :4;      ///<BIT [27:24] FORCE_LOCAL_TX_PRESET
        uint32_t FORCE_LOCAL_TX_COEF_ENABLE  :1;      ///<BIT [28] FORCE_LOCAL_TX_COEF_ENABLE
        uint32_t FORCE_LOCAL_RX_HINT_ENABLE  :1;      ///<BIT [29] FORCE_LOCAL_RX_HINT_ENABLE
        uint32_t FORCE_LOCAL_TX_PRESET_ENABLE :1;      ///<BIT [30] FORCE_LOCAL_TX_PRESET_ENABLE
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2SdEqControl2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTENDED_CAP_ID             :16;     ///<BIT [15:0] EXTENDED_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2L1subCapHeader_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_MAX_LINK_SPEED     :4;      ///<BIT [3:0] PCIE_CAP_MAX_LINK_SPEED
        uint32_t PCIE_CAP_MAX_LINK_WIDTH     :6;      ///<BIT [9:4] PCIE_CAP_MAX_LINK_WIDTH
        uint32_t PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT :2;      ///<BIT [11:10] PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT
        uint32_t PCIE_CAP_L0S_EXIT_LATENCY   :3;      ///<BIT [14:12] PCIE_CAP_L0S_EXIT_LATENCY
        uint32_t PCIE_CAP_L1_EXIT_LATENCY    :3;      ///<BIT [17:15] PCIE_CAP_L1_EXIT_LATENCY
        uint32_t PCIE_CAP_CLOCK_POWER_MAN    :1;      ///<BIT [18] PCIE_CAP_CLOCK_POWER_MAN
        uint32_t PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP :1;      ///<BIT [19] PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP
        uint32_t PCIE_CAP_DLL_ACTIVE_REP_CAP :1;      ///<BIT [20] PCIE_CAP_DLL_ACTIVE_REP_CAP
        uint32_t PCIE_CAP_LINK_BW_NOT_CAP    :1;      ///<BIT [21] PCIE_CAP_LINK_BW_NOT_CAP
        uint32_t PCIE_CAP_ASPM_OPT_COMPLIANCE :1;      ///<BIT [22] PCIE_CAP_ASPM_OPT_COMPLIANCE
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t PCIE_CAP_PORT_NUM           :8;      ///<BIT [31:24] PCIE_CAP_PORT_NUM
    } b;
} PciePfX2LinkCapabilities_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TPH_REQ_ST_MODE_SELECT      :3;      ///<BIT [2:0] TPH_REQ_ST_MODE_SELECT
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVDP_3
        uint32_t TPH_REQ_CTRL_REQ_EN         :2;      ///<BIT [9:8] TPH_REQ_CTRL_REQ_EN
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVDP_10
    } b;
} PciePfX2TphReqControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POWERDOWN_FORCE             :1;      ///<BIT [0] POWERDOWN_FORCE
        uint32_t POWERDOWN_VMAIN_ACK         :1;      ///<BIT [1] POWERDOWN_VMAIN_ACK
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVDP_2
        uint32_t POWERDOWN_MAC_POWERDOWN     :4;      ///<BIT [7:4] POWERDOWN_MAC_POWERDOWN
        uint32_t POWERDOWN_PHY_POWERDOWN     :4;      ///<BIT [11:8] POWERDOWN_PHY_POWERDOWN
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVDP_12
    } b;
} PciePfX2PowerdownCtrlStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXT_CAP_ID                  :16;     ///<BIT [15:0] EXT_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2DpaExtCapHdr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REMOTE_DATA_LINK_FEATURE_SUPPORTED :23;     ///<BIT [22:0] REMOTE_DATA_LINK_FEATURE_SUPPORTED
        uint32_t RSVD_23_30                  :8;      ///<BIT [30:23] RSVDP_23
        uint32_t DATA_LINK_FEATURE_STATUS_VALID :1;      ///<BIT [31] DATA_LINK_FEATURE_STATUS_VALID
    } b;
} PciePfX2DataLinkFeatureStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GEN3_EQ_FB_MODE             :4;      ///<BIT [3:0] GEN3_EQ_FB_MODE
        uint32_t GEN3_EQ_PHASE23_EXIT_MODE   :1;      ///<BIT [4] GEN3_EQ_PHASE23_EXIT_MODE
        uint32_t GEN3_EQ_EVAL_2MS_DISABLE    :1;      ///<BIT [5] GEN3_EQ_EVAL_2MS_DISABLE
        uint32_t GEN3_LOWER_RATE_EQ_REDO_ENABLE :1;      ///<BIT [6] GEN3_LOWER_RATE_EQ_REDO_ENABLE
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t GEN3_EQ_PSET_REQ_VEC        :16;     ///<BIT [23:8] GEN3_EQ_PSET_REQ_VEC
        uint32_t GEN3_EQ_FOM_INC_INITIAL_EVAL :1;      ///<BIT [24] GEN3_EQ_FOM_INC_INITIAL_EVAL
        uint32_t GEN3_EQ_PSET_REQ_AS_COEF    :1;      ///<BIT [25] GEN3_EQ_PSET_REQ_AS_COEF
        uint32_t GEN3_REQ_SEND_CONSEC_EIEOS_FOR_PSET_MAP :1;      ///<BIT [26] GEN3_REQ_SEND_CONSEC_EIEOS_FOR_PSET_MAP
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2Gen3EqControlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTENDED_CAP_ID             :16;     ///<BIT [15:0] EXTENDED_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2Pl16gExtCapHdr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_NP_DATA_FC_CREDIT        :16;     ///<BIT [15:0] TX_NP_DATA_FC_CREDIT
        uint32_t TX_NP_HEADER_FC_CREDIT      :12;     ///<BIT [27:16] TX_NP_HEADER_FC_CREDIT
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_TX_NP_FC_CREDIT_STATUS
    } b;
} PciePfX2TxNpFcCreditStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_SNOOP_LAT               :10;     ///<BIT [9:0] MAX_SNOOP_LAT
        uint32_t MAX_SNOOP_LAT_SCALE         :3;      ///<BIT [12:10] MAX_SNOOP_LAT_SCALE
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] RSVDP_13
        uint32_t MAX_NO_SNOOP_LAT            :10;     ///<BIT [25:16] MAX_NO_SNOOP_LAT
        uint32_t MAX_NO_SNOOP_LAT_SCALE      :3;      ///<BIT [28:26] MAX_NO_SNOOP_LAT_SCALE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2LtrLatency_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VSEC_ID                     :16;     ///<BIT [15:0] VSEC_ID
        uint32_t VSEC_REV                    :4;      ///<BIT [19:16] VSEC_REV
        uint32_t VSEC_LENGTH                 :12;     ///<BIT [31:20] VSEC_LENGTH
    } b;
} PciePfX2RasdpVendorSpecificHdrOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] PCI_MSIX_RESERVED0
        uint32_t PCI_MSIX_TABLE_SIZE         :11;     ///<BIT [26:16] PCI_MSIX_TABLE_SIZE
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] PCI_MSIX_RESERVED1
    } b;
} PciePfMaskX2ShadowPciMsixCapIdNextCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_TARGET_LINK_SPEED  :4;      ///<BIT [3:0] PCIE_CAP_TARGET_LINK_SPEED
        uint32_t PCIE_CAP_ENTER_COMPLIANCE   :1;      ///<BIT [4] PCIE_CAP_ENTER_COMPLIANCE
        uint32_t PCIE_CAP_HW_AUTO_SPEED_DISABLE :1;      ///<BIT [5] PCIE_CAP_HW_AUTO_SPEED_DISABLE
        uint32_t PCIE_CAP_SEL_DEEMPHASIS     :1;      ///<BIT [6] PCIE_CAP_SEL_DEEMPHASIS
        uint32_t PCIE_CAP_TX_MARGIN          :3;      ///<BIT [9:7] PCIE_CAP_TX_MARGIN
        uint32_t PCIE_CAP_ENTER_MODIFIED_COMPLIANCE :1;      ///<BIT [10] PCIE_CAP_ENTER_MODIFIED_COMPLIANCE
        uint32_t PCIE_CAP_COMPLIANCE_SOS     :1;      ///<BIT [11] PCIE_CAP_COMPLIANCE_SOS
        uint32_t PCIE_CAP_COMPLIANCE_PRESET  :4;      ///<BIT [15:12] PCIE_CAP_COMPLIANCE_PRESET
        uint32_t PCIE_CAP_CURR_DEEMPHASIS    :1;      ///<BIT [16] PCIE_CAP_CURR_DEEMPHASIS
        uint32_t PCIE_CAP_EQ_CPL             :1;      ///<BIT [17] PCIE_CAP_EQ_CPL
        uint32_t PCIE_CAP_EQ_CPL_P1          :1;      ///<BIT [18] PCIE_CAP_EQ_CPL_P1
        uint32_t PCIE_CAP_EQ_CPL_P2          :1;      ///<BIT [19] PCIE_CAP_EQ_CPL_P2
        uint32_t PCIE_CAP_EQ_CPL_P3          :1;      ///<BIT [20] PCIE_CAP_EQ_CPL_P3
        uint32_t PCIE_CAP_LINK_EQ_REQ        :1;      ///<BIT [21] PCIE_CAP_LINK_EQ_REQ
        uint32_t PCIE_CAP_RETIMER_PRE_DET    :1;      ///<BIT [22] PCIE_CAP_RETIMER_PRE_DET
        uint32_t PCIE_CAP_TWO_RETIMERS_PRE_DET :1;      ///<BIT [23] PCIE_CAP_TWO_RETIMERS_PRE_DET
        uint32_t PCIE_CAP_CROSSLINK_RESOLUTION :2;      ///<BIT [25:24] PCIE_CAP_CROSSLINK_RESOLUTION
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVDP_26
        uint32_t DOWNSTREAM_COMPO_PRESENCE   :3;      ///<BIT [30:28] DOWNSTREAM_COMPO_PRESENCE
        uint32_t DRS_MESSAGE_RECEIVED        :1;      ///<BIT [31] DRS_MESSAGE_RECEIVED
    } b;
} PciePfX2LinkControl2LinkStatus2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_SAR                    :10;     ///<BIT [9:0] I2C0_SAR
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] reserved
    } b;
} I2cSlaveAddressPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_SDA_TX_HOLD            :16;     ///<BIT [15:0] I2C0_SDA_TX_HOLD
        uint32_t I2C0_SDA_RX_HOLD            :8;      ///<BIT [23:16] I2C0_SDA_RX_HOLD
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] reserved
    } b;
} I2cSdaHoldTimeLengthPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LWR_TARGET_HW               :14;     ///<BIT [13:0] LWR_TARGET_HW
        uint32_t LWR_TARGET_RW               :18;     ///<BIT [31:14] LWR_TARGET_RW
    } b;
} PcieIatuX2IatuLwrTargetAddrOffInbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_SS_SCL_HCNT            :16;     ///<BIT [15:0] I2C0_SS_SCL_HCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cStandardSpeedClockSclHighCountPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VSEC_ID                     :16;     ///<BIT [15:0] VSEC_ID
        uint32_t VSEC_REV                    :4;      ///<BIT [19:16] VSEC_REV
        uint32_t VSEC_LENGTH                 :12;     ///<BIT [31:20] VSEC_LENGTH
    } b;
} PciePfX2VendorSpecificHeader_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_SEVERITY    :1;      ///<BIT [4] DL_PROTOCOL_ERR_SEVERITY
        uint32_t SURPRISE_DOWN_ERR_SVRITY    :1;      ///<BIT [5] SURPRISE_DOWN_ERR_SVRITY
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_SEVERITY       :1;      ///<BIT [12] POIS_TLP_ERR_SEVERITY
        uint32_t FC_PROTOCOL_ERR_SEVERITY    :1;      ///<BIT [13] FC_PROTOCOL_ERR_SEVERITY
        uint32_t CMPLT_TIMEOUT_ERR_SEVERITY  :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_SEVERITY
        uint32_t CMPLT_ABORT_ERR_SEVERITY    :1;      ///<BIT [15] CMPLT_ABORT_ERR_SEVERITY
        uint32_t UNEXP_CMPLT_ERR_SEVERITY    :1;      ///<BIT [16] UNEXP_CMPLT_ERR_SEVERITY
        uint32_t REC_OVERFLOW_ERR_SEVERITY   :1;      ///<BIT [17] REC_OVERFLOW_ERR_SEVERITY
        uint32_t MALF_TLP_ERR_SEVERITY       :1;      ///<BIT [18] MALF_TLP_ERR_SEVERITY
        uint32_t ECRC_ERR_SEVERITY           :1;      ///<BIT [19] ECRC_ERR_SEVERITY
        uint32_t UNSUPPORTED_REQ_ERR_SEVERITY :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_SEVERITY
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_SEVERITY       :1;      ///<BIT [22] INTERNAL_ERR_SEVERITY
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t ATOMIC_EGRESS_BLOCKED_ERR_SEVERITY :1;      ///<BIT [24] ATOMIC_EGRESS_BLOCKED_ERR_SEVERITY
        uint32_t TLP_PRFX_BLOCKED_ERR_SEVERITY :1;      ///<BIT [25] TLP_PRFX_BLOCKED_ERR_SEVERITY
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2UncorrErrSevOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_ID                 :8;      ///<BIT [7:0] PCIE_CAP_ID
        uint32_t PCIE_CAP_NEXT_PTR           :8;      ///<BIT [15:8] PCIE_CAP_NEXT_PTR
        uint32_t PCIE_CAP_REG                :4;      ///<BIT [19:16] PCIE_CAP_REG
        uint32_t PCIE_DEV_PORT_TYPE          :4;      ///<BIT [23:20] PCIE_DEV_PORT_TYPE
        uint32_t PCIE_SLOT_IMP               :1;      ///<BIT [24] PCIE_SLOT_IMP
        uint32_t PCIE_INT_MSG_NUM            :5;      ///<BIT [29:25] PCIE_INT_MSG_NUM
        uint32_t RSVD_30                     :1;      ///<BIT [30] RSVD
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2PcieCapIdPcieNextCapPtrPcieCap_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RECEIVER_NUMBER             :3;      ///<BIT [2:0] RECEIVER_NUMBER
        uint32_t MARGIN_TYPE                 :3;      ///<BIT [5:3] MARGIN_TYPE
        uint32_t USAGE_MODEL                 :1;      ///<BIT [6] USAGE_MODEL
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t MARGIN_PAYLOAD              :8;      ///<BIT [15:8] MARGIN_PAYLOAD
        uint32_t RECEIVER_NUMBER_STATUS      :3;      ///<BIT [18:16] RECEIVER_NUMBER_STATUS
        uint32_t MARGIN_TYPE_STATUS          :3;      ///<BIT [21:19] MARGIN_TYPE_STATUS
        uint32_t USAGE_MODEL_STATUS          :1;      ///<BIT [22] USAGE_MODEL_STATUS
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t MARGIN_PAYLOAD_STATUS       :8;      ///<BIT [31:24] MARGIN_PAYLOAD_STATUS
    } b;
} PciePfX2MarginLaneCntrlStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LPBK_RXVALID                :16;     ///<BIT [15:0] LPBK_RXVALID
        uint32_t RXSTATUS_LANE               :6;      ///<BIT [21:16] RXSTATUS_LANE
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVDP_22
        uint32_t RXSTATUS_VALUE              :3;      ///<BIT [26:24] RXSTATUS_VALUE
        uint32_t RSVD_27_30                  :4;      ///<BIT [30:27] RSVDP_27
        uint32_t PIPE_LOOPBACK               :1;      ///<BIT [31] PIPE_LOOPBACK
    } b;
} PciePfX2PipeLoopbackControlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t REG_FIRST_UNCORR_ERROR      :4;      ///<BIT [7:4] REG_FIRST_UNCORR_ERROR
        uint32_t LOC_FIRST_UNCORR_ERROR      :8;      ///<BIT [15:8] LOC_FIRST_UNCORR_ERROR
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] RSVDP_16
        uint32_t REG_LAST_UNCORR_ERROR       :4;      ///<BIT [23:20] REG_LAST_UNCORR_ERROR
        uint32_t LOC_LAST_UNCORR_ERROR       :8;      ///<BIT [31:24] LOC_LAST_UNCORR_ERROR
    } b;
} PciePfX2RasdpUncorrErrorLocationOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_LANE_SEL                 :4;      ///<BIT [3:0] EQ_LANE_SEL
        uint32_t EQ_RATE_SEL                 :2;      ///<BIT [5:4] EQ_RATE_SEL
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVDP_6
        uint32_t EXT_EQ_TIMEOUT              :2;      ///<BIT [9:8] EXT_EQ_TIMEOUT
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVDP_10
        uint32_t EVAL_INTERVAL_TIME          :2;      ///<BIT [17:16] EVAL_INTERVAL_TIME
        uint32_t RSVD_18_22                  :5;      ///<BIT [22:18] RSVDP_18
        uint32_t FOM_TARGET_ENABLE           :1;      ///<BIT [23] FOM_TARGET_ENABLE
        uint32_t FOM_TARGET                  :8;      ///<BIT [31:24] FOM_TARGET
    } b;
} PciePfX2SdEqControl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FAST_TRAINING_SEQ           :8;      ///<BIT [7:0] FAST_TRAINING_SEQ
        uint32_t NUM_OF_LANES                :5;      ///<BIT [12:8] NUM_OF_LANES
        uint32_t PRE_DET_LANE                :3;      ///<BIT [15:13] PRE_DET_LANE
        uint32_t AUTO_LANE_FLIP_CTRL_EN      :1;      ///<BIT [16] AUTO_LANE_FLIP_CTRL_EN
        uint32_t DIRECT_SPEED_CHANGE         :1;      ///<BIT [17] DIRECT_SPEED_CHANGE
        uint32_t CONFIG_PHY_TX_CHANGE        :1;      ///<BIT [18] CONFIG_PHY_TX_CHANGE
        uint32_t CONFIG_TX_COMP_RX           :1;      ///<BIT [19] CONFIG_TX_COMP_RX
        uint32_t SEL_DEEMPHASIS              :1;      ///<BIT [20] SEL_DEEMPHASIS
        uint32_t GEN1_EI_INFERENCE           :1;      ///<BIT [21] GEN1_EI_INFERENCE
        uint32_t SELECT_DEEMPH_VAR_MUX       :1;      ///<BIT [22] SELECT_DEEMPH_VAR_MUX
        uint32_t SELECTABLE_DEEMPH_BIT_MUX   :1;      ///<BIT [23] SELECTABLE_DEEMPH_BIT_MUX
        uint32_t LANE_UNDER_TEST             :4;      ///<BIT [27:24] LANE_UNDER_TEST
        uint32_t EQ_FOR_LOOPBACK             :1;      ///<BIT [28] EQ_FOR_LOOPBACK
        uint32_t TX_MOD_CMPL_PATTERN_FOR_LOOPBACK :1;      ///<BIT [29] TX_MOD_CMPL_PATTERN_FOR_LOOPBACK
        uint32_t FORCE_LANE_FLIP             :1;      ///<BIT [30] FORCE_LANE_FLIP
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2Gen2CtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREDIT_SEL_VC               :3;      ///<BIT [2:0] CREDIT_SEL_VC
        uint32_t CREDIT_SEL_CREDIT_TYPE      :1;      ///<BIT [3] CREDIT_SEL_CREDIT_TYPE
        uint32_t CREDIT_SEL_TLP_TYPE         :2;      ///<BIT [5:4] CREDIT_SEL_TLP_TYPE
        uint32_t CREDIT_SEL_HD               :1;      ///<BIT [6] CREDIT_SEL_HD
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t CREDIT_DATA0                :12;     ///<BIT [19:8] CREDIT_DATA0
        uint32_t CREDIT_DATA1                :12;     ///<BIT [31:20] CREDIT_DATA1
    } b;
} PciePfX2SdStatusL3fc_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_RX_TL                  :8;      ///<BIT [7:0] I2C0_RX_TL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} I2cReceiveFifoThrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_TX_ABRT            :1;      ///<BIT [0] I2C0_CLR_TX_ABRT
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearTxAbrtIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RADM_TIMEOUT_CPL_LEN        :12;     ///<BIT [11:0] RADM_TIMEOUT_CPL_LEN
        uint32_t RADM_TIMEOUT_CPL_ATTR       :2;      ///<BIT [13:12] RADM_TIMEOUT_CPL_ATTR
        uint32_t RADM_QOVERFLOW              :1;      ///<BIT [14] RADM_QOVERFLOW
        uint32_t RADM_Q_NOT_EMPTY            :1;      ///<BIT [15] RADM_Q_NOT_EMPTY
        uint32_t RADM_MSG_REQ_ID             :16;     ///<BIT [31:16] RADM_MSG_REQ_ID
    } b;
} PcieX2AssistPcieCoreRadmGeneral0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IB_WREQ_PTRK_DATA_WTC       :2;      ///<BIT [1:0] IB_WREQ_PTRK_DATA_WTC
        uint32_t IB_WREQ_PTRK_DATA_RTC       :2;      ///<BIT [3:2] IB_WREQ_PTRK_DATA_RTC
        uint32_t IB_WREQ_PTRK_DATA_KP        :3;      ///<BIT [6:4] IB_WREQ_PTRK_DATA_KP
        uint32_t IB_WREQ_PTRK_HDR_WTC        :2;      ///<BIT [8:7] IB_WREQ_PTRK_HDR_WTC
        uint32_t IB_WREQ_PTRK_HDR_RTC        :2;      ///<BIT [10:9] IB_WREQ_PTRK_HDR_RTC
        uint32_t IB_WREQ_PTRK_HDR_KP         :3;      ///<BIT [13:11] IB_WREQ_PTRK_HDR_KP
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] Reserved
    } b;
} PcieX2AssistSramCtrl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CACHE_LINE_SIZE             :8;      ///<BIT [7:0] CACHE_LINE_SIZE
        uint32_t LATENCY_MASTER_TIMER        :8;      ///<BIT [15:8] LATENCY_MASTER_TIMER
        uint32_t HEADER_TYPE                 :7;      ///<BIT [22:16] HEADER_TYPE
        uint32_t MULTI_FUNC                  :1;      ///<BIT [23] MULTI_FUNC
        uint32_t BIST                        :8;      ///<BIT [31:24] BIST
    } b;
} PciePfX2BistHeaderTypeLatencyCacheLineSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PB_DATA_SEL                 :8;      ///<BIT [7:0] PB_DATA_SEL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2PbDataSelect_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_CPL_DATA_FC_CREDIT       :16;     ///<BIT [15:0] TX_CPL_DATA_FC_CREDIT
        uint32_t TX_CPL_HEADER_FC_CREDIT     :12;     ///<BIT [27:16] TX_CPL_HEADER_FC_CREDIT
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_TX_CPL_FC_CREDIT_STATUS
    } b;
} PciePfX2TxCplFcCreditStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_SDA_SETUP              :8;      ///<BIT [7:0] I2C0_SDA_SETUP
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} I2cSdaSetupPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CORR_ERR_REPORT_EN :1;      ///<BIT [0] PCIE_CAP_CORR_ERR_REPORT_EN
        uint32_t PCIE_CAP_NON_FATAL_ERR_REPORT_EN :1;      ///<BIT [1] PCIE_CAP_NON_FATAL_ERR_REPORT_EN
        uint32_t PCIE_CAP_FATAL_ERR_REPORT_EN :1;      ///<BIT [2] PCIE_CAP_FATAL_ERR_REPORT_EN
        uint32_t PCIE_CAP_UNSUPPORT_REQ_REP_EN :1;      ///<BIT [3] PCIE_CAP_UNSUPPORT_REQ_REP_EN
        uint32_t PCIE_CAP_EN_REL_ORDER       :1;      ///<BIT [4] PCIE_CAP_EN_REL_ORDER
        uint32_t PCIE_CAP_MAX_PAYLOAD_SIZE_CS :3;      ///<BIT [7:5] PCIE_CAP_MAX_PAYLOAD_SIZE_CS
        uint32_t PCIE_CAP_EXT_TAG_EN         :1;      ///<BIT [8] PCIE_CAP_EXT_TAG_EN
        uint32_t PCIE_CAP_PHANTOM_FUNC_EN    :1;      ///<BIT [9] PCIE_CAP_PHANTOM_FUNC_EN
        uint32_t PCIE_CAP_AUX_POWER_PM_EN    :1;      ///<BIT [10] PCIE_CAP_AUX_POWER_PM_EN
        uint32_t PCIE_CAP_EN_NO_SNOOP        :1;      ///<BIT [11] PCIE_CAP_EN_NO_SNOOP
        uint32_t PCIE_CAP_MAX_READ_REQ_SIZE  :3;      ///<BIT [14:12] PCIE_CAP_MAX_READ_REQ_SIZE
        uint32_t PCIE_CAP_INITIATE_FLR       :1;      ///<BIT [15] PCIE_CAP_INITIATE_FLR
        uint32_t PCIE_CAP_CORR_ERR_DETECTED  :1;      ///<BIT [16] PCIE_CAP_CORR_ERR_DETECTED
        uint32_t PCIE_CAP_NON_FATAL_ERR_DETECTED :1;      ///<BIT [17] PCIE_CAP_NON_FATAL_ERR_DETECTED
        uint32_t PCIE_CAP_FATAL_ERR_DETECTED :1;      ///<BIT [18] PCIE_CAP_FATAL_ERR_DETECTED
        uint32_t PCIE_CAP_UNSUPPORTED_REQ_DETECTED :1;      ///<BIT [19] PCIE_CAP_UNSUPPORTED_REQ_DETECTED
        uint32_t PCIE_CAP_AUX_POWER_DETECTED :1;      ///<BIT [20] PCIE_CAP_AUX_POWER_DETECTED
        uint32_t PCIE_CAP_TRANS_PENDING      :1;      ///<BIT [21] PCIE_CAP_TRANS_PENDING
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RSVDP_22
    } b;
} PciePfX2DeviceControlDeviceStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] reserved
        uint32_t REFCLK_RX_EN                :1;      ///<BIT [2] REFCLK_RX_EN
        uint32_t REFCLK_RX_EN_FWCTRL         :1;      ///<BIT [3] REFCLK_RX_EN_FWCTRL
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] reserved
        uint32_t REFCLK_RX_LOWOFFSET_MODE    :1;      ///<BIT [8] REFCLK_RX_LOWOFFSET_MODE
        uint32_t REFCLK_RX_OFFSET_POLARITY   :1;      ///<BIT [9] REFCLK_RX_OFFSET_POLARITY
        uint32_t REFCLK_RX_OFFSET_EN         :1;      ///<BIT [10] REFCLK_RX_OFFSET_EN
        uint32_t REFCLK_RX_SEL_EXT           :1;      ///<BIT [11] REFCLK_RX_SEL_EXT
        uint32_t REFCLK_RX_PU                :1;      ///<BIT [12] REFCLK_RX_PU
        uint32_t REFCLK_RX_TEST_ANA          :3;      ///<BIT [15:13] REFCLK_RX_TEST_ANA
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} PcieX2AssistPcieCoreReferenceClockRx_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTENDED_CAP_ID             :16;     ///<BIT [15:0] EXTENDED_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2RasDesCapHeader_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_START_DET          :1;      ///<BIT [0] I2C0_CLR_START_DET
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearStartDetIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APP_CLK_REQ_N               :1;      ///<BIT [0] APP_CLK_REQ_N
        uint32_t RSVD_1                      :1;      ///<BIT [1] reserved
        uint32_t SMLH_IN_RL0S                :1;      ///<BIT [2] SMLH_IN_RL0S
        uint32_t WAKE                        :1;      ///<BIT [3] WAKE
        uint32_t SYS_AUX_PWR_DET             :1;      ///<BIT [4] SYS_AUX_PWR_DET
        uint32_t PCIE_LTSSM_IN_L0            :1;      ///<BIT [5] PCIE_LTSSM_IN_L0
        uint32_t PCIE_LTSSM_IN_I0S           :1;      ///<BIT [6] PCIE_LTSSM_IN_I0S
        uint32_t PCIE_LTSSM_IN_L1            :1;      ///<BIT [7] PCIE_LTSSM_IN_L1
        uint32_t PCIE_LTSSM_IN_L2            :1;      ///<BIT [8] PCIE_LTSSM_IN_L2
        uint32_t PCIE_LTSSM_IN_L1_1          :1;      ///<BIT [9] PCIE_LTSSM_IN_L1_1
        uint32_t PCIE_LTSSM_IN_L1_2          :1;      ///<BIT [10] PCIE_LTSSM_IN_L1_2
        uint32_t APP_XFER_PENDING_FW         :1;      ///<BIT [11] APP_XFER_PENDING_FW
        uint32_t APP_XFER_PENDING_EN         :1;      ///<BIT [12] APP_XFER_PENDING_EN
        uint32_t RX_LANE_FLIP_EN             :1;      ///<BIT [13] RX_LANE_FLIP_EN
        uint32_t TX_LANE_FLIP_EN             :1;      ///<BIT [14] TX_LANE_FLIP_EN
        uint32_t APP_XFER_PENDING_OVERRIDE_L12 :1;      ///<BIT [15] APP_XFER_PENDING_OVERRIDE_L12
        uint32_t RSVD_16_29                  :14;     ///<BIT [29:16] reserved
        uint32_t AUTO_L1_EXIT_MSI_EN         :1;      ///<BIT [30] AUTO_L1_EXIT_MSI_EN
        uint32_t AUTO_L1_EXIT_EN             :1;      ///<BIT [31] AUTO_L1_EXIT_EN
    } b;
} PcieX2AssistPcieCoreGlobal1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFG_TLP_PFX_LOG_1_FIRST_BYTE :8;      ///<BIT [7:0] CFG_TLP_PFX_LOG_1_FIRST_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_SECOND_BYTE :8;      ///<BIT [15:8] CFG_TLP_PFX_LOG_1_SECOND_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_THIRD_BYTE :8;      ///<BIT [23:16] CFG_TLP_PFX_LOG_1_THIRD_BYTE
        uint32_t CFG_TLP_PFX_LOG_1_FOURTH_BYTE :8;      ///<BIT [31:24] CFG_TLP_PFX_LOG_1_FOURTH_BYTE
    } b;
} PciePfX2TlpPrefixLog1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_TYPE0_IO_EN             :1;      ///<BIT [0] PCI_TYPE0_IO_EN
        uint32_t PCI_TYPE0_MEM_SPACE_EN      :1;      ///<BIT [1] PCI_TYPE0_MEM_SPACE_EN
        uint32_t PCI_TYPE0_BUS_MASTER_EN     :1;      ///<BIT [2] PCI_TYPE0_BUS_MASTER_EN
        uint32_t PCI_TYPE0_SPECIAL_CYCLE_OPERATION :1;      ///<BIT [3] PCI_TYPE0_SPECIAL_CYCLE_OPERATION
        uint32_t PCI_TYPE_MWI_ENABLE         :1;      ///<BIT [4] PCI_TYPE_MWI_ENABLE
        uint32_t PCI_TYPE_VGA_PALETTE_SNOOP  :1;      ///<BIT [5] PCI_TYPE_VGA_PALETTE_SNOOP
        uint32_t PCI_TYPE0_PARITY_ERR_EN     :1;      ///<BIT [6] PCI_TYPE0_PARITY_ERR_EN
        uint32_t PCI_TYPE_IDSEL_STEPPING     :1;      ///<BIT [7] PCI_TYPE_IDSEL_STEPPING
        uint32_t PCI_TYPE0_SERREN            :1;      ///<BIT [8] PCI_TYPE0_SERREN
        uint32_t RSVD_9                      :1;      ///<BIT [9] RSVDP_9
        uint32_t PCI_TYPE0_INT_EN            :1;      ///<BIT [10] PCI_TYPE0_INT_EN
        uint32_t PCI_TYPE_RESERV             :5;      ///<BIT [15:11] PCI_TYPE_RESERV
        uint32_t RSVD_16                     :1;      ///<BIT [16] Reserved
        uint32_t RSVD_17_18                  :2;      ///<BIT [18:17] RSVDP_17
        uint32_t INT_STATUS                  :1;      ///<BIT [19] INT_STATUS
        uint32_t CAP_LIST                    :1;      ///<BIT [20] CAP_LIST
        uint32_t FAST_66MHZ_CAP              :1;      ///<BIT [21] FAST_66MHZ_CAP
        uint32_t RSVD_22                     :1;      ///<BIT [22] RSVDP_22
        uint32_t FAST_B2B_CAP                :1;      ///<BIT [23] FAST_B2B_CAP
        uint32_t MASTER_DPE                  :1;      ///<BIT [24] MASTER_DPE
        uint32_t DEV_SEL_TIMING              :2;      ///<BIT [26:25] DEV_SEL_TIMING
        uint32_t SIGNALED_TARGET_ABORT       :1;      ///<BIT [27] SIGNALED_TARGET_ABORT
        uint32_t RCVD_TARGET_ABORT           :1;      ///<BIT [28] RCVD_TARGET_ABORT
        uint32_t RCVD_MASTER_ABORT           :1;      ///<BIT [29] RCVD_MASTER_ABORT
        uint32_t SIGNALED_SYS_ERR            :1;      ///<BIT [30] SIGNALED_SYS_ERR
        uint32_t DETECTED_PARITY_ERR         :1;      ///<BIT [31] DETECTED_PARITY_ERR
    } b;
} PciePfX2StatusCommand_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PWR_ALLOC_VAL0              :8;      ///<BIT [7:0] PWR_ALLOC_VAL0
        uint32_t PWR_ALLOC_VAL1              :8;      ///<BIT [15:8] PWR_ALLOC_VAL1
        uint32_t PWR_ALLOC_VAL2              :8;      ///<BIT [23:16] PWR_ALLOC_VAL2
        uint32_t PWR_ALLOC_VAL3              :8;      ///<BIT [31:24] PWR_ALLOC_VAL3
    } b;
} PciePfX2DpaPwrAllocArray0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_TYPE0_VENDOR_ID         :16;     ///<BIT [15:0] PCI_TYPE0_VENDOR_ID
        uint32_t PCI_TYPE0_DEVICE_ID         :16;     ///<BIT [31:16] PCI_TYPE0_DEVICE_ID
    } b;
} PciePfX2DeviceIdVendorId_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ4_COUNT                 :8;      ///<BIT [7:0] EINJ4_COUNT
        uint32_t EINJ4_UPDFC_TYPE            :3;      ///<BIT [10:8] EINJ4_UPDFC_TYPE
        uint32_t RSVD_11                     :1;      ///<BIT [11] RSVDP_11
        uint32_t EINJ4_VC_NUMBER             :3;      ///<BIT [14:12] EINJ4_VC_NUMBER
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVDP_15
        uint32_t EINJ4_BAD_UPDFC_VALUE       :13;     ///<BIT [28:16] EINJ4_BAD_UPDFC_VALUE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2Einj4Fc_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SKP_INT_VAL                 :11;     ///<BIT [10:0] SKP_INT_VAL
        uint32_t EIDLE_TIMER                 :4;      ///<BIT [14:11] EIDLE_TIMER
        uint32_t DISABLE_FC_WD_TIMER         :1;      ///<BIT [15] DISABLE_FC_WD_TIMER
        uint32_t MASK_RADM_1                 :16;     ///<BIT [31:16] MASK_RADM_1
    } b;
} PciePfX2SymbolTimerFilter1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_RX_DONE            :1;      ///<BIT [0] I2C0_CLR_RX_DONE
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearRxDoneIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LINK_TIMEOUT_PERIOD_DEFAULT :8;      ///<BIT [7:0] LINK_TIMEOUT_PERIOD_DEFAULT
        uint32_t LINK_TIMEOUT_ENABLE_DEFAULT :1;      ///<BIT [8] LINK_TIMEOUT_ENABLE_DEFAULT
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVDP_9
    } b;
} PciePfX2AmbaLinkTimeoutOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_GEN_CALL           :1;      ///<BIT [0] I2C0_CLR_GEN_CALL
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearGenCallIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_32G_CPL                  :1;      ///<BIT [0] EQ_32G_CPL
        uint32_t EQ_32G_CPL_P1               :1;      ///<BIT [1] EQ_32G_CPL_P1
        uint32_t EQ_32G_CPL_P2               :1;      ///<BIT [2] EQ_32G_CPL_P2
        uint32_t EQ_32G_CPL_P3               :1;      ///<BIT [3] EQ_32G_CPL_P3
        uint32_t LINK_EQ_32G_REQ             :1;      ///<BIT [4] LINK_EQ_32G_REQ
        uint32_t MOD_TS_RCVD                 :1;      ///<BIT [5] MOD_TS_RCVD
        uint32_t RX_ENH_LINK_BEHAVIOR_CTRL   :2;      ///<BIT [7:6] RX_ENH_LINK_BEHAVIOR_CTRL
        uint32_t TX_PRECODING_ON             :1;      ///<BIT [8] TX_PRECODING_ON
        uint32_t TX_PRECODE_REQ              :1;      ///<BIT [9] TX_PRECODE_REQ
        uint32_t NO_EQ_NEEDED_RCVD           :1;      ///<BIT [10] NO_EQ_NEEDED_RCVD
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] RSVDP_11
    } b;
} PciePfX2Pl32gStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VC0_NP_DATA_CREDIT          :12;     ///<BIT [11:0] VC0_NP_DATA_CREDIT
        uint32_t VC0_NP_HEADER_CREDIT        :8;      ///<BIT [19:12] VC0_NP_HEADER_CREDIT
        uint32_t RSVD_20                     :1;      ///<BIT [20] RESERVED6
        uint32_t VC0_NP_TLP_Q_MODE           :3;      ///<BIT [23:21] VC0_NP_TLP_Q_MODE
        uint32_t VC0_NP_HDR_SCALE            :2;      ///<BIT [25:24] VC0_NP_HDR_SCALE
        uint32_t VC0_NP_DATA_SCALE           :2;      ///<BIT [27:26] VC0_NP_DATA_SCALE
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RESERVED7
    } b;
} PciePfX2Vc0NpRxQCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_TX_OVER            :1;      ///<BIT [0] I2C0_CLR_TX_OVER
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearTxOverIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_MOD_TS_INFO2             :24;     ///<BIT [23:0] TX_MOD_TS_INFO2
        uint32_t TX_ALT_PROTOCOL_NEGO_STATUS :2;      ///<BIT [25:24] TX_ALT_PROTOCOL_NEGO_STATUS
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVDP_26
    } b;
} PciePfX2Pl32gTxModTsData2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_EXT_CAP_ID             :16;     ///<BIT [15:0] PCIE_EXT_CAP_ID
        uint32_t TPH_REQ_CAP_VER             :4;      ///<BIT [19:16] TPH_REQ_CAP_VER
        uint32_t TPH_REQ_NEXT_PTR            :12;     ///<BIT [31:20] TPH_REQ_NEXT_PTR
    } b;
} PciePfX2TphExtCapHdr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ0_COUNT                 :8;      ///<BIT [7:0] EINJ0_COUNT
        uint32_t EINJ0_CRC_TYPE              :4;      ///<BIT [11:8] EINJ0_CRC_TYPE
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVDP_12
    } b;
} PciePfX2Einj0Crc_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_R_RX_UNDER             :1;      ///<BIT [0] I2C0_R_RX_UNDER
        uint32_t I2C0_R_RX_OVER              :1;      ///<BIT [1] I2C0_R_RX_OVER
        uint32_t I2C0_R_RX_FULL              :1;      ///<BIT [2] I2C0_R_RX_FULL
        uint32_t I2C0_R_TX_OVER              :1;      ///<BIT [3] I2C0_R_TX_OVER
        uint32_t I2C0_R_TX_EMPTY             :1;      ///<BIT [4] I2C0_R_TX_EMPTY
        uint32_t I2C0_R_RD_REQ               :1;      ///<BIT [5] I2C0_R_RD_REQ
        uint32_t I2C0_R_TX_ABRT              :1;      ///<BIT [6] I2C0_R_TX_ABRT
        uint32_t I2C0_R_RX_DONE              :1;      ///<BIT [7] I2C0_R_RX_DONE
        uint32_t I2C0_R_ACTIVITY             :1;      ///<BIT [8] I2C0_R_ACTIVITY
        uint32_t I2C0_R_STOP_DET             :1;      ///<BIT [9] I2C0_R_STOP_DET
        uint32_t I2C0_R_START_DET            :1;      ///<BIT [10] I2C0_R_START_DET
        uint32_t I2C0_R_GEN_CALL             :1;      ///<BIT [11] I2C0_R_GEN_CALL
        uint32_t I2C0_R_RESTART_DET          :1;      ///<BIT [12] I2C0_R_RESTART_DET
        uint32_t I2C0_R_MST_ON_HOLD          :1;      ///<BIT [13] I2C0_R_MST_ON_HOLD
        uint32_t I2C0_R_SCL_STUCK_AT_LOW     :1;      ///<BIT [14] I2C0_R_SCL_STUCK_AT_LOW
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] reserved
    } b;
} I2cIntrStatusPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROM_BAR_ENABLE              :1;      ///<BIT [0] ROM_BAR_ENABLE
        uint32_t ROM_BAR_VALIDATION_STATUS   :3;      ///<BIT [3:1] ROM_BAR_VALIDATION_STATUS
        uint32_t ROM_BAR_VALIDATION_DETAILS  :4;      ///<BIT [7:4] ROM_BAR_VALIDATION_DETAILS
        uint32_t RSVD_8_10                   :3;      ///<BIT [10:8] RSVDP_8
        uint32_t EXP_ROM_BASE_ADDRESS        :21;     ///<BIT [31:11] EXP_ROM_BASE_ADDRESS
    } b;
} PciePfX2ExpRomBaseAddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VPD_PCIE_EXTENDED_CAP_ID    :8;      ///<BIT [7:0] VPD_PCIE_EXTENDED_CAP_ID
        uint32_t VPD_NEXT_OFFSET             :8;      ///<BIT [15:8] VPD_NEXT_OFFSET
        uint32_t VPD_ADDRESS                 :15;     ///<BIT [30:16] VPD_ADDRESS
        uint32_t VPD_FLAG                    :1;      ///<BIT [31] VPD_FLAG
    } b;
} PciePfX2VpdBase_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RXSTANDBY_CONTROL           :7;      ///<BIT [6:0] RXSTANDBY_CONTROL
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t L1SUB_EXIT_MODE             :1;      ///<BIT [8] L1SUB_EXIT_MODE
        uint32_t L1_NOWAIT_P1                :1;      ///<BIT [9] L1_NOWAIT_P1
        uint32_t L1_CLK_SEL                  :1;      ///<BIT [10] L1_CLK_SEL
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t PHY_RST_TIMER               :6;      ///<BIT [17:12] PHY_RST_TIMER
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVDP_18
    } b;
} PciePfX2PhyInteropCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HOLD_LTSSM                  :1;      ///<BIT [0] HOLD_LTSSM
        uint32_t RECOVERY_REQUEST            :1;      ///<BIT [1] RECOVERY_REQUEST
        uint32_t NOACK_FORCE_LINKDOWN        :1;      ///<BIT [2] NOACK_FORCE_LINKDOWN
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVDP_3
        uint32_t DIRECT_RECIDLE_TO_CONFIG    :1;      ///<BIT [8] DIRECT_RECIDLE_TO_CONFIG
        uint32_t DIRECT_POLCOMP_TO_DETECT    :1;      ///<BIT [9] DIRECT_POLCOMP_TO_DETECT
        uint32_t DIRECT_LPBKSLV_TO_EXIT      :1;      ///<BIT [10] DIRECT_LPBKSLV_TO_EXIT
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVDP_11
        uint32_t FRAMING_ERR_RECOVERY_DISABLE :1;      ///<BIT [16] FRAMING_ERR_RECOVERY_DISABLE
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVDP_17
    } b;
} PciePfX2SdControl2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAD_DLLP_SATUS              :1;      ///<BIT [0] BAD_DLLP_SATUS
        uint32_t BAD_TLP_SATUS               :1;      ///<BIT [1] BAD_TLP_SATUS
        uint32_t RCV_ERR_SATUS               :1;      ///<BIT [2] RCV_ERR_SATUS
        uint32_t REPLAY_TIMEOUT_SATUS        :1;      ///<BIT [3] REPLAY_TIMEOUT_SATUS
        uint32_t REPLAY_ROLLOVER_SATUS       :1;      ///<BIT [4] REPLAY_ROLLOVER_SATUS
        uint32_t FC_PROT_SATUS               :1;      ///<BIT [5] FC_PROT_SATUS
        uint32_t DLLP_PROT_SATUS             :1;      ///<BIT [6] DLLP_PROT_SATUS
        uint32_t CPL_TIMEOUT_SATUS           :1;      ///<BIT [7] CPL_TIMEOUT_SATUS
        uint32_t QOVERFLOW_SATUS             :1;      ///<BIT [8] QOVERFLOW_SATUS
        uint32_t UNEXP_CPL_SATUS             :1;      ///<BIT [9] UNEXP_CPL_SATUS
        uint32_t CPL_UR_SATUS                :1;      ///<BIT [10] CPL_UR_SATUS
        uint32_t CPL_CA_SATUS                :1;      ///<BIT [11] CPL_CA_SATUS
        uint32_t RCVD_REQ_CA_SATUS           :1;      ///<BIT [12] RCVD_REQ_CA_SATUS
        uint32_t RCVD_REQ_UR_SATUS           :1;      ///<BIT [13] RCVD_REQ_UR_SATUS
        uint32_t ECRC_SATUS                  :1;      ///<BIT [14] ECRC_SATUS
        uint32_t MALFORMED_TLP_SATUS         :1;      ///<BIT [15] MALFORMED_TLP_SATUS
        uint32_t CPL_POISONED_SATUS          :1;      ///<BIT [16] CPL_POISONED_SATUS
        uint32_t WREQ_POISONED_SATUS         :1;      ///<BIT [17] WREQ_POISONED_SATUS
        uint32_t SLV_DP_ERR_SATUS            :1;      ///<BIT [18] SLV_DP_ERR_SATUS
        uint32_t MSTR_DP_ERR_SATUS           :1;      ///<BIT [19] MSTR_DP_ERR_SATUS
        uint32_t APP_PARITY_ERR_SATUS        :3;      ///<BIT [22:20] APP_PARITY_ERR_SATUS
        uint32_t ADV_ERR_STATUS              :1;      ///<BIT [23] ADV_ERR_STATUS
        uint32_t SENT_NF_ERR_STATUS          :1;      ///<BIT [24] SENT_NF_ERR_STATUS
        uint32_t SENT_F_ERR_STATUS           :1;      ///<BIT [25] SENT_F_ERR_STATUS
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] reserved
    } b;
} PcieX2AssistErrorStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t REG_FIRST_CORR_ERROR        :4;      ///<BIT [7:4] REG_FIRST_CORR_ERROR
        uint32_t LOC_FIRST_CORR_ERROR        :8;      ///<BIT [15:8] LOC_FIRST_CORR_ERROR
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] RSVDP_16
        uint32_t REG_LAST_CORR_ERROR         :4;      ///<BIT [23:20] REG_LAST_CORR_ERROR
        uint32_t LOC_LAST_CORR_ERROR         :8;      ///<BIT [31:24] LOC_LAST_CORR_ERROR
    } b;
} PciePfX2RasdpCorrErrorLocationOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_ACK_GEN_CALL           :1;      ///<BIT [0] I2C0_ACK_GEN_CALL
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} I2cAckGeneralCallPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RREQ_C2A_CDC_WTC            :2;      ///<BIT [1:0] RREQ_C2A_CDC_WTC
        uint32_t RREQ_C2A_CDC_RTC            :2;      ///<BIT [3:2] RREQ_C2A_CDC_RTC
        uint32_t RREQ_C2A_CDC_KP             :3;      ///<BIT [6:4] RREQ_C2A_CDC_KP
        uint32_t RREQ_ORDR_WTC               :2;      ///<BIT [8:7] RREQ_ORDR_WTC
        uint32_t RREQ_ORDR_RTC               :2;      ///<BIT [10:9] RREQ_ORDR_RTC
        uint32_t RREQ_ORDR_KP                :3;      ///<BIT [13:11] RREQ_ORDR_KP
        uint32_t SLV_NPW_SAB_WTC             :2;      ///<BIT [15:14] SLV_NPW_SAB_WTC
        uint32_t SLV_NPW_SAB_RTC             :2;      ///<BIT [17:16] SLV_NPW_SAB_RTC
        uint32_t SLV_NPW_SAB_KP              :3;      ///<BIT [20:18] SLV_NPW_SAB_KP
        uint32_t OB_PDCMP_HDR_WTC            :2;      ///<BIT [22:21] OB_PDCMP_HDR_WTC
        uint32_t OB_PDCMP_HDR_RTC            :2;      ///<BIT [24:23] OB_PDCMP_HDR_RTC
        uint32_t OB_PDCMP_HDR_KP             :3;      ///<BIT [27:25] OB_PDCMP_HDR_KP
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] reserved
    } b;
} PcieX2AssistMemoryRtcWtcReg3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_RX_OVER            :1;      ///<BIT [0] I2C0_CLR_RX_OVER
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearRxOverIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_TX_F_LR                :9;      ///<BIT [8:0] I2C0_TX_F_LR
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] reserved
    } b;
} I2cTransmitFifoLevelPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TPH_REQ_ST_TABLE_LOWER_0    :8;      ///<BIT [7:0] TPH_REQ_ST_TABLE_LOWER_0
        uint32_t TPH_REQ_ST_TABLE_HIGHER_0   :8;      ///<BIT [15:8] TPH_REQ_ST_TABLE_HIGHER_0
        uint32_t TPH_REQ_ST_TABLE_LOWER_1    :8;      ///<BIT [23:16] TPH_REQ_ST_TABLE_LOWER_1
        uint32_t TPH_REQ_ST_TABLE_HIGHER_1   :8;      ///<BIT [31:24] TPH_REQ_ST_TABLE_HIGHER_1
    } b;
} PciePfX2TphStTable0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RCVD_MOD_TS_USAGE_MODE      :3;      ///<BIT [2:0] RCVD_MOD_TS_USAGE_MODE
        uint32_t RCVD_MOD_TS_INFO1           :13;     ///<BIT [15:3] RCVD_MOD_TS_INFO1
        uint32_t RCVD_MOD_TS_VENDER_ID       :16;     ///<BIT [31:16] RCVD_MOD_TS_VENDER_ID
    } b;
} PciePfX2Pl32gRcvdModTsData1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_MESSAGE_BUS_WRITE_BUFFER_DEPTH :4;      ///<BIT [3:0] RX_MESSAGE_BUS_WRITE_BUFFER_DEPTH
        uint32_t TX_MESSAGE_BUS_MIN_WRITE_BUFFER_DEPTH :4;      ///<BIT [7:4] TX_MESSAGE_BUS_MIN_WRITE_BUFFER_DEPTH
        uint32_t PIPE_GARBAGE_DATA_MODE      :1;      ///<BIT [8] PIPE_GARBAGE_DATA_MODE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVDP_9
    } b;
} PciePfX2PipeRelatedOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INSERT_LANE_SKEW            :24;     ///<BIT [23:0] INSERT_LANE_SKEW
        uint32_t FLOW_CTRL_DISABLE           :1;      ///<BIT [24] FLOW_CTRL_DISABLE
        uint32_t ACK_NAK_DISABLE             :1;      ///<BIT [25] ACK_NAK_DISABLE
        uint32_t ELASTIC_BUFFER_MODE         :1;      ///<BIT [26] ELASTIC_BUFFER_MODE
        uint32_t IMPLEMENT_NUM_LANES         :4;      ///<BIT [30:27] IMPLEMENT_NUM_LANES
        uint32_t DISABLE_LANE_TO_LANE_DESKEW :1;      ///<BIT [31] DISABLE_LANE_TO_LANE_DESKEW
    } b;
} PciePfX2LaneSkewOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TARGET_LINK_WIDTH           :6;      ///<BIT [5:0] TARGET_LINK_WIDTH
        uint32_t DIRECT_LINK_WIDTH_CHANGE    :1;      ///<BIT [6] DIRECT_LINK_WIDTH_CHANGE
        uint32_t UPCONFIGURE_SUPPORT         :1;      ///<BIT [7] UPCONFIGURE_SUPPORT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2MultiLaneControlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CII_REG_ADDR0               :16;     ///<BIT [15:0] CII_REG_ADDR0
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} PcieX2AssistCiiRegisterAddress0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_TLP_SEQ_NO               :12;     ///<BIT [11:0] TX_TLP_SEQ_NO
        uint32_t RX_ACK_SEQ_NO               :12;     ///<BIT [23:12] RX_ACK_SEQ_NO
        uint32_t DLCMSM                      :2;      ///<BIT [25:24] DLCMSM
        uint32_t FC_INIT1                    :1;      ///<BIT [26] FC_INIT1
        uint32_t FC_INIT2                    :1;      ///<BIT [27] FC_INIT2
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_28
    } b;
} PciePfX2SdStatusL2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_OFF_08H         :16;     ///<BIT [15:0] PCI_MSI_CAP_OFF_08H
        uint32_t PCI_MSI_CAP_OFF_0AH         :16;     ///<BIT [31:16] PCI_MSI_CAP_OFF_0AH
    } b;
} PciePfX2MsiCapOff08h_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CII_REG_ADDR2               :16;     ///<BIT [15:0] CII_REG_ADDR2
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} PcieX2AssistCiiRegisterAddress2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PB_BASE_POWER               :8;      ///<BIT [7:0] PB_BASE_POWER
        uint32_t PB_DATA_SCALE               :2;      ///<BIT [9:8] PB_DATA_SCALE
        uint32_t PB_PM_SUB_STATE             :3;      ///<BIT [12:10] PB_PM_SUB_STATE
        uint32_t PB_PM_STATE                 :2;      ///<BIT [14:13] PB_PM_STATE
        uint32_t PB_TYPE                     :3;      ///<BIT [17:15] PB_TYPE
        uint32_t PB_POWER_RAIL_STATE         :3;      ///<BIT [20:18] PB_POWER_RAIL_STATE
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RSVDP_21
    } b;
} PciePfX2DataPb_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] RSVDP_0
        uint32_t RC_DSW_DEV_NUM              :5;      ///<BIT [7:3] RC_DSW_DEV_NUM
        uint32_t RC_DSW_BUS_NUM              :8;      ///<BIT [15:8] RC_DSW_BUS_NUM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2PlAppBusDevNumStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_STATUS      :1;      ///<BIT [4] DL_PROTOCOL_ERR_STATUS
        uint32_t SURPRISE_DOWN_ERR_STATUS    :1;      ///<BIT [5] SURPRISE_DOWN_ERR_STATUS
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_STATUS         :1;      ///<BIT [12] POIS_TLP_ERR_STATUS
        uint32_t FC_PROTOCOL_ERR_STATUS      :1;      ///<BIT [13] FC_PROTOCOL_ERR_STATUS
        uint32_t CMPLT_TIMEOUT_ERR_STATUS    :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_STATUS
        uint32_t CMPLT_ABORT_ERR_STATUS      :1;      ///<BIT [15] CMPLT_ABORT_ERR_STATUS
        uint32_t UNEXP_CMPLT_ERR_STATUS      :1;      ///<BIT [16] UNEXP_CMPLT_ERR_STATUS
        uint32_t REC_OVERFLOW_ERR_STATUS     :1;      ///<BIT [17] REC_OVERFLOW_ERR_STATUS
        uint32_t MALF_TLP_ERR_STATUS         :1;      ///<BIT [18] MALF_TLP_ERR_STATUS
        uint32_t ECRC_ERR_STATUS             :1;      ///<BIT [19] ECRC_ERR_STATUS
        uint32_t UNSUPPORTED_REQ_ERR_STATUS  :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_STATUS
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_STATUS         :1;      ///<BIT [22] INTERNAL_ERR_STATUS
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t RSVD_24_26                  :3;      ///<BIT [26:24] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2UncorrErrStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLR_PF_ACTIVE               :1;      ///<BIT [0] FLR_PF_ACTIVE
        uint32_t CFG_LINK_EQ_REQ_INT_STATUS  :1;      ///<BIT [1] CFG_LINK_EQ_REQ_INT_STATUS
        uint32_t CFG_BUS_MASTER_EN_INT       :1;      ///<BIT [2] CFG_BUS_MASTER_EN_INT
        uint32_t LINK_REQ_RST_NOT            :1;      ///<BIT [3] LINK_REQ_RST_NOT
        uint32_t RADM_PM_TURNOFF             :1;      ///<BIT [4] RADM_PM_TURNOFF
        uint32_t D3HOT_EXIT                  :1;      ///<BIT [5] D3HOT_EXIT
        uint32_t D3HOT_ENTER                 :1;      ///<BIT [6] D3HOT_ENTER
        uint32_t VPD_INT                     :1;      ///<BIT [7] VPD_INT
        uint32_t ERROR_INT                   :1;      ///<BIT [8] ERROR_INT
        uint32_t FLR_VF_INT                  :1;      ///<BIT [9] FLR_VF_INT
        uint32_t DPA_SUBSTATE_UPDATE_INT     :1;      ///<BIT [10] DPA_SUBSTATE_UPDATE_INT
        uint32_t SMLH_REQ_RST_NOT            :1;      ///<BIT [11] SMLH_REQ_RST_NOT
        uint32_t LTSSM_HR_DB_DET             :1;      ///<BIT [12] LTSSM_HR_DB_DET
        uint32_t RSVD_13                     :1;      ///<BIT [13] reserved
        uint32_t RADM_VENDOR_MSG             :1;      ///<BIT [14] RADM_VENDOR_MSG
        uint32_t PM_L1_ENTRY_STARTED         :1;      ///<BIT [15] PM_L1_ENTRY_STARTED
        uint32_t CII_INT_MATCH0              :1;      ///<BIT [16] CII_INT_MATCH0
        uint32_t CII_INT_MATCH1              :1;      ///<BIT [17] CII_INT_MATCH1
        uint32_t CII_INT_MATCH2              :1;      ///<BIT [18] CII_INT_MATCH2
        uint32_t CII_INT_MATCH3              :1;      ///<BIT [19] CII_INT_MATCH3
        uint32_t CII_INT_MATCH4              :1;      ///<BIT [20] CII_INT_MATCH4
        uint32_t CII_INT_MATCH5              :1;      ///<BIT [21] CII_INT_MATCH5
        uint32_t CII_INT_MATCH6              :1;      ///<BIT [22] CII_INT_MATCH6
        uint32_t CII_INT_MATCH7              :1;      ///<BIT [23] CII_INT_MATCH7
        uint32_t PWR_BUDGET                  :1;      ///<BIT [24] PWR_BUDGET
        uint32_t LTSSM_L2_EXIT               :1;      ///<BIT [25] LTSSM_L2_EXIT
        uint32_t LTSSM_L1_2_EXIT             :1;      ///<BIT [26] LTSSM_L1_2_EXIT
        uint32_t LTSSM_L1_2_ENTER            :1;      ///<BIT [27] LTSSM_L1_2_ENTER
        uint32_t LTSSM_L1_1_EXIT             :1;      ///<BIT [28] LTSSM_L1_1_EXIT
        uint32_t LTSSM_L1_1_ENTER            :1;      ///<BIT [29] LTSSM_L1_1_ENTER
        uint32_t LTSSM_L1_EXIT               :1;      ///<BIT [30] LTSSM_L1_EXIT
        uint32_t LTSSM_L1_ENTER              :1;      ///<BIT [31] LTSSM_L1_ENTER
    } b;
} PcieX2AssistPcieCoreIntrStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_OFF_0CH         :16;     ///<BIT [15:0] PCI_MSI_CAP_OFF_0CH
        uint32_t PCI_MSI_CAP_OFF_0EH         :16;     ///<BIT [31:16] PCI_MSI_CAP_OFF_0EH
    } b;
} PciePfX2MsiCapOff0ch_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLINK_EXT_CAP_ID            :16;     ///<BIT [15:0] DLINK_EXT_CAP_ID
        uint32_t DLINK_CAP_VERSION           :4;      ///<BIT [19:16] DLINK_CAP_VERSION
        uint32_t DLINK_NEXT_OFFSET           :12;     ///<BIT [31:20] DLINK_NEXT_OFFSET
    } b;
} PciePfX2DataLinkFeatureExtHdrOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LANE_SELECT                 :4;      ///<BIT [3:0] LANE_SELECT
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] RSVDP_4
        uint32_t PIPE_RXPOLARITY             :1;      ///<BIT [16] PIPE_RXPOLARITY
        uint32_t PIPE_DETECT_LANE            :1;      ///<BIT [17] PIPE_DETECT_LANE
        uint32_t PIPE_RXVALID                :1;      ///<BIT [18] PIPE_RXVALID
        uint32_t PIPE_RXELECIDLE             :1;      ///<BIT [19] PIPE_RXELECIDLE
        uint32_t PIPE_TXELECIDLE             :1;      ///<BIT [20] PIPE_TXELECIDLE
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] RSVDP_21
        uint32_t DESKEW_POINTER              :8;      ///<BIT [31:24] DESKEW_POINTER
    } b;
} PciePfX2SdStatusL1lane_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t L1_2_PCIPM_SUPPORT          :1;      ///<BIT [0] L1_2_PCIPM_SUPPORT
        uint32_t L1_1_PCIPM_SUPPORT          :1;      ///<BIT [1] L1_1_PCIPM_SUPPORT
        uint32_t L1_2_ASPM_SUPPORT           :1;      ///<BIT [2] L1_2_ASPM_SUPPORT
        uint32_t L1_1_ASPM_SUPPORT           :1;      ///<BIT [3] L1_1_ASPM_SUPPORT
        uint32_t L1_PMSUB_SUPPORT            :1;      ///<BIT [4] L1_PMSUB_SUPPORT
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVDP_5
        uint32_t COMM_MODE_SUPPORT           :8;      ///<BIT [15:8] COMM_MODE_SUPPORT
        uint32_t PWR_ON_SCALE_SUPPORT        :2;      ///<BIT [17:16] PWR_ON_SCALE_SUPPORT
        uint32_t RSVD_18                     :1;      ///<BIT [18] RSVDP_18
        uint32_t PWR_ON_VALUE_SUPPORT        :5;      ///<BIT [23:19] PWR_ON_VALUE_SUPPORT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2L1subCapability_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ5_COUNT                 :8;      ///<BIT [7:0] EINJ5_COUNT
        uint32_t EINJ5_SPECIFIED_TLP         :1;      ///<BIT [8] EINJ5_SPECIFIED_TLP
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RSVDP_9
    } b;
} PciePfX2Einj5SpTlp_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAX_FUNC_NUM                :8;      ///<BIT [7:0] MAX_FUNC_NUM
        uint32_t RSVD_8_13                   :6;      ///<BIT [13:8] RSVDP_8
        uint32_t TIMER_MOD_REPLAY_TIMER      :5;      ///<BIT [18:14] TIMER_MOD_REPLAY_TIMER
        uint32_t TIMER_MOD_ACK_NAK           :5;      ///<BIT [23:19] TIMER_MOD_ACK_NAK
        uint32_t UPDATE_FREQ_TIMER           :5;      ///<BIT [28:24] UPDATE_FREQ_TIMER
        uint32_t FAST_LINK_SCALING_FACTOR    :2;      ///<BIT [30:29] FAST_LINK_SCALING_FACTOR
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2TimerCtrlMaxFuncNumOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MARGINING_SAMPLE_RATE_VOLTAGE :6;      ///<BIT [5:0] MARGINING_SAMPLE_RATE_VOLTAGE
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVDP_6
        uint32_t MARGINING_SAMPLE_RATE_TIMING :6;      ///<BIT [13:8] MARGINING_SAMPLE_RATE_TIMING
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVDP_14
        uint32_t MARGINING_MAXLANES          :5;      ///<BIT [20:16] MARGINING_MAXLANES
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] RSVDP_21
        uint32_t MARGINING_VOLTAGE_SUPPORTED :1;      ///<BIT [24] MARGINING_VOLTAGE_SUPPORTED
        uint32_t MARGINING_IND_UP_DOWN_VOLTAGE :1;      ///<BIT [25] MARGINING_IND_UP_DOWN_VOLTAGE
        uint32_t MARGINING_IND_LEFT_RIGHT_TIMING :1;      ///<BIT [26] MARGINING_IND_LEFT_RIGHT_TIMING
        uint32_t MARGINING_SAMPLE_REPORTING_METHOD :1;      ///<BIT [27] MARGINING_SAMPLE_REPORTING_METHOD
        uint32_t MARGINING_IND_ERROR_SAMPLER :1;      ///<BIT [28] MARGINING_IND_ERROR_SAMPLER
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] RSVDP_29
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} PciePfX2Gen4LaneMargining2Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_INJ_EN                :1;      ///<BIT [0] ERROR_INJ_EN
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVDP_1
        uint32_t ERROR_INJ_TYPE              :2;      ///<BIT [5:4] ERROR_INJ_TYPE
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVDP_6
        uint32_t ERROR_INJ_COUNT             :8;      ///<BIT [15:8] ERROR_INJ_COUNT
        uint32_t ERROR_INJ_LOC               :8;      ///<BIT [23:16] ERROR_INJ_LOC
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2RasdpErrorInjCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERROR_INJECTION0_ENABLE     :1;      ///<BIT [0] ERROR_INJECTION0_ENABLE
        uint32_t ERROR_INJECTION1_ENABLE     :1;      ///<BIT [1] ERROR_INJECTION1_ENABLE
        uint32_t ERROR_INJECTION2_ENABLE     :1;      ///<BIT [2] ERROR_INJECTION2_ENABLE
        uint32_t ERROR_INJECTION3_ENABLE     :1;      ///<BIT [3] ERROR_INJECTION3_ENABLE
        uint32_t ERROR_INJECTION4_ENABLE     :1;      ///<BIT [4] ERROR_INJECTION4_ENABLE
        uint32_t ERROR_INJECTION5_ENABLE     :1;      ///<BIT [5] ERROR_INJECTION5_ENABLE
        uint32_t ERROR_INJECTION6_ENABLE     :1;      ///<BIT [6] ERROR_INJECTION6_ENABLE
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVDP_7
    } b;
} PciePfX2EinjEnable_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAP_ID                      :16;     ///<BIT [15:0] CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2LtrCapHdr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_RX_F_LR                :9;      ///<BIT [8:0] I2C0_RX_F_LR
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] reserved
    } b;
} I2cReceiveFifoLevelPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_RESTART_DET        :1;      ///<BIT [0] I2C0_CLR_RESTART_DET
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} I2cClearRestartDetIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMEOUT_CNT                 :16;     ///<BIT [15:0] TIMEOUT_CNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} WdtX32WdtTimeoutCnt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADV_ERR_CNT                 :8;      ///<BIT [7:0] ADV_ERR_CNT
        uint32_t SENT_NF_ERR_CNT             :8;      ///<BIT [15:8] SENT_NF_ERR_CNT
        uint32_t SENT_F_ERR_CNT              :8;      ///<BIT [23:16] SENT_F_ERR_CNT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] reserved
    } b;
} PcieX2AssistPcieCoreErrorCount3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LOOK_UP_ID                  :31;     ///<BIT [30:0] LOOK_UP_ID
        uint32_t DELETE_EN                   :1;      ///<BIT [31] DELETE_EN
    } b;
} PciePfX2TrgtCplLutDeleteEntryOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PB_SYS_ALLOC                :1;      ///<BIT [0] PB_SYS_ALLOC
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVDP_1
    } b;
} PciePfX2CapPb_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CBUF_INCR                   :4;      ///<BIT [3:0] CBUF_INCR
        uint32_t LIMIT_ADDR_HW               :10;     ///<BIT [13:4] LIMIT_ADDR_HW
        uint32_t LIMIT_ADDR_RW               :18;     ///<BIT [31:14] LIMIT_ADDR_RW
    } b;
} PcieIatuX2IatuLimitAddrOffOutbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_ACTIVITY           :1;      ///<BIT [0] I2C0_CLR_ACTIVITY
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearActivityIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_CAP_ID             :8;      ///<BIT [7:0] PCI_MSIX_CAP_ID
        uint32_t PCI_MSIX_CAP_NEXT_OFFSET    :8;      ///<BIT [15:8] PCI_MSIX_CAP_NEXT_OFFSET
        uint32_t PCI_MSIX_TABLE_SIZE         :11;     ///<BIT [26:16] PCI_MSIX_TABLE_SIZE
        uint32_t RSVD_27_29                  :3;      ///<BIT [29:27] RSVDP_27
        uint32_t PCI_MSIX_FUNCTION_MASK      :1;      ///<BIT [30] PCI_MSIX_FUNCTION_MASK
        uint32_t PCI_MSIX_ENABLE             :1;      ///<BIT [31] PCI_MSIX_ENABLE
    } b;
} PciePfX2PciMsixCapIdNextCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROUND_TRIP_LATENCY_TIME_LIMIT :16;     ///<BIT [15:0] ROUND_TRIP_LATENCY_TIME_LIMIT
        uint32_t REPLAY_TIME_LIMIT           :16;     ///<BIT [31:16] REPLAY_TIME_LIMIT
    } b;
} PciePfX2AckLatencyTimerOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MARGINING_USES_DRIVER_SOFTWARE :1;      ///<BIT [0] MARGINING_USES_DRIVER_SOFTWARE
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] RSVDP_1
        uint32_t MARGINING_READY             :1;      ///<BIT [16] MARGINING_READY
        uint32_t MARGINING_SOFTWARE_READY    :1;      ///<BIT [17] MARGINING_SOFTWARE_READY
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVDP_18
    } b;
} PciePfX2MarginPortCapabilitiesStatus_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VENDOR_SPECIFIC_DLLP_REQ    :1;      ///<BIT [0] VENDOR_SPECIFIC_DLLP_REQ
        uint32_t SCRAMBLE_DISABLE            :1;      ///<BIT [1] SCRAMBLE_DISABLE
        uint32_t LOOPBACK_ENABLE             :1;      ///<BIT [2] LOOPBACK_ENABLE
        uint32_t RESET_ASSERT                :1;      ///<BIT [3] RESET_ASSERT
        uint32_t RSVD_4                      :1;      ///<BIT [4] RSVDP_4
        uint32_t DLL_LINK_EN                 :1;      ///<BIT [5] DLL_LINK_EN
        uint32_t LINK_DISABLE                :1;      ///<BIT [6] LINK_DISABLE
        uint32_t FAST_LINK_MODE              :1;      ///<BIT [7] FAST_LINK_MODE
        uint32_t LINK_RATE                   :4;      ///<BIT [11:8] LINK_RATE
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] RSVDP_12
        uint32_t LINK_CAPABLE                :6;      ///<BIT [21:16] LINK_CAPABLE
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t BEACON_ENABLE               :1;      ///<BIT [24] BEACON_ENABLE
        uint32_t CORRUPT_LCRC_ENABLE         :1;      ///<BIT [25] CORRUPT_LCRC_ENABLE
        uint32_t EXTENDED_SYNCH              :1;      ///<BIT [26] EXTENDED_SYNCH
        uint32_t TRANSMIT_LANE_REVERSALE_ENABLE :1;      ///<BIT [27] TRANSMIT_LANE_REVERSALE_ENABLE
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_28
    } b;
} PciePfX2PortLinkCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAP_ID                      :16;     ///<BIT [15:0] CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2AerExtCapHdrOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_EN_STATUS              :1;      ///<BIT [0] I2C0_EN_STATUS
        uint32_t I2C0_SLV_DISABLED_WHILE_BUSY :1;      ///<BIT [1] I2C0_SLV_DISABLED_WHILE_BUSY
        uint32_t I2C0_SLV_RX_DATA_LOST       :1;      ///<BIT [2] I2C0_SLV_RX_DATA_LOST
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] reserved
    } b;
} I2cEnableStatusPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_BIR                :3;      ///<BIT [2:0] PCI_MSIX_BIR
        uint32_t PCI_MSIX_TABLE_OFFSET       :29;     ///<BIT [31:3] PCI_MSIX_TABLE_OFFSET
    } b;
} PciePfMaskX2ShadowMsixTableOffset_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PM_CAP_ID                   :8;      ///<BIT [7:0] PM_CAP_ID
        uint32_t PM_NEXT_POINTER             :8;      ///<BIT [15:8] PM_NEXT_POINTER
        uint32_t PM_SPEC_VER                 :3;      ///<BIT [18:16] PM_SPEC_VER
        uint32_t PME_CLK                     :1;      ///<BIT [19] PME_CLK
        uint32_t RSVD_20                     :1;      ///<BIT [20] Reserved
        uint32_t DSI                         :1;      ///<BIT [21] DSI
        uint32_t AUX_CURR                    :3;      ///<BIT [24:22] AUX_CURR
        uint32_t D1_SUPPORT                  :1;      ///<BIT [25] D1_SUPPORT
        uint32_t D2_SUPPORT                  :1;      ///<BIT [26] D2_SUPPORT
        uint32_t PME_SUPPORT                 :5;      ///<BIT [31:27] PME_SUPPORT
    } b;
} PciePfX2CapIdNxtPtr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LINK_NUM                    :8;      ///<BIT [7:0] LINK_NUM
        uint32_t FORCED_LTSSM                :4;      ///<BIT [11:8] FORCED_LTSSM
        uint32_t RSVD_12_14                  :3;      ///<BIT [14:12] RSVDP_12
        uint32_t FORCE_EN                    :1;      ///<BIT [15] FORCE_EN
        uint32_t LINK_STATE                  :6;      ///<BIT [21:16] LINK_STATE
        uint32_t SUPPORT_PART_LANES_RXEI_EXIT :1;      ///<BIT [22] SUPPORT_PART_LANES_RXEI_EXIT
        uint32_t DO_DESKEW_FOR_SRIS          :1;      ///<BIT [23] DO_DESKEW_FOR_SRIS
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2PortForceOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INTERNAL_PM_MSTATE          :5;      ///<BIT [4:0] INTERNAL_PM_MSTATE
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVDP_5
        uint32_t INTERNAL_PM_SSTATE          :4;      ///<BIT [11:8] INTERNAL_PM_SSTATE
        uint32_t PME_RESEND_FLAG             :1;      ///<BIT [12] PME_RESEND_FLAG
        uint32_t L1SUB_STATE                 :3;      ///<BIT [15:13] L1SUB_STATE
        uint32_t LATCHED_NFTS                :8;      ///<BIT [23:16] LATCHED_NFTS
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2SdStatusPm_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ID                          :16;     ///<BIT [15:0] ID
        uint32_t CAP                         :4;      ///<BIT [19:16] CAP
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2RasdpExtCapHdrOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAR0_MEM_IO                 :1;      ///<BIT [0] BAR0_MEM_IO
        uint32_t BAR0_TYPE                   :2;      ///<BIT [2:1] BAR0_TYPE
        uint32_t BAR0_PREFETCH               :1;      ///<BIT [3] BAR0_PREFETCH
        uint32_t BAR0_START                  :28;     ///<BIT [31:4] BAR0_START
    } b;
} PciePfX2Bar0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CBUF_INCR                   :4;      ///<BIT [3:0] CBUF_INCR
        uint32_t LIMIT_ADDR_HW               :10;     ///<BIT [13:4] LIMIT_ADDR_HW
        uint32_t LIMIT_ADDR_RW               :18;     ///<BIT [31:14] LIMIT_ADDR_RW
    } b;
} PcieIatuX2IatuLimitAddrOffInbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_SS_SCL_LCNT            :16;     ///<BIT [15:0] I2C0_SS_SCL_LCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cStandardSpeedClockSclLowCountPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LWR_BASE_HW                 :14;     ///<BIT [13:0] LWR_BASE_HW
        uint32_t LWR_BASE_RW                 :18;     ///<BIT [31:14] LWR_BASE_RW
    } b;
} PcieIatuX2IatuLwrBaseAddrOffOutbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MARGINING_NUM_TIMING_STEPS  :6;      ///<BIT [5:0] MARGINING_NUM_TIMING_STEPS
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVDP_6
        uint32_t MARGINING_MAX_TIMING_OFFSET :6;      ///<BIT [13:8] MARGINING_MAX_TIMING_OFFSET
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVDP_14
        uint32_t MARGINING_NUM_VOLTAGE_STEPS :7;      ///<BIT [22:16] MARGINING_NUM_VOLTAGE_STEPS
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t MARGINING_MAX_VOLTAGE_OFFSET :6;      ///<BIT [29:24] MARGINING_MAX_VOLTAGE_OFFSET
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVDP_30
    } b;
} PciePfX2Gen4LaneMargining1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LTR_FW_REQ                  :1;      ///<BIT [0] LTR_FW_REQ
        uint32_t LTR_FW_VECTOR_SEL           :2;      ///<BIT [2:1] LTR_FW_VECTOR_SEL
        uint32_t RSVD_3_26                   :24;     ///<BIT [26:3] reserved
        uint32_t LTR_LIMIT_TO_MAX            :1;      ///<BIT [27] LTR_LIMIT_TO_MAX
        uint32_t RSVD_28_29                  :2;      ///<BIT [29:28] reserved
        uint32_t LTR_L1_2_EN                 :1;      ///<BIT [30] LTR_L1_2_EN
        uint32_t LTR_EN_EN                   :1;      ///<BIT [31] LTR_EN_EN
    } b;
} PcieX2AssistPcieCoreLtrMessageControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_FS_SCL_HCNT            :16;     ///<BIT [15:0] I2C0_FS_SCL_HCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cFastSpeedClockSclHighCountPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK_FREQ                    :8;      ///<BIT [7:0] ACK_FREQ
        uint32_t ACK_N_FTS                   :8;      ///<BIT [15:8] ACK_N_FTS
        uint32_t COMMON_CLK_N_FTS            :8;      ///<BIT [23:16] COMMON_CLK_N_FTS
        uint32_t L0S_ENTRANCE_LATENCY        :3;      ///<BIT [26:24] L0S_ENTRANCE_LATENCY
        uint32_t L1_ENTRANCE_LATENCY         :3;      ///<BIT [29:27] L1_ENTRANCE_LATENCY
        uint32_t ENTER_ASPM                  :1;      ///<BIT [30] ENTER_ASPM
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2AckFAspmCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSIX_BIR                :3;      ///<BIT [2:0] PCI_MSIX_BIR
        uint32_t PCI_MSIX_TABLE_OFFSET       :29;     ///<BIT [31:3] PCI_MSIX_TABLE_OFFSET
    } b;
} PciePfX2MsixTableOffset_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_RD_REQ             :1;      ///<BIT [0] I2C0_CLR_RD_REQ
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearRdReqIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCALED_FLOW_CNTL_SUPPORTED  :1;      ///<BIT [0] SCALED_FLOW_CNTL_SUPPORTED
        uint32_t FUTURE_FEATURE_SUPPORTED    :22;     ///<BIT [22:1] FUTURE_FEATURE_SUPPORTED
        uint32_t RSVD_23_30                  :8;      ///<BIT [30:23] RSVDP_23
        uint32_t DL_FEATURE_EXCHANGE_EN      :1;      ///<BIT [31] DL_FEATURE_EXCHANGE_EN
    } b;
} PciePfX2DataLinkFeatureCapOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VC0_CPL_DATA_CREDIT         :12;     ///<BIT [11:0] VC0_CPL_DATA_CREDIT
        uint32_t VC0_CPL_HEADER_CREDIT       :8;      ///<BIT [19:12] VC0_CPL_HEADER_CREDIT
        uint32_t RSVD_20                     :1;      ///<BIT [20] RESERVED8
        uint32_t VC0_CPL_TLP_Q_MODE          :3;      ///<BIT [23:21] VC0_CPL_TLP_Q_MODE
        uint32_t VC0_CPL_HDR_SCALE           :2;      ///<BIT [25:24] VC0_CPL_HDR_SCALE
        uint32_t VC0_CPL_DATA_SCALE          :2;      ///<BIT [27:26] VC0_CPL_DATA_SCALE
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RESERVED9
    } b;
} PciePfX2Vc0CplRxQCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_BYPASS_HIGHEST_RATE_SUPPORT :1;      ///<BIT [0] EQ_BYPASS_HIGHEST_RATE_SUPPORT
        uint32_t NO_EQ_NEEDED_SUPPORT        :1;      ///<BIT [1] NO_EQ_NEEDED_SUPPORT
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t MOD_TS_PCIE_SUPPORT         :1;      ///<BIT [8] MOD_TS_PCIE_SUPPORT
        uint32_t MOD_TS_TRAING_SET_MSG_SUPPORT :1;      ///<BIT [9] MOD_TS_TRAING_SET_MSG_SUPPORT
        uint32_t MOD_TS_ALT_PROTOCOL_SUPPORT :1;      ///<BIT [10] MOD_TS_ALT_PROTOCOL_SUPPORT
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] MOD_TS_RSVD_USAGE_MODE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2Pl32gCapability_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORR_COUNTER                :8;      ///<BIT [7:0] CORR_COUNTER
        uint32_t RSVD_8_19                   :12;     ///<BIT [19:8] RSVDP_8
        uint32_t CORR_COUNTER_SELECTED_REGION :4;      ///<BIT [23:20] CORR_COUNTER_SELECTED_REGION
        uint32_t CORR_COUNTER_SELECTED       :8;      ///<BIT [31:24] CORR_COUNTER_SELECTED
    } b;
} PciePfX2RasdpCorrCountReportOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_CLR_STOP_DET           :1;      ///<BIT [0] I2C0_CLR_STOP_DET
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} ClearStopDetIntrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LNR_64_SUPPORTED            :1;      ///<BIT [0] LNR_64_SUPPORTED
        uint32_t LNR_128_SUPPORTED           :1;      ///<BIT [1] LNR_128_SUPPORTED
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t LNR_REGISTRATION_MAX        :5;      ///<BIT [12:8] LNR_REGISTRATION_MAX
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] RSVDP_13
        uint32_t LNR_ENABLE                  :1;      ///<BIT [16] LNR_ENABLE
        uint32_t LNR_CLS                     :1;      ///<BIT [17] LNR_CLS
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] RSVDP_18
        uint32_t LNR_REGISTRATION_LIMIT      :5;      ///<BIT [28:24] LNR_REGISTRATION_LIMIT
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2LnrCapControlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_P_DATA_FC_CREDIT         :16;     ///<BIT [15:0] TX_P_DATA_FC_CREDIT
        uint32_t TX_P_HEADER_FC_CREDIT       :12;     ///<BIT [27:16] TX_P_HEADER_FC_CREDIT
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVDP_TX_P_FC_CREDIT_STATUS
    } b;
} PciePfX2TxPFcCreditStatusOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EINJ2_COUNT                 :8;      ///<BIT [7:0] EINJ2_COUNT
        uint32_t EINJ2_DLLP_TYPE             :2;      ///<BIT [9:8] EINJ2_DLLP_TYPE
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVDP_10
    } b;
} PciePfX2Einj2Dllp_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_BYPASS_HIGHEST_RATE_DISABLE :1;      ///<BIT [0] EQ_BYPASS_HIGHEST_RATE_DISABLE
        uint32_t NO_EQ_NEEDED_DISABLE        :1;      ///<BIT [1] NO_EQ_NEEDED_DISABLE
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVDP_2
        uint32_t MOD_TS_USAGE_MODE_SELECT    :3;      ///<BIT [10:8] MOD_TS_USAGE_MODE_SELECT
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] RSVDP_11
    } b;
} PciePfX2Pl32gControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIPM_VDM_TRAFFIC_BLOCKED   :1;      ///<BIT [0] PCIPM_VDM_TRAFFIC_BLOCKED
        uint32_t PCIPM_NEW_TLP_CLIENT0_BLOCKED :1;      ///<BIT [1] PCIPM_NEW_TLP_CLIENT0_BLOCKED
        uint32_t PCIPM_NEW_TLP_CLIENT1_BLOCKED :1;      ///<BIT [2] PCIPM_NEW_TLP_CLIENT1_BLOCKED
        uint32_t PCIPM_NEW_TLP_CLIENT2_BLOCKED :1;      ///<BIT [3] PCIPM_NEW_TLP_CLIENT2_BLOCKED
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] PCIPM_RESERVED_4_7
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2PcipmTrafficCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UNCORR_CLEAR_COUNTERS       :1;      ///<BIT [0] UNCORR_CLEAR_COUNTERS
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVDP_1
        uint32_t UNCORR_EN_COUNTERS          :1;      ///<BIT [4] UNCORR_EN_COUNTERS
        uint32_t RSVD_5_19                   :15;     ///<BIT [19:5] RSVDP_5
        uint32_t UNCORR_COUNTER_SELECTION_REGION :4;      ///<BIT [23:20] UNCORR_COUNTER_SELECTION_REGION
        uint32_t UNCORR_COUNTER_SELECTION    :8;      ///<BIT [31:24] UNCORR_COUNTER_SELECTION
    } b;
} PciePfX2RasdpUncorrCounterCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RADM_CLK_GATING_EN          :1;      ///<BIT [0] RADM_CLK_GATING_EN
        uint32_t AXI_CLK_GATING_EN           :1;      ///<BIT [1] AXI_CLK_GATING_EN
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_2
    } b;
} PciePfX2ClockGatingCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEL_DIR0_FOM1               :1;      ///<BIT [0] SEL_DIR0_FOM1
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] reserved
    } b;
} PcieX2AssistPcieCoreFom_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_LOCAL_PRE_CURSOR         :6;      ///<BIT [5:0] EQ_LOCAL_PRE_CURSOR
        uint32_t EQ_LOCAL_CURSOR             :6;      ///<BIT [11:6] EQ_LOCAL_CURSOR
        uint32_t EQ_LOCAL_POST_CURSOR        :6;      ///<BIT [17:12] EQ_LOCAL_POST_CURSOR
        uint32_t EQ_LOCAL_RX_HINT            :3;      ///<BIT [20:18] EQ_LOCAL_RX_HINT
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] RSVDP_21
        uint32_t EQ_LOCAL_FOM_VALUE          :8;      ///<BIT [31:24] EQ_LOCAL_FOM_VALUE
    } b;
} PciePfX2SdEqStatus2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] RSVDP_0
        uint32_t PCI_MSI_CAP_OFF_04H         :30;     ///<BIT [31:2] PCI_MSI_CAP_OFF_04H
    } b;
} PciePfX2MsiCapOff04h_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMER_START                 :1;      ///<BIT [0] TIMER_START
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] RSVDP_1
        uint32_t TIME_BASED_DURATION_SELECT  :8;      ///<BIT [15:8] TIME_BASED_DURATION_SELECT
        uint32_t RSVD_16_23                  :8;      ///<BIT [23:16] RSVDP_16
        uint32_t TIME_BASED_REPORT_SELECT    :8;      ///<BIT [31:24] TIME_BASED_REPORT_SELECT
    } b;
} PciePfX2TimeBasedAnalysisControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OB_RD_SPLIT_BURST_EN        :1;      ///<BIT [0] OB_RD_SPLIT_BURST_EN
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVDP_1
    } b;
} PciePfX2AmbaMulObDecompNpSubReqCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_ERR_POINTER           :5;      ///<BIT [4:0] FIRST_ERR_POINTER
        uint32_t ECRC_GEN_CAP                :1;      ///<BIT [5] ECRC_GEN_CAP
        uint32_t ECRC_GEN_EN                 :1;      ///<BIT [6] ECRC_GEN_EN
        uint32_t ECRC_CHECK_CAP              :1;      ///<BIT [7] ECRC_CHECK_CAP
        uint32_t ECRC_CHECK_EN               :1;      ///<BIT [8] ECRC_CHECK_EN
        uint32_t MULTIPLE_HEADER_CAP         :1;      ///<BIT [9] MULTIPLE_HEADER_CAP
        uint32_t MULTIPLE_HEADER_EN          :1;      ///<BIT [10] MULTIPLE_HEADER_EN
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t CTO_PRFX_HDR_LOG_CAP        :1;      ///<BIT [12] CTO_PRFX_HDR_LOG_CAP
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] RSVDP_13
    } b;
} PciePfX2AdvErrCapCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAP_POINTER                 :8;      ///<BIT [7:0] CAP_POINTER
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2PciCapPtr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NP_PASS_P                   :8;      ///<BIT [7:0] NP_PASS_P
        uint32_t CPL_PASS_P                  :8;      ///<BIT [15:8] CPL_PASS_P
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2OrderRuleCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTENDED_CAP_ID             :16;     ///<BIT [15:0] EXTENDED_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2MarginExtCapHdr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_FS_SCL_LCNT            :16;     ///<BIT [15:0] I2C0_FS_SCL_LCNT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] reserved
    } b;
} I2cFastSpeedClockSclLowCountPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RCVD_MOD_TS_INFO2           :24;     ///<BIT [23:0] RCVD_MOD_TS_INFO2
        uint32_t RCVD_ALT_PROTOCOL_NEGO_STATUS :2;      ///<BIT [25:24] RCVD_ALT_PROTOCOL_NEGO_STATUS
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVDP_26
    } b;
} PciePfX2Pl32gRcvdModTsData2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SN_PCIE_EXTENDED_CAP_ID     :16;     ///<BIT [15:0] SN_PCIE_EXTENDED_CAP_ID
        uint32_t SN_CAP_VERSION              :4;      ///<BIT [19:16] SN_CAP_VERSION
        uint32_t SN_NEXT_OFFSET              :12;     ///<BIT [31:20] SN_NEXT_OFFSET
    } b;
} PciePfX2SnBase_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AUTO_FLUSH_EN               :1;      ///<BIT [0] AUTO_FLUSH_EN
        uint32_t RSVD_1_23                   :23;     ///<BIT [23:1] RSVDP_1
        uint32_t AUTO_FLUSH_TIMEOUT          :8;      ///<BIT [31:24] AUTO_FLUSH_TIMEOUT
    } b;
} PciePfX2LinkFlushControlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_3                    :4;      ///<BIT [3:0] RSVDP_0
        uint32_t DL_PROTOCOL_ERR_MASK        :1;      ///<BIT [4] DL_PROTOCOL_ERR_MASK
        uint32_t SURPRISE_DOWN_ERR_MASK      :1;      ///<BIT [5] SURPRISE_DOWN_ERR_MASK
        uint32_t RSVD_6_11                   :6;      ///<BIT [11:6] RSVDP_6
        uint32_t POIS_TLP_ERR_MASK           :1;      ///<BIT [12] POIS_TLP_ERR_MASK
        uint32_t FC_PROTOCOL_ERR_MASK        :1;      ///<BIT [13] FC_PROTOCOL_ERR_MASK
        uint32_t CMPLT_TIMEOUT_ERR_MASK      :1;      ///<BIT [14] CMPLT_TIMEOUT_ERR_MASK
        uint32_t CMPLT_ABORT_ERR_MASK        :1;      ///<BIT [15] CMPLT_ABORT_ERR_MASK
        uint32_t UNEXP_CMPLT_ERR_MASK        :1;      ///<BIT [16] UNEXP_CMPLT_ERR_MASK
        uint32_t REC_OVERFLOW_ERR_MASK       :1;      ///<BIT [17] REC_OVERFLOW_ERR_MASK
        uint32_t MALF_TLP_ERR_MASK           :1;      ///<BIT [18] MALF_TLP_ERR_MASK
        uint32_t ECRC_ERR_MASK               :1;      ///<BIT [19] ECRC_ERR_MASK
        uint32_t UNSUPPORTED_REQ_ERR_MASK    :1;      ///<BIT [20] UNSUPPORTED_REQ_ERR_MASK
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved
        uint32_t INTERNAL_ERR_MASK           :1;      ///<BIT [22] INTERNAL_ERR_MASK
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t ATOMIC_EGRESS_BLOCKED_ERR_MASK :1;      ///<BIT [24] ATOMIC_EGRESS_BLOCKED_ERR_MASK
        uint32_t TLP_PRFX_BLOCKED_ERR_MASK   :1;      ///<BIT [25] TLP_PRFX_BLOCKED_ERR_MASK
        uint32_t RSVD_26                     :1;      ///<BIT [26] Reserved
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2UncorrErrMaskOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORR_CLEAR_COUNTERS         :1;      ///<BIT [0] CORR_CLEAR_COUNTERS
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVDP_1
        uint32_t CORR_EN_COUNTERS            :1;      ///<BIT [4] CORR_EN_COUNTERS
        uint32_t RSVD_5_19                   :15;     ///<BIT [19:5] RSVDP_5
        uint32_t CORR_COUNTER_SELECTION_REGION :4;      ///<BIT [23:20] CORR_COUNTER_SELECTION_REGION
        uint32_t CORR_COUNTER_SELECTION      :8;      ///<BIT [31:24] CORR_COUNTER_SELECTION
    } b;
} PciePfX2RasdpCorrCounterCtrlOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_CPL_TIMEOUT_VALUE  :4;      ///<BIT [3:0] PCIE_CAP_CPL_TIMEOUT_VALUE
        uint32_t PCIE_CAP_CPL_TIMEOUT_DISABLE :1;      ///<BIT [4] PCIE_CAP_CPL_TIMEOUT_DISABLE
        uint32_t PCIE_CAP_ARI_FORWARD_SUPPORT_CS :1;      ///<BIT [5] PCIE_CAP_ARI_FORWARD_SUPPORT_CS
        uint32_t RSVD_6_9                    :4;      ///<BIT [9:6] Reserved
        uint32_t PCIE_CAP_LTR_EN             :1;      ///<BIT [10] PCIE_CAP_LTR_EN
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] Reserved
    } b;
} PciePfX2DeviceControl2DeviceStatus2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MFTLP_POINTER               :7;      ///<BIT [6:0] MFTLP_POINTER
        uint32_t MFTLP_STATUS                :1;      ///<BIT [7] MFTLP_STATUS
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2SdStatusL3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t I2C0_TX_TL                  :8;      ///<BIT [7:0] I2C0_TX_TL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} I2cTransmitFifoThrPort0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DBI_RO_WR_EN                :1;      ///<BIT [0] DBI_RO_WR_EN
        uint32_t DEFAULT_TARGET              :1;      ///<BIT [1] DEFAULT_TARGET
        uint32_t UR_CA_MASK_4_TRGT1          :1;      ///<BIT [2] UR_CA_MASK_4_TRGT1
        uint32_t SIMPLIFIED_REPLAY_TIMER     :1;      ///<BIT [3] SIMPLIFIED_REPLAY_TIMER
        uint32_t DISABLE_AUTO_LTR_CLR_MSG    :1;      ///<BIT [4] DISABLE_AUTO_LTR_CLR_MSG
        uint32_t ARI_DEVICE_NUMBER           :1;      ///<BIT [5] ARI_DEVICE_NUMBER
        uint32_t CPLQ_MNG_EN                 :1;      ///<BIT [6] CPLQ_MNG_EN
        uint32_t CFG_TLP_BYPASS_EN_REG       :1;      ///<BIT [7] CFG_TLP_BYPASS_EN_REG
        uint32_t CONFIG_LIMIT_REG            :10;     ///<BIT [17:8] CONFIG_LIMIT_REG
        uint32_t TARGET_ABOVE_CONFIG_LIMIT_REG :2;      ///<BIT [19:18] TARGET_ABOVE_CONFIG_LIMIT_REG
        uint32_t P2P_TRACK_CPL_TO_REG        :1;      ///<BIT [20] P2P_TRACK_CPL_TO_REG
        uint32_t P2P_ERR_RPT_CTRL            :1;      ///<BIT [21] P2P_ERR_RPT_CTRL
        uint32_t PORT_LOGIC_WR_DISABLE       :1;      ///<BIT [22] PORT_LOGIC_WR_DISABLE
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] RSVDP_23
    } b;
} PciePfX2MiscControl1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUBSTATE_MAX                :5;      ///<BIT [4:0] SUBSTATE_MAX
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVDP_5
        uint32_t TLUNIT                      :2;      ///<BIT [9:8] TLUNIT
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] RSVDP_10
        uint32_t PAS                         :2;      ///<BIT [13:12] PAS
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVDP_14
        uint32_t XLCY0                       :8;      ///<BIT [23:16] XLCY0
        uint32_t XLCY1                       :8;      ///<BIT [31:24] XLCY1
    } b;
} PciePfX2DpaCap_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EXTENDED_CAP_ID             :16;     ///<BIT [15:0] EXTENDED_CAP_ID
        uint32_t CAP_VERSION                 :4;      ///<BIT [19:16] CAP_VERSION
        uint32_t NEXT_OFFSET                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PciePfX2SpcieCapHeader_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LWR_BASE_HW                 :14;     ///<BIT [13:0] LWR_BASE_HW
        uint32_t LWR_BASE_RW                 :18;     ///<BIT [31:14] LWR_BASE_RW
    } b;
} PcieIatuX2IatuLwrBaseAddrOffInbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DSP_TX_PRESET0              :4;      ///<BIT [3:0] DSP_TX_PRESET0
        uint32_t DSP_RX_PRESET_HINT0         :3;      ///<BIT [6:4] DSP_RX_PRESET_HINT0
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVDP_7
        uint32_t USP_TX_PRESET0              :4;      ///<BIT [11:8] USP_TX_PRESET0
        uint32_t USP_RX_PRESET_HINT0         :3;      ///<BIT [14:12] USP_RX_PRESET_HINT0
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVDP_15
        uint32_t DSP_TX_PRESET1              :4;      ///<BIT [19:16] DSP_TX_PRESET1
        uint32_t DSP_RX_PRESET_HINT1         :3;      ///<BIT [22:20] DSP_RX_PRESET_HINT1
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t USP_TX_PRESET1              :4;      ///<BIT [27:24] USP_TX_PRESET1
        uint32_t USP_RX_PRESET_HINT1         :3;      ///<BIT [30:28] USP_RX_PRESET_HINT1
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVDP_31
    } b;
} PciePfX2SpcieCapOff0ch_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSG_CODE                    :8;      ///<BIT [7:0] MSG_CODE
        uint32_t TAG                         :8;      ///<BIT [15:8] TAG
        uint32_t TAG_SUBSTITUTE_EN           :1;      ///<BIT [16] TAG_SUBSTITUTE_EN
        uint32_t MSB2BITS_TAG                :2;      ///<BIT [18:17] MSB2BITS_TAG
        uint32_t FUNC_BYPASS                 :1;      ///<BIT [19] FUNC_BYPASS
        uint32_t SNP                         :1;      ///<BIT [20] SNP
        uint32_t TLP_HEADER_FIELDS_BYPASS    :1;      ///<BIT [21] TLP_HEADER_FIELDS_BYPASS
        uint32_t INHIBIT_PAYLOAD             :1;      ///<BIT [22] INHIBIT_PAYLOAD
        uint32_t HEADER_SUBSTITUTE_EN        :1;      ///<BIT [23] HEADER_SUBSTITUTE_EN
        uint32_t RSVD_24_27                  :4;      ///<BIT [27:24] Reserved
        uint32_t CFG_SHIFT_MODE              :1;      ///<BIT [28] CFG_SHIFT_MODE
        uint32_t INVERT_MODE                 :1;      ///<BIT [29] INVERT_MODE
        uint32_t RSVD_30                     :1;      ///<BIT [30] Reserved
        uint32_t REGION_EN                   :1;      ///<BIT [31] REGION_EN
    } b;
} PcieIatuX2IatuRegionCtrl2OffOutbound0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REVISION_ID                 :8;      ///<BIT [7:0] REVISION_ID
        uint32_t PROGRAM_INTERFACE           :8;      ///<BIT [15:8] PROGRAM_INTERFACE
        uint32_t SUBCLASS_CODE               :8;      ///<BIT [23:16] SUBCLASS_CODE
        uint32_t BASE_CLASS_CODE             :8;      ///<BIT [31:24] BASE_CLASS_CODE
    } b;
} PciePfX2ClassCodeRevisionId_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIRST_DWORD_FIRST_BYTE      :8;      ///<BIT [7:0] FIRST_DWORD_FIRST_BYTE
        uint32_t FIRST_DWORD_SECOND_BYTE     :8;      ///<BIT [15:8] FIRST_DWORD_SECOND_BYTE
        uint32_t FIRST_DWORD_THIRD_BYTE      :8;      ///<BIT [23:16] FIRST_DWORD_THIRD_BYTE
        uint32_t FIRST_DWORD_FOURTH_BYTE     :8;      ///<BIT [31:24] FIRST_DWORD_FOURTH_BYTE
    } b;
} PciePfX2HdrLog0Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCE_REMOTE_TX_PRE_CURSOR  :6;      ///<BIT [5:0] FORCE_REMOTE_TX_PRE_CURSOR
        uint32_t FORCE_REMOTE_TX_CURSOR      :6;      ///<BIT [11:6] FORCE_REMOTE_TX_CURSOR
        uint32_t FORCE_REMOTE_TX_POST_CURSOR :6;      ///<BIT [17:12] FORCE_REMOTE_TX_POST_CURSOR
        uint32_t RSVD_18_27                  :10;     ///<BIT [27:18] RSVDP_18
        uint32_t FORCE_REMOTE_TX_COEF_ENABLE :1;      ///<BIT [28] FORCE_REMOTE_TX_COEF_ENABLE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVDP_29
    } b;
} PciePfX2SdEqControl3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t W0_USER                     :3;      ///<BIT [2:0] W0_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t W1_USER                     :3;      ///<BIT [6:4] W1_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t W2_USER                     :3;      ///<BIT [10:8] W2_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t W3_USER                     :3;      ///<BIT [14:12] W3_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t W4_USER                     :3;      ///<BIT [18:16] W4_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t W5_USER                     :3;      ///<BIT [22:20] W5_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t W6_USER                     :3;      ///<BIT [26:24] W6_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t W7_USER                     :3;      ///<BIT [30:28] W7_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} WdtX32IntrW7w0User_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUBSYS_VENDOR_ID            :16;     ///<BIT [15:0] SUBSYS_VENDOR_ID
        uint32_t SUBSYS_DEV_ID               :16;     ///<BIT [31:16] SUBSYS_DEV_ID
    } b;
} PciePfX2SubsystemIdSubsystemVendorId_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_MSI_CAP_ID              :8;      ///<BIT [7:0] PCI_MSI_CAP_ID
        uint32_t PCI_MSI_CAP_NEXT_OFFSET     :8;      ///<BIT [15:8] PCI_MSI_CAP_NEXT_OFFSET
        uint32_t PCI_MSI_ENABLE              :1;      ///<BIT [16] PCI_MSI_ENABLE
        uint32_t PCI_MSI_MULTIPLE_MSG_CAP    :3;      ///<BIT [19:17] PCI_MSI_MULTIPLE_MSG_CAP
        uint32_t PCI_MSI_MULTIPLE_MSG_EN     :3;      ///<BIT [22:20] PCI_MSI_MULTIPLE_MSG_EN
        uint32_t PCI_MSI_64_BIT_ADDR_CAP     :1;      ///<BIT [23] PCI_MSI_64_BIT_ADDR_CAP
        uint32_t PCI_PVM_SUPPORT             :1;      ///<BIT [24] PCI_PVM_SUPPORT
        uint32_t PCI_MSI_EXT_DATA_CAP        :1;      ///<BIT [25] PCI_MSI_EXT_DATA_CAP
        uint32_t PCI_MSI_EXT_DATA_EN         :1;      ///<BIT [26] PCI_MSI_EXT_DATA_EN
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVDP_27
    } b;
} PciePfX2PciMsiCapIdNextCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APP_DRS_READY               :1;      ///<BIT [0] APP_DRS_READY
        uint32_t APP_PF_FRS_READY            :1;      ///<BIT [1] APP_PF_FRS_READY
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] reserved
    } b;
} PcieX2AssistPcieCoreDrsFrsReady_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WDT_INT                     :1;      ///<BIT [0] WDT_INT
        uint32_t WDT_FINT                    :1;      ///<BIT [1] WDT_FINT
        uint32_t WDT_TMO_RST                 :1;      ///<BIT [2] WDT_TMO_RST
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} WdtX32Intrs_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RX_ERR_MASK                 :1;      ///<BIT [0] RX_ERR_MASK
        uint32_t RSVD_1_5                    :5;      ///<BIT [5:1] RSVDP_1
        uint32_t BAD_TLP_MASK                :1;      ///<BIT [6] BAD_TLP_MASK
        uint32_t BAD_DLLP_MASK               :1;      ///<BIT [7] BAD_DLLP_MASK
        uint32_t REPLAY_NO_ROLEOVER_MASK     :1;      ///<BIT [8] REPLAY_NO_ROLEOVER_MASK
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] RSVDP_9
        uint32_t RPL_TIMER_TIMEOUT_MASK      :1;      ///<BIT [12] RPL_TIMER_TIMEOUT_MASK
        uint32_t ADVISORY_NON_FATAL_ERR_MASK :1;      ///<BIT [13] ADVISORY_NON_FATAL_ERR_MASK
        uint32_t CORRECTED_INT_ERR_MASK      :1;      ///<BIT [14] CORRECTED_INT_ERR_MASK
        uint32_t HEADER_LOG_OVERFLOW_MASK    :1;      ///<BIT [15] HEADER_LOG_OVERFLOW_MASK
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVDP_16
    } b;
} PciePfX2CorrErrMaskOff_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_REMOTE_PRE_CURSOR        :6;      ///<BIT [5:0] EQ_REMOTE_PRE_CURSOR
        uint32_t EQ_REMOTE_CURSOR            :6;      ///<BIT [11:6] EQ_REMOTE_CURSOR
        uint32_t EQ_REMOTE_POST_CURSOR       :6;      ///<BIT [17:12] EQ_REMOTE_POST_CURSOR
        uint32_t EQ_REMOTE_LF                :6;      ///<BIT [23:18] EQ_REMOTE_LF
        uint32_t EQ_REMOTE_FS                :6;      ///<BIT [29:24] EQ_REMOTE_FS
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVDP_30
    } b;
} PciePfX2SdEqStatus3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R0_INTR_ID                  :8;      ///<BIT [7:0] R0_INTR_ID
        uint32_t R1_INTR_ID                  :8;      ///<BIT [15:8] R1_INTR_ID
        uint32_t R2_INTR_ID                  :8;      ///<BIT [23:16] R2_INTR_ID
        uint32_t R3_INTR_ID                  :8;      ///<BIT [31:24] R3_INTR_ID
    } b;
} WdtX32IntrR3r0Id_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PERFORM_EQ                  :1;      ///<BIT [0] PERFORM_EQ
        uint32_t EQ_REQ_INT_EN               :1;      ///<BIT [1] EQ_REQ_INT_EN
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVDP_2
    } b;
} PciePfX2LinkControl3_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FRAMING_ERR_PTR             :7;      ///<BIT [6:0] FRAMING_ERR_PTR
        uint32_t FRAMING_ERR                 :1;      ///<BIT [7] FRAMING_ERR
        uint32_t PIPE_POWER_DOWN             :3;      ///<BIT [10:8] PIPE_POWER_DOWN
        uint32_t RSVD_11_14                  :4;      ///<BIT [14:11] RSVDP_11
        uint32_t LANE_REVERSAL               :1;      ///<BIT [15] LANE_REVERSAL
        uint32_t LTSSM_VARIABLE              :16;     ///<BIT [31:16] LTSSM_VARIABLE
    } b;
} PciePfX2SdStatusL1ltssm_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R0_USER                     :3;      ///<BIT [2:0] R0_USER
        uint32_t RSVD_3                      :1;      ///<BIT [3] Reserved
        uint32_t R1_USER                     :3;      ///<BIT [6:4] R1_USER
        uint32_t RSVD_7                      :1;      ///<BIT [7] Reserved
        uint32_t R2_USER                     :3;      ///<BIT [10:8] R2_USER
        uint32_t RSVD_11                     :1;      ///<BIT [11] Reserved
        uint32_t R3_USER                     :3;      ///<BIT [14:12] R3_USER
        uint32_t RSVD_15                     :1;      ///<BIT [15] Reserved
        uint32_t R4_USER                     :3;      ///<BIT [18:16] R4_USER
        uint32_t RSVD_19                     :1;      ///<BIT [19] Reserved
        uint32_t R5_USER                     :3;      ///<BIT [22:20] R5_USER
        uint32_t RSVD_23                     :1;      ///<BIT [23] Reserved
        uint32_t R6_USER                     :3;      ///<BIT [26:24] R6_USER
        uint32_t RSVD_27                     :1;      ///<BIT [27] Reserved
        uint32_t R7_USER                     :3;      ///<BIT [30:28] R7_USER
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved
    } b;
} WdtX32IntrR7r0User_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_CAP_MAX_LINK_SPEED     :4;      ///<BIT [3:0] PCIE_CAP_MAX_LINK_SPEED
        uint32_t PCIE_CAP_MAX_LINK_WIDTH     :6;      ///<BIT [9:4] PCIE_CAP_MAX_LINK_WIDTH
        uint32_t PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT :2;      ///<BIT [11:10] PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT
        uint32_t SHADOW_PCIE_CAP_L0S_EXIT_LATENCY :3;      ///<BIT [14:12] SHADOW_PCIE_CAP_L0S_EXIT_LATENCY
        uint32_t SHADOW_PCIE_CAP_L1_EXIT_LATENCY :3;      ///<BIT [17:15] SHADOW_PCIE_CAP_L1_EXIT_LATENCY
        uint32_t PCIE_CAP_CLOCK_POWER_MAN    :1;      ///<BIT [18] PCIE_CAP_CLOCK_POWER_MAN
        uint32_t PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP :1;      ///<BIT [19] PCIE_CAP_SURPRISE_DOWN_ERR_REP_CAP
        uint32_t PCIE_CAP_DLL_ACTIVE_REP_CAP :1;      ///<BIT [20] PCIE_CAP_DLL_ACTIVE_REP_CAP
        uint32_t PCIE_CAP_LINK_BW_NOT_CAP    :1;      ///<BIT [21] PCIE_CAP_LINK_BW_NOT_CAP
        uint32_t PCIE_CAP_ASPM_OPT_COMPLIANCE :1;      ///<BIT [22] PCIE_CAP_ASPM_OPT_COMPLIANCE
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVDP_23
        uint32_t PCIE_CAP_PORT_NUM           :8;      ///<BIT [31:24] PCIE_CAP_PORT_NUM
    } b;
} PciePfMaskX2ShadowLinkCapabilities_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCE_DETECT_LANE           :16;     ///<BIT [15:0] FORCE_DETECT_LANE
        uint32_t FORCE_DETECT_LANE_EN        :1;      ///<BIT [16] FORCE_DETECT_LANE_EN
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] RSVDP_17
        uint32_t TX_EIOS_NUM                 :2;      ///<BIT [21:20] TX_EIOS_NUM
        uint32_t LOW_POWER_INTERVAL          :2;      ///<BIT [23:22] LOW_POWER_INTERVAL
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVDP_24
    } b;
} PciePfX2SdControl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRR_WEIGHT_VC_0             :8;      ///<BIT [7:0] WRR_WEIGHT_VC_0
        uint32_t WRR_WEIGHT_VC_1             :8;      ///<BIT [15:8] WRR_WEIGHT_VC_1
        uint32_t WRR_WEIGHT_VC_2             :8;      ///<BIT [23:16] WRR_WEIGHT_VC_2
        uint32_t WRR_WEIGHT_VC_3             :8;      ///<BIT [31:24] WRR_WEIGHT_VC_3
    } b;
} PciePfX2VcTxArbi1Off_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] reserved
        uint32_t CFG_PBUS_NUM                :8;      ///<BIT [8:1] CFG_PBUS_NUM
        uint32_t CFG_PBUS_DEV_NUM            :5;      ///<BIT [13:9] CFG_PBUS_DEV_NUM
        uint32_t CFG_OBFF_EN                 :2;      ///<BIT [15:14] CFG_OBFF_EN
        uint32_t CFG_NUM_VF                  :16;     ///<BIT [31:16] CFG_NUM_VF
    } b;
} PcieX2AssistPcieCoreGeneralCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TX_MOD_TS_USAGE_MODE        :3;      ///<BIT [2:0] TX_MOD_TS_USAGE_MODE
        uint32_t TX_MOD_TS_INFO1             :13;     ///<BIT [15:3] TX_MOD_TS_INFO1
        uint32_t TX_MOD_TS_VENDER_ID         :16;     ///<BIT [31:16] TX_MOD_TS_VENDER_ID
    } b;
} PciePfX2Pl32gTxModTsData1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CII_REG_CONTROL             :8;      ///<BIT [7:0] CII_REG_CONTROL
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} PcieX2AssistCiiRegisterControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_SEQUENCE                 :1;      ///<BIT [0] EQ_SEQUENCE
        uint32_t EQ_CONVERGENCE_INFO         :2;      ///<BIT [2:1] EQ_CONVERGENCE_INFO
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVDP_3
        uint32_t EQ_RULEA_VIOLATION          :1;      ///<BIT [4] EQ_RULEA_VIOLATION
        uint32_t EQ_RULEB_VIOLATION          :1;      ///<BIT [5] EQ_RULEB_VIOLATION
        uint32_t EQ_RULEC_VIOLATION          :1;      ///<BIT [6] EQ_RULEC_VIOLATION
        uint32_t EQ_REJECT_EVENT             :1;      ///<BIT [7] EQ_REJECT_EVENT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVDP_8
    } b;
} PciePfX2SdEqStatus1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WDT_INT_DIS                 :1;      ///<BIT [0] WDT_INT_DIS
        uint32_t FW_TMO_TEST                 :1;      ///<BIT [1] FW_TMO_TEST
        uint32_t FW_INT_RST                  :1;      ///<BIT [2] FW_INT_RST
        uint32_t WDT_SRST                    :1;      ///<BIT [3] WDT_SRST
        uint32_t INTR_STATUS_CLR             :1;      ///<BIT [4] INTR_STATUS_CLR
        uint32_t WDT_HOLD_DIS                :1;      ///<BIT [5] WDT_HOLD_DIS
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] Reserved
    } b;
} WdtX32WdtControl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EQ_16G_CPL                  :1;      ///<BIT [0] EQ_16G_CPL
        uint32_t EQ_16G_CPL_P1               :1;      ///<BIT [1] EQ_16G_CPL_P1
        uint32_t EQ_16G_CPL_P2               :1;      ///<BIT [2] EQ_16G_CPL_P2
        uint32_t EQ_16G_CPL_P3               :1;      ///<BIT [3] EQ_16G_CPL_P3
        uint32_t LINK_EQ_16G_REQ             :1;      ///<BIT [4] LINK_EQ_16G_REQ
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVDP_5
    } b;
} PciePfX2Pl16gStatus_t;
