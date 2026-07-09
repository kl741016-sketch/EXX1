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
//NVME_CSRM Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} RcaFifo0Status_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CdaFifo0Status_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} MrdFifo0Status_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CcFifo0Status_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} WcaFifo0Status_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARBMODE                     :2;      ///<BIT [1:0] ArbMode
        uint32_t RMTMODE                     :2;      ///<BIT [3:2] RmtMode
        uint32_t DISABLE_DUALCHIP            :1;      ///<BIT [4] Disable_DualChip
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVD0
        uint32_t FIFO_RELAY_TIMER            :8;      ///<BIT [15:8] FIFO_RELAY_TIMER
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD1
    } b;
} CsrmCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_FORCEREADPERR            :2;      ///<BIT [1:0] HM_ForceReadPerr
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD3
        uint32_t HM_IGNORREADPERR            :1;      ///<BIT [4] HM_IgnorReadPerr
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] RSVD2
        uint32_t FM_FORCEREADPERR            :2;      ///<BIT [17:16] FM_ForceReadPerr
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD1
        uint32_t FM_IGNORREADPERR            :1;      ///<BIT [20] FM_IgnorReadPerr
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] RSVD0
    } b;
} CsrmCtrl_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_ZERORIZESTART            :1;      ///<BIT [0] HM_ZerorizeStart
        uint32_t FM_ZERORIZESTART            :1;      ///<BIT [1] FM_ZerorizeStart
        uint32_t FF_INIT_ST                  :1;      ///<BIT [2] FF_Init_ST
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD0
    } b;
} CsrmCmd_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_ZERORIZEDONE             :1;      ///<BIT [0] HM_ZerorizeDone
        uint32_t FM_ZERORIZEDONE             :1;      ///<BIT [1] FM_ZerorizeDone
        uint32_t FF_INITDONE                 :1;      ///<BIT [2] FF_InitDone
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] RSVD2
        uint32_t APBACCSTATE                 :3;      ///<BIT [18:16] ApbAccState
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] RSVD1
        uint32_t AHBACCSTATE                 :4;      ///<BIT [27:24] AhbAccState
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD0
    } b;
} CsrmEngStatus_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DTD_FF0_RD_SEL              :1;      ///<BIT [0] DTD_FF0_RD_SEL
        uint32_t CC_FF0_RD_SEL               :1;      ///<BIT [1] CC_FF0_RD_SEL
        uint32_t MRD_FF0_RD_SEL              :1;      ///<BIT [2] MRD_FF0_RD_SEL
        uint32_t FW_ACMD_FF_RD_SEL           :1;      ///<BIT [3] FW_ACMD_FF_RD_SEL
        uint32_t FW_IOCMD_FF_RD_SEL          :1;      ///<BIT [4] FW_IOCMD_FF_RD_SEL
        uint32_t RSVD_5_15                   :11;     ///<BIT [15:5] RSVD1
        uint32_t RCA_FF0_WR_SEL              :1;      ///<BIT [16] RCA_FF0_WR_SEL
        uint32_t WCA_FF0_WR_SEL              :1;      ///<BIT [17] WCA_FF0_WR_SEL
        uint32_t FW_MR_FF_WR_SEL             :1;      ///<BIT [18] FW_MR_FF_WR_SEL
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RSVD0
    } b;
} CsrmFifoRdwrSourceSel_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACMD0_ECOUNTER              :4;      ///<BIT [3:0] Acmd0_ECounter
        uint32_t ACMD1_ECOUNTER              :4;      ///<BIT [7:4] Acmd1_ECounter
        uint32_t IOCMD0_ECOUNTER             :6;      ///<BIT [13:8] Iocmd0_ECounter
        uint32_t IOCMD1_ECOUNTER             :6;      ///<BIT [19:14] Iocmd1_ECounter
        uint32_t MR0_ECOUNTER                :5;      ///<BIT [24:20] MR0_ECounter
        uint32_t MR1_ECOUNTER                :5;      ///<BIT [29:25] MR1_ECounter
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVD1
    } b;
} CsrmFifoEntryCount_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACMD0_SCOUNTER              :4;      ///<BIT [3:0] Acmd0_SCounter
        uint32_t ACMD1_SCOUNTER              :4;      ///<BIT [7:4] Acmd1_SCounter
        uint32_t IOCMD0_SCOUNTER             :6;      ///<BIT [13:8] Iocmd0_SCounter
        uint32_t IOCMD1_SCOUNTER             :6;      ///<BIT [19:14] Iocmd1_SCounter
        uint32_t MR0_SCOUNTER                :5;      ///<BIT [24:20] MR0_SCounter
        uint32_t MR1_SCOUNTER                :5;      ///<BIT [29:25] MR1_SCounter
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] RSVD1
    } b;
} CsrmFifoSpaceCount_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRY_SIZE                  :6;      ///<BIT [5:0] Entry_size
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD
    } b;
} CsrmIoCommandFifoEntrySize_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_LOCK                     :1;      ///<BIT [0] HM_Lock
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] RSVD1
        uint32_t FM_LOCK                     :1;      ///<BIT [16] FM_Lock
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD0
    } b;
} CsrmAccCtrl_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_ERRADDR                  :16;     ///<BIT [15:0] HM_ErrAddr
        uint32_t FM_ERRADDR                  :16;     ///<BIT [31:16] FM_ErrAddr
    } b;
} CsrmAccStatus0_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HM_ERRSTATUS                :2;      ///<BIT [1:0] HM_ErrStatus
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] RSVD1
        uint32_t FM_ERRSTATUS                :2;      ///<BIT [17:16] FM_ErrStatus
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVD0
    } b;
} CsrmAccStatus1_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_SIZE                    :6;      ///<BIT [5:0] Cnt_size
        uint32_t ENTRY_SIZE                  :6;      ///<BIT [11:6] Entry_size
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} CsrmFifoRelayCountEntrySize_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PARITY                      :7;      ///<BIT [6:0] Parity
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} CsrmAccHmStatusPar_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PARITY                      :7;      ///<BIT [6:0] Parity
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} CsrmAccFmStatusPar_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT0                     :2;      ///<BIT [1:0] Select0
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVD0
        uint32_t SELECT1                     :2;      ///<BIT [9:8] Select1
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t SELECT2                     :2;      ///<BIT [17:16] Select2
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] RSVD2
        uint32_t SELECT3                     :2;      ///<BIT [25:24] Select3
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD3
    } b;
} CsrmMonSel_t;

