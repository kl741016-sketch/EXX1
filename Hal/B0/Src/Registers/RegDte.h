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
//! @brief dte_regs_vail1_ebla Registers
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
        uint32_t ADCM_LPBK_MSK_D_0           :8;      ///<BIT [7:0] ADCM_LPBK_MSK_D_0
        uint32_t ADCM_LPBK_MSK_DM_0          :1;      ///<BIT [8] ADCM_LPBK_MSK_DM_0
        uint32_t ADCM_LPBK_MSK_QSP_0         :1;      ///<BIT [9] ADCM_LPBK_MSK_QSP_0
        uint32_t ADCM_LPBK_MSK_QSN_0         :1;      ///<BIT [10] ADCM_LPBK_MSK_QSN_0
        uint32_t RSVD43                      :5;      ///<BIT [15:11] RSVD43
        uint32_t ADCM_LPBK_MSK_D_1           :8;      ///<BIT [23:16] ADCM_LPBK_MSK_D_1
        uint32_t ADCM_LPBK_MSK_DM_1          :1;      ///<BIT [24] ADCM_LPBK_MSK_DM_1
        uint32_t ADCM_LPBK_MSK_QSP_1         :1;      ///<BIT [25] ADCM_LPBK_MSK_QSP_1
        uint32_t ADCM_LPBK_MSK_QSN_1         :1;      ///<BIT [26] ADCM_LPBK_MSK_QSN_1
        uint32_t RSVD42                      :5;      ///<BIT [31:27] RSVD42
    } b;
} LoopbackMask0ForAddrCmdLoopback_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROW_INIT_L                  :16;     ///<BIT [15:0] ROW_INIT_L
        uint32_t ROW_LOW_H                   :1;      ///<BIT [16] ROW_LOW_H
        uint32_t RSVD22                      :15;     ///<BIT [31:17] RSVD22
    } b;
} InitialRowAddress0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC0                        :16;     ///<BIT [15:0] ECC0
        uint32_t RSVD103                     :16;     ///<BIT [31:16] RSVD103
    } b;
} EccDefect0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROW0_BITS_19_4              :16;     ///<BIT [15:0] Row0_bits_19_4
        uint32_t BANK0                       :8;      ///<BIT [23:16] Bank0
        uint32_t RSVD102                     :8;      ///<BIT [31:24] RSVD102
    } b;
} BankAndRowNumberWhichHasDefect0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_DEP0                    :12;     ///<BIT [11:0] CMD_DEP0
        uint32_t CMD0                        :4;      ///<BIT [15:12] CMD0
        uint32_t CMD_DEP1                    :12;     ///<BIT [27:16] CMD_DEP1
        uint32_t CMD1                        :4;      ///<BIT [31:28] CMD1
    } b;
} TestEngineInstruction01_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD201                     :16;     ///<BIT [15:0] RSVD201
        uint32_t COLUMN1                     :12;     ///<BIT [27:16] Column1
        uint32_t ROW1_BITS_3_0               :4;      ///<BIT [31:28] Row1_bits_3_0
    } b;
} ColNumberWhichHasDefect1_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DTE_START                   :1;      ///<BIT [0] DTE_START
        uint32_t DTE_MODE                    :1;      ///<BIT [1] DTE_MODE
        uint32_t AR_EN                       :2;      ///<BIT [3:2] AR_EN
        uint32_t AR_SIZE                     :2;      ///<BIT [5:4] AR_SIZE
        uint32_t CS                          :2;      ///<BIT [7:6] CS
        uint32_t DTE_DQS_VALID_DLY           :4;      ///<BIT [11:8] DTE_DQS_VALID_DLY
        uint32_t DTE_RESP_REQ_DLY            :2;      ///<BIT [13:12] DTE_RESP_REQ_DLY
        uint32_t DEFECT_FOUND                :1;      ///<BIT [14] DEFECT_FOUND
        uint32_t DTE_TEST_FINISHED           :1;      ///<BIT [15] DTE_TEST_FINISHED
        uint32_t C_INC_3_0                   :4;      ///<BIT [19:16] C_INC_3_0
        uint32_t R_INC_3_0                   :4;      ///<BIT [23:20] R_INC_3_0
        uint32_t B_INC_1_0                   :2;      ///<BIT [25:24] B_INC_1_0
        uint32_t CR                          :1;      ///<BIT [26] CR
        uint32_t CB                          :1;      ///<BIT [27] CB
        uint32_t RC                          :1;      ///<BIT [28] RC
        uint32_t RB                          :1;      ///<BIT [29] RB
        uint32_t BC                          :1;      ///<BIT [30] BC
        uint32_t BR                          :1;      ///<BIT [31] BR
    } b;
} MainControlAndLoopControl_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INIT_PTN_LOW                :16;     ///<BIT [15:0] INIT_PTN_LOW
        uint32_t INIT_PTN_HIGH               :16;     ///<BIT [31:16] INIT_PTN_HIGH
    } b;
} InitialPatternLowAndHighForExampleTheSeedOfARandomPattern_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DTE_MON_SEL                 :3;      ///<BIT [2:0] DTE_MON_SEL
        uint32_t DDRPHY_QS_GATE_EN           :1;      ///<BIT [3] DDRPHY_QS_GATE_EN
        uint32_t CS_EXT                      :6;      ///<BIT [9:4] CS_EXT
        uint32_t DDRPHY_QS_PULLDOWN_EN       :1;      ///<BIT [10] DDRPHY_QS_PULLDOWN_EN
        uint32_t CID                         :3;      ///<BIT [13:11] CID
        uint32_t DEFECT_FULL_TERMINATE_EN    :1;      ///<BIT [14] DEFECT_FULL_TERMINATE_EN
        uint32_t DDRPHY_DSER_MODE            :1;      ///<BIT [15] DDRPHY_DSER_MODE
        uint32_t APB_WAIT_ST                 :2;      ///<BIT [17:16] APB_WAIT_ST
        uint32_t RSVD59                      :2;      ///<BIT [19:18] RSVD59
        uint32_t DDRPHY_QS_GATE_DLY          :4;      ///<BIT [23:20] DDRPHY_QS_GATE_DLY
        uint32_t RDQ_PRE_OFFSET              :2;      ///<BIT [25:24] RDQ_PRE_OFFSET
        uint32_t RDQ_PST_OFFSET              :2;      ///<BIT [27:26] RDQ_PST_OFFSET
        uint32_t RSVD58                      :1;      ///<BIT [28] RSVD58
        uint32_t DDR_TYPE                    :3;      ///<BIT [31:29] DDR_TYPE
    } b;
} Miscellaneous_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DM0_ON                      :1;      ///<BIT [0] DM0_ON
        uint32_t DM1_ON                      :1;      ///<BIT [1] DM1_ON
        uint32_t DM2_ON                      :1;      ///<BIT [2] DM2_ON
        uint32_t DM3_ON                      :1;      ///<BIT [3] DM3_ON
        uint32_t PTN_SEL_1_0                 :2;      ///<BIT [5:4] PTN_SEL_1_0
        uint32_t RSVDX                       :1;      ///<BIT [6] RSVDx
        uint32_t LPDDR4_WR_W_DM_OFF          :1;      ///<BIT [7] LPDDR4_WR_w_DM_off
        uint32_t DM4_ON                      :1;      ///<BIT [8] DM4_ON
        uint32_t DM5_ON                      :1;      ///<BIT [9] DM5_ON
        uint32_t DM6_ON                      :1;      ///<BIT [10] DM6_ON
        uint32_t DM7_ON                      :1;      ///<BIT [11] DM7_ON
        uint32_t DM8_ON                      :1;      ///<BIT [12] DM8_ON
        uint32_t RSVD62                      :2;      ///<BIT [14:13] RSVD62
        uint32_t DTE_DDR_SW_RESET            :1;      ///<BIT [15] DTE_DDR_SW_RESET
        uint32_t TRTP                        :5;      ///<BIT [20:16] tRTP
        uint32_t RSVD61                      :3;      ///<BIT [23:21] RSVD61
        uint32_t TRTW                        :6;      ///<BIT [29:24] tRTW
        uint32_t RSVD60                      :2;      ///<BIT [31:30] RSVD60
    } b;
} DramTiming0PatternSelectionDmSelection_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRCD                        :6;      ///<BIT [5:0] tRCD
        uint32_t RSVD5                       :2;      ///<BIT [7:6] RSVD5
        uint32_t TRRD                        :6;      ///<BIT [13:8] tRRD
        uint32_t RSVD4                       :2;      ///<BIT [15:14] RSVD4
        uint32_t TWTR                        :6;      ///<BIT [21:16] tWTR
        uint32_t RSVD3                       :2;      ///<BIT [23:22] RSVD3
        uint32_t TWR                         :6;      ///<BIT [29:24] tWR
        uint32_t RSVD2                       :2;      ///<BIT [31:30] RSVD2
    } b;
} DramTiming1AndDramTiming2_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TREF                        :27;     ///<BIT [26:0] tREF
        uint32_t RSVD6                       :5;      ///<BIT [31:27] RSVD6
    } b;
} DramTiming3DramTiming4_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRC                         :8;      ///<BIT [7:0] tRC
        uint32_t TRP                         :7;      ///<BIT [14:8] tRP
        uint32_t RSVD8                       :1;      ///<BIT [15] RSVD8
        uint32_t TAOFD                       :6;      ///<BIT [21:16] tAOFD
        uint32_t RSVD7                       :2;      ///<BIT [23:22] RSVD7
        uint32_t TRAS                        :8;      ///<BIT [31:24] tRAS
    } b;
} DramTiming5DramTiming6_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TRFC                        :10;     ///<BIT [9:0] tRFC
        uint32_t RSVD11                      :4;      ///<BIT [13:10] RSVD11
        uint32_t TWPRE                       :2;      ///<BIT [15:14] tWPRE
        uint32_t TMRD_TMRR                   :7;      ///<BIT [22:16] tMRD_tMRR
        uint32_t RSVD10                      :1;      ///<BIT [23] RSVD10
        uint32_t TMOD_TMRW                   :5;      ///<BIT [28:24] tMOD_tMRW
        uint32_t RSVD9                       :3;      ///<BIT [31:29] RSVD9
    } b;
} DramTiming7DramTiming8_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RL                          :6;      ///<BIT [5:0] RL
        uint32_t RSVD14                      :2;      ///<BIT [7:6] RSVD14
        uint32_t WL                          :6;      ///<BIT [13:8] WL
        uint32_t RSVD13                      :2;      ///<BIT [15:14] RSVD13
        uint32_t TXSNR                       :11;     ///<BIT [26:16] tXSNR
        uint32_t RSVD12                      :1;      ///<BIT [27] RSVD12
        uint32_t TCCD_L                      :4;      ///<BIT [31:28] tCCD_L
    } b;
} DramTiming9DramTiming10_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TINIT                       :10;     ///<BIT [9:0] tINIT
        uint32_t RSVD16                      :2;      ///<BIT [11:10] RSVD16
        uint32_t TDQSCK                      :4;      ///<BIT [15:12] tDQSCK
        uint32_t TZQCAL                      :9;      ///<BIT [24:16] tZQCAL
        uint32_t RSVD15                      :3;      ///<BIT [27:25] RSVD15
        uint32_t TZQLAT                      :4;      ///<BIT [31:28] tZQLAT
    } b;
} DramTiming11DramTiming12_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MR0                         :16;     ///<BIT [15:0] MR0
        uint32_t EMR1                        :16;     ///<BIT [31:16] EMR1
    } b;
} ModeRegister0ExtendedModeRegister1_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMR2                        :16;     ///<BIT [15:0] EMR2
        uint32_t EMR3                        :16;     ///<BIT [31:16] EMR3
    } b;
} ExtendedModeRegister23_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MRR                         :8;      ///<BIT [7:0] MRR
        uint32_t RSVD17                      :24;     ///<BIT [31:8] RSVD17
    } b;
} ModeRegisterReadValueLpddr2Lpddr3Lpddr4Only_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BANK_INIT_1_0               :2;      ///<BIT [1:0] BANK_INIT_1_0
        uint32_t BANK_INIT_3_2               :2;      ///<BIT [3:2] BANK_INIT_3_2
        uint32_t RSVD19                      :12;     ///<BIT [15:4] RSVD19
        uint32_t BANK_LOW_1_0                :2;      ///<BIT [17:16] BANK_LOW_1_0
        uint32_t BANK_LOW_3_2                :2;      ///<BIT [19:18] BANK_LOW_3_2
        uint32_t RSVD18                      :12;     ///<BIT [31:20] RSVD18
    } b;
} BankAddressLowerBoundaryInitialBankAddress_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BANK_HIGH_1_0               :2;      ///<BIT [1:0] BANK_HIGH_1_0
        uint32_t BANK_HIGH_3_2               :2;      ///<BIT [3:2] BANK_HIGH_3_2
        uint32_t RSVD21                      :12;     ///<BIT [15:4] RSVD21
        uint32_t ROW_INIT_H                  :1;      ///<BIT [16] ROW_INIT_H
        uint32_t RSVD20                      :15;     ///<BIT [31:17] RSVD20
    } b;
} RowInitialLowBoundaryBankAddressUpperBoundary_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ROW_HIGH_L                  :16;     ///<BIT [15:0] ROW_HIGH_L
        uint32_t COL_INIT                    :10;     ///<BIT [25:16] COL_INIT
        uint32_t RSVD24                      :6;      ///<BIT [31:26] RSVD24
    } b;
} ColumnInitialAndInitialRowAddress_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COL_LOW                     :10;     ///<BIT [9:0] COL_LOW
        uint32_t RSVD26                      :6;      ///<BIT [15:10] RSVD26
        uint32_t COL_HIGH                    :10;     ///<BIT [25:16] COL_HIGH
        uint32_t RSVD25                      :6;      ///<BIT [31:26] RSVD25
    } b;
} ColumnAddress_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DTE_DATA_CHANNEL_OFF_0      :1;      ///<BIT [0] DTE_DATA_CHANNEL_OFF_0
        uint32_t RSVD34                      :1;      ///<BIT [1] RSVD34
        uint32_t RSVD33                      :1;      ///<BIT [2] RSVD33
        uint32_t RSVD32                      :1;      ///<BIT [3] RSVD32
        uint32_t RSVD31                      :1;      ///<BIT [4] RSVD31
        uint32_t RSVD30                      :1;      ///<BIT [5] RSVD30
        uint32_t RSVD29                      :1;      ///<BIT [6] RSVD29
        uint32_t RSVD28                      :1;      ///<BIT [7] RSVD28
        uint32_t RSVD27                      :24;     ///<BIT [31:8] RSVD27
    } b;
} DataChannelDisable_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_INIT_START              :1;      ///<BIT [0] DFI_INIT_START
        uint32_t DFI_MODE                    :1;      ///<BIT [1] DFI_MODE
        uint32_t DFI_RDLVL_EN                :1;      ///<BIT [2] DFI_RDLVL_EN
        uint32_t RSVD35                      :29;     ///<BIT [31:3] RSVD35
    } b;
} DfiControl0_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_INIT_COMPLETE           :1;      ///<BIT [0] DFI_INIT_COMPLETE
        uint32_t DFI_RDLVL_RESP              :1;      ///<BIT [1] DFI_RDLVL_RESP
        uint32_t RSVD36                      :30;     ///<BIT [31:2] RSVD36
    } b;
} DfiStatus0_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DFI_TRWD                    :6;      ///<BIT [5:0] DFI_Trwd
        uint32_t RSVD40                      :2;      ///<BIT [7:6] RSVD40
        uint32_t DFI_TPHY_RDLAT              :7;      ///<BIT [14:8] DFI_Tphy_rdlat
        uint32_t RSVD39                      :1;      ///<BIT [15] RSVD39
        uint32_t DFI_TPHY_WRLAT              :6;      ///<BIT [21:16] DFI_Tphy_wrlat
        uint32_t RSVD38                      :2;      ///<BIT [23:22] RSVD38
        uint32_t DFI_TRDDATA_EN              :6;      ///<BIT [29:24] DFI_Trddata_en
        uint32_t RSVD37                      :2;      ///<BIT [31:30] RSVD37
    } b;
} DfiTiming0AndDfiTiming1_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDRPHY_LOOPBACK_CTRL        :2;      ///<BIT [1:0] DDRPHY_LOOPBACK_CTRL
        uint32_t DTE_PRBS_SUBPHY_SEL         :2;      ///<BIT [3:2] DTE_PRBS_SUBPHY_SEL
        uint32_t DTE_PRBS_DQDM_DDRMODE       :1;      ///<BIT [4] DTE_PRBS_DQDM_DDRMODE
        uint32_t DTE_PRBS_ADCM_SDR           :1;      ///<BIT [5] DTE_PRBS_ADCM_SDR
        uint32_t DTE_PRBS_ADCM_TDO_LPBK      :1;      ///<BIT [6] DTE_PRBS_ADCM_TDO_LPBK
        uint32_t DTE_TDO_LPBK_POS_LATCH      :1;      ///<BIT [7] DTE_TDO_LPBK_POS_LATCH
        uint32_t DTE_PRBS_DM_LOOPBACK_DISABLE :1;      ///<BIT [8] DTE_PRBS_DM_LOOPBACK_DISABLE
        uint32_t DTE_PRBS_D_POSTPONE         :1;      ///<BIT [9] DTE_PRBS_D_POSTPONE
        uint32_t DTE_PRBS_QS_DDRMODE         :1;      ///<BIT [10] DTE_PRBS_QS_DDRMODE
        uint32_t DTE_PRBS_ADCM_QSN_LPBK_EN   :1;      ///<BIT [11] DTE_PRBS_ADCM_QSN_LPBK_EN
        uint32_t RSVD41                      :20;     ///<BIT [31:12] RSVD41
    } b;
} LoopbackControlSignal_t;

