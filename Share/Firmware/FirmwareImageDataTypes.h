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
#pragma once

/***********************************************************************************
 *                                                                                 *
 *  Dependencies                                                                   *
 *                                                                                 *
 ***********************************************************************************/
#include <stdint.h>

//-----------------------------------------------------------------------------
//  Data type definitions:
//-----------------------------------------------------------------------------

typedef enum ATTR_PACKED FirmwareImageType_t
{
   cFirmwareImage_Obsolete = 0,         // Obsolute firmware image type
   cFirmwareImage_Loader,               // Loader image
   cFirmwareImage_Main,                 // Main firmware image
   cNumberOfFirmwareImages,             // Number of seperate firware image types
   cFirmwareImage_Firmware,             // Firmware image type, this can either be main or nand firmware
   cFirmwareImage_Combined,             // Combined firmware image type; containing loader and nand firmware
   cFirmwareImage_Unknown               // Unknown fw image
} FirmwareImageType_t;

/// Data types in serial flash
typedef enum SerialFlashDataType_t
{
    cSerialFlash_Loader = 0,               ///< Loader
    cSerialFlash_MainFirmware,             ///< Main Firmware
    cSerialFlash_InfoPage,                 ///< Info page
    cSerialFlash_NandSetTable,             ///< NAND_SET table
    cSerialFlash_MiscFeature,              ///< Misc feature
    cSerialFlash_ExpansionRom,             ///< Expansion Rom
    cSerialFlash_NumberOfTypes,            ///< number of serial flash data types
    cSerialFlash_InvalidType               ///< invalid type
} SerialFlashDataType_t;

typedef enum ATTR_PACKED BootMode_t
{
    cBootMode_SpiNor = 0,
    cBootMode_Uart,
    cBootMode_NvmeOverPcie,
    cBootMode_Unknown,
} BootMode;
/// pointer to a void function
typedef void (ExecutionAddress_t)(void);

/// Firmware image header
typedef struct ATTR_PACKED BootRomHeader_t
{
    // type             name                byte order
    uint8_t             blockID;            //0
    uint8_t             blockAttribute;     //1
    FirmwareImageType_t imageType;          //2
    bool                containsFwInfoData; //3, 0: image does not contain FW_INFO_DATA, 1: image contains FW_INFO_DATA after BHR
    uint32_t            blockSize;          //4-7
    uint32_t            packetSize;         //8-11
    uint32_t            sourceAddress;      //12-15
    uint32_t            destinationAddr;    //16-19
    ExecutionAddress_t* pExecutionAddr;     //20-23
    uint32_t            rsvd1;              //24-27
    uint16_t            rsvd2;              //28-29
    uint8_t             platform;           //30
    uint8_t             checkSum;           //31
} BootRomHeader_t;
COMPILE_ASSERT(sizeof(BootRomHeader_t) == 32, "Incorrect size");

/// Firmware segment header
/// Note: If you change the structures below, you need to change PackSegs.exe too.
typedef struct SegmentHeader_t
{
    uint8_t   segmentNum;
    union
    {
        uint8_t   all;
        struct
        {
            uint8_t crcPresent : 1;
            uint8_t reservred  : 7;
        } b;
    } flags;
    uint8_t   chksum;
    uint8_t   crc;
    uint32_t  sourceOffset;
    uint32_t  destinationAddr;
    uint32_t  segmentSize;
    uint32_t  readOnlySize;
} SegmentHeader_t;
COMPILE_ASSERT(sizeof(SegmentHeader_t) == 20, "Incorrect size");

// firmware information data structure, put right after BHR in image
// Determines the number of arguments from a __VA_ARGS__ variable amount of parameters passed to a macro
#define VA_ARGS_NUM(...) (VA_ARGS_NUM_IMPL(__VA_ARGS__, 16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1))
#define VA_ARGS_NUM_IMPL(_1,_2,_3,_4,_5,_6,_7,_8,_9,_10,_11,_12,_13,_14,_15,_16, N, ...) (N)

//-----------------------------------------------------------------------------
//  Constant definitions:
//-----------------------------------------------------------------------------
