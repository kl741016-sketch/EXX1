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

/*******************************************************************************//**
 *
 *  @file        FirmwareImage.c
 *
 *  Main module of the in circuit emulator loader
 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                 *
 *  Dependencies                                                                   *
 *                                                                                 *
 ***********************************************************************************/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "BuildPkg.h"
#if (_CLUSTER_ == 2 || _CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MODULE_SECTION_DRAM
#endif

#include "SysTypes.h"
#include "FirmwareImage.h"
#include "FirmwareImageDataTypes.h"
#include "FirmwareInformation.h"
#include "Mathematics.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "Debug.h"
#include "SerialFlash.h"
#include "TimBlock.h"
#include "tar.h"
#include "HalPmu.h"
#include "MemoryMapShared.h"

#include "ErrorCodes.h"
#include "HalSflash.h"
#include "DeviceTypes.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "HalEhsmIromWrapper.h"
#include "Secure.h"
#if CHK_CODE_TYPE(CODE_BOOT)
#include "SysInfoInit.h"
#include "HalEhsmIrom.h"
#else
#include "SysInfo.h"
#endif

#include "DeviceProperty.h"
#include "TraceLogRecord.h"
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef bool (*VerifyBinaryImageFptr)(uint8_t const* pBuffer);

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static bool IsCombinedImage(uint8_t* pImage);
static uint32_t GetLoaderSize(uint8_t* pLoader);
static uint32_t GetFirmwareSize(uint8_t* pFirmware);
static Error_t UpdateFirmwareImage(uint8_t* pBuffer, uint32_t imageSize, FirmwareImageType_t type);
static Error_t UpdateCombinedImage(uint8_t* pBuffer, uint32_t bufferSize);
static Error_t VerifyImage(uint8_t const* pBuffer, uint32_t codeSize, FirmwareImageType_t type);
static bool VerifyLoaderImage(uint8_t const* pLoader);
static bool VerifyMainFirmwareImage(uint8_t const* pMainFirmware);
static bool VerifyFirmwareSegments(uint8_t const* pFirmware);
static bool VerifyPlatform(uint8_t const* pNewImage);
static bool VerifySerialFlashFormat(uint32_t serialFlashFormatVersion);
static bool VerifySoc(uint32_t soc);
static bool VerifySocRevision(uint32_t socRevision);
static Error_t WriteToSerialFlash(uint8_t* pBuffer, uint32_t codeSize, FirmwareImageType_t type);

static bool ValidateHeader(BootRomHeader_t const * const pBhr);
static bool CheckChecksum(uint32_t address, uint32_t size, uint8_t check);
static bool CompareSegment(void* pFirmwareImageBuffer, SegmentHeader_t const* pSegHdr, uint16_t SegmentToCheck);
static bool VerifyChecksum(uint8_t const* pBuffer, uint32_t size, const uint8_t actualChecksum);
static bool VerifyParameters(const FirmwareInformationParameter_t parameters[], int numberOfParameters, const FirmwareInformation_t* pBackwardsFwInfo);
static bool VerifyParameter(const FirmwareInformationParameter_t* pParameter);


static bool LoadAllSegments (void* const pFirmwareBuffer, SegmentHeader_t const * const pSegHdr, uint16_t segCount, InitBootMode_t initMode);

