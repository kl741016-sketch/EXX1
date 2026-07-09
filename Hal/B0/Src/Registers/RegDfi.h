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
//! @brief dfi_registers Registers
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
        uint32_t DATA_DLY                    :6;      ///<BIT [5:0] DATA_DLY
        uint32_t DATA_DLY_DIS                :1;      ///<BIT [6] DATA_DLY_DIS
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] rsvd_7_15
        uint32_t DATA_DLY_NB                 :6;      ///<BIT [21:16] DATA_DLY_NB
        uint32_t DATA_DLY_DIS_NB             :1;      ///<BIT [22] DATA_DLY_DIS_NB
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} DphyData0DlyCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CA0_MARGIN                  :6;      ///<BIT [5:0] CA0_MARGIN
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t CA1_MARGIN                  :6;      ///<BIT [13:8] CA1_MARGIN
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CA2_MARGIN                  :6;      ///<BIT [21:16] CA2_MARGIN
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t CA3_MARGIN                  :6;      ///<BIT [29:24] CA3_MARGIN
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DphyCatMarg0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CA_DLY                      :7;      ///<BIT [6:0] CA_DLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t CAC_DLY                     :7;      ///<BIT [14:8] CAC_DLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t CA_DLY_NCA                  :7;      ///<BIT [22:16] CA_DLY_NCA
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t CAC_DLY_NCA                 :7;      ///<BIT [30:24] CAC_DLY_NCA
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyCa0DlyCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_PHSEL0_RANGE            :6;      ///<BIT [5:0] DLL_PHSEL0_RANGE
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t DLL_PHSEL1_RANGE            :6;      ///<BIT [13:8] DLL_PHSEL1_RANGE
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DLL_PHSEL0_RANGE_NB         :6;      ///<BIT [21:16] DLL_PHSEL0_RANGE_NB
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t DLL_PHSEL1_RANGE_NB         :6;      ///<BIT [29:24] DLL_PHSEL1_RANGE_NB
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DphyDll0Phrng_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_SEED_0                   :16;     ///<BIT [15:0] LB_SEED_0
        uint32_t LB_SEED_1                   :16;     ///<BIT [31:16] LB_SEED_1
    } b;
} DphyLbSeed0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QSG_DX_PH_DLY               :3;      ///<BIT [2:0] QSG_Dx_PH_DLY
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t QSG_DX_TAP_DLY              :7;      ///<BIT [10:4] QSG_Dx_TAP_DLY
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t QSG_DX_PH_DLY_NB            :3;      ///<BIT [18:16] QSG_Dx_PH_DLY_NB
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t QSG_DX_TAP_DLY_NB           :7;      ///<BIT [26:20] QSG_Dx_TAP_DLY_NB
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} DphyQsgD0Ctrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t DFC_ADDR0                   :8;      ///<BIT [9:2] DFC_ADDR0
        uint32_t RSVD_10_17                  :8;      ///<BIT [17:10] rsvd_10_17
        uint32_t DFC_ADDR1                   :8;      ///<BIT [25:18] DFC_ADDR1
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] rsvd_26_31
    } b;
} DphyDfcAddrReg0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QSG_DX_OUTN                 :4;      ///<BIT [3:0] QSG_Dx_OUTN
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t QSG_DX_OUTP                 :4;      ///<BIT [11:8] QSG_Dx_OUTP
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t QSG_DX_OUTN_NB              :4;      ///<BIT [19:16] QSG_Dx_OUTN_NB
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] rsvd_20_23
        uint32_t QSG_DX_OUTP_NB              :4;      ///<BIT [27:24] QSG_Dx_OUTP_NB
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} DphyQsgD0Out_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QS_DLY                      :7;      ///<BIT [6:0] QS_DLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t QSC_DLY                     :7;      ///<BIT [14:8] QSC_DLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t QS_DLY_NB                   :7;      ///<BIT [22:16] QS_DLY_NB
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t QSC_DLY_NB                  :7;      ///<BIT [30:24] QSC_DLY_NB
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyQs0DlyCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_DLY                      :7;      ///<BIT [6:0] DQ_DLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DQC_DLY                     :7;      ///<BIT [14:8] DQC_DLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DQ_DLY_NB                   :7;      ///<BIT [22:16] DQ_DLY_NB
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t DQC_DLY_NB                  :7;      ///<BIT [30:24] DQC_DLY_NB
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyDq0DlyCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CK_DLY                      :7;      ///<BIT [6:0] CK_DLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t CKC_DLY                     :7;      ///<BIT [14:8] CKC_DLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t CK_DLY_NEXT                 :7;      ///<BIT [22:16] CK_DLY_NEXT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t CKC_DLY_NEXT                :7;      ///<BIT [30:24] CKC_DLY_NEXT
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyCk0DlyCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_PHSEL0                  :6;      ///<BIT [5:0] DLL_PHSEL0
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t DLL_PHSEL1                  :6;      ///<BIT [13:8] DLL_PHSEL1
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DLL_PHSEL0_NB               :6;      ///<BIT [21:16] DLL_PHSEL0_NB
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t DLL_PHSEL1_NB               :6;      ///<BIT [29:24] DLL_PHSEL1_NB
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DphyDll0Ctrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_STAT0                    :16;     ///<BIT [15:0] DQ_STAT0
        uint32_t DQ_STAT1                    :16;     ///<BIT [31:16] DQ_STAT1
    } b;
} DphyCatStat0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BYTE5_PATTERN_C_LPDDR4      :9;      ///<BIT [8:0] BYTE5_PATTERN_C_LPDDR4
        uint32_t RSVD_9_15                   :7;      ///<BIT [15:9] rsvd_9_15
        uint32_t BYTE5_PATTERN_D_LPDDR4      :9;      ///<BIT [24:16] BYTE5_PATTERN_D_LPDDR4
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] rsvd_25_31
    } b;
} DphyDfiCtrl100_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ0D_WDQDLY                 :7;      ///<BIT [6:0] DQ0D_WDQDLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DQ0C_WDQDLY                 :7;      ///<BIT [14:8] DQ0C_WDQDLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DQ1D_WDQDLY                 :7;      ///<BIT [22:16] DQ1D_WDQDLY
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t DQ1C_WDQDLY                 :7;      ///<BIT [30:24] DQ1C_WDQDLY
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyDqnWdq0Dly_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_MINOR_ID                :4;      ///<BIT [3:0] DFI_MINOR_ID
        uint32_t DFI_MAJOR_ID                :8;      ///<BIT [11:4] DFI_MAJOR_ID
        uint32_t DFI_ARCH_ID                 :4;      ///<BIT [15:12] DFI_ARCH_ID
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DphyId_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WL_DQS_PULSE                :1;      ///<BIT [0] WL_DQS_PULSE
        uint32_t CA_TRAIN_PULSE              :1;      ///<BIT [1] CA_TRAIN_PULSE
        uint32_t CA_STROBE_PULSE             :1;      ///<BIT [2] CA_STROBE_PULSE
        uint32_t RSVD_3_5                    :3;      ///<BIT [5:3] rsvd_3_5
        uint32_t DFI_INIT_ST_FC              :1;      ///<BIT [6] DFI_INIT_ST_FC
        uint32_t DFI_INIT_ST_RST             :1;      ///<BIT [7] DFI_INIT_ST_RST
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} DphyPhyUser0_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] rsvd_0_15
        uint32_t ERR_WRLVL                   :1;      ///<BIT [16] ERR_WRLVL
        uint32_t ERR_RDLVL_GATE              :1;      ///<BIT [17] ERR_RDLVL_GATE
        uint32_t ERR_RDLVL                   :1;      ///<BIT [18] ERR_RDLVL
        uint32_t ERR_PADCAL                  :1;      ///<BIT [19] ERR_PADCAL
        uint32_t ERR_CA_TRAIN                :1;      ///<BIT [20] ERR_CA_TRAIN
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DphyFlag_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t QS_RCVTYPE                  :2;      ///<BIT [7:6] QS_RCVTYPE
        uint32_t DQ_MODE                     :1;      ///<BIT [8] DQ_MODE
        uint32_t QS_PWRDWN                   :1;      ///<BIT [9] QS_PWRDWN
        uint32_t DQ_PWRDWN                   :1;      ///<BIT [10] DQ_PWRDWN
        uint32_t DM_PWRDWN                   :1;      ///<BIT [11] DM_PWRDWN
        uint32_t DQ_RCVTYPE                  :2;      ///<BIT [13:12] DQ_RCVTYPE
        uint32_t RSVD_14                     :1;      ///<BIT [14] rsvd_14
        uint32_t DQ_FORCE_RECEN              :1;      ///<BIT [15] DQ_FORCE_RECEN
        uint32_t RSVD_16_19                  :4;      ///<BIT [19:16] rsvd_16_19
        uint32_t QSN_PU                      :1;      ///<BIT [20] QSN_PU
        uint32_t QSP_PU                      :1;      ///<BIT [21] QSP_PU
        uint32_t DQ_PU                       :1;      ///<BIT [22] DQ_PU
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t QS_VREF_SEL                 :2;      ///<BIT [25:24] QS_VREF_SEL
        uint32_t DQ_VREF_SEL                 :2;      ///<BIT [27:26] DQ_VREF_SEL
        uint32_t QSN_PD                      :1;      ///<BIT [28] QSN_PD
        uint32_t QSP_PD                      :1;      ///<BIT [29] QSP_PD
        uint32_t DQ_PD                       :1;      ///<BIT [30] DQ_PD
        uint32_t DQ_FORCE_TERM_EN            :1;      ///<BIT [31] DQ_FORCE_TERM_EN
    } b;
} DphyDqPadCtrl0_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_ZPTRM                    :4;      ///<BIT [3:0] DQ_ZPTRM
        uint32_t DQ_ZNTRM                    :4;      ///<BIT [7:4] DQ_ZNTRM
        uint32_t DQ_ZPDRV                    :4;      ///<BIT [11:8] DQ_ZPDRV
        uint32_t DQ_ZNDRV                    :4;      ///<BIT [15:12] DQ_ZNDRV
        uint32_t DQ_ZPR                      :5;      ///<BIT [20:16] DQ_ZPR
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t DQ_ZNR                      :5;      ///<BIT [28:24] DQ_ZNR
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] rsvd_29_30
        uint32_t DQ_ZD                       :1;      ///<BIT [31] DQ_ZD
    } b;
} DphyDqPadCtrl2_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QS_LOC_SEL                  :1;      ///<BIT [0] QS_LOC_SEL
        uint32_t PUN_PWRDN                   :1;      ///<BIT [1] PUN_PWRDN
        uint32_t DQ_RCV_HTTEN                :1;      ///<BIT [2] DQ_RCV_HTTEN
        uint32_t DQ_RCV_LTTEN                :1;      ///<BIT [3] DQ_RCV_LTTEN
        uint32_t DQ_RCV_NTAIL                :4;      ///<BIT [7:4] DQ_RCV_NTAIL
        uint32_t DQ_RCV_TUNE                 :3;      ///<BIT [10:8] DQ_RCV_TUNE
        uint32_t LPDDR4X_NMOS_PU             :1;      ///<BIT [11] LPDDR4X_NMOS_PU
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t DQ_ZNRU                     :5;      ///<BIT [20:16] DQ_ZNRU
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DphyDqPadCtrl4_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CK_SEL                      :1;      ///<BIT [0] CK_SEL
        uint32_t RSVD_1_7                    :7;      ///<BIT [7:1] rsvd_1_7
        uint32_t CK_PWRDWN                   :1;      ///<BIT [8] CK_PWRDWN
        uint32_t RSVD_9_13                   :5;      ///<BIT [13:9] rsvd_9_13
        uint32_t CK_RECEN                    :1;      ///<BIT [14] CK_RECEN
        uint32_t CK_FORCE_OE                 :1;      ///<BIT [15] CK_FORCE_OE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DphyCkPadCtrl0_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t CK_ZPDRV                    :4;      ///<BIT [11:8] CK_ZPDRV
        uint32_t CK_ZNDRV                    :4;      ///<BIT [15:12] CK_ZNDRV
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DphyCkPadCtrl2_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ALERTN_ZPTRM                :4;      ///<BIT [3:0] ALERTN_ZPTRM
        uint32_t ALERTN_ZNTRM                :4;      ///<BIT [7:4] ALERTN_ZNTRM
        uint32_t ALERTN_PU                   :1;      ///<BIT [8] ALERTN_PU
        uint32_t ALERTN_PD                   :1;      ///<BIT [9] ALERTN_PD
        uint32_t ALERTN_RECEN                :1;      ///<BIT [10] ALERTN_RECEN
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] rsvd_11_31
    } b;
} DphyCkPadCtrl6_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_5                    :6;      ///<BIT [5:0] rsvd_0_5
        uint32_t PHY_ADCM_RCVTYPE            :2;      ///<BIT [7:6] PHY_ADCM_RCVTYPE
        uint32_t ADCM_MODE                   :1;      ///<BIT [8] ADCM_MODE
        uint32_t ADCM_PWRDWN                 :1;      ///<BIT [9] ADCM_PWRDWN
        uint32_t ODT_PWRDWN                  :1;      ///<BIT [10] ODT_PWRDWN
        uint32_t ADCM_RECEN                  :1;      ///<BIT [11] ADCM_RECEN
        uint32_t ADCM_FORCE_OE               :1;      ///<BIT [12] ADCM_FORCE_OE
        uint32_t RESETB_OE_DIS               :1;      ///<BIT [13] RESETB_OE_DIS
        uint32_t RSVD_14_23                  :10;     ///<BIT [23:14] rsvd_14_23
        uint32_t ADCM_VREF_SEL               :2;      ///<BIT [25:24] ADCM_VREF_SEL
        uint32_t ADCM_QS_VREF_SEL            :2;      ///<BIT [27:26] ADCM_QS_VREF_SEL
        uint32_t RSVD_28                     :1;      ///<BIT [28] rsvd_28
        uint32_t ADCM_PD                     :1;      ///<BIT [29] ADCM_PD
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] rsvd_30_31
    } b;
} DphyAdcmPadCtrl0_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADCM_ZPTRM                  :4;      ///<BIT [3:0] ADCM_ZPTRM
        uint32_t ADCM_ZNTRM                  :4;      ///<BIT [7:4] ADCM_ZNTRM
        uint32_t ADCM_ZPDRV                  :4;      ///<BIT [11:8] ADCM_ZPDRV
        uint32_t ADCM_ZNDRV                  :4;      ///<BIT [15:12] ADCM_ZNDRV
        uint32_t ADCM_ZPR                    :5;      ///<BIT [20:16] ADCM_ZPR
        uint32_t RSVD_21_23                  :3;      ///<BIT [23:21] rsvd_21_23
        uint32_t ADCM_ZNR                    :5;      ///<BIT [28:24] ADCM_ZNR
        uint32_t RSVD_29_30                  :2;      ///<BIT [30:29] rsvd_29_30
        uint32_t ADCM_ZD                     :1;      ///<BIT [31] ADCM_ZD
    } b;
} DphyAdcmPadCtrl2_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_1                    :2;      ///<BIT [1:0] rsvd_0_1
        uint32_t ADCM_RCV_HTTEN              :1;      ///<BIT [2] ADCM_RCV_HTTEN
        uint32_t ADCM_RCV_LTTEN              :1;      ///<BIT [3] ADCM_RCV_LTTEN
        uint32_t ADCM_RCV_NTAIL              :4;      ///<BIT [7:4] ADCM_RCV_NTAIL
        uint32_t ADCM_RCV_TUNE               :3;      ///<BIT [10:8] ADCM_RCV_TUNE
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t ADCM_ZNRU                   :5;      ///<BIT [20:16] ADCM_ZNRU
        uint32_t RSVD_21_31                  :11;     ///<BIT [31:21] rsvd_21_31
    } b;
} DphyAdcmPadCtrl4_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESETN_DELAY                :2;      ///<BIT [1:0] RESETN_DELAY
        uint32_t ADMUX_SEL_HI                :2;      ///<BIT [3:2] ADMUX_SEL_HI
        uint32_t RSVD_4_5                    :2;      ///<BIT [5:4] rsvd_4_5
        uint32_t WRDELAY                     :2;      ///<BIT [7:6] WRDELAY
        uint32_t RDLAT                       :6;      ///<BIT [13:8] RDLAT
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t DDR_TYPE                    :4;      ///<BIT [19:16] DDR_TYPE
        uint32_t RSVD_20                     :1;      ///<BIT [20] rsvd_20
        uint32_t PHY_2TO1_ON_D1              :1;      ///<BIT [21] PHY_2TO1_ON_D1
        uint32_t OEAC_AO                     :1;      ///<BIT [22] OEAC_AO
        uint32_t DDRMODE                     :1;      ///<BIT [23] DDRMODE
        uint32_t DM_DISTRM                   :1;      ///<BIT [24] DM_DISTRM
        uint32_t DQS_OE_WIDE                 :1;      ///<BIT [25] DQS_OE_WIDE
        uint32_t ADMUX_SEL                   :2;      ///<BIT [27:26] ADMUX_SEL
        uint32_t CTRL_DELAY                  :4;      ///<BIT [31:28] CTRL_DELAY
    } b;
} DphyDfiCtrl0_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_RECEN_DLY                :2;      ///<BIT [1:0] DQ_RECEN_DLY
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t DQ_RECEN_LEN                :3;      ///<BIT [6:4] DQ_RECEN_LEN
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t RDRST_DLY                   :2;      ///<BIT [9:8] RDRST_DLY
        uint32_t RDRST_MODE                  :1;      ///<BIT [10] RDRST_MODE
        uint32_t DQ_RECEN_TGL_MODE           :1;      ///<BIT [11] DQ_RECEN_TGL_MODE
        uint32_t DFI_READ_ROTATION           :1;      ///<BIT [12] DFI_READ_ROTATION
        uint32_t EN_RDQ_SEL_U                :1;      ///<BIT [13] EN_RDQ_SEL_U
        uint32_t POD_READ_MODE               :1;      ///<BIT [14] POD_READ_MODE
        uint32_t DDR4_NO_TERM                :1;      ///<BIT [15] DDR4_NO_TERM
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} DphyDfiCtrl2_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MC_SYNC_RSTN                :1;      ///<BIT [0] MC_SYNC_RSTN
        uint32_t MC_SYNC_EN                  :1;      ///<BIT [1] MC_SYNC_EN
        uint32_t MC_SYNC2_EN                 :1;      ///<BIT [2] MC_SYNC2_EN
        uint32_t RSVD_3_5                    :3;      ///<BIT [5:3] rsvd_3_5
        uint32_t OEDELAY                     :2;      ///<BIT [7:6] OEDELAY
        uint32_t OESDELAY                    :1;      ///<BIT [8] OESDELAY
        uint32_t RSVD_9_11                   :3;      ///<BIT [11:9] rsvd_9_11
        uint32_t RDRST_OE_DLY                :2;      ///<BIT [13:12] RDRST_OE_DLY
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t MC_WRST_SEL                 :2;      ///<BIT [17:16] MC_WRST_SEL
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] rsvd_18_19
        uint32_t MC_WCKG_DLY                 :3;      ///<BIT [22:20] MC_WCKG_DLY
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t WRST_LD_PHASE               :1;      ///<BIT [24] WRST_LD_PHASE
        uint32_t ASYNC_MODE_EN               :1;      ///<BIT [25] ASYNC_MODE_EN
        uint32_t MC_WCK_EN                   :1;      ///<BIT [26] MC_WCK_EN
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t MC_WRST_DIS                 :1;      ///<BIT [28] MC_WRST_DIS
        uint32_t DMSYNC_RSVD                 :3;      ///<BIT [31:29] DMSYNC_RSVD
    } b;
} DphyDfiCtrl4_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PIPE_IN_BYP                 :3;      ///<BIT [2:0] PIPE_IN_BYP
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t PIPE_OUT_BYP                :3;      ///<BIT [6:4] PIPE_OUT_BYP
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t FSP_WR                      :1;      ///<BIT [8] FSP_WR
        uint32_t DFI_CLK_GATE                :1;      ///<BIT [9] DFI_CLK_GATE
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t RDRST_FW                    :1;      ///<BIT [16] RDRST_FW
        uint32_t RDRST_HW_DIS                :1;      ///<BIT [17] RDRST_HW_DIS
        uint32_t LPDDR4_USER_PATTERN         :1;      ///<BIT [18] LPDDR4_USER_PATTERN
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} DphyDfiCtrl6_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WL_EN                       :1;      ///<BIT [0] WL_EN
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] rsvd_1_3
        uint32_t WL_TRN_CK_DIS               :1;      ///<BIT [4] WL_TRN_CK_DIS
        uint32_t WL_TRN_CK_NOCLR             :1;      ///<BIT [5] WL_TRN_CK_NOCLR
        uint32_t WL_PUPD_DIS_MODE            :1;      ///<BIT [6] WL_PUPD_DIS_MODE
        uint32_t RSVD_7_8                    :2;      ///<BIT [8:7] rsvd_7_8
        uint32_t WL_TRN_QS_NOCLR             :1;      ///<BIT [9] WL_TRN_QS_NOCLR
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] rsvd_10_11
        uint32_t WL_TRN_HOLDT_ADJ            :2;      ///<BIT [13:12] WL_TRN_HOLDT_ADJ
        uint32_t WL_TRN_SETUP_ADJ            :2;      ///<BIT [15:14] WL_TRN_SETUP_ADJ
        uint32_t WL_DQ_OUT                   :9;      ///<BIT [24:16] WL_DQ_OUT
        uint32_t RSVD_25_27                  :3;      ///<BIT [27:25] rsvd_25_27
        uint32_t WL_DQS_PULSE                :1;      ///<BIT [28] WL_DQS_PULSE
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DphyWlCtrl0_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QSG_EN                      :2;      ///<BIT [1:0] QSG_EN
        uint32_t QSG_LATE_WIN                :1;      ///<BIT [2] QSG_LATE_WIN
        uint32_t QSG_GLITCH_DET_EN           :1;      ///<BIT [3] QSG_GLITCH_DET_EN
        uint32_t QSG_L                       :1;      ///<BIT [4] QSG_L
        uint32_t QSG_BY3_MODE                :1;      ///<BIT [5] QSG_BY3_MODE
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t QSG_TRN_TAP_RNG             :2;      ///<BIT [9:8] QSG_TRN_TAP_RNG
        uint32_t QSG_WIN_SIZE                :2;      ///<BIT [11:10] QSG_WIN_SIZE
        uint32_t QSG_ALL_CYC_DLY             :3;      ///<BIT [14:12] QSG_ALL_CYC_DLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t QSG_CLR                     :1;      ///<BIT [16] QSG_CLR
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} DphyQsgCtrl0_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RDLVL_RDLAT_OFF             :2;      ///<BIT [1:0] RDLVL_RDLAT_OFF
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] rsvd_2_3
        uint32_t RDLVL_PWIN                  :2;      ///<BIT [5:4] RDLVL_PWIN
        uint32_t RDLVL_EN                    :1;      ///<BIT [6] RDLVL_EN
        uint32_t RDLVL_WAIT_DLLLOCK          :1;      ///<BIT [7] RDLVL_WAIT_DLLLOCK
        uint32_t RDLVL_RPTR_DIS              :1;      ///<BIT [8] RDLVL_RPTR_DIS
        uint32_t RDLVL_REYE_DIS              :1;      ///<BIT [9] RDLVL_REYE_DIS
        uint32_t RDLVL_RDQ_OR                :1;      ///<BIT [10] RDLVL_RDQ_OR
        uint32_t RDLVL_PHSEL_RST             :1;      ///<BIT [11] RDLVL_PHSEL_RST
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] rsvd_12_31
    } b;
} DphyRdlvlCtrl0_t;

