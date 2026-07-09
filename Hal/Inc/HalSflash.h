// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalSflash.h
*
* The serial flash module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "BuildCommon.h"
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define INVALID_SPI_ADDR                     0x0                ///< Invalid SPI physical adderss

#define ENABLE_4B_ADDRESS_FEATURE           (0xB7)              ///< Enable 4 Bytes Address Feature
#define DISABLE_4B_ADDRESS_FEATURE          (0xE9)              ///< Disable 4 Bytes Address Feature
#define Device_16MB_SIZE                    (0x01000000)        ///< NOR flash 3 Bytes address max size

#define BLOCK_SIZE_32K                      (32 * KBYTE)        ///< Serial flash block size 32k
#define BLOCK_SIZE_64K                      (64 * KBYTE)        ///< Serial flash block size 64k

#define SFLASH_SIZE_SECTOR                  ( 4 * KBYTE)
#define SFLASH_SIZE_PAGE                    (256)

#define CHECK_PROTECTED_AREA                (0x5C)              ///< Write protect bit at status register
#define WRITE_ENABLE_TIMEOUT_US             (1000)              ///< Set write enable timeout
#define SPI_SBE_TRIGGER_ASSERT_MAX_NUM      (0x2000)            ///< Trigger ASSERT when single bit error count greater than or equal to it.

/// @brief Read Data Transfer Command
typedef enum
{
    cSpiFastReadCmd            = 0x0B,                          ///< Fast Read for byte, halfword, or word read access
    cSpiDualFastReadCmd        = 0x3B,                          ///< Dual Fast Read for word read access
    cSpiQuadFastReadCmd        = 0x6B,                          ///< Quad Fast Read for word read access
}SpiFastReadCmd_t;

#define SFH_SECTOR(area)                    (SFH_##area##_START)
#define SFH_ADDR(area)                      (SFH_##area##_BYTE)
#define SFH_SECTOR_CNT(area)                (SFH_##area##_COUNT)

//NOR Address//
// LOADER size 128 KB * 2
#define SFH_LOADER_START                    (0)
#define SFH_LOADER_BYTE                     (SFH_LOADER_START * SFLASH_SIZE_SECTOR)
#define SFH_LOADER_COUNT                    (64)

// SBL size 512 KB * 2
#define SFH_SBL_START                       (SFH_LOADER_START + SFH_LOADER_COUNT)  // 64
#define SFH_SBL_BYTE                        (SFH_SBL_START * SFLASH_SIZE_SECTOR)
#define SFH_SBL_COUNT                       (256)

// Fcl size 128 KB * 2
#define SFH_FCL_START                       (SFH_SBL_START + SFH_SBL_COUNT)  // 64
#define SFH_FCL_BYTE                        (SFH_FCL_START * SFLASH_SIZE_SECTOR)
#define SFH_FCL_COUNT                       (64)

// FW size 4 MB
#define SFH_FW_START                        (SFH_FCL_START + SFH_FCL_COUNT)        // 192
#define SFH_FW_BYTE                         (SFH_FW_START * SFLASH_SIZE_SECTOR)
#define SFH_FW_COUNT                        (1024)

#define SFH_HWINFO_START                    (SFH_FW_START + SFH_FW_COUNT)
#define SFH_HWINFO_BYTE                     (SFH_HWINFO_START * SFLASH_SIZE_SECTOR)
#define SFH_HWINFO_COUNT                    (1)

#define SFH_DRAMINFO_START                  (SFH_HWINFO_START + SFH_HWINFO_COUNT)
#define SFH_DRAMINFO_BYTE                   (SFH_DRAMINFO_START * SFLASH_SIZE_SECTOR)
#define SFH_DRAMINFO_COUNT                  (1)

#define SFH_OVERRIDR_START                  (SFH_DRAMINFO_START + SFH_DRAMINFO_COUNT)
#define SFH_OVERRIDR_BYTE                   (SFH_OVERRIDR_START * SFLASH_SIZE_SECTOR)
#define SFH_OVERRIDR_COUNT                  (1)