static Error_t FirmwareImage_UpdateFCL(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus);
static Error_t FirmwareImage_UpdateMain(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static const uint32_t cLoaderImageUnitSize  = 512;       ///< Loader size unit

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public functions
//-----------------------------------------------------------------------------
DRAM_CODE
bool FirmwareImage_GetSegmentInformation(void* const pFirmware, SegmentHeader_t const ** const ppSegHdr, uint16_t* const psegCount)
{
    BootRomHeader_t const* pBootHdr = (BootRomHeader_t*)pFirmware;
    uint32_t address = (uint32_t)pFirmware + (pBootHdr->blockSize + pBootHdr->sourceAddress);
    bool success = (bool)TRUE;

//#if (HW_TYPE == HW_TYPE_SOC)
    //if ((pBootHdr->blockSize == 0) || (pBootHdr->blockSize > SerialFlash_GetMaxSize(cSerialFlash_MainFirmware)))
//#else
    if (pBootHdr->blockSize == 0)
//#endif
    {
        Debug_Log(cLogFwImage, cLogInfo, ("Incorrect size\n"));
        success = (bool)FALSE;
    }
    else
    {
        address -= sizeof (SegmentHeader_t);
        *ppSegHdr = (SegmentHeader_t*) address;
        *psegCount = (*ppSegHdr)->segmentNum + 1;

        /// now adjust pSegHdr to point at the beginning of the segment header table
        address -= sizeof (SegmentHeader_t) * (*ppSegHdr)->segmentNum;
        *ppSegHdr = (SegmentHeader_t*) address;
    }

    return success;
}

DRAM_CODE
bool FirmwareImage_GetSegmentHeader(void* const pFirmwareImageBuffer, uint16_t SegmentNumber, SegmentHeader_t const* pFirstSegHdr, SegmentHeader_t const** ppSegmentHeader)
{
    SegmentHeader_t const* pSegmentHeader = pFirstSegHdr + SegmentNumber;
    BootRomHeader_t const* pBootHdr = REINTERPRET_CAST(BootRomHeader_t*, pFirmwareImageBuffer);

    // Debug_Log(cLogFwImage, cLogDebug, ("SegmentNumber: %d A|%X\n", SegmentNumber, pSegmentHeader));

    /// adjust segment offset for pBootHdr->sourceAddress: bootrom header + FW info data
    bool success = (bool)CheckChecksum(pSegmentHeader->sourceOffset + pBootHdr->sourceAddress + (uint32_t)pFirmwareImageBuffer, pSegmentHeader->segmentSize, pSegmentHeader->chksum);

    *ppSegmentHeader = pSegmentHeader;

    return success;
}

DRAM_CODE
bool BootImage_GetSegmentHeader(uint8_t* pBootImage, uint16_t SegmentNumber, TimLoadImage_t** loadHeader, bool checkSum, uint32_t* FwLength, uint32_t* FW_Start, uint8_t Cal_FwLength)
{
    TimHeader_t    *pTimHdr = (TimHeader_t*)pBootImage;
    TimLoadImage_t *loadHdr = (TimLoadImage_t*)(pBootImage + pTimHdr->timHeader.blockSize + (SegmentNumber * TIM_SEGMENT_OFFSET));
    TimHashImage_t *hashHdr = (TimHashImage_t*)(pBootImage + pTimHdr->timHeader.blockSize + (SegmentNumber * TIM_SEGMENT_OFFSET) + TIM_LODI_BLK_SIZE);
    uint8_t  numOfSeg = ((pTimHdr->numBlocks - 2) / 2);
    bool     success = TRUE;

    if((pTimHdr->timHeader.signatureId != TIM_SIGNATURE_HEADER) ||
       (loadHdr->timHeader.signatureId != TIM_SIGNATURE_LOAD_IMAGE) ||
       (hashHdr->timHeader.signatureId != TIM_SIGNATURE_HASH_IMAGE))
    {
        return FALSE;
    }

#if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
    if(Cal_FwLength == TRUE)
    {
        if(loadHdr->imgaeIndex == 0)
        {
            *FW_Start = loadHdr->sourceAddress;
            *FwLength = loadHdr->sourceAddress + loadHdr->imageLength;

        }
        else
        {
            *FwLength += loadHdr->imageLength;
        }
    }
#elif (_FWSIGN_ == FWSIGN_NONE)
    if (checkSum)
    {
        success = (bool)CheckChecksumU32(loadHdr->sourceAddress + (uint32_t)pBootImage, loadHdr->imageLength/4, *((U32*)hashHdr->hashData));
    }
#endif

    *loadHeader = loadHdr;

    return success;
}

DRAM_CODE
bool BootImage_GetCtrlHeader(uint8_t* pBootImage, TimCoreControl_t** ctrlHdr)
{
    TimHeader_t      *pTimHdr  = (TimHeader_t*)pBootImage;
    TimCoreControl_t *pCtrlHdr = NULL;
    uint32_t segNum;
    bool     success = FALSE;

    if(pTimHdr->timHeader.signatureId == TIM_SIGNATURE_HEADER)
    {
        segNum = ((pTimHdr->numBlocks - 2) / 2);
        pCtrlHdr = (TimCoreControl_t*)(pBootImage + pTimHdr->timHeader.blockSize + (segNum * TIM_SEGMENT_OFFSET));
    }

    if(pCtrlHdr->timHeader.signatureId == TIM_SIGNATURE_CORE_CONTROL)
    {
        *ctrlHdr = pCtrlHdr;
        success  = TRUE;
    }
    return success;
}

DRAM_CODE
uint32_t BootImage_GetSegmentNum(uint8_t* pBootImage)
{
    TimHeader_t *pTimHdr = (TimHeader_t*)pBootImage;

    if(pTimHdr->timHeader.signatureId == TIM_SIGNATURE_HEADER)
    {
        return ((uint32_t) ((pTimHdr->numBlocks - 2) / 2));
    }
    return (WORD_MASK);
}

DRAM_CODE
bool GetImageHeader(TimHeader_t** timHdr, TimLoadImage_t** loadHdr, TimHashImage_t** hashHdr, TimCoreControl_t** ctrlHdr, uint8_t seg, uint8_t* pBuff)
{
    uint8_t  loadSeg = 0, hashSeg = 0, ctrlSeg = 0;
    uint32_t timSize = 0;
    bool     success = false;
    TimBlockHeader_t *pTimBlock;

    pTimBlock = (TimBlockHeader_t*)pBuff;
    do
    {
        switch (pTimBlock->signatureId)
        {
            case TIM_SIGNATURE_HEADER:
                *timHdr = (TimHeader_t*)pTimBlock;
                timSize = (*timHdr)->signedTimSize;
                Debug_Log(cLogMonitor, cLogInfo, ("GetImageHeader: TIMH size=%X SignedSize=0x%x\n", pTimBlock->blockSize, timSize));
                break;
            case TIM_SIGNATURE_LOAD_IMAGE:
                if(loadSeg++ == seg)
                {
                    *loadHdr = (TimLoadImage_t*)pTimBlock;
                    Debug_Log(cLogMonitor, cLogInfo, ("GetImageHeader: LODI size=%X seg=%d\n", pTimBlock->blockSize, seg));
                    // Debug_Log(cLogMonitor, cLogInfo, ("Load From Offset:0x%X size=0x%X\n", (U32)(*loadHdr)->sourceAddress, (U32)(*loadHdr)->imageLength));
                }
                break;
            case TIM_SIGNATURE_HASH_IMAGE:
                if(hashSeg++ == seg)
                {
                    *hashHdr = (TimHashImage_t*)pTimBlock;
                    Debug_Log(cLogMonitor, cLogInfo, ("GetImageHeader: HSHI size=%X seg=%d\n", pTimBlock->blockSize, seg));
                }
                break;

            case TIM_SIGNATURE_CORE_CONTROL:
                if(ctrlSeg++ == seg)
                {
                    *ctrlHdr = (TimCoreControl_t*)pTimBlock;
                    Debug_Log(cLogMonitor, cLogInfo, ("GetImageHeader: CCTR size=%X seg=%d\n", pTimBlock->blockSize, seg));
                    // Debug_Log(cLogMonitor, cLogInfo, ("Excute from Core%d 0x%X\n", (*ctrlHdr)->coreID, (*ctrlHdr)->startAddress));
                }
                break;
            default:
                Debug_Log(cLogMonitor, cLogInfo, ("GetImageHeader: unknlown signature=%X size=%X\n", pTimBlock->signatureId, pTimBlock->blockSize));
                return success;
        }
        timSize -= pTimBlock->blockSize;
        pBuff   += pTimBlock->blockSize;
        pTimBlock = (TimBlockHeader_t*) pBuff;
    } while ((timSize) || ((loadSeg <= seg) && (hashSeg <= seg) && (ctrlSeg <= seg)));

    if((loadSeg >= seg) && (hashSeg >= seg) && (ctrlSeg >= seg))
    {
      Debug_Log(cLogMonitor, cLogInfo, ("Seg|%d.%d.%d\n", loadSeg, hashSeg, ctrlSeg));
      success = true;
    }

    return success;
}

//-----------------------------------------------------------------------------
/**
    Verify Download Bin
**/
//-----------------------------------------------------------------------------
DRAM_CODE
Error_t FirmwareImage_VerifyReceiveBin(uint8_t *pFwBin, uint32_t size, uint8_t force, PlpStatusHandle plpGetStatus)
{
    Error_t status = cEcNoError;
    uint32_t numberOfBytes;
    uint32_t crc32Image, crc32Buffer = 0;
    uint32_t socRevBuf, socRev;

    // for SoC Revision Check
    socRev    = HalApb_GetRevision();
    socRevBuf = *((uint32_t*)(pFwBin + size - 12));
    socRevBuf = (((socRevBuf >> 4) - 0xA) * 0x100 + SOC_REV_A0) + (socRevBuf & 0xF);

    numberOfBytes = *((uint32_t*)(pFwBin + size - 8));
    crc32Image    = *((uint32_t*)(pFwBin + size - 4));

    if (socRev != socRevBuf)
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|SoC Rev Not Match\n"));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_VERIFY_RCV_BIN;
        dfwStatus.error = DFW_ERR_SOC_MISMATCH;
        dfwStatus.compareData0 = socRev;
        dfwStatus.compareData1 = socRevBuf;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    if (numberOfBytes > size)
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|numberOfBytes:%x > size:%x\n", numberOfBytes, size));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_VERIFY_RCV_BIN;
        dfwStatus.error = DFW_ERR_BYTENUM;
        dfwStatus.compareData0 = numberOfBytes;
        dfwStatus.compareData1 = size;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    // crc32Buffer   = CalcCrc32((uint8_t*)pFwBin, numberOfBytes);

    uint8_t *pData   = pFwBin;
    uint32_t byteCnt = numberOfBytes;
    while (byteCnt)
    {
        uint32_t segSize = (byteCnt >= 0x100) ? 0x100 : byteCnt;
        crc32Buffer = CalcCrc32c((uint8_t *)pData, segSize, crc32Buffer);
        pData   += segSize;
        byteCnt -= segSize;
        if (plpGetStatus != NULL)
        {
            if (plpGetStatus(CPU_FUNC_HOST_MAIN))
            {
                return cEcPlpTriggerProsponseCommand;
            }
        }
    }

    if (crc32Image != crc32Buffer)
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|CRC32 Not Match 0x%x != 0x%x\n", crc32Image, crc32Buffer));
        status = cEcSipFirmwareDownloadCrcCheckFail;
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_VERIFY_RCV_BIN;
        dfwStatus.error = DFW_ERR_CRC;
        dfwStatus.compareData0 = crc32Image;
        dfwStatus.compareData1 = crc32Buffer;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
    }
    else
    {
        Debug_Log(cLogFwImage, cLogDebug, ("Fw CRC32 Image.Buff|0x%x.0x%x\n", crc32Image, crc32Buffer));
    }
    return status;
}

