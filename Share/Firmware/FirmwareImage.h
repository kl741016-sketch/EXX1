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
#include "ErrorCodes.h"
#include "FirmwareImageDataTypes.h"
#include "TimBlock.h"
#include "BuildCommon.h"
#include "FwConfig.h"

//-----------------------------------------------------------------------------
//  Constant definitions:
//-----------------------------------------------------------------------------

#define DFW_TAG_NAND_BOOT           DWTAG2HEX('N', 'A', 'N', 'D')
#define DFW_TAG_NOR_BOOT            DWTAG2HEX('N', 'O', 'R', ' ')

#define FWSIGN_NONE                     0
#define FWSIGN_RSA3                     1
#define FWSIGN_AES                      2

enum
{
    DFW_NVME_SLOT1      = 1,
    DFW_NVME_SLOT2,
    DFW_NVME_SLOT_NUM = DFW_NVME_SLOT2,
};

enum
{
    DFW_AREA_NOR   = 0x0,
    DFW_AREA_NAND,
    DFW_AREA_NUM
};

#if (DFW_TRACELOG_ENABLE == TRUE)
enum
{
    DFW_FWIMG_DOWNLOAD = 1,
    DFW_ONEBIN_DECODE,
    DFW_VERIFY_RCV_BIN,
    DFW_VERIFY_BOOT_BIN,
    DFW_GET_BOOT_BIN_SIZE,
    DFW_UPDT_IMG_HEADER,
    DFW_UPDT_LOADER,
    DFW_UPDT_FCL,
    DFW_UPDT_MAIN,
};

enum
{
    DFW_ERR_NONE = 0,
    DFW_ERR_FWACT_PTR,
    DFW_ERR_ONEBIN_SIZE,
    DFW_ERR_TAG_MISMATCH,
    DFW_ERR_DWPD,
    DFW_ERR_MODEL_TYPE,
    DFW_ERR_TCG_TYPE,
    DFW_ERR_FW_CTRLVER,
    DFW_ERR_ILLEAGAL_DRV,
    DFW_ERR_SOC_MISMATCH,
    DFW_ERR_BYTENUM,
    DFW_ERR_CRC,
    DFW_ERR_SEGMENT_FAIL,
    DFW_ERR_SAVE2NOR,
    DFW_ERR_COMPARE_FAIL,
    DFW_ERR_CHECKSUM,
    DFW_ERR_FLASH_READ,
    DFW_ERR_IMAGE,
    DFW_ERR_BIN_SIZE,
    DFW_ERR_FW_VERSION,
    DFW_ERR_TAR_NAME,
};
#endif

#if (CHK_FW_TYPE(FW_DNLD) || _MEDIA_ == MEDIA_DRAM)
    #define NAND_BOOT_ENABLE         (FALSE)
#else
    #define NAND_BOOT_ENABLE         (TRUE)
#endif
//-----------------------------------------------------------------------------
//  Data type definitions:
//-----------------------------------------------------------------------------
#define SECTOR_SIZE_DOWNFW          512  // MUST be synchronized with GUI.

typedef bool (*PlpStatusHandle)(uint32_t);

/// @brief parameters for firmware activation
typedef union
{
    U32 all;
    struct
    {
        U32    download    :1;
        U32    bootNewFw   :1;
        U32    actFwLater  :1;
        U32    actFwNow    :1;
        U32    forceUpdate :1;
        U32    allUpdate   :1;
        U32    nandProgram :1;
        U32    fwSignCheck :1;
        U32    slot        :3;
        U32    ca          :2;
        U32    skipFwChk   :1;
        U32    ImageExist  :1;
        U32    skipDownFw  :1;
        U32    rsvd        :16;
    }b;
} DfwActFlag_t;
COMPILE_ASSERT(sizeof(DfwActFlag_t) == sizeof(uint32_t), "DfwActFlag_t size ERROR");

typedef struct DfwModule_t{
    CSTR     tarName;
    uint8_t  len;
    uint32_t tag;
    uint32_t version;
    uint32_t addr;
    uint32_t sectorCnt;
    Error_t (*pFunc)(uint8_t *pBuff, DfwActFlag_t *pActFlag, struct DfwModule_t *pModule, PlpStatusHandle plpGetStatus);
}DfwModule_t;

#if (DFW_TRACELOG_ENABLE == TRUE)
typedef struct TraceLogDFWStatus_t{
    uint32_t  step;
    uint32_t  compareData0;
    uint32_t  compareData1;
    uint32_t  error;
} TraceLogDFWStatus_t;

typedef struct TraceLogDFWOneBinInfo_t{
    uint32_t  buffAddr;             // download oneBin file buffer address
    uint32_t  size;                 // oneBin file size
    uint32_t  mainTag;              // tag of oneBin file
    uint32_t  drvCapacity;          // drive capatity got by numDie
    uint32_t  binStartAddr;         // address of bin after decode
    uint32_t  binEndAddr;           // address of bin after decode
    uint32_t  binSize;              // size of bin after decode
} TraceLogDFWOneBinInfo_t;
#endif
//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

/**
 *  Writes a binary to non-volatile memory.
 *
 *  @param[in]  pCodeBuffer  pointer to code buffer
 *  @param[in]  codeSize     code size in byte count
 *  @param[in]  type         Type of the binary
 *  @return     error code
 */
Error_t FirmwareImage_Update(uint8_t* pBuffer, uint32_t bufferSize, FirmwareImageType_t type);

/**
 *  Compares the firmware in Ram with the one in serial flash
 *  When succeed the two firmwares are the same.
 *
 *  @return   true if passed, false otherwise.
**/
bool FirmwareImage_CheckFirmwareIntegrity(void);

