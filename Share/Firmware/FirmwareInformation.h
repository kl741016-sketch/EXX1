// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file FirmwareInformation.h
*
* The firmware informations.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "FirmwareRevision.h"
#include "FirmwareImageDataTypes.h"
#include "stdint.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define cFirmwareIdentifier      0x5A             ///< Identifier for Firmware and Loader
#define FW_INFO_VERSION          1                ///< FW_INFO_DATA structure version, increase by 1 when structure changed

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
/// DO NOT EDIT OR REORDER THESE VALUES. ONLY ADD NEW VALUES TO THE END OF THE LIST.
typedef enum FwInforParamType_t
{
    cParameterUnused = 0,
    cSerialFlashFormatType,
    cSoc,
    cSocRevision,

    cNumberOfParameters
} FwInforParamType_t;

typedef __unaligned struct FirmwareInformationParameter_t
{
    FwInforParamType_t type : 32;
    uint32_t           value;
} FirmwareInformationParameter_t;

/// please DO NOT change the sequence before firmwareRevision,
/// timestamp and checkSum should be inserted in MvTool.py
#define DEFINE_FIRMWARE_INFORMATION(TYPE_NAME, NUMBER_OF_PARAMETERS)                         \
    typedef __unaligned struct TYPE_NAME                                                     \
    {                                                                                        \
        uint8_t                        timeStamp[32];                                        \
        uint8_t                        identifier;                                           \
        uint8_t                        version;                                              \
        uint16_t                       sizeInBytes;                                          \
        uint8_t                        firmwareRevision[8];                                  \
        uint8_t                        svnRevision[6];                                       \
        uint8_t                        internalFwVersion[8];                                 \
        uint32_t                       fwVerRsvd;                                            \
        uint8_t                        macAddress[8];                                        \
        uint32_t                       numberOfParameters;                                   \
        FirmwareInformationParameter_t parameters[NUMBER_OF_PARAMETERS];                     \
        uint32_t                       reserved:24;                                          \
        uint8_t                        checkSum;                                             \
    } TYPE_NAME;                                                                             \
    COMPILE_ASSERT((sizeof(TYPE_NAME) % 4) == 0, "fw information data must be 4 byte aligned!!!")


#define INSTANTIATE_FIRMWARE_INFORMATION(NAME, VERSION, ...)                                 \
    DEFINE_FIRMWARE_INFORMATION(NAME##_t, VA_ARGS_NUM(__VA_ARGS__) / 2);                     \
                                                                                             \
    NAME##_t NAME =                                                                          \
    {                                                                                        \
        .identifier                      = 0x6B,                                             \
        .version                         = VERSION,                                          \
        .sizeInBytes                     = sizeof(NAME),                                     \
        .firmwareRevision                = FW_REVISION,                                      \
        .svnRevision                     = _SRC_REV_,                                        \
        .internalFwVersion               = INTER_FW_REV,                                     \
        .numberOfParameters              = VA_ARGS_NUM(__VA_ARGS__) / 2,                     \
        .parameters                      =                                                   \
        {                                                                                    \
            __VA_ARGS__                                                                      \
        },                                                                                   \
        .checkSum                        = 0,                                                \
    }

// define 1 default structure
DEFINE_FIRMWARE_INFORMATION(FirmwareInformation_t, 1);

// image header, contains BHR and FW_INFO_DATA
typedef __unaligned struct ImageHeader_t
{
    BootRomHeader_t       header;
    FirmwareInformation_t firmwareInformation;
} ImageHeader_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
FirmwareInformation_t* FirmwareInformation_GetFirmwareInfoPtr(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