/// @brief 0xC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAL_ZPR_OFFSET              :3;      ///<BIT [2:0] CAL_ZPR_OFFSET
        uint32_t CAL_LTTEN                   :1;      ///<BIT [3] CAL_LTTEN
        uint32_t CAL_ZNR_OFFSET              :3;      ///<BIT [6:4] CAL_ZNR_OFFSET
        uint32_t CAL_HTTEN                   :1;      ///<BIT [7] CAL_HTTEN
        uint32_t CAL_AVG                     :2;      ///<BIT [9:8] CAL_AVG
        uint32_t CAL_DLY_SEL                 :2;      ///<BIT [11:10] CAL_DLY_SEL
        uint32_t CAL_OUT2                    :1;      ///<BIT [12] CAL_OUT2
        uint32_t CAL_VREF_DIV_EN             :1;      ///<BIT [13] CAL_VREF_DIV_EN
        uint32_t NCAL_EN                     :1;      ///<BIT [14] NCAL_EN
        uint32_t PCAL_EN                     :1;      ///<BIT [15] PCAL_EN
        uint32_t CAL_ZPR                     :5;      ///<BIT [20:16] CAL_ZPR
        uint32_t CAL_ODT_SEL                 :3;      ///<BIT [23:21] CAL_ODT_SEL
        uint32_t CAL_ZNR                     :5;      ///<BIT [28:24] CAL_ZNR
        uint32_t CAL_VOH_SEL                 :1;      ///<BIT [29] CAL_VOH_SEL
        uint32_t CAL_INTERVAL                :2;      ///<BIT [31:30] CAL_INTERVAL
    } b;
} DphyCalPadCtrl0_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CAL_REQ                     :1;      ///<BIT [0] CAL_REQ
        uint32_t RSVD_1_2                    :2;      ///<BIT [2:1] rsvd_1_2
        uint32_t CAL_ERROR                   :1;      ///<BIT [3] CAL_ERROR
        uint32_t CAL_DONE                    :1;      ///<BIT [4] CAL_DONE
        uint32_t RSVD_5                      :1;      ///<BIT [5] rsvd_5
        uint32_t CAL_OUT                     :1;      ///<BIT [6] CAL_OUT
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] rsvd_7_15
        uint32_t CAL_WAIT                    :3;      ///<BIT [18:16] CAL_WAIT
        uint32_t CAL_MODE                    :1;      ///<BIT [19] CAL_MODE
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} DphyCalPadCtrl2_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_VREG_SEL                :3;      ///<BIT [2:0] DLL_VREG_SEL
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t DLL_VREG_TESTMON            :3;      ///<BIT [10:8] DLL_VREG_TESTMON
        uint32_t DLL_VREG_TESTMON_EN         :1;      ///<BIT [11] DLL_VREG_TESTMON_EN
        uint32_t RSVD_12                     :1;      ///<BIT [12] VREG_PU
        uint32_t RSVD_13                     :1;      ///<BIT [13] VREG_LP
        uint32_t RSVD_14                     :1;      ///<BIT [14] VREG_BYPASS
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DphyDllVregCtrl_t;