DRAM_CODE
Error_t FirmwareImage_VerifyBootBin(uint8_t* pBuffer)
{
    TimLoadImage_t *BootLoadHeader = NULL;
    Error_t status = cEcNoError;
    uint32_t index, segMax;

    segMax = BootImage_GetSegmentNum(pBuffer);

    if(segMax == WORD_MASK)  return cEcError;

    for(index = 0; index < segMax; index++)
    {
        if(!BootImage_GetSegmentHeader(pBuffer, index, &BootLoadHeader, TRUE, NULL, NULL, FALSE))
        {
            Debug_Log(cLogFwImage, cLogInfo,("Fail get Segment\n"));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_VERIFY_BOOT_BIN;
            dfwStatus.error = DFW_ERR_SEGMENT_FAIL;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }
    }
    return status;
}

DRAM_CODE
bool FirmwareImage_CheckFwCrc(uint8_t* pBuffer)
{
    BootRomHeader_t *BootRomHeader = (BootRomHeader_t*)pBuffer;
    uint32_t         crc32Image, crc32Buffer;
    uint32_t         numByte = 0;
    bool             success = false;

    numByte = BootRomHeader->blockSize + BootRomHeader->sourceAddress;

    crc32Image   = *((uint32_t*)(pBuffer + numByte));
    crc32Buffer  = CalcCrc32((uint8_t*)pBuffer, numByte);

    if (crc32Image == crc32Buffer) success = true;
    else
    {
        Debug_Log(cLogFwImage, cLogAllLevels, ("Err crc %x != %x\n", crc32Image, crc32Buffer));
    }
    return success;
}

DRAM_CODE
uint32_t FirmwareImage_UpdataImageHeader(uint8_t* pBuffer, uint32_t offset)
{
    TimHeader_t    *TimHeader      = (TimHeader_t*)pBuffer;
    TimLoadImage_t *BootLoadHeader = NULL;
    uint32_t index, segMax, size;

    size   = TimHeader->signedTimSize / sizeof(uint32_t);
    segMax = BootImage_GetSegmentNum(pBuffer);
    if(segMax == WORD_MASK)  return cEcError;

    for(index = 0; index < segMax; index++)
    {
        if(!BootImage_GetSegmentHeader(pBuffer, index, &BootLoadHeader, FALSE, NULL, NULL, FALSE))
        {
            Debug_Log(cLogFwImage, cLogError,("Fail get Segment\n"));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_UPDT_IMG_HEADER;
            dfwStatus.error = DFW_ERR_SEGMENT_FAIL;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }
        BootLoadHeader->sourceAddress += offset;
    }
    TimHeader->loadAddress = offset;
    TimHeader->checkSum32  = 0;
    TimHeader->checkSum32  = CalcSum32((uint32_t*)pBuffer, size);
    return cEcNoError;
}

DRAM_CODE
uint32_t FirmwareImage_GetBootBinSize(uint8_t* pBuffer)
{
    TimHeader_t    *TimHeader      = (TimHeader_t*)pBuffer;
    TimLoadImage_t *BootLoadHeader = NULL;
    uint32_t index, segMax, size;

    size   = TimHeader->signedTimSize;
    segMax = BootImage_GetSegmentNum(pBuffer);
    // if(segMax == WORD_MASK)  return 0;

    for(index = 0; index < segMax; index++)
    {
        if(!BootImage_GetSegmentHeader(pBuffer, index, &BootLoadHeader, FALSE, NULL, NULL, FALSE))
        {
            Debug_Log(cLogFwImage, cLogError,("Fail get Segment\n"));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_GET_BOOT_BIN_SIZE;
            dfwStatus.error = DFW_ERR_SEGMENT_FAIL;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return 0;
        }
        size += BootLoadHeader->imageLength;
    }
    return size;
}

Error_t FirmwareImage_SaveToNor(uint32_t addrdest, uint8_t* pAddrSrc, uint32_t size)
{
    Error_t  error = cEcNoError;
    uint32_t eraseAddr, blkCount, retryCnt = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    // Carefully Modify the Address of Image Address in Sflash
    blkCount = ALIGN_CEIL(size, BLOCK_SIZE_64K) / BLOCK_SIZE_64K;
    while (retryCnt)
    {
        // erase SPI before program
        error = HalSflash_Erase64KBlock(deviceId, addrdest, blkCount, retryCnt, cWaitForCompletion, pSfDevices);

        Debug_Log(cLogFwImage, cLogDebug, ("HalSflash_Erase blocks=%d error=%X\n", blkCount, error));

        error = HalSflash_Program(deviceId, (void*)pAddrSrc, addrdest, size, pSfDevices);
        Debug_Log(cLogFwImage, cLogDebug, ("HalSflash_Program address=0x%X size=0x%X error=%X\n", addrdest, size, error));

        // Compare
        if(HalSflash_Compare(deviceId, (void*)pAddrSrc, addrdest, size, pSfDevices) == cEcNoError)
        {
            Debug_Log(cLogFwImage, cLogDebug, ("CmpPass\n"));
            return cEcNoError;
        }
        else
        {
            Debug_Log(cLogFwImage, cLogError, ("CmpFail|%8x_%8x_%8x error=%X\n", addrdest, pAddrSrc, size, error));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_ERR_SAVE2NOR;
            dfwStatus.error = DFW_ERR_COMPARE_FAIL;
            dfwStatus.compareData0 = addrdest;
            dfwStatus.compareData1 = size;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            retryCnt--;
        }
    }
    return cEcError;
}

