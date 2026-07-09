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
//! @file FclLibNfid.h
//! @brief Header file for NFID.
//!
//=============================================================================

#pragma once

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "BuildPkg.h"
#include "HalClock.h"
#include "HalNfid.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
//Clock ratio between NFID Channel Engine clock and NAND PHY clock.
//0: 1:2
//1: 1:4
#define CLOCK_RATIO                      1

/* Needs to check the installation of external vref voltage divider resisters on the board
Bravera SC5 EVB board( MF1_2501_F1 ) assigns R54 and R55 to NAND external Vref voltage divider.
Vref value is 50% of VDDFIO_SOC.If those resister were not installed, use internal VDAC*/
#define NAND_PHY_EXT_VDAC_USED               1              ///< External VDAC is used


/////////*CHIP ID FORMAT*////////
#define CHIP_ID_LOG_SIZE  496
#define LOT_NO1_OFFEST    0x112
#define LOT_NO2_OFFEST    0x113
#define LOT_NO3_OFFEST    0x114
#define LOT_NO4_OFFEST    0x115
#define LOT_NO5_OFFEST    0x116
#define LOT_NO6_OFFEST    0x117
#define LOT_NO7_OFFEST    0x118
#define LOT_NO8_OFFEST    0x119
#define LOT_NO9_OFFEST    0x11a
#define LOT_NO10_OFFEST   0x11b
#define LOT_NO11_OFFEST   0x11c
#define LOT_NO12_OFFEST   0x11d
#define LOT_NO13_OFFEST   0x11e
#define WAF_NO1_OFFEST    0x129
#define WAF_NO2_OFFEST    0x12a
#define XADD_MAP1_OFFEST  0x12b
#define XADD_MAP2_OFFEST  0x12c
#define YADD_MAP1_OFFEST  0x12d
#define YADD_MAP2_OFFEST  0x12e
#define PARAM_VER1_OFFEST 0x135
#define PARAM_VER2_OFFEST 0x136
#define PARAM_VER3_OFFEST 0x137
#define PARAM_VER4_OFFEST 0x138
#define PROG_VER1_OFFEST  0x13a
#define PROG_VER2_OFFEST  0x13b
#define PROG_VER3_OFFEST  0x13c
#define PROG_VER4_OFFEST  0x13d
#define PROG_VER5_OFFEST  0x13e
#define PROG_VER6_OFFEST  0x13f
#define PROG_VER7_OFFEST  0x140
#define PROG_VER8_OFFEST  0x141
#define PROG_VER9_OFFEST  0x142
//////////////////////////////////

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint8_t socDrv;           ///< Soc Driver strength
    uint8_t cmdOdt;           ///< Command Syb-PHY ODT value
    uint8_t reOdt;            ///< REB Sub-PHY ODT value
    //uint8_t weOdt;          ///< WEB Sub-PHY ODT value    //TODO Need to confirm whether remove in Bravera SC5.
    uint8_t dataOdt;          ///< Data(DQ/DQS) Syb-PHY ODT value
    uint8_t phsel0;           ///< DLL Phase select(QS falling edge delay cell for DQ)
    uint8_t phsel1;           ///< DLL Phase select(QS rising edge delay cell for DQ)

    uint8_t zp;               ///< ZP Value for P/N Driver Per Finger Drive Strength
    uint8_t zn;               ///< ZN Value for P/N Driver Per Finger Drive Strength
    uint8_t zpnOdt;           ///< ZPNODT Value for ODT Driver Per Finger Drive Strength
    uint8_t reserved[3];      ///< 32bit align
}FclLibNfidNandPhyInfo_t;

/// Nand Address for Manual IO
typedef struct
{
    uint32_t        channel     :4;                          ///< Channel address
    uint32_t        ce          :4;                          ///< CE address
    uint32_t        volume      :4;                          ///< Volume address
    uint32_t        lun         :4;                          ///< Lun address
    uint32_t        reserved    :16;
} ManualIoAddress_t;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

// Error_t FclLib_ManualIoSetFeature(const ManualIoAddress_t* pNandAddr, uint32_t cmd, uint32_t featureAddr, uint8_t const* pValue);
// Error_t FclLib_ManualIoGetFeature(const ManualIoAddress_t* pNandAddr, uint32_t cmd, uint32_t featureAddr, uint8_t* pValue);
// Error_t FclLib_ManualIoZQCalibration(ManualIoAddress_t* pNandAddr, uint32_t cmd);
Error_t FclLib_ManualIoDefaultReadLevel_TLC(ManualIoAddress_t* pNandAddr, int8_t* pAReadLevelByDie);
Error_t NandPhyInit(uint32_t ch, uint32_t powerOnMode, NandPhyClockFreq_t freqMhz);
Error_t ManualIoWriteCommand(const ManualIoAddress_t* pNandAddr, uint32_t cmd);
Error_t HalNfid_FillOneByteManualIoData(uint32_t channel, uint32_t data);

Error_t ManualIoWriteAddress(const ManualIoAddress_t* pNandAddr, uint8_t address);
Error_t ManualIoWriteData(const ManualIoAddress_t* pNandAddr, uint8_t data);
Error_t ManualIoReadData(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t ManualIoNandReadStatus(const ManualIoAddress_t* pNandAddr, uint32_t* pStatus);
void ManualIoDisable(const ManualIoAddress_t* pNandAddr);
Error_t ManualIoReadDataPinLow(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t ManualIoReadDataPinHigh(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t Pkg_UROM_Read_ChipID(ManualIoAddress_t* pNandAddr,uint8_t*bufaddr);
Error_t ManualIoWritreDataTriggerbyWE(const ManualIoAddress_t* pNandAddr, uint32_t cmd);
// Error_t Pkg_Defective_BBCheck(ManualIoAddress_t* pNandAddr, uint32_t lun, uint32_t plane);

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
Error_t Pkg_DistributionRead(ManualIoAddress_t *pNandAddr, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute);
Error_t Pkg_Column_Diagnosis(ManualIoAddress_t *pNandAddr, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute, uint32_t dacVal);
#endif

NandPhyClockFreq_t InitNandPhyInfo(uint32_t ifSpeed);

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern FclLibNfidNandPhyInfo_t gNfidNandPhyInfo[MAX_HW_CHANNEL_NUM];

