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
* @file LoadFirmwareImage.c
*
* The loader firmware image file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemoryMapShared.h"
#include "SysTypes.h"
#include "Debug.h"
#include "MemIo.h"
#include "DeviceTypes.h"

#include "HalSflash.h"
#include "SerialFlash.h"

#include "FirmwareImage.h"
#include "LoaderFirmwareImage.h"
#include "Mathematics.h"
#include "HalApb.h"
#include "RegApb.h"
#include "HalPmu.h"

#include "ErrorCodes.h"
#include "FirmwareImageDataTypes.h"
#include "TimBlock.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfoInit.h"
#include "FirmwareInformation.h"
#include "Secure.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define CHECK_CRC_AT_STARTUP    DISABLE  ///< Do not check CRC at startup because of startup time

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
IDS_DATA uint8_t gLoaderSecureBootFail = 0x00;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static bool LoadAllSegments(void* const pFirmwareBuffer, SegmentHeader_t const * const pSegHdr, uint16_t segCount, InitBootMode_t initMode);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static SegmentHeader_t segments[60];    ///< Will be used when loading the firmware.

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
BootRomMode GetBootMode(void)
{
    uint32_t bootMode;
    uint32_t revSoc;
    revSoc = HalApb_GetRevision();
    // set initBootMode
    //[SOC] /  [7   6   5]  /  [initBootMode]   [value]
    //  Ax  /   0   0   0   /   SPI*             0
    //  Ax  /   0   0   1   /   UART             1
    //  Ax  /   0   1   0   /   PCIe             2
    //  Ax  /   0   1   1   /   SPI              3
    //  A0  /   1   0   0   /   UART*            4
    //  A0  /   1   0   1   /   UART             5
    //  A0  /   1   1   1   /   SPI              7

    if(HalPmu_GetConfigRomSafeMode() == TRUE)
    {
        Debug_Log(cLogCommon, cLogAllLevels, ("[FBL] Safe Mode uart download FW\n"));
        return cBootRomMode_Uart;
    }

    if (revSoc == cChipRev_A0)
    {
        bootMode = GET_BITS(rApb.testpinLatchedInput.all, cBootStrapTx, cBootStrapGpio12);

        #if(!CHK_FW_TYPE(FW_MAF))
        #if _LOADER_NAME_ == LOADER_IceLoader
        Debug_Log(cLogCommon, cLogAllLevels, ("[FBL] SocRev[0x%03X]BootMode[%d]\n", revSoc, bootMode));
        #else
        Debug_Log(cLogCommon, cLogAllLevels, ("[SBL] SocRev[0x%03X]BootMode[%d]\n", revSoc, bootMode));
        #endif
        #endif
        if ((bootMode == 0) || (bootMode == 0x3) || (bootMode == 0x7))
        {
            return cBootRomMode_SpiNor;
        }
        else if ((bootMode == 1) || (bootMode == 0x4) || (bootMode == 0x5))
        {
            return cBootRomMode_Uart;
        }
        else
        {
            return cBootRomMode_NvmeOverPcie;
        }
    }
    else
    {
        // Not A0
        bootMode = GET_BITS(rApb.testpinLatchedInput.all, cBootStrapGpio13, cBootStrapGpio12);

        #if(!CHK_FW_TYPE(FW_MAF))
        #if _LOADER_NAME_ == LOADER_IceLoader
        Debug_Log(cLogCommon, cLogAllLevels, ("[FBL] SocRev[0x%03X]BootMode[%d]\n", revSoc, bootMode));
        #else
        Debug_Log(cLogCommon, cLogAllLevels, ("[SBL] SocRev[0x%03X]BootMode[%d]\n", revSoc, bootMode));
        #endif
        #endif
        if ((bootMode == 0) || (bootMode == 0x3))
        {
            return cBootRomMode_SpiNor;
        }
        else
        {
            return bootMode;
        }
    }
}