DRAM_CODE
Error_t FirmwareImage_UpdateLoader(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus)
{

    Error_t                    error = cEcNoError;


    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    TimHeader_t               *TimHeader   = (TimHeader_t*)pBuff;
    TimHeader_t                OlderTimHdr;
    uint32_t                   address, numberOfBytes;
    uint8_t                    ii;
    uint8_t                   *pDecryptedBuff;

    // Get IceLoader version
    error = HalSflash_Read(deviceId, &OlderTimHdr, pModule->addr, sizeof(TimHeader_t), pSfDevices);
    if (OlderTimHdr.uniqueID != pModule->tag)
    {
        Debug_Log(cLogFwImage, cLogWarning, ("Warning: OlderTim not exist!\n"));
        OlderTimHdr.softwareProtVersion = 0x0;

    }

    // program Loader
    if (error == cEcNoError)
    {
    #if (_FWSIGN_ == FWSIGN_AES)
        error = FwSignLib_ImgDecrypt(pBuff, SBL_State);
        //Do the AES GCM, need input AES_IV and GCM_AAD, so still save in NOR.
        pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        TimHeader = (TimHeader_t*)pDecryptedBuff;

    #elif(_FWSIGN_ == FWSIGN_RSA3)
        error = FirmwareImage_VerifyBootBin_RSA3((uint8_t*)pBuff);

    #elif (_FWSIGN_ == FWSIGN_NONE)
        error = FirmwareImage_VerifyBootBin((uint8_t*)pBuff);
    #endif
        if(error == cEcNoError)
        {
            // TODO: Need confirm update iceloader condition
            if(((TimHeader->uniqueID == pModule->tag) && (TimHeader->softwareProtVersion > OlderTimHdr.softwareProtVersion)) || pActFlag->b.forceUpdate)
            {
                Debug_Log(cLogFwImage, cLogDebug,("Burn %s Loader : from Dram address: 0x%X\n", pModule->tarName, pBuff));

                /// Pointer to the firmware image buffer.
            #if (_FWSIGN_ == FWSIGN_AES)
                numberOfBytes = FirmwareImage_GetBootBinSize((uint8_t*)pDecryptedBuff);
                numberOfBytes = numberOfBytes + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t) + sizeof(TimEncrypted_t);
            #elif (_FWSIGN_ == FWSIGN_RSA3)
                numberOfBytes = FirmwareImage_GetBootBinSize((uint8_t*)pBuff);
                numberOfBytes = numberOfBytes + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);

            #elif (_FWSIGN_ == FWSIGN_NONE)
                numberOfBytes = FirmwareImage_GetBootBinSize((uint8_t*)pBuff);
            #endif
                numberOfBytes = ALIGN_CEIL(numberOfBytes, SFLASH_SIZE_SECTOR);

                address         = pModule->addr;
                for(ii = 0; ii < 2; ii++)
                {
                    if(MEM_CMP(pModule->tarName, "IceLoader", pModule->len) == 0)
                    {
                        // Loader Header must be modified, for ROM code load from sflash 0x0000_0000 or 0x0002_0000
                        if (FirmwareImage_UpdataImageHeader(pBuff, address))
                        {
                            Debug_Log(cLogFwImage, cLogError, ("Modify: TimHeader Fail\n"));
                            return cEcError;
                        }
                    }

                    if(error == cEcNoError)
                    {
                        error = FirmwareImage_SaveToNor(address, (uint8_t*)pBuff, numberOfBytes);
                        address += (pModule->sectorCnt * SFLASH_SIZE_SECTOR);
                    }
                }

                if(error)
                {
                    Debug_Log(cLogFwImage, cLogError, ("Fail|0x%X\n", error));
                    #if (DFW_TRACELOG_ENABLE == TRUE)
                    TraceLogDFWStatus_t dfwStatus = {0};
                    dfwStatus.step  = DFW_UPDT_LOADER;
                    dfwStatus.error = DFW_ERR_SAVE2NOR;
                    TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
                    #endif
                    return error;
                }
            }
            else
            {
                Debug_Log(cLogFwImage, cLogDebug,("Skip Update ID : %x|%x Ver: %x|%x image\n", TimHeader->uniqueID, TIM_UNIQUEID_ICE, TimHeader->softwareProtVersion, OlderTimHdr.softwareProtVersion));
            }
        }
        else
        {
            Debug_Log(cLogFwImage, cLogError,("Fail: image Checksum error!\n"));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_UPDT_LOADER;
            dfwStatus.error = DFW_ERR_CHECKSUM;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return (MEM_CMP(pModule->tarName, "IceLoader", pModule->len) == 0) ? cEcSipFirmwareDownloadLoaderCheckSumFail : cEcSipFirmwareDownloadSblCheckSumFail;
        }
    }
    return error;
}
DRAM_CODE
static Error_t FirmwareImage_UpdateFCL(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus)
{
    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    FclBlockHeader_t           OldfclHeader;
    FclBlockHeader_t          *fclHeader;
    uint32_t                   address, numberOfBytes, crc32Image, crc32Buffer;
    uint8_t                    ii;
    Error_t                    error = cEcNoError;
    uint8_t                   *pDecryptedBuff;

#if (_FWSIGN_ == FWSIGN_AES)

    error = FwSignLib_ImgDecrypt(pBuff, FCL_State);
    if(error != cEcNoError)
    {
        return cEcError;
    }
    pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
    fclHeader = (FclBlockHeader_t*)pDecryptedBuff;

#elif (_FWSIGN_ == FWSIGN_RSA3)

    error  = FirmwareImage_VerifyFCL_RSA3(pBuff);
    if(error != cEcNoError)
    {
        return cEcError;
    }
    fclHeader = (FclBlockHeader_t*)pBuff;
#elif (_FWSIGN_ == FWSIGN_NONE)

    fclHeader = (FclBlockHeader_t*)pBuff;

    // Get FCL version
    error = HalSflash_Read(deviceId, &OldfclHeader, SFH_ADDR(FCL), sizeof(FclBlockHeader_t), pSfDevices);
    if (OldfclHeader.tag != pModule->tag)
    {
        Debug_Log(cLogFwImage, cLogDebug,("Warning: OlderFcl not exist! %x\n", error));
        OldfclHeader.version = 0x0;
    }

    if (error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogWarning,("Warning: Read flash error %x\n", error));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_UPDT_FCL;
        dfwStatus.error = DFW_ERR_FLASH_READ;
        dfwStatus.compareData0 = error;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return error;
    }
    crc32Image  = fclHeader->crc32;
    crc32Buffer = CalcCrc32((uint8_t*)(pBuff + sizeof(FclBlockHeader_t)), fclHeader->blkSize);
    if(crc32Image != crc32Buffer)
    {
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_UPDT_FCL;
        dfwStatus.error = DFW_ERR_CRC;
        dfwStatus.compareData0 = crc32Image;
        dfwStatus.compareData1 = crc32Buffer;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        error = cEcError;
    }
    else
    {
        error = cEcNoError;
    }
#endif

    // program FCL
    if (error == cEcNoError)
    {
        // TODO: Need confirm update iceloader condition
        if(((fclHeader->tag == pModule->tag) && (fclHeader->version > OldfclHeader.version)) || pActFlag->b.forceUpdate)
        {
            Debug_Log(cLogFwImage, cLogInfo, ("Burn %s : from address: 0x%X length: 0x%x\n", pModule->tarName, pBuff, fclHeader->blkSize));
            /// Pointer to the firmware image buffer.
        #if (_FWSIGN_ == FWSIGN_AES)
            //numberOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t) + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t) + sizeof(TimEncrypted_t);
            numberOfBytes = GetBlockSize(pBuff);

        #elif (_FWSIGN_ == FWSIGN_RSA3)
            numberOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t) + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
            D_PRINTF("[debug]fclHeader->blkSize:%x\n", numberOfBytes);
        #elif (_FWSIGN_ == FWSIGN_NONE)
            numberOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t);
        #endif
            numberOfBytes = ALIGN_CEIL(numberOfBytes, SFLASH_SIZE_SECTOR);
            address       = pModule->addr;
            for(ii = 0; ii < 2; ii++)
            {
                if(error == cEcNoError)
                {
                    error = FirmwareImage_SaveToNor(address, (uint8_t*)pBuff, numberOfBytes);
                    address += (pModule->sectorCnt * SFLASH_SIZE_SECTOR);
                }
            }

            if(error)
            {
                Debug_Log(cLogFwImage, cLogError, ("Fail|0x%X\n", error));
                #if (DFW_TRACELOG_ENABLE == TRUE)
                TraceLogDFWStatus_t dfwStatus = {0};
                dfwStatus.step  = DFW_UPDT_FCL;
                dfwStatus.error = DFW_ERR_SAVE2NOR;
                TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
                #endif
                return error;
            }
        }
        else
        {
            Debug_Log(cLogFwImage, cLogDebug,("Skip Update ID : %x Ver: %x|%x image\n", fclHeader->tag, fclHeader->version, OldfclHeader.version));
        }
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError,("Fail: Fcl Crc32 Verify Fail 0x%x != 0x%x \n", crc32Image, crc32Buffer));
    }
    return error;
}