/// @brief 0xCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VREFINT_EN                  :1;      ///<BIT [0] VREFINT_EN
        uint32_t VREFDRV_EN                  :1;      ///<BIT [1] VREFDRV_EN
        uint32_t VDAC_VREF_CTRL_DRV          :6;      ///<BIT [7:2] VDAC_VREF_CTRL_DRV
        uint32_t VDAC_RSVD_REG               :8;      ///<BIT [15:8] VDAC_RSVD_REG
        uint32_t VDAC_PU                     :1;      ///<BIT [16] VDAC_PU
        uint32_t VDAC_REFBUF_TRI             :1;      ///<BIT [17] VDAC_REFBUF_TRI
        uint32_t VDAC_REFBUF_BYP             :1;      ///<BIT [18] VDAC_REFBUF_BYP
        uint32_t VDAC_VREF_RNGE              :1;      ///<BIT [19] VDAC_VREF_RNGE
        uint32_t VDAC_VREF_CTRL              :6;      ///<BIT [25:20] VDAC_VREF_CTRL
        uint32_t VDAC_VREF_RNGE_DRV          :1;      ///<BIT [26] VDAC_VREF_RNGE_DRV
        uint32_t VDAC_VREF_SEL               :1;      ///<BIT [27] VDAC_VREF_SEL
        uint32_t VDAC_VREF_RNGE_H            :1;      ///<BIT [28] VDAC_VREF_RNGE_H
        uint32_t RSVD_29                     :1;      ///<BIT [29] rsvd_29
        uint32_t VDAC_TSTPT_SEL              :2;      ///<BIT [31:30] VDAC_TSTPT_SEL
    } b;
} DphyVrefCtrl0_t;