#define SFH_REMAP_START                     (SFH_OVERRIDR_START + SFH_OVERRIDR_COUNT)
#define SFH_REMAP_BYTE                      (SFH_REMAP_START * SFLASH_SIZE_SECTOR)
#define SFH_REMAP_COUNT                     (42)

// QS
#define SFH_QUICK_IDX_START                 (SFH_REMAP_START + SFH_REMAP_COUNT)
#define SFH_QUICK_IDX_BYTE                  (SFH_QUICK_IDX_START * SFLASH_SIZE_SECTOR)
#define SFH_QUICK_IDX_COUNT                 (6)

#define SFH_CRC_START                       (SFH_QUICK_IDX_START + SFH_QUICK_IDX_COUNT)
#define SFH_CRC_BYTE                        (SFH_CRC_START * SFLASH_SIZE_SECTOR)
#define SFH_CRC_COUNT                       (1)

#define SFH_HEADER_START                    (SFH_CRC_START + SFH_CRC_COUNT)
#define SFH_HEADER_BYTE                     (SFH_HEADER_START * SFLASH_SIZE_SECTOR)
#define SFH_HEADER_COUNT                    (SI_PAYLOAD_SIZE_HEADER / SFLASH_SIZE_SECTOR)

#define SFH_MPINFO_START                    (SFH_HEADER_START + SFH_HEADER_COUNT)
#define SFH_MPINFO_BYTE                     (SFH_MPINFO_START * SFLASH_SIZE_SECTOR)
#define SFH_MPINFO_COUNT                    (1)

#define SFH_PLIST1_START                    (SFH_MPINFO_START + SFH_MPINFO_COUNT)
#define SFH_PLIST1_BYTE                     (SFH_PLIST1_START * SFLASH_SIZE_SECTOR)
#define SFH_PLIST1_COUNT                    (SI_PAYLOAD_SIZE_PLIST1 / SFLASH_SIZE_SECTOR)

#define SFH_PLIST2_START                    (SFH_PLIST1_START + SFH_PLIST1_COUNT)
#define SFH_PLIST2_BYTE                     (SFH_PLIST2_START * SFLASH_SIZE_SECTOR)
#define SFH_PLIST2_COUNT                    (SI_PAYLOAD_SIZE_PLIST2 / SFLASH_SIZE_SECTOR)

#define SFH_DEVICEPROPERTY_START            (SFH_PLIST2_START + SFH_PLIST2_COUNT)
#define SFH_DEVICEPROPERTY_BYTE             (SFH_DEVICEPROPERTY_START * SFLASH_SIZE_SECTOR)
#define SFH_DEVICEPROPERTY_COUNT            (1)

#define SFH_DEVICEPROPERTYBACKUP_START      (SFH_DEVICEPROPERTY_START + SFH_DEVICEPROPERTY_COUNT)
#define SFH_DEVICEPROPERTYBACKUP_BYTE       (SFH_DEVICEPROPERTYBACKUP_START * SFLASH_SIZE_SECTOR)
#define SFH_DEVICEPROPERTYBACKUP_COUNT      (SFH_DEVICEPROPERTY_COUNT)

#define SFH_SP_START                        (SFH_DEVICEPROPERTYBACKUP_START + SFH_DEVICEPROPERTYBACKUP_COUNT)
#define SFH_SP_BYTE                         (SFH_SP_START * SFLASH_SIZE_SECTOR)
#define SFH_SP_COUNT                        (2)

#define SFH_LF_START                        (SFH_SP_START + SFH_SP_COUNT)
#define SFH_LF_BYTE                         (SFH_LF_START * SFLASH_SIZE_SECTOR)
#define SFH_LF_COUNT                        (128)

