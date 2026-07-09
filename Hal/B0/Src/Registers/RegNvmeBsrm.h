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
//! @brief NVME_BSRM Registers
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
        uint32_t ARBMODE                     :2;      ///<BIT [1:0] ArbMode
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} BsrmCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCEREADPERR               :2;      ///<BIT [1:0] ForceReadPerr
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD0
        uint32_t IGNORREADPERR               :1;      ///<BIT [4] IgnorReadPerr
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVD1
        uint32_t GBMSEL                      :2;      ///<BIT [9:8] GbmSel
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD2
    } b;
} BsrmCtrl_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZERORIZESTART               :1;      ///<BIT [0] ZerorizeStart
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD0
    } b;
} BsrmCmd_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ZERORIZEDONE                :1;      ///<BIT [0] ZerorizeDone
        uint32_t RSVD_1_15                   :15;     ///<BIT [15:1] RSVD2
        uint32_t CPUACCSTATE                 :3;      ///<BIT [18:16] CpuAccState
        uint32_t RSVD_19_23                  :5;      ///<BIT [23:19] RSVD1
        uint32_t AHBACCSTATE                 :5;      ///<BIT [28:24] AhbAccState
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] RSVD0
    } b;
} BsrmEngStatus_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :16;     ///<BIT [15:0] Counter
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCiabmCnt_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DECNUM                      :16;     ///<BIT [15:0] DecNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCiabmCntDec_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCNUM                      :16;     ///<BIT [15:0] IncNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCiabmCntInc_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :16;     ///<BIT [15:0] Counter
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmCnt_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DECNUM                      :16;     ///<BIT [15:0] DecNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmCntDec_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCNUM                      :16;     ///<BIT [15:0] IncNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmCntInc_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :16;     ///<BIT [15:0] Counter
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCirbmCnt_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DECNUM                      :16;     ///<BIT [15:0] DecNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCirbmCntDec_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INCNUM                      :16;     ///<BIT [15:0] IncNum
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCirbmCntInc_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD                   :16;     ///<BIT [15:0] Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmTimer_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD                   :16;     ///<BIT [15:0] Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmThres_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCiabmGbm_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCabmGbm_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmPrbmGbm_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmRdrbmGbm_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmDtdbmGbm_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmBadbmGbm_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCcbmGbm_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCirbmGbm_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEMLOCK                     :1;      ///<BIT [0] MemLock
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} BsrmAccCtrl_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERRADDR                     :16;     ///<BIT [15:0] ErrAddr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmAccStatus0_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERRSTATUS                   :2;      ///<BIT [1:0] ErrStatus
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} BsrmAccStatus1_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PARITY                      :7;      ///<BIT [6:0] Parity
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} BsrmAccStatusPar_t;

/// @brief 0x9C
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
} BsrmMonSel_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDR                        :16;     ///<BIT [15:0] Addr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmIndAccAddr_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GBM                         :16;     ///<BIT [15:0] Gbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmAbbmGbm_t;

/// @brief 0xDC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VBM                         :16;     ///<BIT [15:0] Vbm
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BsrmCirbmVbm_t;

/// @brief 0xE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DONE                        :1;      ///<BIT [0] Done
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} BsrmDirCabm0Done_t;