DRAM_CODE
static Error_t FirmwareImage_UpdateMain(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus)
{
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    BootRomHeader_t           *pBootHdr   = NULL;
    ImageHeader_t             *pImageHdr  = NULL;
    uint32_t                   address, numberOfBytes, crc32Image, crc32Buffer, numberOfBytes_align, byteCnt;
    uint8_t                    ii;
    uint8_t                    slot  = pActFlag->b.slot - 1;
    uint8_t*                   pData;
    Error_t                    error = cEcNoError;
    BootRomHeader_t            *pDecryptedBuff = NULL;

#if (_FWSIGN_ == FWSIGN_AES)

    error = FwSignLib_ImgDecrypt(pBuff, Main_State);
    if(error != cEcNoError)
    {
        return error;
    }
    // pDecryptedBuff = FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size;
    // numberOfBytes = pDecryptedBuff->sourceAddress + pDecryptedBuff->blockSize;
    // numberOfBytes_align = ALIGN_CEIL(numberOfBytes, 512);
    // numberOfBytes = numberOfBytes_align + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t) + sizeof(TimEncrypted_t);
    numberOfBytes = GetBlockSize(pBuff);
#else
    pBootHdr      = (BootRomHeader_t*)pBuff;
    numberOfBytes = pBootHdr->sourceAddress + pBootHdr->blockSize;

    if ((pBootHdr->imageType != cFirmwareImage_Main) || (pBootHdr->blockSize == 0))
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|Fw imageType|%d blockSize|0x%x Error\n", pBootHdr->imageType, pBootHdr->blockSize));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_UPDT_MAIN;
        dfwStatus.error = DFW_ERR_IMAGE;
        dfwStatus.compareData0 = pBootHdr->imageType;
        dfwStatus.compareData1 = pBootHdr->blockSize;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    crc32Image  = *((uint32_t*)(pBuff + numberOfBytes));  
    crc32Buffer = 0;
    pData = pBuff;
    byteCnt = numberOfBytes;
    while (byteCnt)
    {
        uint32_t segSize = (byteCnt >= 0x100) ? 0x100 : byteCnt;
        crc32Buffer = CalcCrc32c((uint8_t *)pData, segSize, crc32Buffer);
        pData += segSize;
        byteCnt -= segSize;
        if (plpGetStatus != NULL)
        {
            if (plpGetStatus(CPU_FUNC_HOST_MAIN))
            {
                return cEcPlpTriggerProsponseCommand;
            }
        }
    }

    if (crc32Image != crc32Buffer)
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|Fw CRC32 Not Match 0x%x != 0x%x\n", crc32Image, crc32Buffer));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_UPDT_MAIN;
        dfwStatus.error = DFW_ERR_CRC;
        dfwStatus.compareData0 = crc32Image;
        dfwStatus.compareData1 = crc32Buffer;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogDebug, ("FwImage CRC32|%x\n", crc32Buffer));
    }
#if (_FWSIGN_ == FWSIGN_RSA3)
    numberOfBytes_align = ALIGN_CEIL(numberOfBytes, 512);
    error = FirmwareImage_VerifyMain_RSA3((uint8_t*)pBuff, numberOfBytes_align);
    if(error != cEcNoError)
    {
        return error;
    }
    numberOfBytes = numberOfBytes_align + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
#endif
    numberOfBytes = numberOfBytes + 4; // Program crc32
#endif
    Debug_Log(cLogFwImage, cLogInfo, ("ImageDownload Addr|0x%X Size|%X\n", pBuff, numberOfBytes));

    if(numberOfBytes < (SI_PAYLOAD_SIZE_FIRMWARE / 2))
    {
        // program Main
    #if (CHK_CODE_TYPE(CODE_MAIN))
        if (pActFlag->b.nandProgram == ENABLE)
        {
            for (ii = 0; ii < DFW_NVME_SLOT_NUM; ii++)
            {
                if ((ii == slot) || pActFlag->b.allUpdate)
                {
                    uint8_t *ptrFwSlot = &SYSINFO->d.Firmware.all[SI_FW_SIZE * ii];
                    pData = pBuff;
                    byteCnt = numberOfBytes;
                    while (byteCnt)
                    {
                        uint32_t segSize = (byteCnt >= 0x1000) ? 0x1000 : byteCnt;
                        MEM_COPY(ptrFwSlot, pData, segSize);
                        ptrFwSlot += segSize;
                        pData     += segSize;
                        byteCnt   -= segSize;
                        if (plpGetStatus != NULL)
                        {
                            if (plpGetStatus(CPU_FUNC_HOST_MAIN))
                            {
                                return cEcPlpTriggerProsponseCommand;
                            }
                        }
                    }
                    // MEM_COPY((void*)&(SYSINFO->d.Firmware.all[SI_FW_SIZE * ii]), (void*)pBuff, numberOfBytes);
                }
            }
        }
        else
    #endif
        {
            address = pModule->addr;
            if(error == cEcNoError)
            {
                error = FirmwareImage_SaveToNor(address, (uint8_t*)pBuff, numberOfBytes);
            }
        }

        // Update Fw info Sysinfo
    #if CHK_CODE_TYPE(CODE_MAIN)
        pImageHdr = (ImageHeader_t*)pBuff;
        uint16_t MajorVersion;
        for (ii = 0; ii < DFW_NVME_SLOT_NUM; ii++)
        {
            if ((ii == slot) || pActFlag->b.allUpdate)
            {
                if (!pActFlag->b.skipFwChk)
                {
                    // #if(_DEFAULT_ == FALSE)
                    //check FWID　major version
                    // MEM_COPY(&MajorVersion, &SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[4], 2);
                    // if (MajorVersion != (pImageHdr->firmwareInformation.FWID_H2 & 0x0000ffff ))
                    // {
                    //     Debug_Log(cLogFwImage, cLogInfo, ("FW version error old:%x , new:%x\n", MajorVersion, (pImageHdr->firmwareInformation.FWID_H2 & 0x0000ffff) ));
                    //     error = cEcError;
                    //     #if (DFW_TRACELOG_ENABLE == TRUE)
                    //     TraceLogDFWStatus_t dfwStatus = {0};
                    //     dfwStatus.step  = DFW_UPDT_MAIN;
                    //     dfwStatus.error = DFW_ERR_FW_VERSION;
                    //     dfwStatus.compareData0 = MajorVersion;
                    //     dfwStatus.compareData1 = (pImageHdr->firmwareInformation.FWID_H2 & 0x0000ffff);
                    //     TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
                    //     #endif
                    //     break;
                    // }
                    /*if ((pActFlag->b.ca3) && ((pImageHdr->firmwareInformation.FW_REVISION & 0x0000F000) == 0x00004000))
                    {                    
                        error = cEcError;
                        break;
                    }*/
                    // #endif
                }

                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].tag           = TAG_FW_CONFIGURATION;
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[0],    (void*)&pImageHdr->firmwareInformation.firmwareRevision[0],  8);
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[0],   (void*)&pImageHdr->firmwareInformation.svnRevision[0],       6);
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].internalFWRev[0], (void*)&pImageHdr->firmwareInformation.internalFwVersion[0], 8);
                // MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[0],       (void*)&pImageHdr->firmwareInformation.FWID_H1,         4);
                // MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[4],       (void*)&pImageHdr->firmwareInformation.FWID_H2,         4);
                //MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[0],       (void*)&pImageHdr->firmwareInformation.FWID_L1,         4);
                
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCrc         = crc32Image;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwSize        = numberOfBytes - 4;

                OneBinTag_t oneBinTag;
                MEM_COPY(&oneBinTag, (void *)HW_DDR_R8OTFDATA_ADDR, (sizeof(OneBinTag_t)));

                // SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMajor = FW_CTRL_VER_MAJOR;
                // SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMinor = FW_CTRL_VER_MINOR;
                // SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verSub   = FW_CTRL_VER_SUB;

                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMajor = oneBinTag.CtrlVer.verMajor;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMinor = oneBinTag.CtrlVer.verMinor;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verSub   = oneBinTag.CtrlVer.verSub;

                U8 *revision = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[0];
                U8 *svn      = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[0];
                U8 *interRev = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].internalFWRev[0];
                Debug_Log(cLogFwImage, cLogInfo, ("FW[%d]: Revision|%c%c%c%c%c%c%c%c, svn|%c%c%c%c%c%c, Internal Revision|%c%c%c%c%c%c%c%c\n", ii,
                    *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5), *(revision + 6), *(revision + 7),
                    *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5),
                    *(interRev), *(interRev+1), *(interRev+2), *(interRev+3), *(interRev+4), *(interRev+5), *(interRev+6), *(interRev+7)));

                // Debug_Log(cLogFwImage, cLogInfo, ("FW[%d]: Revision|%c%c %c%c %c%c, svn|%c%c%c%c%c%c\n", ii,
                //     *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5),
                //     *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5)));
                // Debug_Log(cLogFwImage, cLogInfo,("FW_ID:%x_%x_%x_%x\n", *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[0], *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[4],
                //     *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[0], *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[4] ));
            }
        }
    #endif

    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("BinSize|0x%X > 0x%x\n", numberOfBytes, (SI_PAYLOAD_SIZE_FIRMWARE / 2)));
        error = cEcSipFirmwareDownloadIllegalBinSize;
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_UPDT_MAIN;
        dfwStatus.error = DFW_ERR_BIN_SIZE;
        dfwStatus.compareData0 = numberOfBytes;
        dfwStatus.compareData1 = (SI_PAYLOAD_SIZE_FIRMWARE / 2);
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
    }


    if(error)
    {
        Debug_Log(cLogFwImage, cLogError, ("Fail|0x%X\n", error));
    }
    return error;
}

