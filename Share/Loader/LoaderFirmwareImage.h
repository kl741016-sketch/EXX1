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
/***********************************************************************************
*
* @file LoadFirmwareImage.h
*
* The loader firmware image file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "FirmwareImageDataTypes.h"
#include "TimBlock.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cChipRev_A0 = 0x0100,
    cChipRev_A1 = 0x0101,
    cChipRev_B0 = 0x0200,
} ChipRev_t;

typedef enum BootRomMode_t
{
    cBootRomMode_SpiNor = 0,
    cBootRomMode_Uart,
    cBootRomMode_NvmeOverPcie,
    cBootRomMode_Unknown,
} BootRomMode;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/


/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Unpacks the firmware from buffer

    @param[in]  pFirmwareImageBuffer    Buffer of the firmware

    @return     bool                    return true if passed, false otherwise.
**/
//-----------------------------------------------------------------------------
BootRomMode GetBootMode(void);

bool FirmwareImage_UnpackFirmware(void* const pFirmwareImageBuffer, InitBootMode_t initMode);
Error_t FirmwareImage_Load(FirmwareImageType_t type, ExecutionAddress_t** pExecutionAddress);

//#if _LOADER_NAME_ == LOADER_IceLoader || _LOADER_NAME_ == LOADER_SfLoader || _LOADER_NAME_ == LOADER_MbistLoader
#if _LOADER_NAME_ == LOADER_IceLoader || _LOADER_NAME_ == LOADER_SfLoader || _LOADER_NAME_ == LOADER_MbistLoader || (LOADER == DISABLE)
bool FirmwareImage_SecondBootFromNor(InitBootMode_t initMode);
#endif

#if (_LOADER_NAME_ == LOADER_SBL)
bool FirmwareImage_BootFromNor(void);
bool FirmwareImage_BootFw(InitBootMode_t initMode);
#endif

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