/**
 *  Checks if the header is a valid firmware header
 *
 *  @param[in] pBhr   Pointer to the header
 *  @param[in] type   Firmware type to be checked
 *  @return   true if passed, false otherwise.
**/
bool FirmwareImage_IsValidHeader(const BootRomHeader_t* pBhr, FirmwareImageType_t type);

/**
 *  Reads the firmware image from flash into a temporary buffer
 *  it still needs to be unpacked before it can be executed
 *
 *  @param[in/out] pFirmwareImageBuffer  Buffer to store the firmware image
 *
 *  @return   true if passed, false otherwise.e
 */
bool FirmwareImage_ReadFirmwareImage(void* const pFirmwareImageBuffer);

/**
 *  Checks if a fw image is complete.
 *
 *  @param[in]  pBuffer      pointer to buffer containing the firmware
 *  @param[in]  bufferSize   size in byte count
 *  @param[in]  type         type of the binary
 *  @return     true if the image is a complete fw image, false otherwise
 */
bool FirmwareImage_IsImageComplete(uint8_t* pBuffer, uint32_t bufferSize, FirmwareImageType_t type);

/**
 *  Get the firmware image type corresponding a serial flash type
 *
 *  @param[in] serialFlashType   Serial flash data type
 *  @return     matching firmware image type
**/
FirmwareImageType_t FirmwareImage_GetType(SerialFlashDataType_t serialFlashType);

/**
 *  Returns the maximum firmware image size.
 *
 *  @param[in]  type         type of the firmware image
 *  @return     maximum firmware image size
 */
uint32_t FirmwareImage_GetMaximumSize(FirmwareImageType_t type);

/**
 *  Reads and executes the firmware from serial flash
 *
 *  @return     true if passed, false otherwise.
 */
bool FirmwareImage_ReadAndExecuteFirmware(void);

/**
 *  Get the serial flash data type
 *
 *  @param[in]  type    firmware Image Type, maybe Loader, MainFirmware...
 *  @return     serial flash data type
**/
SerialFlashDataType_t FirmwareImage_GetSerialFlashDataType(FirmwareImageType_t type);

/**
 *  Unpacks the fw from memory buffer to final location.
 *  After this function succeeded the firmware can be started using
 *  ExecutionAddress as the starting point
 *
 *  @param[in]   pFirmwareBuffer   Buffer with the firmware
 *  @param[out]  pSegHdr           Pointer to the segment header
 *  @param[out]  segCount          Pointer to the number of segments
 *  @return   error code
**/
bool FirmwareImage_GetSegmentInformation(void* const pFirmware, SegmentHeader_t const ** const ppSegHdr, uint16_t* const psegCount);

/**
 *  Gets a header pointer based on its sequence in the firmware image
 *
 *  @param[in]   pFirmwareImageBuffer   Pointer firmware image
 *  @param[in]   SegmentNumber          Number of the header to get
 *  @param[in]   pFirstSegHdr           Pointer to the first segment
 *  @param[out]  ppSegmentHeader_t        Pointer to the requested segment
 *  @return   error code
**/
bool FirmwareImage_GetSegmentHeader(void* const pFirmwareBuffer, uint16_t SegmentNumber, SegmentHeader_t const* pFirstSegHdr, SegmentHeader_t const** ppSegmentHeader_t);

/**
 *  Checks the image type.
 *
 *  @param[in] FirmwareBuffer   Firmware image buffer
 *  @return    image type
 */
FirmwareImageType_t GetImageType(uint8_t* pImage);


uint32_t BootImage_GetSegmentNum(uint8_t* pBootImage);
uint32_t FirmwareImage_UpdataImageHeader(uint8_t* pBuffer, uint32_t offset);
uint32_t FirmwareImage_GetBootBinSize(uint8_t* pBuffer);

bool BootImage_GetSegmentHeader(uint8_t* pBootImage, uint16_t SegmentNumber, TimLoadImage_t** loadHeader, bool checkSum, uint32_t* FwLength, uint32_t* FW_Start, uint8_t Cal_FwLength);
bool BootImage_GetCtrlHeader(uint8_t* pBootImage, TimCoreControl_t** ctrlHdr);

bool CheckChecksumU32(uint32_t address, uint32_t dwSize, uint32_t check);
bool GetImageHeader(TimHeader_t** timHdr, TimLoadImage_t** loadHdr, TimHashImage_t** hashHdr, TimCoreControl_t** ctrlHdr, uint8_t seg, uint8_t* pBuff);

bool    FirmwareImage_CheckFwCrc(uint8_t* pBuffer);
Error_t FirmwareImage_SaveToNor(uint32_t addrdest, uint8_t* pAddrSrc, uint32_t size);
Error_t FirmwareImage_VerifyBootBin(uint8_t* pBuffer);
// Error_t FirmwareImage_Download(uint8_t* pReceiveBuf, uint32_t fwSize, DfwActFlag_t* pActFlag);
Error_t FirmwareImage_Download(uint8_t *pReceiveBuf, uint32_t fwSize, DfwActFlag_t *pActFlag, PlpStatusHandle plpGetStatus);
Error_t FirmwareImage_UpdateLoader(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus);

#if (LOADER == DISABLE)
Error_t FirmwareImage_Download_1Bin(uint8_t* pReceiveBuf, uint32_t fwSize, DfwActFlag_t* pActFlag, PlpStatusHandle plpGetStatus);
Error_t FirmwareImage_GetCorrespondBin(uint32_t *pReceiveBuf, uint32_t *fwSize, DfwActFlag_t *pActFlag);
#endif