/// @brief 0xD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CA_TRAIN_PATTERN_R          :10;     ///<BIT [9:0] CA_TRAIN_PATTERN_R
        uint32_t RSVD_10                     :1;      ///<BIT [10] rsvd_10
        uint32_t CA_TRAIN_FORCE_DFI40        :1;      ///<BIT [11] CA_TRAIN_FORCE_DFI40
        uint32_t CA_TRAIN_CSN                :4;      ///<BIT [15:12] CA_TRAIN_CSN
        uint32_t CA_TRAIN_PATTERN_F          :10;     ///<BIT [25:16] CA_TRAIN_PATTERN_F
        uint32_t CA_TRAIN_VREF_BEST_SEL      :1;      ///<BIT [26] CA_TRAIN_VREF_BEST_SEL
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t CA_TRAIN_MARGIN_SEL         :2;      ///<BIT [29:28] CA_TRAIN_MARGIN_SEL
        uint32_t CA_TRAIN_P0_ACCESS          :1;      ///<BIT [30] CA_TRAIN_P0_ACCESS
        uint32_t CA_TRAIN_EN                 :1;      ///<BIT [31] CA_TRAIN_EN
    } b;
} DphyCatCtrl0_t;

/// @brief 0xDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_STAT4                    :8;      ///<BIT [7:0] DQ_STAT4
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t CA_VREF_DATA                :7;      ///<BIT [22:16] CA_VREF_DATA
        uint32_t CA_VREF_MODE                :1;      ///<BIT [23] CA_VREF_MODE
        uint32_t CA_VREF_STEP                :2;      ///<BIT [25:24] CA_VREF_STEP
        uint32_t CA_VREF_WIN                 :6;      ///<BIT [31:26] CA_VREF_WIN
    } b;
} DphyCatStat4_t;

