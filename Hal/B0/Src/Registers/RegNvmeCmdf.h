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
//! @brief NVME_CMDF Registers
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

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OPMODE                      :1;      ///<BIT [0] OpMode
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVD4
        uint32_t SIZEMODE                    :1;      ///<BIT [4] SizeMode
        uint32_t RSVD_5_8                    :4;      ///<BIT [8:5] RSVD3
        uint32_t DESTMODE                    :1;      ///<BIT [9] DestMode
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] RSVD2
        uint32_t FOMTMODE                    :2;      ///<BIT [13:12] FomtMode
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD1
        uint32_t PAUSEONERR                  :1;      ///<BIT [16] PauseOnErr
        uint32_t RSVD_17_19                  :3;      ///<BIT [19:17] RSVD0
        uint32_t PRESETMODE                  :1;      ///<BIT [20] PresetMode
        uint32_t DUPRESETMODE                :1;      ///<BIT [21] DUPresetMode
        uint32_t NSPRESETMODE                :1;      ///<BIT [22] NSPresetMode
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVD5
        uint32_t NVME_CMDF_DW12_EN           :1;      ///<BIT [24] NVME_CMDF_DW12_EN
        uint32_t NVME_CMDF_DW13_EN           :1;      ///<BIT [25] NVME_CMDF_DW13_EN
        uint32_t RSVD_26                     :1;      ///<BIT [26] RSVD6
        uint32_t TH_PUT_FW_DU_UP_EN          :1;      ///<BIT [27] Th_Put_FW_Du_Up_En
        uint32_t DATAUNITSIZE                :4;      ///<BIT [31:28] DataUnitSize
    } b;
} CmdfCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRPCHECKENABLE              :1;      ///<BIT [0] PRPCheckEnable
        uint32_t NSIDCHECKENABLE             :1;      ///<BIT [1] NSIDCheckEnable
        uint32_t SGLCHECKENABLE              :1;      ///<BIT [2] SGLCheckEnable
        uint32_t READCMDCHECKENABLE          :1;      ///<BIT [3] ReadCMDCheckEnable
        uint32_t NSSZCHECKENABLE             :1;      ///<BIT [4] NSSZCheckEnable
        uint32_t RANGECHECKENABLE            :1;      ///<BIT [5] RangeCheckEnable
        uint32_t PSDTCHECKENABLE             :1;      ///<BIT [6] PSDTCheckEnable
        uint32_t MDTSCHECKENABLE             :1;      ///<BIT [7] MDTSCheckEnable
        uint32_t PICHECKENABLE               :1;      ///<BIT [8] PICheckEnable
        uint32_t MPTRCHECKENABLE             :1;      ///<BIT [9] MPTRCheckEnable
        uint32_t NSWPCHECKENABLE             :1;      ///<BIT [10] NSWPCheckEnable
        uint32_t NSOWNCHECKENABLE            :1;      ///<BIT [11] NSOWNCheckEnable
        uint32_t MAXNSIDCHECKENABLE          :1;      ///<BIT [12] MAXNSIDCheckEnable
        uint32_t RSVD_13_31                  :19;     ///<BIT [31:13] RSVD9
    } b;
} CmdfCmdChkEn_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t START                       :1;      ///<BIT [0] Start
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVD0
        uint32_t RESUME                      :1;      ///<BIT [4] Resume
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD1
    } b;
} CmdfCmd_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] Done
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] RSVD2
        uint32_t CTRLSTATE                   :6;      ///<BIT [21:16] CtrlState
        uint32_t RSVD_22                     :1;      ///<BIT [22] RSVD1
        uint32_t CMBSTATE                    :9;      ///<BIT [31:23] CmbState
    } b;
} CmdfEngStatus_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NVME_CMDF_DW_BITMAP_EN      :16;     ///<BIT [15:0] NVME_CMDF_DW_BITMAP_EN
        uint32_t NVME_CMDF_FW_DW_CNT         :8;      ///<BIT [23:16] NVME_CMDF_FW_DW_CNT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD
    } b;
} CmdfDwBitmapEn_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QID                         :16;     ///<BIT [15:0] QID
        uint32_t FID                         :16;     ///<BIT [31:16] FID
    } b;
} CmdfFwArbId_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FETNUM                      :17;     ///<BIT [16:0] FetNum
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD
    } b;
} CmdfFwArbNum_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_CMD_DU_WEIGHT            :4;      ///<BIT [3:0] WR_CMD_DU_WEIGHT
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVD1
        uint32_t RD_CMD_DU_WEIGHT            :4;      ///<BIT [11:8] RD_CMD_DU_WEIGHT
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD2
    } b;
} CmdfCmdDuWeight_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD                   :16;     ///<BIT [15:0] Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CmdfFetTimer_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDLEFT                     :17;     ///<BIT [16:0] CmdLeft
        uint32_t RSVD_17_23                  :7;      ///<BIT [23:17] RSVD1
        uint32_t CMDREQ                      :4;      ///<BIT [27:24] CmdReq
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD0
    } b;
} CmdfFetStatus_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZONEAPPENDOPCODE            :8;      ///<BIT [7:0] ZoneAppendOpCode
        uint32_t RSVD_8_15                   :8;      ///<BIT [15:8] RSVD0
        uint32_t ZONEMANAGRDOPCODE           :8;      ///<BIT [23:16] ZoneManagRdOpCode
        uint32_t ZONEMANAGSDOPCODE           :8;      ///<BIT [31:24] ZoneManagSdOpCode
    } b;
} CmdfZoneOpcode_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t UGPREQ                      :3;      ///<BIT [2:0] UGPreq
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVD3
        uint32_t NGPREQ                      :3;      ///<BIT [6:4] NGPreq
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD2
        uint32_t CMDREQ                      :3;      ///<BIT [10:8] CMDreq
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVD1
        uint32_t STATE                       :2;      ///<BIT [17:16] State
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVD0
    } b;
} CmdfPcieStatus_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ABORT                       :1;      ///<BIT [0] Abort
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] RSVD1
        uint32_t PARITYPOLAR                 :1;      ///<BIT [4] ParityPolar
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD0
    } b;
} CmdfAxiCtrl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ABORTDONE                   :1;      ///<BIT [0] AbortDone
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} CmdfAxiStatus_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :3;      ///<BIT [2:0] Counter
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} CmdfErrFifoCnt_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TOPSELECT0                  :3;      ///<BIT [2:0] TopSelect0
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVD0
        uint32_t AXISELECT                   :7;      ///<BIT [14:8] AxiSelect
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVD1
        uint32_t TOPSELECT1                  :3;      ///<BIT [18:16] TopSelect1
        uint32_t RSVD_19                     :1;      ///<BIT [19] RSVD2
        uint32_t TOPSELECT2                  :3;      ///<BIT [22:20] TopSelect2
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVD3
        uint32_t TOPSELECT3                  :3;      ///<BIT [26:24] TopSelect3
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVD4
    } b;
} CmdfMonSel_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDF_MAX_NSID               :16;     ///<BIT [15:0] CMDF_MAX_NSID
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CmdfMaxNsid_t;

