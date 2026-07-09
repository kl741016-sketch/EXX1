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
//NVME_CREG Registers structure definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARBMODE                     :2;      ///<BIT [1:0] ArbMode
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD1
        uint32_t ZERORIZEMODE                :1;      ///<BIT [4] ZerorizeMode
        uint32_t THROUNDMODE                 :1;      ///<BIT [5] ThRoundMode
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD0
    } b;
} CregCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCEREADPERR               :2;      ///<BIT [1:0] ForceReadPerr
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD1
        uint32_t IGNORREADPERR               :2;      ///<BIT [5:4] IgnorReadPerr
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD0
    } b;
} CregCtrl_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZERORIZESTART               :1;      ///<BIT [0] ZerorizeStart
        uint32_t CXTRESTORESTART             :1;      ///<BIT [1] CxtRestoreStart
        uint32_t CXTSAVESTART                :1;      ///<BIT [2] CxtSaveStart
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVD1
        uint32_t AHBSHNSTART                 :1;      ///<BIT [4] AhbShnStart
        uint32_t RSVD_5                      :1;      ///<BIT [5] RSVD2
        uint32_t THNXTRNDSTART               :1;      ///<BIT [6] ThNxtRndStart
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD0
    } b;
} CregCmd_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZERORIZEDONE                :1;      ///<BIT [0] ZerorizeDone
        uint32_t CXTSTATUS                   :3;      ///<BIT [3:1] CxtStatus
        uint32_t AHBSHNDONE                  :1;      ///<BIT [4] AhbShnDone
        uint32_t RSVD_5                      :1;      ///<BIT [5] RSVD2
        uint32_t THNXTRNDDONE                :1;      ///<BIT [6] ThNxtRndDone
        uint32_t RSVD_7_15                   :9;      ///<BIT [15:7] RSVD1
        uint32_t CPUACCSTATE                 :7;      ///<BIT [22:16] CpuAccState
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVD0
        uint32_t HOSTACCSTATE                :8;      ///<BIT [31:24] HostAccState
    } b;
} CregEngStatus_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :2;      ///<BIT [1:0] Size
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD0
    } b;
} CregFuncRgnSize_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :16;     ///<BIT [15:0] Size
        uint32_t MODE                        :1;      ///<BIT [16] Mode
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD
    } b;
} CregMsixTs_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :3;      ///<BIT [2:0] Counter
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} CregErrFifoCnt_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_15                   :16;     ///<BIT [15:0] RSVD1
        uint32_t FTS                         :11;     ///<BIT [26:16] FTS
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVD0
    } b;
} CregQal_t;

/// @brief 0x450
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEMLOCK                     :1;      ///<BIT [0] MemLock
        uint32_t MEMMODE                     :1;      ///<BIT [1] MemMode
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} CregAccCtrl_t;

/// @brief 0x458
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERRSTATUS                   :2;      ///<BIT [1:0] ErrStatus
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} CregAccStatus1_t;

/// @brief 0x460
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PARITY                      :8;      ///<BIT [7:0] Parity
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CregAccStatusRpar_t;

/// @brief 0x46C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT0                     :3;      ///<BIT [2:0] Select0
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] RSVD0
        uint32_t SELECT1                     :3;      ///<BIT [10:8] Select1
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] RSVD1
        uint32_t SELECT2                     :3;      ///<BIT [18:16] Select2
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] RSVD2
        uint32_t SELECT3                     :3;      ///<BIT [26:24] Select3
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] RSVD3
    } b;
} CregMonSel_t;

/// @brief 0x470
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FQID                        :16;     ///<BIT [15:0] FQID
        uint32_t FID                         :12;     ///<BIT [27:16] FID
        uint32_t VLDBIT                      :1;      ///<BIT [28] VldBit
        uint32_t QIDMSK                      :1;      ///<BIT [29] QidMsk
        uint32_t FIDMSK                      :1;      ///<BIT [30] FidMsk
        uint32_t CAMSEL                      :1;      ///<BIT [31] CamSel
    } b;
} CregCamSearch_t;

/// @brief 0x474
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDR                        :16;     ///<BIT [15:0] Addr
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] RSVD
        uint32_t MATCH                       :1;      ///<BIT [31] Match
    } b;
} CregCamResult_t;