/// @brief 0xE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CA8_MARGIN                  :6;      ///<BIT [5:0] CA8_MARGIN
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t CA9_MARGIN                  :6;      ///<BIT [13:8] CA9_MARGIN
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] rsvd_14_15
        uint32_t CA_VREF_DATA_END            :7;      ///<BIT [22:16] CA_VREF_DATA_END
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t CA_VREF_DATA_START          :7;      ///<BIT [30:24] CA_VREF_DATA_START
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyCatMarg4_t;

/// @brief 0xEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CA_TRAIN_HOLDT_ADJ          :2;      ///<BIT [1:0] CA_TRAIN_HOLDT_ADJ
        uint32_t CA_TRAIN_SETUP_ADJ          :2;      ///<BIT [3:2] CA_TRAIN_SETUP_ADJ
        uint32_t CA_TRAIN_X16                :2;      ///<BIT [5:4] CA_TRAIN_X16
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] rsvd_6_7
        uint32_t CA_VREF_THSD                :3;      ///<BIT [10:8] CA_VREF_THSD
        uint32_t CA_VREF_RES_SEL             :1;      ///<BIT [11] CA_VREF_RES_SEL
        uint32_t CA_VREF_FAST_TRA            :1;      ///<BIT [12] CA_VREF_FAST_TRA
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] rsvd_13_15
        uint32_t CA_VREF_DATA_BEST           :7;      ///<BIT [22:16] CA_VREF_DATA_BEST
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} DphyCatMctl_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APB_WAIT                    :4;      ///<BIT [3:0] APB_WAIT
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] rsvd_4_15
        uint32_t VDAC_VREF_CTRL1             :6;      ///<BIT [21:16] VDAC_VREF_CTRL1
        uint32_t VDAC_VREF_CTRL_DRV1         :6;      ///<BIT [27:22] VDAC_VREF_CTRL_DRV1
        uint32_t VREFDRV_EN1                 :1;      ///<BIT [28] VREFDRV_EN1
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DphyApbCtrl0_t;

/// @brief 0xF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MON_SEL                     :4;      ///<BIT [3:0] MON_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DphyMonitor_t;

/// @brief 0xF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADCM_RESERVE                :8;      ///<BIT [7:0] ADCM_RESERVE
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t DATA_RESERVE                :8;      ///<BIT [23:16] DATA_RESERVE
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DphyAdcmReserve_t;

/// @brief 0xFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VDAC_VREF_RNGE1             :2;      ///<BIT [1:0] VDAC_VREF_RNGE1
        uint32_t VREFINT_EN1                 :1;      ///<BIT [2] VREFINT_EN1
        uint32_t VDAC_TSTPT_SEL1             :2;      ///<BIT [4:3] VDAC_TSTPT_SEL1
        uint32_t VDAC_PU1                    :1;      ///<BIT [5] VDAC_PU1
        uint32_t VDAC_REFBUF_TRI1            :1;      ///<BIT [6] VDAC_REFBUF_TRI1
        uint32_t VDAC_REFBUF_BYP1            :1;      ///<BIT [7] VDAC_REFBUF_BYP1
        uint32_t VDAC_RSVD_REG1              :8;      ///<BIT [15:8] VDAC_RSVD_REG1
        uint32_t VDAC_VREF_RNGE_DRV1         :1;      ///<BIT [16] VDAC_VREF_RNGE_DRV1
        uint32_t VDAC_VREF_SEL1              :1;      ///<BIT [17] VDAC_VREF_SEL1
        uint32_t RESERVERD                   :14;     ///<BIT [31:18] Reserverd
    } b;
} DphyVrefCtrl3_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_7                    :8;      ///<BIT [7:0] rsvd_0_7
        uint32_t DLL_FAST_LOCK               :1;      ///<BIT [8] DLL_FAST_LOCK
        uint32_t RSVD_9                      :1;      ///<BIT [9] rsvd_9
        uint32_t DLL_GAIN2X                  :1;      ///<BIT [10] DLL_GAIN2X
        uint32_t DLL_FORCE_LOCK              :1;      ///<BIT [11] DLL_FORCE_LOCK
        uint32_t DLL_TEST_EN                 :1;      ///<BIT [12] DLL_TEST_EN
        uint32_t DLL_BYPS_EN                 :1;      ///<BIT [13] DLL_BYPS_EN
        uint32_t DLL_AUTO_UPDT_EN            :1;      ///<BIT [14] DLL_AUTO_UPDT_EN
        uint32_t DLL_2GHZ_MODE               :1;      ///<BIT [15] DLL_2GHZ_MODE
        uint32_t DLL_UPDT_EN                 :1;      ///<BIT [16] DLL_UPDT_EN
        uint32_t DLL_DELAY_LOAD              :1;      ///<BIT [17] DLL_DELAY_LOAD
        uint32_t RSVD_18_21                  :4;      ///<BIT [21:18] rsvd_18_21
        uint32_t DLL_LOCK                    :1;      ///<BIT [22] DLL_LOCK
        uint32_t DLL_RESET                   :1;      ///<BIT [23] DLL_RESET
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] rsvd_24_31
    } b;
} DphyDllCtrl0_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_DLY_TEST                :11;     ///<BIT [10:0] DLL_DLY_TEST
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t DLL_PERI_UPDT_LEN           :8;      ///<BIT [23:16] DLL_PERI_UPDT_LEN
        uint32_t DLL_PERI_UPDT_DLY           :4;      ///<BIT [27:24] DLL_PERI_UPDT_DLY
        uint32_t DLL_PERI_UPDT_SEL_ZQ        :1;      ///<BIT [28] DLL_PERI_UPDT_SEL_ZQ
        uint32_t DLL_PERI_UPDT_SEL_REF       :1;      ///<BIT [29] DLL_PERI_UPDT_SEL_REF
        uint32_t DLL_PERI_UPDT_SEL_DLL_RST   :1;      ///<BIT [30] DLL_PERI_UPDT_SEL_DLL_RST
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyDllCtrl2_t;