#define SFH_PLPINFO_START                   (SFH_LF_START + SFH_LF_COUNT)
#define SFH_PLPINFO_BYTE                    (SFH_PLPINFO_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPINFO_COUNT                   (2)

#define SFH_MINIDUMP_START                  (SFH_PLPINFO_START + SFH_PLPINFO_COUNT)
#define SFH_MINIDUMP_BYTE                   (SFH_MINIDUMP_START * SFLASH_SIZE_SECTOR)
#define SFH_MINIDUMP_COUNT                  (256)

#define SFH_MINIDUMPINFO_START              (SFH_MINIDUMP_START + SFH_MINIDUMP_COUNT)
#define SFH_MINIDUMPINFO_BYTE               (SFH_MINIDUMPINFO_START * SFLASH_SIZE_SECTOR)
#define SFH_MINIDUMPINFO_COUNT              (1)

#define SFH_WORKLOADLOG_START               (SFH_MINIDUMPINFO_START + SFH_MINIDUMPINFO_COUNT)
#define SFH_WORKLOADLOG_BYTE                (SFH_WORKLOADLOG_START * SFLASH_SIZE_SECTOR)
#define SFH_WORKLOADLOG_COUNT               (16)

#define SFH_WORKLOADLOGPREV_START           (SFH_WORKLOADLOG_START + SFH_WORKLOADLOG_COUNT)
#define SFH_WORKLOADLOGPREV_BYTE            (SFH_WORKLOADLOGPREV_START * SFLASH_SIZE_SECTOR)
#define SFH_WORKLOADLOGPREV_COUNT           (1)

#define SFH_EOLLOOP_START                   (SFH_WORKLOADLOGPREV_START + SFH_WORKLOADLOGPREV_COUNT)
#define SFH_EOLLOOP_BYTE                    (SFH_EOLLOOP_START * SFLASH_SIZE_SECTOR)
#define SFH_EOLLOOP_COUNT                   (1)

#define SFH_TRACE_START                     (SFH_EOLLOOP_START + SFH_EOLLOOP_COUNT)
#define SFH_TRACE_BYTE                      (SFH_TRACE_START * SFLASH_SIZE_SECTOR)
#define SFH_TRACE_COUNT                     (1)

#define SFH_PLPMRK0_START                   (SFH_TRACE_START + SFH_TRACE_COUNT)
#define SFH_PLPMRK0_BYTE                    (SFH_PLPMRK0_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPMRK0_COUNT                   (1)

#define SFH_PLPMRK1_START                   (SFH_PLPMRK0_START + SFH_PLPMRK0_COUNT)
#define SFH_PLPMRK1_BYTE                    (SFH_PLPMRK1_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPMRK1_COUNT                   (1)

#define SFH_PLPMRKA_START                   (SFH_PLPMRK1_START + SFH_PLPMRK1_COUNT)
#define SFH_PLPMRKA_BYTE                    (SFH_PLPMRKA_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPMRKA_COUNT                   (1)

#define SFH_PLPEXD_START                    (SFH_PLPMRKA_START + SFH_PLPMRKA_COUNT)
#define SFH_PLPEXD_BYTE                     (SFH_PLPEXD_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPEXD_COUNT                    (5)

#define SFH_PLPINIT_START                   (SFH_PLPEXD_START + SFH_PLPEXD_COUNT)
#define SFH_PLPINIT_BYTE                    (SFH_PLPINIT_START * SFLASH_SIZE_SECTOR)
#define SFH_PLPINIT_COUNT                   (4)

#define SFH_TOTALSECTOR_USED_COUNT          (SFH_PLPINIT_START + SFH_PLPINIT_COUNT)

#define SFH_TESTBACKUPBUFFER_START_BYTE     0x7E0000 // The last 128KB of SPI(8MB) area
#define SFH_TESTBACKUPBUFFER_COUNT          (32)


