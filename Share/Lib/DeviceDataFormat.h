//-----------------------------------------------------------------------------
//
// Copyright (c) 2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

// ============================================================================
//
//! @file
//! @brief Device Data Format
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>
#include "BuildCommon.h"
#include "Attr.h"
#include "FwConfig.h"
#include "SysTypes.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define HOST_META_SIZE_8B      8
#define HOST_META_SIZE_16B     16
#define HOST_META_SIZE_64B     64

#define HLBA_SIZE_4B        4
#define HLBA_SIZE_8B        8
#define BCRC_SIZE           0
#define MPECC_SIZE          12
#define META_SIZE_8B        8
#define META_SIZE_16B       16
#define META_SIZE_64B       64
#define MAX_HOST_CMD_CNT    512                               ///< The max host command count

#define DEFAULT_DEVICEDATA_FORMAT       (cDeviceDataFormatHost512B) //cDeviceDataFormatHost4K
#define DEFAULT_HLBUTOTALSIZE           (512) // 4 * KBYTE

#define MAP_DEVICE_DATA_FMT_ID_TO_AU_FMT_ID(hostAuFmtIdx)             ((hostAuFmtIdx) + cMediaAuFmtE2e4KB)

#define MC_EXTENDED                     B_0
#define MC_SEPARATE                     B_1



#define NVME_METADATA_CAPS             (MC_EXTENDED|MC_SEPARATE)


//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// Device Data format identifier
typedef enum DeviceDataFormatId_t
{
    cDeviceDataFormatHost512B,                      ///< Host 512B
    #if METADATA_FUNC_SUPPORT
    cDeviceDataFormatHost512BMeta8B,                ///< Host 512B + Host MetaData(8B)
    #endif

    cDeviceDataFormatHost4K,                        ///< Host 4KB data format
    #if METADATA_FUNC_SUPPORT
    cDeviceDataFormatHost4KMeta8B,                  ///< Host 4KB + Host MetaData(8B)
    cDeviceDataFormatHost4KMeta64B,                 ///< Host 4KB + Host MetaData(64B)
    #endif

    cMaxNumberOfDeviceDataFormats,
    cDeviceDataFormatHostTrim = cMaxNumberOfDeviceDataFormats, ///< Host transfer 4k only
    cTotalNumverOfDeviceDataFormats
} DeviceDataFormatId_t;

/// NVMe LBA format performance level
typedef enum DeviceDataFormatPerfLevel_t
{
    cDeviceDataFormatBestPerf,                      ///< Best performance, w/o Metadata, DPP, etc.
    cDeviceDataFormatBetterPerf,                    ///< Better performance
    cDeviceDataFormatGoodPerf,                      ///< Good performance
    cDeviceDataFormatDegradedPerf,                  ///< Degraded performance with AES/DPP/PI
    cNumberOfDeviceDataFormatPerfLevel
} DeviceDataFormatPerfLevel_t;

/// Device Data format
typedef struct DeviceDataFormat_t
{
    uint32_t    hlbuTotalSize;                       ///< Host Logical Block Unit total size (+ BCRC + HLBA TAG + MPECC)
    uint32_t    lbaDataSize;                         ///< Host LBA data size
    uint8_t     cau_mask;                            ///< lba per mbu mask (MBU / LBA - 1)
    uint8_t     cau_shift;                           ///< lba to mbu shift (LOG2(MBU / LBA))
    uint8_t     hau_shift;                           ///< lba to hbu shfit (LOG2(HBU / LBA))
    uint8_t     lbaMetaSize;                         ///< Host Metadata size
    uint8_t     bcrcSize;                            ///< BCRC size (0 = no BCRC, 4 = 4byte BCRC)
    uint8_t     hlbaSize;                            ///< HLBA size(0 = no HLBA, 4 = 4bytes HLBA, 8 = 8bytes HLBA)
    uint8_t     mpeccSize;                           ///< MPECC size (0 = no MPECC, 12 = 12 bytes MPECC)
    uint8_t     dppSepMode;                          ///< DPP Seperate mode (0 = combine mode, 1 = MPECC Seperate mode, 2/3 = HLBA+MPECC Seperate mode)
    uint8_t     auRatio;                             ///< AU Ratio
    uint8_t     hlbaFirst   : 1;                     ///< HLBA in front of lba
    uint8_t     aesEnable   : 1;                     ///< AES Enable
    uint8_t     bcrcEncrypt : 1;                     ///< BCRC Encrypt
    uint8_t     rsvd        : 5;                     ///< Reserved
    DeviceDataFormatPerfLevel_t     perfLevel;       ///< Performance level
} DeviceDataFormat_t;