/// @brief 0x12C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_DLY_OUT                 :11;     ///<BIT [10:0] DLL_DLY_OUT
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t DLL_S_DELAY_VAL             :11;     ///<BIT [26:16] DLL_S_DELAY_VAL
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] rsvd_27_31
    } b;
} DphyDllTstOut_t;

/// @brief 0x130
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DLL_VREG_SEL1               :3;      ///<BIT [2:0] DLL_VREG_SEL1
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t DLL_VREG_TESTMON1           :3;      ///<BIT [10:8] DLL_VREG_TESTMON1
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t RSVD_12                     :1;      ///<BIT [12] VREG_PU1
        uint32_t RSVD_13                     :1;      ///<BIT [13] rsvd_13
        uint32_t RSVD_14                     :1;      ///<BIT [14] VREG_BYPASS1
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DLL_VREG_SEL2               :3;      ///<BIT [18:16] DLL_VREG_SEL2
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] rsvd_19_23
        uint32_t DLL_VREG_TESTMON2           :3;      ///<BIT [26:24] DLL_VREG_TESTMON2
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t RSVD_28                     :1;      ///<BIT [28] VREG_PU2
        uint32_t RSVD_29                     :1;      ///<BIT [29] rsvd_29
        uint32_t RSVD_30                     :1;      ///<BIT [30] VREG_BYPASS2
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyDllVregCtrl1_t;

/// @brief 0x198
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ_DDRMODE                  :9;      ///<BIT [8:0] DQ_DDRMODE
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} DphyDqDdrmode_t;

/// @brief 0x220
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AD0_DLY                     :7;      ///<BIT [6:0] AD0_DLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t AD0C_DLY                    :7;      ///<BIT [14:8] AD0C_DLY
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DphyAd0DlyCtrl_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQN_BYTE_SEL                :4;      ///<BIT [3:0] DQN_BYTE_SEL
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} DphyDqnByteSel_t;

/// @brief 0x310
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DQ0_RDDLY                   :3;      ///<BIT [2:0] DQ0_RDDLY
        uint32_t RSVD_3                      :1;      ///<BIT [3] rsvd_3
        uint32_t DQ1_RDDLY                   :3;      ///<BIT [6:4] DQ1_RDDLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DQ2_RDDLY                   :3;      ///<BIT [10:8] DQ2_RDDLY
        uint32_t RSVD_11                     :1;      ///<BIT [11] rsvd_11
        uint32_t DQ3_RDDLY                   :3;      ///<BIT [14:12] DQ3_RDDLY
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t DQ4_RDDLY                   :3;      ///<BIT [18:16] DQ4_RDDLY
        uint32_t RSVD_19                     :1;      ///<BIT [19] rsvd_19
        uint32_t DQ5_RDDLY                   :3;      ///<BIT [22:20] DQ5_RDDLY
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t DQ6_RDDLY                   :3;      ///<BIT [26:24] DQ6_RDDLY
        uint32_t RSVD_27                     :1;      ///<BIT [27] rsvd_27
        uint32_t DQ7_RDDLY                   :3;      ///<BIT [30:28] DQ7_RDDLY
        uint32_t RSVD_31                     :1;      ///<BIT [31] rsvd_31
    } b;
} DphyDqnRddlyCtrl0_t;

/// @brief 0x314
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DM_RDDLY                    :3;      ///<BIT [2:0] DM_RDDLY
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] rsvd_3_31
    } b;
} DphyDqnRddlyCtrl2_t;

/// @brief 0x330
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DMD_WDQDLY                  :7;      ///<BIT [6:0] DMD_WDQDLY
        uint32_t RSVD_7                      :1;      ///<BIT [7] rsvd_7
        uint32_t DMC_WDQDLY                  :7;      ///<BIT [14:8] DMC_WDQDLY
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] rsvd_15_31
    } b;
} DphyDqnWdmDly_t;

/// @brief 0x3A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFC_DATA_LO                 :16;     ///<BIT [15:0] DFC_DATA_LO
        uint32_t DFC_DATA_HI                 :16;     ///<BIT [31:16] DFC_DATA_HI
    } b;
} DphyDfcDataReg_t;

/// @brief 0x3C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_STS_SEL                  :4;      ///<BIT [3:0] LB_STS_SEL
        uint32_t LB_EN                       :1;      ///<BIT [4] LB_EN
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] rsvd_5_7
        uint32_t LB_DQ_COMP_DLY              :4;      ///<BIT [11:8] LB_DQ_COMP_DLY
        uint32_t RSVD_12_14                  :3;      ///<BIT [14:12] rsvd_12_14
        uint32_t LB_AD_DDRMODE               :1;      ///<BIT [15] LB_AD_DDRMODE
        uint32_t LB_QS_LOC_SEL               :1;      ///<BIT [16] LB_QS_LOC_SEL
        uint32_t LB_COMP_STS_SUB_SEL         :5;      ///<BIT [21:17] LB_COMP_STS_SUB_SEL
        uint32_t LB_TEST_SYNC2_EN            :1;      ///<BIT [22] LB_TEST_SYNC2_EN
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t LB_DQ_COMP_DLY1             :4;      ///<BIT [27:24] LB_DQ_COMP_DLY1
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} DphyLbCtrl0_t;

/// @brief 0x3C4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_STS_LO                   :16;     ///<BIT [15:0] LB_STS_LO
        uint32_t LB_STS_HI                   :16;     ///<BIT [31:16] LB_STS_HI
    } b;
} DphyLbSts0_t;

/// @brief 0x3C8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_CNT_LO                   :16;     ///<BIT [15:0] LB_CNT_LO
        uint32_t LB_CNT_HI                   :4;      ///<BIT [19:16] LB_CNT_HI
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] rsvd_20_31
    } b;
} DphyLbCnt0_t;

/// @brief 0x3E0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_SWEEP_0                  :1;      ///<BIT [0] LB_SWEEP_0
        uint32_t LB_SWEEP_1                  :1;      ///<BIT [1] LB_SWEEP_1
        uint32_t LB_SWEEP_2                  :1;      ///<BIT [2] LB_SWEEP_2
        uint32_t LB_SWEEP_3                  :1;      ///<BIT [3] LB_SWEEP_3
        uint32_t LB_SWEEP_4                  :1;      ///<BIT [4] LB_SWEEP_4
        uint32_t LB_SWEEP_5                  :1;      ///<BIT [5] LB_SWEEP_5
        uint32_t LB_SWEEP_6                  :1;      ///<BIT [6] LB_SWEEP_6
        uint32_t LB_SWEEP_7                  :1;      ///<BIT [7] LB_SWEEP_7
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] rsvd_8_15
        uint32_t LB_SWEEP_BIT_EN             :13;     ///<BIT [28:16] LB_SWEEP_BIT_EN
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} DphyLbSweep0_t;

/// @brief 0x3E4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LB_OUT_DISABLE              :16;     ///<BIT [15:0] LB_OUT_DISABLE
        uint32_t LB_OUT_DISABLE1             :16;     ///<BIT [31:16] LB_OUT_DISABLE1
    } b;
} DphyLbCtrl2_t;