/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
enum
{
    cSflashCmdReadIdUnique      = 0x4B,
    cSflashCmdReadIdManufacture = 0x90,
    cSflashCmdReadIdJedec       = 0x9F
};
/// @brief Command table for serial flash
typedef struct
{
    // type            name               byte order
    uint8_t   readDataBytes;                    ///< 0
    uint8_t   readStatusReg;                    ///< 1
    uint8_t   writeStatusReg;                   ///< 2
    uint8_t   quadEnableReg;                    ///< 3
    uint8_t   quadEnableData;                   ///< 4
    uint8_t   writeEnable;                      ///< 5
    uint8_t   writeDisable;                     ///< 6
    uint8_t   programByte;                      ///< 7
    uint8_t   fastReadDataBytes;                ///< 8
    uint8_t   quadFastReadDataBytes;            ///< 9
    uint8_t   sectorErase4k;                    ///< 10
    uint8_t   blockErase32k;                    ///< 11
    uint8_t   blockErase64k;                    ///< 12
    uint8_t   bulkErase;                        ///< 13
    uint8_t   readMid;                          ///< 14
    uint8_t   manufactureId;                    ///< 15
    uint16_t  deviceId;                         ///< 16
    uint32_t  numberOfSectors;                  ///< 17
    uint32_t  sectorSize;                       ///< 18
    bool      lowerFrequency;                   ///< 19
} SfDeviceCmdAndAttrTable_t;

/// @brief Device identifying information
typedef struct
{
    uint16_t deviceId;
    uint8_t manufactureId;
} SfDeviceIndentifyId_t;

/// @brief The index of devices
typedef enum
{
    cSfDeviceIndex0    = 0x0,        ///< Device0
    cSfDeviceIndex1                  ///< Device1
} SfDeviceIndex_t;

/// @brief waiting options
typedef enum
{
    cWaitForCompletion,       ///< Wait for the data read/write erase to complete
    cDoNotWaitForCompletion   ///< Not Wait for the data read/write erase to complete
} WaitForCompletion_t;

/// @brief clock prescale options
typedef enum
{
    cSpiClockPrescaleDisable = 0,      ///< SPI Clock Prescale Disable
    cSpiClockPrescaleEnable            ///< SPI Clock Prescale Enable
} SystemClockPrescale_t;

/// @brief clock divider options
typedef enum
{
    cSystemClockDevide1 = 0,       ///< SystemAXI Clock divide by 1
    cSystemClockDevide7,           ///< SystemAXI Clock divide by 7
    cSystemClockDevide14,          ///< SystemAXI Clock divide by 14
    cSystemClockDevide24,          ///< SystemAXI Clock divide by 24
    cSystemClockDevide30,          ///< SystemAXI Clock divide by 30
    cSystemClockDevide36,          ///< SystemAXI Clock divide by 36
    cSystemClockDevide42,          ///< SystemAXI Clock divide by 42
    cSystemClockDevide48           ///< SystemAXI Clock divide by 48
} SystemClockDevide_t;

/// @brief The 3/4 bytes address mode
typedef enum
{
    c3BytesAddressMode = 0x0,      ///< Device0
    c4BytesAddressMode             ///< Device1
} SfAddressMode_t;

///@brief spi interrupt type
typedef enum
{
    cSpiWriteFifoIntr,                              ///< spi write fifo interrupt
    cSpiFifoDoubleBitErrorIntr,                     ///< spi double bit error interrupt,only used for B0
    cSpiFifoSingleBitErrorIntr,                     ///< spi single bit error interrupt,only used for B0
    cNumberOfSpiIntrType                            ///< number of spi interrupt type
}SpiIntrType_t;

///@brief spi ecc error type,only used for B0.
typedef enum
{
    cSpiEccFifoSingleBitError,                        ///< ecc single bit error.
    cSpiEccFifoDoubleBitError,                        ///< ecc double bit error.
    cNumberOfSpiFifoEccErrorType                      ///< number of spi ecc error type.
}SpiFifoEccErrorType_t;