/// @brief ECU au format index
typedef enum
{
    cMediaAuFmtNormal = 0,                           ///< AU_FORMAT#0  : Nomral mode including meta, MPECC, scramble, ldpc etcs
    cMediaAuFmtLong,                                 ///< AU_FORMAT#1  : LONG(RAW) mode
    cMediaAuFmtDccTrain,                             ///< AU_FORMAT#2  : Dcc Training Without ECU (DCC Training is 4584B)
    cMediaAuFmtReadTrain,                            ///< AU_FORMAT#3  : Read DQ Training Without ECU (Read Training is 16B)
    cMediaAuFmtWriteTrain,                           ///< AU_FORMAT#4  : Write DQ Training Without ECU (Write Training is 96B)

    /// Used for Patrol Read Case
    cMediaAuFmtNpdPr4KBAux,                          ///< AU_FORMAT#5  : For NPD PR: 4KB data sector size + 8B AUX data
    cMediaAuFmtNpdPr4KBAux8BHMeta,                   ///< AU_FORMAT#6  : For NPD PR: 4KB data sector size + 8B AUX data + 8B Host MetaData
    cMediaAuFmtNpdPr4KBAux64BHMeta,                  ///< AU_FORMAT#7  : For NPD PR: 4KB data sector size + 8B AUX data + 64B Host MetaData

    /// Used for HSB Case
    cMediaAuFmtHsbRetry4KBAux,                       ///< AU_FORMAT#8  : For SB: 4KB data sector size + 8B AUX data
    cMediaAuFmtHsbRetry4KBAux8BHMeta,                ///< AU_FORMAT#9  : For SB: 4KB data sector size + 8B AUX data + 8B Host MetaData
    cMediaAuFmtHsbRetry4KBAux64BHMeta,               ///< AU_FORMAT#10 : For SB: 4KB data sector size + 8B AUX data + 64B Host MetaData

    // Used for End2End usage
    cMediaAuFmtE2e4KB,                               ///< AU_FORMAT#11 : For End to end: 4KB data sector size

    cMediaAuFmtE2e512BAux,                           ///< AU_FORMAT#12 : For End to end: Mapping 512B data sector size + 8B AUX data >> 4KB data sector size + 8B AUX data
    #if METADATA_FUNC_SUPPORT
    cMediaAuFmtE2e512BAux8BHMeta,                    ///< AU_FORMAT#13 : For End to end: Mapping 512B data sector size + 8B AUX data + 8B Host MetaData >> 4KB data sector size + 8B AUX data + 64B Host MetaData
    #endif

    cMediaAuFmtE2e4KBAux,                            ///< AU_FORMAT#14 : For End to end: 4KB data sector size + 8B AUX data
    #if METADATA_FUNC_SUPPORT
    cMediaAuFmtE2e4KBAux8BHMeta,                     ///< AU_FORMAT#15 : For End to end: 4KB data sector size + 8B AUX data + 8B Host MetaData
    cMediaAuFmtE2e4KBAux64BHMeta,                    ///< AU_FORMAT#16 : For End to end: 4KB data sector size + 8B AUX data + 64B Host MetaData
    #endif

    cMediaAuEcuFmtEnd
} MediaAuFmtIdx_t;

typedef enum
{
    cPiNotEnable = 0,
    cPiType1,
    cPiType2,
    cPiType3
}DevicePiFmt_t;