DRAM_CODE
Error_t FirmwareImage_Download(uint8_t *pReceiveBuf, uint32_t fwSize, DfwActFlag_t *pActFlag, PlpStatusHandle plpGetStatus)
{
    Error_t error = cEcNoError;
    uint32_t numberOfBytes;
    uint32_t crc32Image, crc32Buffer;
    uint32_t numTarRecords, tarSize, recordAddr, recordSize, index, ii, moduleIdx;
    uint32_t address;
    uint8_t  slot, area;
    bool     find;
    tar_header_t *tarHeader = NULL;
    DfwModule_t pModule[4] ={
                            #if ((_FWSIGN_ == FWSIGN_AES ) || (_FWSIGN_ == FWSIGN_RSA3 ))
                             {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader_RSA3},
                            #elif (_FWSIGN_ == FWSIGN_NONE)
                             {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader},
                            #endif
                             {"SBL",       3,   TIM_UNIQUEID_SBL,     0, SFH_ADDR(SBL)   , SFH_SECTOR_CNT(SBL) / 2,    FirmwareImage_UpdateLoader},
                             {"FclBin",    6,   FCL_TAG_BLOCK_HEADER, 0, SFH_ADDR(FCL)   , SFH_SECTOR_CNT(FCL) / 2,    FirmwareImage_UpdateFCL   },
                             {"Main",      4,   0,                    0, SFH_ADDR(FW)    , SFH_SECTOR_CNT(FW)    ,     FirmwareImage_UpdateMain  }};

    Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] Start FW download\n"));

    // Donwfw from Loader, fw force update to nor flash
    if (pActFlag == NULL)
    {
        Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] Error FwAct pointer NULL\n"));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_FWIMG_DOWNLOAD;
        dfwStatus.error = DFW_ERR_FWACT_PTR;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    slot = pActFlag->b.slot - 1;
    area = (pActFlag->b.nandProgram == TRUE) ? DFW_AREA_NAND : DFW_AREA_NOR;

    // ----------------------
    // Verify Receive Binary
    // ----------------------
#if(_FWSIGN_ == FWSIGN_NONE)
    error = FirmwareImage_VerifyReceiveBin(pReceiveBuf, fwSize, 0, plpGetStatus);
    if(error)
    {
        Debug_Log(cLogFwImage, cLogError, ("Binary Verify Fail|0x%X\n", error));
        return error;
    }
#endif
    // ----------------------
    /// Step through every entry in the tar archive, and look for file to store
    // ----------------------
    numTarRecords = getTarNumRecords((uint64_t)pReceiveBuf, &tarSize);
    Debug_Log(cLogFwImage, cLogDebug, ("NumRec:%d\n", numTarRecords));


    for (index = 0; index < numTarRecords; index++)
    {
        recordAddr = getTarRecordAddress((uint64_t)pReceiveBuf, index);
        tarHeader  = (tar_header_t*) recordAddr;
        recordSize = getRecordSize(tarHeader);
        find       = FALSE;

        for (moduleIdx = 0; moduleIdx < 4; moduleIdx++)
        {
            if(MEM_CMP(tarHeader->name, pModule[moduleIdx].tarName, pModule[moduleIdx].len) == 0)
            {
                find        = TRUE;
                recordAddr += TAR_RECORD_SIZE;
                Debug_Log(cLogFwImage, cLogDebug, ("[%d]%s Addr:0x%X Size:0x%X\n", moduleIdx, pModule[moduleIdx].tarName, recordAddr, recordSize));

                #if 0
                Debug_DumpMemU8((uint32_t)recordAddr, 32);
                #endif
                error = pModule[moduleIdx].pFunc((uint8_t *)recordAddr, pActFlag, &pModule[moduleIdx], plpGetStatus);
                if (error != cEcNoError)
                {
                    return error;
                }
                break;
            }
        }

        if ((find == FALSE) || (error != cEcNoError))
        {
            // FirmwareImage_VerifyReceiveBin(pReceiveBuf, fwSize, 0, plpGetStatus);
            Debug_Log(cLogFwImage, cLogDebug, ("Unknown Tar Record Name: %s\n", tarHeader->name));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step         = DFW_FWIMG_DOWNLOAD;
            dfwStatus.error        = DFW_ERR_TAR_NAME;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }
    }

    return error;
}

#if (LOADER == DISABLE)
DRAM_CODE
Error_t FirmwareImage_Download_1Bin(uint8_t *pReceiveBuf, uint32_t fwSize, DfwActFlag_t *pActFlag, PlpStatusHandle plpGetStatus)
{
    Error_t error = cEcNoError;
    uint32_t numberOfBytes;
    uint32_t crc32Image, crc32Buffer;
    uint32_t numTarRecords, tarSize, recordAddr, recordSize, index, ii, moduleIdx;
    uint32_t address;
    uint8_t  slot, area;
    bool     find;
    tar_header_t *tarHeader = NULL;
    DfwModule_t pModule[4] ={
                            #if ((_FWSIGN_ == FWSIGN_AES ) || (_FWSIGN_ == FWSIGN_RSA3 ))
                             {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader_RSA3},
                            #elif (_FWSIGN_ == FWSIGN_NONE)
                             {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader},
                            #endif
                             {"SBL",       3,   TIM_UNIQUEID_SBL,     0, SFH_ADDR(SBL)   , SFH_SECTOR_CNT(SBL) / 2,    FirmwareImage_UpdateLoader},
                             {"FclBin",    6,   FCL_TAG_BLOCK_HEADER, 0, SFH_ADDR(FCL)   , SFH_SECTOR_CNT(FCL) / 2,    FirmwareImage_UpdateFCL   },
                             {"Main",      4,   0,                    0, SFH_ADDR(FW)    , SFH_SECTOR_CNT(FW)    ,     FirmwareImage_UpdateMain  }};

    Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] Start FW download\n"));

    // Donwfw from Loader, fw force update to nor flash
    if (pActFlag == NULL)
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Error FwAct pointer NULL\n"));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_FWIMG_DOWNLOAD;
        dfwStatus.error = DFW_ERR_FWACT_PTR;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    slot = pActFlag->b.slot - 1;
    area = (pActFlag->b.nandProgram == TRUE) ? DFW_AREA_NAND : DFW_AREA_NOR;

    // ----------------------
    // Decode OneBin File
    // ----------------------
    if (fwSize <= HW_DDR_DWFW_SIZE) // 4 MB
    {
        Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] Bin file error, please input OneBin file.\n"));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step         = DFW_FWIMG_DOWNLOAD;
        dfwStatus.compareData0 = fwSize;
        dfwStatus.compareData1 = HW_DDR_DWFW_SIZE;
        dfwStatus.error        = DFW_ERR_ONEBIN_SIZE;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }
    // Debug_Log(cLogFwImage, cLogInfo, ("Before process bufAddr : %x | addr fwSize : %x\n", pReceiveBuf, fwSize));
    error = FirmwareImage_GetCorrespondBin((uint32_t *)&pReceiveBuf, &fwSize, pActFlag);
    // Debug_Log(cLogFwImage, cLogInfo, ("After process bufAddr : %x | addr fwSize : %x\n", pReceiveBuf, fwSize));
    if(error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogError, ("One Bin File error!|0x%X\n", error));
        return error;
    }
    
    // ----------------------
    // Verify Receive Binary
    // ----------------------
