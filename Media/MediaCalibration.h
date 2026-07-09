// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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
//! @file MediaCalibration.h
//! @brief Header file for Media Calibration.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalDsm.h"
#include "Media.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
typedef enum MediaCalOpcode_t
{
    // Below opcodes are used with in Boundary scan DllSweep
    cMediaCalNandPhyPad = 0,                        ///< NAND PHY PAD calibration
    cMediaCalNandPhyDll,                            ///< NAND PHY DLL calibration
    cMediaCalNandPhyDqs,                            ///< NAND PHY DQS calibration
    cMediaCalNandZq,                                ///< NAND ZQ calibration
    cMediaCalNandDccTraining,                       ///< NAND DCC Training
    cMediaCalNandReadDqTraining,                    ///< NAND Read DQ Training
    cMediaCalNandWriteDqTraining,                   ///< NAND Write DQ Training
}MediaCalOpcode_t;

#define cChannelSweep           (0)
#define cCeSweep                (1)
#define cLunSweep               (2)
#define cSetXferSpeed           (0x10)
#define cSetSocDriveStrength    (0x11)
#define cSetSocOdt              (0x12)
#define cSetPhySels             (0x13)
#define cSetNandDriveStrength   (0x14)
#define cSetNandOdt             (0x15)
#define cWriteBuffer            (0x16)
#define cSetAllParams           (0x17)
#define cGetXferSpeed           (0x20)
#define cGetSocDriveStrength    (0x21)
#define cGetSocOdt              (0x22)
#define cGetPhySels             (0x23)
#define cGetNandDriveStrength   (0x24)
#define cGetNandOdt             (0x25)
#define cReadBuffer             (0x26)
#define cGetAllParams           (0x27)
#define cWriteReadCompare       (0x28)
#define cOptionHelp             (0x30)
#define cSetFeatureByLun        (0x40)
#define cGetFeatureByLun        (0x41)
#define cSingleLunDccTraining   (0x42)
#define cReadDqTrainingDllsw    (0x43)
#define cWriteDqTrainingDllsw   (0x44)
#define cDllSwConfigureOdt      (0x45)
#define cDllSwSetFeature        (0x46)
#define cDllSwGetFeature        (0x47)
#define cWriteDqTrainingRxDllsw (0x48)
#define cZQCalibrationShort     (0x49)
#define cDllSwEnableOdt         (0x50)
#define cDllSwDisableOdt        (0x51)
#define cOptionUnknown          (cDllSwDisableOdt + 1)

#define DLLSWEEP_UNC                     (-1)
#define DLLSWEEP_WINDOW_CENTER           (-2)
#define DLLSWEEP_WINDOW_HORIZANTAL       (-3)
#define DLLSWEEP_WINDOW_VERTICAL         (-4)
#define DLLSWEEP_CURRENT_SETTING         (-5)
#define DRIVE_STRENGTH_INCREMENT         (0x2)
#define ALL_LUNS                         (0xF)
#define ALL_CES                          (0xF)

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
extern const uint8_t  cMaxPhase;
extern const uint8_t  cMaxSocOdt;
extern const uint8_t  cMinSocDriverStrength;
extern const uint8_t  cMaxSocDriverStrength;
extern const uint8_t  cDeltaSocDriverStrength;
extern const uint8_t  cNandIfSpeedMin;  ///< Minimum Spped supported by NAND
extern const uint8_t  cNandIfSpeedMax;  ///< Max Spped supported by NAND
extern const uint8_t  cNandIfWriteSpeed;  ///< Write Speed
extern const int      cIntmax;
extern const uint8_t  cOdtShift;
extern const uint8_t  cOdtMask;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief Media Calibaration Command structure.

