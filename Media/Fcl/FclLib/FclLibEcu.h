// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file FclLibEcu.h
//! @brief Header file for Middle ECU.
//!
//=============================================================================

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "HalEcu.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define MAX_LDPC_SCH_NAME_LEN        5                                  ///< Max LDPC scheduler name length
#define MAX_SUPPORT_LDPC_SCH_CNT     4                                  ///< Max support LDPC scheduler count
#define ERASE_PAGE_DETECTION_THR     0x64                               ///< Erae page detection threshold 500
#define ERROR_OVER_LIMIT_THR         0x3FF                              ///< Error over-limit threshold
#define MAX_ECU_FMT_CNT              0x20                               ///< The max support number of ECU au format
#define MEDIA_AIC_GT                 0x3                                ///< ECU AU ID convert granularity value

/// NPD Patrol Read OverLimit Threshold
#define NPD_G2_OVER_LIMIT_THR        0xA0                               ///< Error over-limit threshold Parity: 468/threshold: 160
#define NPD_H3_OVER_LIMIT_THR        0x96                               ///< Error over-limit threshold Parity: 456/threshold: 160
#define NPD_I4_OVER_LIMIT_THR        0x96                               ///< Error over-limit threshold Parity: 444/threshold: 160
#define NPD_O5_OVER_LIMIT_THR        0x82                               ///< Error over-limit threshold Parity: 372/threshold: 160

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief Selected LDPC Scheduler information.
typedef struct
{
    uint8_t pSchName[MAX_LDPC_SCH_NAME_LEN];                          ///< The name of Scheduler.
    uint16_t nParitySize;                                             ///< Parity size
    uint32_t *pEncBuf;                                                ///< Encoder Scheduler buffer pointer.
    uint32_t nEncSize;                                                ///< Encoder Scheduler buffer size. Unit is DWORD.
    uint32_t *pDecBuf;                                                ///< Decoder Scheduler buffer pointer.
    uint32_t nDecSize;                                                ///< Decoder Scheduler buffer size. Unit is DWORD.
} FclLibEcuLdpcSchInfo_t;

/// @brief Selected LDPC Scheduler Manager
typedef struct
{
    uint32_t index;                                                  ///< LDPC scheduler index.
    FclLibEcuLdpcSchInfo_t pLdpcSchInfo[MAX_SUPPORT_LDPC_SCH_CNT];   ///< LDPC scheduler information.
} FclLibEcuLdpcSchManager_t;

/// @brief ECU AU format manager
typedef struct
{
    uint32_t hlbaMpeccSepMode                                   :1;  ///< HLBA & MPECC separate mode
    uint32_t mpeccEnable                                        :2;  ///< MPECC enable for host data and system data. bit0:Host data; bit1:system data
    uint32_t hlbaLocation                                       :1;  ///< Host LBA locarion.
    uint32_t hlbaSizeSel                                        :2;  ///< HLBA size select
    uint32_t hlbaHandMode                                       :2;  ///< HLBA handling mode
    uint32_t mediaMetadataSize                                  :9;  ///< Media metadata size
    uint32_t aicGranularity                                     :3;  ///< AU ID convert granularity
    uint32_t cwNumPerAu                                         :2;  ///< The codeworad number of each AU
    uint32_t rsvd_dw0                                           :10; ///< Rserved
    uint16_t ecuFmtXferSize;                                         ///< Effective AU transfer size
    uint16_t ecuFmtHlbuSize;                                         ///< HLBU size
} FcllibEcuAuFmtMgr_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