//#if _LOADER_NAME_ == LOADER_IceLoader || _LOADER_NAME_ == LOADER_SfLoader || _LOADER_NAME_ == LOADER_MbistLoader
#if _LOADER_NAME_ == LOADER_IceLoader || _LOADER_NAME_ == LOADER_SfLoader || _LOADER_NAME_ == LOADER_MbistLoader || (LOADER == DISABLE)
static Error_t SblCopy(uint32_t dir, uint8_t* pBuffer, uint32_t size)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t srcAddr, dstAddr, retryCnt = 3, blkCount;
    Error_t error = cEcNoError;

    // dir: 0 -> copy Ldpc0 to Ldpc1, 1 -> copy Ldpc1 to Ldpc0
    if(dir)
    {
        srcAddr = SFH_ADDR(SBL) + ((SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR);
        dstAddr = SFH_ADDR(SBL);
    }
    else
    {
        srcAddr = SFH_ADDR(SBL);
        dstAddr = SFH_ADDR(SBL) + ((SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR);
    }

    // Erase
    blkCount = (size / SFLASH_SIZE_SECTOR);
    if((error = HalSflash_Erase64KBlock(deviceId, dstAddr, blkCount, retryCnt, cWaitForCompletion, pSfDevices)) == cEcNoError)
    {
        // Copy src to dst
        error = HalSflash_Program(deviceId, (void*)pBuffer, dstAddr, size, pSfDevices);
    }

    if(error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogError, ("[ICE]: (Warning)Copy dir[%d] fail\n", dir));
    }
    return error;
}