typedef struct
{
    BsrmCfg_t bsrmCfg;                                                      // 0x0 : BSRM_CFG / BSRM_CFG
    BsrmCtrl_t bsrmCtrl;                                                    // 0x4 : BSRM_CTRL / BSRM_CTRL
    BsrmCmd_t bsrmCmd;                                                      // 0x8 : BSRM_CMD / BSRM_CMD
    BsrmEngStatus_t bsrmEngStatus;                                          // 0xC : BSRM_ENG_STATUS / BSRM_ENG_STATUS
    uint8_t rsvd10[16];                                                     // 0x10 : rsvd_10 / rsvd_10
    BsrmCiabmCnt_t bsrmCiabmCnt;                                            // 0x20 : BSRM_CIABM_CNT / BSRM_CIABM_CNT
    BsrmCiabmCntDec_t bsrmCiabmCntDec;                                      // 0x24 : BSRM_CIABM_CNT_DEC / BSRM_CIABM_CNT_DEC
    BsrmCiabmCntInc_t bsrmCiabmCntInc;                                      // 0x28 : BSRM_CIABM_CNT_INC / BSRM_CIABM_CNT_INC
    uint8_t rsvd2c[4];                                                      // 0x2C : rsvd_2c / rsvd_2c
    BsrmCcbmCnt_t bsrmCcbmCnt;                                              // 0x30 : BSRM_CCBM_CNT / BSRM_CCBM_CNT
    BsrmCcbmCntDec_t bsrmCcbmCntDec;                                        // 0x34 : BSRM_CCBM_CNT_DEC / BSRM_CCBM_CNT_DEC
    BsrmCcbmCntInc_t bsrmCcbmCntInc;                                        // 0x38 : BSRM_CCBM_CNT_INC / BSRM_CCBM_CNT_INC
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    BsrmCirbmCnt_t bsrmCirbmCnt;                                            // 0x40 : BSRM_CIRBM_CNT / BSRM_CIRBM_CNT
    BsrmCirbmCntDec_t bsrmCirbmCntDec;                                      // 0x44 : BSRM_CIRBM_CNT_DEC / BSRM_CIRBM_CNT_DEC
    BsrmCirbmCntInc_t bsrmCirbmCntInc;                                      // 0x48 : BSRM_CIRBM_CNT_INC / BSRM_CIRBM_CNT_INC
    uint8_t rsvd4c[4];                                                      // 0x4C : rsvd_4c / rsvd_4c
    BsrmCcbmTimer_t bsrmCcbmTimer;                                          // 0x50 : BSRM_CCBM_TIMER / BSRM_CCBM_TIMER
    BsrmCcbmThres_t bsrmCcbmThres;                                          // 0x54 : BSRM_CCBM_THRES / BSRM_CCBM_THRES
    uint8_t rsvd58[8];                                                      // 0x58 : rsvd_58 / rsvd_58
    BsrmCiabmGbm_t bsrmCiabmGbm;                                            // 0x60 : BSRM_CIABM_GBM / BSRM_CIABM_GBM
    BsrmCabmGbm_t bsrmCabmGbm;                                              // 0x64 : BSRM_CABM_GBM / BSRM_CABM_GBM
    BsrmPrbmGbm_t bsrmPrbmGbm;                                              // 0x68 : BSRM_PRBM_GBM / BSRM_PRBM_GBM
    BsrmRdrbmGbm_t bsrmRdrbmGbm;                                            // 0x6C : BSRM_RDRBM_GBM / BSRM_RDRBM_GBM
    BsrmDtdbmGbm_t bsrmDtdbmGbm;                                            // 0x70 : BSRM_DTDBM_GBM / BSRM_DTDBM_GBM
    BsrmBadbmGbm_t bsrmBadbmGbm;                                            // 0x74 : BSRM_BADBM_GBM / BSRM_BADBM_GBM
    BsrmCcbmGbm_t bsrmCcbmGbm;                                              // 0x78 : BSRM_CCBM_GBM / BSRM_CCBM_GBM
    BsrmCirbmGbm_t bsrmCirbmGbm;                                            // 0x7C : BSRM_CIRBM_GBM / BSRM_CIRBM_GBM
    BsrmAccCtrl_t bsrmAccCtrl;                                              // 0x80 : BSRM_ACC_CTRL / BSRM_ACC_CTRL
    BsrmAccStatus0_t bsrmAccStatus0;                                        // 0x84 : BSRM_ACC_STATUS0 / BSRM_ACC_STATUS0
    BsrmAccStatus1_t bsrmAccStatus1;                                        // 0x88 : BSRM_ACC_STATUS1 / BSRM_ACC_STATUS1
    uint8_t rsvd8c[4];                                                      // 0x8C : rsvd_8c / rsvd_8c
    BsrmAccStatusPar_t bsrmAccStatusPar;                                    // 0x90 : BSRM_ACC_STATUS_PAR / BSRM_ACC_STATUS_PAR
    uint32_t bsrmAccStatusDw0;                                              // 0x94 : BSRM_ACC_STATUS_DW0 / BSRM_ACC_STATUS_DW0
    uint8_t rsvd98[4];                                                      // 0x98 : rsvd_98 / rsvd_98
    BsrmMonSel_t bsrmMonSel;                                                // 0x9C : BSRM_MON_SEL / BSRM_MON_SEL
    BsrmIndAccAddr_t bsrmIndAccAddr;                                        // 0xA0 : BSRM_IND_ACC_ADDR / BSRM_IND_ACC_ADDR
    uint32_t bsrmIndAccData;                                                // 0xA4 : BSRM_IND_ACC_DATA / BSRM_IND_ACC_DATA
    uint32_t bsrmIndAccMask;                                                // 0xA8 : BSRM_IND_ACC_MASK / BSRM_IND_ACC_MASK
    uint8_t rsvdAc[4];                                                      // 0xAC : rsvd_ac / rsvd_ac
    BsrmAbbmGbm_t bsrmAbbmGbm;                                              // 0xB0 : BSRM_ABBM_GBM / BSRM_ABBM_GBM
    uint8_t rsvdB4[40];                                                     // 0xB4 : rsvd_b4 / rsvd_b4
    BsrmCirbmVbm_t bsrmCirbmVbm;                                            // 0xDC : BSRM_CIRBM_VBM / BSRM_CIRBM_VBM
    uint8_t rsvdE0[4];                                                      // 0xE0 : rsvd_e0 / rsvd_e0
    uint32_t bsrmDirCabm0Idx;                                               // 0xE4 : BSRM_DIR_CABM0_IDX / BSRM_DIR_CABM0_IDX
    BsrmDirCabm0Done_t bsrmDirCabm0Done;                                    // 0xE8 : BSRM_DIR_CABM0_STATUS / BSRM_DIR_CABM0_DONE
} NvmeBsrm_t;

COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCtrl)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCmd)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmEngStatus)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCiabmCnt)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCiabmCntDec)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCiabmCntInc)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmCnt)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmCntDec)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmCntInc)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCirbmCnt)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCirbmCntDec)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCirbmCntInc)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmTimer)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmThres)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCiabmGbm)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCabmGbm)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmPrbmGbm)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmRdrbmGbm)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmDtdbmGbm)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmBadbmGbm)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCcbmGbm)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCirbmGbm)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAccCtrl)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAccStatus0)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAccStatus1)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAccStatusPar)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAccStatusDw0)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmMonSel)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmIndAccAddr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmIndAccData)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmIndAccMask)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmAbbmGbm)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmCirbmVbm)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmDirCabm0Idx)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeBsrm_t,bsrmDirCabm0Done)==0xE8,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeBsrm_t rNvmeBsrm; ///< 0x15016000
extern volatile NvmeBsrm_t rNvmeBsrmFpp; ///< 0xF5016000