typedef struct
{
    DphyId_t dphyId;                                                        // 0x0 : DPHY_ID / DPHY_ID
    DphyPhyUser0_t dphyPhyUser0;                                            // 0x4 : DPHY_PHY_USER0 / DPHY_PHY_USER0
    uint8_t rsvd8[4];                                                       // 0x8 : rsvd_8 / rsvd_8
    DphyFlag_t dphyFlag;                                                    // 0xC : DPHY_FLAG / DPHY_FLAG
    DphyDqPadCtrl0_t dphyDqPadCtrl0;                                        // 0x10 : DPHY_DQ_PAD_CTRL0 / DPHY_DQ_PAD_CTRL0
    DphyDqPadCtrl2_t dphyDqPadCtrl2;                                        // 0x14 : DPHY_DQ_PAD_CTRL2 / DPHY_DQ_PAD_CTRL2
    DphyDqPadCtrl4_t dphyDqPadCtrl4;                                        // 0x18 : DPHY_DQ_PAD_CTRL4 / DPHY_DQ_PAD_CTRL4
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    DphyCkPadCtrl0_t dphyCkPadCtrl0;                                        // 0x20 : DPHY_CK_PAD_CTRL0 / DPHY_CK_PAD_CTRL0
    DphyCkPadCtrl2_t dphyCkPadCtrl2;                                        // 0x24 : DPHY_CK_PAD_CTRL2 / DPHY_CK_PAD_CTRL2
    uint8_t rsvd28[4];                                                      // 0x28 : rsvd_28 / rsvd_28
    DphyCkPadCtrl6_t dphyCkPadCtrl6;                                        // 0x2C : DPHY_CK_PAD_CTRL6 / DPHY_CK_PAD_CTRL6
    DphyAdcmPadCtrl0_t dphyAdcmPadCtrl0;                                    // 0x30 : DPHY_ADCM_PAD_CTRL0 / DPHY_ADCM_PAD_CTRL0
    DphyAdcmPadCtrl2_t dphyAdcmPadCtrl2;                                    // 0x34 : DPHY_ADCM_PAD_CTRL2 / DPHY_ADCM_PAD_CTRL2
    DphyAdcmPadCtrl4_t dphyAdcmPadCtrl4;                                    // 0x38 : DPHY_ADCM_PAD_CTRL4 / DPHY_ADCM_PAD_CTRL4
    uint8_t rsvd3c[36];                                                     // 0x3C : rsvd_3c / rsvd_3c
    DphyDfiCtrl0_t dphyDfiCtrl0;                                            // 0x60 : DPHY_DFI_CTRL0 / DPHY_DFI_CTRL0
    DphyDfiCtrl2_t dphyDfiCtrl2;                                            // 0x64 : DPHY_DFI_CTRL2 / DPHY_DFI_CTRL2
    DphyDfiCtrl4_t dphyDfiCtrl4;                                            // 0x68 : DPHY_DFI_CTRL4 / DPHY_DFI_CTRL4
    DphyDfiCtrl6_t dphyDfiCtrl6;                                            // 0x6C : DPHY_DFI_CTRL6 / DPHY_DFI_CTRL6
    DphyWlCtrl0_t dphyWlCtrl0;                                              // 0x70 : DPHY_WL_CTRL0 / DPHY_WL_CTRL0
    uint8_t rsvd74[12];                                                     // 0x74 : rsvd_74 / rsvd_74
    DphyQsgCtrl0_t dphyQsgCtrl0;                                            // 0x80 : DPHY_QSG_CTRL0 / DPHY_QSG_CTRL0
    uint8_t rsvd84[12];                                                     // 0x84 : rsvd_84 / rsvd_84
    DphyQsgD0Ctrl_t dphyQsgD0Ctrl[5];                                       // 0x90 : DPHY_QSG_D0_CTRL / DPHY_QSG_D0_CTRL
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    DphyRdlvlCtrl0_t dphyRdlvlCtrl0;                                        // 0xB0 : DPHY_RDLVL_CTRL0 / DPHY_RDLVL_CTRL0
    uint8_t rsvdB4[12];                                                     // 0xB4 : rsvd_b4 / rsvd_b4
    DphyCalPadCtrl0_t dphyCalPadCtrl0;                                      // 0xC0 : DPHY_CAL_PAD_CTRL0 / DPHY_CAL_PAD_CTRL0
    DphyCalPadCtrl2_t dphyCalPadCtrl2;                                      // 0xC4 : DPHY_CAL_PAD_CTRL2 / DPHY_CAL_PAD_CTRL2
    DphyDllVregCtrl_t dphyDllVregCtrl;                                      // 0xC8 : DPHY_DLL_VREG_CTRL / DPHY_DLL_VREG_CTRL
    DphyVrefCtrl0_t dphyVrefCtrl0;                                          // 0xCC : DPHY_VREF_CTRL0 / DPHY_VREF_CTRL0
    DphyCatCtrl0_t dphyCatCtrl0;                                            // 0xD0 : DPHY_CAT_CTRL0 / DPHY_CAT_CTRL0
    DphyCatStat0_t dphyCatStat0[2];                                         // 0xD4 : DPHY_CAT_STAT0 / DPHY_CAT_STAT0
    DphyCatStat4_t dphyCatStat4;                                            // 0xDC : DPHY_CAT_STAT4 / DPHY_CAT_STAT4
    DphyCatMarg0_t dphyCatMarg0[2];                                         // 0xE0 : DPHY_CAT_MARG0 / DPHY_CAT_MARG0
    DphyCatMarg4_t dphyCatMarg4;                                            // 0xE8 : DPHY_CAT_MARG4 / DPHY_CAT_MARG4
    DphyCatMctl_t dphyCatMctl;                                              // 0xEC : DPHY_CAT_MCTL / DPHY_CAT_MCTL
    DphyApbCtrl0_t dphyApbCtrl0;                                            // 0xF0 : DPHY_APB_CTRL0 / DPHY_APB_CTRL0
    DphyMonitor_t dphyMonitor;                                              // 0xF4 : DPHY_MONITOR / DPHY_MONITOR
    DphyAdcmReserve_t dphyAdcmReserve;                                      // 0xF8 : DPHY_ADCM_RESERVE / DPHY_ADCM_RESERVE
    DphyVrefCtrl3_t dphyVrefCtrl3;                                          // 0xFC : DPHY_VREF_CTRL3 / DPHY_VREF_CTRL3
    DphyDll0Ctrl_t dphyDll0Ctrl[5];                                         // 0x100 : DPHY_DLL0_CTRL / DPHY_DLL0_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl8[3];                                       // 0x114 : DPHY_DFI_CTRL8 / DPHY_DFI_CTRL8
    DphyDllCtrl0_t dphyDllCtrl0;                                            // 0x120 : DPHY_DLL_CTRL0 / DPHY_DLL_CTRL0
    DphyDllCtrl2_t dphyDllCtrl2;                                            // 0x124 : DPHY_DLL_CTRL2 / DPHY_DLL_CTRL2
    DphyDfiCtrl100_t dphyDfiCtrl14;                                         // 0x128 : DPHY_DFI_CTRL14 / DPHY_DFI_CTRL14
    DphyDllTstOut_t dphyDllTstOut;                                          // 0x12C : DPHY_DLL_TST_OUT / DPHY_DLL_TST_OUT
    DphyDllVregCtrl1_t dphyDllVregCtrl1;                                    // 0x130 : DPHY_DLL_VREG_CTRL1 / DPHY_DLL_VREG_CTRL1
    uint8_t rsvd134[12];                                                    // 0x134 : rsvd_134 / rsvd_134
    DphyDq0DlyCtrl_t dphyDq0DlyCtrl[5];                                     // 0x140 : DPHY_DQ0_DLY_CTRL / DPHY_DQ0_DLY_CTRL
    uint8_t rsvd154[12];                                                    // 0x154 : rsvd_154 / rsvd_154
    DphyQs0DlyCtrl_t dphyQs0DlyCtrl[5];                                     // 0x160 : DPHY_QS0_DLY_CTRL / DPHY_QS0_DLY_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl16[3];                                      // 0x174 : DPHY_DFI_CTRL16 / DPHY_DFI_CTRL16
    DphyData0DlyCtrl_t dphyData0DlyCtrl[5];                                 // 0x180 : DPHY_DATA0_DLY_CTRL / DPHY_DATA0_DLY_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl22;                                         // 0x194 : DPHY_DFI_CTRL22 / DPHY_DFI_CTRL22
    DphyDqDdrmode_t dphyDqDdrmode;                                          // 0x198 : DPHY_DQ_DDRMODE / DPHY_DQ_DDRMODE
    DphyDfiCtrl100_t dphyDfiCtrl24[9];                                      // 0x19C : DPHY_DFI_CTRL24 / DPHY_DFI_CTRL24
    DphyDll0Phrng_t dphyDll0Phrng[5];                                       // 0x1C0 : DPHY_DLL0_PHRNG / DPHY_DLL0_PHRNG
    DphyDfiCtrl100_t dphyDfiCtrl42[11];                                     // 0x1D4 : DPHY_DFI_CTRL42 / DPHY_DFI_CTRL42
    DphyCa0DlyCtrl_t dphyCa0DlyCtrl[5];                                     // 0x200 : DPHY_CA0_DLY_CTRL / DPHY_CA0_DLY_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl64[3];                                      // 0x214 : DPHY_DFI_CTRL64 / DPHY_DFI_CTRL64
    DphyAd0DlyCtrl_t dphyAd0DlyCtrl;                                        // 0x220 : DPHY_AD0_DLY_CTRL / DPHY_AD0_DLY_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl70[3];                                      // 0x224 : DPHY_DFI_CTRL70 / DPHY_DFI_CTRL70
    DphyCk0DlyCtrl_t dphyCk0DlyCtrl[2];                                     // 0x230 : DPHY_CK0_DLY_CTRL / DPHY_CK0_DLY_CTRL
    DphyDfiCtrl100_t dphyDfiCtrl76[22];                                     // 0x238 : DPHY_DFI_CTRL76 / DPHY_DFI_CTRL76
    DphyQsgD0Out_t dphyQsgD0Out[5];                                         // 0x290 : DPHY_QSG_D0_OUT / DPHY_QSG_D0_OUT
    DphyDfiCtrl100_t dphyDfiCtrl120[16];                                    // 0x2A4 : DPHY_DFI_CTRL120 / DPHY_DFI_CTRL120
    uint8_t rsvd2e4[28];                                                    // 0x2E4 : rsvd_2e4 / rsvd_2e4
    DphyDqnByteSel_t dphyDqnByteSel;                                        // 0x300 : DPHY_DQN_BYTE_SEL / DPHY_DQN_BYTE_SEL
    uint8_t rsvd304[12];                                                    // 0x304 : rsvd_304 / rsvd_304
    DphyDqnRddlyCtrl0_t dphyDqnRddlyCtrl0;                                  // 0x310 : DPHY_DQN_RDDLY_CTRL0 / DPHY_DQN_RDDLY_CTRL0
    DphyDqnRddlyCtrl2_t dphyDqnRddlyCtrl2;                                  // 0x314 : DPHY_DQN_RDDLY_CTRL2 / DPHY_DQN_RDDLY_CTRL2
    uint8_t rsvd318[8];                                                     // 0x318 : rsvd_318 / rsvd_318
    DphyDqnWdq0Dly_t dphyDqnWdq0Dly[4];                                     // 0x320 : DPHY_DQN_WDQ0_DLY / DPHY_DQN_WDQ0_DLY
    DphyDqnWdmDly_t dphyDqnWdmDly;                                          // 0x330 : DPHY_DQN_WDM_DLY / DPHY_DQN_WDM_DLY
    uint8_t rsvd334[92];                                                    // 0x334 : rsvd_334 / rsvd_334
    DphyDfcAddrReg0_t dphyDfcAddrReg0[2];                                   // 0x390 : DPHY_DFC_ADDR_REG0 / DPHY_DFC_ADDR_REG0
    uint8_t rsvd398[8];                                                     // 0x398 : rsvd_398 / rsvd_398
    DphyDfcDataReg_t dphyDfcDataReg[4];                                     // 0x3A0 : DPHY_DFC_DATA_REG0 / DPHY_DFC_DATA_REG0
    uint8_t rsvd3b0[16];                                                    // 0x3B0 : rsvd_3b0 / rsvd_3b0
    DphyLbCtrl0_t dphyLbCtrl0;                                              // 0x3C0 : DPHY_LB_CTRL0 / DPHY_LB_CTRL0
    DphyLbSts0_t dphyLbSts0;                                                // 0x3C4 : DPHY_LB_STS0 / DPHY_LB_STS0
    DphyLbCnt0_t dphyLbCnt0;                                                // 0x3C8 : DPHY_LB_CNT0 / DPHY_LB_CNT0
    uint8_t rsvd3cc[4];                                                     // 0x3CC : rsvd_3cc / rsvd_3cc
    DphyLbSeed0_t dphyLbSeed0[2];                                           // 0x3D0 : DPHY_LB_SEED0 / DPHY_LB_SEED0
    uint8_t rsvd3d8[8];                                                     // 0x3D8 : rsvd_3d8 / rsvd_3d8
    DphyLbSweep0_t dphyLbSweep0;                                            // 0x3E0 : DPHY_LB_SWEEP_0 / DPHY_LB_SWEEP_0
    DphyLbCtrl2_t dphyLbCtrl2;                                              // 0x3E4 : DPHY_LB_CTRL2 / DPHY_LB_CTRL2
} Dfi_t;