#if(_FWSIGN_ == FWSIGN_NONE)
    error = FirmwareImage_VerifyReceiveBin(pReceiveBuf, fwSize, 0, plpGetStatus);
    if(error)
    {
        Debug_Log(cLogFwImage, cLogError, ("Binary Verify Fail|0x%X\n", error));
        return error;
    }
#endif

    if((error == cEcNoError) && (pActFlag->b.skipDownFw == TRUE))
    {
        Debug_Log(cLogFwImage, cLogDebug, ("Skip download firmware\n"));
        return cEcNoError;
    }
    // ----------------------
    /// Step through every entry in the tar archive, and look for file to store
    // ----------------------
    numTarRecords = getTarNumRecords((uint64_t)pReceiveBuf, &tarSize);
    Debug_Log(cLogFwImage, cLogDebug, ("NumRec:%d\n", numTarRecords));


    for (index = 0; index < numTarRecords; index++)
    {
        recordAddr = getTarRecordAddress((uint64_t)pReceiveBuf, index);
        tarHeader  = (tar_header_t*) recordAddr;
        recordSize = getRecordSize(tarHeader);
        find       = FALSE;

        for (moduleIdx = 0; moduleIdx < 4; moduleIdx++)
        {
            if(MEM_CMP(tarHeader->name, pModule[moduleIdx].tarName, pModule[moduleIdx].len) == 0)
            {
                find        = TRUE;
                recordAddr += TAR_RECORD_SIZE;
                Debug_Log(cLogFwImage, cLogDebug, ("[%d]%s Addr:0x%X Size:0x%X\n", moduleIdx, pModule[moduleIdx].tarName, recordAddr, recordSize));

                #if 0
                Debug_DumpMemU8((uint32_t)recordAddr, 32);
                #endif
                error = pModule[moduleIdx].pFunc((uint8_t *)recordAddr, pActFlag, &pModule[moduleIdx], plpGetStatus);
                if (error != cEcNoError)
                {
                    return error;
                }
                break;
            }
        }

        if ((find == FALSE) || (error != cEcNoError))
        {
            // FirmwareImage_VerifyReceiveBin(pReceiveBuf, fwSize, 0, plpGetStatus);
            Debug_Log(cLogFwImage, cLogDebug, ("Unknown Tar Record Name: %s\n", tarHeader->name));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step         = DFW_FWIMG_DOWNLOAD;
            dfwStatus.error        = DFW_ERR_TAR_NAME;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }
    }
    return error;
}

Error_t FirmwareImage_GetCorrespondBin(uint32_t *pReceiveBuf, uint32_t *fwSize, DfwActFlag_t *pActFlag)
{
    OneBinTag_t oneBinTag;
    FwCtrlVer_t deviceVer, binVer;
    uint32_t    drvCapacity;
    uint32_t    binStartAddr;
    uint32_t    binEndAddr;
    uint32_t    binSize;

    #if (DFW_TRACELOG_ENABLE == TRUE)
    TraceLogDFWOneBinInfo_t dfwOneBinTL = {0};
    dfwOneBinTL.buffAddr = *pReceiveBuf;
    dfwOneBinTL.size    = *fwSize;
    #endif

    MEM_COPY(&oneBinTag, (void *)*pReceiveBuf, (sizeof(OneBinTag_t)));

    Debug_Log(cLogFwImage, cLogInfo, ("get bufAddr : %x | get addr fwSize : %x\n", *pReceiveBuf, *fwSize));

    // check OneBin Tag
    if (oneBinTag.mainTag == ONEBIN_MAIN_TAG)
    {
        Debug_Log(cLogFwImage, cLogInfo, ("MainTag: %x\n", oneBinTag.mainTag));
        
        // check DWPD
        if(oneBinTag.dwpd != DWPD)
        {
            Debug_Log(cLogFwImage, cLogInfo, ("Illeagal DWPD : device %d | binFile %d\n", DWPD, oneBinTag.dwpd));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_ONEBIN_DECODE;
            dfwStatus.error = DFW_ERR_DWPD;
            dfwStatus.compareData0 = DWPD;
            dfwStatus.compareData0 = oneBinTag.dwpd;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }

        // check Model Type
        // if (oneBinTag.modelType != MODEL_TAG)
        // {
        //     Debug_Log(cLogFwImage, cLogInfo, ("Illeagal Model Type : device 0x%x | binFile 0x%x\n", MODEL_TAG, oneBinTag.modelType));
        //     #if (DFW_TRACELOG_ENABLE == TRUE)
        //     TraceLogDFWStatus_t dfwStatus = {0};
        //     dfwStatus.step  = DFW_ONEBIN_DECODE;
        //     dfwStatus.error = DFW_ERR_MODEL_TYPE;
        //     dfwStatus.compareData0 = _MODEL_TYPE_;
        //     dfwStatus.compareData0 = oneBinTag.modelType;
        //     TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        //     #endif
        //     return cEcError;
        // }

        // // check TCG Type
        // if (oneBinTag.tcgTag != TCG_TAG)
        // {
        //     Debug_Log(cLogFwImage, cLogInfo, ("Illeagal TCG Type : device 0x%x | binFile 0x%x\n", TCG_TAG, oneBinTag.tcgTag));
        //     #if (DFW_TRACELOG_ENABLE == TRUE)
        //     TraceLogDFWStatus_t dfwStatus = {0};
        //     dfwStatus.step  = DFW_ONEBIN_DECODE;
        //     dfwStatus.error = DFW_ERR_TCG_TYPE;
        //     dfwStatus.compareData0 = TCG_TAG;
        //     dfwStatus.compareData0 = oneBinTag.tcgTag;
        //     TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        //     #endif
        //     return cEcError;
        // }

        // ctrl ver check
        // deviceVer.all = SYSINFO->d.MiscData.d.FwSlot.slotCfg[pActFlag->b.slot - 1].fwCtrlVer.all;
        deviceVer.verMajor = FW_CTRL_VER_MAJOR;
        deviceVer.verMinor = FW_CTRL_VER_MINOR;
        deviceVer.verSub   = FW_CTRL_VER_SUB;
        binVer.all         = oneBinTag.CtrlVer.all;
        if ((binVer.verMajor >= deviceVer.verMajor) && (binVer.verMajor - deviceVer.verMajor <= 1))
        {
            if ((binVer.verMajor == deviceVer.verMajor) && (binVer.verMinor == deviceVer.verMinor) && (binVer.verSub < deviceVer.verSub))
            {
                // return FW update success but not update actually
                // pActFlag->b.skipDownFw = TRUE;
            }
        }
        else
        {
            Debug_Log(cLogFwImage, cLogInfo, ("Illeagal Control Version : device %d | binFile %d\n", deviceVer.verMajor, binVer.verMajor));
            #if (DFW_TRACELOG_ENABLE == TRUE)
            TraceLogDFWStatus_t dfwStatus = {0};
            dfwStatus.step  = DFW_ONEBIN_DECODE;
            dfwStatus.error = DFW_ERR_FW_CTRLVER;
            dfwStatus.compareData0 = deviceVer.verMajor;
            dfwStatus.compareData0 = binVer.verMajor;
            TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
            #endif
            return cEcError;
        }

        switch(gNfInfo.numDie)
        {
            case DIE_NUM_4T:
            {
                drvCapacity  = (4096);
                binStartAddr = oneBinTag.fwBin4T.startAddr;
                binEndAddr   = oneBinTag.fwBin4T.endAddr;
                binSize      = oneBinTag.fwBin4T.binSize;
                break;
            }
            case DIE_NUM_8T:
            {
                drvCapacity  = (8192);
                binStartAddr = oneBinTag.fwBin8T.startAddr;
                binEndAddr   = oneBinTag.fwBin8T.endAddr;
                binSize      = oneBinTag.fwBin8T.binSize;
                break;
            }
            case DIE_NUM_16T:
            {
                drvCapacity  = (16384);
                binStartAddr = oneBinTag.fwBin16T.startAddr;
                binEndAddr   = oneBinTag.fwBin16T.endAddr;
                binSize      = oneBinTag.fwBin16T.binSize;
                break;
            }
            default:
            {
                Debug_Log(cLogFwImage, cLogInfo, ("Unknown Nand Capacity: %d\n", gNfInfo.numDie));
                #if (DFW_TRACELOG_ENABLE == TRUE)
                TraceLogDFWStatus_t dfwStatus = {0};
                dfwStatus.step  = DFW_ONEBIN_DECODE;
                dfwStatus.error = DFW_ERR_ILLEAGAL_DRV;
                dfwStatus.compareData0 = gNfInfo.numDie;
                TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
                #endif
                return cEcError;
            }
        }
    }
    else
    {
        Debug_Log(cLogFwImage, cLogInfo, ("Unknown Tag Name: %x\n", oneBinTag.mainTag));
        #if (DFW_TRACELOG_ENABLE == TRUE)
        TraceLogDFWStatus_t dfwStatus = {0};
        dfwStatus.step  = DFW_ONEBIN_DECODE;
        dfwStatus.error = DFW_ERR_TAG_MISMATCH;
        TRACELOG_RECORD_ERROR(cTrHostDfwStatus, &dfwStatus, sizeof(TraceLogDFWStatus_t));
        #endif
        return cEcError;
    }

    *pReceiveBuf = *pReceiveBuf + binStartAddr;
    *fwSize      = binSize;
    // Debug_Log(cLogFwImage, cLogInfo, ("startAddr in Bin file : 0x%x | size : %x\n", (uint32_t)binStartAddr, binSize));
    Debug_Log(cLogFwImage, cLogInfo, ("Drive capacity: %d GiB | Bin startAddr: 0x%x | Bin size: %x\n", drvCapacity, *pReceiveBuf, *fwSize));
    #if (DFW_TRACELOG_ENABLE == TRUE)
    dfwOneBinTL.mainTag      = oneBinTag.mainTag;
    dfwOneBinTL.drvCapacity  = drvCapacity;
    dfwOneBinTL.binStartAddr = *pReceiveBuf;
    dfwOneBinTL.binSize      = binSize;
    dfwOneBinTL.binEndAddr   = *pReceiveBuf + binSize;
    TRACELOG_RECORD_INFO(cTrHostDfwOneBinInfo, &dfwOneBinTL, sizeof(TraceLogDFWOneBinInfo_t));
    #endif

    return cEcNoError;
}
#endif
//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------