typedef struct
{
    CmdfCfg_t cmdfCfg;                                                      // 0x0 : CMDF_CFG / CMDF_CFG
    CmdfCmdChkEn_t cmdfCmdChkEn;                                            // 0x4 : CMDF_CMD_CHK_EN / CMDF_CMD_CHK_EN
    CmdfCmd_t cmdfCmd;                                                      // 0x8 : CMDF_CMD / CMDF_CMD
    CmdfEngStatus_t cmdfEngStatus;                                          // 0xC : CMDF_ENG_STATUS / CMDF_ENG_STATUS
    CmdfDwBitmapEn_t cmdfDwBitmapEn;                                        // 0x10 : CMDF_DW_BITMAP_EN / CMDF_DW_BITMAP_EN
    CmdfFwArbId_t cmdfFwArbId;                                              // 0x14 : CMDF_FW_ARB_ID / CMDF_FW_ARB_ID
    CmdfFwArbNum_t cmdfFwArbNum;                                            // 0x18 : CMDF_FW_ARB_NUM / CMDF_FW_ARB_NUM
    CmdfCmdDuWeight_t cmdfCmdDuWeight;                                      // 0x1C : CMDF_CMD_DU_WEIGHT / CMDF_CMD_DU_WEIGHT
    CmdfFetTimer_t cmdfFetTimer;                                            // 0x20 : CMDF_FET_TIMER / CMDF_FET_TIMER
    CmdfFetStatus_t cmdfFetStatus;                                          // 0x24 : CMDF_FET_STATUS / CMDF_FET_STATUS
    uint8_t rsvd28[4];                                                      // 0x28 : rsvd_28 / rsvd_28
    CmdfZoneOpcode_t cmdfZoneOpcode;                                        // 0x2C : CMDF_ZONE_OPCODE / CMDF_ZONE_OPCODE
    uint8_t rsvd30[8];                                                      // 0x30 : rsvd_30 / rsvd_30
    CmdfPcieStatus_t cmdfPcieStatus;                                        // 0x38 : CMDF_PCIE_STATUS / CMDF_PCIE_STATUS
    uint8_t rsvd3c[8];                                                      // 0x3C : rsvd_3c / rsvd_3c
    CmdfAxiCtrl_t cmdfAxiCtrl;                                              // 0x44 : CMDF_AXI_CTRL / CMDF_AXI_CTRL
    uint8_t rsvd48[4];                                                      // 0x48 : rsvd_48 / rsvd_48
    CmdfAxiStatus_t cmdfAxiStatus;                                          // 0x4C : CMDF_AXI_STATUS / CMDF_AXI_STATUS
    uint32_t cmdfAxiBufAddr;                                                // 0x50 : CMDF_AXI_BUF_ADDR / CMDF_AXI_BUF_ADDR
    uint8_t rsvd54[12];                                                     // 0x54 : rsvd_54 / rsvd_54
    uint32_t cmdfWrCmdPresetDw[2];                                          // 0x60 : CMDF_WR_CMD_PRESET_DW0 / CMDF_WR_CMD_PRESET_DW0
    uint32_t cmdfRdCmdPresetDw[2];                                          // 0x68 : CMDF_RD_CMD_PRESET_DW0 / CMDF_RD_CMD_PRESET_DW0
    CmdfErrFifoCnt_t cmdfErrFifoCnt;                                        // 0x70 : CMDF_ERR_FIFO_CNT / CMDF_ERR_FIFO_CNT
    uint32_t cmdfErrFifoDw[2];                                              // 0x74 : CMDF_ERR_FIFO_DW0 / CMDF_ERR_FIFO_DW0
    CmdfMonSel_t cmdfMonSel;                                                // 0x7C : CMDF_MON_SEL / CMDF_MON_SEL
    CmdfMaxNsid_t cmdfMaxNsid;                                              // 0x80 : CMDF_MAX_NSID / CMDF_MAX_NSID
    uint32_t cmdfNsPresetMask;                                              // 0x84 : CMDF_NS_PRESET_MASK / CMDF NS Preset Mask
} NvmeCmdf_t;

COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfCmdChkEn)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfCmd)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfEngStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfDwBitmapEn)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfFwArbId)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfFwArbNum)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfCmdDuWeight)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfFetTimer)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfFetStatus)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfZoneOpcode)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfPcieStatus)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfAxiCtrl)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfAxiStatus)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfAxiBufAddr)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfWrCmdPresetDw)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfRdCmdPresetDw)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfErrFifoCnt)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfErrFifoDw)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfMonSel)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfMaxNsid)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCmdf_t,cmdfNsPresetMask)==0x84,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeCmdf_t rNvmeCmdf; ///< 0x15010000
extern volatile NvmeCmdf_t rNvmeCmdfFpp; ///< 0xF5010000