DRAM_CODE
static Error_t CheckSecondBootLoaderIntegrity(uint8_t** loadAddr)
{
    typedef struct{
        uint32_t version;
        uint32_t addr;
        uint32_t buffer;
        uint8_t  csum32mismatch;
    }sblInfo_t;
    sblInfo_t sblInfo[2]={{0, SFH_ADDR(SBL), HW_DDR_R8DWFW_ADDR, 1},
                            {0, SFH_ADDR(SBL) + ((SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR), HW_DDR_R8DWFW_ADDR + ((SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR), 1}};
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    TimHeader_t *TimHeader = NULL;
    Error_t error = cEcNoError;
    uint32_t numOfBytes, csum32buffer;
    uint8_t idx;
    uint8_t *pDecryptedBuff;
    uint8_t slotFailState = cBootSlot_AllPass;
    // Check crc
    Debug_Log(cLogFwImage, cLogInfo, ("Load SBL Image\n"));
    for (idx = 0; idx < 2; idx++)
    {
        
        #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
        
            error = HalSflash_Read(deviceId, (uint8_t*)sblInfo[idx].buffer, sblInfo[idx].addr, (SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR, pSfDevices);
            
            #if(_FWSIGN_ == FWSIGN_AES)
                error = Decrypted_AES((uint8_t *)sblInfo[idx].buffer, SBL_State);
                if(error != cEcNoError)
                {
                    Debug_Log(cLogFwImage, cLogInfo, ("[debug]Decrypted_AES fail\n"));
                    
                    //TODO: security boot failed
                    slotFailState += (idx + 1);
                    continue;
                }
                pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
                error = FirmwareImage_VerifyBootBin_RSA3((uint8_t*)pDecryptedBuff);
                if(error != cEcNoError)
                {
                    Debug_Log(cLogFwImage, cLogInfo, ("[debug]FirmwareImage_VerifyBootBin_RSA3 fail\n"));
                    //TODO: security boot failed
                    slotFailState += (idx + 1);
                    continue;
                }

                numOfBytes = FirmwareImage_GetBootBinSize(pDecryptedBuff);
                numOfBytes = numOfBytes + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
                
                MEM_CLR((uint8_t *)sblInfo[idx].buffer, (SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR);
                MEM_COPY((uint8_t *)sblInfo[idx].buffer ,pDecryptedBuff ,numOfBytes);

            #elif(_FWSIGN_ == FWSIGN_RSA3)
                error = FirmwareImage_VerifyBootBin_RSA3((uint8_t*)sblInfo[idx].buffer);
                if(error != cEcNoError)
                {
                    Debug_Log(cLogFwImage, cLogInfo, ("[debug]FirmwareImage_VerifyBootBin_RSA3 fail\n"));
                    //TODO: security boot failed
                    slotFailState += (idx + 1);
                    continue;
                }
                numOfBytes = FirmwareImage_GetBootBinSize((uint8_t*)sblInfo[idx].buffer);
                numOfBytes = numOfBytes + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
    
            #endif

            
        #elif (_FWSIGN_ == FWSIGN_NONE)

            TimHeader = (TimHeader_t*)sblInfo[idx].buffer;

            error = HalSflash_Read(deviceId, (uint8_t*)sblInfo[idx].buffer, sblInfo[idx].addr, 0x400, pSfDevices);
            if (TimHeader->uniqueID != TIM_UNIQUEID_SBL)
            {
                Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Tag[%d] not found\n", idx));
                continue;
            }
            numOfBytes = FirmwareImage_GetBootBinSize((uint8_t*)sblInfo[idx].buffer);
            error = HalSflash_Read(deviceId, (uint8_t*)sblInfo[idx].buffer, sblInfo[idx].addr, numOfBytes, pSfDevices);
            error = FirmwareImage_VerifyBootBin((uint8_t*)sblInfo[idx].buffer);
            
        #endif

        if (error == cEcNoError)
        {
            TimHeader = (TimHeader_t *)sblInfo[idx].buffer;
            sblInfo[idx].version = TimHeader->softwareProtVersion;
            sblInfo[idx].csum32mismatch = 0;
        }
        else
        {
            Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Csum[%d] not match\n", idx));
        }
    }

    // Decryption has failed in slot(s)
    Debug_Log(cLogMediaEcu, cLogWarning, ("[SBL] Slot encrypt fail state: %d\n", slotFailState));
    if (slotFailState)
    {
        // Both slots failed
        if (slotFailState == cBootSlot_BothFail)
        {
            // Raise smbus bit: Secure boot failed status
            gLoaderSecureBootFail = TRUE;
            Debug_Log(cLogMediaEcu, cLogWarning, ("[Loader] 0x%01x\n", gLoaderSecureBootFail));
            return cEcError;
        }
        // Only one of the slots failed
        else
        {
            numOfBytes = ALIGN_CEIL(numOfBytes, SFLASH_SIZE_SECTOR);
            // slot 0 failed, use slot 1 to overwrite slot 0
            if (slotFailState == cBootSlot_Slot0Fail)
            {
                numOfBytes = (SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR;
                // error = SblCopy(1, (uint8_t*)sblInfo[1].buffer, numOfBytes);
                error = HalSflash_Read(deviceId, (uint8_t*)sblInfo[1].buffer, sblInfo[1].addr, numOfBytes, pSfDevices);
                // D_PRINTF("[SBL] Slot 0 Failed, re-read from ldpcInfo[1].addr, error = %x\n", error);
                error = FirmwareImage_SaveToNor(sblInfo[0].addr, (uint8_t*)sblInfo[1].buffer, numOfBytes);
                D_PRINTF("[SBL] Copying slot 1 to overwrite to slot 0, error = %x\n", error);
                
                error = slotFailState;
                return error;
            }
            // slot 1 failed, use slot 0 to overwrite slot 1
            else
            {
                numOfBytes = (SFH_SECTOR_CNT(SBL) / 2) * SFLASH_SIZE_SECTOR;
                // error = SblCopy(0, (uint8_t*)sblInfo[0].buffer, numOfBytes);
                error = HalSflash_Read(deviceId, (uint8_t*)sblInfo[0].buffer, sblInfo[0].addr, numOfBytes, pSfDevices);
                // D_PRINTF("[SBL] Slot 1 Failed, re-read from ldpcInfo[0].addr, error = %x\n", error);
                error = FirmwareImage_SaveToNor(sblInfo[1].addr, (uint8_t*)sblInfo[0].buffer, numOfBytes);
                D_PRINTF("[SBL] Copying slot 0 to overwrite to slot 1, error = %x\n", error);
                
                error = slotFailState;
                return error;
            }
        }
    }

    if(sblInfo[0].csum32mismatch || sblInfo[1].csum32mismatch || (sblInfo[0].version != sblInfo[1].version))
    {
        // One update pass, another fail
        numOfBytes = ALIGN_CEIL(numOfBytes, SFLASH_SIZE_SECTOR);
        if(sblInfo[0].csum32mismatch ^ sblInfo[1].csum32mismatch)
        {
            if(sblInfo[1].csum32mismatch)
            {
                // copy 0 to 1
                error = SblCopy(0, (uint8_t*)sblInfo[0].buffer, numOfBytes);
                Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Update Fail[%x]\n", error));
                *loadAddr = (uint8_t*)sblInfo[0].buffer;
            }
            else
            {
                // copy 1 to 0
                error = SblCopy(1, (uint8_t*)sblInfo[1].buffer, numOfBytes);
                Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Fix backup[%x]\n", error));
                *loadAddr = (uint8_t*)sblInfo[1].buffer;
            }
        }
        // Both image correct, but one updated
        else if(sblInfo[0].version != sblInfo[1].version)
        {
            // Choose new one
            if(sblInfo[0].version > sblInfo[1].version)
            {
                // copy 0 to 1
                error = SblCopy(0, (uint8_t*)sblInfo[0].buffer, numOfBytes);
                Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Update Fail[%x]\n", error));
                *loadAddr = (uint8_t*)sblInfo[0].buffer;
            }
            else
            {
                // copy 1 to 0
                error = SblCopy(1, (uint8_t*)sblInfo[1].buffer, numOfBytes);
                Debug_Log(cLogFwImage, cLogInfo, ("[ICE] Fix backup[%x]\n", error));
                *loadAddr = (uint8_t*)sblInfo[1].buffer;
            }
        }
        // All update fail
        else
        {
            // Error: No SBL exist
            Debug_Log(cLogFwImage, cLogInfo, ("[ICE]: All SBL image corrupted\n"));
            error = cEcError;
        }
    }
    else
    {
        *loadAddr = (uint8_t*)sblInfo[0].buffer;
    }

    if(error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogInfo, ("[ICE]: Load SBL Image fail %x\n", error));
    }
    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief  Unpacks the firmware from buffer

    @param[in]  pFirmwareImageBuffer    Buffer of the firmware

    @return     bool                    return true if passed, false otherwise.
**/
//-----------------------------------------------------------------------------
DRAM_CODE
bool FirmwareImage_SecondBootFromNor(InitBootMode_t initMode)
{
    uint8_t             *pFirmwareImageBuffer;
    TimLoadImage_t      *BootLoadHeader = NULL;
    TimCoreControl_t    *BootCtrlHeader = NULL;
    uint32_t            address, segMax;
    uint32_t            numberOfReadByte;
    uint32_t            i, index;
    Error_t             error = cEcNoError;
    bool                success = false;

    
    error = CheckSecondBootLoaderIntegrity(&pFirmwareImageBuffer);
    #if (_FWSIGN_ == FWSIGN_AES)
    if (error != cEcNoError)
    {
        error = CheckSecondBootLoaderIntegrity(&pFirmwareImageBuffer);
    }
    #endif
    if (error == cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogInfo, ("[ICE] buffer=0x%x\n", pFirmwareImageBuffer));
        segMax = BootImage_GetSegmentNum(pFirmwareImageBuffer);

        Debug_Log(cLogFwImage, cLogInfo,("[ICE] SegNum:%d\n", segMax));
        if (segMax != WORD_MASK)
        {
            for(index = 0; index < segMax; index++)
            {
                if(BootImage_GetSegmentHeader(pFirmwareImageBuffer, index, &BootLoadHeader, TRUE, NULL, NULL, FALSE))
                {
                    uint32_t src, dest;
                    src  = (uint32_t)pFirmwareImageBuffer + BootLoadHeader->sourceAddress;
                    dest = BootLoadHeader->loadAddress;
                    if (((dest == HW_IDS_R8_MINI_CODE_ADDR) ||
                         (dest == HW_IDS_M7_MINI_CODE_ADDR) ||
                         (dest == HW_DDR_R8OTFDATA_ADDR)) &&
                         ((initMode == cInitBootFwUpdated) || (initMode == cInitBootRecovery))) continue;

                    Debug_Log(cLogFwImage, cLogDebug,("[ICE] Seg:%d, 0x%X => 0x%X len:0x%X\n", index, src, dest, (U32)BootLoadHeader->imageLength));
                    // Mrvl_MemCopyU32((uint32_t*)BootLoadHeader->loadAddress,
                    //            (uint32_t*)((uint32_t)pFirmwareImageBuffer + BootLoadHeader->sourceAddress),
                    //            BootLoadHeader->imageLength / 4);
                    Mrvl_MemCopyU32((uint32_t*)dest, (uint32_t*)src, BootLoadHeader->imageLength / 4);
                }
                else
                {
                    Debug_Log(cLogFwImage, cLogInfo,("Fail: Can't Read Segment Header\n"));
                    error = cEcError;
                    break;
                }
            }

            if (error == cEcNoError)
            {
                /// Start executing the firmware
                if(BootImage_GetCtrlHeader(pFirmwareImageBuffer, &BootCtrlHeader))
                {
                    // Debug_Log(cLogFwImage, cLogInfo, ("Excute from Core%d 0x%X\n", BootCtrlHeader->coreID, BootCtrlHeader->startAddress));
                    Debug_Log(cLogFwImage, cLogInfo,("\nStart SBL at 0x%X ...\n", BootCtrlHeader->startAddress));
                    ((ExecutionAddress_t*)BootCtrlHeader->startAddress)();
                }
                else
                {
                    Debug_Log(cLogFwImage, cLogInfo,("Fail: Missing Control Header\n"));
                }
            }
        }
    }
    return success;
}
#endif

#if _LOADER_NAME_ == LOADER_SBL
//-----------------------------------------------------------------------------
/**
    @brief  Unpacks the firmware from buffer

    @param[in]  pFirmwareImageBuffer    Buffer of the firmware

    @return     bool                    return true if passed, false otherwise.
**/
//-----------------------------------------------------------------------------
DRAM_CODE
bool FirmwareImage_BootFromNor(void)
{
    uint8_t             *pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR;
    BootRomHeader_t     *pBootHdr  = NULL;
    uint32_t            address; // temp address
    uint32_t            numberOfReadByte = 0;
    uint32_t            ii;
    Error_t             error;
    bool                success = false;

    // read Header
    Debug_Log(cLogFwImage, cLogInfo, ("CmdReadSerialflash: address=0x%X size=0x%X at 0x%X\n", address, sizeof(BootRomHeader_t), HW_DDR_R8DWFW_ADDR));

    address = SFH_ADDR(FW);
    error = HalSflash_Read(cSfDeviceIndex0, pFwBuffer, address, sizeof(BootRomHeader_t), SerailFlash_GetDeviceTable());

    if (error == cEcNoError)
    {
        pBootHdr = (BootRomHeader_t*)pFwBuffer;
        if (pBootHdr->imageType != cFirmwareImage_Main)
        {
            error = cEcError;
            Debug_Log(cLogFwImage, cLogInfo,("Fail: image is not a main image!\n"));
        }
    }
    else
    {
        Debug_Log(cLogFwImage, cLogInfo,("Fail: Can't Read Image at NOR 0x%X!\n", address));
    }

    if(error == cEcNoError)
    {
        // Read Bytes with CRC32
        if ((pBootHdr->imageType == cFirmwareImage_Main) && (pBootHdr->blockSize != 0))
        {
            numberOfReadByte = pBootHdr->blockSize + pBootHdr->sourceAddress;
            error = HalSflash_Read(cSfDeviceIndex0, pFwBuffer, address, numberOfReadByte + 4, SerailFlash_GetDeviceTable());

            Debug_Log(cLogFwImage, cLogInfo, ("CmdReadSerialflash: address=0x%X size=0x%X\n", pFwBuffer, numberOfReadByte));
            
            success = FirmwareImage_CheckFwCrc(pFwBuffer);
        }
    }

    return success;
}

DRAM_CODE
bool FrimwareImage_CheckFwSlot(uint8_t *pBuffer, uint8_t slot)
{
    ImageHeader_t   *pImageHdr = (ImageHeader_t*)pBuffer;
    uint32_t         crc32Image, numberOfBytes;
    bool             success  = false;

    numberOfBytes = pImageHdr->header.sourceAddress + pImageHdr->header.blockSize;
    crc32Image    = *((uint32_t*)(pBuffer + numberOfBytes));
    #if (_FWSIGN_ == FWSIGN_RSA3)
    numberOfBytes = ALIGN_CEIL(numberOfBytes, 512) + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
    #endif

    if(numberOfBytes > HW_DDR_DWFW_SIZE) return false;

    if ((pImageHdr->header.imageType != cFirmwareImage_Main) ||
        (pImageHdr->header.blockSize == 0) ||
        (SYSINFO->d.MiscData.d.FwSlot.tag != TAG_FW_SLOTINFORMATION) ||
        (SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].tag != TAG_FW_CONFIGURATION) ||
        (memcmp(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwRevision[0],  (void*)&pImageHdr->firmwareInformation.firmwareRevision[0], 8)) ||
        (memcmp(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].svnRevision[0], (void*)&pImageHdr->firmwareInformation.svnRevision[0],       6)) ||
        (SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwCrc  != crc32Image) ||
        (SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwSize != numberOfBytes))
    {
        U8 *revision;
        U8 *svn;
        U8 *interRev;

        Debug_Log(cLogFwImage, cLogError, ("NandBoot ImageCheck Fail Type|%d, size|%d\n", pImageHdr->header.imageType, pImageHdr->header.blockSize));

        Debug_Log(cLogFwImage, cLogError, ("  Slot[%d] Info Tag|%x\n", slot, SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].tag));
        Debug_Log(cLogFwImage, cLogError, ("  Fw crc.size|%x.%x, Image crc.size|%x.%x\n",
                                          SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwCrc,
                                          SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwSize,
                                          crc32Image,
                                          numberOfBytes));

        revision = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].fwRevision[0];
        svn      = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].svnRevision[0];
        interRev = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[slot].internalFWRev[0];
        Debug_Log(cLogFwImage, cLogError, ("  FW[%d]: Revision|%c%c%c%c%c%c%c%c, svn|%c%c%c%c%c%c, Internal Revision|%c%c%c%c%c%c%c%c\n", slot,
                    *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5), *(revision + 6), *(revision + 7),
                    *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5),
                    *(interRev), *(interRev+1), *(interRev+2), *(interRev+3), *(interRev+4), *(interRev+5), *(interRev+6), *(interRev+7)));

        // Debug_Log(cLogFwImage, cLogError, ("  FW[%d]: Revision|%c%c %c%c %c%c, svn|%c%c%c%c%c%c\n", slot,
        //                                   *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5),
        //                                   *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5)));

        revision = (U8*)&pImageHdr->firmwareInformation.firmwareRevision[0];
        svn      = (U8*)&pImageHdr->firmwareInformation.svnRevision[0];
        interRev = (U8*)&pImageHdr->firmwareInformation.internalFwVersion[0];
        Debug_Log(cLogFwImage, cLogError, ("  Image[%d]: Revision|%c%c%c%c%c%c%c%c, svn|%c%c%c%c%c%c, Internal Revision|%c%c%c%c%c%c%c%c\n", slot,
                    *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5), *(revision + 6), *(revision + 7),
                    *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5),
                    *(interRev), *(interRev+1), *(interRev+2), *(interRev+3), *(interRev+4), *(interRev+5), *(interRev+6), *(interRev+7)));

        // Debug_Log(cLogFwImage, cLogError, ("  Image[%d]: Revision|%c%c %c%c %c%c, svn|%c%c%c%c%c%c\n", slot,
        //                                   *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5),
        //                                   *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5)));

        return false;
    }
    return true;
}