COMPILE_ASSERT(offsetof(Dfi_t,dphyId)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyPhyUser0)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyFlag)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqPadCtrl0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqPadCtrl2)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqPadCtrl4)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCkPadCtrl0)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCkPadCtrl2)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCkPadCtrl6)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyAdcmPadCtrl0)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyAdcmPadCtrl2)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyAdcmPadCtrl4)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDfiCtrl0)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDfiCtrl2)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDfiCtrl4)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDfiCtrl6)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyWlCtrl0)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyQsgCtrl0)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyRdlvlCtrl0)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCalPadCtrl0)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCalPadCtrl2)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDllVregCtrl)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyVrefCtrl0)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCatCtrl0)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCatStat4)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCatMarg4)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyCatMctl)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyApbCtrl0)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyMonitor)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyAdcmReserve)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyVrefCtrl3)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDllCtrl0)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDllCtrl2)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDllTstOut)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDllVregCtrl1)==0x130,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqDdrmode)==0x198,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyAd0DlyCtrl)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqnByteSel)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqnRddlyCtrl0)==0x310,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqnRddlyCtrl2)==0x314,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDqnWdmDly)==0x330,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyDfcDataReg)==0x3A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyLbCtrl0)==0x3C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyLbSts0)==0x3C4,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyLbCnt0)==0x3C8,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyLbSweep0)==0x3E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Dfi_t,dphyLbCtrl2)==0x3E4,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Dfi_t rDfi; ///< 0x10128000