typedef union
{
    uint32_t dw[6];
    struct
    {
        // dw 0
        uint32_t opCode                         :8;  ///< [07:00] OP Code
        uint32_t channel                        :16; ///< [23:08] channel mask
        uint32_t RSVD0_DW0                      :8;  ///< [31:24] reserved

        // dw 1
        uint32_t ceStart                        :8;  ///< [07:00] CE Start
        uint32_t ceEnd                          :8;  ///< [15:08] CE End
        uint32_t lunStart                       :8;  ///< [23:16] Lun start
        uint32_t lunEnd                         :8;  ///< [31:24] Lun end

        // dw 2
        uint32_t nandOdtStart                   :4;  ///< [03:00] Nand ODT start
        uint32_t nandOdtEnd                     :4;  ///< [07:04] Nand ODT end
        uint32_t nandDrvEndVal                  :4;  ///< [11:08] End Value of the Nand driver strength
        uint32_t nandDrvStartVal                :4;  ///< [15:12] Start Value of the Nand driver strength
        uint32_t socOdtStart                    :4;  ///< [19:16] SOC ODT Start
        uint32_t socOdtEnd                      :4;  ///< [23:20] SOC ODT End
        uint32_t socDrvStartVal                 :4;  ///< [27:24] Soc driver strength start value
        uint32_t socDrvEndVal                   :4;  ///< [31:28] Soc driver strength End value

        // dw 3
        uint32_t ifSpeedStart                   :8;  ///< [07:00] NAND Interface Speed start
        uint32_t ifSpeedEnd                     :8;  ///< [15:08] NAND Interface Speed end
        uint32_t RSVD0_DW3                      :16; ///< [31:16] Reserved for the future

        // dw 4
        uint32_t phSelStart                     :6;  ///< [05:00] Start PhySel Range
        uint32_t phSelEnd                       :6;  ///< [11:06] End PhySel Range
        uint32_t UartPrintEn                    :1;  ///< [   12] Uart print Enable
        uint32_t printErrEn                     :1;  ///< [   13] Uart print Error correction info in eye
        uint32_t debugEn                        :1;  ///< [   14] Debug Enable
        uint32_t UartPrintEdgeErrorEn           :1;  ///< [   15] Print Edge error
        uint32_t enableRandData                 :1;  ///< [   16] Enable random data pattern to tunning DLL
        uint32_t writeAndReadAtSpeed            :1;  ///< [   17] Writes and reads at same speed if set.
        uint32_t scramble                       :1;  ///< [   18] Scrambler
        uint32_t fullscan                       :1;  ///< [   19] scan mode -- Full or Boundary scan
        uint32_t RSVD0_DW4                      :12; ///< [31:20] reserved

        // dw 5
        uint32_t dataPattern                    :32; ///< [31: 0] Data pattern to transfer

    };
} MediaCalCmd_t;

typedef union
{
    uint32_t dw;
    struct
    {
        // dw 0
        uint32_t NT_DQ_DQS_OUTPUT               :4;  ///< [03:00] Non-Target ODT Value for DQ, DQS output
        uint32_t NT_DQ_DQS_INPUT                :4;  ///< [07:04] Non-Target ODT Value for DQ, DQS input
        uint32_t NT_RE_INPUT                    :4;  ///< [11:08] Non-Target ODT Value for RE input
        uint32_t PIN_DQ_DQS_INPUT               :4;  ///< [15:12] ODT Value for DQ, DQS input (With ODT pin)
        uint32_t RESERVED0                      :4;  ///< [19:16] Reserved
        uint32_t PIN_RE_INPUT                   :4;  ///< [23:20] ODT Value for RE input (With ODT pin)
        uint32_t PIN_DQ_DQS_OUTPUT              :4;  ///< [27:24] ODT Value for DQ, DQS output (with ODT Pin)
        uint32_t RESERVED1                      :2;  ///< [29:08] Reserved
        uint32_t ODT_PIN_ENABLE                 :1;  ///< [30:30] WP/ODT ModeSelection
        uint32_t NT_ODT_ENABLE                  :1;  ///< [31:31] Non-Target ODT Flag for ODT Pin
    };
} EnhancedOdt_t;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
#if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
// void BoundaryScanDllSweep(MediaCalCmd_t *pCmd);
void InitCalBuffer(void);
void BoundaryScanDll(void);
#endif
