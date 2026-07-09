//-----------------------------------------------------------------------------
//
// Copyright (c) 2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief Device Data Format
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "DeviceDataFormat.h"
#include "SysTypes.h"
#include "HwConfig.h"
#include "FwConfig.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Declarations
//-----------------------------------------------------------------------------
// DRAM_DATA
const DeviceDataFormat_t _deviceDataFormatList[cTotalNumverOfDeviceDataFormats] =
{
    // Host 512B
    {
        .hlbuTotalSize      = 512,
        .bcrcSize           = 0,
        .lbaDataSize        = 512,
        .cau_mask           = (CAU_SIZE / 512 - 1),
        .cau_shift          = 3,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = 0,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 8,
        .dppSepMode         = 0,
        .aesEnable          = CO_SUPPORT_AES,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatGoodPerf,
    },

    #if METADATA_FUNC_SUPPORT
    // Host 512B + Host MetaData(8B)
    {
        .hlbuTotalSize      = 512 + HOST_META_SIZE_8B,
        .lbaDataSize        = 512,
        .cau_mask           = (CAU_SIZE / 512 - 1),
        .cau_shift          = 3,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = HOST_META_SIZE_8B,
        .bcrcSize           = 0,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 8,
        .dppSepMode         = 0,
        .aesEnable          = CO_SUPPORT_AES,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatDegradedPerf,
    },
    #endif

    // cDeviceDataFormatHost4K
    {
        .hlbuTotalSize      = 4096,
        .bcrcSize           = 0,
        .lbaDataSize        = 4096,
        .cau_mask           = (CAU_SIZE / 4096 - 1),
        .cau_shift          = HAU_PER_CAU_SFT,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = 0,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 1,
        .dppSepMode         = 0,
        .aesEnable          = CO_SUPPORT_AES,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatBestPerf,
    },

    // Host 4KB + Host MetaData(8B)
    #if METADATA_FUNC_SUPPORT
    {
        .hlbuTotalSize      = 4096 + HOST_META_SIZE_8B,
        .bcrcSize           = 0,
        .lbaDataSize        = 4096,
        .cau_mask           = (CAU_SIZE / 4096 - 1),
        .cau_shift          = HAU_PER_CAU_SFT,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = HOST_META_SIZE_8B,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 1,
        .dppSepMode         = 0,
        .aesEnable          = CO_SUPPORT_AES,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatGoodPerf,
    },
    // Host 4KB + Host MetaData(64B)
    {
        .hlbuTotalSize      = 4096 + HOST_META_SIZE_64B,
        .bcrcSize           = 0,
        .lbaDataSize        = 4096,
        .cau_mask           = (CAU_SIZE / 4096 - 1),
        .cau_shift          = HAU_PER_CAU_SFT ,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = HOST_META_SIZE_64B,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 1,
        .dppSepMode         = 0,
        .aesEnable          = CO_SUPPORT_AES,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatDegradedPerf,
    },
    #endif

    // Host transfer 4k only for DataSetManagement don't remove it.
    {
        .hlbuTotalSize      = 4096,
        .lbaDataSize        = 4096,
        .cau_mask           = (CAU_SIZE / 4096 - 1),
        .cau_shift          = HAU_PER_CAU_SFT ,
        .hau_shift          = LBA_PER_HAU_SFT,
        .lbaMetaSize        = 0,
        .bcrcSize           = 0,
        .hlbaSize           = 0,
        .mpeccSize          = 0,
        .auRatio            = 1,
        .dppSepMode         = 0,
        .aesEnable          = 0,
        .bcrcEncrypt        = 0,
        .perfLevel          = cDeviceDataFormatBestPerf,
    },

};
COMPILE_ASSERT((sizeof(DeviceDataFormat_t) * cTotalNumverOfDeviceDataFormats) == sizeof(_deviceDataFormatList), "_deviceDataFormatList size error!");

const uint16_t gStreamAuFmt[NORMAL_STREAM_COUNT] =
{
    cMediaAuFmtE2e4KBAux,
    #if METADATA_FUNC_SUPPORT
    cMediaAuFmtE2e4KBAux8BHMeta,
    cMediaAuFmtE2e4KBAux64BHMeta,
    #else
    cMediaAuFmtE2e4KBAux,
    cMediaAuFmtE2e4KBAux,
    #endif
};

IDS_CODE
uint32_t DeviceDataFormat_GetLargestSupportedLmuTotalSize(void)
{
    uint32_t maxLbuTotalSize = 0;

    for (DeviceDataFormatId_t id = (DeviceDataFormatId_t)0; id < cMaxNumberOfDeviceDataFormats; id++)
    {
        uint32_t lbuTotalSize = DeviceDataFormat_GetLmuTotalSize(id);
        maxLbuTotalSize       = MAX(maxLbuTotalSize, lbuTotalSize);
    }
    return maxLbuTotalSize;
}