/**
 *  Checks the checksum of a buffer

 *  @param[in] address     Address of the data to check
 *  @param[in] size        Size of the the data to check
 *  @param[in] check       Checksum byte to verify
 *  @return    true if the checksum is valid, false otherwise
**/
DRAM_CODE
bool CheckChecksum(uint32_t address, uint32_t size, uint8_t check)
{
    uint8_t   chksum = 0;
    uint8_t*  data = (uint8_t*) address;

    while (size)
    {
        chksum += *data;
        size--;
        data++;
    }

    if (chksum != check)
    {
        Debug_Log( cLogFwImage, cLogInfo, ("Invalid checksum! @%08x %2x!=%2x\n", data, chksum, check) );
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

/**
 *  Checks the checksum of a buffer

 *  @param[in] address     Address of the data to check
 *  @param[in] size        Size of the the data to check
 *  @param[in] check       Checksum byte to verify
 *  @return    true if the checksum is valid, false otherwise
**/
DRAM_CODE
bool CheckChecksumU32(uint32_t address, uint32_t dwSize, uint32_t check)
{
    uint32_t  chksum = 0;
    uint32_t* data = (uint32_t*) address;

    while (dwSize)
    {
        chksum += *data;
        dwSize--;
        data++;
    }

    chksum = (~chksum + 1);
    if (chksum != check)
    {
        Debug_Log(cLogFwImage, cLogError, ("Invalid checksum! @%08X %X!=%X\n", data, chksum, check));
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Load all the segments

    @param[in]  pFirmwareBuffer     main address
    @param[in]  pSegHdr             Segment header
    @param[in]  segCount            Segment count
    @param[out] pExecutionAddress   Start address to execute the firmware

    @return     bool
**/
//-----------------------------------------------------------------------------
DRAM_CODE
static bool LoadAllSegments (void* const pFirmwareBuffer, SegmentHeader_t const * const pSegHdr, uint16_t segCount, InitBootMode_t initMode)
{
    uint16_t SegmentNumber;
    bool success = true;
    SegmentHeader_t const* pCurrentSegment;
    BootRomHeader_t const* pBootHdr = REINTERPRET_CAST(BootRomHeader_t*, pFirmwareBuffer);

    for (SegmentNumber = 0; SegmentNumber < segCount; SegmentNumber++)
    {
        Debug_Log(cLogFwImage, cLogDebug, ("SegmentNumber: %d\n", SegmentNumber));
        success = FirmwareImage_GetSegmentHeader(pFirmwareBuffer, SegmentNumber, pSegHdr, &pCurrentSegment);

        if (!success)
        {
            break;
        }

        if ((((pCurrentSegment->destinationAddr >= HW_IDS_R8_MINI_CODE_ADDR) && (pCurrentSegment->destinationAddr <= HW_IDS_MINI_CODE_END_ADDR)) ||
             ((pCurrentSegment->destinationAddr >= HW_DDR_R8OTFDATA_ADDR) && (pCurrentSegment->destinationAddr <= HW_DDR_R8DWFW_ADDR))) &&
             ((initMode == cInitBootFwUpdated) || (initMode == cInitBootRecovery))) continue;

        Debug_Log(cLogFwImage, cLogDebug, ("seg:%X  -- dst:%X src:%X cnt:%X\n",
                                                    pCurrentSegment,
                                                    pCurrentSegment->destinationAddr,
                                                    pCurrentSegment->sourceOffset + pBootHdr->sourceAddress + (uint32_t)pFirmwareBuffer,
                                                    pCurrentSegment->segmentSize));

        if (pCurrentSegment->segmentSize > 0)
        {
            Mrvl_MemCopyU32((uint32_t*)pCurrentSegment->destinationAddr,
                       (uint32_t*)((uint32_t)pFirmwareBuffer + pBootHdr->sourceAddress + pCurrentSegment->sourceOffset),
                       pCurrentSegment->segmentSize / 4);
        }
    }

    return success;
}
