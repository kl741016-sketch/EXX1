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
//! @file   HalSflashR8.c
//! @brief  The serial flash module APIs source file for R8.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include <string.h>

#include "EVB_REF.h"
#include "BuildCommon.h"


#include "RegSpi.h"
#include "MemoryMapR8.h"
#include "MrvlGen.h"
#include "HalSflash.h"
#include "HalTimer.h"
#include "HalCpu.h"
#include "SerialFlash.h"
#include "Debug.h"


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
#define SPI_BASE_ADDRESS                    (HW_SPI_ADDR)
#define DEFAULT_READ_ID_CMD                 (0x9F)              ///< read identification information of device command

#define SOFTEWARE_RESET_ENABLE              (0x66)              ///< SPI software reset enable
#define SOFTEWARE_RESET_MEMORY              (0x99)              ///< SPI software reset memory

#define BLOCK_SIZE                          (16 * KBYTE)        ///< SPI bridge block size
#define SFLASH_PAGE_SIZE                    (256)
#define WIP                                 (1)                 ///< Write In Progess Bit of Status Register

#define PAGE_WRITE_TIMEOUT_US               (1000000)           ///< Page write time out
#define PAGE_READ_TIMEOUT_US                (1000000)           ///< Page read time out
#define CHIP_ERASE_TIMEOUT_US               (9900000 * 6)       ///< Chip erase time out
#define SECTOR_ERASE_TIMEOUT_US             (1000000)           ///< Sector erase time out
#define BLOCK_64K_ERASE_TIMEOUT_US          (8000000)           ///< Block erase time out
#define SPI_ECC_VALUE_MASK                  (0x0000FFFF)        ///< mask for valid ecc value
#define SPI_DBE_ECC_VALUE_IDX               (0x00)              ///< ecc value bit offset for dbe(double bit error)
#define SPI_SBE_ECC_VALUE_IDX               (0x10)              ///< ecc value bit offset for sbe(single bit error)
#define SPI_INT_STATUS_MASK                 (BIT(cSpiWriteFifoIntr)|BIT(cSpiFifoDoubleBitErrorIntr)|BIT(cSpiFifoSingleBitErrorIntr)) ///< spi interrupt status mask
#define SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK   (0x01)              ///< reading address/size be aligned in half word(16bit)
#define SPI_ADDR_SIZE_WORD_ALIGN_MASK       (0x03)              ///< reading address/size be aligned in word(32bit)
#define BYTES_OF_HALFWORD                   (0x02)              ///< byte of half word for spi read
#define BYTES_OF_WORD                       (0x04)              ///< byte of word for spi read

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
bool IsValidAddr(uint32_t addr);
static void IssueCommand(SfDeviceIndex_t deviceId, uint8_t command, bool isReturn, uint32_t returnlength, uint8_t additionalByte);
static Error_t IssueWriteEnableCommand(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices);
static Error_t IssueEraseChipCommand(SfDeviceIndex_t deviceId,const SfDeviceCmdAndAttrTable_t* pSfDevices);
static Error_t WaitWhileBusy(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeOutUsec);
static Error_t PageWrite(SfDeviceIndex_t deviceId, const uint8_t* pBuffer, uint32_t baseAddress, uint32_t length,
                           const SfDeviceCmdAndAttrTable_t* pSfDevices);
static Error_t EraseSectors(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount, const SfDeviceCmdAndAttrTable_t* pSfDevices);
static Error_t EraseChip(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeout);
static Error_t BlockErase64k(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, WaitForCompletion_t waitForCompletion,
                               const SfDeviceCmdAndAttrTable_t* pSfDevices);
static Error_t BlockErase32k(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, WaitForCompletion_t waitForCompletion,
                               const SfDeviceCmdAndAttrTable_t* pSfDevices);
ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextMultipleBoundary(uint32_t address, uint32_t alignedSize);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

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
Error_t HalSflash_OnetimeInit(void)
{
    // TODO: Wait for VAIL HAL is ready
    // init Sflash
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    bool quadMode = FALSE;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error;
    SfDeviceIndentifyId_t deviceIdentify;

    // change SPI Clock
    if (HW_TYPE == HW_TYPE_SOC)
        HalSflash_SetPreScaleClock(cSpiClockPrescaleEnable, cSystemClockDevide14);
    else
        HalSflash_SetPreScaleClock(cSpiClockPrescaleEnable, cSystemClockDevide7);

    error = HalSflash_FindDeviceIdInfo(deviceId, &deviceIdentify);
    if (error == cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("SPI: VId=0x%X, DId=0x%X\n", deviceIdentify.manufactureId, deviceIdentify.deviceId));
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo, ("HalSflash_FindDeviceIdInfo=0x%X\n", error));
    }

    error = HalSflash_InitDevice(deviceId, pSfDevices, quadMode);
    if (error != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("HalSflash_InitDevice=%X\n", error));
    }

    return cEcNoError;
}