/// @brief 0xFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} DtdFifo0Status_t;

/// @brief 0x314
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNT                       :6;      ///<BIT [5:0] Count
        uint32_t EMPTY                       :1;      ///<BIT [6] Empty
        uint32_t FULL                        :1;      ///<BIT [7] Full
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} BadStatusFifo0Status_t;

typedef struct
{
    CsrmCfg_t csrmCfg;                                                      // 0x0 : CSRM_CFG / CSRM_CFG
    CsrmCtrl_t csrmCtrl;                                                    // 0x4 : CSRM_CTRL / CSRM_CTRL
    CsrmCmd_t csrmCmd;                                                      // 0x8 : CSRM_CMD / CSRM_CMD
    CsrmEngStatus_t csrmEngStatus;                                          // 0xC : CSRM_ENG_STATUS / CSRM_ENG_STATUS
    CsrmFifoRdwrSourceSel_t csrmFifoRdwrSourceSel;                          // 0x10 : CSRM_FIFO_CTRL / CSRM FIFO RD/WR SOURCE SEL
    uint8_t rsvd14[64];                                                     // 0x14 : rsvd_14 / rsvd_14
    CsrmFifoEntryCount_t csrmFifoEntryCount;                                // 0x54 : CSRM_FIFO_ECNT / CSRM_FIFO ENTRY Count
    CsrmFifoSpaceCount_t csrmFifoSpaceCount;                                // 0x58 : CSRM_FIFO_SCNT / CSRM_FIFO SPACE Count
    CsrmIoCommandFifoEntrySize_t csrmIoCommandFifoEntrySize;                // 0x5C : CSRM_IOCMD_FF_ENTRY_SIZE / CSRM IO Command FIFO Entry Size
    CsrmAccCtrl_t csrmAccCtrl;                                              // 0x60 : CSRM_ACC_CTRL / CSRM_ACC_CTRL
    CsrmAccStatus0_t csrmAccStatus0;                                        // 0x64 : CSRM_ACC_STATUS0 / CSRM_ACC_STATUS0
    CsrmAccStatus1_t csrmAccStatus1;                                        // 0x68 : CSRM_ACC_STATUS1 / CSRM_ACC_STATUS1
    CsrmFifoRelayCountEntrySize_t csrmFifoRelayCountEntrySize;              // 0x6C : CSRM_FF_RELAY_SIZE / CSRM FIFO Relay Count Entry Size
    CsrmAccHmStatusPar_t csrmAccHmStatusPar;                                // 0x70 : CSRM_ACC_HM_STATUS_PAR / CSRM_ACC_HM_STATUS_PAR
    uint32_t csrmAccHmStatusDw0;                                            // 0x74 : CSRM_ACC_HM_STATUS_DW0 / CSRM_ACC_HM_STATUS_DW0
    uint32_t csrmFifoRelayLocalBaseAddressAddr;                             // 0x78 : CSRM_FF_RELAY_LOC_BADDR / CSRM FIFO Relay local base address
    uint32_t csrmFifoRelayRemoteBaseAddressAddr;                            // 0x7C : CSRM_FF_RELAY_RMT_BADDR / CSRM FIFO Relay remote base address
    CsrmAccFmStatusPar_t csrmAccFmStatusPar;                                // 0x80 : CSRM_ACC_FM_STATUS_PAR / CSRM_ACC_FM_STATUS_PAR
    uint32_t csrmAccFmStatusDw0;                                            // 0x84 : CSRM_ACC_FM_STATUS_DW0 / CSRM_ACC_FM_STATUS_DW0
    uint8_t rsvd88[4];                                                      // 0x88 : rsvd_88 / rsvd_88
    CsrmMonSel_t csrmMonSel;                                                // 0x8C : CSRM_MON_SEL / CSRM_MON_SEL
    uint32_t csrmHmIndAccAddrAddr;                                          // 0x90 : CSRM_HM_IND_ACC_ADDR / CSRM_HM_IND_ACC_ADDR
    uint32_t csrmHmIndAccData;                                              // 0x94 : CSRM_HM_IND_ACC_DATA / CSRM_HM_IND_ACC_DATA
    uint32_t csrmHmIndAccMask;                                              // 0x98 : CSRM_HM_IND_ACC_MASK / CSRM_HM_IND_ACC_MASK
    uint8_t rsvd9c[4];                                                      // 0x9C : rsvd_9c / rsvd_9c
    uint32_t csrmFmIndAccAddrAddr;                                          // 0xA0 : CSRM_FM_IND_ACC_ADDR / CSRM_FM_IND_ACC_ADDR
    uint32_t csrmFmIndAccData;                                              // 0xA4 : CSRM_FM_IND_ACC_DATA / CSRM_FM_IND_ACC_DATA
    uint32_t rcaFifo0WriteData;                                             // 0xA8 : RCA_FF0_WDATA / RCA FIFO0 WRITE DATA
    RcaFifo0Status_t rcaFifo0Status;                                        // 0xAC : RCA_FF0_STATUS / RCA FIFO0 STATUS
    uint32_t rcaFifo1WriteData;                                             // 0xB0 : RCA_FF1_WDATA / RCA FIFO1 WRITE DATA
    RcaFifo0Status_t rcaFifo1Status;                                        // 0xB4 : RCA_FF1_STATUS / RCA FIFO1 STATUS
    uint32_t wcaFifo0WriteData;                                             // 0xB8 : WCA_FF0_WDATA / WCA FIFO0 WRITE DATA
    WcaFifo0Status_t wcaFifo0Status;                                        // 0xBC : WCA_FF0_STATUS / WCA FIFO0 STATUS
    uint32_t wcaFifo1WriteData;                                             // 0xC0 : WCA_FF1_WDATA / WCA FIFO1 WRITE DATA
    WcaFifo0Status_t wcaFifo1Status;                                        // 0xC4 : WCA_FF1_STATUS / WCA FIFO1 STATUS
    uint32_t cdaFifo0WriteData;                                             // 0xC8 : CDA_FF0_WDATA / CDA FIFO0 WRITE DATA
    CdaFifo0Status_t cdaFifo0Status;                                        // 0xCC : CDA_FF0_STATUS / CDA FIFO0 STATUS
    uint32_t cdaFifo1WriteData;                                             // 0xD0 : CDA_FF1_WDATA / CDA FIFO1 WRITE DATA
    CdaFifo0Status_t cdaFifo1Status;                                        // 0xD4 : CDA_FF1_STATUS / CDA FIFO1 STATUS
    uint32_t mrdFifo0ReadData;                                              // 0xD8 : MRD_FF0_RDATA / MRD FIFO0 READ DATA
    MrdFifo0Status_t mrdFifo0Status;                                        // 0xDC : MRD_FF0_STATUS / MRD FIFO0 STATUS
    uint32_t mrdFifo1ReadData;                                              // 0xE0 : MRD_FF1_RDATA / MRD FIFO1 READ DATA
    MrdFifo0Status_t mrdFifo1Status;                                        // 0xE4 : MRD_FF1_STATUS / MRD FIFO1 STATUS
    uint32_t ccFifo0ReadData;                                               // 0xE8 : CC_FF0_RDATA / CC FIFO0 READ DATA
    CcFifo0Status_t ccFifo0Status;                                          // 0xEC : CC_FF0_STATUS / CC FIFO0 STATUS
    uint32_t ccFifo1ReadData;                                               // 0xF0 : CC_FF1_RDATA / CC FIFO1 READ DATA
    CcFifo0Status_t ccFifo1Status;                                          // 0xF4 : CC_FF1_STATUS / CC FIFO1 STATUS
    uint32_t dtdFifo0ReadData;                                              // 0xF8 : DTD_FF0_RDATA / DTD FIFO0 READ DATA
    DtdFifo0Status_t dtdFifo0Status;                                        // 0xFC : DTD_FF0_STATUS / DTD FIFO0 STATUS
    uint8_t rsvd100[528];                                                   // 0x100 : rsvd_100 / rsvd_100
    uint32_t badStatusFifo0ReadData;                                        // 0x310 : BS_FF0_RDATA / Bad Status FIFO0 READ DATA
    BadStatusFifo0Status_t badStatusFifo0Status;                            // 0x314 : BS_FF0_STATUS / Bad Status FIFO0 STATUS
} NvmeCsrm_t;

COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmCtrl)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmCmd)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmEngStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoRdwrSourceSel)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoEntryCount)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoSpaceCount)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmIoCommandFifoEntrySize)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccCtrl)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccStatus0)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccStatus1)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoRelayCountEntrySize)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccHmStatusPar)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccHmStatusDw0)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoRelayLocalBaseAddressAddr)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFifoRelayRemoteBaseAddressAddr)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccFmStatusPar)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmAccFmStatusDw0)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmMonSel)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmHmIndAccAddrAddr)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmHmIndAccData)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmHmIndAccMask)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFmIndAccAddrAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,csrmFmIndAccData)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,rcaFifo0WriteData)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,rcaFifo1WriteData)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,wcaFifo0WriteData)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,wcaFifo1WriteData)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,cdaFifo0WriteData)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,cdaFifo1WriteData)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,mrdFifo0ReadData)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,mrdFifo1ReadData)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,ccFifo0ReadData)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,ccFifo1ReadData)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,dtdFifo0ReadData)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,dtdFifo0Status)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,badStatusFifo0ReadData)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCsrm_t,badStatusFifo0Status)==0x314,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeCsrm_t rNvmeCsrm; ///< 0x15017000
extern volatile NvmeCsrm_t rNvmeCsrmFpp; ///< 0xF5017000