/// @brief 0x214
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD101                     :16;     ///<BIT [15:0] RSVD101
        uint32_t COLUMN0                     :12;     ///<BIT [27:16] Column0
        uint32_t ROW0_BITS_3_0               :4;      ///<BIT [31:28] Row0_bits_3_0
    } b;
} ColNumberWhichHas0_t;

typedef struct
{
    MainControlAndLoopControl_t mainControlAndLoopControl;                  // 0x0 : DTE_CTRL_LOOP_CTRL / Main control and loop control
    InitialPatternLowAndHighForExampleTheSeedOfARandomPattern_t initialPatternLowAndHighForExampleTheSeedOfARandomPattern;// 0x4 : INIT_PTN_HIGH_LOW / Initial Pattern Low and High For example_ the seed of a random pattern
    Miscellaneous_t miscellaneous;                                          // 0x8 : DTE_MISC / Miscellaneous Registers
    DramTiming0PatternSelectionDmSelection_t dramTiming0PatternSelectionDmSelection;// 0xC : DRAM_TIMING0_DATA_CTRL / DRAM Timing 0_ Pattern Selection_ DM Selection
    DramTiming1AndDramTiming2_t dramTiming1AndDramTiming2;                  // 0x10 : DRAM_TIMING2_1 / DRAM Timing 1 and DRAM Timing 2
    DramTiming3DramTiming4_t dramTiming3DramTiming4;                        // 0x14 : DRAM_TIMING4_3 / DRAM Timing 3_ DRAM Timing 4
    DramTiming5DramTiming6_t dramTiming5DramTiming6;                        // 0x18 : DRAM_TIMING6_5 / DRAM Timing 5_ DRAM Timing 6
    DramTiming7DramTiming8_t dramTiming7DramTiming8;                        // 0x1C : DRAM_TIMING8_7 / DRAM Timing 7 _ DRAM Timing 8
    DramTiming9DramTiming10_t dramTiming9DramTiming10;                      // 0x20 : DRAM_TIMING10_9 / DRAM Timing 9_ DRAM Timing 10
    DramTiming11DramTiming12_t dramTiming11DramTiming12;                    // 0x24 : DRAM_TIMING12_11 / DRAM Timing 11 _ DRAM Timing 12
    uint8_t rsvd28[8];                                                      // 0x28 : rsvd_28 / rsvd_28
    ModeRegister0ExtendedModeRegister1_t modeRegister0ExtendedModeRegister1;// 0x30 : MR1_0 / Mode Register 0_ Extended Mode Register 1
    ExtendedModeRegister23_t extendedModeRegister23;                        // 0x34 : MR3_2 / Extended Mode Register 2  _ 3
    ModeRegisterReadValueLpddr2Lpddr3Lpddr4Only_t modeRegisterReadValueLpddr2Lpddr3Lpddr4Only;// 0x38 : MRR / Mode Register Read Value _LPDDR2_LPDDR3_LPDDR4 Only
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    BankAddressLowerBoundaryInitialBankAddress_t bankAddressLowerBoundaryInitialBankAddress;// 0x40 : BANK_LOW_BANK_INIT / Bank Address Lower Boundary_ Initial Bank Address
    RowInitialLowBoundaryBankAddressUpperBoundary_t rowInitialLowBoundaryBankAddressUpperBoundary;// 0x44 : ROW_INIT_H_BANK_HIGH / Row Initial Low boundary_ Bank Address Upper Boundary
    InitialRowAddress0_t initialRowAddress0[2];                             // 0x48 : ROW_LOW_H_ROW_INIT_L / Initial Row Address0
    ColumnInitialAndInitialRowAddress_t columnInitialAndInitialRowAddress;  // 0x50 : COL_INIT_ROW_HIGH_L / Column Initial and Initial Row Address
    ColumnAddress_t columnAddress;                                          // 0x54 : COL_HIGH_COL_LOW / Column Address
    DataChannelDisable_t dataChannelDisable;                                // 0x58 : DATA_CTRL2 / Data Channel Disable
    uint8_t rsvd5c[4];                                                      // 0x5C : rsvd_5c / rsvd_5c
    DfiControl0_t dfiControl0;                                              // 0x60 : DFI_CTRL0 / DFI Control 0
    DfiStatus0_t dfiStatus0;                                                // 0x64 : DFI_STATUS0 / DFI Status 0
    DfiTiming0AndDfiTiming1_t dfiTiming0AndDfiTiming1;                      // 0x68 : DFI_TIMING1_0 / DFI Timing 0 and DFI Timing 1
    uint8_t rsvd6c[4];                                                      // 0x6C : rsvd_6c / rsvd_6c
    LoopbackControlSignal_t loopbackControlSignal;                          // 0x70 : LOOPBACK_CTRL / LOOPBACK Control signal
    LoopbackMask0ForAddrCmdLoopback_t loopbackMask0ForAddrCmdLoopback[2];   // 0x74 : DTE_ADCM_LPBK_MSK_1_0 / Loopback mask 0 for ADDR_CMD Loopback
    uint8_t rsvd7c[132];                                                    // 0x7C : rsvd_7c / rsvd_7c
    TestEngineInstruction01_t testEngineInstruction01[32];                  // 0x100 : INSTR_0_INSTR_1 / Test Engine Instruction 0_1
    uint8_t rsvd180[128];                                                   // 0x180 : rsvd_180 / rsvd_180
    uint32_t defectReportEntry0ForDataChannel00Dq0310;                      // 0x200 : DEFECT_DQ0_31_0 / Defect Report Entry 0 for Data Channel 00
    uint32_t defectReportEntry1ForDataChannel01Dq06332;                     // 0x204 : DEFECT_DQ0_63_32 / Defect Report Entry 1 for Data Channel 01
    uint32_t defectReportEntry3ForDataChannel02Dq09564;                     // 0x208 : DEFECT_DQ0_95_64 / Defect Report Entry 3 for Data Channel 02
    uint32_t defectReportEntry4ForDataChannel03Dq012796;                    // 0x20C : DEFECT_DQ0_127_96 / Defect Report Entry 4 for Data Channel 03
    uint8_t rsvd210[4];                                                     // 0x210 : rsvd_210 / rsvd_210
    ColNumberWhichHas0_t colNumberWhichHas0;                                // 0x214 : DEFECT_COL0_0 / COL number which has 0
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect0;      // 0x218 : DEFECT_BANK0_ROW / Bank and Row number which has defect0
    EccDefect0_t eccDefect0;                                                // 0x21C : DEFECT_ECC0 / ECC defect0
    uint32_t defectReportEntry0ForDataChannel10Dq1310;                      // 0x220 : DEFECT_DQ1_31_0 / Defect Report Entry 0 for Data Channel 10
    uint32_t defectReportEntry1ForDataChannel11Dq16332;                     // 0x224 : DEFECT_DQ1_63_32 / Defect Report Entry 1 for Data Channel 11
    uint32_t defectReportEntry3ForDataChannel12Dq19564;                     // 0x228 : DEFECT_DQ1_95_64 / Defect Report Entry 3 for Data Channel 12
    uint32_t defectReportEntry4ForDataChannel13Dq112796;                    // 0x22C : DEFECT_DQ1_127_96 / Defect Report Entry 4 for Data Channel 13
    uint8_t rsvd230[4];                                                     // 0x230 : rsvd_230 / rsvd_230
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect1;                    // 0x234 : DEFECT_COL1_0 / COL number which has defect1
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect1;      // 0x238 : DEFECT_BANK1_ROW / Bank and Row number which has defect1
    EccDefect0_t eccDefect1;                                                // 0x23C : DEFECT_ECC1 / ECC defect1
    uint32_t defectReportEntry0ForDataChannel20Dq2310;                      // 0x240 : DEFECT_DQ2_31_0 / Defect Report Entry 0 for Data Channel 20
    uint32_t defectReportEntry1ForDataChannel20Dq26332;                     // 0x244 : DEFECT_DQ2_63_32 / Defect Report Entry 1 for Data Channel 20
    uint32_t defectReportEntry3ForDataChannel20Dq29564;                     // 0x248 : DEFECT_DQ2_95_64 / Defect Report Entry 3 for Data Channel 20
    uint32_t defectReportEntry4ForDataChannel20Dq212796;                    // 0x24C : DEFECT_DQ2_127_96 / Defect Report Entry 4 for Data Channel 20
    uint8_t rsvd250[4];                                                     // 0x250 : rsvd_250 / rsvd_250
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect2;                    // 0x254 : DEFECT_COL2_0 / COL number which has defect2
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect2;      // 0x258 : DEFECT_BANK2_ROW / Bank and Row number which has defect2
    EccDefect0_t eccDefect2;                                                // 0x25C : DEFECT_ECC2 / ECC defect2
    uint32_t defectReportEntry0ForDataChannel30Dq3310;                      // 0x260 : DEFECT_DQ3_31_0 / Defect Report Entry 0 for Data Channel 30
    uint32_t defectReportEntry1ForDataChannel30Dq36332;                     // 0x264 : DEFECT_DQ3_63_32 / Defect Report Entry 1 for Data Channel 30
    uint32_t defectReportEntry3ForDataChannel30Dq39564;                     // 0x268 : DEFECT_DQ3_95_64 / Defect Report Entry 3 for Data Channel 30
    uint32_t defectReportEntry4ForDataChannel30Dq312796;                    // 0x26C : DEFECT_DQ3_127_96 / Defect Report Entry 4 for Data Channel 30
    uint8_t rsvd270[4];                                                     // 0x270 : rsvd_270 / rsvd_270
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect3;                    // 0x274 : DEFECT_COL3_0 / COL number which has defect3
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect3;      // 0x278 : DEFECT_BANK3_ROW / Bank and Row number which has defect3
    EccDefect0_t eccDefect3;                                                // 0x27C : DEFECT_ECC3 / ECC defect3
    uint32_t defectReportEntry0ForDataChannel40Dq4310;                      // 0x280 : DEFECT_DQ4_31_0 / Defect Report Entry 0 for Data Channel 40
    uint32_t defectReportEntry1ForDataChannel40Dq46332;                     // 0x284 : DEFECT_DQ4_63_32 / Defect Report Entry 1 for Data Channel 40
    uint32_t defectReportEntry3ForDataChannel40Dq49564;                     // 0x288 : DEFECT_DQ4_95_64 / Defect Report Entry 3 for Data Channel 40
    uint32_t defectReportEntry4ForDataChannel40Dq412796;                    // 0x28C : DEFECT_DQ4_127_96 / Defect Report Entry 4 for Data Channel 40
    uint8_t rsvd290[4];                                                     // 0x290 : rsvd_290 / rsvd_290
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect4;                    // 0x294 : DEFECT_COL4_0 / COL number which has defect4
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect4;      // 0x298 : DEFECT_BANK4_ROW / Bank and Row number which has defect4
    EccDefect0_t eccDefect4;                                                // 0x29C : DEFECT_ECC4 / ECC defect4
    uint32_t defectReportEntry0ForDataChannel50Dq5310;                      // 0x2A0 : DEFECT_DQ5_31_0 / Defect Report Entry 0 for Data Channel 50
    uint32_t defectReportEntry1ForDataChannel50Dq56332;                     // 0x2A4 : DEFECT_DQ5_63_32 / Defect Report Entry 1 for Data Channel 50
    uint32_t defectReportEntry3ForDataChannel50Dq59564;                     // 0x2A8 : DEFECT_DQ5_95_64 / Defect Report Entry 3 for Data Channel 50
    uint32_t defectReportEntry4ForDataChannel50Dq512796;                    // 0x2AC : DEFECT_DQ5_127_96 / Defect Report Entry 4 for Data Channel 50
    uint8_t rsvd2b0[4];                                                     // 0x2B0 : rsvd_2b0 / rsvd_2b0
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect5;                    // 0x2B4 : DEFECT_COL5_0 / COL number which has defect5
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect5;      // 0x2B8 : DEFECT_BANK5_ROW / Bank and Row number which has defect5
    EccDefect0_t eccDefect5;                                                // 0x2BC : DEFECT_ECC5 / ECC defect5
    uint32_t defectReportEntry0ForDataChannel60Dq6310;                      // 0x2C0 : DEFECT_DQ6_31_0 / Defect Report Entry 0 for Data Channel 60
    uint32_t defectReportEntry1ForDataChannel60Dq66332;                     // 0x2C4 : DEFECT_DQ6_63_32 / Defect Report Entry 1 for Data Channel 60
    uint32_t defectReportEntry3ForDataChannel60Dq69564;                     // 0x2C8 : DEFECT_DQ6_95_64 / Defect Report Entry 3 for Data Channel 60
    uint32_t defectReportEntry4ForDataChannel60Dq612796;                    // 0x2CC : DEFECT_DQ6_127_96 / Defect Report Entry 4 for Data Channel 60
    uint8_t rsvd2d0[4];                                                     // 0x2D0 : rsvd_2d0 / rsvd_2d0
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect6;                    // 0x2D4 : DEFECT_COL6_0 / COL number which has defect6
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect6;      // 0x2D8 : DEFECT_BANK6_ROW / Bank and Row number which has defect6
    EccDefect0_t eccDefect6;                                                // 0x2DC : DEFECT_ECC6 / ECC defect6
    uint32_t defectReportEntry0ForDataChannel70Dq7310;                      // 0x2E0 : DEFECT_DQ7_31_0 / Defect Report Entry 0 for Data Channel 70
    uint32_t defectReportEntry1ForDataChannel70Dq76332;                     // 0x2E4 : DEFECT_DQ7_63_32 / Defect Report Entry 1 for Data Channel 70
    uint32_t defectReportEntry3ForDataChannel70Dq79764;                     // 0x2E8 : DEFECT_DQ7_95_64 / Defect Report Entry 3 for Data Channel 70
    uint32_t defectReportEntry4ForDataChannel70Dq712796;                    // 0x2EC : DEFECT_DQ7_127_96 / Defect Report Entry 4 for Data Channel 70
    uint8_t rsvd2f0[4];                                                     // 0x2F0 : rsvd_2f0 / rsvd_2f0
    ColNumberWhichHasDefect1_t colNumberWhichHasDefect7;                    // 0x2F4 : DEFECT_COL7_0 / COL number which has defect7
    BankAndRowNumberWhichHasDefect0_t bankAndRowNumberWhichHasDefect7;      // 0x2F8 : DEFECT_BANK7_ROW / Bank and Row number which has defect7
    EccDefect0_t eccDefect7;                                                // 0x2FC : DEFECT_ECC7 / ECC defect7
} DteVail1Ebla_t;