///@brief spi ecc error detail information,only used for B0.
typedef struct
{
    uint32_t errorAddress;                          ///< SPI ECC Error Address
    uint32_t data;                                  ///< SPI ECC Error Data
    uint32_t ecc;                                   ///< SPI ECC Error ECC
    uint32_t cnt;                                   ///< SPI ECC Error Count
}SpiFifoEccErrorInfo_t;


/// @brief serial flash status register
typedef union SpiStatusReg_t
{
    uint32_t all;                        ///< All bits
    struct
    {
        uint32_t    writeInProgress :1;  ///< Write In Progress Bit Position of Status Register
        uint32_t    writeEnableLatch:1;  ///< Write Enable Latch Bit Position of Status Register
        uint32_t    reserved        :30;
    } b;
} SpiStatusReg_t;

typedef uint32_t SflashSector_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
Error_t HalSflash_OnetimeInit(void);

Error_t HalSflash_ReadId(SfDeviceIndex_t deviceId, uint8_t idCommand);

//-----------------------------------------------------------------------------
/**
    @brief Initialize a external device.

    @param[in]  deviceId        the index of device
    @param[in]  pSfDevices      serial flash devices table, which contains device attributes and commands
    @param[in]  quadMode        true: enable quad read mode
                                false: disable quad read mode

    @return     Error_t         cEcNoError: initialize success
                                cEcInvalidParameter: inputed pointer is NULL
                                cEcError: enable quad mode fail
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_InitDevice(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices, bool quadMode);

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
Error_t HalSflash_FindDeviceIdInfo(SfDeviceIndex_t deviceId, SfDeviceIndentifyId_t* pDeviceIdentify);

//-----------------------------------------------------------------------------
/**
    @brief Specifies the allocation (number) of external devices.

    @param[in]  isMultiDevice   true: allocate 2 devices
                                false: only allocate 1 device

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_AllocateNumOfDevides(bool isMultiDevice);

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
void HalSflash_SetupDeviceRange(SfDeviceIndex_t deviceId, uint16_t rangeSize);

//-----------------------------------------------------------------------------
/**
    @brief Enbale/Disable a device space range.

    @param[in]  deviceId   the index of devices
    @param[in]  enable     true: enbale space range
                           false: disable space range

    @return     void
**/
//-----------------------------------------------------------------------------
void HalSflash_EnableDeviceRange(SfDeviceIndex_t deviceId, bool enbale);

//-----------------------------------------------------------------------------
/**
    @brief Enbale/Disable devide read quad mode.

    @param[in]  deviceId       the index of devices
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands

    @return     Error_t        cEcNoError: enable success
                               cEcTimeOut: time out error
                               cEcInvalidParameter：inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EnableQuadMode(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);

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
Error_t HalSflash_Enable4BytesAddress(SfDeviceIndex_t deviceId, const SfDeviceCmdAndAttrTable_t* pSfDevices, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Read one byte data from SPI serial flash.

    @param[in]  flashAddr   flash address, offset of SPI space base address
    @param[in]  data        save read data

    @return     Error_t     cEcNoError: read byte data from serial flash success
                            cEcInvalidParameter: inputed address is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_ReadU8(uint32_t flashAddr, uint8_t* data);

//-----------------------------------------------------------------------------
/**
    Copy data from source serial flash to destination memory buffer pointer

    @param[out] pBuffer     destination buffer pointer
    @param[in]  flashAddr   source serial flash address
    @param[in]  size        byte size to copy

    @return   0 if no error, else remain bytes
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_Copy(void* pBuffer, uint32_t flashAddr, uint32_t size);

Error_t HalSflash_Compare(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
//-----------------------------------------------------------------------------
/**
    @brief Read data from source serial flash to destination memory buffer pointer.

    @param[in]  deviceId        the index of device
    @param[out] pBuffer       destination buffer pointer
    @param[in]  flashAddr     source serial flash address
    @param[in]  size          byte size to copy
    @param[in]  pSfDevices     serial flash devices table, which contains device attributes and commands

    @return     Error_t       cEcNoError: read data from serial flash success
                              cEcInvalidParameter: inputed flash address is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Read(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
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
Error_t HalSflash_Program(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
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
Error_t HalSflash_EraseSector(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices);
//-----------------------------------------------------------------------------
/**
    @brief This function erases the entire flash.

    @param[in]  deviceId      the index of devices
    @param[in]  retryCount    maximum retry count
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     Error_t    cEcNoError: erase success
                           cEcError: erase error
                           cEcInvalidParameter: inputed pointer is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_EraseChip(SfDeviceIndex_t deviceId, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices, uint32_t timeout);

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
                                    cEcTimeOut： erase timeout
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Erase32KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices);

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
                                    cEcTimeOut： erase timeout
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_Erase64KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_AutoEraseBlock(SfDeviceIndex_t deviceId, uint32_t sectorAddr, uint32_t sectorCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices);
//-----------------------------------------------------------------------------
/**
    @brief Determine whether the device is in the process of writing and erasing.

    @param[in]  deviceId      the index of devices
    @param[in]  pSfDevices    serial flash devices table, which contains device attributes and commands

    @return     bool          TRUE: if a write or erase is in progress
                              FALSE: busying
**/
//-----------------------------------------------------------------------------
bool HalSflash_IsWriteInProgress(SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);