/// @brief 0x478
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HOSTADDR                    :14;     ///<BIT [13:0] HostAddr
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD1
        uint32_t HOSTWRITEEN                 :1;      ///<BIT [16] HostWriteEn
        uint32_t HOSTREADEN                  :1;      ///<BIT [17] HostReadEn
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] RSVD0
    } b;
} CregNvmRsvd_t;

typedef struct
{
    CregCfg_t cregCfg;                                                      // 0x0 : CREG_CFG / CREG_CFG
    CregCtrl_t cregCtrl;                                                    // 0x4 : CREG_CTRL / CREG_CTRL
    CregCmd_t cregCmd;                                                      // 0x8 : CREG_CMD / CREG_CMD
    CregEngStatus_t cregEngStatus;                                          // 0xC : CREG_ENG_STATUS / CREG_ENG_STATUS
    CregFuncRgnSize_t cregFuncRgnSize;                                      // 0x10 : CREG_FUNC_RGN_SIZE / CREG_FUNC_RGN_SIZE
    uint8_t rsvd14[8];                                                      // 0x14 : rsvd_14 / rsvd_14
    CregMsixTs_t cregMsixTs;                                                // 0x1C : CREG_MSIX_TS / CREG_MSIX_TS
    uint8_t rsvd20[16];                                                     // 0x20 : rsvd_20 / rsvd_20
    CregErrFifoCnt_t cregErrFifoCnt;                                        // 0x30 : CREG_ERR_FIFO_CNT / CREG_ERR_FIFO_CNT
    uint32_t cregErrFifoDw[2];                                              // 0x34 : CREG_ERR_FIFO_DW0 / CREG_ERR_FIFO_DW0
    uint32_t contextManagerTimerValue;                                      // 0x3C : CREG_MGR_TIMER / Context manager Timer Value
    CregQal_t cregQal[34];                                                  // 0x40 : CREG_QAL / CREG_QAL
    uint8_t rsvdC8[904];                                                    // 0xC8 : rsvd_c8 / rsvd_c8
    CregAccCtrl_t cregAccCtrl;                                              // 0x450 : CREG_ACC_CTRL / CREG_ACC_CTRL
    uint32_t cregAccStatus0Erraddr;                                         // 0x454 : CREG_ACC_STATUS0 / CREG_ACC_STATUS0
    CregAccStatus1_t cregAccStatus1;                                        // 0x458 : CREG_ACC_STATUS1 / CREG_ACC_STATUS1
    uint8_t rsvd45c[4];                                                     // 0x45C : rsvd_45c / rsvd_45c
    CregAccStatusRpar_t cregAccStatusRpar;                                  // 0x460 : CREG_ACC_STATUS_PAR / CREG_ACC_STATUS_RPAR
    uint32_t cregAccStatusDw[2];                                            // 0x464 : CREG_ACC_STATUS_DW0 / CREG_ACC_STATUS_DW0
    CregMonSel_t cregMonSel;                                                // 0x46C : CREG_MON_SEL / CREG_MON_SEL
    CregCamSearch_t cregCamSearch;                                          // 0x470 : CREG_CAM_SEARCH / CREG_CAM_SEARCH
    CregCamResult_t cregCamResult;                                          // 0x474 : CREG_CAM_RESULT / CREG_CAM_RESULT
    CregNvmRsvd_t cregNvmRsvd[4];                                           // 0x478 : CREG_NVM_RSVD0 / CREG_NVM_RSVD0
} NvmeCreg_t;

COMPILE_ASSERT(offsetof(NvmeCreg_t,cregCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregCtrl)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregCmd)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregEngStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregFuncRgnSize)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregMsixTs)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregErrFifoCnt)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregErrFifoDw)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,contextManagerTimerValue)==0x3C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregQal)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregAccCtrl)==0x450,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregAccStatus0Erraddr)==0x454,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregAccStatus1)==0x458,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregAccStatusRpar)==0x460,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregAccStatusDw)==0x464,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregMonSel)==0x46C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregCamSearch)==0x470,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregCamResult)==0x474,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCreg_t,cregNvmRsvd)==0x478,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeCreg_t rNvmeCreg; ///< 0x15000000
extern volatile NvmeCreg_t rNvmeCregFpp; ///< 0xF5000000