//-----------------------------------------------------------------------------
/**
    @brief Initialize a external device.

    @param[in]  deviceId        the index of device
    @param[in]  pSfDevices      serial flash devices table, which contains device attributes and commands
    @param[in]  quadMode        true: enable quad mode
                                false: disable quad mode

    @return     Error_t         cEcNoError: initialize success
                                cEcInvalidParameter: inputed pointer is NULL
                                cEcError: enable quad mode fail
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_InitDevice(SfDeviceIndex_t deviceId,SfDeviceCmdAndAttrTable_t* pSfDevices, bool quadMode)
{
    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    if (deviceId == cSfDeviceIndex1)
    {
        rSpi.spiCfg.b.DV_ALLCT = 2;         ///< Allocate 2 device
    }

    // 1. Initial SPI module setting
    //rSpi.spiCfg.b.SPI_HCLK_SAMPLE_ENABLE = 1;     ///< Data sample with CPUAHB_CLK generated clock

    rSpi.deviceRange0[deviceId].b.EN_0 = 1;         ///< Enable device range space
    rSpi.deviceRange0[deviceId].b.DV_RNG_0 = ((pSfDevices->numberOfSectors * pSfDevices->sectorSize) / BLOCK_SIZE) - 1;

    rSpi.deviceDesc0[deviceId].b.DT_W_FLSH_CMD_0 = pSfDevices->programByte; ///< SFLASH_CMD_PAGE_PROGRAM;
    rSpi.deviceDesc0[deviceId].b.W_FIFO_INT_EN_0 = 1;
    //rSpi.deviceDesc0[deviceId].b.DV_SPI_CLK_PERIOD_0 = 1;

    // 2. Initial SPI quad mode read feature
    if (quadMode)
    {
        if (HalSflash_EnableQuadMode(deviceId, pSfDevices) == cEcTimeOut)
        {
            return cEcError;
        }
        rSpi.spiCfg.b.SPI_QUAD_MODE = 1;          ///< Enable QUAD mode
        //rSpi.deviceDesc0[deviceId].b.DV_CHIP_SEL_WAIT_0 = 0x1F;
        rSpi.deviceDesc0[deviceId].b.DT_RD_FLSH_CMD_0 = pSfDevices->quadFastReadDataBytes;
    }
    else
    {
        rSpi.spiCfg.b.SPI_QUAD_MODE = 0;          ///< Disable QUAD mode
        rSpi.deviceDesc0[deviceId].b.DT_RD_FLSH_CMD_0 = pSfDevices->fastReadDataBytes;
    }

    // 3. Initial SPI 4B address feature
    // if ((pSfDevices->numberOfSectors * pSfDevices->sectorSize) > Device_16MB_SIZE)
    // {
    //     if (HalSflash_Enable4BytesAddress(deviceId, pSfDevices, true) == cEcTimeOut)
    //     {
    //         return cEcError;
    //     }
    // }

    // HalSflash_EnableFifoEcc(ENABLE);

    return cEcNoError;
}

Error_t HalSflash_ReadId(SfDeviceIndex_t deviceId, uint8_t idCommand)
{
    uint32_t id;
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    switch (idCommand)
    {
        case cSflashCmdReadIdManufacture:
            IssueCommand(deviceId, idCommand, 1, 1, 3);
            break;
        case cSflashCmdReadIdJedec:
            IssueCommand(deviceId, idCommand, 1, 2, 0);
            break;
    }

    if (rSpi.deviceCommandReturnedData == 0)
    {
        return cEcError;
    }

    id = rSpi.deviceCommandReturnedData;
    END_MULTI_CS(cSpinLockSerialFlash);

    D_PRINTF("[SFH] SID|0x%x\n", id);
    return id;
}

//-----------------------------------------------------------------------------
/**
    @brief Find identification information of flash device.

    @details
        Issues command to serial flash to read the Manufactures ID number and device ID.
        The ID is compared against the current selected device from the device table.

    @param[in]   deviceId           the index of device
    @param[in]   pDeviceIdentify    the pointer of save the current detected device's indentification information

    @return     Error_t             cEcNoError: find device indentification success
                                    cEcError: find no device indentification
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_FindDeviceIdInfo(SfDeviceIndex_t deviceId, SfDeviceIndentifyId_t* pDeviceIdentify)
{
    uint32_t readData = 0;

    IssueCommand(deviceId, DEFAULT_READ_ID_CMD, 1, 2, 0);
    if (rSpi.deviceCommandReturnedData == 0)
    {
        return cEcError;
    }

    readData = rSpi.deviceCommandReturnedData;

    pDeviceIdentify->manufactureId = (uint8_t)(rSpi.deviceCommandReturnedData & 0x000000FF);
    pDeviceIdentify->deviceId = (uint16_t)((readData & 0x0000FF00) + ((readData & 0x00FF0000) >> 16));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Specifies the allocation (number) of external devices.

    @param[in]  isMultiDevice   true: allocate 2 devices
                                false: only allocate 1 device

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_AllocateNumOfDevides(bool isMultiDevice)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    if (isMultiDevice)
    {
        rSpi.spiCfg.b.DV_ALLCT = 2;
    }
    else
    {
        rSpi.spiCfg.b.DV_ALLCT = 1;
    }

    END_MULTI_CS(cSpinLockSerialFlash);
}

//-----------------------------------------------------------------------------
/**
    @brief Specify the address space range of devices.

    @param[in]  deviceId     the index of devices
    @param[in]  rangeSize    specify the number of 16KB blocks that may be addressed,
                             spi address space is the biggest 16MB, a value of 0 in the range register allocates one 16kb block
                             1 Device Allocated, Maximum 16kb of addressable blocks is 4096, maximum device range register value is 0xFFFh
                             2 Devices Allocated, Maximum 16kb of addressable blocks is 2048, maximum device range register value is 0x7FFh

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_SetupDeviceRange(SfDeviceIndex_t deviceId, uint16_t rangeSize)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    rSpi.deviceRange0[deviceId].b.DV_RNG_0 = rangeSize;
    rSpi.deviceRange0[deviceId].b.EN_0 = 1;        ///< Enable device range space

    END_MULTI_CS(cSpinLockSerialFlash);
}

//-----------------------------------------------------------------------------
/**
    @brief Enbale/Disable a device space range.

    @param[in]  deviceId   the index of devices
    @param[in]  enable     true: enbale space range
                           false: disable space range

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_EnableDeviceRange(SfDeviceIndex_t deviceId, bool enable)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    rSpi.deviceRange0[deviceId].b.EN_0 = enable ? 1 : 0;

    END_MULTI_CS(cSpinLockSerialFlash);
}

//-----------------------------------------------------------------------------
/**
    @brief Enbale/Disable devide read quad mode.

    @param[in]  deviceId       the index of devices
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands

    @return     Error_t        cEcNoError: enable success
                               cEcTimeOut: time out error
                               cEcInvalidParameter: inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EnableQuadMode(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    rSpi.commandDependent = pSfDevices->quadEnableData;

    IssueCommand(deviceId, pSfDevices->writeEnable, 0, 0, 0);
    IssueCommand(deviceId, pSfDevices->quadEnableReg, 0, 0, (pSfDevices->quadEnableData > 0xFF)? 2 : 1);

    return WaitWhileBusy(deviceId, pSfDevices, CHIP_ERASE_TIMEOUT_US);
}

//-----------------------------------------------------------------------------
/**
    @brief Enbale/Disable devide 4 Bytes address access mode.

    @param[in]  deviceId       the index of devices
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands
    @param[in]  enable         true: enbale 4 Bytes address feature
                               false: disable 4 Bytes address feature

    @return     Error_t        cEcNoError: enable success
                               cEcTimeOut: time out error
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Enable4BytesAddress(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, bool enable)
{
    /// Set NOR flash 4 Bytes address feature
    rSpi.commandDependent = 0;
    IssueCommand(deviceId, (enable? ENABLE_4B_ADDRESS_FEATURE : DISABLE_4B_ADDRESS_FEATURE), 0, 0, 0);
    rSpi.spiCfg.b.SPI_ADDR_MODE = enable? c4BytesAddressMode : c3BytesAddressMode;

    return WaitWhileBusy(deviceId, pSfDevices, PAGE_WRITE_TIMEOUT_US);
}

//-----------------------------------------------------------------------------
/**
    @brief Read one byte data from SPI serial flash.

    @param[in]  flashAddr   flash address, offset of SPI space base address
    @param[in]  data        save read data

    @return     Error_t     cEcNoError: read byte data from serial flash success
                            cEcInvalidParameter: inputed address is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_ReadU8(uint32_t flashAddr, uint8_t* data)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    if (!IsValidAddr(flashAddr))
    {
        error = cEcInvalidParameter;
    }
    else
    {
        *data = REG_U8(flashAddr + SPI_BASE_ADDRESS);
        error = cEcNoError;
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    Copy data from source serial flash to destination memory buffer pointer

    @param[out] pBuffer     destination buffer pointer
    @param[in]  flashAddr   source serial flash address
    @param[in]  size        byte size to copy

    @return   0 if no error, else remain bytes
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_Copy(void* pBuffer, uint32_t flashAddr, uint32_t size)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);
    Mrvl_MemCopy(pBuffer, (void*)(flashAddr + SPI_BASE_ADDRESS), size);
    END_MULTI_CS(cSpinLockSerialFlash);

    return (0);
}

Error_t HalSflash_Compare(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint32_t endAddr, result;
    uint8_t* pSource      = (uint8_t*)(SPI_BASE_ADDRESS + flashAddr);

    endAddr = flashAddr + size;

    if ((!IsValidAddr(flashAddr)) || (!IsValidAddr(endAddr)))
    {
        return cEcInvalidParameter;
    }

    BEGIN_MULTI_CS(cSpinLockSerialFlash);
    Error_t error = WaitWhileBusy(deviceId, pSfDevices, PAGE_READ_TIMEOUT_US);
    /// memcpy linked from ARM DS IDE library is optimized for performance,it will cause to fast read failure,optimization for memory copy is forbidden.
    /// fast read Mode for SPI,Make sure the address and access size are nature aligned and followed by subsequent accesses that are of the same
    /// size (byte,halfword, or word) plus n of the previous address (where n is 1 for a byte access, 2 is for a halfword access, and 4 is for a word access).

    /// 1.when execute fast read,firstly choose word access for performance.
    if ((((uint32_t)pBuffer & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
        && (((uint32_t)pSource & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
        && (((size & SPI_ADDR_SIZE_WORD_ALIGN_MASK)) == 0))
    {
        /// Fast Read (0x0B) commands for word read access
        result = Mrvl_MemCmpU32((uint32_t*)pBuffer, (uint32_t*)pSource, size/BYTES_OF_WORD);
    }
    /// 2.if condition not meet word access,then choose halfword access for performance.
    else if ((((uint32_t)pBuffer & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
    && (((uint32_t)pSource & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
    && (((size & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK)) == 0))
    {
        /// Fast Read (0x0B) commands for halfword read access
        result = Mrvl_MemCmpU16((uint16_t*)pBuffer, (uint16_t*)pSource, size/BYTES_OF_HALFWORD);
    }
    /// 3.if condition not meet word and halfword access,at last choose byte access.
    else
    {
        /// Fast Read (0x0B) commands for byte read access
        result = Mrvl_MemCmpU8(pBuffer, pSource, size);
    }

    // result = memcmp(pBuffer, (void*)pSource, size);
    END_MULTI_CS(cSpinLockSerialFlash);

    return result == 0 ? cEcNoError : cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief Read data from source serial flash to destination memory buffer pointer.

    @param[in]  deviceId      the index of device
    @param[out] pBuffer       destination buffer pointer
    @param[in]  flashAddr     source serial flash address
    @param[in]  size          byte size to copy
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands

    @return     Error_t       cEcNoError: read data from serial flash success
                              cEcInvalidParameter: inputed flash address is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Read(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint32_t endAddr;
    uint8_t* pDestination = (uint8_t*) pBuffer;
    uint8_t* pSource      = (uint8_t*)(SPI_BASE_ADDRESS + flashAddr);
    Error_t error = cEcNoError;

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    endAddr = flashAddr + size;

    if ((!IsValidAddr(flashAddr)) || (!IsValidAddr(endAddr)))
    {
        error = cEcInvalidParameter;
    }
    else
    {
        error = WaitWhileBusy(deviceId, pSfDevices, PAGE_READ_TIMEOUT_US);

        if (rSpi.deviceDesc0[deviceId].b.DT_RD_FLSH_CMD_0  == cSpiFastReadCmd)
        {   /// memcpy linked from ARM DS IDE library is optimized for performance,it will cause to fast read failure,optimization for memory copy is forbidden.
            /// fast read Mode for SPI,Make sure the address and access size are nature aligned and followed by subsequent accesses that are of the same
            /// size (byte,halfword, or word) plus n of the previous address (where n is 1 for a byte access, 2 is for a halfword access, and 4 is for a word access).

            /// 1.when execute fast read,firstly choose word access for performance.
            if ((((uint32_t)pDestination & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
                && (((uint32_t)pSource & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
                && (((size & SPI_ADDR_SIZE_WORD_ALIGN_MASK)) == 0))
            {
                /// Fast Read (0x0B) commands for word read access
                Mrvl_MemCopyU32((uint32_t*)pDestination, (uint32_t*)pSource, size/BYTES_OF_WORD);
            }
            /// 2.if condition not meet word access,then choose halfword access for performance.
            else if ((((uint32_t)pDestination & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
            && (((uint32_t)pSource & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
            && (((size & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK)) == 0))
            {
                /// Fast Read (0x0B) commands for halfword read access
                Mrvl_MemCopyU16((uint16_t*)pDestination, (uint16_t*)pSource, size/BYTES_OF_HALFWORD);
            }
            /// 3.if condition not meet word and halfword access,at last choose byte access.
            else
            {
                /// Fast Read (0x0B) commands for byte read access
                Mrvl_MemCopyU8(pDestination, pSource, size);
            }
        }
        else
        {   /// Dual and Quad fast read Mode for SPI,reading address and size must be aligned in word granularity(32bit) by spec.
            if (((uint32_t)pDestination & SPI_ADDR_SIZE_WORD_ALIGN_MASK)
                || ((uint32_t)pSource & SPI_ADDR_SIZE_WORD_ALIGN_MASK)
                || (size & SPI_ADDR_SIZE_WORD_ALIGN_MASK))
            {
                error = cEcInvalidParameter;
            }
            else
            {
                Mrvl_MemCopyU32((uint32_t*)pDestination, (uint32_t*)pSource, size/BYTES_OF_WORD);
            }
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Program the data to serial flash.

    @param[in]  deviceId       the index of devices
    @param[in]  pBuffer        source buffer pointer
    @param[in]  flashAddr      destination serial flash address, offset of SPI space base address, aligned with 4
    @param[in]  size           byte size to program, aligned with 4
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands

    @return     Error_t        cEcNoError: program success
                               cEcTimeOut: time out error
                               cEcInvalidParameter: Inputed address is not aligned with 4 or inputed size not aligned with 4
                                                    or inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Program(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint8_t* pBuf;
    uint32_t bytesToWrite;
    Error_t error;

    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    error = cEcError;
    pBuf = pBuffer;
    bytesToWrite = MIN(size, SFLASH_PAGE_SIZE);

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (size > 0)
    {
        if (((flashAddr % 4) != 0) || (bytesToWrite < 4))
        {
            /// write must start at 4 bytes aligned address, write only one byte otherwise
            bytesToWrite = 1;
        }
        else
        {
            if ((flashAddr / SFLASH_PAGE_SIZE) != ((flashAddr + bytesToWrite - 1) / SFLASH_PAGE_SIZE))
            {
                /// write crosses two pages, first write to the end of the current page
                bytesToWrite = RoundUpToNextMultipleBoundary(flashAddr, SFLASH_PAGE_SIZE) - flashAddr;
            }
            else if ((bytesToWrite % 4) != 0)
            {
                /// write must end at 4 bytes aligned address, write until byte boundary
                bytesToWrite -= (bytesToWrite % 4);
            }
        }

        error = PageWrite(deviceId, pBuf, flashAddr, bytesToWrite, pSfDevices);
        if (error != cEcNoError)
        {
            break;
        }
        else
        {
            pBuf += bytesToWrite;
            flashAddr += bytesToWrite;
            size -= bytesToWrite;

            /// for the next write
            bytesToWrite = MIN(size, SFLASH_PAGE_SIZE);
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases specified sector of flash.

    @param[in]  deviceId        the index of devices
    @param[in]  sectorAddr      serial flash sector address to erase, offset of SPI space base address, aligned with sector size
    @param[in]  sectorCount     sector count to erase
    @param[in]  retryCount      maximum retry count
    @param[in]  pSfDevices      serial flash devices table, which contains device attributes and commands

    @return     Error_t         cEcNoError: erase success
                                cEcError: erase error
                                cEcInvalidParameter: inputed address is not aligned with sector size or inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EraseSector(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if ((pSfDevices == NULL) || ((sectorAddr % pSfDevices->sectorSize) != 0))
    {
        return cEcInvalidParameter;
    }

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (retryCount--)
    {
        error = EraseSectors(deviceId, sectorAddr, sectorCount, pSfDevices);
        if (error == cEcNoError)
        {
            break;
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases the entire flash.

    @param[in]  deviceId      the index of devices
    @param[in]  retryCount    maximum retry count
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands
    @param[in]  timeout       timeout in us

    @return     Error_t    cEcNoError: erase success
                           cEcError: erase error
                           cEcInvalidParameter: inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EraseChip(SfDeviceIndex_t deviceId, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeout)
{
    Error_t error;

    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    error = cEcError;

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (retryCount--)
    {
        error = EraseChip(deviceId, pSfDevices, timeout);
        if (error == cEcNoError)
        {
            error = cEcNoError;
            break;
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases the entire flash.

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands
    @param[in]  timeout       timeout in us

    @return     Error_t       cEcNoError       : erase success
                              cEcTimeOut       : erase time out
                              cEcIllegalRequest: device write protect
**/
//-----------------------------------------------------------------------------
static Error_t EraseChip(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeout)
{
    Error_t error = WaitWhileBusy(deviceId, pSfDevices, timeout);

    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    if (error != cEcNoError)
    {
        return cEcTimeOut;
    }
    else
    {
        error = IssueWriteEnableCommand(deviceId, pSfDevices);

        if (error == cEcNoError)
        {
            error = IssueEraseChipCommand(deviceId, pSfDevices);
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function software reset the serial flash. (w/ device busy delay 50us)

    @param[in]  deviceId      the index of devices

    @return     none
**/
//-----------------------------------------------------------------------------
void HalSflash_SoftwareResetChip(SfDeviceIndex_t deviceId)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    IssueCommand(deviceId, SOFTEWARE_RESET_ENABLE, 0, 0, 0);
    HalCpu_DelayUsec(1);
    IssueCommand(deviceId, SOFTEWARE_RESET_MEMORY, 0, 0, 0);
    HalCpu_DelayUsec(50);

    END_MULTI_CS(cSpinLockSerialFlash);
}

//-----------------------------------------------------------------------------
/**
    @brief Erases a block (32k) in serial flash.

    @param[in]  deviceId            the index of devices
    @param[in]  blockAddr           block address in serial flash to erase, offset of SPI space base address
    @param[in]  blockCount          number of blocks to erase
    @param[in]  retryCount          retry count
    @param[in]  waitForCompletion   set to true if need to wait
    @param[in]  pSfDevices          serial flash devices table, which contains device attributes and commands

    @return     Error_t             cEcNoError: erase success
                                    cEcInvalidParameter: input parameters are not right or not aligned with 32k
                                                         or input pointer is NULL
                                    cEcTimeOut: erase timeout
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Erase32KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if (((blockAddr % BLOCK_SIZE_32K) != 0) || (pSfDevices == NULL))
    {
        return cEcInvalidParameter;
    }

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (retryCount--)
    {
        error = BlockErase32k(deviceId, blockAddr, blockCount, waitForCompletion, pSfDevices);
        if( error == cEcNoError )
        {
            break;
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Erases a block (64k) in serial flash.

    @param[in]  deviceId            the index of devices
    @param[in]  blockAddr           block address in serial flash to erase, offset of SPI space base address
    @param[in]  blockCount          number of blocks to erase
    @param[in]  retryCount          retry count
    @param[in]  waitForCompletion   set to true if need to wait
    @param[in]  pSfDevices          serial flash devices table, which contains device attributes and commands

    @return     Error_t             cEcNoError: erase success
                                    cEcInvalidParameter: input parameters are not right or not aligned with 64k
                                                         or input pointer is NULL
                                    cEcTimeOut: erase timeout
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Erase64KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if (((blockAddr % BLOCK_SIZE_64K) != 0) || (pSfDevices == NULL))
    {
        return cEcInvalidParameter;
    }

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (retryCount--)
    {
        error = BlockErase64k(deviceId, blockAddr, blockCount, waitForCompletion, pSfDevices);
        if( error == cEcNoError )
        {
            break;
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Determine whether the device is in the process of writing and erasing.

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     bool          TRUE: if a write or erase is in progress
                              FALSE: busying
**/
//-----------------------------------------------------------------------------
bool HalSflash_IsWriteInProgress(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);
    bool result = (rSpi.deviceCommandReturnedData & WIP) == WIP;

    END_MULTI_CS(cSpinLockSerialFlash);

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the serial flash device size.

    @param[in]  deviceId    the index of devices

    @return     uint32_t    device size in bytes
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_GetDeviceSize(SfDeviceIndex_t deviceId)
{
    uint32_t result = (rSpi.deviceRange0[deviceId].b.DV_RNG_0 + 1) * BLOCK_SIZE;
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the actual physical address of the SPI relative address.

    @param[in]  offset         offset based on SPI base address

    @return     uint32_t       INVALID_SPI_ADDR: when offset is incorrect, return this value
                               other: return SPI physical address
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_GetPhysicalAddr(uint32_t offset)
{
    if (offset > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
    {
        return INVALID_SPI_ADDR;
    }

    return (SPI_BASE_ADDRESS + offset);
}

//-----------------------------------------------------------------------------
/**
    @brief Set the clock of the SPI Configuration Register.

    @param[in]  enable               enable or disable SPI Clock Prescale
    @param[in]  systemClockDevider   SystemAXI Clock Devider

    @return     Error_t              cEcNoError: configure success
                                     cEcError: configure error
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_SetPreScaleClock(SystemClockPrescale_t enable, SystemClockDevide_t prescaleDevider)
{
    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    if (enable == cSpiClockPrescaleEnable)
    {
        rSpi.spiCfg.b.SPI_HCLK_SAMPLE_ENABLE = cSpiClockPrescaleEnable; ///< Data sample with SYSAXI_CLK generated clock
        rSpi.spiCfg.b.SPI_CLK_PRESCALE_EN = cSpiClockPrescaleEnable;    ///< Use the clock divider specified in the prescale divider
        rSpi.spiCfg.b.SPI_CLK_PRESCALE = prescaleDevider;               ///< SYSAXI_CLK / systemClockDevider
    }
    else
    {
        rSpi.spiCfg.b.SPI_CLK_PRESCALE_EN = cSpiClockPrescaleDisable;   ///< Use the clock divider specified in the descriptors
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief This function get block protection area information

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     return the block protection area information
**/
//-----------------------------------------------------------------------------
uint8_t HalSflash_GetBlockProtectionStatus(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint32_t status;

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    // Get Status Register
    IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);
    status = rSpi.deviceCommandReturnedData;

    END_MULTI_CS(cSpinLockSerialFlash);

    return status;
}

//-----------------------------------------------------------------------------
/**
    @brief This function set block protection area.

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands
    @param[in]  value         set protection flag

    @return     Error_t       cEcNoError       : set block protection area success
                              cEcTimeOut       : set block protection area time out
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_SetBlockProtection(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t value)
{
    //Error_t error = cEcNoError;

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    Error_t error = cEcNoError;
    volatile SpiStatusReg_t status;
    TimerTick_t tick;

    rSpi.commandDependent = 0;
    IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);

    tick = HalTimer_ReadGlobalTimerTick();
    status.all = rSpi.deviceCommandReturnedData;
    while (!status.b.writeEnableLatch)
    {
        IssueCommand(deviceId, pSfDevices->writeEnable, 0, 0, 0);

        // Check if write enable latch bit was set
        IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);

        status.all = rSpi.deviceCommandReturnedData;
        // WIP bit needs to be confirmed to be 0 before polling WEL bit.

        if (HalTimer_GetElapsedTimeUsec(tick) > WRITE_ENABLE_TIMEOUT_US)
        {
            error = cEcTimeOut;
            break;
        }
    }

    rSpi.commandDependent = value;
    IssueCommand(deviceId, pSfDevices->writeStatusReg, 0, 0, 1);

    error = WaitWhileBusy(deviceId, pSfDevices, PAGE_WRITE_TIMEOUT_US);

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief set sbe(single bit error) and dbe(double bit error) enable/disable for SPI FIFO.

    @param[in]  enable
                      FALSE:set the fifo ECC disable
                      TRUE:set the fifo ECC enable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_EnableFifoEcc(bool enable)
{
    rSpi.spiCfg.b.SPI_W_FIFO_ECC_EN = (enable) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief get ECC enable/disable status.

    @param[in]  void

    @return     bool
                      FALSE:the fifo ECC disable
                      TRUE: the fifo ECC enable
**/
//-----------------------------------------------------------------------------
bool HalSflash_GetFifoEccEnable(void)
{
    return rSpi.spiCfg.b.SPI_W_FIFO_ECC_EN;
}

//-----------------------------------------------------------------------------
/**
    @brief get ecc error type that happened for SPI.

    @param[in]  void

    @return     SpiFifoEccErrorType_t
                        cSpiEccFifoSingleBitError          ///< ecc single bit error.
                        cSpiEccFifoDoubleBitError          ///< ecc double bit error.
                        cNumberOfSpiFifoEccErrorType       ///< number of spi ecc error type.
**/
//-----------------------------------------------------------------------------
SpiFifoEccErrorType_t HalSflash_GetFifoEccErrorType(void)
{
    uint32_t intrStatus = 0;
    SpiFifoEccErrorType_t errorType = cNumberOfSpiFifoEccErrorType;

    if (HalSflash_GetFifoEccEnable())
    {
        //only check sbe/dbe status
        intrStatus = HalSflash_GetIntrStatus();
        if ((intrStatus & BIT(cSpiFifoDoubleBitErrorIntr)))
        {
            errorType = cSpiEccFifoDoubleBitError;
        }

        if ((intrStatus & BIT(cSpiFifoSingleBitErrorIntr)))
        {
            errorType = cSpiEccFifoSingleBitError;
        }
    }

    return errorType;
}

//-----------------------------------------------------------------------------
/**
    @brief enable/disable interrupt for specific type.

    @param[in]  intrType    interrupt type
    @param[in]  enable      FALSE:disable interrupt;
                            TRUE:enable interrupt;

    @return     Error_t     cEcNoError for success
                            cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EnableIntr(SpiIntrType_t intrType, bool enable)
{
    Error_t ret = cEcNoError;

    if (intrType < cNumberOfSpiIntrType)
    {
        if (enable)
        {
            rSpi.spiIntrMask.all &= ~BIT(intrType);
        }
        else
        {
            rSpi.spiIntrMask.all |= BIT(intrType);
        }
    }
    else
    {
        ret = cEcInvalidParameter;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status for spi.

    @param[in]  void

    @return    uint32_t     FALSE:not happened error
                            TRUE:happened error for each not reserved bit
                            BIT[0]           W_FIFO_INT
                            BIT[1]           W_FIFO_DOUBLE_BIT_ERROR_INT
                            BIT[2]           W_FIFO_SINGLE_BIT_ERROR_INT
                            BIT[31:3]        reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_GetIntrStatus(void)
{
    return rSpi.spiIntr.all & SPI_INT_STATUS_MASK;
}

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status for specific type.

    @param[in]  intrType    interrupt type

    @return     Error_t     cEcNoError for success
                            cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_ClrIntrStatus(SpiIntrType_t intrType)
{
    Error_t ret = cEcNoError;

    if (intrType < cNumberOfSpiIntrType)
    {
        ///< Maybe  more than one bit had been set,'=' operation make sure W1C corresponding interrupt bit,otherwise maybe cause to misclear other bit status.
        rSpi.spiIntr.all  = BIT(intrType);
    }
    else
    {
        ret = cEcInvalidParameter;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.

    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information

    @return     Error_t   cEcNoError for success
                          cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_GetFifoEccInformation(SpiFifoEccErrorType_t errorType,SpiFifoEccErrorInfo_t * errorInfo)
{
    if ((errorType > cSpiEccFifoDoubleBitError) || (errorInfo == NULL))
    {
        return cEcInvalidParameter;
    }

    if(errorType == cSpiEccFifoSingleBitError)
    {
        errorInfo->errorAddress = rSpi.spiEccErrorAddress.b.SPI_W_FIFO_CORR_ECC_ERR_ADDR;
        errorInfo->data = rSpi.spiCorrectableEccErrorDataSpiWFifoCorrEccErrData;
        errorInfo->ecc = (rSpi.spiEccErrorEcc.all >> SPI_SBE_ECC_VALUE_IDX) & SPI_ECC_VALUE_MASK;
        errorInfo->cnt = rSpi.spiEccErrorCount.b.SPI_W_FIFO_CORR_ECC_ERR_CNT;
    }
    else
    {
        errorInfo->errorAddress = rSpi.spiEccErrorAddress.b.SPI_W_FIFO_UNCORR_ECC_ERR_ADDR;
        errorInfo->data = rSpi.spiUncorrectableEccErrorDataSpiWFifoUncorrEccErrData;
        errorInfo->ecc = (rSpi.spiEccErrorEcc.all >> SPI_DBE_ECC_VALUE_IDX) & SPI_ECC_VALUE_MASK;
        errorInfo->cnt = rSpi.spiEccErrorCount.b.SPI_W_FIFO_UNCORR_ECC_ERR_CNT;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief inject sbe(single bit error) and dbe(double bit error) state.

    @param[in]  errorType    ecc error type
    @param[in]  enable       FALSE:disable inject error for errorType;
                             TRUE:enable inject error for errorType;

    @return     Error_t      cEcNoError for success
                             cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_InjectFifoEccError(SpiFifoEccErrorType_t errorType, bool enable)
{
    if (errorType > cSpiEccFifoDoubleBitError)
    {
        return cEcInvalidParameter;
    }

    //operation is mutex for inject single bit error and double bit error;
    //Note:SPI_W_FIFO_CORR_ECC_ERR_INJ is always zero when reading back.
    if (errorType == cSpiEccFifoSingleBitError)
    {
        if (enable)
        {
            //if inject double bit error,we must disable inject single bit error.
            rSpi.spiCfg.b.SPI_W_FIFO_UNCORR_ECC_ERR_INJ = 0;
        }

        rSpi.spiCfg.b.SPI_W_FIFO_CORR_ECC_ERR_INJ = (enable) ? 1 : 0;
    }
    else
    {
            //if inject single bit error,we must disable inject double bit error.
        if (enable)
        {
            rSpi.spiCfg.b.SPI_W_FIFO_CORR_ECC_ERR_INJ = 0;
        }

        rSpi.spiCfg.b.SPI_W_FIFO_UNCORR_ECC_ERR_INJ = (enable) ? 1 : 0;
    }

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Determine whether the incoming address is a valid SPI address.

    @param[in]  addr      the offset address of SPI address space

    @return     bool      TRUE: input offset is valid
                          FALSE: input offset is invalid
**/
//-----------------------------------------------------------------------------
bool IsValidAddr(uint32_t addr)
{
    if (rSpi.deviceRange0[0].b.EN_0)
    {
        if (addr <= ((rSpi.deviceRange0[0].b.DV_RNG_0 + 1) * BLOCK_SIZE))
        {
            return TRUE;
        }
    }
    else if (rSpi.deviceRange0[1].b.EN_0 && (rSpi.spiCfg.b.DV_ALLCT == 2))
    {
        if (addr <= (((rSpi.deviceRange0[0].b.DV_RNG_0 + 1) * BLOCK_SIZE) + (rSpi.deviceRange0[1].b.DV_RNG_0 + 1) * BLOCK_SIZE))
        {
            return TRUE;
        }
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Issue a command to external device.

    @param[in]  deviceId        the index of devices
    @param[in]  command         command
    @param[in]  isReturn        specify whether the External Device command returns device specific data
                                true: return specified size data
                                false: no return
    @param[in]  returnlength    specify the length of device return data in bytes, only Bravera SC5 if isReturn is true
                                    0: 1 byte
                                    1: 2 bytes
                                    2: 3 bytes
                                    4: 4 bytes
    @param[in]  additionalByte  specify the number of additional bytes is sent to external device

    @return     void
**/
//-----------------------------------------------------------------------------
static void IssueCommand(SfDeviceIndex_t deviceId, uint8_t command, bool isReturn, uint32_t returnlength, uint8_t additionalByte)
{
    volatile DeviceCommandControl_t deviceCommandControl = {0};

    deviceCommandControl.b.DV_CMD = command;
    deviceCommandControl.b.DV_RD_LEN = returnlength;
    deviceCommandControl.b.DV_RD_W = isReturn;
    deviceCommandControl.b.DV_CMD_LEN = additionalByte;
    deviceCommandControl.b.EXT_DV_SEL = deviceId;

    rSpi.deviceCommandControl.all = deviceCommandControl.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Issues a write enable command. The function returns only when the spi flash
           part has confirmed readiness to receive a write/erase command.

    @param[in]  deviceId        the index of devices
    @param[in]  pSfDevices      serial flash devices table, which contains device attributes and commands

    @return     Error_t         cEcNoError       : set write enable success
                                cEcTimeOut       : set write enable time out
                                cEcIllegalRequest: device write protect
**/
//-----------------------------------------------------------------------------
static Error_t IssueWriteEnableCommand(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t const* pSfDevices)
{
    Error_t error = cEcNoError;
    volatile SpiStatusReg_t status;
    TimerTick_t tick;

    rSpi.commandDependent = 0;

    IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);

    tick = HalTimer_ReadGlobalTimerTick();
    status.all = rSpi.deviceCommandReturnedData;

    if (status.all & CHECK_PROTECTED_AREA)
    { // Write protect
        return cEcIllegalRequest;
    }

    while (!status.b.writeEnableLatch)
    {
        IssueCommand(deviceId, pSfDevices->writeEnable, 0, 0, 0);

        // Check if write enable latch bit was set
        IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);

        status.all = rSpi.deviceCommandReturnedData;
        // WIP bit needs to be confirmed to be 0 before polling WEL bit.

        if (HalTimer_GetElapsedTimeUsec(tick) > WRITE_ENABLE_TIMEOUT_US)
        {
            error = cEcTimeOut;
            break;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function issues an erase chip command.

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     Error_t       cEcNoError: erase success
                              cEcTimeOut: erase time out
**/
//-----------------------------------------------------------------------------
static Error_t IssueEraseChipCommand(SfDeviceIndex_t deviceId,const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    rSpi.commandDependent = 0;
    IssueCommand(deviceId, pSfDevices->bulkErase, 0, 0, 0);

    return WaitWhileBusy(deviceId, pSfDevices, CHIP_ERASE_TIMEOUT_US);
}

//-----------------------------------------------------------------------------
/**
    @brief Wait While Busy.

    @param[in]  deviceId        the index of devices
    @param[in]  pSfDevices      serial flash devices table, which contains device attributes and commands
    @param[in]  timeOutUsec     wait time out

    @return     Error_t      cEcNoError for no error, else timed out
**/
//-----------------------------------------------------------------------------
static Error_t WaitWhileBusy(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeOutUsec)
{
    TimerTick_t tick;
    volatile SpiStatusReg_t status;

    tick = HalTimer_ReadGlobalTimerTick();
    while (HalTimer_GetElapsedTimeUsec(tick) <= timeOutUsec)
    {
        IssueCommand(deviceId, pSfDevices->readStatusReg, 1, 0, 0);

        status.all = rSpi.deviceCommandReturnedData;
        // D_PRINTF("status|%2x\n", status);
        if (!status.b.writeInProgress)
        {
            return cEcNoError;
        }
    }
    D_PRINTF("Time Out\n");
    return cEcTimeOut;
}

//-----------------------------------------------------------------------------
/**
    @brief Page Write

    @param[in]  deviceId      the index of devices
    @param[in]  pBuffer       the pointer of source data
    @param[in]  address       relative target address in serial flash
    @param[in]  length        length in bytes but must be multiple of 4
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     Error_t       cEcNoError         : write success
                              cEcInvalidParameter: input parameters are not right
                              cEcTimeOut         : page write time out
                              cEcIllegalRequest  : device write protect
**/
//-----------------------------------------------------------------------------
static Error_t PageWrite(SfDeviceIndex_t deviceId, const uint8_t* pBuffer, uint32_t baseAddress, uint32_t length,
                           const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    const uint32_t endAddress = baseAddress + length;
    uint32_t targetAddr = SPI_BASE_ADDRESS + baseAddress;
    bool bTimeout = FALSE;
    Error_t error = cEcNoError;

    if (deviceId == cSfDeviceIndex0)
    {
        if (endAddress > HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        if (baseAddress < HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
        if (endAddress > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
        {
            return cEcInvalidParameter;
        }
    }

    if (length > SFLASH_PAGE_SIZE)
    {
        return cEcInvalidParameter;
    }

    if (WaitWhileBusy(deviceId, pSfDevices, PAGE_WRITE_TIMEOUT_US) != cEcNoError)
    {
        return cEcTimeOut;
    }

    // HalCpu_InsertDataMemoryBarrier();

    /// Write enable
    error = IssueWriteEnableCommand(deviceId, pSfDevices);
    if (error != cEcNoError)
    { // cEcTimeOut, cEcIllegalRequest
        return error;
    }

    /// To wait for all data have been written to the Write FIFO.
    rSpi.deviceWriteFifoHold.b.DV_W_FIFO_HLD = 1;

    /// To support data program from dram to SPI FIFO.
    // memcpy((void *)targetAddr, (void *)pBuffer, length);
    // Mrvl_MemCopy((void *)targetAddr, (void *)pBuffer, length);
    // Mrvl_MemCopyU8((void *)targetAddr, (void *)pBuffer, length);

    if ((((uint32_t)targetAddr & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
        && (((uint32_t)pBuffer & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
        && (((length & SPI_ADDR_SIZE_WORD_ALIGN_MASK)) == 0))
    {
        /// Fast Read (0x0B) commands for word read access
        Mrvl_MemCopyU32((uint32_t*)targetAddr, (uint32_t*)pBuffer, length/BYTES_OF_WORD);
    }
    /// 2.if condition not meet word access,then choose halfword access for performance.
    else if ((((uint32_t)targetAddr & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
    && (((uint32_t)pBuffer & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
    && (((length & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK)) == 0))
    {
        /// Fast Read (0x0B) commands for halfword read access
        Mrvl_MemCopyU16((uint16_t*)targetAddr, (uint16_t*)pBuffer, length/BYTES_OF_HALFWORD);
    }
    /// 3.if condition not meet word and halfword access,at last choose byte access.
    else
    {
        /// Fast Read (0x0B) commands for byte read access
        Mrvl_MemCopyU8((uint8_t*)targetAddr, (uint8_t*)pBuffer, length);
    }

    /// JIRA SSDFWVEGA-2542: Start the transfer.
    /// Please remove the code DV_W_FIFO_HLD, it is workaround for FPGA only.
    rSpi.deviceWriteFifoHold.b.DV_W_FIFO_HLD = 0;


    Mrvl_WaitUntil(rSpi.spiIntr.b.SPI_W_FIFO_INT, 100000, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }

    HalSflash_ClrIntrStatus(cSpiWriteFifoIntr);

    return WaitWhileBusy(deviceId, pSfDevices, PAGE_WRITE_TIMEOUT_US);
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases specified sectors

    @param[in]  deviceId      the index of devices
    @param[in]  sectorAddr    start sector address to be erased,
    @param[in]  sectorCount   sector count to erase
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     Error_t       cEcNoError         : erase success
                              cEcInvalidParameter: input parameters are not right
                              cEcTimeOut         : erase time out
                              cEcIllegalRequest  : device write protect
**/
//-----------------------------------------------------------------------------
static Error_t EraseSectors(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount,
                               const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error = cEcNoError;
    const uint32_t endAddress = (sectorAddr + (sectorCount * pSfDevices->sectorSize));

    if (WaitWhileBusy(deviceId, pSfDevices, SECTOR_ERASE_TIMEOUT_US) != cEcNoError)
    {
        return cEcTimeOut;
    }

    if (deviceId == cSfDeviceIndex0)
    {
        if (endAddress > HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        if (sectorAddr < HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
        if (endAddress > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
        {
            return cEcInvalidParameter;
        }
    }

    while (sectorCount--)
    {
        error = IssueWriteEnableCommand(deviceId, pSfDevices);
        if (error == cEcNoError)
        {
            rSpi.commandDependent = sectorAddr;
            IssueCommand(deviceId, pSfDevices->sectorErase4k, 0, 0, (rSpi.spiCfg.b.SPI_ADDR_MODE? 4 : 3));

            error = WaitWhileBusy(deviceId, pSfDevices, SECTOR_ERASE_TIMEOUT_US);
            if (error != cEcNoError)
            {
                break;
            }
            sectorAddr += pSfDevices->sectorSize;
        }
        else
        {
            break;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases specified 64K block of flash.

    @param[in]  deviceId              the index of devices
    @param[in]  blockAddr             start block address
    @param[in]  blockCount            block count to erase
    @param[in]  waitForCompletion     set to true if need to wait
    @param[in]  pSfDevices            serial flash devices table, which contains device attributes and commands

    @return     Error_t               cEcNoError         : erase success
                                      cEcInvalidParameter: input parameters are not right
                                      cEcTimeOut         : erase time out
                                      cEcIllegalRequest  : device write protect
**/
//-----------------------------------------------------------------------------
static Error_t BlockErase64k(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, WaitForCompletion_t waitForCompletion,
                              const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error = cEcNoError;
    uint32_t block;
    const uint32_t endAddress = (blockAddr + (BLOCK_SIZE_64K * blockCount));

    if (deviceId == cSfDeviceIndex0)
    {
        if (endAddress > HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        if (blockAddr < HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
        if (endAddress > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
        {
            return cEcInvalidParameter;
        }
    }

    for (block = 0; block < blockCount; block++)
    {
        error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);

        error = IssueWriteEnableCommand(deviceId, pSfDevices);
        if (error == cEcNoError)
        {
            rSpi.commandDependent = blockAddr;
            IssueCommand(deviceId, pSfDevices->blockErase64k, 0, 0, (rSpi.spiCfg.b.SPI_ADDR_MODE? 4 : 3));

            if (waitForCompletion == cWaitForCompletion)
            {
                error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);
                // D_PRINTF("waitForCompletion error|%x\n", error);
            }
        }
        else
        {
            break;
        }

        // Block erased successfully
        if (error == cEcNoError)
        {
            blockAddr += BLOCK_SIZE_64K;
        }
        else
        {
            break;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function erases specified 32K block of flash.

    @param[in]  deviceId              the index of devices
    @param[in]  blockAddr             start block address
    @param[in]  blockCount            block count to erase
    @param[in]  waitForCompletion     set to true if need to wait
    @param[in]  pSfDevices            serial flash devices table, which contains device attributes and commands

    @return     Error_t               cEcNoError         : erase success
                                      cEcInvalidParameter: input parameters are not right
                                      cEcTimeOut         : erase time out
                                      cEcIllegalRequest  : device write protect
**/
//-----------------------------------------------------------------------------
static Error_t BlockErase32k(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, WaitForCompletion_t waitForCompletion,
                               const SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error = cEcNoError;
    uint32_t block;
    bool is4BytesAddressMode = rSpi.spiCfg.b.SPI_ADDR_MODE;
    const uint32_t endAddress = (blockAddr + (BLOCK_SIZE_32K * blockCount));

    if (deviceId == cSfDeviceIndex0)
    {
        if (endAddress > HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        if (blockAddr < HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
        if (endAddress > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
        {
            return cEcInvalidParameter;
        }
    }

    for (block = 0; block < blockCount; block++)
    {
        error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);

        error = IssueWriteEnableCommand(deviceId, pSfDevices);
        if (error == cEcNoError)
        {
            rSpi.commandDependent = blockAddr;
            if (is4BytesAddressMode)
            { // Erase 32K not support 4B address command
                return cEcInvalidCommand;
            }
            else
            {
                IssueCommand(deviceId, pSfDevices->blockErase32k, 0, 0, 3);
            }

            if (waitForCompletion == cWaitForCompletion)
            {
                error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);
            }
        }
        else
        {
            break;
        }

        // Block erased successfully
        if (error == cEcNoError)
        {
            blockAddr += BLOCK_SIZE_32K;
        }
        else
        {
            break;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Calculate the next address, which is page size aligned.

    @param[in]  address          address
    @param[in]  alignedSize      the aligned size

    @return     uint32_t         Returns the next aligned address at the beginning of the address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextMultipleBoundary(uint32_t address, uint32_t alignedSize)
{
    return (alignedSize * (((address + alignedSize) - 1) / alignedSize));
}
//-----------------------------------------------------------------------------
/**
    @brief This function erases specified 64K/4K size of flash.

    @param[in]  deviceId              the index of devices
    @param[in]  blockAddr             start block address
    @param[in]  blockCount            block count to erase
    @param[in]  waitForCompletion     set to true if need to wait
    @param[in]  pSfDevices            serial flash devices table, which contains device attributes and commands

    @return     Error_t               cEcNoError: erase success
                                      cEcInvalidParameter: input parameters are not right
                                      cEcTimeOut: erase time out
**/
//-----------------------------------------------------------------------------
static Error_t AutoBlockErase(SfDeviceIndex_t deviceId, uint32_t sectorAddr, uint32_t sectorCount, WaitForCompletion_t waitForCompletion,
                                SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error = cEcNoError;
    uint32_t block, blockCnt;
    uint32_t size = sectorCount * SFLASH_SIZE_SECTOR;
    const uint32_t endAddress = (sectorAddr + size);

    if (deviceId == cSfDeviceIndex0)
    {
        if (endAddress > HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        if (sectorAddr < HalSflash_GetDeviceSize(cSfDeviceIndex0))
        {
            return cEcInvalidParameter;
        }
        if (endAddress > (HalSflash_GetDeviceSize(cSfDeviceIndex0) + HalSflash_GetDeviceSize(cSfDeviceIndex1)))
        {
            return cEcInvalidParameter;
        }
    }
    while(sectorCount)
    {
        if((sectorAddr % BLOCK_SIZE_64K == 0) && (size >= BLOCK_SIZE_64K))
        {
            blockCnt = ALIGN_CEIL(size, BLOCK_SIZE_64K) / BLOCK_SIZE_64K;
            for (block = 0; block < blockCnt; block++)
            {
                error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);

                error = IssueWriteEnableCommand(deviceId, pSfDevices);
                if (error == cEcNoError)
                {
                    rSpi.commandDependent = sectorAddr;
                    IssueCommand(deviceId, pSfDevices->blockErase64k, 0, 0, (rSpi.spiCfg.b.SPI_ADDR_MODE? 4 : 3));

                    if (waitForCompletion == cWaitForCompletion)
                    {
                        error = WaitWhileBusy(deviceId, pSfDevices, BLOCK_64K_ERASE_TIMEOUT_US);
                    }
                }
                else
                {
                    break;
                }

                // Block erased successfully
                if (error == cEcNoError)
                {
                    sectorAddr += BLOCK_SIZE_64K;
                    sectorCount -= BLOCK_SIZE_64K / SFLASH_SIZE_SECTOR;
                    size -= BLOCK_SIZE_64K;
                    // Debug_Log(cLogSerialFlash, cLogInfo, ("[SNF] 64KB rsvd sector count|%d size|%x Noraddress\n", sectorCount, size, sectorAddr));
                    if(sectorCount < (BLOCK_SIZE_64K / SFLASH_SIZE_SECTOR))
                    {
                        error = EraseSectors(deviceId, sectorAddr, sectorCount, pSfDevices);
                        if(error == cEcNoError)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    break;
                }
                if(sectorCount == 0)
                {
                    break;
                }
            }
        }
        else
        {
            // Debug_Log(cLogSerialFlash, cLogInfo, ("[SNF] Erase 4KB NORaddr|%x\n", sectorAddr));
            error = IssueWriteEnableCommand(deviceId, pSfDevices);
            if (error == cEcNoError)
            {
                rSpi.commandDependent = sectorAddr;
                IssueCommand(deviceId, pSfDevices->sectorErase4k, 0, 0, 3);
                error = WaitWhileBusy(deviceId, pSfDevices, SECTOR_ERASE_TIMEOUT_US);
                if (error != cEcNoError)
                {
                    break;
                }
                sectorAddr += pSfDevices->sectorSize;
                size -= SFLASH_SIZE_SECTOR;
                sectorCount--;
                // Debug_Log(cLogSerialFlash, cLogInfo, ("[SNF] 4KB rsvd sector count|%d\n", sectorCount));
                if(sectorCount == 0)
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
    }
    return error;
}

Error_t HalSflash_AutoEraseBlock(SfDeviceIndex_t deviceId, uint32_t sectorAddr, uint32_t sectorCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if ((pSfDevices == NULL) || (sectorAddr % pSfDevices->sectorSize) != 0)
    {
        return cEcInvalidParameter;
    }

    BEGIN_MULTI_CS(cSpinLockSerialFlash);

    while (retryCount--)
    {
        error = AutoBlockErase(deviceId, sectorAddr, sectorCount, waitForCompletion, pSfDevices);

        if (error == cEcNoError)
        {
            break;
        }
    }

    END_MULTI_CS(cSpinLockSerialFlash);

    return error;
}

Error_t HalSflash_Aging_Read(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint32_t endAddr;
    uint8_t* pDestination = (uint8_t*) pBuffer;
    uint8_t* pSource      = (uint8_t*)(SPI_BASE_ADDRESS + flashAddr);
    Error_t error = cEcNoError;

    endAddr = flashAddr + size;

    if ((!IsValidAddr(flashAddr)) || (!IsValidAddr(endAddr)))
    {
        error = cEcInvalidParameter;
    }
    else
    {
        error = WaitWhileBusy(deviceId, pSfDevices, PAGE_READ_TIMEOUT_US);

        if (rSpi.deviceDesc0[deviceId].b.DT_RD_FLSH_CMD_0  == cSpiFastReadCmd)
        {   /// memcpy linked from ARM DS IDE library is optimized for performance,it will cause to fast read failure,optimization for memory copy is forbidden.
            /// fast read Mode for SPI,Make sure the address and access size are nature aligned and followed by subsequent accesses that are of the same
            /// size (byte,halfword, or word) plus n of the previous address (where n is 1 for a byte access, 2 is for a halfword access, and 4 is for a word access).

            /// 1.when execute fast read,firstly choose word access for performance.
            if ((((uint32_t)pDestination & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
                && (((uint32_t)pSource & SPI_ADDR_SIZE_WORD_ALIGN_MASK) == 0)
                && (((size & SPI_ADDR_SIZE_WORD_ALIGN_MASK)) == 0))
            {
                /// Fast Read (0x0B) commands for word read access
                Mrvl_MemCopyU32((uint32_t*)pDestination, (uint32_t*)pSource, size/BYTES_OF_WORD);
            }
            /// 2.if condition not meet word access,then choose halfword access for performance.
            else if ((((uint32_t)pDestination & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
            && (((uint32_t)pSource & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK) == 0)
            && (((size & SPI_ADDR_SIZE_HALFWORD_ALIGN_MASK)) == 0))
            {
                /// Fast Read (0x0B) commands for halfword read access
                Mrvl_MemCopyU16((uint16_t*)pDestination, (uint16_t*)pSource, size/BYTES_OF_HALFWORD);
            }
            /// 3.if condition not meet word and halfword access,at last choose byte access.
            else
            {
                /// Fast Read (0x0B) commands for byte read access
                Mrvl_MemCopyU8(pDestination, pSource, size);
            }
        }
        else
        {   /// Dual and Quad fast read Mode for SPI,reading address and size must be aligned in word granularity(32bit) by spec.
            if (((uint32_t)pDestination & SPI_ADDR_SIZE_WORD_ALIGN_MASK)
                || ((uint32_t)pSource & SPI_ADDR_SIZE_WORD_ALIGN_MASK)
                || (size & SPI_ADDR_SIZE_WORD_ALIGN_MASK))
            {
                error = cEcInvalidParameter;
            }
            else
            {
                Mrvl_MemCopyU32((uint32_t*)pDestination, (uint32_t*)pSource, size/BYTES_OF_WORD);
            }
        }
    }
    return error;
}

Error_t HalSflash_Aging_Program(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    uint8_t* pBuf;
    uint32_t bytesToWrite;
    Error_t error;

    if (pSfDevices == NULL)
    {
        return cEcInvalidParameter;
    }

    error = cEcError;
    pBuf = pBuffer;
    bytesToWrite = MIN(size, SFLASH_PAGE_SIZE);

    while (size > 0)
    {
        if (((flashAddr % 4) != 0) || (bytesToWrite < 4))
        {
            /// write must start at 4 bytes aligned address, write only one byte otherwise
            bytesToWrite = 1;
        }
        else
        {
            if ((flashAddr / SFLASH_PAGE_SIZE) != ((flashAddr + bytesToWrite - 1) / SFLASH_PAGE_SIZE))
            {
                /// write crosses two pages, first write to the end of the current page
                bytesToWrite = RoundUpToNextMultipleBoundary(flashAddr, SFLASH_PAGE_SIZE) - flashAddr;
            }
            else if ((bytesToWrite % 4) != 0)
            {
                /// write must end at 4 bytes aligned address, write until byte boundary
                bytesToWrite -= (bytesToWrite % 4);
            }
        }

        error = PageWrite(deviceId, pBuf, flashAddr, bytesToWrite, pSfDevices);
        if (error != cEcNoError)
        {
            break;
        }
        else
        {
            pBuf += bytesToWrite;
            flashAddr += bytesToWrite;
            size -= bytesToWrite;

            /// for the next write
            bytesToWrite = MIN(size, SFLASH_PAGE_SIZE);
        }
    }
    return error;
}

Error_t HalSflash_Aging_Compare(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
uint32_t endAddr, result;
    uint8_t* pSource      = (uint8_t*)(SPI_BASE_ADDRESS + flashAddr);

    endAddr = flashAddr + size;

    if ((!IsValidAddr(flashAddr)) || (!IsValidAddr(endAddr)))
    {
        return cEcInvalidParameter;
    }

    Error_t error = WaitWhileBusy(deviceId, pSfDevices, PAGE_READ_TIMEOUT_US);
    result = memcmp(pBuffer, (void*)pSource, size);

    return result == 0 ? cEcNoError : cEcError;}

Error_t HalSflash_Aging_EraseSector(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if ((pSfDevices == NULL) || ((sectorAddr % pSfDevices->sectorSize) != 0))
    {
        return cEcInvalidParameter;
    }

    while (retryCount--)
    {
        error = EraseSectors(deviceId, sectorAddr, sectorCount, pSfDevices);
        if (error == cEcNoError)
        {
            break;
        }
    }
    return error;
}

Error_t HalSflash_Aging_Erase64KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if (((blockAddr % BLOCK_SIZE_64K) != 0) || (pSfDevices == NULL))
    {
        return cEcInvalidParameter;
    }
    // D_PRINTF("rSpi.spiCfg.b.SPI_ADDR_MODE|%x\n", rSpi.spiCfg.b.SPI_ADDR_MODE);
    while (retryCount--)
    {
        error = BlockErase64k(deviceId, blockAddr, blockCount, waitForCompletion, pSfDevices);
        if( error == cEcNoError )
        {
            break;
        }
    }

    return error;
}

Error_t HalSflash_Aging_AutoEraseBlock(SfDeviceIndex_t deviceId, uint32_t sectorAddr, uint32_t sectorCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error;

    error = cEcError;

    if ((pSfDevices == NULL) || (sectorAddr % pSfDevices->sectorSize) != 0)
    {
        return cEcInvalidParameter;
    }

    while (retryCount--)
    {
        error = AutoBlockErase(deviceId, sectorAddr, sectorCount, waitForCompletion, pSfDevices);

        if (error == cEcNoError)
        {
            break;
        }
    }

    return error;
}