typedef struct
{
    DeviceDataFormatId_t      lbaf;  ///< command identify
    MediaAuFmtIdx_t      readAuFmt;  ///< function pointer to service command
    MediaAuFmtIdx_t     writeAuFmt;  ///< command input length
} MediaAuFmtTbl_t;

static const MediaAuFmtTbl_t mediaAuFmtlist[cMaxNumberOfDeviceDataFormats] =
{
    {cDeviceDataFormatHost512B,             cMediaAuFmtE2e4KBAux,         cMediaAuFmtE2e4KBAux},
    #if (METADATA_FUNC_SUPPORT == TRUE)
    {cDeviceDataFormatHost512BMeta8B,       cMediaAuFmtE2e4KBAux64BHMeta, cMediaAuFmtE2e4KBAux64BHMeta},
    #endif

    {cDeviceDataFormatHost4K,               cMediaAuFmtE2e4KBAux,         cMediaAuFmtE2e4KBAux},
    #if (METADATA_FUNC_SUPPORT == TRUE)
    {cDeviceDataFormatHost4KMeta8B,         cMediaAuFmtE2e4KBAux8BHMeta,  cMediaAuFmtE2e4KBAux8BHMeta},
    {cDeviceDataFormatHost4KMeta64B,        cMediaAuFmtE2e4KBAux64BHMeta, cMediaAuFmtE2e4KBAux64BHMeta},
    #endif
};

extern const DeviceDataFormat_t _deviceDataFormatList[cTotalNumverOfDeviceDataFormats];
extern const uint16_t gStreamAuFmt[NORMAL_STREAM_COUNT];
//-----------------------------------------------------------------------------
//  Interface function reference
//-----------------------------------------------------------------------------
/**
 * Gets the LBA data size of the specified Device data format.
 *
 * @param[in]  id           device data format identifier
 * @return                  HLBU data size
 */
ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetLbaDataSize(DeviceDataFormatId_t id);

/**
 * Gets the HLBU total size of the specified Device data format.
 *
 * @param[in]  id           device data format identifier
 * @return                  HLBU total size
 */
ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetHlbuTotalSize(DeviceDataFormatId_t id);

/**
 * Gets the specified Device data format.
 *
 * @param[in]  id           device data format identifier
 * @return                  device data format
 */
ATTR_ALWAYS_INLINE static const DeviceDataFormat_t* DeviceDataFormat_GetDeviceDataFormat(DeviceDataFormatId_t id);

/**
 * Gets the LMU (logical media unit) total size of the specified Device data format.
 *
 * @param[in]  id           device data format identifier
 * @return                  LMU total size
 */
ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetLmuTotalSize(DeviceDataFormatId_t id);

/**
 * Gets the AU Ratio of the specified Device data format.
 *
 * @param[in]  id           device data format identifier
 * @return                  AU Ratio
 */
ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetAuRatio(DeviceDataFormatId_t id);
/**
 * Gets the largest supported LMU total size.
 *
 * @return                  largest supported LMU total size
 */
uint32_t DeviceDataFormat_GetLargestSupportedLmuTotalSize(void);

//-----------------------------------------------------------------------------
//  Inline Interface function implementation
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetAesEnableStatus(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].aesEnable;
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetLbaDataSize(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].lbaDataSize;
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetLbaMetaDataSize(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].lbaMetaSize;
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetAuRatio(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].auRatio;
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetHlbuTotalSize(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].hlbuTotalSize;
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetLmuTotalSize(DeviceDataFormatId_t id)
{
    return (_deviceDataFormatList[id].hlbuTotalSize * _deviceDataFormatList[id].auRatio);
}

ATTR_ALWAYS_INLINE static const DeviceDataFormat_t* DeviceDataFormat_GetDeviceDataFormat(DeviceDataFormatId_t id)
{
    return &_deviceDataFormatList[id];
}

ATTR_ALWAYS_INLINE static uint32_t DeviceDataFormat_GetPerfLevel(DeviceDataFormatId_t id)
{
    return _deviceDataFormatList[id].perfLevel;
}