COMPILE_ASSERT(offsetof(DteVail1Ebla_t,mainControlAndLoopControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,initialPatternLowAndHighForExampleTheSeedOfARandomPattern)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,miscellaneous)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming0PatternSelectionDmSelection)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming1AndDramTiming2)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming3DramTiming4)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming5DramTiming6)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming7DramTiming8)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming9DramTiming10)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dramTiming11DramTiming12)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,modeRegister0ExtendedModeRegister1)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,extendedModeRegister23)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,modeRegisterReadValueLpddr2Lpddr3Lpddr4Only)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,bankAddressLowerBoundaryInitialBankAddress)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,rowInitialLowBoundaryBankAddressUpperBoundary)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,columnInitialAndInitialRowAddress)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,columnAddress)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dataChannelDisable)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dfiControl0)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dfiStatus0)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,dfiTiming0AndDfiTiming1)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,loopbackControlSignal)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel00Dq0310)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel01Dq06332)==0x204,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel02Dq09564)==0x208,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel03Dq012796)==0x20C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,colNumberWhichHas0)==0x214,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel10Dq1310)==0x220,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel11Dq16332)==0x224,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel12Dq19564)==0x228,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel13Dq112796)==0x22C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel20Dq2310)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel20Dq26332)==0x244,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel20Dq29564)==0x248,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel20Dq212796)==0x24C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel30Dq3310)==0x260,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel30Dq36332)==0x264,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel30Dq39564)==0x268,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel30Dq312796)==0x26C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel40Dq4310)==0x280,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel40Dq46332)==0x284,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel40Dq49564)==0x288,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel40Dq412796)==0x28C,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel50Dq5310)==0x2A0,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel50Dq56332)==0x2A4,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel50Dq59564)==0x2A8,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel50Dq512796)==0x2AC,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel60Dq6310)==0x2C0,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel60Dq66332)==0x2C4,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel60Dq69564)==0x2C8,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel60Dq612796)==0x2CC,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry0ForDataChannel70Dq7310)==0x2E0,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry1ForDataChannel70Dq76332)==0x2E4,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry3ForDataChannel70Dq79764)==0x2E8,"check register structure offset");
COMPILE_ASSERT(offsetof(DteVail1Ebla_t,defectReportEntry4ForDataChannel70Dq712796)==0x2EC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile DteVail1Ebla_t rDte; ///< 0x11005000