//-----------------------------------------------------------------------------
/**
    @brief Gets the serial flash device size.

    @param[in]  deviceId    the index of devices

    @return     uint32_t    device size in bytes
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_GetDeviceSize(SfDeviceIndex_t deviceId);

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
uint32_t HalSflash_GetIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status for specific type.

    @param[in]  intrType    interrupt type

    @return     Error_t     cEcNoError for success
                            cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_ClrIntrStatus(SpiIntrType_t intrType);

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.

    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information

    @return     Error_t   cEcNoError for success
                          cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_GetFifoEccInformation(SpiFifoEccErrorType_t errorType,SpiFifoEccErrorInfo_t * errorInfo);


//-----------------------------------------------------------------------------
/**
    @brief Gets the actual physical address of the SPI relative address.

    @param[in]  offset         offset based on SPI base address

    @return     uint32_t       INVALID_SPI_ADDR: when offset is incorrect, return this value
                               other: return SPI physical address
**/
//-----------------------------------------------------------------------------
uint32_t HalSflash_GetPhysicalAddr(uint32_t offset);

//-----------------------------------------------------------------------------
/**
    @brief Set the clock of the SPI Configuration Register.

    @param[in]  enable               enable or disable SPI Clock Prescale
    @param[in]  prescaleDevider      SystemAXI Clock Devider

    @return     Error_t              cEcNoError: configure success
                                     cEcError: configure error
**/
//-----------------------------------------------------------------------------
Error_t HalSflash_SetPreScaleClock(SystemClockPrescale_t enable, SystemClockDevide_t prescaleDevider);

void HalSflash_EnableFifoEcc(bool enable);

Error_t HalSflash_Aging_Program(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_Aging_Read(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_Aging_Compare(SfDeviceIndex_t deviceId, void* pBuffer, uint32_t flashAddr, uint32_t size, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_Aging_EraseSector(SfDeviceIndex_t deviceId, SflashSector_t sectorAddr, uint32_t sectorCount, uint32_t retryCount, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_Aging_Erase64KBlock(SfDeviceIndex_t deviceId, uint32_t blockAddr, uint32_t blockCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices);
Error_t HalSflash_Aging_AutoEraseBlock(SfDeviceIndex_t deviceId, uint32_t sectorAddr, uint32_t sectorCount, uint32_t retryCount,
                                    WaitForCompletion_t waitForCompletion, SfDeviceCmdAndAttrTable_t* pSfDevices);
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