DRAM_CODE
bool FirmwareImage_BootFw(InitBootMode_t initMode)
{
    BootRomHeader_t     *pBootHdr;
    U8                  *pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR;
    U8                   activeFwSlot;
    bool                 success = false, ignoreFwInfoChk;

    // Load FW Boot From NAND
    ignoreFwInfoChk = false;
    if ((SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO) && (SYSINFO->d.MiscData.d.FwSlot.bootArea == DFW_TAG_NAND_BOOT))
    {
        Debug_Log(cLogFwImage, cLogInfo,("Fw Boot From Nand slot[%d]...\n", SYSINFO->d.MiscData.d.FwSlot.activeFwSlot));
        Debug_Log(cLogFwImage, cLogDebug,("Fw|Buff|0x%x.0x%x\n", &SYSINFO->d.Firmware.all[0], &SYSINFO->d.Firmware.all[SI_FW_SIZE]));

        activeFwSlot = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot - 1;
        pFwBuffer    = (uint8_t*)&SYSINFO->d.Firmware.all[SI_FW_SIZE * activeFwSlot];
        if (FrimwareImage_CheckFwSlot(pFwBuffer, activeFwSlot) || ignoreFwInfoChk)
        {
            // Verify Main
        #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
        
            D_PRINTF("FromNand:%d\n",FromNand);
            success = Boot_Verify_Main(FromNand, (uint32_t*)pFwBuffer);
            // Need to reverse result after doing secure/encrypt boot
            if (success) success = false;
            else success = true;
        
        #elif (_FWSIGN_ == FWSIGN_NONE)
            success = FirmwareImage_CheckFwCrc(pFwBuffer);
            if (success == false)
            {
                SYSINFO->d.MiscData.d.FwSlot.tag = DWORD_MASK; // TODO: Error Handle for fw boot from nand fail, temperory restore nor FW image
                Debug_Log(cLogFwImage, cLogError,("SysInfo FwImage[%d] Crc32 check fail...\n", activeFwSlot + 1));
            }
        #endif
        }
        SYSINFO->d.MiscData.d.FwSlot.bootFwSlot = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot;
    }
    // Load FW Boot From NOR
    if (success == false)
    {
        Debug_Log(cLogFwImage, cLogInfo,("Fw Boot From NOR[%x][%x]...\n",
            SYSINFO->d.Header.d.MainHeader.d.dwTag,
            SYSINFO->d.MiscData.d.FwSlot.bootArea));
        pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR;
    #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
        // success = Boot_Verify_Main(FromNor, NULL);
        // if (success != cBootSlot_AllPass)
        // {
            // For secure boot retry
            success = Boot_Verify_Main(FromNor, NULL);
            if (success != cBootSlot_AllPass)
            {
                Debug_Log(cLogFwImage, cLogError,("NOR FwImage Verify check fail...\n"));
            }
        // }
        // Need to reverse result after doing secure/encrypt boot
        if (success) success = false;
        else success = true;
    
    #elif (_FWSIGN_ == FWSIGN_NONE)
        success = FirmwareImage_BootFromNor();
        if (success == false)
        {
            Debug_Log(cLogFwImage, cLogError,("NOR FwImage Crc32 check fail...\n"));
        }
    #endif
        SYSINFO->d.MiscData.d.FwSlot.bootFwSlot = 0;
    }

    // Start Load
    if (success)
    {
        #if (_FWSIGN_ == FWSIGN_AES)
            pBootHdr = (BootRomHeader_t*)(FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        #elif (_FWSIGN_ == FWSIGN_RSA3)
            pBootHdr = (BootRomHeader_t*)pFwBuffer;
        #elif (_FWSIGN_ == FWSIGN_NONE)
            pBootHdr = (BootRomHeader_t*)pFwBuffer;
        #endif     
        Debug_Log(cLogFwImage, cLogDebug,("\nLoad Fw Buffer[0x%x]...\n", pBootHdr));

        success = FirmwareImage_UnpackFirmware(pBootHdr, initMode);
        if (success)
        {
            /// Start executing the firmware
            Debug_Log(cLogFwImage, cLogInfo,("\nStart firmware at 0x%X ...\n", pBootHdr->pExecutionAddr));
            pBootHdr->pExecutionAddr();
        }
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError,("\nNo Valid FW\n"));
    }
    
    #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
    FWSignLib_ClearExit();
    #endif

    return success;
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief  Unpacks the firmware from buffer

    @param[in]  pFirmwareImageBuffer    Buffer of the firmware

    @return     bool                    return true if passed, false otherwise.
**/
//-----------------------------------------------------------------------------
DRAM_CODE
bool FirmwareImage_UnpackFirmware(void* const pFirmwareImageBuffer, InitBootMode_t initMode)
{
    SegmentHeader_t const* pSegHdr = NULL;
    uint16_t segCount = 0;
    bool success = FALSE;

    success = FirmwareImage_GetSegmentInformation(pFirmwareImageBuffer, &pSegHdr, &segCount);
    if (success)
    {
        Debug_Log(cLogFwImage, cLogDebug, ("\npSegHdr: %X segCount: %d\n", pSegHdr, segCount));
        success = LoadAllSegments(pFirmwareImageBuffer, pSegHdr, segCount, initMode);
    }

    return success;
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

        Debug_Log(cLogFwImage, cLogDebug, ("Idx:%d seg:0x%X  -- dst:0x%X src:0x%X size:0x%X\n",
            SegmentNumber, pCurrentSegment, pCurrentSegment->destinationAddr, pCurrentSegment->sourceOffset + pBootHdr->sourceAddress + (uint32_t)pFirmwareBuffer, pCurrentSegment->segmentSize));

        if (pCurrentSegment->segmentSize > 0)
        {
            Mrvl_MemCopyU32((uint32_t*)pCurrentSegment->destinationAddr,
                       (uint32_t*)((uint32_t)pFirmwareBuffer + pBootHdr->sourceAddress + pCurrentSegment->sourceOffset),
                       pCurrentSegment->segmentSize / 4);
        }
    }

    return success;
}
